#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo::ui
{
    // Footer-row "IN / OUT" stat: label + tiny horizontal meter + dB value.
    // Animates slowly via Timer; purely decorative.
    class MiniMeter : public juce::Component,
                      private juce::Timer
    {
    public:
        MiniMeter (juce::String label, float startLevel01, float startDb);
        ~MiniMeter() override;

        void paint (juce::Graphics& g) override;

    private:
        void timerCallback() override;

        juce::String label_;
        float level_;
        float targetLevel_;
        float db_;
        juce::Random rng_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MiniMeter)
    };
}
