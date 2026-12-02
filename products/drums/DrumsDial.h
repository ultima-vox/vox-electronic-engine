#pragma once

// Drums-local #135 material treatment. Reuses the family input, formatting,
// accessibility and attachment surface without changing libs/vox-ui's API.
#include "VoxComponents.h"
#include "Tokens.h"
#include "DrumsVisual.h"

namespace vox::drums {
class DrumsDial final : public vox::ui::VoxKnob {
public:
    explicit DrumsDial (juce::String text = {}, Size size = Size::Normal)
        : VoxKnob (std::move (text), size), primary_ (size != Size::Small)
    {
        getSlider().addMouseListener (this, false);
    }
    ~DrumsDial() override { getSlider().removeMouseListener (this); }
    void setStyle (Style nextStyle) { bipolar_ = nextStyle == Style::Bipolar; VoxKnob::setStyle (nextStyle); }
    void resized() override
    {
        VoxKnob::resized();
        const auto area = getLocalBounds().withTrimmedTop (14).withTrimmedBottom (14);
        const int available = juce::jmin (area.getWidth(), area.getHeight());
        const int requested = primary_ && available >= 52 ? 52 : 34;
        getSlider().setBounds (area.withSizeKeepingCentre (juce::jmin (requested, available), juce::jmin (requested, available)));
    }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }
    void mouseDown (const juce::MouseEvent&) override { repaint(); }
    void mouseUp (const juce::MouseEvent&) override { repaint(); }
    void paint (juce::Graphics& g) override
    {
        auto& input = getSlider();
        const auto r = input.getBounds().toFloat();
        if (r.isEmpty()) return;
        const auto centre = r.getCentre();
        const float radius = r.getWidth() * 0.5f;
        const bool enabled = isEnabled() && input.isEnabled();
        const float alpha = enabled ? 1.0f : 0.45f;
        const auto rotary = input.getRotaryParameters();
        const float start = rotary.startAngleRadians, end = rotary.endAngleRadians;
        const float position = static_cast<float> (input.valueToProportionOfLength (input.getValue()));
        const float angle = start + (end - start) * position;
        for (int n = 0; n < 13; ++n)
        {
            const float a = start + (end - start) * static_cast<float> (n) / 12.0f;
            const auto inner = centre.getPointOnCircumference (radius * (n % 6 == 0 ? 0.90f : 0.93f), a);
            const auto outer = centre.getPointOnCircumference (radius * 0.98f, a);
            g.setColour ((bipolar_ && n == 6 ? visual::text : juce::Colour (0xff525965)).withAlpha (alpha));
            g.drawLine (juce::Line<float> (inner, outer), bipolar_ && n == 6 ? 1.2f : 0.7f);
        }
        juce::Path track;
        track.addCentredArc (centre.x, centre.y, radius * 0.81f, radius * 0.81f, 0, start, end, true);
        g.setColour (juce::Colour (0xff383f4a).withAlpha (alpha));
        g.strokePath (track, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        const float origin = bipolar_ ? start + (end - start) * static_cast<float> (input.valueToProportionOfLength (0)) : start;
        juce::Path value; value.addCentredArc (centre.x, centre.y, radius * 0.81f, radius * 0.81f, 0, origin, angle, true);
        g.setColour (visual::accent.withAlpha (alpha));
        g.strokePath (value, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        const float bodyRadius = radius * 0.63f;
        auto body = juce::Rectangle<float> (centre.x - bodyRadius, centre.y - bodyRadius, bodyRadius * 2, bodyRadius * 2);
        g.setColour (juce::Colour (0xff101116).withAlpha (alpha)); g.fillEllipse (body.translated (0, 1.5f));
        const bool hover = input.isMouseOverOrDragging();
        const auto top = juce::Colour (hover ? 0xff777e87 : 0xff646a72).withAlpha (alpha);
        g.setGradientFill (juce::ColourGradient (top, body.getTopLeft(), juce::Colour (0xff222630).withAlpha (alpha), body.getBottomRight(), false));
        g.fillEllipse (body);
        g.setColour (juce::Colour (0xff0f1218).withAlpha (alpha)); g.drawEllipse (body, 0.8f);
        g.setColour (juce::Colour (0xffa6b0bb).withAlpha (0.12f * alpha)); g.drawEllipse (body.reduced (bodyRadius * 0.12f), 0.7f);
        const auto tip = centre.getPointOnCircumference (radius * 0.50f, angle);
        const auto base = centre.getPointOnCircumference (radius * 0.30f, angle);
        g.setColour (juce::Colour (0xfff5f2ed).withAlpha (alpha)); g.drawLine (juce::Line<float> (base, tip), 2.0f);
        if (input.hasKeyboardFocus (true)) { g.setColour (visual::accent); g.drawEllipse (r.reduced (0.5f), 1.0f); }
        auto readback = getLocalBounds().removeFromBottom (14).toFloat().reduced (2.0f, 0.0f);
        g.setColour (juce::Colour (0xff101218)); g.fillRoundedRectangle (readback, 3.0f);
        g.setColour (juce::Colour (0xff292e38)); g.drawRoundedRectangle (readback.reduced (0.5f), 3.0f, 0.7f);
        g.setColour (visual::text.withAlpha (alpha)); g.setFont (juce::FontOptions (10.0f));
        g.drawFittedText (input.getTextFromValue (input.getValue()), readback.toNearestInt(), juce::Justification::centred, 1);
    }

private:
    bool primary_ = true, bipolar_ = false;
};
} // namespace vox::drums
