#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <atomic>
#include <array>

// Plugin "transparent" : le son passe sans modification.
// Il sert uniquement à calculer les temps de réverb à partir du tempo.
class TempoVerbProcessor : public juce::AudioProcessor
{
public:
    TempoVerbProcessor();
    ~TempoVerbProcessor() override = default;

    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Reverb Calc"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    float getBpm() const;
    void  setBpm (float newBpm);
    double getHostBpm() const { return hostBpm.load(); }

    // Vumètre : crête depuis la dernière lecture (lue puis remise à zéro par l'interface)
    float popPeak (int channel) { return peaks[(size_t) juce::jlimit (0, 1, channel)].exchange (0.0f); }
    int   getNumMeterChannels() const { return juce::jmin (2, getTotalNumInputChannels()); }

    static constexpr float minBpm = 20.0f;
    static constexpr float maxBpm = 300.0f;

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    std::atomic<double> hostBpm { 0.0 };
    std::array<std::atomic<float>, 2> peaks {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TempoVerbProcessor)
};
