#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace halo
{
    class HaloLicenseBridge;

    class ActivationScreen : public juce::Component
    {
    public:
        explicit ActivationScreen (HaloLicenseBridge& bridge);
        ~ActivationScreen() override;

        void paint  (juce::Graphics& g) override;
        void resized() override;

        // Called by the owner when the activation status text changes.
        void setStatusMessage (juce::String message);
        void refreshFromBridge();

    private:
        struct GlowMark : public juce::Component, private juce::Timer
        {
            GlowMark();
            ~GlowMark() override;
            void paint (juce::Graphics& g) override;
        private:
            void timerCallback() override;
            float startMs_ = 0.0f;
        };

        HaloLicenseBridge& bridge_;

        GlowMark             mark_;
        juce::Rectangle<int> markBounds_; // populated in resized(), read in paint() for layout
        juce::Label          statusLabel_;
        juce::TextButton     activateButton_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ActivationScreen)
    };
}
