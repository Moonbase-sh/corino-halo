#include "HaloLookAndFeel.h"

#include "Branding.h"

#include <BinaryData.h>

namespace halo
{
    HaloLookAndFeel::HaloLookAndFeel()
    {
        spaceGrotesk_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::SpaceGroteskVariable_ttf, BinaryData::SpaceGroteskVariable_ttfSize);
        inter_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::InterVariable_ttf, BinaryData::InterVariable_ttfSize);
        mono_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::JetBrainsMonoRegular_ttf, BinaryData::JetBrainsMonoRegular_ttfSize);

        setDefaultSansSerifTypeface (inter_);

        setColour (juce::ResizableWindow::backgroundColourId, branding::colours::bgBottom);
        setColour (juce::DocumentWindow::backgroundColourId,  branding::colours::bgBottom);
        setColour (juce::TextButton::buttonColourId,          branding::colours::cream);
        setColour (juce::TextButton::textColourOffId,         juce::Colour (0xff0a0907));
        setColour (juce::TextButton::textColourOnId,          juce::Colour (0xff0a0907));
        setColour (juce::Label::textColourId,                 branding::colours::cream);
    }

    juce::Typeface::Ptr HaloLookAndFeel::getTypefaceForFont (const juce::Font& font)
    {
        const auto name = font.getTypefaceName();

        if (name == branding::fonts::display) return spaceGrotesk_;
        if (name == branding::fonts::mono)    return mono_;
        if (name == branding::fonts::body)    return inter_;

        return inter_;
    }
}
