#include "PluginProcessor.h"
#include "PluginEditor.h"

TDNKidVoiceProcessor::TDNKidVoiceProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TDNKidVoiceProcessor::createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "pitch", 1 }, "Pitch (semitones)",
                                                        NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 7.0f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "mix", 1 }, "Mix",
                                                        NormalisableRange<float> (0.0f, 1.0f), 1.0f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Output (dB)",
                                                        NormalisableRange<float> (-24.0f, 12.0f, 0.1f), 0.0f));
    return { p.begin(), p.end() };
}

bool TDNKidVoiceProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in  = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();
    if (in != out) return false;
    return in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo();
}

void TDNKidVoiceProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    for (auto& s : shifters)
        s.prepare (sampleRate);

    const int latency = (int) shifters[0].getLatencySamples();
    setLatencySamples (latency);

    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, (juce::uint32) maxChannels };
    dryDelay.prepare (spec);
    dryDelay.setDelay ((float) latency);

    smoothRatio.reset (sampleRate, 0.03);
    smoothRatio.setCurrentAndTargetValue (PitchShifter::semitonesToRatio (apvts.getRawParameterValue ("pitch")->load()));
}

void TDNKidVoiceProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples  = buffer.getNumSamples();
    const int numChannels = juce::jmin (buffer.getNumChannels(), maxChannels);

    const float mix  = apvts.getRawParameterValue ("mix")->load();
    const float gain = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("gain")->load());
    smoothRatio.setTargetValue (PitchShifter::semitonesToRatio (apvts.getRawParameterValue ("pitch")->load()));

    for (int i = 0; i < numSamples; ++i)
    {
        const float ratio = smoothRatio.getNextValue();
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* data = buffer.getWritePointer (ch);
            const float in  = data[i];
            const float wet = shifters[ch].process (in, ratio);
            dryDelay.pushSample (ch, in);
            const float dry = dryDelay.popSample (ch);
            data[i] = (dry * (1.0f - mix) + wet * mix) * gain;
        }
    }
}

juce::AudioProcessorEditor* TDNKidVoiceProcessor::createEditor()
{
    return new TDNKidVoiceEditor (*this);
}

void TDNKidVoiceProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void TDNKidVoiceProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TDNKidVoiceProcessor();
}
