#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo
{
    // LookAndFeel that injects the bundled typefaces (Space Grotesk, JetBrains
    // Mono, Inter) and the warm palette. Component painting is mostly handled
    // by the components themselves — this class deliberately does not override
    // drawRotarySlider; HaloKnob does its own drawing.
    class HaloLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        HaloLookAndFeel();
        ~HaloLookAndFeel() override = default;

        juce::Typeface::Ptr getTypefaceForFont (const juce::Font& font) override;

    private:
        juce::Typeface::Ptr spaceGrotesk_;
        juce::Typeface::Ptr inter_;
        juce::Typeface::Ptr mono_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HaloLookAndFeel)
    };
}
