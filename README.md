# Tekk Box – VST3-Drum-Plugin für FL Studio

16 Pads, 44 Sounds (6 Hardtekk-Kicks aus der Kick Schmiede, 7 weitere Kicks, Snares, Claps, Hats, Ride, Crash, 13 Percs), alles live synthetisiert. Die Sounds klingen exakt wie in der Tekk Box im Browser.

Pro Pad: Sound, Tune (±24 Halbtöne), Decay, Drive, Tone, Level, Pan, Choke-Gruppe. Dazu 5 Kits: Hardtekk, Hardtekk Kicks, Freetekno, Techno, Perc. Alle Regler lassen sich in FL automatisieren.

## Plugin bauen

Der Quellcode muss einmal zu einer `.vst3`-Datei kompiliert werden. Weg A geht komplett im Browser, ohne dass du etwas installierst.

### Weg A: GitHub baut es für dich (empfohlen)

1. Kostenlosen Account auf github.com anlegen.
2. Oben rechts auf **+ → New repository**, Name z. B. `tekkbox`, **Private** auswählen, **Create repository**.
3. Auf **uploading an existing file** klicken und den **Inhalt** dieses Ordners hineinziehen (`CMakeLists.txt`, `README.md`, die Ordner `Source` und `tools`). Unten auf **Commit changes**.
4. Den Build-Ablauf anlegen: im Repository auf **Add file → Create new file**, als Namen exakt `.github/workflows/build.yml` eintippen und den Inhalt der Datei `.github/workflows/build.yml` aus diesem Ordner hineinkopieren. **Commit changes**.
   (Der Ordner `.github` ist versteckt und wird beim Hochziehen oft nicht mitgenommen, deshalb dieser Schritt extra.)
5. Oben auf den Reiter **Actions**. Der Lauf „VST3 bauen“ startet von selbst und braucht etwa 10 bis 15 Minuten.
6. Wenn der Haken grün ist: den Lauf anklicken, unten bei **Artifacts** auf **TekkBox-VST3-Windows** klicken und das ZIP laden.

Falls der Lauf rot wird: auf den roten Schritt klicken, die Fehlermeldung kopieren und mir schicken.

### Weg B: Selbst bauen auf Windows

Voraussetzungen: Visual Studio 2022 Community mit „Desktopentwicklung mit C++“, CMake und Git. Dann in diesem Ordner:

```
cmake -B build -A x64
cmake --build build --config Release --target TekkBox_VST3
```

Das Plugin liegt danach in `build\TekkBox_artefacts\Release\VST3\Tekk Box.vst3`.

## In FL Studio einbinden

1. Den Ordner `Tekk Box.vst3` nach `C:\Program Files\Common Files\VST3` kopieren.
2. In FL Studio: **Options → Manage plugins → Find installed plugins**. Bei „Tekk Box“ den Stern setzen.
3. Im Channel Rack auf **+** und **Tekk Box** wählen.

## Spielen

- Pad 1 bis 16 liegen auf den Noten **C5 bis D#6** (FL-Schreibweise, MIDI 60–75) und zusätzlich auf **C3 bis D#4** (MIDI 36–51).
- Im Step-Sequencer von FL spielt ein Kanal standardmäßig C5, also Pad 1. Für mehrere Pads am einfachsten die Piano Roll nehmen: jede Zeile ist ein Pad.
- Pad im Plugin anklicken = auswählen und vorhören.
- Hats auf Pad 5 und 6 sind in Choke-Gruppe 1: die geschlossene Hat schneidet die offene ab.
- Die Sounds werden intern mit 44,1 kHz erzeugt und bei anderen Projektraten automatisch umgerechnet.

## Aufbau

- `Source/TekkSoundsCore.h` – die Sound-Engine (reines C++, ohne JUCE)
- `Source/TekkSoundList.h` – die 44 Sound-Rezepte, automatisch erzeugt aus `tools/tekklib.js` mit `node tools/gen.cjs > Source/TekkSoundList.h`
- `Source/PluginProcessor.*` – Parameter, Stimmen, MIDI
- `Source/PluginEditor.*` – Oberfläche
- JUCE 8 wird beim Bauen automatisch geladen. Für eigene Veröffentlichungen gelten die Lizenzbedingungen von JUCE.
