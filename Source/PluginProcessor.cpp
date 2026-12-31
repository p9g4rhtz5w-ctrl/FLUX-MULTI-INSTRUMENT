#include "PluginProcessor.h"
#include "PluginEditor.h"

FluxProcessor::FluxProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      params (*this, nullptr, "FLUX", layout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout FluxProcessor::layout()
{
    using P = juce::AudioParameterFloat;
    return { std::make_unique<P> (juce::ParameterID { "volume", 1 }, "Volume",
                                  juce::NormalisableRange<float> (0.0f, 1.0f), 0.8f),
             std::make_unique<P> (juce::ParameterID { "pan", 1 }, "Pan",
                                  juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f) };
}

bool FluxProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto out = l.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void FluxProcessor::prepareToPlay (double sr, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate (sr);
    keyboardState.reset();
    load.reset (sr, samplesPerBlock);
    gainL.reset (sr, 0.02);
    gainR.reset (sr, 0.02);
    sustainSent = false;
}

void FluxProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    juce::AudioProcessLoadMeasurer::ScopedTimer timer (load, buffer.getNumSamples());
    const int n = buffer.getNumSamples();
    buffer.clear();

    keyboardState.processNextMidiBuffer (midi, 0, n, true);
    if (const bool s = sustain.load(); s != sustainSent)
    {
        midi.addEvent (juce::MidiMessage::controllerEvent (1, 64, s ? 127 : 0), 0);
        sustainSent = s;
    }

    synth.setPolyphony (polyphony.load());
    synth.renderNextBlock (buffer, midi, 0, n);
    voiceCount = synth.activeVoices();

    const float vol = params.getRawParameterValue ("volume")->load();
    const float pan = params.getRawParameterValue ("pan")->load();
    gainL.setTargetValue (vol * juce::jmin (1.0f, 1.0f - pan));
    gainR.setTargetValue (vol * juce::jmin (1.0f, 1.0f + pan));

    if (buffer.getNumChannels() > 1)
    {
        for (int i = 0; i < n; ++i)
        {
            buffer.getWritePointer (0)[i] *= gainL.getNextValue();
            buffer.getWritePointer (1)[i] *= gainR.getNextValue();
        }
    }
    else
        buffer.applyGain (vol);

    peakL = buffer.getMagnitude (0, 0, n);
    peakR = buffer.getMagnitude (buffer.getNumChannels() > 1 ? 1 : 0, 0, n);
    scope.push (buffer.getReadPointer (0), n);
}

void FluxProcessor::getStateInformation (juce::MemoryBlock& data)
{
    auto state = params.copyState();
    state.setProperty ("category", category.load(), nullptr);
    state.setProperty ("tab", tab.load(), nullptr);
    state.setProperty ("polyphony", polyphony.load(), nullptr);
    state.setProperty ("velocity", velocity.load(), nullptr);
    state.setProperty ("octave", octave.load(), nullptr);
    state.setProperty ("chord", chord.load(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, data);
}

void FluxProcessor::setStateInformation (const void* data, int size)
{
    auto xml = getXmlFromBinary (data, size);
    if (xml == nullptr || ! xml->hasTagName (params.state.getType())) return;
    const auto state = juce::ValueTree::fromXml (*xml);
    category  = juce::jlimit (0, 9, (int) state.getProperty ("category", 0));
    tab       = juce::jlimit (0, 4, (int) state.getProperty ("tab", 0));
    polyphony = juce::jlimit (1, 32, (int) state.getProperty ("polyphony", 16));
    velocity  = juce::jlimit (1, 100, (int) state.getProperty ("velocity", 100));
    octave    = juce::jlimit (-2, 2, (int) state.getProperty ("octave", 0));
    chord     = (bool) state.getProperty ("chord", false);
    params.replaceState (state);
}

juce::AudioProcessorEditor* FluxProcessor::createEditor() { return new FluxEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()  { return new FluxProcessor(); }
