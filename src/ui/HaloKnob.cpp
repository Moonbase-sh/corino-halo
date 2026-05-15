#include "HaloKnob.h"

#include "../Branding.h"

namespace halo::ui
{
    namespace
    {
        constexpr float kStartAngleDeg = 225.0f;  // CSS: from 225deg, sweeping clockwise
        constexpr float kSweepRangeDeg = 270.0f;  // full sweep of value 0..1

        // Convert a CSS-style "from N deg, clockwise" angle into the JUCE
        // path-angle convention (0 = up, +ve clockwise, radians).
        float toJuceRadians (float cssDeg)
        {
            // CSS conic from=0 means top; +ve sweeps clockwise. That matches
            // JUCE's path angle convention directly when we treat 0deg=top.
            // But our CSS uses from=225 which means starting from the bottom-
            // left. Convert "225 + d" CSS degrees → JUCE radians.
            return juce::degreesToRadians (cssDeg);
        }

        int knobDiameter (HaloKnob::Size s)
        {
            return s == HaloKnob::Size::Big ? 120 : 80;
        }
    }

    HaloKnob::HaloKnob (juce::String label, juce::String displayValue, juce::String unit,
                        float value01, Size size)
        : label_ (std::move (label)),
          displayValue_ (std::move (displayValue)),
          unit_ (std::move (unit)),
          value01_ (juce::jlimit (0.0f, 1.0f, value01)),
          size_ (size)
    {
        setInterceptsMouseClicks (false, false);
    }

    int HaloKnob::widthFor  (Size size) { return knobDiameter (size) + 16; }
    int HaloKnob::heightFor (Size size)
    {
        // knob + 12px gap + value (22px) + label (12px)
        return knobDiameter (size) + 12 + 22 + 4 + 12 + 4;
    }

    void HaloKnob::resized() {}

    void HaloKnob::paint (juce::Graphics& g)
    {
        const int diameter = knobDiameter (size_);
        const auto totalW = (float) getWidth();
        const float knobX = (totalW - (float) diameter) * 0.5f;
        const float knobY = 0.0f;

        juce::Rectangle<float> knobArea (knobX, knobY, (float) diameter, (float) diameter);
        const auto centre = knobArea.getCentre();
        const float radius = diameter * 0.5f;
        const float ringThickness = diameter * 0.10f;
        const float trackRadius = radius - ringThickness * 0.5f - 1.0f;

        // 1) Outer track (unfilled portion).
        {
            juce::Path track;
            track.addCentredArc (centre.x, centre.y,
                                 trackRadius, trackRadius,
                                 0.0f,
                                 toJuceRadians (kStartAngleDeg),
                                 toJuceRadians (kStartAngleDeg + kSweepRangeDeg),
                                 true);
            g.setColour (branding::colours::surfaceFill);
            g.strokePath (track, juce::PathStrokeType (ringThickness));
        }

        // 2) Filled portion (the accent "conic gradient" arc). JUCE has no
        // native conic gradient; we approximate by painting many short arc
        // segments with a colour ramped from accentDeep → accent → accentBright.
        const float sweepDeg = value01_ * kSweepRangeDeg;
        if (sweepDeg > 0.5f)
        {
            const int segments = juce::jmax (12, (int) (sweepDeg / 4.0f));
            for (int i = 0; i < segments; ++i)
            {
                const float t0 = (float) i       / (float) segments;
                const float t1 = (float) (i + 1) / (float) segments;
                const float a0 = kStartAngleDeg + t0 * sweepDeg;
                const float a1 = kStartAngleDeg + t1 * sweepDeg;

                const float mid = (t0 + t1) * 0.5f;
                const auto col  = branding::colours::accentDeep.interpolatedWith (
                                    branding::colours::accentBright, juce::jmin (1.0f, mid * 1.1f));

                juce::Path seg;
                seg.addCentredArc (centre.x, centre.y,
                                   trackRadius, trackRadius,
                                   0.0f,
                                   toJuceRadians (a0),
                                   toJuceRadians (a1),
                                   true);
                g.setColour (col);
                g.strokePath (seg, juce::PathStrokeType (ringThickness));
            }
        }

        // 3) Inner cap — soft top-light gradient over the knob body.
        const float innerR = radius - ringThickness - 4.0f;
        const juce::Rectangle<float> inner = juce::Rectangle<float> (innerR * 2.0f, innerR * 2.0f).withCentre (centre);
        juce::ColourGradient body (juce::Colour (0xff2c2925), centre.x, centre.y - innerR * 0.6f,
                                   juce::Colour (0xff131110), centre.x, centre.y + innerR,
                                   false);
        g.setGradientFill (body);
        g.fillEllipse (inner);

        // Subtle inner rim.
        g.setColour (juce::Colours::white.withAlpha (0.06f));
        g.drawEllipse (inner.reduced (0.5f), 1.0f);

        // 4) Tick mark — long, accent-coloured, glowing.
        const float tickLength = diameter == 120 ? 14.0f : 10.0f;
        const float tickThickness = 2.0f;
        const float tickAngleDeg = -135.0f + value01_ * 270.0f;  // -135..+135
        const float tickAngleRad = juce::degreesToRadians (tickAngleDeg);

        // Tick centre sits near the top of the inner disc.
        const float tickCentreRadius = innerR - tickLength * 0.5f - 4.0f;
        juce::AffineTransform xf = juce::AffineTransform::rotation (tickAngleRad, centre.x, centre.y);

        juce::Rectangle<float> tickRect (centre.x - tickThickness * 0.5f,
                                         centre.y - tickCentreRadius - tickLength * 0.5f,
                                         tickThickness, tickLength);

        // Glow halo (faint, oversized).
        g.setColour (branding::colours::accent.withAlpha (0.35f));
        juce::Path glow;
        glow.addRoundedRectangle (tickRect.expanded (1.5f), 2.0f);
        glow.applyTransform (xf);
        g.fillPath (glow);

        // Solid tick.
        g.setColour (branding::colours::accent);
        juce::Path tick;
        tick.addRoundedRectangle (tickRect, 1.0f);
        tick.applyTransform (xf);
        g.fillPath (tick);

        // 5) Value text — drawn as a single attributed line so units sit
        // tight to the right of the value with a smaller, dimmer font.
        const float valueY = (float) diameter + 12.0f;
        juce::AttributedString text;
        text.setJustification (juce::Justification::centred);
        text.append (displayValue_,
                     juce::Font (branding::fonts::display, 22.0f, juce::Font::plain),
                     branding::colours::cream);
        if (unit_.isNotEmpty())
        {
            text.append ("  " + unit_,
                         juce::Font (branding::fonts::mono, 11.0f, juce::Font::plain),
                         branding::colours::creamMuted);
        }
        text.draw (g, juce::Rectangle<float> (0.0f, valueY, totalW, 24.0f));

        // 6) Uppercase label below value.
        g.setFont (juce::Font (branding::fonts::mono, 10.0f, juce::Font::plain));
        g.setColour (branding::colours::creamMuted);
        g.drawText (label_.toUpperCase(),
                    juce::Rectangle<int> (0, (int) valueY + 22, getWidth(), 14),
                    juce::Justification::centred);
    }
}
