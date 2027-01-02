# MIDI Tools for MS-DOS and Windows 3.x

## Studio source releases

Build locally in fresh folders. [Release checksums](downloads/SHA256SUMS.txt) · [Review and build notes](STUDIO.md)

**Security notice** — Security software blocked WINST20.ZIP, DOS197.ZIP and DOS199A.ZIP. The cause remains unresolved. Leave all three blocked. The current Studio packages contain source, build instructions and data files. No compiled programs are bundled. Earlier commits and legacy packages may contain executables.

## DOS Studio 1.99b · Percussion routing

[DOS199B.ZIP](downloads/DOS199B.ZIP) · [Source](fbstudio/v199b) · [Routing logic](fbstudio/v199b/SC55.H) · [Regression tests](fbstudio/v199b/CHECK.C)

Extract the FB199B folder and run `BUILD` then `STUDIO.EXE` with Open Watcom for DOS. The archive contains only C source, headers, BUILD.BAT, README.TXT and MANIFEST.TXT. The earlier security alerts remain unresolved. Leave flagged files blocked.

**Both** means unfiltered channel 10. The SC-55 file mode (**F5, G**) now prefers a completely unused channel and can also borrow a channel containing only recognised setup messages in the first two seconds. Any note anywhere in the song rules that channel out. The borrowed channel's setup is suppressed on the wire while its original events remain in the take. File channel 10 is redirected to SC-55 Part 10. Pads and patterns continue to reach the RD-6 on channel 10. **S, F5, Y** requests stock channel assignments. Custom setups cannot be restored automatically. Physical confirmation pending.

## DOS Studio 1.99 · Graphical Studio for SC-55 and RD-6

[Source ZIP](downloads/DOS199.ZIP) · [Read the C source](fbstudio/v199/STUDIO.C) · [Setup and controls](fbstudio/v199/README.TXT) · [SHA-256 manifest](fbstudio/v199/MANIFEST.TXT)

Build in a fresh FB199 folder with Open Watcom 32-bit DOS. Run `BUILD` then `STUDIO.EXE`. The ZIP contains C source, headers, BUILD.BAT and text only.

Connect Axiom 25 OUT → Sound Blaster IN, then Sound Blaster OUT → SC-55 IN and SC-55 THRU → RD-6 IN. Set keys to CH1, pads and RD-6 to CH10. **F7** tests and learns pads. **F2** records keys and mapped pads together. **F3** edits patterns. **F4** toggles the drum loop.

**S, F5, Y** requests a channel 10 split on stock SC-55 device 17, drum Map 1. RD-6 gets notes 36, 39, 40, 42, 45, 46, 50 and 51. SC-55 handles other supported percussion and all 15 melodic channels. Before the split both modules can sound together. **S, F5, Y** again requests defaults. Custom maps cannot be recovered automatically. Bench confirmation pending.

The main DOS build leaves GAIA integration for later and keeps FB-01 allocation outside Studio. Older versions remain archived below.

The build creates the main graphical `STUDIO.EXE` and an identical `PREVIEW.EXE` for existing shortcuts. Use the full extension if an older STUDIO.COM is present. **V** switches between the 16 tracks and piano roll. Both use the RD-6 colour scheme with an elapsed-time ruler and moving playhead. **F6** and **F7** open grooves and pads while stopped. The routing and exit prompts accept keyboard and mouse input.

![Studio tracks during DOSBox playback](docs/studio199.png)

[View piano roll](docs/roll199.png) · [View RD-6 editor](docs/drums199.png)

## Earlier builds

[1.98 source](fbstudio/v198/README.TXT) · [1.98 playback](docs/studio198.png)

[1.97 pad setup](fbstudio/v197/README.TXT) · [F7 screenshot](docs/pads197.png)

## DOS Studio 1.96 · RD-6 groove library

[Source / DOS196.ZIP](downloads/DOS196.ZIP) · [Starter bank / GROOVES.R19](downloads/GROOVES.R19) · [Controls and tempo chart](fbstudio/v196/README.TXT)

**Studio 1.95** can open the starter bank without a rebuild. Save your current project first. Copy GROOVES.R19 to the Studio folder, press **F3**, **O**, then select the file. Choose 01–20. The bank has one shared tempo of 120 BPM.

**Studio 1.96** adds a built-in library. Build in a fresh FB196 folder. Press **S**, **F6**, then **Space** to audition. Use arrows or mouse, **T** for suggested or project timing, **Enter** to copy to a free pattern and **Esc** to cancel. Timing changes affect the whole project. Studio never overwrites an occupied slot from the library.

![RD-6 library in DOSBox](docs/library196.png)

<details><summary>All 20 grooves and suggested settings</summary>

| Pattern | Groove | BPM | Swing |
|---|---|---|---|
| 01 | Four-floor House | 124 | 50% |
| 02 | Acid Techno | 132 | 50% |
| 03 | Boom Bap | 90 | 56% |
| 04 | Electro Breaks | 128 | 50% |
| 05 | Post-punk | 148 | 50% |
| 06 | Darkwave | 112 | 50% |
| 07 | New Wave | 136 | 50% |
| 08 | Synthpop | 118 | 50% |
| 09 | Straight Rock | 116 | 50% |
| 10 | Indie Shuffle | 122 | 65% |
| 11 | Disco | 120 | 50% |
| 12 | Funk Pocket | 103 | 55% |
| 13 | Soul Backbeat | 94 | 58% |
| 14 | Reggae One Drop | 76 | 53% |
| 15 | Dub Space | 72 | 57% |
| 16 | Latin Pop | 104 | 50% |
| 17 | Half-time Trap | 142 | 50% |
| 18 | Drum and Bass | 172 | 50% |
| 19 | Industrial | 126 | 50% |
| 20 | Tom Turnaround | 120 | 50% |

</details>

## DOS Studio 1.95 · Studio and RD-6 in one graphical preview

[Download DOS195.ZIP](downloads/DOS195.ZIP) · [Build and controls](fbstudio/v195/README.TXT) · [Studio](docs/studio195.png) · [Drums](docs/drum195.png) · [Piano roll](docs/roll195.png) · [Filename prompt](docs/export195.png)

Extract in a fresh folder and run `BUILD` then `STUDIO.EXE`. **F2 Studio** and **F3 RD-6** share MIDI and can play together. **F4** toggles drums and **S** stops both. On the drum page **W** saves a named R19 project and **E** exports one MIDI pass. Enter accepts an unused filename. **O** reopens projects. On the Studio page **L** opens MIDI files and **W** saves a separate take.

Source only, built with Open Watcom 32-bit C and tested in DOSBox. Hardware verification pending. F5 offers optional SC-55 Part 10 isolation for standard routing. Other receivers require manual configuration. Keep 1.8 for automatic routing, score and FB-01 SysEx editing.

## DOS 1.9 preview · RD-6 graphical companion

[Source only (DOS19SRC.ZIP)](downloads/DOS19SRC.ZIP) · [Setup and controls](fbstudio/v19/README.TXT) · [DOSBox screenshot](docs/DRUM19.png)

Studio 1.8 remains the main DOS application. Use its D screen to loop drums while recording a take. Build DRUM19 separately with Open Watcom 32-bit C for a 1024×768 pattern grid, pad capture, programmable FM click, swing, song order and Type 0 MIDI export. DOSBox tested without external MIDI. Hardware testing is pending.

## MIDI Studio 2.0.1 for Windows 3.1x · Win16 preview

**[Download WIN20SRC.ZIP](https://raw.githubusercontent.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/main/downloads/WIN20SRC.ZIP)** · [Open Watcom source](winstudio/v20) · [Setup, controls and limits](winstudio/v20/README.TXT)

**For source review only pending independent assessment.** A local rebuild reproduced the previous executable. Defer running the Windows build. Version 2.0.1 distinguishes an empty take from a disconnected port and reports MIDI output errors. MIDI In enables Axiom recording. Press F1 for controls.

The piano roll and event list share a selection. Playback uses file channels. Live patch selection covers the SC-55, FB-01 and GAIA. Use DOS 1.7 for automatic TRIO routing and FB-01 voice editing. The file engine was tested separately. Physical MIDI output remains unconfirmed.

## MIDI Studio 1.8 for MS-DOS · Current release

**[Download DOS18SRC.ZIP](https://raw.githubusercontent.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/main/downloads/DOS18SRC.ZIP)** · [NASM source](fbstudio/v18) · [Setup and shortcuts](fbstudio/v18/README.TXT) · [Print the 1.7 keyboard overlay](fbstudio/v17/FKEYS.PDF)

MIDI Studio 1.8 is the main Studio build. Start here to play, record and edit MIDI with the Axiom 25, Yamaha FB-01, Roland SC-55 and optional GAIA SH-01. Future Studio development starts in [fbstudio/v18](fbstudio/v18).

Extract with folders enabled under `C:\FBPLAYER`. In a fresh `C:\FBPLAYER\FB18` directory, review the files and run `BUILD` with NASM on your PATH. After a successful build run `STUDIO`. Keep earlier installations in their own directories. This 16-bit real-mode build requires a 386 or later, VGA, a Sound Blaster DSP MIDI adapter and 452 KiB free conventional memory plus DOS overhead.

### D · RD-6 drum editor and Sound Blaster FM metronome

![Studio 1.8 drum grid running in DOSBox](docs/DRUM18.png)

1. Start with the RD-6 alone on MIDI Out, receiving on 10 with its sequencer stopped. Listen to the RD-6 and the Sound Blaster audio outputs. Check **T** in the drum editor. Other modules listening on the same channel can double the notes.
2. Press **D** from an idle main panel. **F** fills a blank page. Click to toggle hits, right-click for accents. Adjust **+/-** for tempo and **[ ]** for length. **Space** loops. **K** copies over the other page, **Y** switches pages, and **J** chains A and B.
3. Select a row and press **1–8** to assign a pad. Match **I** to the Axiom pad channel. **L** learns the next pad strike. **R** in the editor records to the nearest step. Press **R** again to end capture. **W** saves a new BEATnn.RD6. Use comma and period to choose slots and **O** to open.
4. **C** enables the OPL2 click. Adjust **G** for the accent cycle and **Q** for level. **Esc** leaves the loop running. **B** on the main screen toggles it and **S** stops everything. **B** inside the drum editor arms automatic start with the main transport.
5. For click-only recording, turn Loop and Arm off and Click on. Return to the main panel and press **R**. The click and generated hits stay out of the MIDI take.

Studio drives external notes at a fixed BPM, independent of the song tempo map. It leaves the RD-6 pattern memory untouched. See the [drum guide and note map](fbstudio/v18/README.TXT). The [previous DOS 1.7 sources](downloads/DOS17SRC.ZIP) remain available.

### Graphical piano roll at 1024 × 768

Stop playback and press **H** on the main panel or **G** in the event or score editor. **Esc** returns to the previous screen. The main **G** command still reads the Yamaha voice.

![MIDI Studio 1.7 graphical piano roll captured in DOSBox with a four-channel test pattern](docs/PIANO17.png)

- **Tab** selects the source. Other channels remain visible and locked. Gold marks the selected note.
- Drag the note body to move it or its right tip to trim it. Right-click the grid to add a note. **U** undoes one edit.
- **Space** plays or stops. **Z** changes the zoom. **PgUp/PgDn** turn pages. **W/S** scroll by octave. Return to the main panel before using **W** to save.
- Ruler numbers count groups of four quarters. The display follows the imported tempo map. See the [controls and limits](fbstudio/v18/README.TXT).

The graphical screen uses a banked VESA 1024 × 768 × 8-bit mode. No DOS extender is needed to run Studio. If that mode is unavailable, **K** and **N** keep working in text mode. DOSBox and simulated BIOS tests passed. Testing on the physical video card and GM-6 is pending.

[1.6 source](fbstudio/v16)

### Axiom 25 live instrument selection

Stop and press **A**. Try **2**, then **Enter** to select Yamaha EPiano1 on channel 16. Release keys before changing sounds. These controls change the live NOTE CH target. Use **C** for song assignments.

![DOSBox Axiom device selection](docs/AXIOM16.png)

| Axiom CC20 | Device | CC21 bank index | Program Change |
| --- | --- | --- | --- |
| 0 | SC-55 · CH 1 | 0 | 0–127 |
| 1 | FB-01 · CH 16 | 0–4 for ROM banks 3–7 | 0–47 |
| 2 | GAIA · CH 15 | 0 User, 1 USB, 2 Preset, 3 PCM | 0–63 or 0–7 for PCM |

These are custom controller assignments. **CC20** selects the module, **CC21** selects its bank and **Program Change** sends the patch while the A page is open. The PC keyboard and mouse work without controller programming.

[STUDIO.INI](fbstudio/v18/STUDIO.INI) holds startup preferences. [SC55.INI](fbstudio/v18/SC55.INI), [FB01.INI](fbstudio/v18/FB01.INI) and [GAIA.INI](fbstudio/v18/GAIA.INI) hold fixed-width labels, live channels and optional SysEx. Initialisation is blank by default and requires **Y** on the A page. Follow the [file layout and bench guide](fbstudio/v18/README.TXT).

**Esc** at idle opens an [exit confirmation](docs/EXIT16.png). With pending changes, **Y** saves the listed items, **N** discards them and exits, and **Esc** returns. A failed save keeps Studio open. The second page of [FKEYS.PDF](fbstudio/v18/FKEYS.PDF) covers the Score editor.

[1.5 source](fbstudio/v15)

![DOSBox capture of the linked score and velocity lane](docs/SCORE15.png)

### Editing a part

Stop with **S** and press **N**. The red note, performance bar and time readout follow the same event. **Tab** changes source part. Other parts are dim and locked. The header separates the source channel and program from the routed output. **C** on the main panel still controls hardware assignments.

| In Score | Action |
| --- | --- |
| Left / Right or click | Select an event in the active lane |
| **K** / **E** | [Chromatic roll](docs/GATE15.png) / raw event list. Use **N** from the list to return. |
| **L** / **+** or **−** | Cycle velocity, expression, pedal, program, modulation, volume and pan. Adjust the selected value. |
| Up / Down | Transpose the note and its release together |
| **[** and **]** / **,** and **.** | Adjust gate / shift the pair in 10 ms steps |
| **I** / **D** / **U** | Insert after a note / delete / undo one change |
| **Q** / **X** / **F** / **B** | Display grid / accidental spelling / hide other parts / white notes |
| **A** / **H** | Preview on NOTE CH / audition with bank, program and selected CCs in FILE CH |

**H** changes hardware state and releases sustain after preview. Navigation alone sends no patch changes. See the [editor guide](fbstudio/v18/README.TXT) for the exact chase rules.

This is a four-quarter staff guide with one part per MIDI source channel. Channel 10 uses drum numbers. Type 1 tracks sharing a channel appear together. The grid leaves performance timing alone. **W** writes a new Type 0 file with millisecond timing. It omits the original tempo map, track structure, SysEx and notation metadata. Keep the original MIDI file.

[1.4 source](fbstudio/v14)

### First session

1. Use **L** to [browse MIDI files](docs/LOAD14.png). Start with the supplied TAKE01.MID diagnostic.
2. Press **C**, choose the rig below and press **Enter**. **Esc** cancels the draft. The selected rig applies to later imports until exit.
3. **Space** plays, **K** opens the 16-channel piano roll, **M** monitors channels and **S** stops.
4. **R** records. **O** overdubs up to 4,096 combined events. Release keys before **S**. **E** opens the [event editor](docs/EDIT14.png). **U** undoes one edit or overdub. **W** saves to the next free numbered MIDI file and clears undo.

| In configuration | Assignment |
| --- | --- |
| [D · DUO](docs/DUO14.png) | Yamaha FB-01 for priority FM sounds, SC-55 for channel 10 percussion and remaining parts. Disconnect or mute the GAIA. |
| [A · TRIO](docs/TRIO14.png) | The startup default adds one GAIA synth part on channel 15. Use the [controller](docs/GAIA14.png) with **4**. |

Use the [Axiom panel](docs/AXIOM14.png) to enable channel 10 pads, playing along, optional remote transport or loop. The Axiom is the sole keyboard. Use **G** for Yamaha voice readback and **V** for parameter pages. The GAIA works as a sound module only. Turn off its GM Parts on the instrument.

**Save synth edits before testing.** Routed playback changes temporary assignments. Stop sets the documented bench defaults. The program cannot recover previous front-panel edits. The [setup guide](fbstudio/v18/README.TXT) covers routing, the optional MIDI merger and file limits.

### Rebuilding

Use `BUILD.BAT` with DOS NASM on the bench. On a modern machine, run `python RELEASE.PY` from `fbstudio/v18` with NASM and Unicorn installed. It builds in a temporary folder, tests the binaries and produces the DOS archive. Eighteen simulated scenarios, timing and memory-boundary checks passed. DOS NASM produced matching binaries in DOSBox. Physical hardware checks are pending.

[1.3 review branch](https://github.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/tree/studio-1.3-review) · The 0.9 two-module release remains below for comparison.

## FB Studio 0.9 for DOS · Archived release

[Studio source](fbstudio/v09) · [Setup and controls](fbstudio/v09/README.TXT) · [Read the source step by step](docs/SOURCE.md)

Extract with folders enabled under `C:\FBPLAYER`. Start `STUDIO` from `C:\FBPLAYER\FB09`. **L** browses MIDI files, **Space** plays, **R** records, **S** stops and **W** saves to a free slot in the launch directory. **V** opens the read-only Yamaha viewer. Press **V** again to return.

### F1 — Function keys and keyboard overlay

[Print the A4 keyboard overlay](fbstudio/v09/FKEYS.PDF) · [Overlay generator](fbstudio/v09/OVERLAY.PY)

Press **F1** or **?** for the clickable guide. **F1**, **Esc** or a right click returns to your screen. Playback and recording continue while you read it.

![FB Studio function key guide showing setup, transport, views and panic in DOSBox](docs/KEYS08.png)

In the browser **F5** refreshes the folder. In Configuration **F2** recalls a preset and **F3** saves one. Use **V** and **P** for View and Panic on keyboards with ten function keys.

Print at actual size on A4 landscape. Check the 50 mm line and cut out three groups of four keys in colour or black and white. The default spacing is 19.05 mm. For a custom strip, measure four key centres from F1 to F4, divide that distance by three and pass the result in millimetres to `python OVERLAY.PY` as its argument.

### K — Piano roll

Press **K** or **F10** to see all 16 MIDI channels together. Each row keeps its input number even when you swap outputs. The instrument column follows program changes during playback. Unused channels keep their number with the name blank.

![FB Studio 0.9 in DOSBox with JOrgan1, Muted Guitar, EPiano1 and a yellow Standard Kit on channel 10](docs/ROLL09.png)

In DUO mode, **cyan** shows the assigned Yamaha ROM voice and **green** shows the Roland part by GM program name. **Yellow** marks the channel 10 kit and its hits in DUO and FILE CH. NOTE CH shows the single Yamaha voice when available. Labels reflect Studio’s routing and MIDI data. External front-panel changes can differ.

- Click an instrument to see its pitches. **I** switches between the 19-key keyboard and all 16 channels.
- **Tab** isolates channels with notes in turn. **Up / Down** changes channel in the overview or shifts the keyboard in pitch view.
- **+ / −** zooms. **Left / Right** browses time pages while stopped. **Home** returns to the start.
- **Space** plays or stops. **K**, **Esc** or right click returns to the previous screen while playback continues.

The red playhead follows the song. Overlapping notes on one channel share a bar in the overview. Use pitch view to separate them. Bars end at key release, even when the pedal sustains the sound.

### Yamaha and Roland together

**Save any unsaved synth edits before playback.** Connect Sound Blaster MIDI OUT → SC-55 MIDI IN, then SC-55 THRU → FB-01 MIDI IN. Listen to both audio outputs. Enable SysEx on both modules, use Roland device ID 17 and match the Yamaha system channel to Studio.

1. Press **L** and choose a MIDI file. Standard imports default to **DUO**. Studio prioritises organs, electric pianos and other FM matches within the Yamaha’s eight-note limit. The SC-55 plays channel 10 drums, unmatched instruments and parts that would exceed the remaining notes.
2. Press **C** while stopped to edit the assignments. Adjust the module, output channel, Yamaha bank, voice and note allocation with the arrow keys and **+ / −** or left and right clicks. **A** recalculates the defaults. **Enter** applies the changes. **Esc** cancels.
3. Inside Configuration, **W** saves a preset to a free editor slot and **L** recalls it. The files are named `DUO01.CFG` through `DUO99.CFG`. On the main screen these keys still save and load MIDI.
4. Press **M** then **Space**. Allow a few seconds for setup. **8** switches between all output channels and the assigned Yamaha parts. **M** returns to the editor.

![Studio 0.6 configuration screen running in DOSBox with test assignments](docs/DUO06.png)

**Stopping DUO** sets the Yamaha to EPiano1 with eight notes on channel 16 and turns Roland part 16 reception off. It leaves Roland parts 1–15 on their numbered channels. Studio cannot recover prior front-panel edits. Read the [setup and preset notes](fbstudio/v09/README.TXT) before using custom configurations.

**F** cycles through DUO, FILE CH for original MIDI channels and NOTE CH for a single voice. Live playing and recording still use NOTE CH. Imports support SMF 0 and 1 with PPQN timing, up to 64 tracks, 65,534 bytes and 16,384 events. Allow 452 KiB of conventional memory. Live recording holds 4,096 events.

The DOSBox screen and emulated MIDI output have been checked. Physical two-module testing remains open.

## Standalone FB Keys

[Download FBKEYS14.ZIP](downloads/FBKEYS14.ZIP) · [DOS 1.4 source](fbkeys/v14) · [Keyboard and controller setup](fbkeys/v14/README.TXT)

Version 1.4 shows the raw MIDI byte count and checks up to 32 incoming bytes per pass. Use the counter to distinguish a silent input from a controller mapping issue.

## Previous FB Keys releases

**[Download FB Keys 1.3 for DOS](https://raw.githubusercontent.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/main/downloads/FBKEYS13.ZIP)** · [Quick start](fbkeys/v13/README.TXT)

Extract into a new directory, exit Windows and run `FBKEYS`. Press **M** to inspect incoming MIDI with forwarding paused. Use **D** on a learned knob to compare its clockwise and anticlockwise values. Press **M** to return and **W** to save.

[Player notes and source](fbkeys/) · [DOS 1.2 ZIP](downloads/FBKEYS12.ZIP) · [DOS 1.0 and Windows 3.1 source ZIP](downloads/FBKEYS11.ZIP)

## Play the Yamaha from the Axiom

1. Connect Axiom MIDI OUT to the Sound Blaster adaptor's MIDI IN. Connect adaptor OUT to SC-55 IN, then SC-55 THRU to FB-01 IN. For Yamaha alone, connect adaptor OUT directly to FB-01 IN. Monitor the Yamaha audio output separately.
2. Set FB-01 System Channel 1 and Instrument 1 receive channel 16. Allocate eight notes to Instrument 1 for solo piano. Enable SysEx reception. If using the Roland, turn Part 16 receive off to prevent doubling. Save any unsaved edits before changing sounds.
3. In Cakewalk Professional 3.01 for Windows, open **Settings → MIDI Devices**. Highlight the external Sound Blaster MIDI input and put its external output first. The FM synthesizer and Virtual Piano are separate devices.
4. Extract the ZIP and open **FBIN16.WRK**. Under **Settings → MIDI In**, check all 16 Record and Echo boxes. Under **Settings → MIDI Thru**, choose Auto with track 1 selected, or Manual with port 1, channel 16 and both offsets at zero. Check the actual mode after opening the file.
5. Rewind to the beginning and press Space. Listen for two notes. When playback stops, select **AXIOM LIVE** and play the keys. The Axiom can stay on channel 1.

## Two test notes but silent keys?

This happened on the bench. Cakewalk had unchecked input channels 1, 3, 4, 8, 9 and 14. Checking all 16 restored live playing immediately. The filter acts **before** MIDI Thru maps incoming notes to channel 16. Successful playback alone only tests the output path.

If it still fails, record a few keys on track 1 and inspect the recorded notes. An empty take points to the input device, filter or keyboard connection. If the take plays back, check MIDI Thru and the active track. Recheck the input boxes after opening an older project.

## What's in the kit

**[Download FB01KIT.ZIP](https://raw.githubusercontent.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/main/downloads/FB01KIT.ZIP)** · [Two-module test and SysEx details](docs/PAIR.TXT) · [Source files](src)

The bench PC is a Pentium 100 MHz with 16 MB RAM, MS-DOS 6.22 and Windows 3.11.

| File | Use |
| --- | --- |
| FBIN16.WRK | Two test notes and a live keyboard track |
| FBPLAY.WRK | Silent piano setup, bank 4 voice 21 |
| VOICES/KEYS17.WRK through KEYS31.WRK | Fifteen variations using the Yamaha's built-in voices |
| CHECK16.WRK | Test the current channel assignments without SysEx |
| SCFBTEST.WRK and SCFBTEST.MID | Hear Roland piano, Yamaha brass, then both |
| SCBACK.WRK | Restore Roland Part 16 to channel 16 only |
| SYSEX | Individual messages for the two-module test |

Start each voice project from the beginning to send its setup. The voice projects make no sound until you play. The Yamaha projects select temporary settings without storing a bank. The pair test changes both modules' playing settings. See [PAIR.TXT](docs/PAIR.TXT) before running it.

## Platform notes

The live test was on Windows 3.11 with the Creative Sound Blaster 2.0 Wave and MIDI driver. Digital audio playback is unnecessary. The DOS environment used `BLASTER=A240 I5 D1 T3`. These values describe this card's settings. Entering 240 and IRQ 5 in Cakewalk 5.0's MPU-401 setup produced a detection error on this PC.

We used DOS Cakewalk converters to create the WRKs and DOSBox MIDI captures to check test playback. The emulated interface does not establish native DOS support for the physical Sound Blaster. The bench confirmed the input-filter fix in the open Windows project. The corrected files and individual voices still need a full hardware retest.

[Build and verification notes](docs/BUILD.md) explain the input mask and the scope of the fix. This repository contains original setup projects and diagnostic notes. Bring your own Cakewalk installation.

## Tools, references and acknowledgements

Thanks to the authors, maintainers and archivists who made these tools, manuals and examples available. The ready-to-run DOS releases include compiled programs. The development tools below are for rebuilding or testing them.

### Build and test tools

| Tool | How we used it |
| --- | --- |
| [NASM](https://www.nasm.us/) | Assembles the 16-bit DOS programs into `.COM` files. See the [Studio build instructions](fbstudio/v09/README.TXT). |
| [Python 3](https://www.python.org/) | Generates the text screens, builds the Cakewalk kit and runs the automated tests. |
| [Unicorn Engine](https://www.unicorn-engine.org/) | Runs the assembled DOS code against a simulated Sound Blaster DSP, timer, keyboard, mouse and file system in [TEST.PY](fbstudio/v09/TEST.PY). |
| [DOSBox](https://www.dosbox.com/) | Checks the text interface, file browser and MIDI playback in a DOS environment. |
| [Mido](https://mido.readthedocs.io/) | Provides an independent reading of MIDI files for comparing the order and contents of Studio’s outgoing messages. |
| Cakewalk Professional and the DOS ASC2CAKE converter | ASC2CAKE converts the [ASC sources](src/README.md) into WRK projects for playback and MIDI Thru testing. The [kit build guide](docs/BUILD.md) explains which files to supply. |
| [ReportLab](https://www.reportlab.com/) | Generates the printable keyboard overlay from the chosen key spacing. |
| [GCC](https://gcc.gnu.org/) | Checks the Windows C source for syntax errors using compatibility headers. The [Win16 build scripts](fbkeys/v10/README.TXT) target Microsoft Visual C++ 1.52c or Borland C++ 3.1. A native Windows build remains untested. |

### Hardware manuals and technical references

- **Yamaha FB-01** — The [owner’s manual](https://www.opl3.com/wp-content/uploads/2018/11/FB01E.pdf) lists the factory voices on printed page 7 and describes MIDI messages and data layouts on pages 46–57. See also the [service manual](https://www.opl3.com/wp-content/uploads/2018/11/FB-01_SERVICE_MANUAL.pdf) and [Llama Music’s FB-01 resources](https://llamamusic.com/fb01/index.html).
- **Roland Sound Canvas SC-55** — The [owner’s manual and MIDI implementation](https://cdn.roland.com/assets/media/pdf/SC-55_OM.pdf#page=74) are useful alongside the [two-module routing and SysEx notes](docs/PAIR.TXT).
- **M-Audio Axiom** — The [Axiom user guide](https://c3.zzounds.com/media/060801_Axiom_UG_EN01-20606b7f16e96880597bb2c1076ad0a1.pdf) covers controller assignments. The [Bitwig Axiom 25 script](https://github.com/phaethon/bitwig-axiom/blob/5fe28ba34b214394235b98a35ca868b3cb1cca31/axiom25.control.js) helped explain relative encoder values around 64.
- **Creative Sound Blaster** — The [Sound Blaster programming manual](https://www.scs.stanford.edu/05au-cs240c/lab/hardware/SoundBlaster.pdf) documents the DSP ports and commands used by [Studio’s MIDI driver](fbstudio/v18/SB.INC).
- **Windows 3.1x** — The [Windows 3.1 SDK archive at PCjs](https://www.pcjs.org/software/pcx86/sdk/windows/3.10/) and [Eric’s Windows 3.x resources](https://ericexperiment.com/windows3x) provide background for the Windows edition of FB Keys.

### Projects and examples that informed the design

| Project | What it contributed |
| --- | --- |
| [picoMIDI](https://github.com/royedmund/picoMIDI) | A starting point for the compact screen layouts, keyboard shortcuts and hardware routing workflow. |
| [DOSMid by Mateusz Viste](https://mateusz.fr/dosmid/) · [Tronix286 DOSMID source](https://github.com/Tronix286/DOSMID) | The main reference for showing MIDI channels, program names and live activity together on one DOS text screen. |
| [FB01 Sound Editor by Frederic Meslin](https://sourceforge.net/projects/fb01editor/) | The editor manual helped clarify FM parameter ranges and the MIDI return connection needed to receive Yamaha dumps. |
| [FB01-CC2Sysex](https://github.com/MusicallyInspired/FB01-CC2Sysex) | An example of translating MIDI controller movements into Yamaha parameter changes. |
| [Midi2SAA](https://github.com/esc2dos/Midi2SAA-M2SPCT) · [SoftMPU](https://github.com/bjt42/softmpu) · [QB40 Sound Blaster examples](https://github.com/qb40/sound-blaster) | Examples of DOS MIDI input, interface compatibility and direct Sound Blaster programming. Studio uses the SB 2.0 DSP’s polling UART for external MIDI. |
| [MIDI Compozer](https://github.com/jhump/midi-compozer) | A period DOS sequencer to study for keyboard handling, timer callbacks and memory management. |
| [ZEN Instruments — Resurrecting “C Programming for MIDI”](https://zeninstruments.blogspot.com/2016/07/resurrecting-c-programming-for-midi.html) · [Bisqwit’s MIDI player example](https://bisqwit.iki.fi/jutut/kuvat/programming_examples/midiplay.html) | Further reading on DOS patch editors and MIDI playback supplied during development. |

[royedmund](https://github.com/royedmund) supplied the hardware setup, screen photographs, design feedback and real-machine test results. [OpenAI Codex](https://openai.com/codex/) assisted with code, documentation and emulator tests. The [source guide](docs/SOURCE.md) connects these ideas to the routines in this repository.

### Additional references for 1.4

[Roland SH-01 MIDI Implementation](https://static.roland.com/assets/media/pdf/SH-01_MI.pdf) · [Roland GM Parts instructions](https://support.roland.com/hc/en-us/articles/201973589-GAIA-SH-01-How-to-Turn-Off-the-GM-Parts) · [Build and test tools](fbstudio/v18/README.TXT)

MUSE FBST10 contributed TRIO routing to the 0.9 engine. Google AI Studio 1.2 informed the controller layout, event editor and overdub workflow. The 1.4 baseline adds optional DUO routing, an always-visible status strip and one-step undo.

Score editor design references supplied by Roy include [Sound On Sound](https://www.soundonsound.com/techniques/midi-score-editors), [Ableton Live](https://www.ableton.com/en/live-manual/12/editing-midi/) and [Mixcraft](https://acoustica.com/mixcraft-10-manual/midi-editors-score-editor).

The graphical roll uses the [VESA VBE Core Standard](https://www.ecsdump.net/wp-content/uploads/2020/12/vbe20.pdf) and a piano-roll design reference supplied by Roy.


RD-6 references · [Behringer RD-6 and Quick Start Guide](https://www.behringer.com/en/products/0704-AAI) · [Sweetwater setup guide](https://www.sweetwater.com/sweetcare/articles/behringer-rd-6-setup-guide/)
