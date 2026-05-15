#include "HaloLicenseBridge.h"

#include <juce_core/juce_core.h>

namespace halo
{
    namespace
    {
        // Corino demo tenant — HALO product.
        constexpr const char* kEndpoint  = "https://corino-demo.moonbase.sh";
        constexpr const char* kProductId = "halo";
        constexpr const char* kPublicKey = R"(-----BEGIN RSA PUBLIC KEY-----
MIIBCgKCAQEAneqet9mvQJD5bXK7pn0HJPyRp7WGGoKJv3UDOr7x/EHHuE04yrtT
FqGNVn9uY5gvt+ONLuGU+JOycT8BKPqVzf5ftEBq5+n12qnLufAZmdelPnMZioQJ
OLhw/XZvdc7hzg0Coty0R28TL5AK4cXYfe/KCeqp7AENeDRhbXdVVQywVJ0PBiMU
1M/yf/S8tVJW0+02t5wkNUehNlu3SLjFbDfMzixsGf5JDbYC2rhgqBogJNe6kfoc
Hjb9s9hZ1CP8RXLrkP7tZn+D74DpSaCRLp/3Fja5AESHnldf45k4uDEVLZS6Pvrw
sIolM3PKMW4Vlm4150EvlIRoJ++oXWvQBwIDAQAB
-----END RSA PUBLIC KEY-----)";

        moonbase::licensing_options makeOptions()
        {
            moonbase::licensing_options options;
            options.endpoint   = kEndpoint;
            options.product_id = kProductId;
            options.public_key = kPublicKey;
            moonbase::juce_bridge::applyJuceMetadata (options);
            return options;
        }

        std::shared_ptr<moonbase::file_license_store> makeStore()
        {
            const auto path = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                                  .getChildFile ("Corino")
                                  .getChildFile ("HALO")
                                  .getChildFile ("license.mb")
                                  .getFullPathName()
                                  .toStdString();
            return std::make_shared<moonbase::file_license_store> (path);
        }
    }

    HaloLicenseBridge::HaloLicenseBridge()
        : unlockStatus_ (std::make_unique<moonbase::juce_bridge::MoonbaseUnlockStatus> (
              makeOptions(), makeStore()))
    {
    }

    HaloLicenseBridge::~HaloLicenseBridge()
    {
        stopTimer();
    }

    bool HaloLicenseBridge::isUnlocked() const noexcept
    {
        return static_cast<bool> (unlockStatus_->isUnlocked());
    }

    std::optional<moonbase::license> HaloLicenseBridge::currentLicense() const
    {
        return unlockStatus_->moonbaseLicense();
    }

    void HaloLicenseBridge::startup()
    {
        unlockStatus_->tryLoadStoredLicenseAsync ([this] (auto) { notifyState(); });
        notifyState();
    }

    void HaloLicenseBridge::beginActivation()
    {
        try
        {
            const auto url = unlockStatus_->beginActivation();
            url.launchInDefaultBrowser();
            activationInProgress_ = true;
            startTimer (1000);
            notifyStatus ("Waiting for activation in your browser...");
        }
        catch (const std::exception& ex)
        {
            activationInProgress_ = false;
            stopTimer();
            notifyStatus (juce::String ("Activation failed: ") + ex.what());
        }
    }

    void HaloLicenseBridge::cancelActivation()
    {
        activationInProgress_ = false;
        stopTimer();
        notifyStatus ({});
    }

    void HaloLicenseBridge::timerCallback()
    {
        try
        {
            if (unlockStatus_->pollPendingActivation())
            {
                activationInProgress_ = false;
                stopTimer();
                notifyStatus ({});
                notifyState();
            }
        }
        catch (const std::exception& ex)
        {
            activationInProgress_ = false;
            stopTimer();
            notifyStatus (juce::String ("Activation failed: ") + ex.what());
        }
    }

    void HaloLicenseBridge::revoke()
    {
        notifyStatus ("Revoking...");
        unlockStatus_->revokeActivationAsync ([this] (auto outcome)
        {
            using O = moonbase::juce_bridge::MoonbaseUnlockStatus::RevokeOutcome;
            switch (outcome)
            {
                case O::NotRevokable:
                    unlockStatus_->clearLicense();
                    notifyStatus ({});
                    break;
                case O::Unreachable:
                    notifyStatus ("Could not reach Moonbase. Try again when online.");
                    break;
                case O::Revoked:
                case O::NoLicense:
                    notifyStatus ({});
                    break;
            }
            notifyState();
        });
    }

    void HaloLicenseBridge::notifyState()
    {
        if (onStateChange)
            onStateChange();
    }

    void HaloLicenseBridge::notifyStatus (const juce::String& message)
    {
        if (onActivationStatus)
            onActivationStatus (message);
    }
}
