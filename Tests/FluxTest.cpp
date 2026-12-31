// Prueba automatica: audio, controles, estado y captura de la interfaz.
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"
#include <iostream>

static int failures = 0;
static void check (bool ok, const char* what)
{
    std::cout << (ok ? "OK    " : "FALLO ") << what << std::endl;
    if (! ok) ++failures;
}

static float run (FluxProcessor& p, juce::MidiBuffer midi, int blocks, float* right = nullptr)
{
    juce::AudioBuffer<float> b (2, 512);
    float peak = 0.0f, peakR = 0.0f;
    for (int i = 0; i < blocks; ++i)
    {
        p.processBlock (b, midi);
        midi.clear();
        peak  = juce::jmax (peak,  b.getMagnitude (0, 0, 512));
        peakR = juce::jmax (peakR, b.getMagnitude (1, 0, 512));
    }
    if (right != nullptr) *right = peakR;
    return peak;
}

static juce::MidiBuffer note (bool on, int n)
{
    juce::MidiBuffer m;
    m.addEvent (on ? juce::MidiMessage::noteOn (1, n, 0.8f) : juce::MidiMessage::noteOff (1, n), 0);
    return m;
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    FluxProcessor p;
    p.setPlayConfigDetails (0, 2, 44100.0, 512);
    p.prepareToPlay (44100.0, 512);

    check (run (p, {}, 10) < 1.0e-9f, "silencio sin notas");
    check (run (p, note (true, 60), 10) > 0.01f, "una nota MIDI produce audio");
    run (p, note (false, 60), 80);
    check (p.voiceCount == 0, "la voz se libera al soltar");

    p.sustain = true;
    run (p, note (true, 60), 2);
    run (p, note (false, 60), 80);
    check (p.voiceCount == 1, "sustain mantiene la nota");
    p.sustain = false;
    run (p, {}, 80);
    check (p.voiceCount == 0, "al quitar sustain se libera");

    p.polyphony = 2;
    for (int n : { 60, 64, 67, 71 }) run (p, note (true, n), 2);
    check (p.voiceCount == 2, "limite de polifonia");
    for (int n : { 60, 64, 67, 71 }) run (p, note (false, n), 1);
    run (p, {}, 80);

    auto set = [&p] (const char* id, float v) { auto* q = p.params.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (v)); };
    set ("pan", -1.0f);
    run (p, {}, 4);
    float right = 1.0f;
    check (run (p, note (true, 60), 10, &right) > 0.01f && right < 1.0e-6f, "pan a la izquierda");
    set ("volume", 0.0f);
    run (p, {}, 4);
    check (run (p, {}, 4) < 1.0e-6f, "volumen en cero silencia");
    run (p, note (false, 60), 80);
    set ("volume", 0.8f); set ("pan", 0.0f);

    p.category = 3; p.octave = 1;
    juce::MemoryBlock state;
    p.getStateInformation (state);
    FluxProcessor q;
    q.setStateInformation (state.getData(), (int) state.getSize());
    check (q.category == 3 && q.octave == 1 && q.polyphony == 2, "el estado se guarda y se recupera");

    p.category = 0; p.octave = 0; p.polyphony = 16;
    run (p, {}, 100);
    std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());
    auto& canvas = static_cast<FluxEditor*> (ed.get())->getCanvas();
    ed->setSize (1672, 909);

    for (int n : { 55, 59, 62, 76 }) run (p, note (true, n), 1);
    juce::AudioBuffer<float> b (2, 512);
    juce::MidiBuffer m;
    for (int i = 0; i < 12; ++i)
    {
        for (int k = 0; k < 3; ++k) p.processBlock (b, m);
        canvas.refresh();
    }

    const juce::File dir (argc > 1 ? juce::String (argv[1]) : juce::String ("."));
    auto shot = [&] (const juce::String& name)
    {
        auto f = dir.getChildFile (name);
        f.deleteFile();
        juce::FileOutputStream out (f);
        juce::PNGImageFormat().writeImageToStream (ed->createComponentSnapshot (ed->getLocalBounds()), out);
    };
    shot ("play.png");
    canvas.showTab (1);
    shot ("libreria.png");

    std::cout << failures << " fallos" << std::endl;
    return failures == 0 ? 0 : 1;
}
