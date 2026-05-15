#pragma once

#include "MoonbaseJuceBridge.h"

#include <juce_core/juce_core.h>

#include <functional>
#include <memory>
#include <optional>

namespace halo
{
    // Owns the Moonbase unlock-status bridge and the activation polling timer.
    //
    // Wraps the demo endpoint config so the rest of the app doesn't see the
    // public key, store path, or pollPendingActivation timer. Notifies a single
    // state-change listener whenever isUnlocked() flips or the activation flow
    // resolves.
    class HaloLicenseBridge : private juce::Timer
    {
    public:
        using StateCallback = std::function<void()>;

        HaloLicenseBridge();
        ~HaloLicenseBridge() override;

        // The owner re-routes screens based on this.
        bool isUnlocked() const noexcept;

        // Optional details about the validated license (e.g. issued_to.email).
        std::optional<moonbase::license> currentLicense() const;

        // Called on the message thread whenever the unlocked state may have
        // changed. Assign or clear directly.
        StateCallback onStateChange;

        // Optional callback for the activation flow:
        //  - status messages ("Waiting for activation…", "Activation failed: …")
        //  - whether a flow is currently in progress (controls UI)
        std::function<void (juce::String)> onActivationStatus;
        bool isActivationInProgress() const noexcept { return activationInProgress_; }

        // Optimistic startup load. Calls the state callback once the local
        // check resolves and again when the online check completes.
        void startup();

        // Kicks off the browser activation flow. Returns false if the URL
        // couldn't be opened.
        void beginActivation();

        // Stops the polling timer without modifying any persisted state.
        void cancelActivation();

        // Revokes the current activation on the server and clears the local
        // license. Reports outcome via onActivationStatus.
        void revoke();

    private:
        void timerCallback() override;
        void notifyState();
        void notifyStatus (const juce::String& message);

        std::unique_ptr<moonbase::juce_bridge::MoonbaseUnlockStatus> unlockStatus_;

        StateCallback stateChange_;
        bool activationInProgress_ = false;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HaloLicenseBridge)
    };
}
