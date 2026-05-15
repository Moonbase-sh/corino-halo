#include "ActivationScreen.h"

#include "Branding.h"
#include "license/HaloLicenseBridge.h"

#include <cmath>

namespace halo
{
    namespace
    {
        // The four design constants for the activation mark, matched 1:1 to
        // the source Corino Plugins.html mockup.
        constexpr float kOrbDiameter   = 64.0f;
        constexpr float kRing1Inset    = 12.0f;   // CSS .ring { inset: -12px }
        constexpr float kRing2Inset    = 24.0f;   // CSS .ring.r2 { inset: -24px }
        constexpr float kRingPeriodMs  = 2200.0f; // animation: 2.2s
        constexpr float kRing2DelayMs  = 600.0f;  // .r2 { animation-delay: 0.6s }
        constexpr float kRingScaleMin  = 0.95f;
        constexpr float kRingScaleMax  = 1.15f;
        constexpr float kRingPeakAlpha = 0.60f;

        // Centre-stack layout (shared between paint() and resized()).
        constexpr int kMetaHeight    = 14;
        constexpr int kMarkBoxSize   = 112;       // 64px orb + room for the rings to scale out
        constexpr int kOrbCanvasSize = 240;       // GlowMark component bounds — bigger than kMarkBoxSize
                                                  // so the soft outer glow fades to fully-transparent
                                                  // BEFORE hitting the component's clipping rect (otherwise
                                                  // the rect's edge crops the gradient and shows up as a
                                                  // visible lighter square in the parent background).
        constexpr int kHeadHeight    = 40;
        constexpr int kDescHeight    = 56;
        constexpr int kButtonHeight  = 42;
        constexpr int kButtonWidth   = 180;
        constexpr int kStatusHeight  = 16;
        constexpr int kGapMetaMark   = 8;
        constexpr int kGapMarkHead   = 16;
        constexpr int kGapHeadDesc   = 12;
        constexpr int kGapDescBtn    = 22;
        constexpr int kGapBtnStatus  = 12;
        constexpr int kStackHeight   = kMetaHeight + kGapMetaMark
                                     + kMarkBoxSize + kGapMarkHead
                                     + kHeadHeight + kGapHeadDesc
                                     + kDescHeight + kGapDescBtn
                                     + kButtonHeight + kGapBtnStatus
                                     + kStatusHeight;

        // Construct a juce::Font via FontOptions (the deprecation-free path
        // in JUCE 8) — visual height in pixels.
        juce::Font makeFont (const juce::String& family, float heightPx)
        {
            return juce::Font (juce::FontOptions (family, heightPx, juce::Font::plain));
        }
    }

    // ── Glow mark ────────────────────────────────────────────────────────
    ActivationScreen::GlowMark::GlowMark()
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (60);
        startMs_ = (float) juce::Time::getMillisecondCounterHiRes();
    }
    ActivationScreen::GlowMark::~GlowMark() { stopTimer(); }

    void ActivationScreen::GlowMark::timerCallback()
    {
        repaint();
    }

    void ActivationScreen::GlowMark::paint (juce::Graphics& g)
    {
        const auto b = getLocalBounds().toFloat();
        const auto centre = b.getCentre();
        const float r = kOrbDiameter * 0.5f;

        const float nowMs = (float) juce::Time::getMillisecondCounterHiRes() - startMs_;

        // ── 1) Outer glow halo (CSS: box-shadow 0 0 60px 8px) ─────────────
        // Two stacked radial fills approximate the soft falloff a Gaussian
        // box-shadow gives. The outer one is wide and faint, the inner one
        // is tight and saturated.
        {
            const float wideR = r * 3.6f;
            juce::ColourGradient wide (
                branding::colours::accent.withAlpha (0.32f),  centre.x, centre.y,
                branding::colours::accent.withAlpha (0.0f),   centre.x + wideR, centre.y,
                /*radial*/ true);
            wide.addColour (0.45, branding::colours::accent.withAlpha (0.10f));
            g.setGradientFill (wide);
            g.fillEllipse (centre.x - wideR, centre.y - wideR, wideR * 2.0f, wideR * 2.0f);
        }
        {
            const float tightR = r * 1.6f;
            juce::ColourGradient tight (
                branding::colours::accentBright.withAlpha (0.35f), centre.x, centre.y,
                branding::colours::accentBright.withAlpha (0.0f),  centre.x + tightR, centre.y,
                true);
            g.setGradientFill (tight);
            g.fillEllipse (centre.x - tightR, centre.y - tightR, tightR * 2.0f, tightR * 2.0f);
        }

        // ── 2) Pulsing rings ──────────────────────────────────────────────
        // Mirror the CSS @keyframes pulseRing literally:
        //   0%   → scale 0.95, opacity 0
        //   50%  → opacity 0.6
        //   100% → scale 1.15, opacity 0
        auto drawRing = [&] (float baseInset, float delayMs)
        {
            float t = std::fmod ((nowMs - delayMs + kRingPeriodMs * 4.0f) / kRingPeriodMs, 1.0f);
            if (t < 0.0f) t += 1.0f;

            const float scale = kRingScaleMin + (kRingScaleMax - kRingScaleMin) * t;
            // Triangular opacity curve: 0 at t=0, peak at t=0.5, 0 at t=1.
            const float alpha = kRingPeakAlpha * (1.0f - std::abs (t * 2.0f - 1.0f));

            const float ringR = (r + baseInset) * scale;
            g.setColour (juce::Colours::white.withAlpha (alpha * 0.5f)); // CSS border = #ffffff20
            g.drawEllipse (centre.x - ringR, centre.y - ringR, ringR * 2.0f, ringR * 2.0f, 1.0f);
        };
        drawRing (kRing1Inset, 0.0f);
        drawRing (kRing2Inset, kRing2DelayMs);

        // ── 3) Orb body — 4-stop radial gradient ──────────────────────────
        // CSS: radial-gradient(circle at 35% 35%,
        //        oklch(0.92 0.12 75)  0%,
        //        oklch(0.78 0.18 60) 35%,
        //        oklch(0.55 0.20 35) 70%,
        //        oklch(0.25 0.12 30) 100%)
        const float hX = centre.x - r * 0.30f;  // highlight centre offset (NW)
        const float hY = centre.y - r * 0.30f;
        const float rimX = centre.x + r * 0.95f;
        const float rimY = centre.y + r * 0.95f;
        juce::ColourGradient orb (
            branding::colours::accentBright, hX, hY,
            branding::colours::accentUmber,  rimX, rimY,
            true);
        orb.addColour (0.35, branding::colours::accent);
        orb.addColour (0.70, branding::colours::accentDeep);
        g.setGradientFill (orb);
        g.fillEllipse (centre.x - r, centre.y - r, r * 2.0f, r * 2.0f);

        // ── 4) Tiny specular highlight (CSS-equivalent inner light) ───────
        {
            const float specR = r * 0.55f;
            juce::ColourGradient spec (
                juce::Colours::white.withAlpha (0.40f),    hX, hY,
                juce::Colours::white.withAlpha (0.0f),     hX + specR, hY,
                true);
            g.setGradientFill (spec);
            g.fillEllipse (centre.x - r, centre.y - r, r * 2.0f, r * 2.0f);
        }
    }

    // ── ActivationScreen ────────────────────────────────────────────────
    ActivationScreen::ActivationScreen (HaloLicenseBridge& bridge)
        : bridge_ (bridge),
          activateButton_ ("Activate")
    {
        addAndMakeVisible (mark_);

        statusLabel_.setJustificationType (juce::Justification::centred);
        statusLabel_.setColour (juce::Label::textColourId, branding::colours::creamMuted);
        statusLabel_.setFont (makeFont (branding::fonts::mono, 11.0f));
        addAndMakeVisible (statusLabel_);

        activateButton_.setColour (juce::TextButton::buttonColourId,   branding::colours::cream);
        activateButton_.setColour (juce::TextButton::buttonOnColourId, branding::colours::cream);
        activateButton_.setColour (juce::TextButton::textColourOffId,  juce::Colour (0xff0a0907));
        activateButton_.setColour (juce::TextButton::textColourOnId,   juce::Colour (0xff0a0907));
        activateButton_.onClick = [this]
        {
            if (bridge_.isActivationInProgress())
                bridge_.cancelActivation();
            else
                bridge_.beginActivation();
            refreshFromBridge();
        };
        addAndMakeVisible (activateButton_);

        refreshFromBridge();
    }

    ActivationScreen::~ActivationScreen() = default;

    void ActivationScreen::paint (juce::Graphics& g)
    {
        branding::paintPlugBackground (g, getLocalBounds());

        // ── Header chrome ───────────────────────────────────────────────
        auto bounds = getLocalBounds();
        auto header = bounds.removeFromTop (branding::headerHeight);

        g.setColour (branding::colours::surfaceLine);
        g.fillRect (juce::Rectangle<int> (0, header.getBottom() - 1, getWidth(), 1));

        // Brand mark (left, 16px circle with conic-ish gradient + cream dot).
        const int markSize = 16;
        juce::Rectangle<int> markBox (16, (header.getHeight() - markSize) / 2,
                                      markSize, markSize);
        {
            juce::ColourGradient mini (branding::colours::accentBright,
                                       (float) markBox.getCentreX() - 5.0f,
                                       (float) markBox.getCentreY() - 5.0f,
                                       branding::colours::accentDeep,
                                       (float) markBox.getCentreX() + 5.0f,
                                       (float) markBox.getCentreY() + 5.0f,
                                       true);
            g.setGradientFill (mini);
            g.fillEllipse (markBox.toFloat());
            // CSS adds a small cream pip via `radial-gradient(... #f4efe7 16%, transparent 17%)`.
            const float dotD = 3.0f;
            g.setColour (branding::colours::cream);
            g.fillEllipse ((float) markBox.getCentreX() - dotD * 0.5f - 2.0f,
                           (float) markBox.getCentreY() - dotD * 0.5f - 2.0f,
                           dotD, dotD);
            g.setColour (juce::Colours::white.withAlpha (0.20f));
            g.drawEllipse (markBox.toFloat(), 1.0f);
        }

        // Brand wordmark.
        g.setColour (branding::colours::cream);
        g.setFont (makeFont (branding::fonts::display, 14.0f));
        g.drawText ("HALO",
                    juce::Rectangle<int> (markBox.getRight() + 10, 0, 50, branding::headerHeight),
                    juce::Justification::centredLeft, false);

        g.setFont (makeFont (branding::fonts::mono, 9.5f));
        g.setColour (branding::colours::creamFaint);
        g.drawText ("CORINO",
                    juce::Rectangle<int> (markBox.getRight() + 60, 0, 90, branding::headerHeight),
                    juce::Justification::centredLeft, false);

        // OFFLINE pill (right): "•  OFFLINE", with the bullet drawn as a circle.
        g.setColour (branding::colours::creamFaint);
        g.setFont (makeFont (branding::fonts::mono, 10.0f));
        const auto offlineBox = juce::Rectangle<int> (getWidth() - 100, 0, 84, branding::headerHeight);
        g.drawText ("OFFLINE", offlineBox, juce::Justification::centredRight, false);

        const float dotD = 6.0f;
        const float dotY = (float) offlineBox.getCentreY() - dotD * 0.5f;
        const float dotX = (float) (offlineBox.getRight() - 56);
        g.setColour (branding::colours::creamGhost);
        g.fillEllipse (dotX, dotY, dotD, dotD);

        // ── Centre stack typography (paint-time so we get word wrap +
        // multi-line layout without juce::Label limitations) ────────────
        bounds.removeFromBottom (branding::footerHeight);
        const int contentW = juce::jmin (bounds.getWidth() - 96, 480);
        auto content = bounds.withSizeKeepingCentre (contentW, bounds.getHeight());

        // Meta line above the orb — JetBrains Mono 10px, dim, tracking.
        const auto metaBox = juce::Rectangle<int> (content.getX(),
                                                   markBounds_.getY() - kGapMetaMark - kMetaHeight,
                                                   content.getWidth(), kMetaHeight);
        {
            juce::AttributedString meta;
            meta.setJustification (juce::Justification::centred);
            meta.append ("v1.0.0   HARMONIC SATURATOR   UNREGISTERED",
                         makeFont (branding::fonts::mono, 10.0f),
                         branding::colours::creamFaint);
            meta.draw (g, metaBox.toFloat());
        }

        // Headline — Space Grotesk display, 32px, centred.
        const auto headlineBox = juce::Rectangle<int> (content.getX(),
                                                       markBounds_.getBottom() + kGapMarkHead,
                                                       content.getWidth(), kHeadHeight);
        {
            juce::AttributedString head;
            head.setJustification (juce::Justification::centred);
            head.append ("Activate HALO",
                         makeFont (branding::fonts::display, 32.0f),
                         branding::colours::cream);
            head.draw (g, headlineBox.toFloat());
        }

        // Description — Inter 13px, word-wrapped, centred, line-height ≈ 1.5.
        const auto descBox = juce::Rectangle<int> (content.getX(),
                                                   headlineBox.getBottom() + kGapHeadDesc,
                                                   content.getWidth(), kDescHeight);
        {
            juce::AttributedString desc;
            desc.setJustification (juce::Justification::centred);
            desc.setLineSpacing (4.0f);
            desc.setWordWrap (juce::AttributedString::byWord);
            desc.append (
                "Sign in to your Corino account to unlock HALO on this machine. "
                "Activation takes a few seconds and works offline after.",
                makeFont (branding::fonts::body, 13.0f),
                branding::colours::creamDim);
            desc.draw (g, descBox.toFloat());
        }
    }

    void ActivationScreen::resized()
    {
        auto bounds = getLocalBounds();
        bounds.removeFromTop (branding::headerHeight);
        bounds.removeFromBottom (branding::footerHeight);

        // The whole centre stack is vertically centred. Layout flows:
        //   meta → mark → headline → description → button → status
        // The meta + headline + description are painted directly in paint();
        // we only place the mark, button, and status here.
        int y = bounds.getCentreY() - kStackHeight / 2;
        const int x = bounds.getCentreX();

        y += kMetaHeight + kGapMetaMark;
        // markBounds_ tracks the *visual* orb+rings extent and is what the
        // meta/headline use to anchor themselves. The underlying GlowMark
        // component is much larger (kOrbCanvasSize) so the soft outer glow
        // has room to fade out before being clipped.
        markBounds_ = { x - kMarkBoxSize / 2, y, kMarkBoxSize, kMarkBoxSize };
        const int canvasPad = (kOrbCanvasSize - kMarkBoxSize) / 2;
        mark_.setBounds (markBounds_.expanded (canvasPad));
        y += kMarkBoxSize + kGapMarkHead;

        // headline + description are painted, just reserve their space.
        y += kHeadHeight + kGapHeadDesc;
        y += kDescHeight + kGapDescBtn;

        activateButton_.setBounds (x - kButtonWidth / 2, y, kButtonWidth, kButtonHeight);
        y += kButtonHeight + kGapBtnStatus;

        const int contentW = juce::jmin (bounds.getWidth() - 96, 480);
        statusLabel_.setBounds (x - contentW / 2, y, contentW, kStatusHeight);
    }

    void ActivationScreen::setStatusMessage (juce::String message)
    {
        statusLabel_.setText (message, juce::dontSendNotification);
    }

    void ActivationScreen::refreshFromBridge()
    {
        activateButton_.setButtonText (bridge_.isActivationInProgress() ? "Cancel" : "Activate");
    }
}
