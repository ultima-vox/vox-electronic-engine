#pragma once

// Drums-only application of the approved #160 workbench palette. The shared
// VOX look remains unchanged for the other products.
#include "VoxComponents.h"
#include "VoxLookAndFeel.h"

namespace vox::drums {
namespace visual {
inline const juce::Colour background { 0xff11141b };
inline const juce::Colour panel { 0xff191d26 };
inline const juce::Colour raised { 0xff242a34 };
inline const juce::Colour border { 0xff38414e };
inline const juce::Colour accent { 0xffffc474 };
inline const juce::Colour text { 0xffe8ebf1 };
inline const juce::Colour muted { 0xffa4adbb };

// UI-side latch for the measured floating-point peak, not a clip detector.
class OverLatch {
public:
    void observe (float peak) noexcept { if (peak > 1.0f) over_ = true; }
    void reset() noexcept { over_ = false; }
    bool isOver() const noexcept { return over_; }
private:
    bool over_ = false;
};

// #160 design-system controls: neutral, active/segmented, primary and danger.
// This is paint policy only; dimensions and JUCE input handling are untouched.
inline void surface (juce::Graphics& g, juce::Rectangle<float> r, bool selected,
                     bool hover, bool down, bool focus, bool enabled)
{
    r = r.reduced (0.5f);
    const float opacity = enabled ? 1.0f : 0.4f;
    const auto fill = selected ? juce::Colour (0xff3b3024) : juce::Colour (down ? 0xff1a1e26 : hover ? 0xff2c313b : 0xff242832);
    g.setColour (fill.withAlpha (opacity)); g.fillRoundedRectangle (r, 5.0f);
    g.setColour ((focus ? accent : selected ? juce::Colour (0xff9a7548) : hover ? juce::Colour (0xff515965) : juce::Colour (0xff3e444e)).withAlpha (opacity));
    g.drawRoundedRectangle (r, 5.0f, focus ? 1.5f : 1.0f);
}
inline void meter (juce::Graphics& g, juce::Rectangle<float> bounds, float normalized, bool vertical)
{
    g.setColour (juce::Colour (0xff10141a)); g.fillRoundedRectangle (bounds, 2.0f);
    auto area = bounds.reduced (1.0f);
    const int count = 16;
    const float length = vertical ? area.getHeight() : area.getWidth();
    const float unit = length / static_cast<float> (count);
    const int lit = juce::jlimit (0, count, juce::roundToInt (normalized * count));
    for (int n = 0; n < count; ++n)
    {
        auto segment = vertical ? juce::Rectangle<float> (area.getX(), area.getBottom() - (n + 1) * unit, area.getWidth(), juce::jmax (0.3f, unit - 0.6f))
                                : juce::Rectangle<float> (area.getX() + n * unit, area.getY(), juce::jmax (0.3f, unit - 0.8f), area.getHeight());
        const auto unlit = n >= 14 ? juce::Colour (0xff433438) : n >= 11 ? juce::Colour (0xff3b3a38) : juce::Colour (0xff303944);
        const auto active = n >= 14 ? juce::Colour (0xfff38b7a) : n >= 11 ? juce::Colour (0xffedc376) : juce::Colour (0xff81cba2);
        g.setColour (n < lit ? active : unlit); g.fillRoundedRectangle (segment, 0.5f);
    }
}

} // namespace visual

class DrumsButton : public vox::ui::VoxButton {
public:
    using VoxButton::VoxButton;
    void paintButton (juce::Graphics& g, bool hover, bool down) override
    {
        const auto type = getType();
        const bool selected = type == Type::Toggle && getToggleState();
        const auto bounds = getLocalBounds().toFloat().reduced (0.5f);
        if (type == Type::Primary || type == Type::Danger)
        {
            const float alpha = isEnabled() ? 1.0f : 0.4f;
            const auto background = type == Type::Primary ? (hover ? visual::accent.brighter (0.15f) : visual::accent)
                                                            : juce::Colour (hover ? 0xff432833 : 0xff2b2029);
            g.setColour (background.withAlpha (alpha)); g.fillRoundedRectangle (bounds, 5.0f);
            g.setColour ((type == Type::Primary ? visual::accent : juce::Colour (0xff69424a)).withAlpha (alpha));
            g.drawRoundedRectangle (bounds, 5.0f, 1.0f);
            if (hasKeyboardFocus (true)) { g.setColour (juce::Colours::white); g.drawRoundedRectangle (bounds.reduced (2), 3, 1); }
        }
        else visual::surface (g, bounds, selected, hover, down, hasKeyboardFocus (true), isEnabled());
        const auto text = type == Type::Danger ? juce::Colour (0xffff9292) : type == Type::Primary ? juce::Colour (0xff19150f) : selected ? visual::accent : visual::text;
        g.setColour (text.withAlpha (isEnabled() ? 1.0f : 0.4f));
        g.setFont (juce::FontOptions (juce::jlimit (10.0f, 12.0f, getHeight() * 0.42f)));
        g.drawFittedText (getButtonText(), getLocalBounds().reduced (4, 0), juce::Justification::centred, 1, 0.8f);
    }
};

class DrumsLookAndFeel final : public vox::ui::VoxLookAndFeel {
public:
    DrumsLookAndFeel()
    {
        setColour (juce::ComboBox::backgroundColourId, visual::panel);
        setColour (juce::ComboBox::outlineColourId, visual::border);
        setColour (juce::PopupMenu::backgroundColourId, visual::panel);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xff55422d));
        setColour (juce::TextEditor::backgroundColourId, visual::background);
        setColour (juce::ScrollBar::thumbColourId, juce::Colour (0xff6a7180));
    }
    void drawTabButton (juce::TabBarButton& button, juce::Graphics& g, bool hover, bool down) override
    {
        if (button.getTabbedButtonBar().getName() != "Dock group tabs")
        {
            vox::ui::VoxLookAndFeel::drawTabButton (button, g, hover, down);
            return;
        }
        auto bounds = button.getLocalBounds();
        if (button.isFrontTab() && button.getTabbedButtonBar().getNumTabs() > 1)
        {
            g.setColour (juce::Colour (0xff343a46));
            g.fillRoundedRectangle (bounds.toFloat().reduced (2.0f, 5.0f), 4.0f);
        }
        else if (hover || down)
        {
            g.setColour (juce::Colours::white.withAlpha (down ? 0.08f : 0.04f));
            g.fillRoundedRectangle (bounds.toFloat().reduced (2.0f, 5.0f), 4.0f);
        }
        if (button.hasKeyboardFocus (true))
        {
            g.setColour (visual::accent); g.drawRoundedRectangle (bounds.toFloat().reduced (2.0f, 5.0f), 4.0f, 1.0f);
        }
        g.setColour (button.isFrontTab() ? visual::text : visual::muted);
        g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
        g.drawFittedText (button.getButtonText(), bounds.reduced (5, 0), juce::Justification::centredLeft, 1);
    }
    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool hover, bool down) override
    {
        visual::surface (g, b.getLocalBounds().toFloat(), b.getToggleState(), hover, down, b.hasKeyboardFocus (true), b.isEnabled());
    }
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool hover, bool down) override
    {
        auto bounds = b.getLocalBounds().toFloat().reduced (1.0f);
        if (b.getButtonText().isEmpty()) bounds = bounds.withSizeKeepingCentre (juce::jmin (36.0f, bounds.getWidth()), bounds.getHeight());
        visual::surface (g, bounds, b.getToggleState(), hover, down, b.hasKeyboardFocus (true), b.isEnabled());
        g.setColour ((b.getToggleState() ? visual::accent : visual::muted).withAlpha (b.isEnabled() ? 1.0f : 0.4f));
        g.setFont (juce::FontOptions (juce::jlimit (9.0f, 11.0f, bounds.getHeight() * 0.48f)));
        const auto label = b.getButtonText().isEmpty() ? (b.getToggleState() ? "ON" : "OFF") : b.getButtonText();
        g.drawFittedText (label, bounds.toNearestInt().reduced (2, 0), juce::Justification::centred, 1);
    }
    void drawComboBox (juce::Graphics& g, int width, int height, bool down, int, int, int, int, juce::ComboBox& box) override
    {
        visual::surface (g, { 0, 0, static_cast<float> (width), static_cast<float> (height) }, false,
                         box.isMouseOver (true), down, box.hasKeyboardFocus (true), box.isEnabled());
        const float x = static_cast<float> (width) - 13.0f, y = static_cast<float> (height) * 0.5f;
        juce::Path arrow; arrow.startNewSubPath (x - 4, y - 2); arrow.lineTo (x, y + 2); arrow.lineTo (x + 4, y - 2);
        g.setColour (visual::muted.withAlpha (box.isEnabled() ? 1.0f : 0.4f)); g.strokePath (arrow, juce::PathStrokeType (1.3f));
    }
};
} // namespace vox::drums
