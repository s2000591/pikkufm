#include "PluginProcessor.h"
#include "PluginEditor.h"

PikkufmProcessor::PikkufmProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", pf::createLayout())
{
}

bool PikkufmProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void PikkufmProcessor::prepareToPlay (double sampleRate, int)
{
    engine.setParams (readParams());
    engine.prepare (sampleRate);
    safety.prepare (sampleRate);
    prepared = true;
}

pf::Params PikkufmProcessor::readParams() const
{
    return pf::paramsFrom ([this] (const juce::String& pid) { return apvts.getRawParameterValue (pid)->load(); });
}

void PikkufmProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    if (! prepared || buffer.getNumChannels() < 2)
        return;

    engine.setParams (readParams());
    {
        double bpm = 120.0, ppq = 0.0;
        bool playing = false;
        if (auto* ph = getPlayHead())
            if (auto pos = ph->getPosition())
            {
                if (auto b = pos->getBpm()) bpm = *b;
                if (auto q = pos->getPpqPosition()) ppq = *q;
                playing = pos->getIsPlaying();
            }
        engine.setTransport (bpm, ppq, playing);
    }

    float* L = buffer.getWritePointer (0);
    float* R = buffer.getWritePointer (1);
    const int total = buffer.getNumSamples();
    int cursor = 0;
    for (const auto meta : midi)
    {
        const int at = juce::jlimit (0, total, meta.samplePosition);
        if (at > cursor)
        {
            engine.render (L + cursor, R + cursor, at - cursor);
            cursor = at;
        }
        const auto m = meta.getMessage();
        if (m.isNoteOn())
            engine.noteOn (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff())
            engine.noteOff (m.getNoteNumber());
        else if (m.isAllNotesOff() || m.isAllSoundOff())
            engine.allNotesOff (m.isAllSoundOff());
    }
    if (cursor < total)
        engine.render (L + cursor, R + cursor, total - cursor);

    safety.process (L, R, total);
    for (int ch = 2; ch < buffer.getNumChannels(); ++ch)
        buffer.clear (ch, 0, total);
}

int PikkufmProcessor::getNumPrograms() { return (int) pf::presets().size(); }

const juce::String PikkufmProcessor::getProgramName (int index)
{
    const auto& p = pf::presets();
    return juce::isPositiveAndBelow (index, (int) p.size()) ? pf::u8 (p[(size_t) index].name) : juce::String();
}

void PikkufmProcessor::setCurrentProgram (int index)
{
    const auto& presets = pf::presets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size()))
        return;
    currentProgram = index;
    pf::paramsTo (presets[(size_t) index].p, [this] (const juce::String& pid, float value)
    {
        if (auto* rp = apvts.getParameter (pid))
            rp->setValueNotifyingHost (rp->convertTo0to1 (value));
    });
}

juce::AudioProcessorEditor* PikkufmProcessor::createEditor() { return new PikkufmEditor (*this); }

void PikkufmProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void PikkufmProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

#ifndef PF_NO_PLUGIN_ENTRY
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PikkufmProcessor(); }
#endif
