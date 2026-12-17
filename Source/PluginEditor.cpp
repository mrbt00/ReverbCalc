#include "PluginEditor.h"

namespace
{
    // Palette
    const juce::Colour deep     { 0xff0a0f14 };   // fond
    const juce::Colour text     { 0xfff2f6f8 };
    const juce::Colour dim      { 0x99d6e2ea };
    const juce::Colour mint     { 0xff2ee6b6 };   // vert d'eau
    const juce::Colour azure    { 0xff3d8bff };   // bleu
    const juce::Colour glassFill{ 0x12ffffff };
    const juce::Colour glassEdge{ 0x26ffffff };

    juce::ColourGradient accentGradient (juce::Rectangle<float> r)
    {
        return juce::ColourGradient (mint, r.getX(), r.getY(), azure, r.getRight(), r.getBottom(), false);
    }

    // Panneau de verre : remplissage translucide, reflet en haut, liseré lumineux
    void drawGlass (juce::Graphics& g, juce::Rectangle<float> r, float radius, float strength = 1.0f)
    {
        g.setColour (glassFill.withMultipliedAlpha (strength));
        g.fillRoundedRectangle (r, radius);

        // reflet (moitié haute)
        juce::ColourGradient sheen (juce::Colours::white.withAlpha (0.10f * strength), r.getX(), r.getY(),
                                    juce::Colours::white.withAlpha (0.0f), r.getX(), r.getY() + r.getHeight() * 0.55f, false);
        g.setGradientFill (sheen);
        g.fillRoundedRectangle (r, radius);

        // liseré : plus clair en haut qu'en bas
        juce::ColourGradient edge (juce::Colours::white.withAlpha (0.30f * strength), r.getX(), r.getY(),
                                   juce::Colours::white.withAlpha (0.06f * strength), r.getX(), r.getBottom(), false);
        g.setGradientFill (edge);
        g.drawRoundedRectangle (r.reduced (0.5f), radius, 1.0f);
    }

    double noteMs (double bpm, double division) { return 240000.0 / (bpm * division); }

    juce::String fmtMs (double ms)
    {
        return ms < 100.0 ? juce::String (ms, 1) + " ms"
                          : juce::String (juce::roundToInt (ms)) + " ms";
    }

    juce::String fmtTime (double ms)
    {
        return ms >= 1000.0 ? juce::String (ms / 1000.0, 2) + " s" : fmtMs (ms);
    }

    juce::String copyValue (double ms, bool allowSeconds)
    {
        if (allowSeconds && ms >= 1000.0) return juce::String (ms / 1000.0, 2);
        return ms < 100.0 ? juce::String (ms, 1) : juce::String (juce::roundToInt (ms));
    }

    struct ReverbPreset { const char* name; double preDiv; const char* preLabel; double totalDiv; const char* totalLabel; };

    const ReverbPreset presets[] =
    {
        { "Hall",     64.0,  "1/64",  1.0, "1 mesure" },
        { "Plate",    128.0, "1/128", 2.0, "1/2" },
        { "Room",     256.0, "1/256", 4.0, "1/4" },
        { "Ambiance", 512.0, "1/512", 8.0, "1/8" },
    };
}

//==============================================================================
GlassLookAndFeel::GlassLookAndFeel()
{
    setColour (juce::TextEditor::textColourId, text);
    setColour (juce::TextEditor::highlightColourId, mint.withAlpha (0.35f));
    setColour (juce::TextEditor::highlightedTextColourId, text);
    setColour (juce::CaretComponent::caretColourId, mint);
}

void GlassLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&,
                                             bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const float radius = r.getHeight() * 0.5f;

    if (b.getToggleState())
    {
        // état actif : verre teinté par le dégradé + halo
        for (int i = 3; i > 0; --i)
        {
            g.setColour (mint.withAlpha (0.06f * (float) i));
            g.fillRoundedRectangle (r.expanded (0.0f), radius);
        }
        g.setGradientFill (accentGradient (r));
        g.setOpacity (down ? 0.75f : 0.9f);
        g.fillRoundedRectangle (r, radius);
        g.setOpacity (1.0f);
        drawGlass (g, r, radius, 1.2f);
    }
    else
    {
        drawGlass (g, r, radius, down ? 1.8f : (highlighted ? 1.4f : 1.0f));
    }

    // Clignotement au tempo (bouton TAP)
    const float pulse = (float) b.getProperties().getWithDefault ("pulse", 0.0f);
    if (pulse > 0.01f)
    {
        g.setGradientFill (accentGradient (r));
        g.setOpacity (0.55f * pulse);
        g.fillRoundedRectangle (r, radius);
        g.setOpacity (1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.5f * pulse));
        g.drawRoundedRectangle (r.reduced (0.5f), radius, 1.5f);
    }
}

void GlassLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    g.setColour (b.getToggleState() ? juce::Colours::white : text);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText (b.getButtonText(), b.getLocalBounds(), juce::Justification::centred);
}

void GlassLookAndFeel::fillTextEditorBackground (juce::Graphics& g, int w, int h, juce::TextEditor&)
{
    auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.0f);
    g.setColour (juce::Colours::black.withAlpha (0.25f));
    g.fillRoundedRectangle (r, 16.0f);
}

void GlassLookAndFeel::drawTextEditorOutline (juce::Graphics& g, int w, int h, juce::TextEditor& ed)
{
    auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.0f);
    if (ed.hasKeyboardFocus (true))
    {
        g.setGradientFill (accentGradient (r));
        g.drawRoundedRectangle (r, 16.0f, 1.5f);
    }
    else
    {
        drawGlass (g, r, 16.0f, 0.8f);
    }
}

//==============================================================================
TempoVerbEditor::TempoVerbEditor (TempoVerbProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&lnf);
    setSize (560, 704);
    setWantsKeyboardFocus (true);

    tapButton.setClickingTogglesState (true);
    tapButton.setWantsKeyboardFocus (false);
    tapButton.onClick = [this] { setTapArmed (tapButton.getToggleState()); };
    addAndMakeVisible (tapButton);

    bpmBox.setJustification (juce::Justification::centred);
    bpmBox.setInputRestrictions (6, "0123456789.,");
    bpmBox.setFont (juce::FontOptions (30.0f, juce::Font::bold));
    bpmBox.setIndents (0, 8);
    bpmBox.onReturnKey = [this] { applyTypedBpm(); grabKeyboardFocus(); };
    bpmBox.onFocusLost = [this] { applyTypedBpm(); };
    bpmBox.onEscapeKey = [this] { refreshBpmBox(); grabKeyboardFocus(); };
    addAndMakeVisible (bpmBox);

    hostButton.setWantsKeyboardFocus (false);
    hostButton.setTooltip ("Reprend le tempo du projet");
    hostButton.onClick = [this]
    {
        const auto host = processor.getHostBpm();
        if (host > 0.0) processor.setBpm ((float) host);
        else { toastText = "Tempo du DAW indisponible"; toastTicks = 60; }
    };
    addAndMakeVisible (hostButton);

    refreshBpmBox();
    beatAnchorMs = juce::Time::getMillisecondCounterHiRes();
    startTimerHz (60);
}

TempoVerbEditor::~TempoVerbEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void TempoVerbEditor::setTapArmed (bool shouldBeArmed)
{
    tapArmed = shouldBeArmed;
    tapButton.setToggleState (shouldBeArmed, juce::dontSendNotification);
    tapButton.setButtonText (shouldBeArmed ? "TAP : ENTREE" : "TAP");
    tapTimes.clear();
    if (shouldBeArmed)
        grabKeyboardFocus();
    repaint();
}

void TempoVerbEditor::registerTap()
{
    const double now = juce::Time::getMillisecondCounterHiRes();

    if (! tapTimes.empty() && now - tapTimes.back() > 2000.0)
        tapTimes.clear();

    tapTimes.push_back (now);
    if (tapTimes.size() > 9)
        tapTimes.erase (tapTimes.begin());

    if (tapTimes.size() >= 2)
    {
        const double avgInterval = (tapTimes.back() - tapTimes.front()) / (double) (tapTimes.size() - 1);
        if (avgInterval > 0.0)
            processor.setBpm ((float) (60000.0 / avgInterval));
    }

    beatAnchorMs = now;                // le clignotement se cale sur le dernier tap
    tapFlash = 1.0f;
    repaint();
}

void TempoVerbEditor::applyTypedBpm()
{
    const auto typed = bpmBox.getText().replaceCharacter (',', '.').trim();
    const auto value = typed.getFloatValue();
    if (typed.isNotEmpty() && value > 0.0f)
        processor.setBpm (value);
    refreshBpmBox();
}

void TempoVerbEditor::refreshBpmBox()
{
    const auto bpm = processor.getBpm();
    const bool whole = std::abs (bpm - std::round (bpm)) < 0.005f;
    bpmBox.setText (whole ? juce::String (juce::roundToInt (bpm)) : juce::String (bpm, 2), false);
}

bool TempoVerbEditor::keyPressed (const juce::KeyPress& key)
{
    if (tapArmed && key == juce::KeyPress::returnKey) { registerTap(); return true; }
    if (tapArmed && key == juce::KeyPress::escapeKey) { setTapArmed (false); return true; }
    return false;
}

void TempoVerbEditor::mouseDown (const juce::MouseEvent& e)
{
    for (const auto& c : cells)
    {
        if (c.area.contains (e.getPosition()))
        {
            juce::SystemClipboard::copyTextToClipboard (c.copyText);
            toastText = "Copie : " + c.copyText;
            toastTicks = 45;
            repaint();
            break;
        }
    }
    grabKeyboardFocus();
}

void TempoVerbEditor::timerCallback()
{
    bool needsRepaint = false;

    const auto bpm = processor.getBpm();
    if (std::abs (bpm - lastBpm) > 0.0001f)
    {
        lastBpm = bpm;
        if (! bpmBox.hasKeyboardFocus (true))
            refreshBpmBox();
        needsRepaint = true;
    }

    if (tapFlash > 0.0f) { tapFlash = juce::jmax (0.0f, tapFlash - 0.04f); needsRepaint = true; }

    // Clignotement du TAP au tempo
    const float newPulse = computeBeatPulse();
    if (std::abs (newPulse - beatPulse) > 0.005f)
    {
        beatPulse = newPulse;
        tapButton.getProperties().set ("pulse", beatPulse);
        tapButton.repaint();
        repaint (tapButton.getBounds().expanded (16));
    }

    // Vumètre : montée instantanée, retombée ~ 20 dB/s, crête maintenue 1,5 s
    const float p0 = processor.popPeak (0);
    const float p1 = processor.getNumMeterChannels() > 1 ? processor.popPeak (1) : p0;   // mono : même niveau
    for (int ch = 0; ch < 2; ++ch)
    {
        const float peak = ch == 0 ? p0 : p1;
        const float db = juce::Decibels::gainToDecibels (peak, -100.0f);
        if (db >= -0.1f) clipTicks = 60;
        const float before = meterDb[ch];
        meterDb[ch] = juce::jmax (db, meterDb[ch] - 0.7f);
        if (meterDb[ch] >= holdDb[ch]) { holdDb[ch] = meterDb[ch]; holdTicks[ch] = 45; }
        else if (--holdTicks[ch] <= 0) holdDb[ch] = juce::jmax (meterDb[ch], holdDb[ch] - 1.0f);
        if (std::abs (before - meterDb[ch]) > 0.01f || holdTicks[ch] > 0) needsRepaint = true;
    }
    if (clipTicks > 0) { --clipTicks; needsRepaint = true; }
    if (toastTicks > 0)  { if (--toastTicks == 0) toastText.clear(); needsRepaint = true; }

    if (needsRepaint)
        repaint();
}

void TempoVerbEditor::renderBackground()
{
    const int w = juce::jmax (1, getWidth()), h = juce::jmax (1, getHeight());
    background = juce::Image (juce::Image::ARGB, w, h, true);
    juce::Graphics g (background);

    g.fillAll (deep);

    // Taches de couleur floues (dégradés radiaux) : l'effet "liquide" derrière le verre
    auto blob = [&] (float cx, float cy, float radius, juce::Colour c)
    {
        juce::ColourGradient grad (c, cx, cy, c.withAlpha (0.0f), cx + radius, cy, true);
        g.setGradientFill (grad);
        g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    };

    blob ((float) w * 0.15f, (float) h * 0.12f, (float) w * 0.55f, mint.withAlpha (0.35f));
    blob ((float) w * 0.95f, (float) h * 0.35f, (float) w * 0.60f, azure.withAlpha (0.38f));
    blob ((float) w * 0.25f, (float) h * 0.85f, (float) w * 0.55f, azure.withAlpha (0.22f));
    blob ((float) w * 0.80f, (float) h * 0.95f, (float) w * 0.45f, mint.withAlpha (0.20f));

    // léger vignettage
    juce::ColourGradient vignette (juce::Colours::transparentBlack, (float) w * 0.5f, (float) h * 0.45f,
                                   juce::Colours::black.withAlpha (0.45f), 0.0f, 0.0f, true);
    g.setGradientFill (vignette);
    g.fillRect (0, 0, w, h);
}

void TempoVerbEditor::resized()
{
    renderBackground();

    auto area = getLocalBounds().reduced (24);
    area.removeFromTop (48);
    auto row = area.removeFromTop (60);
    tapButton.setBounds (row.removeFromLeft (150));
    row.removeFromLeft (14);
    hostButton.setBounds (row.removeFromRight (130));
    row.removeFromRight (14);
    bpmBox.setBounds (row);

    area.removeFromTop (24);
    meterArea = area.removeFromTop (22).withSizeKeepingCentre (300, 22);
}

void TempoVerbEditor::paint (juce::Graphics& g)
{
    cells.clear();
    g.drawImageAt (background, 0, 0);

    const double bpm = processor.getBpm();
    auto area = getLocalBounds().reduced (24);

    // --- Titre
    auto title = area.removeFromTop (48);
    {
        auto t = title.removeFromLeft (220).toFloat();
        g.setGradientFill (accentGradient (t.withWidth (170.0f)));
        g.setFont (juce::FontOptions (26.0f, juce::Font::bold));
        g.drawText ("Reverb Calc", t, juce::Justification::centredLeft);
    }
    g.setColour (dim);
    g.setFont (juce::FontOptions (12.5f));
    g.drawText (tapArmed ? "Tape sur Entree  -  Echap pour sortir"
                         : "Clique sur TAP puis tape sur Entree",
                title, juce::Justification::centredRight);

    // Halo du clignotement au tempo
    if (beatPulse > 0.01f)
    {
        auto r = tapButton.getBounds().toFloat();
        for (int i = 1; i <= 4; ++i)
        {
            const float e = (float) i * 2.5f;
            g.setColour (mint.withAlpha (0.10f * beatPulse * (float) (5 - i) / 4.0f));
            g.drawRoundedRectangle (r.expanded (e), r.getHeight() * 0.5f + e, 2.5f);
        }
    }

    // Onde au tap
    if (tapFlash > 0.0f)
    {
        auto r = tapButton.getBounds().toFloat();
        const float grow = (1.0f - tapFlash) * 10.0f;
        g.setColour (mint.withAlpha (0.7f * tapFlash));
        g.drawRoundedRectangle (r.expanded (grow), r.getHeight() * 0.5f + grow, 2.0f);
    }

    auto controls = area.removeFromTop (60);
    g.setColour (dim);
    g.setFont (juce::FontOptions (11.0f));
    g.drawText ("BPM", bpmBox.getBounds().withY (controls.getBottom() + 4).withHeight (14),
                juce::Justification::centred);

    area.removeFromTop (24);
    area.removeFromTop (22);
    drawMeter (g);
    area.removeFromTop (22);

    auto drawCell = [&] (juce::Rectangle<int> r, const juce::String& s, juce::Colour c,
                         float size, bool bold, const juce::String& copy)
    {
        g.setColour (c);
        g.setFont (juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain));
        g.drawText (s, r, juce::Justification::centred);
        if (copy.isNotEmpty())
            cells.push_back ({ r, copy });
    };

    auto sectionTitle = [&] (const juce::String& s)
    {
        auto r = area.removeFromTop (22);
        g.setColour (text.withAlpha (0.85f));
        g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
        g.drawText (s.toUpperCase(), r.withTrimmedLeft (4), juce::Justification::centredLeft);
        area.removeFromTop (6);
    };

    // --- Réverb
    sectionTitle ("Reglages reverb");

    auto revPanel = area.removeFromTop (34 + 4 * 38);
    drawGlass (g, revPanel.toFloat(), 18.0f);
    revPanel.reduce (10, 0);

    const int colW = revPanel.getWidth() / 4;
    {
        auto head = revPanel.removeFromTop (34);
        const char* heads[] = { "Type", "Pre-delay", "Decay", "Total" };
        for (auto* h : heads)
            drawCell (head.removeFromLeft (colW), h, dim, 12.0f, false, {});
    }
    for (const auto& p : presets)
    {
        auto r = revPanel.removeFromTop (38);
        g.setColour (juce::Colours::white.withAlpha (0.07f));
        g.drawHorizontalLine (r.getY(), (float) r.getX() + 6, (float) r.getRight() - 6);

        const double pre   = noteMs (bpm, p.preDiv);
        const double total = noteMs (bpm, p.totalDiv);
        const double decay = total - pre;

        drawCell (r.removeFromLeft (colW), p.name, text, 14.0f, true, {});

        auto preCell = r.removeFromLeft (colW);
        drawCell (preCell.withTrimmedBottom (13), fmtMs (pre), text, 15.0f, true, copyValue (pre, false));
        drawCell (preCell.withTrimmedTop (22), p.preLabel, dim, 10.0f, false, {});

        // Decay : pastille de verre teintée, texte en dégradé
        auto decCell = r.removeFromLeft (colW);
        auto pill = decCell.toFloat().reduced (10.0f, 6.0f);
        g.setGradientFill (accentGradient (pill));
        g.setOpacity (0.18f);
        g.fillRoundedRectangle (pill, pill.getHeight() * 0.5f);
        g.setOpacity (1.0f);
        g.setColour (mint.withAlpha (0.35f));
        g.drawRoundedRectangle (pill, pill.getHeight() * 0.5f, 1.0f);
        g.setGradientFill (accentGradient (pill));
        g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
        g.setColour (juce::Colours::white);
        g.drawText (fmtTime (decay), decCell, juce::Justification::centred);
        cells.push_back ({ decCell, copyValue (decay, true) });

        drawCell (r.withTrimmedBottom (13), fmtTime (total), dim, 13.0f, false, copyValue (total, true));
        drawCell (r.withTrimmedTop (22), p.totalLabel, dim, 10.0f, false, {});
    }

    area.removeFromTop (22);

    // --- Valeurs de notes
    sectionTitle ("Valeurs de notes");

    const double divs[] = { 1.0, 2.0, 4.0, 8.0, 16.0, 32.0 };
    const char* divLabels[] = { "1/1", "1/2", "1/4", "1/8", "1/16", "1/32" };

    auto notePanel = area.removeFromTop (30 + 6 * 25 + 10);
    drawGlass (g, notePanel.toFloat(), 18.0f);
    notePanel.reduce (10, 0);
    {
        auto head = notePanel.removeFromTop (30);
        const char* heads[] = { "Note", "Normale", "Pointee", "Triolet" };
        for (auto* h : heads)
            drawCell (head.removeFromLeft (colW), h, dim, 12.0f, false, {});
    }
    for (int i = 0; i < 6; ++i)
    {
        auto r = notePanel.removeFromTop (25);
        const double base = noteMs (bpm, divs[i]);
        drawCell (r.removeFromLeft (colW), divLabels[i], mint.interpolatedWith (azure, (float) i / 5.0f), 13.0f, true, {});
        drawCell (r.removeFromLeft (colW), fmtMs (base),             text, 13.0f, false, copyValue (base, false));
        drawCell (r.removeFromLeft (colW), fmtMs (base * 1.5),       text, 13.0f, false, copyValue (base * 1.5, false));
        drawCell (r,                       fmtMs (base * 2.0 / 3.0), text, 13.0f, false, copyValue (base * 2.0 / 3.0, false));
    }

    // --- Pied de page
    g.setColour (toastText.isNotEmpty() ? mint : dim);
    g.setFont (juce::FontOptions (11.5f));
    g.drawText (toastText.isNotEmpty() ? toastText : "Clique sur une valeur pour la copier",
                area, juce::Justification::centredBottom);
}

void TempoVerbEditor::drawMeter (juce::Graphics& g)
{
    constexpr float minDb = -60.0f;
    auto r = meterArea.toFloat();
    drawGlass (g, r, r.getHeight() * 0.5f);

    auto inner = r.reduced (12.0f, 6.0f);
    auto label = inner.removeFromLeft (20.0f);
    auto readout = inner.removeFromRight (50.0f);
    inner.removeFromRight (6.0f);

    g.setColour (dim);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawText ("IN", label, juce::Justification::centredLeft);

    const float barH = (inner.getHeight() - 2.0f) * 0.5f;
    auto toX = [&] (float db) { return inner.getX() + inner.getWidth() * juce::jlimit (0.0f, 1.0f, (db - minDb) / -minDb); };

    for (int ch = 0; ch < 2; ++ch)
    {
        auto bar = juce::Rectangle<float> (inner.getX(), inner.getY() + (float) ch * (barH + 2.0f), inner.getWidth(), barH);

        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillRoundedRectangle (bar, barH * 0.5f);

        const float x = toX (meterDb[ch]);
        if (x > bar.getX() + 1.0f)
        {
            // dégradé vert d'eau -> bleu -> rouge près de 0 dB
            juce::ColourGradient grad (mint, bar.getX(), 0, juce::Colour (0xffff4d6a), bar.getRight(), 0, false);
            grad.addColour (0.70, azure);
            grad.addColour (0.88, juce::Colour (0xff8b7bff));
            g.setGradientFill (grad);
            g.fillRoundedRectangle (bar.withRight (x), barH * 0.5f);
        }

        // crête maintenue
        if (holdDb[ch] > minDb)
        {
            g.setColour (juce::Colours::white.withAlpha (0.85f));
            g.fillRect (juce::Rectangle<float> (toX (holdDb[ch]) - 1.0f, bar.getY(), 2.0f, bar.getHeight()));
        }
    }

    // graduations -48 / -24 / -12 / -6 dB
    g.setColour (juce::Colours::white.withAlpha (0.18f));
    for (float db : { -48.0f, -24.0f, -12.0f, -6.0f })
        g.fillRect (juce::Rectangle<float> (toX (db), inner.getY() - 2.0f, 1.0f, inner.getHeight() + 4.0f));

    // valeur crête en dB
    const float peak = juce::jmax (holdDb[0], holdDb[1]);
    juce::String txt = peak <= minDb ? juce::String ("-inf") : juce::String (peak, 1) + " dB";
    g.setColour (clipTicks > 0 ? juce::Colour (0xffff4d6a) : (peak > minDb ? text : dim));
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (clipTicks > 0 ? "CLIP" : txt, readout, juce::Justification::centredRight);
}

float TempoVerbEditor::computeBeatPulse() const
{
    const double beatMs = 60000.0 / juce::jmax (1.0, (double) processor.getBpm());
    double elapsed = std::fmod (juce::Time::getMillisecondCounterHiRes() - beatAnchorMs, beatMs);
    if (elapsed < 0.0) elapsed += beatMs;

    // flash net au début du temps, extinction rapide (env. 1/4 de temps, 150 ms max)
    const double fade = juce::jmin (150.0, beatMs * 0.25);
    return elapsed < fade ? (float) std::pow (1.0 - elapsed / fade, 1.6) : 0.0f;
}
