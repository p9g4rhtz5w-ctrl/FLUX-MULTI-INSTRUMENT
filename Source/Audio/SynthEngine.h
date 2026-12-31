#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>

// Motor PROVISIONAL (Etapa 1): un solo sonido de prueba.
// En la Etapa 3 se sustituye por el motor de muestras.
namespace flux
{
class SynthEngine : public juce::Synthesiser
{
public:
    SynthEngine();
    void setPolyphony (int voicesAllowed)   { limit = juce::jlimit (1, maxVoices, voicesAllowed); }
    int  activeVoices() const;
    static constexpr int maxVoices = 32;

protected:
    juce::SynthesiserVoice* findFreeVoice (juce::SynthesiserSound*, int channel,
                                           int note, bool steal) const override;
private:
    std::atomic<int> limit { 16 };
};
}
