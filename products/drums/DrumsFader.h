#pragma once
#include "Tokens.h"
#include "DrumsVisual.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace vox::drums {
// Paint only: native Slider interaction and APVTS gesture behavior are retained.
class DrumsFader final : public juce::Slider {
public:
    DrumsFader()
    {
        setSliderStyle (juce::Slider::LinearVertical);
        setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        setWantsKeyboardFocus (true);
    }
    void paint (juce::Graphics& g) override
    {
        const auto bounds = getLookAndFeel().getSliderLayout (*this).sliderBounds.toFloat();
        if (bounds.isEmpty()) return;
        const float alpha = isEnabled() ? 1.0f : 0.4f;
        const float x = bounds.getCentreX();
        const auto well = juce::Rectangle<float> (x - 2.5f, bounds.getY() + 6, 5, juce::jmax (0.0f, bounds.getHeight() - 12));
        g.setColour (juce::Colour (0xff373d49).withAlpha (alpha)); g.fillRoundedRectangle (well.expanded (1), 3);
        g.setColour (juce::Colour (0xff0c0e13).withAlpha (alpha)); g.fillRoundedRectangle (well, 2);
        const float position = juce::jlimit (well.getY(), well.getBottom(), getPositionOfValue (getValue()));
        g.setColour (visual::accent.withAlpha (0.65f * alpha));
        g.fillRoundedRectangle (well.withY (position).withHeight (well.getBottom() - position).reduced (1.0f, 0), 1.0f);
        g.setColour (juce::Colour (0xff59616f).withAlpha (alpha));
        for (float y = well.getBottom(); y >= well.getY(); y -= 7.0f)
            g.drawHorizontalLine (juce::roundToInt (y), x - 13.0f, x - 8.0f);
        auto cap = juce::Rectangle<float> (18, 11).withCentre ({ x, position });
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff8a9199).withAlpha (alpha), cap.getTopLeft(),
                                                juce::Colour (0xff3e424c).withAlpha (alpha), cap.getBottomLeft(), false));
        g.fillRoundedRectangle (cap, 2);
        g.setColour (juce::Colour (0xff0e1117).withAlpha (alpha)); g.drawRoundedRectangle (cap, 2, 1.0f);
        g.setColour (juce::Colour (0xffe1e5eb).withAlpha (alpha));
        g.drawHorizontalLine (juce::roundToInt (position), cap.getX() + 2, cap.getRight() - 2);
        if (hasKeyboardFocus (true)) { g.setColour (visual::accent); g.drawRoundedRectangle (cap.expanded (2), 3, 1); }
    }
};
} // namespace vox::drums
