#pragma once

#include <juce_events/juce_events.h>
#include <juce_gui_basics/juce_gui_basics.h>

namespace halo
{
    class MainComponent;

    class HaloApplication : public juce::JUCEApplication
    {
    public:
        HaloApplication();
        ~HaloApplication() override;

        const juce::String getApplicationName() override;
        const juce::String getApplicationVersion() override;
        bool moreThanOneInstanceAllowed() override { return false; }

        void initialise (const juce::String& commandLine) override;
        void shutdown() override;
        void systemRequestedQuit() override;

    private:
        class MainWindow;
        std::unique_ptr<MainWindow> window_;
    };
}
