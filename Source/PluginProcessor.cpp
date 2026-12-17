#include "PluginProcessor.h"
#include "PluginEditor.h"

TempoVerbProcessor::TempoVerbProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TempoVerbProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "bpm", 1 }, "BPM",
        juce::NormalisableRange<float> (minBpm, maxBpm, 0.01f), 120.0f));
    return layout;
}

bool TempoVerbProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return out == layouts.getMainInputChannelSet();
}

void TempoVerbProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Le son passe tel quel. On lit juste le tempo du DAW (pour le bouton "Tempo DAW").
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto bpm = pos->getBpm())
                hostBpm.store (*bpm);

    // Niveau d'entrée pour le vumètre
    for (int ch = 0; ch < juce::jmin (2, getTotalNumInputChannels()); ++ch)
    {
        const float mag = buffer.getMagnitude (ch, 0, buffer.getNumSamples());
        auto& p = peaks[(size_t) ch];
        float prev = p.load();
        while (mag > prev && ! p.compare_exchange_weak (prev, mag)) {}
    }

    for (auto ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());
}

float TempoVerbProcessor::getBpm() const
{
    return apvts.getRawParameterValue ("bpm")->load();
}

void TempoVerbProcessor::setBpm (float newBpm)
{
    newBpm = juce::jlimit (minBpm, maxBpm, newBpm);
    if (auto* p = apvts.getParameter ("bpm"))
    {
        p->beginChangeGesture();
        p->setValueNotifyingHost (p->convertTo0to1 (newBpm));
        p->endChangeGesture();
    }
}

void TempoVerbProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void TempoVerbProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* TempoVerbProcessor::createEditor()
{
    return new TempoVerbEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TempoVerbProcessor();
}
