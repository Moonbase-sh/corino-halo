#pragma once

#include <juce_graphics/juce_graphics.h>

namespace halo::branding
{
    // Window
    inline constexpr int  windowWidth  = 760;
    inline constexpr int  windowHeight = 460;
    inline constexpr int  headerHeight = 44;
    inline constexpr int  footerHeight = 28;

    // Palette (sRGB approximations of the design's oklch values)
    namespace colours
    {
        // Cream foreground (#f4efe7)
        inline const juce::Colour cream         { 0xfff4efe7 };
        inline const juce::Colour creamDim      { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.80f) };
        inline const juce::Colour creamMuted    { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.60f) };
        inline const juce::Colour creamFaint    { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.40f) };
        inline const juce::Colour creamGhost    { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.20f) };

        // Background gradient stops
        inline const juce::Colour bgTop         { 0xff14110d };
        inline const juce::Colour bgBottom      { 0xff0c0a08 };

        // Radial wash tints (warm amber, deeper umber)
        inline const juce::Colour warmGlow      { juce::Colour::fromFloatRGBA (0.78f, 0.40f, 0.18f, 0.35f) };
        inline const juce::Colour deepUmber     { juce::Colour::fromFloatRGBA (0.52f, 0.28f, 0.14f, 0.30f) };

        // HALO accent (amber, oklch(0.78 0.16 65) ≈ #f0b95a)
        inline const juce::Colour accent        { 0xfff0b95a };
        inline const juce::Colour accentBright  { 0xfff9d488 }; // oklch(0.92 0.12 75) for highlights
        inline const juce::Colour accentDeep    { 0xffb86a23 }; // oklch(0.55 0.20 35)
        inline const juce::Colour accentUmber   { 0xff3a1d09 }; // oklch(0.25 0.12 30) — bottom of the orb

        // LED green
        inline const juce::Colour ledOn         { 0xffaee05c };

        // Surface tints (panel separators)
        inline const juce::Colour surfaceLine   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.06f) };
        inline const juce::Colour surfaceFill   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.04f) };
        inline const juce::Colour surfaceBorder { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.08f) };
    }

    namespace fonts
    {
        inline const juce::String display { "Space Grotesk" };
        inline const juce::String mono    { "JetBrains Mono" };
        inline const juce::String body    { "Inter" };
    }

    // Paints the warm-dark plug background into `bounds`. Used by both screens.
    inline void paintPlugBackground (juce::Graphics& g, juce::Rectangle<int> bounds)
    {
        // Base vertical gradient.
        juce::ColourGradient base (colours::bgTop,    (float) bounds.getCentreX(), (float) bounds.getY(),
                                   colours::bgBottom, (float) bounds.getCentreX(), (float) bounds.getBottom(),
                                   false);
        g.setGradientFill (base);
        g.fillRect (bounds);

        // Two radial washes mimic the design's oklch glows.
        auto radial = [&] (float cxPct, float cyPct, juce::Colour tint, float radiusFactor)
        {
            const float cx = bounds.getX() + bounds.getWidth()  * cxPct;
            const float cy = bounds.getY() + bounds.getHeight() * cyPct;
            const float r  = std::max (bounds.getWidth(), bounds.getHeight()) * radiusFactor;
            juce::ColourGradient grad (tint, cx, cy,
                                       tint.withAlpha (0.0f), cx + r, cy, true);
            g.setGradientFill (grad);
            g.fillRect (bounds);
        };

        radial (0.30f, 1.10f, colours::warmGlow,  0.65f);
        radial (0.75f, 0.00f, colours::deepUmber, 0.55f);
    }
}
