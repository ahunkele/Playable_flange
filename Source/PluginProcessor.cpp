#include "PluginProcessor.h"
#include "PluginEditor.h"

PlayableFlangeAudioProcessor::PlayableFlangeAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    feedbackParam_   = apvts.getRawParameterValue("feedback");
    distortionParam_ = apvts.getRawParameterValue("distortion");
    mixParam_        = apvts.getRawParameterValue("mix");
    preDistParam_    = apvts.getRawParameterValue("preDistortion");
    distModeParam_   = apvts.getRawParameterValue("distMode");
}

juce::AudioProcessorValueTreeState::ParameterLayout
PlayableFlangeAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "feedback", 1 },
        "Feedback",
        juce::NormalisableRange<float>(0.0f, 0.99f, 0.01f),
        0.85f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "distortion", 1 },
        "Distortion",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "mix", 1 },
        "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.8f));

    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { "preDistortion", 1 },
        "Pre Distortion",
        true));

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "distMode", 1 },
        "Distortion Mode",
        juce::StringArray { "Soft", "Fold", "Crush", "Shred" },
        0));

    return layout;
}

void PlayableFlangeAudioProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/)
{
    combFilter_.prepare(sampleRate);
    combFilter_.setFeedback(0.85f);
    combFilter_.setDelayFromFrequency(440.0);
    distortion_.setDrive(0.5f);
}

void PlayableFlangeAudioProcessor::releaseResources()
{
    combFilter_.reset();
}

bool PlayableFlangeAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void PlayableFlangeAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                 juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    const float feedback  = feedbackParam_->load();
    const float distDrive = distortionParam_->load();
    const float mix       = mixParam_->load();
    const bool  preDist   = preDistParam_->load() >= 0.5f;

    combFilter_.setFeedback(feedback);
    distortion_.setDrive(distDrive);
    distortion_.setMode(static_cast<Distortion::Mode>(static_cast<int>(distModeParam_->load())));

    // Tune comb filter to the most recent MIDI NoteOn in this block
    for (const auto meta : midiMessages)
    {
        const auto msg = meta.getMessage();
        if (msg.isNoteOn() && msg.getVelocity() > 0)
        {
            const int    note = msg.getNoteNumber();
            const double freq = 440.0 * std::pow(2.0, (note - 69) / 12.0);
            combFilter_.setDelayFromFrequency(freq);
        }
    }

    const int numChannels = buffer.getNumChannels();
    const int numSamples  = buffer.getNumSamples();

    for (int s = 0; s < numSamples; ++s)
    {
        // Mono-sum input for the shared comb filter
        float monoIn = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
            monoIn += buffer.getSample(ch, s);
        monoIn /= static_cast<float>(numChannels);

        float wet;
        if (preDist)
        {
            float distorted = distortion_.processSample(monoIn);
            wet = combFilter_.processSample(distorted);
        }
        else
        {
            float combed = combFilter_.processSample(monoIn);
            wet = distortion_.processSample(combed);
        }

        for (int ch = 0; ch < numChannels; ++ch)
        {
            const float dry = buffer.getSample(ch, s);
            buffer.setSample(ch, s, dry * (1.0f - mix) + wet * mix);
        }
    }
}

juce::AudioProcessorEditor* PlayableFlangeAudioProcessor::createEditor()
{
    return new PlayableFlangeAudioProcessorEditor(*this);
}

void PlayableFlangeAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PlayableFlangeAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PlayableFlangeAudioProcessor();
}
