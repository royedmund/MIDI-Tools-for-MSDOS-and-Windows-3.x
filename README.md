# MIDI Tools for MS-DOS and Windows 3.x

A working MIDI setup for an M-Audio Axiom 25, Creative Sound Blaster 2.0, Roland Sound Canvas SC-55 and Yamaha FB-01. The bench PC is a Pentium 100 MHz with 16 MB RAM, MS-DOS 6.22 and Windows 3.11.

**[Download FB01KIT.ZIP](https://raw.githubusercontent.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/main/downloads/FB01KIT.ZIP)** · [Two-module test and SysEx details](docs/PAIR.TXT) · [Source files](src)

## FB Studio 1.3 for DOS · Bench review

[FBST13.ZIP](downloads/FBST13.ZIP) · [NASM source](fbstudio/v13) · [Setup and controls](fbstudio/v13/README.TXT) · [Keyboard overlay](fbstudio/v13/FKEYS.PDF)

Extract into `C:\FBPLAYER` with folders enabled, then run `STUDIO` from `C:\FBPLAYER\FB13`. This real-mode build requires a 386 or later and 448 KiB of conventional memory plus DOS overhead. Keep FB09 installed for comparison. Run `BUILD.BAT` with DOS NASM to rebuild both binaries.

![FB Studio 1.3 editor and transport](docs/MAIN13.png)

**L** opens the drive and folder browser. **C** checks TRIO assignments before playback. The FB-01 gets priority for organs and electric pianos within eight notes. The SC-55 covers drums on channel 10 and remaining parts. One source uses the GAIA on channel 15. **K** shows the instrument roll and **M** shows channel activity.

**A** opens [Axiom settings](docs/AXIOM13.png) for pad separation, playing along, optional remote transport and loop. **E** opens the [event editor](docs/EDIT13.png). **O** starts overdub and **S** merges up to 4,096 combined events. **W** creates a fresh numbered MIDI file. The [GAIA controller](docs/GAIA13.png) opens with **4** or **V** then **4**. The Axiom remains the sole keyboard.

Save module edits before testing. TRIO changes temporary settings and stops at the documented bench configuration. Use SC-55 ID 17, Yamaha system 1 and live channel 16, GAIA channel 15 with GM Parts off. GAIA preview sends mute SC-55 part 15. No automatic GM2 suppression is sent to the GAIA. Read the setup notes before using FILE CH.

The supplied MUSE FBST10 builds on 0.9 and contributes TRIO routing. Google AI Studio 1.2 inspired the new controls and event editing. The DOS NASM rebuild matched the host binaries. Nine simulated scenarios and the timing checks passed. Hardware verification is pending.

## FB Studio 0.9 for DOS

[Download FBST09.ZIP](downloads/FBST09.ZIP) · [Studio source](fbstudio/v09) · [Setup and controls](fbstudio/v09/README.TXT) · [Read the source step by step](docs/SOURCE.md)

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

**F** cycles through DUO, FILE CH for original MIDI channels and NOTE CH for a single voice. Live playing and recording still use NOTE CH. Imports support SMF 0 and 1 with PPQN timing, up to 64 tracks, 65,534 bytes and 16,384 events. Allow 448 KiB of conventional memory. Live recording holds 4,096 events.

The DOSBox screen and emulated MIDI output have been checked. Physical two-module testing remains open. [Previous Studio 0.8](downloads/FBST08.ZIP), [Studio 0.7](downloads/FBST07.ZIP), [Studio 0.6](downloads/FBST06.ZIP), [Studio 0.5](downloads/FBST05.ZIP) and [Studio 0.4](downloads/FBST04.ZIP) remain available.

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
- **Creative Sound Blaster** — The [Sound Blaster programming manual](https://www.scs.stanford.edu/05au-cs240c/lab/hardware/SoundBlaster.pdf) documents the DSP ports and commands used by [Studio’s MIDI driver](fbstudio/v09/SB.INC).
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

### Additional references for 1.3

[Roland SH-01 MIDI Implementation](https://static.roland.com/assets/media/pdf/SH-01_MI.pdf) · [Roland GM Parts instructions](https://support.roland.com/hc/en-us/articles/201973589-GAIA-SH-01-How-to-Turn-Off-the-GM-Parts) · [Build and test tools](fbstudio/v13/README.TXT)
