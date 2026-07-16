#include "PluginEditor.h"

PlayableFlangeAudioProcessorEditor::PlayableFlangeAudioProcessorEditor(
    PlayableFlangeAudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor_(p),
      feedbackAttach_   (p.apvts, "feedback",      feedbackSlider_),
      distortionAttach_ (p.apvts, "distortion",    distortionSlider_),
      mixAttach_        (p.apvts, "mix",            mixSlider_),
      preDistAttach_    (p.apvts, "preDistortion",  preDistButton_),
      distModeAttach_   (p.apvts, "distMode",       distModeBox_)
{
    setupSlider(feedbackSlider_,   feedbackLabel_,   "Feedback");
    setupSlider(distortionSlider_, distortionLabel_, "Drive");
    setupSlider(mixSlider_,        mixLabel_,        "Mix");

    preDistButton_.setColour(juce::ToggleButton::textColourId, juce::Colours::white);
    preDistButton_.setColour(juce::ToggleButton::tickColourId, juce::Colours::cyan);
    addAndMakeVisible(preDistButton_);

    distModeBox_.addItem("Soft",  1);
    distModeBox_.addItem("Fold",  2);
    distModeBox_.addItem("Crush", 3);
    distModeBox_.addItem("Shred", 4);
    distModeBox_.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff0d0d1a));
    distModeBox_.setColour(juce::ComboBox::textColourId,       juce::Colours::cyan);
    distModeBox_.setColour(juce::ComboBox::outlineColourId,    juce::Colours::cyan.withAlpha(0.4f));
    distModeBox_.setColour(juce::ComboBox::arrowColourId,      juce::Colours::cyan);
    addAndMakeVisible(distModeBox_);

    distModeLabel_.setText("Dist Mode", juce::dontSendNotification);
    distModeLabel_.setJustificationType(juce::Justification::centredRight);
    distModeLabel_.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(distModeLabel_);

    setSize(420, 250);
}

void PlayableFlangeAudioProcessorEditor::setupSlider(juce::Slider& s,
                                                      juce::Label& l,
                                                      const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::cyan);
    s.setColour(juce::Slider::textBoxTextColourId,      juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId,   juce::Colours::transparentBlack);
    addAndMakeVisible(s);

    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(l);
}

void PlayableFlangeAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a2e));

    g.setColour(juce::Colours::cyan.withAlpha(0.3f));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(4.0f), 6.0f, 1.0f);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(16.0f, juce::Font::bold));
    g.drawText("Playable Flange", getLocalBounds().removeFromTop(28),
               juce::Justification::centred);
}

void PlayableFlangeAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(8);
    area.removeFromTop(28);  // title bar

    // Bottom row: "Dist Mode" label + ComboBox
    auto bottomRow = area.removeFromBottom(36);
    area.removeFromBottom(6);  // gap above bottom row

    const int labelH  = 18;
    const int toggleH = 30;
    const int colW    = area.getWidth() / 4;

    auto makeKnobCol = [&](juce::Slider& s, juce::Label& l) {
        auto col = area.removeFromLeft(colW);
        l.setBounds(col.removeFromBottom(labelH));
        s.setBounds(col);
    };

    makeKnobCol(feedbackSlider_,   feedbackLabel_);
    makeKnobCol(distortionSlider_, distortionLabel_);
    makeKnobCol(mixSlider_,        mixLabel_);

    auto toggleArea = area;
    preDistButton_.setBounds(toggleArea.withSizeKeepingCentre(colW - 10, toggleH));

    // Bottom row layout
    const int modeLabelW = 80;
    distModeLabel_.setBounds(bottomRow.removeFromLeft(modeLabelW));
    bottomRow.removeFromLeft(6);
    distModeBox_.setBounds(bottomRow);
}
