# Reading the MIDI source

Start with the action you can see or hear. The names in backticks are labels you can find with a text editor. You can read the files on a modern PC even if the music computer only runs DOS.

| What you want to follow | Open this file | Start here |
| --- | --- | --- |
| Play a key through FB Keys | [FBKEYS.ASM](../fbkeys/v14/FBKEYS.ASM) | `main`, `parse`, `.forward` |
| Learn a knob or pad | [CONTROL.INC](../fbkeys/v14/CONTROL.INC) | `arm`, `controls`, `.match` |
| Understand the six calibration samples | [MONITOR.INC](../fbkeys/v14/MONITOR.INC) | `capture`, `advance`, `accept` |
| Save a controller assignment | [CONFIG.INC](../fbkeys/v14/CONFIG.INC) | `saveini` and `loadini` |
| See how Windows receives MIDI | [FBWIN.C](../fbkeys/v10/WIN31/FBWIN.C) | `MainDlg`, `MM_MIM_DATA`, `route` |
| Follow the Studio timer and keyboard | [STUDIO.ASM](../fbstudio/v05/STUDIO.ASM) | `timer`, `main`, `action`, `cleanup` |
| Record and replay a note | [TAKE.INC](../fbstudio/v05/TAKE.INC) | `parse`, `emit`, `transport` |
| Choose and import a file | [BROWSER.INC](../fbstudio/v05/BROWSER.INC) and [SMF.INC](../fbstudio/v05/SMF.INC) | `bscan`, `benter`, `importmid`, `mcommit` |
| Follow a channel or Yamaha part | [MONITOR.INC](../fbstudio/v05/MONITOR.INC) | `observe`, `mrows`, `releaseall` |
| Save a performance | [DISK.INC](../fbstudio/v05/DISK.INC) | `namefile`, `save` |
| Read or edit a voice | [FB01.INC](../fbstudio/v05/FB01.INC) | `getvoice`, `dump`, `edit`, `export` |
| Inspect settings without changing the editor | [VIEW.INC](../fbstudio/v05/VIEW.INC) | `openview`, `vdump`, `vclose` |
| Rebuild the Cakewalk kit | [Project files](../src/README.md) and [build.py](../build.py) | `project` checks each WRK before `build` packages it |

## Follow one note from the Axiom

Suppose the monitor shows **92 3C 64**. These are hexadecimal bytes. The 9 means Note On. The 2 means channel 3 because MIDI starts counting at zero. The remaining bytes mean note 60 and velocity 100.

1. [SB.INC](../fbstudio/v05/SB.INC) reads one byte when the Sound Blaster reports data available. [INPUT.INC](../fbstudio/v05/INPUT.INC) holds it until the main loop can process it.
2. In [TAKE.INC](../fbstudio/v05/TAKE.INC), `parse` remembers the command and collects the data bytes. This also handles running status, where the keyboard sends another pair without repeating 92.
3. The input display keeps the original channel. With Note CH set to 16, the Yamaha receives **9F 3C 64**. The low nibble F is decimal 15, the wire value for channel 16.
4. In record mode the same message occupies eight bytes in memory. Four bytes hold elapsed milliseconds, then three hold the MIDI message. One padding byte lets exactly 8,192 records fit each 64 KiB segment. When you press W, Studio converts elapsed times into delays between events.
5. A matching **92 3C 00** releases the note. P also releases sustain, sends explicit releases for held pitches and centres the pitch wheel.

If T sounds but the keyboard is silent, watch **RX bytes** first. A stationary counter points to the input path. A rising counter with no notes can mean clock or controller traffic. If Notes rises, check that input-only mode is off and the module listens on Note CH.

## Reading the assembly

- `AL` and `AH` are the low and high halves of AX. `[channel]` means the contents of a memory location. The label `channel` alone gives its address.
- A label starting with a dot belongs to the preceding non-local label. Search for the enclosing routine as well as the local name.
- `jc` branches when the carry flag is set. For example, Studio's `receive` sets carry when there is no byte. In FB Keys, `controls` sets carry when a mapping has already handled a message.
- An `.INC` file is assembled wherever NASM sees its `%include`. A COM program begins at offset 100h. The earlier bytes belong to DOS.

## Which files should I edit?

| Change | Edit | Check afterwards |
| --- | --- | --- |
| Studio labels and mouse targets | [LAYOUT.PY](../fbstudio/v05/LAYOUT.PY) and [UI.INC](../fbstudio/v05/UI.INC) | Regenerate PANEL.BIN and PANEL.INC. Check the keyboard and mouse reach the same command. |
| Viewer pages | [VIEW.PY](../fbstudio/v05/VIEW.PY) and [VIEW.INC](../fbstudio/v05/VIEW.INC) | Regenerate MAPS.INC and PAGE0.BIN through PAGE2.BIN. Check that missing replies show dashes. |
| FB Keys saved assignments | The working FBKEYS.INI created by W | Keep three digits per value. DEFAULT.INI is embedded at build time and [LAYOUT.INC](../fbkeys/v14/LAYOUT.INC) depends on byte offsets. |
| Win16 buttons | [FBWIN.RC](../fbkeys/v10/WIN31/FBWIN.RC) and [FBWIN.C](../fbkeys/v10/WIN31/FBWIN.C) | Match each numeric ID to its WM_COMMAND handler. The Windows build uses the multimedia driver. |

Run each edition's build and test commands from its own folder. Python and Unicorn are host tools. Copy the compiled programs and any wanted MIDI files to the DOS machine. Keep personal recordings and INI backups outside a clean build directory. MAKEDEMO.PY writes TAKE01.MID, so run it only in a scratch directory.

[FB Studio build and controls](../fbstudio/v05/README.TXT) · [FB Keys setup](../fbkeys/v14/README.TXT) · [Cakewalk conversion](BUILD.md)

## How Studio 0.5 loads a large song

1. The first 64 KiB contains the program and stack. The next two segments hold file bytes and the folder list. Two 128 KiB banks follow. The startup check verifies DOS has allocated the full 448 KiB.
2. In SMF.INC, each track keeps a cursor and running status. The importer selects the earliest next tick and carries fractional time across tempo changes. When the staging offset wraps at event 8,192, ES advances by 1000h paragraphs.
3. Only a complete import swaps the two bank addresses. A malformed file cannot overwrite the active performance. In TAKE.INC, `getevent` reads one record from either half of the active bank.
4. Playback preserves channel messages in FILE CH mode. NOTE CH suppresses bank and program changes and rewrites the channel at playback time. The source records stay intact.
5. Follow `emit` into `observe` to see the stream after routing. The monitor matches outgoing channels to the latest configuration returned by V. It cannot hear audio or query the synth during playback.
