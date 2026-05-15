#include "MainComponent.h"

#include "Branding.h"

namespace halo
{
    MainComponent::MainComponent()
    {
        juce::LookAndFeel::setDefaultLookAndFeel (&laf_);

        activation_ = std::make_unique<ActivationScreen> (bridge_);
        addAndMakeVisible (*activation_);

        bridge_.onStateChange = [this] { routeScreen(); };
        bridge_.onActivationStatus = [this] (juce::String message)
        {
            if (activation_ != nullptr)
            {
                activation_->setStatusMessage (message);
                activation_->refreshFromBridge();
            }
        };

        bridge_.startup();

        setSize (branding::windowWidth, branding::windowHeight);
    }

    MainComponent::~MainComponent()
    {
        bridge_.onStateChange      = nullptr;
        bridge_.onActivationStatus = nullptr;
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

    void MainComponent::resized()
    {
        auto bounds = getLocalBounds();
        if (activation_)     activation_    ->setBounds (bounds);
        if (plugin_)         plugin_        ->setBounds (bounds);
        if (licenseDetails_) licenseDetails_->setBounds (bounds);
    }

    void MainComponent::routeScreen()
    {
        if (! bridge_.isUnlocked())
        {
            showScreen (Screen::Activation);
            return;
        }

        // Unlocked: stay on whichever unlocked-screen we were on, defaulting
        // to the plugin UI on first unlock. If the user was on LicenseDetails
        // and then revoke fails / re-validates, refresh the displayed data.
        if (current_ == Screen::LicenseDetails && licenseDetails_)
            licenseDetails_->refresh();
        else
            showScreen (Screen::Plugin);
    }

    void MainComponent::showScreen (Screen s)
    {
        current_ = s;

        const bool wantActivation = (s == Screen::Activation);
        const bool wantPlugin     = (s == Screen::Plugin);
        const bool wantLicense    = (s == Screen::LicenseDetails);

        if (wantActivation)
        {
            plugin_.reset();
            licenseDetails_.reset();
            activation_->setVisible (true);
            activation_->refreshFromBridge();
        }
        else if (wantPlugin)
        {
            activation_->setVisible (false);
            licenseDetails_.reset();
            if (! plugin_)
            {
                plugin_ = std::make_unique<PluginScreen> (bridge_);
                plugin_->onShowLicenseDetails = [this] { showScreen (Screen::LicenseDetails); };
                addAndMakeVisible (*plugin_);
                plugin_->setBounds (getLocalBounds());
            }
            else
            {
                plugin_->setVisible (true);
            }
        }
        else if (wantLicense)
        {
            if (plugin_) plugin_->setVisible (false);
            activation_->setVisible (false);
            if (! licenseDetails_)
            {
                licenseDetails_ = std::make_unique<LicenseDetailsScreen> (bridge_);
                licenseDetails_->onBack = [this] { showScreen (Screen::Plugin); };
                addAndMakeVisible (*licenseDetails_);
                licenseDetails_->setBounds (getLocalBounds());
            }
            else
            {
                licenseDetails_->refresh();
                licenseDetails_->setVisible (true);
            }
        }
    }
}
