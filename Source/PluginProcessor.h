#pragma once
#include <JuceHeader.h>
#include "CombFilter.h"
#include "Distortion.h"

class PlayableFlangeAudioProcessor : public juce::AudioProcessor
{
public:
    PlayableFlangeAudioProcessor();
    ~PlayableFlangeAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "Parameters", createParameterLayout() };

private:
    CombFilter  combFilter_;
    Distortion  distortion_;

    std::atomic<float>* feedbackParam_    { nullptr };
    std::atomic<float>* distortionParam_  { nullptr };
    std::atomic<float>* mixParam_         { nullptr };
    std::atomic<float>* preDistParam_     { nullptr };
    std::atomic<float>* distModeParam_    { nullptr };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayableFlangeAudioProcessor)
};
