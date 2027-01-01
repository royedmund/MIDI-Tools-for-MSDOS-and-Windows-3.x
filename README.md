# Cakewalk for MS-DOS and Windows 3.1x

A working MIDI setup for an M-Audio Axiom 25, Creative Sound Blaster 2.0, Roland Sound Canvas SC-55 and Yamaha FB-01. The bench PC is a Pentium 100 MHz with 16 MB RAM, MS-DOS 6.22 and Windows 3.11.

**[Download FB01KIT.ZIP](https://raw.githubusercontent.com/royedmund/Cakewalk-for-MSDOS-Windows-3.1x/main/downloads/FB01KIT.ZIP)** · [Two-module test and SysEx details](docs/PAIR.TXT) · [Source files](src)

## FB Studio 0.5 for DOS

[Download FBST05.ZIP](downloads/FBST05.ZIP) · [Studio source](fbstudio/v05) · [Setup and controls](fbstudio/v05/README.TXT) · [Read the source step by step](docs/SOURCE.md)

Extract with folders enabled under `C:\FBPLAYER`. Start `STUDIO` from `C:\FBPLAYER\FB05`. **L** browses MIDI files, **Space** plays, **R** records, **S** stops and **W** saves to a free slot in the launch directory. **V** opens the read-only Yamaha viewer. Press **V** again to return.

**M** opens the 16-channel monitor during playback. Press **M** again to return. **8** switches between MIDI channels and the eight FB-01 parts from the latest **V** configuration read. The GM labels describe program messages. Yamaha names reflect the last snapshot.

Standard MIDI files now keep their channels and program changes. For a Yamaha listening only on channel 16, select **NOTE CH 016** and use **F** while stopped to switch to single-channel playback. Imports support SMF 0 and 1 with PPQN timing, up to 64 tracks, 65,534 bytes and 16,384 events. Allow 448 KiB of conventional memory. Live recording still holds 4,096 events.

The 0.5 tests cover emulated DSP output and DOSBox display. Physical hardware testing remains open. [Previous Studio 0.4](downloads/FBST04.ZIP) remains available.

## Standalone FB Keys

[Download FBKEYS14.ZIP](downloads/FBKEYS14.ZIP) · [DOS 1.4 source](fbkeys/v14) · [Keyboard and controller setup](fbkeys/v14/README.TXT)

Version 1.4 shows the raw MIDI byte count and checks up to 32 incoming bytes per pass. Use the counter to distinguish a silent input from a controller mapping issue.

## Previous FB Keys releases

**[Download FB Keys 1.3 for DOS](https://raw.githubusercontent.com/royedmund/Cakewalk-for-MSDOS-Windows-3.1x/main/downloads/FBKEYS13.ZIP)** · [Quick start](fbkeys/v13/README.TXT)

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
