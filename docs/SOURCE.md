# Reading the MIDI source

Start with the action you can see or hear. The names in backticks are labels you can find with a text editor. You can read the files on a modern PC even if the music computer only runs DOS.

| What you want to follow | Open this file | Start here |
| --- | --- | --- |
| Play a key through FB Keys | [FBKEYS.ASM](../fbkeys/v14/FBKEYS.ASM) | `main`, `parse`, `.forward` |
| Learn a knob or pad | [CONTROL.INC](../fbkeys/v14/CONTROL.INC) | `arm`, `controls`, `.match` |
| Understand the six calibration samples | [MONITOR.INC](../fbkeys/v14/MONITOR.INC) | `capture`, `advance`, `accept` |
| Save a controller assignment | [CONFIG.INC](../fbkeys/v14/CONFIG.INC) | `saveini` and `loadini` |
| See how Windows receives MIDI | [FBWIN.C](../fbkeys/v10/WIN31/FBWIN.C) | `MainDlg`, `MM_MIM_DATA`, `route` |
| Follow the Studio timer and keyboard | [STUDIO.ASM](../fbstudio/v09/STUDIO.ASM) | `timer`, `main`, `action`, `cleanup` |
| Record and replay a note | [TAKE.INC](../fbstudio/v09/TAKE.INC) | `parse`, `emit`, `transport` |
| Choose and import a file | [BROWSER.INC](../fbstudio/v09/BROWSER.INC) and [SMF.INC](../fbstudio/v09/SMF.INC) | `bscan`, `benter`, `importmid`, `mcommit` |
| Follow a channel or Yamaha part | [MONITOR.INC](../fbstudio/v09/MONITOR.INC) | `observe`, `mrows`, `releaseall` |
| Choose modules and edit routes | [ROUTE.INC](../fbstudio/v09/ROUTE.INC) and [CONFIG.INC](../fbstudio/v09/CONFIG.INC) | `autoplan`, `cadjust`, `dualstart`, `dualemit`, `dualend` |
| Display the piano roll | [ROLL.INC](../fbstudio/v09/ROLL.INC) | `rpair`, `rtime`, `rnotes`, `rtick` |
| Save a performance | [DISK.INC](../fbstudio/v09/DISK.INC) | `namefile`, `save` |
| Read or edit a voice | [FB01.INC](../fbstudio/v09/FB01.INC) | `getvoice`, `dump`, `edit`, `export` |
| Inspect settings without changing the editor | [VIEW.INC](../fbstudio/v09/VIEW.INC) | `openview`, `vdump`, `vclose` |
| Rebuild the Cakewalk kit | [Project files](../src/README.md) and [build.py](../build.py) | `project` checks each WRK before `build` packages it |

## Follow one note from the Axiom

Suppose the monitor shows **92 3C 64**. These are hexadecimal bytes. The 9 means Note On. The 2 means channel 3 because MIDI starts counting at zero. The remaining bytes mean note 60 and velocity 100.

1. [SB.INC](../fbstudio/v09/SB.INC) reads one byte when the Sound Blaster reports data available. [INPUT.INC](../fbstudio/v09/INPUT.INC) holds it until the main loop can process it.
2. In [TAKE.INC](../fbstudio/v09/TAKE.INC), `parse` remembers the command and collects the data bytes. This also handles running status, where the keyboard sends another pair without repeating 92.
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
| Studio labels and mouse targets | [LAYOUT.PY](../fbstudio/v09/LAYOUT.PY) and [UI.INC](../fbstudio/v09/UI.INC) | Regenerate PANEL.BIN and PANEL.INC. Check the keyboard and mouse reach the same command. |
| Function keys | [FKEYS.INC](../fbstudio/v09/FKEYS.INC), [LAYOUT.PY](../fbstudio/v09/LAYOUT.PY) and [OVERLAY.PY](../fbstudio/v09/OVERLAY.PY) | Rebuild FKEYS.BIN and FKEYS.PDF. Check the clickable guide and printed order agree. |
| Viewer pages | [VIEW.PY](../fbstudio/v09/VIEW.PY) and [VIEW.INC](../fbstudio/v09/VIEW.INC) | Regenerate MAPS.INC and PAGE0.BIN through PAGE2.BIN. Check that missing replies show dashes. |
| FB Keys saved assignments | The working FBKEYS.INI created by W | Keep three digits per value. DEFAULT.INI is embedded at build time and [LAYOUT.INC](../fbkeys/v14/LAYOUT.INC) depends on byte offsets. |
| Win16 buttons | [FBWIN.RC](../fbkeys/v10/WIN31/FBWIN.RC) and [FBWIN.C](../fbkeys/v10/WIN31/FBWIN.C) | Match each numeric ID to its WM_COMMAND handler. The Windows build uses the multimedia driver. |

Run each edition's build and test commands from its own folder. Python and Unicorn are host tools. Copy the compiled programs and any wanted MIDI files to the DOS machine. Keep personal recordings and INI backups outside a clean build directory. MAKEDEMO.PY writes TAKE01.MID, so run it only in a scratch directory.

[FB Studio build and controls](../fbstudio/v09/README.TXT) · [FB Keys setup](../fbkeys/v14/README.TXT) · [Cakewalk conversion](BUILD.md)

## How Studio 0.9 loads a large song

1. The first 64 KiB contains the program and stack. The next two segments hold file bytes and the folder list. Two 128 KiB banks follow. The startup check verifies DOS has allocated the full 448 KiB.
2. In SMF.INC, each track keeps a cursor and running status. The importer selects the earliest next tick and carries fractional time across tempo changes. When the staging offset wraps at event 8,192, ES advances by 1000h paragraphs.
3. Only a complete import swaps the two bank addresses. A malformed file cannot overwrite the active performance. In TAKE.INC, `getevent` reads one record from either half of the active bank.
4. Playback preserves channel messages in FILE CH mode. NOTE CH suppresses bank and program changes and rewrites the channel at playback time. The source records stay intact.
5. Follow `emit` into `observe` to see the stream after routing. During DUO playback the eight-part screen uses the plan sent to the Yamaha. Outside DUO it uses the last valid V snapshot.

## How Studio shares one MIDI cable

The SC-55 THRU port passes the same messages to the Yamaha. Studio keeps one owner for each output channel to avoid doubled notes. In [ROUTE.INC](../fbstudio/v09/ROUTE.INC), each row of `matches` is a sequence of four-byte choices. For example, `17,7,1,1` maps GM drawbar organ (17 on screen, 16 on the wire) to bank 7 voice 1, JOrgan1, with first priority. To change a preference, check the [GM names](../fbstudio/v09/GM.INC) and [Yamaha ROM list](../fbstudio/v09/ROM.INC), edit the tuple and rebuild.

- **autoplan** counts simultaneous keys and allocates whole parts, in priority order. **reindex** calculates the remaining notes and reverse lookup from output channel to source.
- **dualstart** releases the old allocations before assigning Yamaha parts. It sets Roland part 10 to rhythm map 1 and disables Roland reception for Yamaha channels. The [SC-55 manual, pages 79–80](https://cdn.roland.com/assets/media/pdf/SC-55_OM.pdf#page=79) explains why part 10 uses address block zero. The [FB-01 manual, pages 47–52](https://www.opl3.com/wp-content/uploads/2018/11/FB01E.pdf) covers Yamaha instrument addresses and data.
- **dualemit** suppresses bank select and program changes only on Yamaha routes. All channel messages use the selected output, including note releases. The take itself stays unchanged.
- **releaseall** silences the routed outputs before **dualend** applies the documented channel 16 bench setup. No preset is stored in either module.
- **CONFIG.INC** keeps a copy for Esc. Each 52-byte preset starts with `DUO1`, followed by three 16-byte arrays for allocations, zero-based output channels and zero-based ROM indexes. **cload** checks all fields and the total allocation before accepting the preset.

## How K draws the piano roll

[LANES.INC](../fbstudio/v09/LANES.INC) places each input channel on a fixed row. During playback, `lprograms` uses the routed output to read the program tracked by `observe`. When stopped, it starts with the first known program and follows changes up to the page start. `lname` looks up the Yamaha ROM voice, GM program or drum kit. `lcolour` gives names and bars the same colour.

The instrument view reserves 28 columns for labels and 50 for time. Pressing I changes to 70 time columns and 19 pitch rows. The same release index supports both layouts.

[ROLL.INC](../fbstudio/v09/ROLL.INC) uses the lower 32 KiB of the directory segment for 16,384 release indexes. The browser occupies the upper half. A successful import builds the index, and recording adds entries as messages arrive. Cancelling a load preserves the old index.

- `rpair` matches events by source channel and key. The release index is one-based so zero can mean a key still held. A second attack on that key ends the previous bar.
- `rnotes` clips bars to 70 time cells and 19 pitch rows. It remembers the earliest overlapping event before filtering, so a carried note remains available when the user changes channels.
- `rtime` uses the transport clock. Between page and program changes, playback repaints only the old and new cursor columns. The roll reads the event banks directly to leave the transport's current event untouched.
- `TEST.PY` checks screen transitions, live recording, mouse entry and exit, a bar that spans two pages and a release exactly on the page boundary.

## How the keyboard guide works

The main loop polls the keyboard without waiting for a key. In FKEYS.INC, `fread` checks BIOS data byte 0040:0096 bit 4. Enhanced keyboards use INT 16h functions 11h and 10h to retain F11 and F12. Other keyboards keep functions 01h and 00h. The letter shortcuts remain available.

The mouse and keyboard share `fdispatch`. The guide pauses only screen refresh. Closing it rebuilds the calling screen from current data. The browser and Configuration intercept their own keys so that refreshing a directory cannot start playback and a preset save cannot write a MIDI take.
