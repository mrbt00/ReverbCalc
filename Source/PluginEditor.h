#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include <vector>

// Style "verre liquide" : panneaux translucides, reflets, accent vert d'eau -> bleu
class GlassLookAndFeel : public juce::LookAndFeel_V4
{
public:
    GlassLookAndFeel();

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&,
                               bool highlighted, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;
    void fillTextEditorBackground (juce::Graphics&, int w, int h, juce::TextEditor&) override;
    void drawTextEditorOutline (juce::Graphics&, int w, int h, juce::TextEditor&) override;
};

class TempoVerbEditor : public juce::AudioProcessorEditor,
                        private juce::Timer
{
public:
    explicit TempoVerbEditor (TempoVerbProcessor&);
    ~TempoVerbEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress&) override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    void timerCallback() override;
    void setTapArmed (bool shouldBeArmed);
    void registerTap();
    void applyTypedBpm();
    void refreshBpmBox();
    void renderBackground();

    struct Cell { juce::Rectangle<int> area; juce::String copyText; };

    TempoVerbProcessor& processor;
    GlassLookAndFeel lnf;

    juce::TextButton tapButton { "TAP" };
    juce::TextEditor bpmBox;
    juce::TextButton hostButton { "Tempo DAW" };

    bool tapArmed = false;
    std::vector<double> tapTimes;
    float tapFlash = 0.0f;
    double beatAnchorMs = 0.0;          // instant de référence du clignotement (dernier tap)
    float  beatPulse = 0.0f;            // 1 au début de chaque temps, puis s'éteint
    float  computeBeatPulse() const;

    float lastBpm = -1.0f;
    std::vector<Cell> cells;
    juce::String toastText;
    int toastTicks = 0;

    juce::Image background;

    // Vumètre (dB)
    float meterDb[2]  { -100.0f, -100.0f };
    float holdDb[2]   { -100.0f, -100.0f };
    int   holdTicks[2] { 0, 0 };
    int   clipTicks = 0;
    juce::Rectangle<int> meterArea;
    void drawMeter (juce::Graphics&);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TempoVerbEditor)
};
