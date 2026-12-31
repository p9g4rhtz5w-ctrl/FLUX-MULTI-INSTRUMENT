#include "BrowserArea.h"
#include "BinaryData.h"

namespace flux
{
namespace
{
    // Coordenadas locales: origen en (0, 95) de la referencia.
    const juce::Rectangle<int> list (13, 20, 150, 330), heroR (173, 22, 456, 327),
                               browser (1157, 4, 277, 348), info (1439, 4, 221, 348),
                               prev (178, 265, 36, 40), next (588, 265, 36, 40);
}

BrowserArea::BrowserArea (FluxProcessor& p) : proc (p)
{
    hero  = juce::ImageCache::getFromMemory (BinaryData::guitar_hero_png,  BinaryData::guitar_hero_pngSize);
    thumb = juce::ImageCache::getFromMemory (BinaryData::guitar_thumb_png, BinaryData::guitar_thumb_pngSize);
}

void BrowserArea::select (int c)
{
    proc.category = (c + 10) % 10;
    repaint();
}

void BrowserArea::paint (juce::Graphics& g)
{
    const int cat = proc.category;
    const juce::String name (categories[cat]);

    drawPanel (g, list);
    drawText (g, "INSTRUMENTS", { 23, 26, 135, 24 }, 17.0f, col::text, juce::Justification::centredLeft, true);
    for (int i = 0; i < 10; ++i)
    {
        const juce::Rectangle<int> row (15, 58 + i * 29, 146, 29);
        if (i == cat) { g.setColour (col::violet.withAlpha (0.85f)); g.fillRoundedRectangle (row.toFloat(), 5.0f); }
        drawText (g, categories[i], row.withTrimmedLeft (38), 15.0f);
        g.setColour (i == cat ? juce::Colours::white : col::dim);
        g.drawEllipse ((float) row.getX() + 13.0f, (float) row.getCentreY() - 5.0f, 10.0f, 10.0f, 1.5f);
    }

    drawPanel (g, heroR);
    if (cat == 0)
        g.drawImage (hero, heroR.reduced (1).toFloat());
    else
        drawText (g, "Foto de " + name + " pendiente", heroR.withTrimmedBottom (60), 20.0f, col::dim,
                  juce::Justification::centred);
    g.setColour (juce::Colour (0xc0060818));
    g.fillRect (heroR.getX() + 1, 260, heroR.getWidth() - 2, 52);
    drawText (g, name, { 220, 264, 330, 22 }, 19.0f, col::text, juce::Justification::centredLeft, true);
    drawText (g, "Sonido de prueba (provisional)", { 220, 287, 340, 20 }, 15.0f);
    drawText (g, "<", prev, 30.0f, col::text, juce::Justification::centred);
    drawText (g, ">", next, 30.0f, col::text, juce::Justification::centred);

    drawPanel (g, browser);
    drawText (g, "PRESET BROWSER", { 1170, 12, 250, 24 }, 17.0f, col::text, juce::Justification::centredLeft, true);
    g.setColour (col::edge);
    g.drawRoundedRectangle (1168.0f, 43.0f, 255.0f, 28.0f, 5.0f, 1.0f);
    drawText (g, "Buscador: pendiente (Etapa 2)", { 1180, 43, 240, 28 }, 14.0f, col::dim);
    g.setColour (col::violet.withAlpha (0.85f));
    g.fillRoundedRectangle (1166.0f, 80.0f, 250.0f, 26.0f, 4.0f);
    drawText (g, name, { 1180, 80, 200, 26 }, 15.0f, col::text, juce::Justification::centredLeft, true);
    if (cat == 0)
    {
        const char* folders[] = { "Champeta Guitar", "Afrobeat Guitar", "Reggaeton Guitar", "Reggae Guitar",
                                  "Bachata Guitar", "Rock Guitar", "Electrica Clean", "Electrica Distorsion",
                                  "Acustica Nylon", "Acustica Steel", "12 Cuerdas" };
        for (int i = 0; i < 11; ++i)
        {
            drawText (g, folders[i], { 1200, 108 + i * 21, 180, 21 }, 14.0f);
            drawText (g, "0", { 1385, 108 + i * 21, 30, 21 }, 13.0f, col::dim, juce::Justification::centredRight);
        }
    }
    else
        drawText (g, "Sin bibliotecas instaladas", { 1175, 120, 240, 40 }, 14.0f, col::dim);

    drawPanel (g, info);
    const juce::Rectangle<int> pic (1449, 15, 201, 128);
    if (cat == 0) g.drawImage (thumb, pic.toFloat());
    else          drawText (g, "Sin foto", pic, 15.0f, col::dim, juce::Justification::centred);
    drawText (g, "Sonido de prueba", { 1451, 148, 200, 26 }, 18.0f, col::text, juce::Justification::centredLeft, true);
    const juce::String keys[] = { "Category:", "Genre:", "Type:", "Size:" },
                       vals[] = { name, "-", "Oscilador", "0 MB" };
    for (int i = 0; i < 4; ++i)
    {
        drawText (g, keys[i], { 1451, 182 + i * 23, 85, 22 }, 14.0f, col::dim.brighter());
        drawText (g, vals[i], { 1538, 182 + i * 23, 110, 22 }, 14.0f);
    }
    drawText (g, "No es un instrumento real. Las muestras llegan en la Etapa 3.", { 1451, 280, 198, 58 },
              13.0f, col::amber);
}

void BrowserArea::mouseDown (const juce::MouseEvent& e)
{
    const auto p = e.getPosition();
    for (int i = 0; i < 10; ++i)
        if (juce::Rectangle<int> (15, 58 + i * 29, 146, 29).contains (p)) select (i);
    if (prev.contains (p)) select (proc.category - 1);
    if (next.contains (p)) select (proc.category + 1);
}
}
