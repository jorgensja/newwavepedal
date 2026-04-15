#include "PluginProcessor.h"
#include "PluginEditor.h"

// 1. Constructor
NewwaveknobAudioProcessor::NewwaveknobAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
      treeState (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

NewwaveknobAudioProcessor::~NewwaveknobAudioProcessor() {}

// 2. Parameter Layout
juce::AudioProcessorValueTreeState::ParameterLayout NewwaveknobAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("wave", "New Wave", 0.0f, 100.0f, 0.0f));
    return { params.begin(), params.end() };
}

// 3. PrepareToPlay
void NewwaveknobAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = juce::uint32 (samplesPerBlock);
    spec.numChannels = juce::uint32 (getTotalNumOutputChannels());

    fxChain.prepare (spec);
    
    auto& chorus = fxChain.get<0>();
    chorus.setRate (1.5f);     
    chorus.setCentreDelay (7.0f); 
    chorus.setFeedback (0.2f);    
}

// 4. ProcessBlock
void NewwaveknobAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float waveValue = treeState.getRawParameterValue ("wave")->load() / 100.0f; 

    auto& chorus = fxChain.get<0>();
    chorus.setDepth (waveValue * 0.5f); 
    chorus.setMix (waveValue * 0.8f);   

    auto& reverb = fxChain.get<1>();
    juce::dsp::Reverb::Parameters revParams;
    revParams.roomSize = 0.5f + (waveValue * 0.4f); 
    revParams.damping = 0.3f;
    revParams.wetLevel = waveValue * 0.5f;          
    revParams.dryLevel = 1.0f - (waveValue * 0.2f); 
    reverb.setParameters (revParams);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    fxChain.process (context);
}

// --- Standard JUCE-metoder ---

void NewwaveknobAudioProcessor::releaseResources() {}

#ifndef JucePlugin_PreferredChannelConfigurations
bool NewwaveknobAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}
#endif

const juce::String NewwaveknobAudioProcessor::getName() const { return JucePlugin_Name; }
bool NewwaveknobAudioProcessor::acceptsMidi() const { return false; }
bool NewwaveknobAudioProcessor::producesMidi() const { return false; }
bool NewwaveknobAudioProcessor::isMidiEffect() const { return false; }
double NewwaveknobAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int NewwaveknobAudioProcessor::getNumPrograms() { return 1; }
int NewwaveknobAudioProcessor::getCurrentProgram() { return 0; }
void NewwaveknobAudioProcessor::setCurrentProgram (int index) {}
const juce::String NewwaveknobAudioProcessor::getProgramName (int index) { return {}; }
void NewwaveknobAudioProcessor::changeProgramName (int index, const juce::String& newName) {}
bool NewwaveknobAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* NewwaveknobAudioProcessor::createEditor() { return new NewwaveknobAudioProcessorEditor (*this); }
void NewwaveknobAudioProcessor::getStateInformation (juce::MemoryBlock& destData) {}
void NewwaveknobAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new NewwaveknobAudioProcessor(); }
