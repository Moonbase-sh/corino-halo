#include "PluginScreen.h"

#include "Branding.h"
#include "license/HaloLicenseBridge.h"

#include <cmath>

namespace halo
{
    PluginScreen::PluginScreen (HaloLicenseBridge& bridge)
        : bridge_ (bridge),
          drive_ ("Drive", "+6.2", "dB", 0.62f, ui::HaloKnob::Size::Big),
          stages_ ({ { "Preamp", true }, { "Head", true }, { "Bias", false } }),
          tone_  ("Tone", "-1.2", "dB", 0.45f, ui::HaloKnob::Size::Medium),
          mix_   ("Mix",  "70",   "%",  0.70f, ui::HaloKnob::Size::Medium),
          inMeter_  ("IN",  0.62f, -7.4f),
          outMeter_ ("OUT", 0.78f, -2.1f),
          // No text: the button is a hit area; the gear icon is painted as
          // a vector path by PluginScreen::paint() to avoid fonts that lack
          // U+2699 GEAR.
          settingsButton_ (juce::String())
    {
        addAndMakeVisible (curve_);
        addAndMakeVisible (drive_);
        addAndMakeVisible (stages_);
        addAndMakeVisible (tone_);
        addAndMakeVisible (mix_);
        addAndMakeVisible (presetSelector_);
        addAndMakeVisible (inMeter_);
        addAndMakeVisible (outMeter_);

        settingsButton_.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        settingsButton_.setColour (juce::TextButton::textColourOffId, branding::colours::creamDim);
        settingsButton_.setColour (juce::TextButton::textColourOnId,  branding::colours::cream);
        settingsButton_.onClick = [this] { handleSettings(); };
        addAndMakeVisible (settingsButton_);
    }

    PluginScreen::~PluginScreen() = default;

    void PluginScreen::paint (juce::Graphics& g)
    {
        branding::paintPlugBackground (g, getLocalBounds());

        // Header separator and footer separator.
        g.setColour (branding::colours::surfaceLine);
        g.fillRect (juce::Rectangle<int> (0, branding::headerHeight - 1, getWidth(), 1));
        g.fillRect (juce::Rectangle<int> (0, getHeight() - branding::footerHeight, getWidth(), 1));

        // Vertical divider between curve column (left) and controls column (right).
        const int dividerX = getWidth() - 280;
        g.setColour (branding::colours::surfaceLine);
        g.fillRect (juce::Rectangle<int> (dividerX, branding::headerHeight, 1,
                                          getHeight() - branding::headerHeight - branding::footerHeight));

        // ── Header content ───────────────────────────────────────────────
        auto header = juce::Rectangle<int> (0, 0, getWidth(), branding::headerHeight).reduced (16, 0);

        // Brand mark + name.
        const int markSize = 16;
        juce::Rectangle<int> markBox (header.getX(), (branding::headerHeight - markSize) / 2,
                                      markSize, markSize);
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

        // Bypass LED + "ON".
        g.setColour (branding::colours::ledOn);
        const int ledD = 8;
        const int ledX = getWidth() - 56;
        const int ledY = (branding::headerHeight - ledD) / 2;
        g.fillEllipse ((float) ledX, (float) ledY, (float) ledD, (float) ledD);
        // Soft glow.
        g.setColour (branding::colours::ledOn.withAlpha (0.45f));
        g.fillEllipse ((float) (ledX - 3), (float) (ledY - 3), (float) (ledD + 6), (float) (ledD + 6));
        g.setColour (branding::colours::ledOn);
        g.fillEllipse ((float) ledX, (float) ledY, (float) ledD, (float) ledD);

        g.setFont (juce::Font (branding::fonts::mono, 10.0f, juce::Font::plain));
        g.setColour (branding::colours::creamMuted);
        g.drawText ("ON",
                    juce::Rectangle<int> (getWidth() - 40, 0, 24, branding::headerHeight),
                    juce::Justification::centredLeft, false);

        // Gear icon, drawn over the (invisible) settings button area.
        {
            const auto r = settingsButton_.getBounds().toFloat();
            // Subtle background to make the hit target visible.
            g.setColour (branding::colours::surfaceFill);
            g.fillRoundedRectangle (r, 3.0f);
            g.setColour (branding::colours::surfaceBorder);
            g.drawRoundedRectangle (r, 3.0f, 1.0f);

            const float cx = r.getCentreX();
            const float cy = r.getCentreY();
            const float outer = 5.5f;
            const float inner = 3.8f;
            constexpr int teeth = 8;

            juce::Path gear;
            for (int i = 0; i < teeth * 2; ++i)
            {
                const float a = (float) i * juce::MathConstants<float>::twoPi / (float) (teeth * 2);
                const float rad = (i % 2 == 0) ? outer : inner;
                const float px = cx + std::cos (a) * rad;
                const float py = cy + std::sin (a) * rad;
                if (i == 0) gear.startNewSubPath (px, py);
                else        gear.lineTo (px, py);
            }
            gear.closeSubPath();

            g.setColour (branding::colours::creamDim);
            g.fillPath (gear);

            // Centre hole.
            g.setColour (branding::colours::bgBottom);
            g.fillEllipse (cx - 1.7f, cy - 1.7f, 3.4f, 3.4f);
        }
    }

    void PluginScreen::resized()
    {
        // Header layout: preset selector centred.
        const int psW = 260, psH = 24;
        presetSelector_.setBounds ((getWidth() - psW) / 2, (branding::headerHeight - psH) / 2,
                                   psW, psH);

        settingsButton_.setBounds (getWidth() - 16 - 24 - 70, (branding::headerHeight - 22) / 2, 22, 22);

        // Main body split.
        const int rightW = 280;
        auto body = juce::Rectangle<int> (0, branding::headerHeight, getWidth(),
                                          getHeight() - branding::headerHeight - branding::footerHeight);
        auto leftCol  = body.removeFromLeft (getWidth() - rightW);
        auto rightCol = body;

        // Curve panel padded inside the left column.
        curve_.setBounds (leftCol.reduced (16, 16));

        // Right column: drive (big), stages, tone+mix row.
        const int driveW = ui::HaloKnob::widthFor  (ui::HaloKnob::Size::Big);
        const int driveH = ui::HaloKnob::heightFor (ui::HaloKnob::Size::Big);
        const int medW   = ui::HaloKnob::widthFor  (ui::HaloKnob::Size::Medium);
        const int medH   = ui::HaloKnob::heightFor (ui::HaloKnob::Size::Medium);

        auto rc = rightCol.reduced (12, 12);

        int y = rc.getY() + 8;
        drive_.setBounds ((rc.getX() + (rc.getWidth() - driveW) / 2), y, driveW, driveH);
        y += driveH + 14;

        const int stagesW = 200;
        stages_.setBounds ((rc.getX() + (rc.getWidth() - stagesW) / 2), y, stagesW, 24);
        y += 24 + 14;

        const int gap = 16;
        const int rowW = medW * 2 + gap;
        const int rowX = rc.getX() + (rc.getWidth() - rowW) / 2;
        tone_.setBounds (rowX,            y, medW, medH);
        mix_ .setBounds (rowX + medW + gap, y, medW, medH);

        // Footer.
        auto footer = juce::Rectangle<int> (0, getHeight() - branding::footerHeight,
                                            getWidth(), branding::footerHeight).reduced (16, 0);
        const int meterW = 130;
        outMeter_.setBounds (footer.getRight() - meterW, footer.getY(), meterW, footer.getHeight());
        inMeter_ .setBounds (footer.getRight() - meterW * 2 - 12, footer.getY(), meterW, footer.getHeight());
    }

    void PluginScreen::handleSettings()
    {
        juce::PopupMenu menu;
        menu.addItem ("License details...", true, false,
                      [this] { if (onShowLicenseDetails) onShowLicenseDetails(); });
        menu.addItem ("Sign out (revoke activation)", true, false, [this] { bridge_.revoke(); });
        menu.addSeparator();
        menu.addItem ("HALO v1.0.0", false, false, nullptr);
        menu.addItem ("Corino  -  reference SDK build", false, false, nullptr);

        menu.showMenuAsync (juce::PopupMenu::Options()
                                .withTargetComponent (settingsButton_));
    }
}
