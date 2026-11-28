#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

namespace tekkui
{
    const juce::Colour body   { 0xffefeeea };
    const juce::Colour panel  { 0xfff7f6f3 };
    const juce::Colour edge   { 0xffd3d1cb };
    const juce::Colour ink    { 0xff1c1d1f };
    const juce::Colour mute   { 0xff86857f };
    const juce::Colour red    { 0xffff3b2f };
    const juce::Colour glass  { 0xff0e0f10 };
}

class TekkLook : public juce::LookAndFeel_V4
{
public:
    TekkLook();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
};

class PadComp : public juce::Component
{
public:
    int index = 0;
    juce::String title, sub;
    bool selected = false;
    float glow = 0.0f;
    std::function<void()> onPress;

    void paint (juce::Graphics& g) override;
    void mouseDown (const juce::MouseEvent&) override { if (onPress) onPress(); }
};

class TekkBoxEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit TekkBoxEditor (TekkBoxProcessor&);
    ~TekkBoxEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void selectPad (int pad);
    void refreshPadLabels();

    TekkBoxProcessor& proc;
    TekkLook look;

    std::array<PadComp, kNumPads> pads;
    std::array<uint32_t, kNumPads> lastHits {};
    int selected = 0;

    juce::Label title, padTitle, hint;
    juce::ComboBox kitBox, soundBox, chokeBox;
    juce::Label soundLabel, chokeLabel, kitLabel;

    static constexpr int kKnobs = 6;
    std::array<juce::Slider, kKnobs> knobs;
    std::array<juce::Label, kKnobs> knobLabels;
    juce::Slider master;
    juce::Label masterLabel;

    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using CA = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    std::array<std::unique_ptr<SA>, kKnobs> knobAtt;
    std::unique_ptr<SA> masterAtt;
    std::unique_ptr<CA> soundAtt, chokeAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TekkBoxEditor)
};
