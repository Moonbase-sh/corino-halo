#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo::ui
{
    // Decorative transfer-function panel: grid + identity diagonal + tanh
    // curve + a moving glow dot that traces the curve.
    class TransferCurve : public juce::Component,
                          private juce::Timer
    {
    public:
        TransferCurve();
        ~TransferCurve() override;

        void paint (juce::Graphics& g) override;

    private:
        void timerCallback() override;

        float dotX_ = 0.7f;     // 0..1, the position along the curve
        float dotDir_ = 0.005f; // per-tick drift
        float drive_ = 0.62f;   // matches the design

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransferCurve)
    };
}
