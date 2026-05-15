#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "ui/HaloKnob.h"
#include "ui/MiniMeter.h"
#include "ui/PresetSelector.h"
#include "ui/StageToggle.h"
#include "ui/TransferCurve.h"

#include <functional>
#include <memory>

namespace halo
{
    class HaloLicenseBridge;

    class PluginScreen : public juce::Component
    {
    public:
        explicit PluginScreen (HaloLicenseBridge& bridge);
        ~PluginScreen() override;

        // Called when the user picks "License details…" from the cog menu.
        // MainComponent routes to LicenseDetailsScreen.
        std::function<void()> onShowLicenseDetails;

        void paint  (juce::Graphics& g) override;
        void resized() override;

    private:
        void handleSettings();

        HaloLicenseBridge& bridge_;

        ui::TransferCurve  curve_;
        ui::HaloKnob       drive_;
        ui::StageToggleRow stages_;
        ui::HaloKnob       tone_;
        ui::HaloKnob       mix_;

        ui::PresetSelector presetSelector_;
        ui::MiniMeter      inMeter_;
        ui::MiniMeter      outMeter_;

        juce::TextButton settingsButton_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginScreen)
    };
}
