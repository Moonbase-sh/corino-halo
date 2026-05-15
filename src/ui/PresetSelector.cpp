#include "PresetSelector.h"

#include "../Branding.h"

namespace halo::ui
{
    PresetSelector::PresetSelector()
    {
        presets_ = {
            "001 -Init",
            "002 -Tape Warmth",
            "003 -Drum Bus Glue",
            "004 -Mix Air",
            "005 -Vintage Pre",
            "006 -Bass Density",
            "007 -Wide Master",
            "008 -Vocal Glow",
            "009 -Crunch Front",
            "010 -Soft Touch",
        };
        presetIndex_ = 7;
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    void PresetSelector::resized()
    {
        const int btn = 22;
        prevHit_ = juce::Rectangle<int> (0, 0, btn, btn).withY ((getHeight() - btn) / 2);
        nextHit_ = juce::Rectangle<int> (getWidth() - btn, 0, btn, btn).withY ((getHeight() - btn) / 2);
    }

    void PresetSelector::paint (juce::Graphics& g)
    {
        auto drawArrow = [&] (juce::Rectangle<int> r, bool right)
        {
            g.setColour (branding::colours::surfaceFill);
            g.fillRoundedRectangle (r.toFloat(), 2.0f);
            g.setColour (branding::colours::surfaceBorder);
            g.drawRoundedRectangle (r.toFloat(), 2.0f, 1.0f);

            g.setColour (branding::colours::creamDim);
            juce::Path tri;
            const float cx = r.getCentreX();
            const float cy = r.getCentreY();
            if (right)
            {
                tri.addTriangle (cx - 3.0f, cy - 4.0f, cx + 3.0f, cy, cx - 3.0f, cy + 4.0f);
            }
            else
            {
                tri.addTriangle (cx + 3.0f, cy - 4.0f, cx - 3.0f, cy, cx + 3.0f, cy + 4.0f);
            }
            g.fillPath (tri);
        };

        drawArrow (prevHit_, false);
        drawArrow (nextHit_, true);

        // Centre pill.
        auto centre = getLocalBounds().reduced (24, 4);
        centre.removeFromLeft (4);
        centre.removeFromRight (4);
        const auto centreF = centre.toFloat();

        g.setColour (branding::colours::surfaceFill);
        g.fillRoundedRectangle (centreF, 3.0f);
        g.setColour (branding::colours::surfaceBorder);
        g.drawRoundedRectangle (centreF, 3.0f, 1.0f);

        // Preset name.
        g.setFont (juce::Font (branding::fonts::mono, 11.0f, juce::Font::plain));
        g.setColour (branding::colours::cream);
        auto textArea = centre.reduced (10, 0);
        g.drawText (presets_[presetIndex_],
                    textArea.removeFromLeft (textArea.getWidth() - 14),
                    juce::Justification::centredLeft, false);

        // Down chevron on the right.
        g.setColour (branding::colours::creamFaint);
        juce::Path chev;
        const float cx = (float) textArea.getCentreX();
        const float cy = (float) textArea.getCentreY();
        chev.startNewSubPath (cx - 4.0f, cy - 2.0f);
        chev.lineTo (cx,        cy + 2.0f);
        chev.lineTo (cx + 4.0f, cy - 2.0f);
        g.strokePath (chev, juce::PathStrokeType (1.2f));
    }

    void PresetSelector::mouseDown (const juce::MouseEvent& e)
    {
        if (prevHit_.contains (e.getPosition()))
        {
            presetIndex_ = (presetIndex_ - 1 + presets_.size()) % presets_.size();
            repaint();
        }
        else if (nextHit_.contains (e.getPosition()))
        {
            presetIndex_ = (presetIndex_ + 1) % presets_.size();
            repaint();
        }
        else
        {
            presetIndex_ = (presetIndex_ + 1) % presets_.size();
            repaint();
        }
    }
}
