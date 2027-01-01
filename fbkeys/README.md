# FB Keys

Standalone keyboard routing for the Yamaha FB-01. Exit Windows before running the DOS player. Only one program should own the Sound Blaster at a time.

| Edition | Contents and evidence |
| --- | --- |
| [DOS 1.4](v14/README.TXT) | Raw byte counter and input polling in batches of up to 32. Emulator tests passed. Physical confirmation pending. |
| [DOS 1.3](v13/README.TXT) | Channel message monitor, guided encoder test, absolute and three relative modes, individual step sizes. DOSBox verified the 1.2 settings upgrade and backup. Hardware confirmation pending. |
| [DOS 1.2](v12/README.TXT) | 240 factory voices, eight knobs, eight favourite pads and INI settings. DOSBox save and reload tested. Emulated MIDI tests passed. |
| [DOS 1.0 and Windows source](v10/README.TXT) | The original DOS screen on a Pentium 100 showed channel 3, learned CC26 and 321 sent events. The counter records sends, not acknowledgements from the Yamaha. The Windows edition has build scripts for Visual C++ 1.52c and Borland C++ 3.1. No Win16 binary has been linked or tested. |

The FBKEYS11 archive contains DOS 1.0 plus the Windows build options. Use separate folders for each version. From an edition directory, run NASM and Python as shown in its README. Preserve DEFAULT.INI byte for byte because NASM embeds it and uses fixed offsets.

## Research notes

The Sound Blaster DSP uses 34h for polled bidirectional MIDI. [Midi2SAA](https://github.com/esc2dos/Midi2SAA-M2SPCT) uses interrupt input and onboard synthesis. Our route goes to external DIN. Keep system channel 1 and instrument 1 on channel 16.

The [Bitwig Axiom 25 script](https://github.com/phaethon/bitwig-axiom/blob/5fe28ba34b214394235b98a35ca868b3cb1cca31/axiom25.control.js) uses relative values around 64 on CC40-47. Actual assignments vary by preset. Learn the controller in use. The FB01 Sound Editor 2.1 manual by Frederic Meslin suggests parameter ranges and a separate return path for bank dumps. For single-voice readback and FM operator editing see [FB Studio](../fbstudio/v04/README.TXT). The [source guide](../docs/SOURCE.md) explains both programs.
