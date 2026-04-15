#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <memory> // Viktig for std::unique_ptr

class NewwaveknobAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    NewwaveknobAudioProcessorEditor (NewwaveknobAudioProcessor&);
    ~NewwaveknobAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    juce::Slider waveSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> waveAttachment;

    NewwaveknobAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NewwaveknobAudioProcessorEditor)
};
