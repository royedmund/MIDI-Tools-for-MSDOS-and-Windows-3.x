# Roland GAIA SH-01 Studio for MS-DOS

[Download GAIA199K.ZIP](https://raw.githubusercontent.com/royedmund/MSDOS-MIDI-TOOLS-Roland-GAIA-SH-01/main/downloads/GAIA199K.ZIP) · [Recording guide](GAIA199K/README.TXT) · [SHA-256](downloads/SHA256SUMS.txt)

Studio 1.99k uses the GAIA as both keyboard and sound source. Play General MIDI files, record layers, edit notes and build loops using the GAIA's GM percussion kit. The Sound Blaster 2.0 provides MIDI input and output and an FM metronome.

![Studio with 16 MIDI channels and the recording controls](studio.png)

## Start on the DOS machine

1. Connect GAIA **MIDI OUT** to Sound Blaster **MIDI IN** and Sound Blaster **MIDI OUT** to GAIA **MIDI IN**. Monitor both audio outputs to hear the click alongside the synth.
2. Turn GAIA Soft Thru off. Start with Local Switch on and Studio Echo off. To hear the armed GM instrument as you play, turn Local Switch off and enable **H** Echo in Studio.
3. Extract the ZIP into a fresh directory on your DOS machine. It contains only ROWS.C, GO.BAT and README.TXT. Use Open Watcom with the 32-bit DOS libraries, DOS/4GW available and BLASTER set for your card.
4. In that directory type **GO** to build and start. Type **ROWS** on subsequent runs.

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

The program picker shows GM names. Editing the GAIA's virtual analogue patches and effects is outside this build. The grid keeps the existing .R19 project format so saved key assignments still load.

## Source and checks

- [ROWS.C](GAIA199K/ROWS.C) contains the DOS application. [GO.BAT](GAIA199K/GO.BAT) compiles and links it.
- [GAIA.INI](reference/GAIA.INI) and [SH01.INC](reference/SH01.INC) preserve SH-01 bank and program references. Channel 15 is an example. Studio does not load these files. The assembly fragment depends on external routines.
- [CHECK.C](tests/CHECK.C) exercises recording, key mapping, GM setup confirmation, undo and MIDI file handling with simulated hardware. From the repository root on Linux, run the following in a temporary directory to keep the test MIDI file separate.

```sh
root="$PWD"
work=$(mktemp -d) && cd "$work" &&
gcc -x c "$root/tests/CHECK.C" -o check && ./check
```

## Tools and references

- [Open Watcom](https://github.com/open-watcom/open-watcom-v2) for the 32-bit DOS build
- [DOSBox](https://www.dosbox.com/) for interface checks
- [Roland GAIA SH-01 support](https://www.roland.com/global/support/by_product/gaia_sh-01/) for manuals and MIDI implementation
- GAIA editor design references from [grauw](https://github.com/grauw/gaia-tool), [rarecoil](https://github.com/rarecoil/gaia-tool) and [GAIAXXL](https://github.com/sunskiefer/GAIAXXL)
