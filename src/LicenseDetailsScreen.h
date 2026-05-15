#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>

namespace halo
{
    class HaloLicenseBridge;

    // Shown when a license is active and the user opens "License details…"
    // from the settings menu. Read-only inspector with Back + Sign out.
    class LicenseDetailsScreen : public juce::Component
    {
    public:
        explicit LicenseDetailsScreen (HaloLicenseBridge& bridge);
        ~LicenseDetailsScreen() override;

        // Set by the owner.
        std::function<void()> onBack;

        void paint  (juce::Graphics& g) override;
        void resized() override;

        // Re-pulls the license from the bridge and repaints; call after any
        // state change (revoke completion, async revalidate, etc.).
        void refresh();

    private:
        struct Row { juce::String label, value; bool highlight = false; };

        void rebuildRows();
        void onSignOutClicked();

        HaloLicenseBridge& bridge_;
        std::vector<Row>   rows_;
        juce::String       trialBadge_;

        juce::TextButton backButton_     { "Back" };
        juce::TextButton signOutButton_  { "Sign out" };

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LicenseDetailsScreen)
    };
}
