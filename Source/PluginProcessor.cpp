#include "PluginProcessor.h"

JerryTronProcessor::JerryTronProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    pMode  = apvts.getRawParameterValue ("mode");
    pPeak  = apvts.getRawParameterValue ("peak");
    pGain  = apvts.getRawParameterValue ("gain");
    pRange = apvts.getRawParameterValue ("range");
    pDrive = apvts.getRawParameterValue ("drive");
    pOut   = apvts.getRawParameterValue ("output");
    pSweep  = apvts.getRawParameterValue ("sweep");
    pAttack = apvts.getRawParameterValue ("attack");
}

juce::AudioProcessorValueTreeState::ParameterLayout JerryTronProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "mode", 1 }, "Mode",
                                                        StringArray { "LP", "BP", "HP" }, 1));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "peak", 1 }, "Peak",
                                                       NormalisableRange<float> (0.0f, 10.0f, 0.01f), 6.0f));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Gain",
                                                       NormalisableRange<float> (0.0f, 10.0f, 0.01f), 5.0f));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "range", 1 }, "Range",
                                                        StringArray { "Lo", "Hi" }, 0));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "drive", 1 }, "Drive",
                                                        StringArray { "Up", "Down" }, 0));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "output", 1 }, "Output",
                                                       NormalisableRange<float> (-24.0f, 12.0f, 0.1f), 0.0f,
                                                       AudioParameterFloatAttributes().withLabel ("dB")));
    // Extras beyond the original pedal
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "sweep", 1 }, "Sweep Width",
                                                       NormalisableRange<float> (2.0f, 6.0f, 0.01f), 4.5f,
                                                       AudioParameterFloatAttributes().withLabel ("oct")));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "attack", 1 }, "Attack",
                                                       NormalisableRange<float> (2.0f, 120.0f, 0.1f, 0.5f), 25.0f,
                                                       AudioParameterFloatAttributes().withLabel ("ms")));
    return layout;
}

bool JerryTronProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

void JerryTronProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    env.prepare (sr);
    ctrlSm.prepare (sr);
    for (auto& f : filters) f.reset();

    peakSm.reset (sr, 0.03);
    gainSm.reset (sr, 0.03);
    outSm.reset  (sr, 0.03);
    peakSm.setCurrentAndTargetValue (pPeak->load() / 10.0f);
    gainSm.setCurrentAndTargetValue (pGain->load() / 10.0f);
    outSm.setCurrentAndTargetValue  (juce::Decibels::decibelsToGain (pOut->load()));
}

void JerryTronProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numCh = juce::jmin (buffer.getNumChannels(), 2);
    const int n     = buffer.getNumSamples();

    const auto mode    = (jerrytron::Mode) (int) pMode->load();
    const bool rangeHi = pRange->load() > 0.5f;
    const bool driveUp = pDrive->load() < 0.5f;
    peakSm.setTargetValue (pPeak->load() / 10.0f);
    gainSm.setTargetValue (pGain->load() / 10.0f);
    outSm.setTargetValue  (juce::Decibels::decibelsToGain (pOut->load()));

    const float sweepOct = pSweep->load();
    ctrlSm.setAttackMs (pAttack->load());

    const float nyqLimit = (float) (0.45 * sr);
    const float piOverSr = juce::MathConstants<float>::pi / (float) sr;

    for (int i = 0; i < n; ++i)
    {
        // Envelope from the summed input so both channels sweep together.
        float in = 0.0f;
        for (int ch = 0; ch < numCh; ++ch) in += buffer.getSample (ch, i);
        in /= (float) juce::jmax (numCh, 1);

        const float e    = env.process (in);
        const float ctrl = ctrlSm.process (jerrytron::Mapper::controlFromEnvelope (e, gainSm.getNextValue()));
        const float fc   = juce::jmin (jerrytron::Mapper::cutoffHz (ctrl, rangeHi, driveUp, sweepOct), nyqLimit);
        const float q    = jerrytron::Mapper::q (peakSm.getNextValue());

        const float g = std::tan (fc * piOverSr);
        const float k = 1.0f / q;
        const float levelComp = jerrytron::Mapper::levelComp (q, mode);
        const float outGain   = outSm.getNextValue();

        for (int ch = 0; ch < numCh; ++ch)
        {
            const float x = buffer.getSample (ch, i);
            const float y = filters[ch].process (x, g, k, mode) * levelComp * outGain;
            buffer.setSample (ch, i, y);
        }
    }
}

juce::AudioProcessorEditor* JerryTronProcessor::createEditor()
{
    // Plain knobs/menus for now; a custom pedal-style UI can come later.
    return new juce::GenericAudioProcessorEditor (*this);
}

void JerryTronProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void JerryTronProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JerryTronProcessor();
}
