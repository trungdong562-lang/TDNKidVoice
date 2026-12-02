#pragma once
#include "PluginProcessor.h"

class TDNKidVoiceEditor : public juce::AudioProcessorEditor
{
public:
    explicit TDNKidVoiceEditor (TDNKidVoiceProcessor& p)
        : AudioProcessorEditor (&p),
          pitchAtt (p.apvts, "pitch", pitch),
          mixAtt   (p.apvts, "mix",   mix),
          gainAtt  (p.apvts, "gain",  gain)
    {
        setupSlider (pitch, pitchLabel, "Pitch");
        setupSlider (mix,   mixLabel,   "Mix");
        setupSlider (gain,  gainLabel,  "Output dB");
        setSize (420, 200);
    }

    void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xff1e1e26)); }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12);
        auto w = r.getWidth() / 3;
        layoutSlider (pitch, pitchLabel, r.removeFromLeft (w));
        layoutSlider (mix,   mixLabel,   r.removeFromLeft (w));
        layoutSlider (gain,  gainLabel,  r);
    }

private:
    void setupSlider (juce::Slider& s, juce::Label& l, const juce::String& text)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
        l.setText (text, juce::dontSendNotification);
        l.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (s);
        addAndMakeVisible (l);
    }

    static void layoutSlider (juce::Slider& s, juce::Label& l, juce::Rectangle<int> area)
    {
        l.setBounds (area.removeFromTop (20));
        s.setBounds (area);
    }

    juce::Label pitchLabel, mixLabel, gainLabel;
    juce::Slider pitch, mix, gain;
    juce::AudioProcessorValueTreeState::SliderAttachment pitchAtt, mixAtt, gainAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TDNKidVoiceEditor)
};
