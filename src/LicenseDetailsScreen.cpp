#include "LicenseDetailsScreen.h"

#include "Branding.h"
#include "license/HaloLicenseBridge.h"

#include <chrono>

namespace halo
{
    namespace
    {
        juce::String formatTimestamp (std::chrono::system_clock::time_point tp)
        {
            if (tp.time_since_epoch().count() == 0)
                return "-";
            const auto ms = std::chrono::duration_cast<std::chrono::milliseconds> (
                                tp.time_since_epoch()).count();
            return juce::Time ((juce::int64) ms).toString (true, true);
        }
    }

    LicenseDetailsScreen::LicenseDetailsScreen (HaloLicenseBridge& bridge)
        : bridge_ (bridge)
    {
        backButton_.onClick = [this] { if (onBack) onBack(); };
        backButton_.setColour (juce::TextButton::buttonColourId,   branding::colours::surfaceFill);
        backButton_.setColour (juce::TextButton::textColourOffId,  branding::colours::cream);
        addAndMakeVisible (backButton_);

        signOutButton_.onClick = [this] { onSignOutClicked(); };
        signOutButton_.setColour (juce::TextButton::buttonColourId,  branding::colours::cream);
        signOutButton_.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff0a0907));
        addAndMakeVisible (signOutButton_);

        rebuildRows();
    }

    LicenseDetailsScreen::~LicenseDetailsScreen() = default;

    void LicenseDetailsScreen::refresh()
    {
        rebuildRows();
        repaint();
    }

    void LicenseDetailsScreen::onSignOutClicked()
    {
        signOutButton_.setEnabled (false);
        signOutButton_.setButtonText ("Signing out...");
        bridge_.revoke();
        // Owner watches isUnlocked() and routes back to ActivationScreen.
    }

    void LicenseDetailsScreen::rebuildRows()
    {
        rows_.clear();
        trialBadge_.clear();

        const auto license = bridge_.currentLicense();
        if (! license)
        {
            rows_.push_back ({ "Status", "No active license" });
            return;
        }

        const auto& l = *license;

        // Identity.
        const juce::String email = juce::String (l.issued_to.email);
        const juce::String name  = juce::String (l.issued_to.name);
        if (name.isNotEmpty())
            rows_.push_back ({ "Licensed to", name + "  <" + email + ">", true });
        else
            rows_.push_back ({ "Licensed to", email, true });

        // Product.
        const juce::String product = juce::String (l.licensed_product.name);
        if (product.isNotEmpty())
            rows_.push_back ({ "Product", product });

        // Activation method.
        rows_.push_back ({ "Activation",
                           l.method == moonbase::activation_method::offline ? "Offline" : "Online" });

        // Timestamps.
        rows_.push_back ({ "Issued",       formatTimestamp (l.issued_at) });
        rows_.push_back ({ "Last checked", formatTimestamp (l.validated_at) });
        rows_.push_back ({ "Expires",      l.expires_at ? formatTimestamp (*l.expires_at)
                                                        : juce::String ("Never") });

        // IDs (truncated for readability).
        auto trunc = [] (const std::string& s, int n = 18)
        {
            juce::String full (s);
            if (full.length() <= n) return full;
            return full.substring (0, n / 2) + "..." + full.substring (full.length() - n / 2);
        };
        if (! l.activation_id.empty())
            rows_.push_back ({ "Activation ID", trunc (l.activation_id, 22) });

        if (l.trial)
            trialBadge_ = "TRIAL";
    }

    void LicenseDetailsScreen::paint (juce::Graphics& g)
    {
        branding::paintPlugBackground (g, getLocalBounds());

        // Header chrome.
        auto bounds = getLocalBounds();
        auto header = bounds.removeFromTop (branding::headerHeight);

        g.setColour (branding::colours::surfaceLine);
        g.fillRect (juce::Rectangle<int> (0, header.getBottom() - 1, getWidth(), 1));

        // Brand mark + name.
        const int markSize = 16;
        juce::Rectangle<int> markBox (16, (header.getHeight() - markSize) / 2, markSize, markSize);
        juce::ColourGradient mini (branding::colours::accentBright,
                                   (float) markBox.getCentreX() - 4.0f, (float) markBox.getCentreY() - 4.0f,
                                   branding::colours::accentDeep,
                                   (float) markBox.getCentreX() + 4.0f, (float) markBox.getCentreY() + 4.0f,
                                   true);
        g.setGradientFill (mini);
        g.fillEllipse (markBox.toFloat());
        g.setColour (juce::Colours::white.withAlpha (0.15f));
        g.drawEllipse (markBox.toFloat(), 1.0f);

        g.setColour (branding::colours::cream);
        g.setFont (juce::Font (branding::fonts::display, 14.0f, juce::Font::plain));
        g.drawText ("HALO",
                    juce::Rectangle<int> (markBox.getRight() + 10, 0, 50, branding::headerHeight),
                    juce::Justification::centredLeft, false);
        g.setFont (juce::Font (branding::fonts::mono, 9.5f, juce::Font::plain));
        g.setColour (branding::colours::creamFaint);
        g.drawText ("CORINO",
                    juce::Rectangle<int> (markBox.getRight() + 60, 0, 90, branding::headerHeight),
                    juce::Justification::centredLeft, false);

        // Centered title in header.
        g.setColour (branding::colours::creamDim);
        g.setFont (juce::Font (branding::fonts::mono, 11.0f, juce::Font::plain));
        g.drawText ("LICENSE DETAILS", header, juce::Justification::centred, false);

        // Footer separator (purely visual symmetry with PluginScreen).
        g.setColour (branding::colours::surfaceLine);
        g.fillRect (juce::Rectangle<int> (0, getHeight() - branding::footerHeight, getWidth(), 1));

        // Body content.
        auto body = juce::Rectangle<int> (0, branding::headerHeight, getWidth(),
                                          getHeight() - branding::headerHeight - branding::footerHeight)
                        .reduced (48, 24);

        // Optional trial badge in top-right of body.
        if (trialBadge_.isNotEmpty())
        {
            auto pill = juce::Rectangle<float> (body.getRight() - 52.0f, body.getY() + 2.0f, 52.0f, 18.0f);
            g.setColour (branding::colours::accentDeep.withAlpha (0.45f));
            g.fillRoundedRectangle (pill, 9.0f);
            g.setColour (branding::colours::accent.withAlpha (0.55f));
            g.drawRoundedRectangle (pill, 9.0f, 1.0f);
            g.setColour (branding::colours::accentBright);
            g.setFont (juce::Font (branding::fonts::mono, 9.5f, juce::Font::plain));
            g.drawText (trialBadge_, pill.toNearestInt(), juce::Justification::centred, false);
        }

        // Rows: label (left, mono dim) + value (right, display).
        const int labelW = 130;
        const int rowH = 30;
        int y = body.getY() + 16;

        for (const auto& row : rows_)
        {
            g.setFont (juce::Font (branding::fonts::mono, 10.0f, juce::Font::plain));
            g.setColour (branding::colours::creamFaint);
            g.drawText (row.label.toUpperCase(),
                        juce::Rectangle<int> (body.getX(), y, labelW, rowH),
                        juce::Justification::centredLeft, false);

            g.setFont (juce::Font (branding::fonts::body,
                                   row.highlight ? 15.0f : 13.0f,
                                   juce::Font::plain));
            g.setColour (row.highlight ? branding::colours::cream : branding::colours::creamDim);
            g.drawText (row.value,
                        juce::Rectangle<int> (body.getX() + labelW, y,
                                              body.getWidth() - labelW, rowH),
                        juce::Justification::centredLeft, false);

            // Subtle divider.
            g.setColour (branding::colours::surfaceLine);
            g.fillRect (juce::Rectangle<int> (body.getX(), y + rowH - 1, body.getWidth(), 1));

            y += rowH;
        }
    }

    void LicenseDetailsScreen::resized()
    {
        // Action buttons sit in the footer.
        auto footer = juce::Rectangle<int> (0, getHeight() - branding::footerHeight - 36,
                                            getWidth(), 32).reduced (48, 0);

        const int btnW = 120;
        backButton_.setBounds (footer.getX(), footer.getY(), btnW, footer.getHeight());
        signOutButton_.setBounds (footer.getRight() - btnW, footer.getY(), btnW, footer.getHeight());
    }
}
