#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>
#include <memory>
#include "TekkSoundList.h"

constexpr int kNumPads = 16;
constexpr int kNumVoices = 48;

using SampleBuf = std::shared_ptr<const std::vector<float>>;

struct Kit { const char* name; std::array<const char*, kNumPads> sounds; };
const std::vector<Kit>& kits();

class TekkBoxProcessor : public juce::AudioProcessor, private juce::Timer
{
public:
    TekkBoxProcessor();
    ~TekkBoxProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::String pid (int pad, const char* what) { return "p" + juce::String (pad + 1) + "_" + what; }
    static juce::StringArray soundNames();

    void applyKit (int kitIndex);
    void triggerPreview (int pad) { preview[(size_t) pad].store (true); }
    uint32_t getHitCount (int pad) const { return hits[(size_t) pad].load(); }

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void timerCallback() override;
    void renderPad (int pad);
    void renderAllPads();
    std::array<float, 5> padSignature (int pad) const;
    void startVoice (int pad, float velocity);
    void renderVoices (juce::AudioBuffer<float>& buffer, int start, int end);

    struct Voice
    {
        bool active = false;
        int pad = 0;
        SampleBuf buf;
        double pos = 0, inc = 1;
        float gl = 0, gr = 0;
        int fade = -1;
        uint64_t age = 0;
    };

    std::array<SampleBuf, kNumPads> padBuf;
    std::array<std::array<float, 5>, kNumPads> lastSig {};
    std::vector<SampleBuf> retired;
    juce::CriticalSection renderLock;

    std::array<Voice, kNumVoices> voices;
    uint64_t voiceCounter = 0;
    double hostRate = 44100.0;

    std::array<std::atomic<bool>, kNumPads> preview {};
    std::array<std::atomic<uint32_t>, kNumPads> hits {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TekkBoxProcessor)
};
