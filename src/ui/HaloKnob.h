#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo::ui
{
    // Decorative knob: conic-gradient arc + tick mark + label + value text.
    // No interaction — this is a visual reference, not a real control.
    class HaloKnob : public juce::Component
    {
    public:
        enum class Size { Big, Medium };

        HaloKnob (juce::String label, juce::String displayValue, juce::String unit,
                  float value01, Size size = Size::Big);

        void paint (juce::Graphics& g) override;
        void resized() override;

        // Pixel dimensions of the whole knob+labels component.
        static int widthFor  (Size size);
        static int heightFor (Size size);

    private:
        juce::String label_;
        juce::String displayValue_;
        juce::String unit_;
        float value01_;
        Size size_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HaloKnob)
    };
}
