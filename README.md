# Roland GAIA SH-01 Studio for MS-DOS

[Download GAIA200.ZIP](https://raw.githubusercontent.com/royedmund/MSDOS-MIDI-TOOLS-Roland-GAIA-SH-01/main/downloads/GAIA200.ZIP) · [Recording guide](GAIA200/README.TXT) · [SHA-256](downloads/SHA256SUMS.txt)

Studio 2.00 uses the GAIA as both keyboard and sound source. Play General MIDI files, record layers, edit notes and build loops using the GAIA's GM percussion kit. The Sound Blaster 2.0 provides MIDI input and output and an FM metronome.

![Studio with 16 MIDI channels and the recording controls](studio.png)

## Start on the DOS machine

1. Connect GAIA **MIDI OUT** to Sound Blaster **MIDI IN** and Sound Blaster **MIDI OUT** to GAIA **MIDI IN**. Monitor both audio outputs to hear the click alongside the synth.
2. Turn GAIA Soft Thru off. Start with Local Switch on and Studio Echo off. To hear the armed GM instrument as you play, turn Local Switch off and enable **H** Echo in Studio.
3. Extract the ZIP into a fresh directory on your DOS machine. It contains only ROWS.C, PATCH.H, PANEL.H, GO.BAT and README.TXT. Use Open Watcom with the 32-bit DOS libraries, DOS/4GW available and BLASTER set for your card.
4. In that directory type **GO** to build and start. Type **ROWS** on subsequent runs.

## SH-01 patch workbench

Stop transport with **S**. Open **F1** or **F10**. Match the device ID with **[** and **]** (default 17), then press **G** and wait for **Patch received**. This reads both pages over the two MIDI cables. Initial values are examples. If a read fails, the local copy stays intact.

### F1 · Envelope

![Amplifier envelope editor](envelope.png)

Choose tone **1**, **2** or **3**, then **A** for amplifier or **F** for filter. Drag attack, decay and release horizontally and sustain vertically. Alternatively use Tab and +/−. **Enter** sends the four values for that envelope. Time is shown in relative units.

### F10 · Arpeggiator

[Browse all 64 GAIA SH-01 arpeggios by bank and number](reference/ARPEGGIOS.md) for rhythms, note sequences and performance notes.

![SH-01 pattern and performance controls](arpeggio.png)

Set grid, duration, motif, octave range, accent, velocity and end step. **Tab** switches to the 16-lane, 32-step grid. Use arrows, **Space** to toggle and **+/−** to adjust. The left column selects the original note. The grid displays raw hardware values. Use the GAIA tempo control and play a chord with Local on.

**Enter** sends just the section on the button. Send each edited lane, the seven performance settings and the on/off switch separately. **Esc** returns to Studio. Edits remain in RAM until exit. MIDI song files do not store them. To keep a sound, use Write on the GAIA. Read again after changing patches. Hardware response still needs bench verification.

## Arpeggiator demos

[Download GAIAARP.ZIP](https://raw.githubusercontent.com/royedmund/MSDOS-MIDI-TOOLS-Roland-GAIA-SH-01/main/downloads/GAIAARP.ZIP) for six original studies and a continuous showcase. The archive contains MIDI files and a text guide only.

For a first listen, turn the GAIA arpeggiator off, choose a synth patch and use **F2 → L → PLAYALL.MID → Space**. The top folder uses channel 1. Use **CH15** instead if the synth receives on channel 15.

To try **F10**, use the matching **CHORDS** folder. Enable Remote Keyboard, turn Soft Thru and Studio Echo off, and set the tempo on the GAIA manually. The included guide lists tempos and suggested motifs. The files send no program changes or SysEx.

## First take

| Key | Action |
| --- | --- |
| F2 | Open Studio. Use L to browse for MIDI files or N to start a take. |
| Up or Down, then P | Arm a channel and choose a GM program. Keep the GAIA synth channel free for its own patch. |
| T | Audition the selected sound. |
| K | Toggle the Sound Blaster click. |
| R, then S | Record a layer and stop. Repeat on another row to overdub. |
| Space | Play or stop. |
| W | Save under a fresh DOS filename. Save before starting a new take. |
| F3, F4 | Open the GM rhythm grid or toggle its loop. Channel 10 is the drum kit. |
| F5 | Request GM System On. Confirm only if you are ready to reset part settings. |

The program picker shows GM names. The new editors operate independently on the temporary synth patch. The grid keeps the existing .R19 project format so saved key assignments still load.

## Source and checks

- [ROWS.C](GAIA200/ROWS.C) contains the DOS application. [PATCH.H](GAIA200/PATCH.H) handles temporary-patch SysEx and [PANEL.H](GAIA200/PANEL.H) draws the editors. [GO.BAT](GAIA200/GO.BAT) compiles and links it.
- [GAIA.INI](reference/GAIA.INI) and [SH01.INC](reference/SH01.INC) preserve SH-01 bank and program references. Channel 15 is an example. Studio does not load these files. The assembly fragment depends on external routines.
- [CHECK.C](tests/CHECK.C) exercises recording, key mapping, GM setup confirmation, undo and MIDI file handling and simulated SH-01 patch reads and sends. From the repository root on Linux, run the following in a temporary directory to keep the test MIDI file separate.

```sh
root="$PWD"
work=$(mktemp -d) && cd "$work" &&
gcc -x c "$root/tests/CHECK.C" -o check && ./check
```

## Tools and references

- [Roland SH-01 MIDI Implementation](https://cdn.roland.com/assets/media/pdf/SH-01_MI.pdf) for the address map and message format

- [Open Watcom](https://github.com/open-watcom/open-watcom-v2) for the 32-bit DOS build
- [DOSBox](https://www.dosbox.com/) for interface checks
- [Roland GAIA SH-01 support](https://www.roland.com/global/support/by_product/gaia_sh-01/) for manuals and MIDI implementation
- [GAIA Tool project page](https://www.grauw.nl/projects/gaia-tool/) and [source code](https://github.com/grauw/gaia-tool) for arpeggio editing, patch libraries and real-time synchronisation
- Other GAIA editor references include [rarecoil](https://github.com/rarecoil/gaia-tool) and [GAIAXXL](https://github.com/sunskiefer/GAIAXXL)
