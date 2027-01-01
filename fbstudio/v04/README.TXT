FB STUDIO 0.4    /    Yamaha FB-01    /    MS-DOS bench edition
================================================================
386 or better, VGA colour text, DOS 3.3+, 192 KiB free conventional
memory plus DOS overhead. Sound Blaster 2.0 DSP MIDI game-port adapter.
Extract this ZIP under C:\FBPLAYER with folders enabled. It adds FB04.
Keep the original build. Do not replace existing takes.
CD \FBPLAYER\FB04
STUDIO

L   /   LOAD MIDI
-----------------
Stop first, then press L or click Load. The browser starts in the
launch directory and remembers its location until you quit. If you
have an unsaved take, repeat L within three seconds to enter. Only
a successful import replaces the take. Esc cancels. Incoming live
MIDI is suspended until you return to the editor.

Up / Down             Move the highlight
PgUp / PgDn           Scroll by 16 entries
Home / End            First / last
Enter                 Open the highlighted folder or load a file
Backspace or ..       Parent folder
Backslash             Root of the browsed drive
A through Z           Select a drive root (only use installed drives)
F5                    Refresh the folder
Esc                   Return to Studio with the existing take

Mouse: click to select, click the selected row again to open, or
use Open. The drive letters and bottom controls are clickable.
Right goes up one folder. Middle cancels.

Try your saved TAKE02.MID from C:\FBPLAYER\FB02. From FB04 press
Backspace, open FB02, select TAKE02.MID, press Enter, then Space.
Watch the source name in the transport row. The bottom SAVE name
is the destination for W. Change SLOT to pick a free number.
Saving always uses the Studio launch directory, even after browsing
another drive. Existing files are never overwritten.

Folders are listed first, followed by .MID and .SMF files in DOS
8.3 order. Hidden and system entries are excluded. At most 1400
entries per directory, with a warning if the list is truncated.
File sizes are bytes. Dates use YYYY-MM-DD. The A-Z row is a drive
selector, not a list of detected disks.

Import limits: 65534 bytes, 64 tracks, 4096 playable channel events.
Standard MIDI files, type 0 or 1, PPQN division. Tempo changes and
running status are supported. Tracks merge in time order onto one
FB-01 note channel. Drum tracks also play on that channel. Program
changes and SysEx are skipped. Controllers, pitch bend and pressure
are retained. Format 2, SMPTE, RMID and Cakewalk WRK are unsupported.
W exports a flattened performance, not a copy of the original file.
If an import fails the browser remains open. Try another file or Esc.

V   /   READ-ONLY PARAMETER VIEW
--------------------------------
Connect SB OUT to Yamaha IN and Yamaha OUT to SB IN. Use the same
system channel as the module. From the stopped editor press V or
click View. The viewer reads the selected voice and then the current
configuration into separate buffers. It sends dump requests only.
An active transport, input test or pending editor read must finish
first. S stops the transport or input test.

1  Voice name, algorithm, feedback, LFO, transpose, voice functions,
   user code, output bits and the entire 64-byte voice as hex.
2  Four operators side by side. Detune, scaling and multiple are
   Yamaha codes. Total level indicates attenuation.
3  Current configuration and all eight instrument definitions.
   Bank, voice and MIDI channel are displayed starting at 1.
   KC = key reception. PM sources are None, Atch (aftertouch),
   Mod (modulation), Brth (breath) and Foot. Pan 64 is centre.

Use the numbered tabs, arrows or Tab to change pages. +/- reads
another part without changing the editor selection. G refreshes.
Wait for the two independent Received indicators. A dash means no
validated value. No valid reply means the dump was missing, malformed
or failed its checksum. Refresh after front-panel changes.
V, Esc, right click or Back returns to the unchanged editor, even
during a read. Middle click or P stops and exits the view.
The viewer does not copy data back to the editor. Use G on the
editor screen before editing. Normal MIDI thru stays active.

These are snapshots of parameters in the current configuration and
voice dumps, not continuous monitoring. System-only settings such as
memory protect are not in these dumps. System in the header is the
selected SysEx address. Reserved bytes are not named as parameters.
Reference: Yamaha FB-01 Owner's Manual, pp. 46-57.
https://www.opl3.com/wp-content/uploads/2018/11/FB01E.pdf

BENCH CHECKS
1. Exit Windows and other MIDI software. Keep the Genius COM2 driver.
   Use your actual BLASTER settings (previous bench A240 I5 D1 T3).
   With SB OUT to Yamaha IN, press L, choose TAKE01.MID,
   press Enter and then Space.
   TAKE01.MID contains four events, two separate middle C notes.
   Select SLOT 002 to save another copy with W.
2. Connect Axiom DIN OUT to SB MIDI IN. Press Z, then play one key.
   RX bytes counts every received byte including clock and sensing.
   Notes counts Note On with positive velocity on any channel.
   Both wrap after 65535. Last shows the most recent byte in hex.
   ! indicates a full input queue. Z clears counters and partial data.
   I starts input-only monitoring without forwarding. S returns to live.
   SBTEST now sends a channel 16 note then prints raw input in hex.
   Run only one MIDI program at a time.

   If RX stays at zero check the Axiom rear DIN OUT cable and routing.
   On the original Axiom 25 a MIDI plug icon means MIDI Out from USB.
   If shown, press Advanced then MIDI Out to remove it. See section 4.1
   of the Axiom Line User Guide. Do not toggle if already off.
   https://c3.zzounds.com/media/060801_Axiom_UG_EN01-20606b7f16e96880597bb2c1076ad0a1.pdf

3. Run STUDIO. Top line shows base in hex and driver button count.
   System 1, Part 1 and Note CH 16 match the FBKEYS bench. The first
   two address parameter edits. The last addresses notes. Match it to
   the instrument receive channel. The program does not assign parts,
   change the module configuration or load a patch at startup.
4. Save your module edits first. Enable SysEx. For G connect FB-01 OUT
   to SB IN. Keep SB OUT to FB-01 IN. Disable soft THRU loops. Press G
   and wait for the voice name and confirmation. If it times out check
   cables, system channel and part. Release keys before changing cables.
   For recording switch SB IN back to Axiom OUT. Keep SB OUT connected.
5. Try T, change one TL, then T again. Higher TL is quieter. Some
   operators modulate others. G refreshes the view from the module.
   LOCAL indicates estimated starting values. ALWAYS read with G first
   for accurate edits. An edit writes the whole packed parameter byte,
   including companion bits from the local image. Changing target or
   selecting a sound externally requires another G. No permanent store
   command is sent. X exports a successfully read voice with edits as
   TONE01.SYX to TONE99.SYX. Export does not verify hardware acceptance.
   Import and bank management are outside this version.

CONTROLS
Left click a value or plus to increase. Left click minus or right click
the value to decrease. Middle stops and silences. If the driver reports
only two buttons use Stop. Tab or Down selects next, Up previous, left
and right arrows or - and + adjust. Click action labels or use keys.
TL = total level attenuation. MULT = frequency multiple code. ATK,
D1R, D2R, SL, REL are attack, two decay rates, sustain level and release.
AM and PM = amplitude and pitch modulation. Wave is the raw code 0-3.
The MIDI IN display is the last channel message in hex, padded with 00.

R starts a new take. Play, S stops, Space plays. P silences the target
and stops. Esc stops active transport or exits from idle. Ctrl+C exits
without saving. Repeat R, L or Esc within three seconds to discard an
unsaved take when prompted. S cancels the prompt. W writes TAKE01.MID
through TAKE99.MID. Pick a free SLOT. Existing files are never replaced.
L opens the file browser. SLOT selects the output number for
both MIDI and voice files. Studio saves one track in standard MIDI
format 0 at 500 PPQN, default 120 bpm, with trailing pedal and notes off.
You can open the exported MIDI in a sequencer. There is no note grid
or overdub yet.

All input channels merge to Note CH. Use one zone. Notes, poly and
channel pressure, CC and bend are monitored live and captured. Program
changes are displayed but filtered. SysEx edits are separate from the
take. Playback remaps to the selected channel. Stop releases pedal,
tracked keys, all notes and centres bend. Capacity 4096 channel events.
The recorder times from R and ends playback 100 ms after the last event.
Release notes before S. Dense streams can lose bytes on polling hardware.
Avoid competing software and MIDI loops. No external clock sync.

IMPLEMENTATION / BUILD
SB.INC adapts the FBKEYS DSP path. Reset +06, data +0A, busy +0C,
ready +0E. Version E1 then polling UART 34h. The foreground and PIT poll into a 255-byte queue. Every byte waits for DSP
readiness. DSP reset on exit. STUDIO.ASM uses PIT0 divisor 1193 and
chains INT 08 on fractional overflow. Exit restores standard DOS PIT
mode 3 and original vectors. Start with a standard DOS timer setup.
FB01.INC handles parameter changes and validates a 139-byte voice
packet before copying. TAKE.INC handles channel traffic. DISK.INC
encodes takes. BROWSER.INC enumerates directories with FindFirst /
FindNext and a private DTA. SMF.INC stages the imported events in
a separate segment before committing them. UI.INC and PANEL.* handle
the screen and mouse.
Reference: Yamaha FB-01 Owner's Manual, MIDI Data Format, pp. 47-57.
Design reference: https://github.com/royedmund/picoMIDI
Host build from source directory (NASM 2.16; generated panel included):
  python LAYOUT.PY
  python VIEW.PY
  nasm -f bin STUDIO.ASM -o STUDIO.COM
  nasm -f bin SBTEST.ASM -o SBTEST.COM
  python TEST.PY
Tests require Python 3 and Unicorn 2 on the build host only. They use
synthetic DSP, timer, mouse and DOS file events. DOSBox SB2 used for UI
smoke test. Real SB 2.0, Genius and Yamaha bench verification pending.
