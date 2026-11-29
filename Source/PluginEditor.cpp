#include "PluginEditor.h"

using namespace juce;

namespace
{
const Colour panelTop (0xff3a342e), panelBot (0xff27231f), header (0xff1c1916), cream (0xffe9e1cc), creamDim (0xffb5ab93);
const Colour stripeA (0xffe0782e), stripeB (0xff3e9a93), stripeC (0xff8c6bb8);
const Colour btnCream (0xffd8cfb8), btnTeal (0xff4d968f), btnOrange (0xffd5803a), btnPurple (0xff8a6bb0), btnGrey (0xff6f6a62);
const Colour lcdTop (0xffaec83f), lcdBot (0xff92ad2c), lcdInk (0xff1e2a0b);
}

// ---------------------------------------------------------------------------
RetroLook::RetroLook()
{
    setColour (TooltipWindow::backgroundColourId, Colour (0xff2d2925));
    setColour (TooltipWindow::textColourId, cream);
    setColour (BubbleComponent::backgroundColourId, lcdTop);
    setColour (BubbleComponent::outlineColourId, lcdInk);
    setColour (TooltipWindow::outlineColourId, creamDim);
}

Font RetroLook::getSliderPopupFont (Slider&) { return Lcd::lcdFont (15.0f); }

void RetroLook::drawLinearSlider (Graphics& g, int x, int y, int w, int h, float pos, float, float, Slider::SliderStyle, Slider&)
{
    const float cx = x + w * 0.5f;
    // urat ja asteikko
    for (int i = 0; i <= 10; ++i)
    {
        const float ty = y + 6 + (h - 12) * i / 10.0f;
        g.setColour (creamDim.withAlpha (i % 5 == 0 ? 0.8f : 0.4f));
        g.drawLine (cx - 13, ty, cx - (i % 5 == 0 ? 7.0f : 9.0f), ty, 1.0f);
        g.drawLine (cx + (i % 5 == 0 ? 7.0f : 9.0f), ty, cx + 13, ty, 1.0f);
    }
    g.setColour (Colours::black.withAlpha (0.85f));
    g.fillRoundedRectangle (cx - 2.5f, (float) y + 4, 5.0f, (float) h - 8, 2.0f);
    g.setColour (Colours::white.withAlpha (0.06f));
    g.drawLine (cx + 2.5f, (float) y + 5, cx + 2.5f, (float) y + h - 5);
    // nuppi: harmaa muovi, valkoinen viiva
    const Rectangle<float> cap (cx - 11, pos - 7, 22, 14);
    g.setColour (Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (cap.translated (1.5f, 2.0f), 2.0f);
    ColourGradient grad (Colour (0xff8d8880), cap.getX(), cap.getY(), Colour (0xff4a4641), cap.getX(), cap.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (cap, 2.0f);
    g.setColour (Colours::black.withAlpha (0.6f));
    g.drawRoundedRectangle (cap, 2.0f, 1.0f);
    g.setColour (Colours::white.withAlpha (0.9f));
    g.drawLine (cap.getX() + 3, cap.getCentreY(), cap.getRight() - 3, cap.getCentreY(), 1.6f);
}

void RetroLook::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos, float start, float end, Slider& s)
{
    const auto b = Rectangle<int> (x, y, w, h).toFloat().reduced (2.0f);
    const float r = jmin (b.getWidth(), b.getHeight()) * 0.5f;
    const auto c = b.getCentre();
    // asteikko
    for (int i = 0; i <= 10; ++i)
    {
        const float a = start + (end - start) * i / 10.0f;
        g.setColour (creamDim.withAlpha (i % 5 == 0 ? 0.9f : 0.5f));
        g.drawLine ({ c.getPointOnCircumference (r - 1, a), c.getPointOnCircumference (r - (i % 5 == 0 ? 6.0f : 4.0f), a) }, 1.2f);
    }
    const bool bip = s.getMinimum() < 0 && s.getMaximum() > 0;
    (void) bip;
    // nuppi: musta muovi, uritettu reuna
    const float kr = r - 7;
    g.setColour (Colours::black.withAlpha (0.5f));
    g.fillEllipse (c.x - kr + 1.5f, c.y - kr + 2.5f, kr * 2, kr * 2);
    ColourGradient grad (Colour (0xff4a4744), c.x, c.y - kr, Colour (0xff1b1a19), c.x, c.y + kr, false);
    g.setGradientFill (grad);
    g.fillEllipse (c.x - kr, c.y - kr, kr * 2, kr * 2);
    g.setColour (Colours::white.withAlpha (0.07f));
    for (int i = 0; i < 24; ++i)
    {
        const float a = i * MathConstants<float>::twoPi / 24.0f;
        g.drawLine ({ c.getPointOnCircumference (kr - 3, a), c.getPointOnCircumference (kr, a) }, 1.0f);
    }
    const float ir = kr * 0.62f;
    ColourGradient top (Colour (0xff3c3a37), c.x - ir, c.y - ir, Colour (0xff222120), c.x + ir, c.y + ir, false);
    g.setGradientFill (top);
    g.fillEllipse (c.x - ir, c.y - ir, ir * 2, ir * 2);
    const float ang = start + pos * (end - start);
    g.setColour (cream);
    g.drawLine ({ c.getPointOnCircumference (ir * 0.2f, ang), c.getPointOnCircumference (kr - 2, ang) }, 2.2f);
}

void RetroLook::drawButtonBackground (Graphics& g, Button& b, const Colour& base, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool led = b.getProperties()["led"];
    if (led) r.removeFromTop (9);
    // varjo ja kalvo
    g.setColour (Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (r.translated (0, down ? 0.5f : 1.5f), 3.0f);
    Colour col = b.findColour (TextButton::buttonColourId);
    if (over) col = col.brighter (0.08f);
    if (down) col = col.darker (0.15f);
    ColourGradient grad (col.brighter (0.12f), r.getX(), r.getY(), col.darker (0.12f), r.getX(), r.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (r.translated (0, down ? 1.0f : 0.0f), 3.0f);
    g.setColour (Colours::black.withAlpha (0.35f));
    g.drawRoundedRectangle (r.translated (0, down ? 1.0f : 0.0f), 3.0f, 1.0f);
    if (led)
    {
        // LED napin yläpuolella
        const auto lr = Rectangle<float> (b.getWidth() * 0.5f - 3.5f, 1.0f, 7.0f, 7.0f);
        const bool on = b.getToggleState();
        g.setColour (on ? Colour (0xffff3b26) : Colour (0xff4a1510));
        g.fillEllipse (lr);
        if (on)
        {
            g.setColour (Colour (0x55ff6b4a));
            g.fillEllipse (lr.expanded (3.0f));
        }
        g.setColour (Colours::black.withAlpha (0.6f));
        g.drawEllipse (lr, 0.8f);
    }
    (void) base;
}

void RetroLook::drawButtonText (Graphics& g, TextButton& b, bool, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (2.0f);
    if (b.getProperties()["led"]) r.removeFromTop (9);
    if (down) r.translate (0, 1.0f);
    const Colour col = b.findColour (TextButton::buttonColourId);
    g.setColour (col.getPerceivedBrightness() > 0.55f ? Colour (0xff22201c) : cream);
    g.setFont (FontOptions (jmin (12.0f, r.getHeight() * 0.62f), Font::bold));
    g.drawFittedText (b.getButtonText(), r.toNearestInt(), Justification::centred, 1, 0.7f);
}

// ---------------------------------------------------------------------------
Font Lcd::lcdFont (float h)
{
    return Font (FontOptions (Font::getDefaultMonospacedFontName(), h, Font::bold));
}

void Lcd::paintLcdBack (Graphics& g, Rectangle<float> r)
{
    // kehys
    g.setColour (Colour (0xff0e0c0b));
    g.fillRoundedRectangle (r.expanded (4.0f), 4.0f);
    ColourGradient grad (lcdTop, r.getX(), r.getY(), lcdBot, r.getX(), r.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRect (r);
    // pistematriisi
    g.setColour (lcdInk.withAlpha (0.06f));
    for (float x = r.getX() + 1; x < r.getRight(); x += 3.0f) g.drawVerticalLine ((int) x, r.getY(), r.getBottom());
    for (float y = r.getY() + 1; y < r.getBottom(); y += 3.0f) g.drawHorizontalLine ((int) y, r.getX(), r.getRight());
    // sisävarjo
    g.setColour (Colours::black.withAlpha (0.25f));
    g.drawRect (r, 2.0f);
}

void Lcd::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (5.0f);
    paintLcdBack (g, r);
    g.setFont (lcdFont (r.getHeight() * 0.36f));
    auto t = r.reduced (10, 6);
    g.setColour (lcdInk.withAlpha (0.18f));
    g.drawText (l1, t.removeFromTop (t.getHeight() * 0.5f).translated (1.0f, 1.0f), Justification::centredLeft);
    t = r.reduced (10, 6);
    g.setColour (lcdInk);
    auto top = t.removeFromTop (t.getHeight() * 0.5f);
    g.drawText (l1, top, Justification::centredLeft);
    g.setColour (lcdInk.withAlpha (0.18f));
    g.drawText (l2, t.translated (1.0f, 1.0f), Justification::centredLeft);
    g.setColour (lcdInk);
    g.drawText (l2, t, Justification::centredLeft);
}

// ---------------------------------------------------------------------------
void AlgView::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (5.0f);
    Lcd::paintLcdBack (g, r);
    g.setColour (lcdInk);
    g.setFont (Lcd::lcdFont (11.0f));
    g.drawText ("ALG " + String (alg + 1), r.reduced (4, 2), Justification::topLeft);
    g.drawText (pf::fmTypeNames()[fmType], r.reduced (4, 2), Justification::topRight);
    struct P { float x, y; };
    static const P pos[pf::kAlgs][3] = {
        { { 0.5f, 0.84f }, { 0.5f, 0.55f }, { 0.5f, 0.26f } },
        { { 0.5f, 0.82f }, { 0.3f, 0.42f }, { 0.7f, 0.42f } },
        { { 0.32f, 0.82f }, { 0.68f, 0.82f }, { 0.5f, 0.38f } },
        { { 0.32f, 0.82f }, { 0.32f, 0.42f }, { 0.7f, 0.82f } },
        { { 0.42f, 0.84f }, { 0.42f, 0.55f }, { 0.42f, 0.26f } },
        { { 0.2f, 0.7f }, { 0.5f, 0.7f }, { 0.8f, 0.7f } },
    };
    if (alg < 0) return;
    const auto& A = pf::algorithm (alg);
    auto area = r.reduced (8, 10);
    auto at = [&] (int j) { return Point<float> (area.getX() + area.getWidth() * pos[alg][j].x, area.getY() + area.getHeight() * pos[alg][j].y); };
    const float bw = 22, bh = 15;
    // ulostuloväylä
    const float busY = r.getBottom() - 4;
    g.setColour (lcdInk);
    for (int j = 0; j < 3; ++j)
    {
        const auto p = at (j);
        for (int i = 0; i < 3; ++i)
            if ((A.mod[j] >> i) & 1)
            {
                const auto q = at (i);
                g.drawLine (q.x, q.y + bh * 0.5f, p.x, p.y - bh * 0.5f, 1.5f);
            }
        if ((A.out >> j) & 1)
        {
            g.drawLine (p.x, p.y + bh * 0.5f, p.x, busY, 1.5f);
            if (j == 1 && alg == 4) g.drawLine (p.x, p.y, p.x + 18, p.y, 1.5f), g.drawLine (p.x + 18, p.y, p.x + 18, busY, 1.5f);
        }
    }
    // feedback op3:lla
    {
        const auto p = at (2);
        g.drawLine (p.x + bw * 0.5f, p.y, p.x + bw * 0.5f + 6, p.y, 1.2f);
        g.drawLine (p.x + bw * 0.5f + 6, p.y, p.x + bw * 0.5f + 6, p.y - bh * 0.5f - 4, 1.2f);
        g.drawLine (p.x + bw * 0.5f + 6, p.y - bh * 0.5f - 4, p.x, p.y - bh * 0.5f - 4, 1.2f);
        g.drawLine (p.x, p.y - bh * 0.5f - 4, p.x, p.y - bh * 0.5f, 1.2f);
    }
    g.drawLine (r.getX() + 6, busY, r.getRight() - 6, busY, 1.5f);
    for (int j = 0; j < 3; ++j)
    {
        const auto p = at (j);
        const Rectangle<float> box (p.x - bw * 0.5f, p.y - bh * 0.5f, bw, bh);
        const bool car = (A.out >> j) & 1;
        g.setColour (car ? lcdInk : lcdTop);
        g.fillRect (box);
        g.setColour (lcdInk);
        g.drawRect (box, 1.5f);
        g.setColour (car ? lcdTop : lcdInk);
        g.setFont (Lcd::lcdFont (12.0f));
        g.drawText (String (j + 1), box, Justification::centred);
    }
    if (carrier > 0)
    {
        g.setColour (lcdInk);
        g.setFont (Lcd::lcdFont (10.0f));
        g.drawText ("PD", r.reduced (4, 2).removeFromBottom (12).withTrimmedBottom (2), Justification::bottomRight);
    }
}

// ---------------------------------------------------------------------------
PikkufmEditor::Fader& PikkufmEditor::fader (const String& pid, const String& caption, bool rotary)
{
    auto f = std::make_unique<Fader>();
    f->caption = caption;
    f->s.setSliderStyle (rotary ? Slider::RotaryHorizontalVerticalDrag : Slider::LinearVertical);
    f->s.setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
    f->s.setPopupDisplayEnabled (true, true, this);
    f->att = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, pid, f->s);
    f->s.onDragStart = [this, pid] { touched (pid); };
    f->s.onValueChange = [this, pid] { if (lastPid == pid) touched (pid); };
    addAndMakeVisible (f->s);
    byId[pid] = f.get();
    faders.push_back (std::move (f));
    return *faders.back();
}

PikkufmEditor::ButtonRow& PikkufmEditor::buttonRow (const String& pid, const String& caption, Colour c, const StringArray& labels)
{
    auto row = std::make_unique<ButtonRow>();
    row->pid = pid; row->caption = caption; row->colour = c;
    for (int i = 0; i < labels.size(); ++i)
    {
        auto b = std::make_unique<TextButton> (labels[i]);
        b->getProperties().set ("led", true);
        b->setColour (TextButton::buttonColourId, c);
        b->onClick = [this, pid, i] { setParam (pid, (float) i); touched (pid); };
        addAndMakeVisible (*b);
        row->buttons.push_back (std::move (b));
    }
    rows.push_back (std::move (row));
    return *rows.back();
}

PikkufmEditor::Stepper& PikkufmEditor::stepper (const String& pid, const String& caption)
{
    auto s = std::make_unique<Stepper>();
    s->pid = pid; s->caption = caption;
    s->prev = std::make_unique<TextButton> ("<");
    s->next = std::make_unique<TextButton> (">");
    for (auto* b : { s->prev.get(), s->next.get() }) { b->setColour (TextButton::buttonColourId, btnGrey); addAndMakeVisible (*b); }
    auto step = [this, pid] (int d)
    {
        auto* rp = proc.apvts.getParameter (pid);
        const auto range = rp->getNormalisableRange();
        const float v = jlimit (range.start, range.end, get (pid) + (float) d);
        setParam (pid, v);
        touched (pid);
    };
    s->prev->onClick = [step] { step (-1); };
    s->next->onClick = [step] { step (1); };
    steppers.push_back (std::move (s));
    return *steppers.back();
}

PikkufmEditor::Switch& PikkufmEditor::sw (const String& pid, const String& caption)
{
    auto s = std::make_unique<Switch>();
    s->pid = pid; s->caption = caption;
    s->b = std::make_unique<TextButton> (caption);
    s->b->getProperties().set ("led", true);
    s->b->setColour (TextButton::buttonColourId, btnCream);
    s->b->onClick = [this, pid] { setParam (pid, get (pid) > 0.5f ? 0.0f : 1.0f); touched (pid); };
    addAndMakeVisible (*s->b);
    switches.push_back (std::move (s));
    return *switches.back();
}

void PikkufmEditor::setParam (const String& pid, float value)
{
    if (auto* rp = proc.apvts.getParameter (pid))
    {
        rp->beginChangeGesture();
        rp->setValueNotifyingHost (rp->convertTo0to1 (value));
        rp->endChangeGesture();
    }
}

void PikkufmEditor::touched (const String& pid) { lastPid = pid; timerCallback(); }

PikkufmEditor::PikkufmEditor (PikkufmProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&look);
    using namespace pf;
    addAndMakeVisible (lcd);
    addAndMakeVisible (algView);
    for (auto* b : { &presetPrev, &presetNext })
    {
        b->setColour (TextButton::buttonColourId, btnCream);
        addAndMakeVisible (*b);
    }
    presetPrev.onClick = [this] { const int n = proc.getNumPrograms(); proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); lastPid = {}; };
    presetNext.onClick = [this] { const int n = proc.getNumPrograms(); proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % n); lastPid = {}; };

    buttonRow (id::alg, "", btnTeal, algNames());
    buttonRow (id::fmType, "", btnOrange, fmTypeNames());
    buttonRow (id::carrier, "", btnPurple, carrierNames());
    fader (id::pdDepth, "SYVYYS", true).s.setTooltip (u8 ("PD-syvyys: kuinka paljon kantajan vaihetta vääristetään (CZ-henkinen). Toimii vain, kun kantajaksi on valittu PD-aalto (SAHA, KANTTI, PULSSI tai RESO); SINI-kantajalla säädin on himmennetty."));
    fader (id::pdEnv, "VERHO", true).s.setTooltip (u8 ("PD seuraa operaattori 2:n verhoa tämän verran (CZ:n DCW-verho)."));

    for (int o = 0; o < 3; ++o)
    {
        stepper (opId (o, "Wave"), "AALTO");
        sw (opId (o, "Fixed"), u8 ("KIINTEÄ")).b->setTooltip (u8 ("Kiinteä taajuus (Hz) nuotista riippumatta: rummut, efektit."));
        fader (opId (o, "Hz"), "HZ", true);
        fader (opId (o, "Coarse"), "KARK.").s.setTooltip (u8 ("Suhde soitettuun nuottiin: 0.5, 1, 2 … 16."));
        fader (opId (o, "Fine"), "HIENO").s.setTooltip (u8 ("Lisää suhteeseen 0–99 % (esim. 1.41 = epäharmoninen kello)."));
        fader (opId (o, "Level"), "TASO").s.setTooltip (u8 ("Kantajana voimakkuus, modulaattorina modulaation määrä."));
        fader (opId (o, "A"), "A"); fader (opId (o, "D"), "D"); fader (opId (o, "S"), "S"); fader (opId (o, "R"), "R");
    }
    fader (id::feedback, "FB").s.setTooltip (u8 ("Operaattori 3:n takaisinkytkentä: sini → saha → kohina."));

    fader (id::bright, "KIRKKAUS", true).s.setTooltip (u8 ("Kaikkien modulaatioindeksien määrä yhdellä nupilla. Vaikuttaa myös takaisinkytkentään, PD-syvyyteen ja additiivisissa algoritmeissa ylempien kantajien tasoon."));
    fader (id::punch, "ISKU", true).s.setTooltip (u8 ("+ = napakka isku: modulaatio hyppää alussa ylös ja modulaattorien verhot lyhenevät. − = pehmeä, turpoava alku: kaikkien operaattorien attack hidastuu ja modulaattorien verhot pitenevät."));
    fader (id::velBright, u8 ("VEL→KIRK."), true).s.setTooltip (u8 ("Lyöntivoima kirkastaa ääntä (modulaattorien taso)."));
    fader (id::soft, "PEHMEYS", true).s.setTooltip (u8 ("Pyöristää ääntä: pehmeämpi yläpää ja vähemmän modulaatiota."));

    buttonRow (id::lfoShape, "MUOTO", btnCream, lfoShapeNames());
    fader (id::lfoRate, "NOPEUS", true); fader (id::lfoDelay, "VIIVE", true);
    fader (id::lfoPitch, "VIBRATO", true); fader (id::lfoIndex, "INDEKSI", true);

    sw (id::arpOn, "ARP").b->setTooltip (u8 ("Arpeggiaattori: tahdistuu DAW:n tempoon."));
    stepper (id::arpMode, "TILA"); stepper (id::arpRate, "NOPEUS"); stepper (id::arpOct, "OKT");
    fader (id::arpGate, "GATE", true);

    stepper (id::filt, "SUODIN"); fader (id::cutoff, "CUTOFF", true); fader (id::reso, "RESO", true);
    stepper (id::distType, u8 ("SÄRÖ")); fader (id::dist, u8 ("MÄÄRÄ"), true); fader (id::distMix, "MIX", true);

    sw (id::mono, "MONO");
    fader (id::glide, "LIUKU", true); fader (id::tune, "VIRITYS", true); fader (id::spring, "JOUSI", true); fader (id::volume, "VOIMAKK.", true);

    setSize (1200, 760);
    startTimerHz (15);
    timerCallback();
}

PikkufmEditor::~PikkufmEditor() { setLookAndFeel (nullptr); }

void PikkufmEditor::timerCallback()
{
    for (auto& r : rows)
    {
        const int cur = (int) std::lround (get (r->pid));
        for (int i = 0; i < (int) r->buttons.size(); ++i) r->buttons[(size_t) i]->setToggleState (i == cur, dontSendNotification);
    }
    for (auto& s : switches) s->b->setToggleState (get (s->pid) > 0.5f, dontSendNotification);
    algView.setAlg ((int) get (pf::id::alg), (int) get (pf::id::fmType), (int) get (pf::id::carrier));
    // PD vaikuttaa vain PD-kantajiin: himmennetään, kun kantaja on SINI
    const bool pdOn = (int) std::lround (get (pf::id::carrier)) != 0;
    for (const char* pid : { pf::id::pdDepth, pf::id::pdEnv })
        if (auto* f = byId[pid]) { f->s.setAlpha (pdOn ? 1.0f : 0.35f); }
    const String l1 = String (proc.getCurrentProgram() + 1).paddedLeft ('0', 2) + " " + proc.getProgramName (proc.getCurrentProgram()).toUpperCase();
    String l2 = "ALG" + String ((int) get (pf::id::alg) + 1) + " " + pf::fmTypeNames()[(int) get (pf::id::fmType)];
    if (lastPid.isNotEmpty())
        if (auto* rp = proc.apvts.getParameter (lastPid))
            l2 = (! pdOn && (lastPid == pf::id::pdDepth || lastPid == pf::id::pdEnv))
                     ? String ("PD: VALITSE KANTAJA")
                     : rp->getName (16).toUpperCase() + "  " + rp->getCurrentValueAsText();
    lcd.setLines (l1, l2);
    for (auto& s : steppers) repaint (s->lcdArea);
}

void PikkufmEditor::sectionBox (Graphics& g, Rectangle<int> r, const String& title) const
{
    g.setColour (creamDim.withAlpha (0.55f));
    g.drawRoundedRectangle (r.toFloat().reduced (0.5f), 4.0f, 1.0f);
    g.setFont (FontOptions (11.0f, Font::bold));
    const int tw = GlyphArrangement::getStringWidthInt (g.getCurrentFont(), title) + 10;
    g.setColour (panelTop.interpolatedWith (panelBot, (float) r.getY() / (float) getHeight()));
    g.fillRect (r.getX() + 8, r.getY() - 7, tw, 14);
    g.setColour (cream);
    g.drawText (title, r.getX() + 13, r.getY() - 7, tw, 14, Justification::centredLeft);
}

void PikkufmEditor::paint (Graphics& g)
{
    ColourGradient grad (panelTop, 0, 0, panelBot, 0, (float) getHeight(), false);
    g.setGradientFill (grad);
    g.fillAll();
    // hienovarainen harjattu pinta
    Random rnd (7);
    for (int i = 0; i < 400; ++i)
    {
        g.setColour (Colours::white.withAlpha (0.012f));
        const int y = rnd.nextInt (getHeight());
        g.drawHorizontalLine (y, 0.0f, (float) getWidth());
    }
    // yläpalkki ja raidat
    g.setColour (header);
    g.fillRect (0, 0, getWidth(), 100);
    int sy = 100;
    for (auto c : { stripeA, stripeB, stripeC }) { g.setColour (c); g.fillRect (0, sy, getWidth(), 3); sy += 4; }
    // logo
    g.setColour (cream);
    g.setFont (FontOptions (40.0f, Font::bold | Font::italic));
    g.drawText ("PIKKU", 22, 14, 140, 46, Justification::centredLeft);
    g.setColour (stripeA);
    g.drawText ("FM", 146, 14, 80, 46, Justification::centredLeft);
    g.setColour (creamDim);
    g.setFont (FontOptions (11.0f, Font::bold));
    g.drawText (pf::u8 ("DIGITAALINEN FM-SYNTEESI · 3 OPERAATTORIA"), 24, 62, 300, 14, Justification::centredLeft);
    g.drawText ("PM / FM / PD   v" PF_VERSION, 24, 77, 300, 14, Justification::centredLeft);
    g.setColour (cream);
    g.drawText ("PRESET", presetPrev.getX(), presetPrev.getY() - 16, 120, 14, Justification::centredLeft);

    for (auto& [r, t] : sections) sectionBox (g, r, t);

    // napit ja säätimien nimet
    g.setFont (FontOptions (10.5f, Font::bold));
    for (auto& f : faders)
    {
        g.setColour (cream);
        auto b = f->s.getBounds();
        g.drawText (f->caption, b.getX() - 10, b.getBottom(), b.getWidth() + 20, 14, Justification::centred);
    }
    for (auto& r : rows)
    {
        if (r->buttons.empty()) continue;
        auto b0 = r->buttons.front()->getBounds(), b1 = r->buttons.back()->getBounds();
        g.setColour (creamDim);
        g.drawText (r->caption, b0.getX(), b0.getBottom() + 1, b1.getRight() - b0.getX(), 13, Justification::centredLeft);
    }
    for (auto& s : steppers)
    {
        Lcd::paintLcdBack (g, s->lcdArea.toFloat());
        g.setColour (lcdInk);
        g.setFont (Lcd::lcdFont (13.0f));
        String txt;
        if (auto* rp = proc.apvts.getParameter (s->pid)) txt = rp->getCurrentValueAsText().toUpperCase();
        g.drawFittedText (txt, s->lcdArea.reduced (3, 0), Justification::centred, 1, 0.6f);
        g.setColour (cream);
        g.setFont (FontOptions (10.5f, Font::bold));
        g.drawText (s->caption, s->prev->getX(), s->prev->getBottom() + 1, s->next->getRight() - s->prev->getX(), 13, Justification::centred);
    }
}

void PikkufmEditor::placeFaders (Rectangle<int> area, std::initializer_list<const char*> ids, int capH)
{
    const int n = (int) ids.size();
    const int w = area.getWidth() / jmax (1, n);
    int i = 0;
    for (auto* pid : ids)
    {
        auto cell = Rectangle<int> (area.getX() + i * w, area.getY(), w, area.getHeight() - capH);
        if (auto* f = byId[pid]) f->s.setBounds (f->s.getSliderStyle() == Slider::LinearVertical ? cell.withSizeKeepingCentre (30, cell.getHeight())
                                                                                                  : cell.withSizeKeepingCentre (jmin (cell.getWidth(), cell.getHeight()), jmin (cell.getWidth(), cell.getHeight())));
        ++i;
    }
}

void PikkufmEditor::resized()
{
    using namespace pf;
    sections.clear();
    lcd.setBounds (360, 16, 420, 72);
    algView.setBounds (792, 16, 160, 72);
    presetPrev.setBounds (980, 46, 52, 34);
    presetNext.setBounds (1040, 46, 52, 34);

    auto placeRow = [] (ButtonRow& r, Rectangle<int> area)
    {
        const int n = (int) r.buttons.size();
        const int w = area.getWidth() / n;
        for (int i = 0; i < n; ++i) r.buttons[(size_t) i]->setBounds (area.getX() + i * w + 2, area.getY(), w - 4, area.getHeight());
    };
    auto placeStepper = [] (Stepper& s, Rectangle<int> area) // area: leveys x 40
    {
        auto lcdR = area.removeFromTop (22);
        s.lcdArea = lcdR.reduced (2, 2);
        auto br = area.removeFromTop (20);
        s.prev->setBounds (br.removeFromLeft (br.getWidth() / 2).reduced (2, 0));
        s.next->setBounds (br.reduced (2, 0));
    };

    // rivi A: algoritmi / modulaatio / kantaja / PD
    const int yA = 122, hA = 74;
    sections.push_back ({ { 14, yA, 330, hA }, "ALGORITMI" });
    placeRow (*rows[0], { 24, yA + 14, 310, 38 });
    sections.push_back ({ { 354, yA, 250, hA }, "MODULAATIO" });
    placeRow (*rows[1], { 364, yA + 14, 230, 38 });
    sections.push_back ({ { 614, yA, 380, hA }, "KANTAJA (OP1)" });
    placeRow (*rows[2], { 624, yA + 14, 360, 38 });
    sections.push_back ({ { 1004, yA, 182, hA }, "PD" });
    placeFaders ({ 1012, yA + 8, 166, hA - 6 }, { id::pdDepth, id::pdEnv }, 18);

    // rivi B: operaattorit + makrot
    const int yB = 212, hB = 300;
    for (int o = 0; o < 3; ++o)
    {
        const int x = 14 + o * 300;
        const int w = o == 2 ? 300 : 290;
        sections.push_back ({ { x, yB, w, hB }, "OPERAATTORI " + String (o + 1) });
        placeStepper (*steppers[(size_t) o], { x + 10, yB + 14, 120, 42 });
        switches[(size_t) o]->b->setBounds (x + 140, yB + 12, 70, 40);
        byId[opId (o, "Hz")]->s.setBounds (x + 222, yB + 10, 48, 48);
        if (o < 2)
            placeFaders ({ x + 6, yB + 76, w - 12, hB - 84 },
                         { opId (o, "Coarse").toRawUTF8(), opId (o, "Fine").toRawUTF8(), opId (o, "Level").toRawUTF8(),
                           opId (o, "A").toRawUTF8(), opId (o, "D").toRawUTF8(), opId (o, "S").toRawUTF8(), opId (o, "R").toRawUTF8() });
    }
    {
        // op3: lisäksi FB (toRawUTF8-osoittimet pysyvät voimassa, koska byId-avaimet ovat Stringejä)
        const int x = 614, w = 300;
        const String c = opId (2, "Coarse"), f = opId (2, "Fine"), l = opId (2, "Level"), a = opId (2, "A"), d = opId (2, "D"), s = opId (2, "S"), r = opId (2, "R");
        placeFaders ({ x + 6, yB + 76, w - 12, hB - 84 },
                     { c.toRawUTF8(), f.toRawUTF8(), l.toRawUTF8(), a.toRawUTF8(), d.toRawUTF8(), s.toRawUTF8(), r.toRawUTF8(), id::feedback });
    }
    sections.push_back ({ { 924, yB, 262, hB }, "MAKROT" });
    placeFaders ({ 934, yB + 14, 242, 134 }, { id::bright, id::punch }, 18);
    placeFaders ({ 934, yB + 156, 242, 134 }, { id::velBright, id::soft }, 18);

    // rivi C: LFO / ARP / SUODIN+SÄRÖ / ÄÄNI
    const int yC = 528, hC = 218;
    sections.push_back ({ { 14, yC, 300, hC }, "LFO" });
    placeRow (*rows[3], { 22, yC + 14, 284, 34 });
    placeFaders ({ 20, yC + 70, 288, 130 }, { id::lfoRate, id::lfoDelay, id::lfoPitch, id::lfoIndex }, 18);

    sections.push_back ({ { 324, yC, 290, hC }, "ARPEGGIAATTORI" });
    switches[3]->b->setBounds (334, yC + 12, 64, 40);
    placeStepper (*steppers[3], { 408, yC + 14, 196, 42 });
    placeStepper (*steppers[4], { 334, yC + 86, 120, 42 });
    placeStepper (*steppers[5], { 464, yC + 86, 64, 42 });
    byId[id::arpGate]->s.setBounds (540, yC + 80, 62, 62);

    sections.push_back ({ { 624, yC, 300, hC }, u8 ("SUODIN JA SÄRÖ") });
    placeStepper (*steppers[6], { 634, yC + 14, 120, 42 });
    placeFaders ({ 760, yC + 8, 156, 70 }, { id::cutoff, id::reso }, 16);
    placeStepper (*steppers[7], { 634, yC + 116, 120, 42 });
    placeFaders ({ 760, yC + 110, 156, 70 }, { id::dist, id::distMix }, 16);

    sections.push_back ({ { 934, yC, 252, hC }, u8 ("ÄÄNI") });
    switches[4]->b->setBounds (944, yC + 12, 64, 40);
    placeFaders ({ 1014, yC + 6, 166, 70 }, { id::glide, id::tune }, 16);
    placeFaders ({ 940, yC + 110, 240, 80 }, { id::spring, id::volume }, 16);
}
