#include "HaloApplication.h"

#include "Branding.h"
#include "MainComponent.h"

namespace halo
{
    class HaloApplication::MainWindow : public juce::DocumentWindow
    {
    public:
        explicit MainWindow (const juce::String& name)
            : juce::DocumentWindow (name,
                                    branding::colours::bgBottom,
                                    juce::DocumentWindow::closeButton | juce::DocumentWindow::minimiseButton)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent(), true);
            setResizable (false, false);
            centreWithSize (branding::windowWidth, branding::windowHeight);
            setVisible (true);
        }

        void closeButtonPressed() override
        {
            juce::JUCEApplication::getInstance()->systemRequestedQuit();
        }

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

    HaloApplication::HaloApplication()  = default;
    HaloApplication::~HaloApplication() = default;

    const juce::String HaloApplication::getApplicationName()    { return "HALO"; }
    const juce::String HaloApplication::getApplicationVersion() { return "1.0.0"; }

    void HaloApplication::initialise (const juce::String&)
    {
        window_ = std::make_unique<MainWindow> (getApplicationName());
    }

    void HaloApplication::shutdown()
    {
        window_.reset();
    }

    void HaloApplication::systemRequestedQuit()
    {
        quit();
    }
}
