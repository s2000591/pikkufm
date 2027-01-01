# Pikkufm

Kolmen operaattorin FM-syntikka (VST3 + Standalone, Windows), jonka ulkoasu on 80-luvun lopun ja 90-luvun alun digitaalisyntikoiden henkinen: taustavalaistu LCD, kalvonäppäimet LEDeillä ja pystyliukusäätimet. Syntikassa on neljä modulaatiotyyppiä (PM, TZ, LIN, EXP) ja Casio CZ -henkinen vaiheen vääristys (PD). Neljällä makronupilla tavalliset käyttökelpoiset soundit syntyvät ilman operaattorien säätämistä.

![Käyttöliittymä](samples/kayttoliittyma.png)

Ääniketju (8-äänisesti polyfonisesti, äänet 2× ylinäytteistettyinä):

3 operaattoria (6 algoritmia) → pehmeys → suodin (Katkarapu / Kumiankka) → särö → jousikaiku → turvaketju

## Uutta 0.1.3

Uudempi kirjasto, jossa suodin ja särö ovat paremmin ylinäytteistettyjä. Tehdaspreseteissä taajuuskaistat pysyivät 0,3 dB:n sisällä, ja ääni tulee 23–40 näytettä (enintään 0,8 ms) myöhemmin. Kuorma on suunnilleen ennallaan. Ei kokeiltu DAWissa eikä kuunneltu.

## Säätimet

| Osio | Säätimet | Selitys |
|---|---|---|
| Algoritmi | 1–6 | 1: 3→2→1 · 2: (2+3)→1 · 3: 3→1 ja 3→2 · 4: 2→1 + 3 · 5: 3→2→1, ulos 1+2 · 6: kaikki rinnakkain (urkuadditiivinen). Kaavio näkyy pienessä LCD:ssä. |
| Modulaatio | PM, TZ, LIN, EXP | **PM** = DX-tyylinen vaihemodulaatio, joka pysyy aina vireessä (oletus). **TZ** = lineaarinen FM läpi nollan, pysyy vireessä. **LIN** = lineaarinen FM, jossa taajuus ei mene negatiiviseksi: sävel nousee modulaation mukana. **EXP** = eksponentiaalinen FM, jossa vire ajelehtii kuten analogisessa. Sillä syntyvät esim. "pew"-äänet |
| Kantaja (op1) | SINI, SAHA, KANTTI, PULSSI, RESO | PD-aallot (vaiheen vääristys, CZ-henkinen). **Syvyys** säätää vääristyksen määrää, ja **Verho** määrää, kuinka paljon se seuraa operaattori 2:n verhoa (CZ:n DCW). PD:n voi yhdistää FM:ään |
| Operaattori 1–3 | Aalto, Kiinteä + Hz, Karkea, Hieno, Taso, A, D, S, R (op3: FB) | **Karkea** on suhde soitettuun nuottiin: 0,5, 1, 2 … 16. **Hieno** lisää siihen 0–99 %. **Kiinteä** käyttää Hz-arvoa nuotista riippumatta. Kantajan **Taso** on voimakkuus, modulaattorin taso modulaation määrä. 8 aaltomuotoa: sini, puolisini, tasasuunnattu, neljännekset, tupla, tupla-tasasuunnattu, pehmeä ja kärki. **FB** = op3:n takaisinkytkentä |
| Makrot | Kirkkaus, Isku, Vel→kirkk., Pehmeys | **Kirkkaus** = kaikki modulaatioindeksit yhdellä nupilla, lisäksi takaisinkytkentä, PD-syvyys ja additiivisissa algoritmeissa (esim. Urut) ylempien kantajien taso. **Isku**: + = modulaatio hyppää iskun alussa ylös ja modulaattorien verhot lyhenevät (napakka, kirkas isku), − = kaikkien operaattorien attack hidastuu (turpoava alku) ja modulaattorien verhot pitenevät. **Vel→kirkk.** = lyöntivoima kirkastaa ääntä. **Pehmeys** pyöristää yläpäätä (alas ~800 Hz:iin) ja puolittaa modulaation |
| PD | Kantaja, Syvyys, Verho | PD-säätimet vaikuttavat vain, kun kantajaksi on valittu PD-aalto (SAHA, KANTTI, PULSSI, RESO). SINI-kantajalla ne ovat himmennettyinä |
| LFO | Muoto, Nopeus, Viive, Vibrato, Indeksi | Viive häivyttää LFO:n esiin nuotin alusta |
| Arpeggiaattori | ARP, Tila, Nopeus, Okt, Gate | Tahdistuu DAW:n tempoon ja paikkaan. Tilat: ylös, alas, ylös-alas, satunnainen ja soittojärjestys. 1–3 oktaavia |
| Suodin ja särö | Suodin, Cutoff, Reso, Särö, Määrä, Mix | Suotimet ja säröt tulevat kirjastosta: Katkarapu, Kumiankka sekä RAT, Overdrive, Fuzz, Taittaja ja Murska |
| Ääni | Mono, Liuku, Viritys, Jousi, Voimakkuus | |

LCD näyttää presetin nimen ja viimeksi säädetyn parametrin arvon.

## Tehdaspresetit

Presetit vaihdetaan + / − -napeilla tai DAW:n preset-valikosta.

| # | Preset | Näyte |
|---|---|---|
| 1 | Init | `samples/00_init.mp3` |
| 2 | EP (DX-tyylinen sähköpiano) | `samples/01_ep.mp3` |
| 3 | Basso | `samples/02_basso.mp3` |
| 4 | Kello | `samples/03_kello.mp3` |
| 5 | Brass | `samples/04_brass.mp3` |
| 6 | Pluck | `samples/05_pluck.mp3` |
| 7 | Urut | `samples/06_urut.mp3` |
| 8 | Goa-lead (TZ + Katkarapu + RAT) | `samples/07_goa_lead.mp3` |
| 9 | Pew (EXP) | `samples/08_pew.mp3` |
| 10 | PD-saha | `samples/09_pd_saha.mp3` |
| 11 | PD-reso | `samples/10_pd_reso.mp3` |
| 12 | Goa-arp (1/16 ylös-alas, 2 okt) | `samples/11_goa_arp.mp3` |
| 13 | Kilkatus | `samples/12_kilkatus.mp3` |

## Rakentaminen

```sh
git clone --recursive https://github.com/s2000591/pikkufm
cmake -B build && cmake --build build --config Release
```

GitHub Actions kääntää Windows-version jokaisesta pushista (Artifacts: `Pikkufm-Windows`). Kun versio nostetaan `CMakeLists.txt`:ssä, mainin build tekee julkaisun.

```sh
cmake -B build -DPF_BUILD_TESTS=ON && cmake --build build --target RenderTest && ./build/RenderTest_artefacts/Release/RenderTest out
g++ -O2 -std=c++17 -Ilib/kirjasto/include tools/render.cpp -o render && ./render out   # moottori ilman JUCEa, kaikki presetit
```

Presetit ovat tiedostossa `Source/Presets.h` moottorin parametreina, joten demotyökalu ja plugin käyttävät samoja.
