#include "PluginProcessor.h"
#include "PluginEditor.h"

NewwaveknobAudioProcessorEditor::NewwaveknobAudioProcessorEditor (NewwaveknobAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    waveSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    waveSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    waveSlider.setOpaque(false);
    
    addAndMakeVisible(waveSlider);

    waveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.treeState, "wave", waveSlider);

    waveSlider.onValueChange = [this] { repaint(); };

    // Optimalisert størrelse: Smalere og lavere
    setSize (250, 300); 
}

NewwaveknobAudioProcessorEditor::~NewwaveknobAudioProcessorEditor()
{
}

void NewwaveknobAudioProcessorEditor::paint (juce::Graphics& g)
{
    float intensity = static_cast<float>(waveSlider.getValue() / 100.0f);

    juce::Colour startColor = juce::Colour::fromRGBA (25, 25, 25, 255); 
    juce::Colour endColor = juce::Colour::fromRGBA (45, 0, 75, 255);   

    g.fillAll (startColor.interpolatedWith (endColor, intensity));

    // Justert tittel-størrelse for mindre vindu
    g.setColour (juce::Colours::cyan);
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawFittedText ("New Wave Knob", 0, 15, getWidth(), 40, juce::Justification::centred, 1);

    // Signatur nederst
    g.setColour (juce::Colours::whitesmoke.withAlpha(0.6f));
    g.setFont (juce::FontOptions (12.0f, juce::Font::italic));
    g.drawFittedText ("a VST by Jorgen Sjaavik", 0, getHeight() - 35, getWidth(), 20, juce::Justification::centred, 1);
    
    // Knott-farge
    juce::Colour sliderColor = juce::Colours::cyan.interpolatedWith (juce::Colours::hotpink, intensity);
    waveSlider.setColour(juce::Slider::rotarySliderFillColourId, sliderColor);
    waveSlider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::black.withAlpha(0.15f));
}

void NewwaveknobAudioProcessorEditor::resized()
{
    // Knotten tar nå opp mesteparten av plassen i det mindre vinduet
    waveSlider.setBounds (25, 60, 200, 200);
}
