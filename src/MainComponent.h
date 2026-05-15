#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "ActivationScreen.h"
#include "HaloLookAndFeel.h"
#include "LicenseDetailsScreen.h"
#include "PluginScreen.h"
#include "license/HaloLicenseBridge.h"

#include <memory>

namespace halo
{
    class MainComponent : public juce::Component
    {
    public:
        MainComponent();
        ~MainComponent() override;

        void resized() override;

    private:
        enum class Screen { Activation, Plugin, LicenseDetails };

        void routeScreen();
        void showScreen (Screen s);

        HaloLookAndFeel laf_;
        HaloLicenseBridge bridge_;

        std::unique_ptr<ActivationScreen>     activation_;
        std::unique_ptr<PluginScreen>         plugin_;
        std::unique_ptr<LicenseDetailsScreen> licenseDetails_;

        Screen current_ = Screen::Activation;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
    };
}
