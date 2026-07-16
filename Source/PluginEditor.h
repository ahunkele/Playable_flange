#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class PlayableFlangeAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit PlayableFlangeAudioProcessorEditor(PlayableFlangeAudioProcessor&);
    ~PlayableFlangeAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    PlayableFlangeAudioProcessor& processor_;

    juce::Slider feedbackSlider_;
    juce::Slider distortionSlider_;
    juce::Slider mixSlider_;
    juce::Label  feedbackLabel_;
    juce::Label  distortionLabel_;
    juce::Label  mixLabel_;
    juce::ToggleButton preDistButton_ { "Pre Distortion" };
    juce::ComboBox     distModeBox_;
    juce::Label        distModeLabel_;

    using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    SliderAttachment   feedbackAttach_;
    SliderAttachment   distortionAttach_;
    SliderAttachment   mixAttach_;
    ButtonAttachment   preDistAttach_;
    ComboBoxAttachment distModeAttach_;

    void setupSlider(juce::Slider& s, juce::Label& l, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayableFlangeAudioProcessorEditor)
};
