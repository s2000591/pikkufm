#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>
#include <map>
#include "PluginProcessor.h"
#include "ui/Tooltip.h"

// 80-luvun lopun / 90-luvun alun digitaalisyntikan henkeen: ruskeanharmaa paneeli,
// kellertävänvihreä taustavalaistu LCD, kalvonäppäimet LEDeillä ja pystyliukusäätimet.
class RetroLook : public juce::LookAndFeel_V4
{
public:
    RetroLook();
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float min, float max,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool over, bool down) override;
    juce::Font getSliderPopupFont (juce::Slider&) override;
    juce::Rectangle<int> getTooltipBounds (const juce::String& t, juce::Point<int> p, juce::Rectangle<int> a) override
        { return kh::ui::tooltipBounds (t, p, a); }
    void drawTooltip (juce::Graphics& g, const juce::String& t, int w, int h) override { kh::ui::drawTooltip (*this, g, t, w, h); }
};

// LCD-näyttö (pistematriisi)
class Lcd : public juce::Component
{
public:
    void setLines (const juce::String& a, const juce::String& b) { if (a != l1 || b != l2) { l1 = a; l2 = b; repaint(); } }
    void paint (juce::Graphics&) override;
    static void paintLcdBack (juce::Graphics&, juce::Rectangle<float>);
    static juce::Font lcdFont (float h);

private:
    juce::String l1, l2;
};

// algoritmikaavio LCD-tyyliin
class AlgView : public juce::Component
{
public:
    void setAlg (int a, int fm, int car) { if (a != alg || fm != fmType || car != carrier) { alg = a; fmType = fm; carrier = car; repaint(); } }
    void paint (juce::Graphics&) override;

private:
    int alg = -1, fmType = 0, carrier = 0;
};

class PikkufmEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit PikkufmEditor (PikkufmProcessor&);
    ~PikkufmEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Fader
    {
        juce::Slider s;
        juce::String caption;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
    };
    // kalvonäppäinrivi valintaparametrille (yksi valittuna, LED palaa)
    struct ButtonRow
    {
        juce::String pid, caption;
        juce::Colour colour;
        std::vector<std::unique_ptr<juce::TextButton>> buttons;
    };
    // LCD-valitsin: ◀ teksti ▶
    struct Stepper
    {
        juce::String pid, caption;
        std::unique_ptr<juce::TextButton> prev, next;
        juce::Rectangle<int> lcdArea;
    };
    // päälle/pois-kalvonäppäin
    struct Switch
    {
        juce::String pid, caption;
        std::unique_ptr<juce::TextButton> b;
    };

    Fader& fader (const juce::String& pid, const juce::String& caption, bool rotary = false);
    ButtonRow& buttonRow (const juce::String& pid, const juce::String& caption, juce::Colour c, const juce::StringArray& labels);
    Stepper& stepper (const juce::String& pid, const juce::String& caption);
    Switch& sw (const juce::String& pid, const juce::String& caption);
    void touched (const juce::String& pid);
    void setParam (const juce::String& pid, float value);
    float get (const juce::String& pid) const { return proc.apvts.getRawParameterValue (pid)->load(); }
    void timerCallback() override;
    void placeFaders (juce::Rectangle<int> area, std::initializer_list<const char*> ids, int capH = 16);
    void sectionBox (juce::Graphics&, juce::Rectangle<int>, const juce::String& title) const;

    PikkufmProcessor& proc;
    RetroLook look;
    std::vector<std::unique_ptr<Fader>> faders;
    std::map<juce::String, Fader*> byId;
    std::vector<std::unique_ptr<ButtonRow>> rows;
    std::vector<std::unique_ptr<Stepper>> steppers;
    std::vector<std::unique_ptr<Switch>> switches;
    std::vector<std::pair<juce::Rectangle<int>, juce::String>> sections;

    Lcd lcd;
    AlgView algView;
    juce::TextButton presetPrev { "-" }, presetNext { "+" };
    juce::String lastPid;
    juce::TooltipWindow tooltips { this, 600 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PikkufmEditor)
};
