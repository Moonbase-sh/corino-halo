#include "TransferCurve.h"

#include "../Branding.h"

#include <cmath>

namespace halo::ui
{
    TransferCurve::TransferCurve()
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (24);
    }

    TransferCurve::~TransferCurve() { stopTimer(); }

    void TransferCurve::timerCallback()
    {
        dotX_ += dotDir_;
        if (dotX_ > 0.95f) { dotX_ = 0.95f; dotDir_ = -std::abs (dotDir_); }
        if (dotX_ < 0.05f) { dotX_ = 0.05f; dotDir_ =  std::abs (dotDir_); }
        repaint();
    }

    void TransferCurve::paint (juce::Graphics& g)
    {
        auto bounds = getLocalBounds().toFloat().reduced (4.0f);

        // Label.
        g.setColour (branding::colours::creamMuted);
        g.setFont (juce::Font (branding::fonts::mono, 10.0f, juce::Font::plain));
        g.drawText ("TRANSFER FUNCTION  -  TAPE BIAS 7.3",
                    bounds.removeFromTop (16.0f).toNearestInt(),
                    juce::Justification::topLeft, false);

        // Axis tick labels (bottom, top→bottom = +24, +12, 0dB, -12, -24).
        const float labelMargin = 30.0f;
        auto curveArea = bounds.reduced (labelMargin, 18.0f);
        curveArea.removeFromTop (4.0f);

        const auto plot = curveArea;

        // Y-axis ticks. (ASCII "-" rather than U+2212 MINUS SIGN, since not
        // every bundled font has the typographic minus glyph.)
        const char* yTicks[] = { "+24", "+12", "0 dB", "-12", "-24" };
        g.setFont (juce::Font (branding::fonts::mono, 9.0f, juce::Font::plain));
        g.setColour (branding::colours::creamFaint);
        for (int i = 0; i < 5; ++i)
        {
            const float y = plot.getY() + (float) i * plot.getHeight() / 4.0f;
            g.drawText (yTicks[i],
                        juce::Rectangle<int> ((int) (plot.getX() - labelMargin),
                                              (int) y - 6,
                                              (int) labelMargin - 4, 12),
                        juce::Justification::centredRight, false);
        }

        // X-axis labels.
        const char* xTicks[] = { "-24", "-12", "0 dB", "+12", "+24" };
        for (int i = 0; i < 5; ++i)
        {
            const float x = plot.getX() + (float) i * plot.getWidth() / 4.0f;
            g.drawText (xTicks[i],
                        juce::Rectangle<int> ((int) x - 22, (int) plot.getBottom() + 4, 44, 12),
                        juce::Justification::centred, false);
        }

        // Grid lines (5x5).
        g.setColour (juce::Colours::white.withAlpha (0.04f));
        for (int i = 0; i <= 4; ++i)
        {
            const float x = plot.getX() + (float) i * plot.getWidth() / 4.0f;
            g.drawLine (x, plot.getY(), x, plot.getBottom(), 1.0f);
            const float y = plot.getY() + (float) i * plot.getHeight() / 4.0f;
            g.drawLine (plot.getX(), y, plot.getRight(), y, 1.0f);
        }

        // Center axes (slightly stronger).
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawLine (plot.getCentreX(), plot.getY(),  plot.getCentreX(), plot.getBottom(), 1.0f);
        g.drawLine (plot.getX(),       plot.getCentreY(), plot.getRight(),    plot.getCentreY(), 1.0f);

        // Identity diagonal (dashed).
        {
            juce::Path diag;
            diag.startNewSubPath (plot.getX(), plot.getBottom());
            diag.lineTo (plot.getRight(), plot.getY());
            const float dashes[] = { 3.0f, 3.0f };
            juce::Path dashed;
            juce::PathStrokeType (1.0f).createDashedStroke (dashed, diag, dashes, 2);
            g.setColour (juce::Colours::white.withAlpha (0.12f));
            g.fillPath (dashed);
        }

        // Tanh curve.
        auto curveY = [this] (float xNorm)  // xNorm in -1..1
        {
            const float k = drive_ * 6.0f;
            return std::tanh (xNorm * (1.0f + k)) / std::tanh (1.0f + k);
        };

        juce::Path curve;
        for (int i = 0; i <= 100; ++i)
        {
            const float t = (float) i / 100.0f;
            const float xN = t * 2.0f - 1.0f;
            const float yN = curveY (xN);
            const float px = plot.getX() + t * plot.getWidth();
            const float py = plot.getCentreY() - yN * plot.getHeight() * 0.45f;
            if (i == 0) curve.startNewSubPath (px, py);
            else        curve.lineTo (px, py);
        }
        // Soft glow underlay.
        g.setColour (branding::colours::accent.withAlpha (0.30f));
        g.strokePath (curve, juce::PathStrokeType (6.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
        // Main stroke.
        g.setColour (branding::colours::accent);
        g.strokePath (curve, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));

        // Moving dot.
        const float xN  = dotX_ * 2.0f - 1.0f;
        const float yN  = curveY (xN);
        const float dpx = plot.getX() + dotX_ * plot.getWidth();
        const float dpy = plot.getCentreY() - yN * plot.getHeight() * 0.45f;
        g.setColour (branding::colours::accentBright.withAlpha (0.40f));
        g.fillEllipse (dpx - 6.0f, dpy - 6.0f, 12.0f, 12.0f);
        g.setColour (branding::colours::accentBright);
        g.fillEllipse (dpx - 3.0f, dpy - 3.0f, 6.0f, 6.0f);
    }
}
