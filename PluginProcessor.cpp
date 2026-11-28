#include "PluginProcessor.h"
#include "PluginEditor.h"

const std::vector<Kit>& kits()
{
    static const std::vector<Kit> k = {
        { "Hardtekk", { "HTK Standard", "HTK Tok", "Clap Tight", "Snare Tight", "Hat 808 zu", "Hat 808 offen", "Tekk Perc", "Hat Metall",
                        "Kick Gabber", "Snare Dist", "Rimshot", "Shaker", "Cowbell", "Zap", "Crash", "Ride" } },
        { "Hardtekk Kicks", { "HTK Standard", "HTK Tok", "HTK Rumpel", "HTK Kurz", "HTK Schepper", "HTK Asym", "Kick Tok", "Kick Gabber",
                        "Kick Tekno", "Kick Rumble", "Kick Punch", "Kick 909", "Kick 808", "Clap Tight", "Hat 808 zu", "Tekk Perc" } },
        { "Freetekno", { "Kick Tekno", "Kick Rumble", "Snare Dist", "Clap Snap", "Hat Metall", "Hat Offen Rausch", "Tekk Perc", "Cowbell",
                        "Laser", "Zap", "Metal Perc", "Blip", "Hat Rausch", "Shaker", "Crash", "Ride" } },
        { "Techno", { "Kick 909", "Kick Punch", "Clap Tight", "Snare 909", "Hat 808 zu", "Hat 808 offen", "Rimshot", "Shaker",
                        "Tom tief", "Tom hoch", "Cowbell", "Clave", "Ride", "Crash", "Snap", "Metal Perc" } },
        { "Perc", { "Conga tief", "Conga hoch", "Bongo", "Clave", "Woodblock", "Cowbell", "Tom tief", "Tom hoch",
                        "Metal Perc", "Tekk Perc", "Shaker", "Snap", "Zap", "Laser", "Blip", "Rimshot" } },
    };
    return k;
}

static int soundIndex (const char* name)
{
    const auto& s = tekk::sounds();
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i].name == name) return (int) i;
    return 0;
}

juce::StringArray TekkBoxProcessor::soundNames()
{
    juce::StringArray names;
    for (const auto& s : tekk::sounds())
        names.add (juce::String::fromUTF8 ((s.cat + " - " + s.name).c_str()));
    return names;
}

juce::AudioProcessorValueTreeState::ParameterLayout TekkBoxProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    const auto names = soundNames();
    const auto& kit = kits()[0];

    for (int p = 0; p < kNumPads; ++p)
    {
        const juce::String pre = "Pad " + juce::String (p + 1) + " ";
        auto group = std::make_unique<juce::AudioProcessorParameterGroup> ("pad" + juce::String (p + 1), "Pad " + juce::String (p + 1), "|");

        group->addChild (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { pid (p, "snd"), 1 }, pre + "Sound", names, soundIndex (kit.sounds[(size_t) p])));
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "tune"), 1 }, pre + "Tune",
                                                                     juce::NormalisableRange<float> (-24.0f, 24.0f, 1.0f), 0.0f));
        juce::NormalisableRange<float> decRange (0.25f, 4.0f, 0.01f);
        decRange.setSkewForCentre (1.0f);
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "decay"), 1 }, pre + "Decay", decRange, 1.0f));
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "drive"), 1 }, pre + "Drive",
                                                                     juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.0f));
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "tone"), 1 }, pre + "Tone",
                                                                     juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 1.0f));
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "level"), 1 }, pre + "Level",
                                                                     juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.8f));
        group->addChild (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { pid (p, "pan"), 1 }, pre + "Pan",
                                                                     juce::NormalisableRange<float> (-1.0f, 1.0f, 0.01f), 0.0f));
        group->addChild (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { pid (p, "choke"), 1 }, pre + "Choke",
                                                                      juce::StringArray { "Aus", "1", "2", "3", "4" }, (p == 4 || p == 5) ? 1 : 0));
        layout.add (std::move (group));
    }
    layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "master", 1 }, "Master",
                                                              juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.8f));
    return layout;
}

TekkBoxProcessor::TekkBoxProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "TekkBox", createLayout())
{
    for (auto& p : preview) p.store (false);
    for (auto& h : hits) h.store (0);
    renderAllPads();
    startTimerHz (20);
}

TekkBoxProcessor::~TekkBoxProcessor() { stopTimer(); }

bool TekkBoxProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void TekkBoxProcessor::prepareToPlay (double sampleRate, int)
{
    hostRate = sampleRate > 0 ? sampleRate : 44100.0;
    for (auto& v : voices) { v.active = false; v.buf.reset(); }
}

std::array<float, 5> TekkBoxProcessor::padSignature (int pad) const
{
    return { apvts.getRawParameterValue (pid (pad, "snd"))->load(),
             apvts.getRawParameterValue (pid (pad, "tune"))->load(),
             apvts.getRawParameterValue (pid (pad, "decay"))->load(),
             apvts.getRawParameterValue (pid (pad, "drive"))->load(),
             apvts.getRawParameterValue (pid (pad, "tone"))->load() };
}

void TekkBoxProcessor::renderPad (int pad)
{
    const juce::ScopedLock sl (renderLock);
    const auto sig = padSignature (pad);
    const auto& list = tekk::sounds();
    const int idx = juce::jlimit (0, (int) list.size() - 1, (int) std::lround (sig[0]));

    auto data = tekk::render (list[(size_t) idx], (double) sig[1], (double) sig[2], (double) sig[3]);
    if (sig[4] < 0.999f)
    {
        const double fc = 200.0 * std::pow (100.0, (double) sig[4]);
        tekk::filt (data, tekk::bq (1, fc, 0.707, 0));
    }
    SampleBuf fresh = std::make_shared<const std::vector<float>> (std::move (data));
    SampleBuf old = std::atomic_load (&padBuf[(size_t) pad]);
    if (old != nullptr) retired.push_back (old);
    std::atomic_store (&padBuf[(size_t) pad], fresh);
    lastSig[(size_t) pad] = sig;
}

void TekkBoxProcessor::renderAllPads()
{
    for (int p = 0; p < kNumPads; ++p) renderPad (p);
}

void TekkBoxProcessor::timerCallback()
{
    for (int p = 0; p < kNumPads; ++p)
        if (padSignature (p) != lastSig[(size_t) p])
            renderPad (p);

    // alte Samples erst freigeben, wenn keine Stimme sie mehr spielt
    const juce::ScopedLock sl (renderLock);
    retired.erase (std::remove_if (retired.begin(), retired.end(), [] (const SampleBuf& b) { return b.use_count() <= 1; }), retired.end());
}

void TekkBoxProcessor::applyKit (int kitIndex)
{
    if (kitIndex < 0 || kitIndex >= (int) kits().size()) return;
    const auto& kit = kits()[(size_t) kitIndex];
    for (int p = 0; p < kNumPads; ++p)
    {
        if (auto* param = dynamic_cast<juce::AudioParameterChoice*> (apvts.getParameter (pid (p, "snd"))))
        {
            const float norm = param->convertTo0to1 ((float) soundIndex (kit.sounds[(size_t) p]));
            param->beginChangeGesture();
            param->setValueNotifyingHost (norm);
            param->endChangeGesture();
        }
    }
}

void TekkBoxProcessor::startVoice (int pad, float velocity)
{
    SampleBuf buf = std::atomic_load (&padBuf[(size_t) pad]);
    if (buf == nullptr || buf->size() < 2) return;

    const int choke = (int) apvts.getRawParameterValue (pid (pad, "choke"))->load();
    if (choke > 0)
        for (auto& v : voices)
            if (v.active && v.pad != pad && v.fade < 0
                && (int) apvts.getRawParameterValue (pid (v.pad, "choke"))->load() == choke)
                v.fade = 64;

    Voice* target = nullptr;
    for (auto& v : voices)
        if (! v.active) { target = &v; break; }
    if (target == nullptr)
    {
        target = &voices[0];
        for (auto& v : voices)
            if (v.age < target->age) target = &v;
    }

    const float level = apvts.getRawParameterValue (pid (pad, "level"))->load();
    const float pan = apvts.getRawParameterValue (pid (pad, "pan"))->load();
    const float theta = (pan + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
    const float g = level * velocity * juce::MathConstants<float>::sqrt2;

    target->active = true;
    target->pad = pad;
    target->buf = buf;
    target->pos = 0;
    target->inc = tekk::SR / hostRate;
    target->gl = g * std::cos (theta);
    target->gr = g * std::sin (theta);
    target->fade = -1;
    target->age = ++voiceCounter;
    hits[(size_t) pad].fetch_add (1);
}

void TekkBoxProcessor::renderVoices (juce::AudioBuffer<float>& buffer, int start, int end)
{
    if (end <= start) return;
    float* L = buffer.getWritePointer (0);
    float* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

    for (auto& v : voices)
    {
        if (! v.active) continue;
        const auto& d = *v.buf;
        const size_t n = d.size();
        for (int i = start; i < end; ++i)
        {
            const size_t idx = (size_t) v.pos;
            if (idx + 1 >= n) { v.active = false; break; }
            const float frac = (float) (v.pos - (double) idx);
            float s = d[idx] + (d[idx + 1] - d[idx]) * frac;
            if (v.fade >= 0)
            {
                s *= (float) v.fade / 64.0f;
                if (--v.fade <= 0) { v.active = false; break; }
            }
            if (R != nullptr) { L[i] += s * v.gl; R[i] += s * v.gr; }
            else L[i] += s * 0.5f * (v.gl + v.gr);
            v.pos += v.inc;
        }
        if (! v.active) v.buf.reset();
    }
}

void TekkBoxProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    for (int p = 0; p < kNumPads; ++p)
        if (preview[(size_t) p].exchange (false))
            startVoice (p, 0.85f);

    int pos = 0;
    for (const auto meta : midi)
    {
        const auto msg = meta.getMessage();
        const int t = juce::jlimit (0, buffer.getNumSamples(), meta.samplePosition);
        renderVoices (buffer, pos, t);
        pos = t;
        if (msg.isNoteOn())
        {
            const int note = msg.getNoteNumber();
            int pad = -1;
            if (note >= 36 && note < 36 + kNumPads) pad = note - 36;
            else if (note >= 60 && note < 60 + kNumPads) pad = note - 60;
            if (pad >= 0) startVoice (pad, msg.getFloatVelocity());
        }
    }
    renderVoices (buffer, pos, buffer.getNumSamples());

    buffer.applyGain (apvts.getRawParameterValue ("master")->load());
}

void TekkBoxProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void TekkBoxProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
    renderAllPads();
}

juce::AudioProcessorEditor* TekkBoxProcessor::createEditor() { return new TekkBoxEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new TekkBoxProcessor(); }
