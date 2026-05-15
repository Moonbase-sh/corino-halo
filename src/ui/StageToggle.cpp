#include "StageToggle.h"

#include "../Branding.h"

namespace halo::ui
{
    StageToggleRow::StageToggleRow (std::initializer_list<Stage> stages)
        : stages_ (stages)
    {
        setInterceptsMouseClicks (false, false);
    }

    void StageToggleRow::paint (juce::Graphics& g)
    {
        auto bounds = getLocalBounds().toFloat().reduced (0.5f);

        // Outer frame.
        g.setColour (branding::colours::surfaceFill);
        g.fillRoundedRectangle (bounds, 3.0f);
        g.setColour (branding::colours::surfaceBorder);
        g.drawRoundedRectangle (bounds, 3.0f, 1.0f);

        const float padding = 3.0f;
        auto inner = bounds.reduced (padding);

        const int n = (int) stages_.size();
        if (n == 0) return;

        const float pillW = inner.getWidth() / (float) n;
        for (int i = 0; i < n; ++i)
        {
            auto cell = juce::Rectangle<float> (inner.getX() + (float) i * pillW,
                                                inner.getY(),
                                                pillW - 2.0f,
                                                inner.getHeight());

            if (stages_[i].on)
            {
                g.setColour (branding::colours::accentDeep.withAlpha (0.45f));
                g.fillRoundedRectangle (cell, 2.0f);
                g.setColour (branding::colours::accent.withAlpha (0.55f));
                g.drawRoundedRectangle (cell, 2.0f, 1.0f);
                g.setColour (branding::colours::accentBright);
            }
            else
            {
                g.setColour (branding::colours::creamMuted);
            }

            g.setFont (juce::Font (branding::fonts::mono, 10.0f, juce::Font::plain));
            g.drawText (stages_[i].name.toUpperCase(),
                        cell.toNearestInt(),
                        juce::Justification::centred, false);
        }
    }
}
