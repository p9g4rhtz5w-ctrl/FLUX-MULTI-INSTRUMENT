#include "SynthEngine.h"

namespace flux
{
namespace
{
struct TestSound : juce::SynthesiserSound
{
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

// Diente de sierra con PolyBLEP, filtro paso bajo de un polo y ADSR.
struct TestVoice : juce::SynthesiserVoice
{
    bool canPlaySound (juce::SynthesiserSound* s) override
    {
        return dynamic_cast<TestSound*> (s) != nullptr;
    }

    void startNote (int note, float velocity, juce::SynthesiserSound*, int wheel) override
    {
        midiNote = note;
        level = 0.18f * velocity;
        phase = 0.0;
        low = 0.0f;
        env.setSampleRate (getSampleRate());
        env.setParameters ({ 0.005f, 0.25f, 0.6f, 0.3f });
        env.reset();
        env.noteOn();
        pitchWheelMoved (wheel);
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff) { env.noteOff(); return; }
        env.reset();
        clearCurrentNote();
    }

    void pitchWheelMoved (int value) override   // rango: +/- 2 semitonos
    {
        const double semis = 2.0 * (value - 8192) / 8192.0;
        const double hz = 440.0 * std::pow (2.0, (midiNote - 69 + semis) / 12.0);
        step = hz / getSampleRate();
    }

    void controllerMoved (int, int) override {}

    void renderNextBlock (juce::AudioBuffer<float>& out, int start, int count) override
    {
        if (! isVoiceActive()) return;
        const float coeff = (float) (1.0 - std::exp (-juce::MathConstants<double>::twoPi
                                                     * 3500.0 / getSampleRate()));
        for (int i = start; i < start + count; ++i)
        {
            double saw = 2.0 * phase - 1.0;
            if (phase < step)            { const double t = phase / step;         saw -= t + t - t * t - 1.0; }
            else if (phase > 1.0 - step) { const double t = (phase - 1.0) / step; saw -= t * t + t + t + 1.0; }
            phase += step;
            if (phase >= 1.0) phase -= 1.0;

            low += coeff * ((float) saw - low);
            const float s = low * level * env.getNextSample();
            for (int ch = 0; ch < out.getNumChannels(); ++ch)
                out.addSample (ch, i, s);

            if (! env.isActive()) { clearCurrentNote(); break; }
        }
    }

    juce::ADSR env;
    double phase = 0.0, step = 0.0;
    float level = 0.0f, low = 0.0f;
    int midiNote = 60;
};
}

SynthEngine::SynthEngine()
{
    for (int i = 0; i < maxVoices; ++i) addVoice (new TestVoice());
    addSound (new TestSound());
}

int SynthEngine::activeVoices() const
{
    int n = 0;
    for (auto* v : voices) if (v->isVoiceActive()) ++n;
    return n;
}

juce::SynthesiserVoice* SynthEngine::findFreeVoice (juce::SynthesiserSound* sound, int channel,
                                                    int note, bool steal) const
{
    if (activeVoices() >= limit.load())
    {
        // Roba la voz ACTIVA mas antigua (nunca una libre: subiria la polifonia).
        juce::SynthesiserVoice* oldest = nullptr;
        for (auto* v : voices)
            if (v->isVoiceActive() && (oldest == nullptr || v->wasStartedBefore (*oldest)))
                oldest = v;
        return steal ? oldest : nullptr;
    }
    return juce::Synthesiser::findFreeVoice (sound, channel, note, steal);
}
}
