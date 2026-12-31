#pragma once
#include "Theme.h"
#include "../PluginProcessor.h"

namespace flux
{
// Lista de categorias, imagen principal, navegador de presets y ficha.
class BrowserArea : public juce::Component
{
public:
    explicit BrowserArea (FluxProcessor&);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void select (int category);
private:
    FluxProcessor& proc;
    juce::Image hero, thumb;
};
}
