#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "JerryTronDSP.h"

class JerryTronProcessor : public juce::AudioProcessor
{
public:
    JerryTronProcessor();
    ~JerryTronProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.3; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

private:
    double sr = 44100.0;
    jerrytron::EnvelopeFollower env;
    jerrytron::SVF filters[2];
    jerrytron::ControlSmoother ctrlSm;

    juce::SmoothedValue<float> peakSm, gainSm, outSm;

    std::atomic<float>* pMode  = nullptr;
    std::atomic<float>* pPeak  = nullptr;
    std::atomic<float>* pGain  = nullptr;
    std::atomic<float>* pRange = nullptr;
    std::atomic<float>* pDrive = nullptr;
    std::atomic<float>* pOut   = nullptr;
    std::atomic<float>* pSweep  = nullptr;
    std::atomic<float>* pAttack = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JerryTronProcessor)
};
