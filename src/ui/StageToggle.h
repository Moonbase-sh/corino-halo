#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <initializer_list>
#include <vector>

namespace halo::ui
{
    // A row of small pill toggles ("PREAMP / HEAD / BIAS"). Decorative — no
    // interaction; the active state is fixed by ctor args matching the design.
    class StageToggleRow : public juce::Component
    {
    public:
        struct Stage { juce::String name; bool on; };

        StageToggleRow (std::initializer_list<Stage> stages);

        void paint (juce::Graphics& g) override;

        static constexpr int rowHeight = 28;

    private:
        std::vector<Stage> stages_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StageToggleRow)
    };
}
