#include "PluginEditor.h"

using namespace tekkui;

static juce::String flNoteName (int note)
{
    static const char* n[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    return juce::String (n[note % 12]) + juce::String (note / 12); // FL-Schreibweise: 60 = C5
}

TekkLook::TekkLook()
{
    setColour (juce::ResizableWindow::backgroundColourId, body);
    setColour (juce::Label::textColourId, ink);
    setColour (juce::ComboBox::backgroundColourId, panel);
    setColour (juce::ComboBox::textColourId, ink);
    setColour (juce::ComboBox::outlineColourId, edge);
    setColour (juce::ComboBox::arrowColourId, mute);
    setColour (juce::ComboBox::focusedOutlineColourId, red);
    setColour (juce::PopupMenu::backgroundColourId, panel);
    setColour (juce::PopupMenu::textColourId, ink);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, ink);
    setColour (juce::PopupMenu::highlightedTextColourId, body);
    setColour (juce::Slider::textBoxTextColourId, ink);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::trackColourId, red);
    setColour (juce::Slider::backgroundColourId, edge);
    setColour (juce::Slider::thumbColourId, ink);
}

void TekkLook::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&)
{
    const auto bounds = juce::Rectangle<int> (x, y, w, h).toFloat().reduced (4.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto c = bounds.getCentre();
    const float angle = start + pos * (end - start);
    const float stroke = 3.5f;

    juce::Path track;
    track.addCentredArc (c.x, c.y, radius - stroke, radius - stroke, 0.0f, start, end, true);
    g.setColour (edge);
    g.strokePath (track, juce::PathStrokeType (stroke, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (pos > 0.003f)
    {
        juce::Path val;
        val.addCentredArc (c.x, c.y, radius - stroke, radius - stroke, 0.0f, start, angle, true);
        g.setColour (red);
        g.strokePath (val, juce::PathStrokeType (stroke, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const float capR = radius * 0.72f;
    g.setColour (ink);
    g.fillEllipse (c.x - capR, c.y - capR, capR * 2, capR * 2);

    juce::Path line;
    line.addRoundedRectangle (-1.5f, -capR * 0.85f, 3.0f, capR * 0.6f, 1.5f);
    g.setColour (body);
    g.fillPath (line, juce::AffineTransform::rotation (angle).translated (c.x, c.y));
}

void PadComp::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    const bool lit = glow > 0.02f;

    g.setColour (edge);
    g.fillRoundedRectangle (r.translated (0, 2.0f), 10.0f);
    g.setColour (lit ? panel.interpolatedWith (red, glow) : panel);
    g.fillRoundedRectangle (r, 10.0f);
    if (selected)
    {
        g.setColour (ink);
        g.drawRoundedRectangle (r.reduced (1.0f), 10.0f, 2.0f);
    }

    const auto text = glow > 0.5f ? juce::Colours::white : ink;
    g.setColour (text);
    g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
    g.drawText (title, r.reduced (10.0f, 8.0f), juce::Justification::topLeft);
    g.setColour (glow > 0.5f ? juce::Colours::white : mute);
    g.setFont (juce::Font (juce::FontOptions (12.0f)));
    g.drawFittedText (sub, r.reduced (10.0f, 8.0f).toNearestInt(), juce::Justification::bottomLeft, 2);
}

TekkBoxEditor::TekkBoxEditor (TekkBoxProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&look);

    title.setText (juce::String::fromUTF8 ("Tekk Box"), juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (24.0f, juce::Font::bold)));
    addAndMakeVisible (title);

    kitLabel.setText ("Kit", juce::dontSendNotification);
    kitLabel.setColour (juce::Label::textColourId, mute);
    addAndMakeVisible (kitLabel);
    for (size_t i = 0; i < kits().size(); ++i)
        kitBox.addItem (kits()[i].name, (int) i + 1);
    kitBox.setTextWhenNothingSelected ("Kit laden");
    kitBox.onChange = [this] { proc.applyKit (kitBox.getSelectedId() - 1); };
    addAndMakeVisible (kitBox);

    master.setSliderStyle (juce::Slider::LinearHorizontal);
    master.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    masterAtt = std::make_unique<SA> (proc.apvts, "master", master);
    addAndMakeVisible (master);
    masterLabel.setText ("Master", juce::dontSendNotification);
    masterLabel.setColour (juce::Label::textColourId, mute);
    addAndMakeVisible (masterLabel);

    for (int i = 0; i < kNumPads; ++i)
    {
        auto& pad = pads[(size_t) i];
        pad.index = i;
        pad.onPress = [this, i] { selectPad (i); proc.triggerPreview (i); };
        addAndMakeVisible (pad);
    }

    padTitle.setFont (juce::Font (juce::FontOptions (20.0f, juce::Font::bold)));
    addAndMakeVisible (padTitle);

    soundLabel.setText ("Sound", juce::dontSendNotification);
    soundLabel.setColour (juce::Label::textColourId, mute);
    addAndMakeVisible (soundLabel);
    soundBox.addItemList (TekkBoxProcessor::soundNames(), 1);
    addAndMakeVisible (soundBox);

    chokeLabel.setText ("Choke-Gruppe", juce::dontSendNotification);
    chokeLabel.setColour (juce::Label::textColourId, mute);
    addAndMakeVisible (chokeLabel);
    chokeBox.addItemList ({ "Aus", "1", "2", "3", "4" }, 1);
    addAndMakeVisible (chokeBox);

    const char* names[kKnobs] = { "Tune", "Decay", "Drive", "Tone", "Level", "Pan" };
    for (int i = 0; i < kKnobs; ++i)
    {
        auto& k = knobs[(size_t) i];
        k.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        k.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 18);
        k.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        addAndMakeVisible (k);
        auto& l = knobLabels[(size_t) i];
        l.setText (names[i], juce::dontSendNotification);
        l.setJustificationType (juce::Justification::centred);
        l.setColour (juce::Label::textColourId, mute);
        addAndMakeVisible (l);
    }

    hint.setText (juce::String::fromUTF8 ("MIDI: Noten C3 bis D#4 oder C5 bis D#6 spielen die 16 Pads. Pad anklicken zum Vorhören."),
                  juce::dontSendNotification);
    hint.setColour (juce::Label::textColourId, mute);
    hint.setFont (juce::Font (juce::FontOptions (12.0f)));
    addAndMakeVisible (hint);

    setSize (900, 560);
    selectPad (0);
    refreshPadLabels();
    startTimerHz (30);
}

TekkBoxEditor::~TekkBoxEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void TekkBoxEditor::selectPad (int pad)
{
    selected = pad;
    for (auto& a : knobAtt) a.reset();
    soundAtt.reset();
    chokeAtt.reset();

    const char* ids[kKnobs] = { "tune", "decay", "drive", "tone", "level", "pan" };
    for (int i = 0; i < kKnobs; ++i)
        knobAtt[(size_t) i] = std::make_unique<SA> (proc.apvts, TekkBoxProcessor::pid (pad, ids[i]), knobs[(size_t) i]);
    soundAtt = std::make_unique<CA> (proc.apvts, TekkBoxProcessor::pid (pad, "snd"), soundBox);
    chokeAtt = std::make_unique<CA> (proc.apvts, TekkBoxProcessor::pid (pad, "choke"), chokeBox);

    padTitle.setText ("Pad " + juce::String (pad + 1) + "   " + flNoteName (36 + pad) + " / " + flNoteName (60 + pad), juce::dontSendNotification);
    for (int i = 0; i < kNumPads; ++i)
    {
        pads[(size_t) i].selected = (i == pad);
        pads[(size_t) i].repaint();
    }
}

void TekkBoxEditor::refreshPadLabels()
{
    const auto names = TekkBoxProcessor::soundNames();
    for (int i = 0; i < kNumPads; ++i)
    {
        const int idx = juce::jlimit (0, names.size() - 1, (int) std::lround (proc.apvts.getRawParameterValue (TekkBoxProcessor::pid (i, "snd"))->load()));
        auto& pad = pads[(size_t) i];
        const juce::String t = juce::String (i + 1) + "  " + flNoteName (36 + i);
        const juce::String s = names[idx].fromFirstOccurrenceOf (" - ", false, false);
        if (pad.title != t || pad.sub != s)
        {
            pad.title = t;
            pad.sub = s;
            pad.repaint();
        }
    }
}

void TekkBoxEditor::timerCallback()
{
    for (int i = 0; i < kNumPads; ++i)
    {
        auto& pad = pads[(size_t) i];
        const uint32_t h = proc.getHitCount (i);
        if (h != lastHits[(size_t) i])
        {
            lastHits[(size_t) i] = h;
            pad.glow = 1.0f;
            pad.repaint();
        }
        else if (pad.glow > 0.0f)
        {
            pad.glow = juce::jmax (0.0f, pad.glow - 0.12f);
            pad.repaint();
        }
    }
    refreshPadLabels();
}

void TekkBoxEditor::paint (juce::Graphics& g)
{
    g.fillAll (body);
    g.setColour (edge);
    g.drawHorizontalLine (64, 24.0f, (float) getWidth() - 24.0f);
}

void TekkBoxEditor::resized()
{
    title.setBounds (22, 16, 200, 32);
    kitLabel.setBounds (300, 20, 30, 24);
    kitBox.setBounds (332, 18, 190, 28);
    masterLabel.setBounds (600, 20, 60, 24);
    master.setBounds (660, 18, 216, 28);

    const int gx = 24, gy = 84, gap = 12, size = 108;
    for (int i = 0; i < kNumPads; ++i)
    {
        const int row = 3 - i / 4, col = i % 4; // Pad 1 unten links wie bei Drum-Pads
        pads[(size_t) i].setBounds (gx + col * (size + gap), gy + row * (size + gap), size, size);
    }

    const int rx = 520, rw = 356;
    padTitle.setBounds (rx, 80, rw, 28);
    soundLabel.setBounds (rx, 118, rw, 18);
    soundBox.setBounds (rx, 138, rw, 30);

    const int kw = rw / 3, kh = 120;
    for (int i = 0; i < kKnobs; ++i)
    {
        const int kx = rx + (i % 3) * kw, ky = 184 + (i / 3) * (kh + 6);
        knobLabels[(size_t) i].setBounds (kx, ky, kw, 18);
        knobs[(size_t) i].setBounds (kx + 8, ky + 18, kw - 16, kh - 18);
    }

    chokeLabel.setBounds (rx, 444, 120, 28);
    chokeBox.setBounds (rx + 120, 444, 110, 28);
    hint.setBounds (rx, 490, rw, 40);
}
