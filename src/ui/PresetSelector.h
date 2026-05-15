#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo::ui
{
    // "◀  008 · Vocal Glow  ▾  ▶" — the header preset row.
    // Cycles a hardcoded list of preset names on click; no persistence.
    class PresetSelector : public juce::Component
    {
    public:
        PresetSelector();

        void paint (juce::Graphics& g) override;
        void resized() override;
        void mouseDown (const juce::MouseEvent& e) override;

    private:
        int presetIndex_ = 0;
        juce::StringArray presets_;
        juce::Rectangle<int> prevHit_, nextHit_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PresetSelector)
    };
}
