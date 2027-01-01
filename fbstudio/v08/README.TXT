FB STUDIO 0.8    /    Yamaha FB-01 + Roland SC-55    /    MS-DOS bench edition
================================================================
386 or better, VGA colour text, DOS 3.3+, 448 KiB free conventional
memory plus DOS overhead. Sound Blaster 2.0 DSP MIDI game-port adapter.
Extract this ZIP under C:\FBPLAYER with folders enabled. It adds FB08.
Keep the original build. Do not replace existing takes.
CD \FBPLAYER\FB08
STUDIO

F1   /   FUNCTION KEYS
-----------------------
Press F1 or ? to see the guide. You can also click the Key guide
button. Choose a key with the left mouse button. F1, Esc or right
click returns to your screen. Playback and recording keep running.

F1   Guide       F2   Load MIDI   F3   Save MIDI   F4   Configure
F5   Play        F6   Stop        F7   Record      F8   Test note
F9   Channels    F10  Piano roll  F11  FB-01 view  F12  Panic

The original shortcuts still work. Use V and P for F11 and F12 on an
older keyboard. Stop before recording, loading, saving, configuring,
auditioning or opening the FB-01 viewer. F6 and F12 both stop the
transport and release notes. The file browser keeps F5 for refresh.
In Configuration F2 recalls a DUO preset and F3 saves a preset.
Use Enter to apply the draft. Esc cancels. Close these screens before
using other shortcuts. The FB-01 viewer accepts F11 to close.

Print FKEYS.PDF on A4 landscape at actual size. Check the 50 mm line.
Cut out the colour or black-and-white groups of four. Each key has
19.05 mm spacing. For another pitch, run python OVERLAY.PY 19.0 on
a modern host with ReportLab, replacing 19.0 with your spacing in mm.

K   /   PIANO ROLL
------------------
Load a file with L, or start recording with R. Press K or click Piano
roll from the editor or M monitor. K, Esc or right click returns to
the same screen. Playback or recording continues across screen changes.

The keyboard at left shows 19 pitches, high notes at the top. C4 is
MIDI note 60. The ruler shows minutes, seconds and tenths. A red
playhead follows the transport. Each bar runs from key attack to
release. Retriggering the same key on the same channel ends its old
bar. Pedal sustain and the sound's release tail are outside the bar.
The display is read-only. It never edits the notes or MIDI timing.

DUO colours are cyan for FB-01, green for SC-55 and yellow for drums.
FILE CH uses cyan plus yellow drums. NOTE CH uses one cyan lane colour.
Overlapping bars on one pitch can hide one another. Tab isolates one
source and shows its output channel and assigned ROM or first GM name.
Tab cycles through channels with notes, then returns to ALL.

Up / Down       Shift the pitch window one semitone.
Left / Right    Browse time pages while stopped. Home returns to start.
+ / -           Zoom in or out (50, 100 or 200 milliseconds per cell).
Space           Play from the beginning or stop the active transport.
S / P           Stop or panic. Middle click also stops.
Mouse           Click the bottom strip for the labelled actions.

Each time page spans 3.5, 7 or 14 seconds. The next page appears
automatically during play or recording. Paging never seeks playback.
If a page is empty, check for a silent lead-in, scroll the pitch window
or use Tab to centre on one source channel.

C   /   MIDI CONFIGURATION AND DUO PLAYBACK
-------------------------------------------
Before playing, preserve unsaved synth edits. DUO changes temporary
settings on both units. The program cannot recover your previous setup.
No patch memory store, factory reset or configuration save is sent.

SB MIDI OUT -> SC-55 MIDI IN -> SC-55 MIDI THRU -> FB-01 MIDI IN
Connect both audio outputs to your mixer. Enable SysEx on both units.
Use SC-55 device ID 17, a standard GS part layout, FB-01 System Channel
matching SYSTEM (default 1), key receive ALL and normal tuning.
For two-module playback you can leave the Axiom on SB MIDI IN.

1. L opens the browser. Load a Standard MIDI File with Enter.
2. Press C while stopped to see the assignments. Enter or C applies
   them and selects DUO. Esc or middle click cancels the draft.
3. Press M then Space. Allow several seconds for the setup messages.
   FM and SC indicate the output device. Press 8 to see Yamaha parts.
   These are the settings Studio sent. No hardware reply is required.
4. S stops. Studio sets SC parts 1-15 to their numbered channels,
   part 10 to rhythm map 1 and part 16 receive OFF. Yamaha instrument
   1 gets eight notes on channel 16 with bank 4 voice 21 EPiano1.
   The other seven Yamaha instruments have zero notes. This is the
   project's bench setup. Other controller values and edits can remain.
   Reconnect Yamaha OUT to SB IN and use G before editing a voice.

F cycles DUO, FILE CH and NOTE CH while stopped. DUO is the default
for ordinary MIDI imports. FILE CH sends the file without module setup.
For SC alone, restore part 16 manually if needed. NOTE CH is the old
single-voice option. Live playing and recording still use NOTE CH.
The configuration screen applies to DUO playback only.

How Studio chooses the voices
-----------------------------
IN and OUT are one-based MIDI channels. PEAK counts simultaneous held
notes by source channel. Sustain and release tails can need more notes.
Studio uses the GM program and the peak to reserve whole parts within
eight FM notes. Organs come first, followed by electric pianos, other
keyboards, tuned mallets and synths, then bass. Ties favour lower input
channels. A part that does not fit goes to the SC-55. Channel 10 stays
on Roland drums. A missing program, nonzero bank, changing sound or
unmatched program also goes to Roland. These are musical preferences,
not exact equivalents. See the matches table in ROUTE.INC.

Up/down selects the source. Left/right or Tab selects a column.
Use + or - to adjust, or click a field with left/right mouse buttons.
MODULE   Choose SC-55 or FB-01. Free a note elsewhere if all eight
         are in use. Manual selection can allocate fewer than PEAK.
OUT      Swap with another output. Channel 10 remains reserved.
BANK     Pick a Yamaha ROM bank 3 to 7.
VOICE    Step through all 240 ROM sounds. Roland follows file programs.
PART     Studio assigns these automatically in source-channel order.
NOTES    Reserve 1 to 8 Yamaha notes. Reduce another part to free notes.
A        Recalculate all defaults for this take.

W in this screen creates DUO01.CFG through DUO99.CFG in the launch
folder, using the editor SLOT. Choose a free SLOT before opening C.
L in this screen recalls that preset into the draft. Press Enter to
apply. Loading a new MIDI file recalculates the defaults. Presets can
be shared between songs, so check the source channels after recall.
Esc cancels edits but does not delete a saved file. W on the main
screen still saves MIDI with the source channels and no setup packets.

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

Try your saved TAKE02.MID from C:\FBPLAYER\FB02. From FB08 press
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

Import limits: 65534 bytes, 64 tracks, 16384 playable channel events.
Standard MIDI files, type 0 or 1, PPQN division. Tempo changes and
running status are supported. FILE CH preserves original channels,
programs, controllers, pitch bend and pressure. Studio skips file SysEx.
Module resets and custom patches embedded in a song will not be sent.
Format 2, SMPTE, RMID and Cakewalk WRK are unsupported.
W exports one merged track with original channels and millisecond
timing. It omits metadata and requires the encoded copy to fit 65534
bytes. A failed import leaves the previous take available after Esc.

M   /   CHANNEL MONITOR
-----------------------
Select your own file with L and Enter. Press M then Space. The monitor
also opens during playback. M, Esc or right click returns to the editor
without interrupting playback. S, P or middle click stops. The bottom
bar accepts left clicks. Space toggles playback on this screen.
The 16 rows show routed MIDI output. A blank row has no traffic yet.
PGM is the last program, shown as 001-128. Names assume General MIDI,
including drums on CH 10. Unspecified means no program was sent.
VOL is controller 7. KEYS counts distinct pitches held down. LAST is
the latest note number and VEL its attack velocity. Bars clear on key
release even if sustain is pressed. Stop clears all monitor rows.

Outside DUO playback, first stop and press V with FB-01
OUT connected to SB IN. Wait for Configuration Received. Press V to
return, M then 8 to show parts, channels, bank and ROM voice names.
8 or Tab switches back. RAM names are unavailable in a configuration.
Part names reflect the last V snapshot. Refresh after patch changes.
Meters show activity on each assigned channel. Shared channels can
light several rows even when key splits or voice limits silence a part.

FILE CH suits a GM
module such as the SC-55. It can change the receiving module's patches.
NOTE CH sends all parts including percussion to one selected channel,
skipping program and bank selection. Use it for a single FB-01 voice.
Studio recordings default to NOTE CH. Live keys always use NOTE CH.
A monitor cannot add extra voices or change Yamaha part assignments.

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
take. Live takes follow Note CH by default. Stop releases pedal,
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
a separate 128 KiB bank before committing them. UI.INC and PANEL.* handle
the screen and mouse. MONITOR.INC handles M and note cleanup.
GM.INC and ROM.INC contain display labels. See also these project
references for DOS MIDI user interfaces and timing approaches.
https://mateusz.fr/dosmid/
https://github.com/Tronix286/DOSMID
https://github.com/jhump/midi-compozer
https://zeninstruments.blogspot.com/2016/07/resurrecting-c-programming-for-midi.html
https://bisqwit.iki.fi/jutut/kuvat/programming_examples/midiplay.html
Reference: Yamaha FB-01 Owner's Manual, MIDI Data Format, pp. 47-57.
Design reference: https://github.com/royedmund/picoMIDI
Roland SC-55 Owner's Manual, MIDI Implementation, pp. 79-80
https://cdn.roland.com/assets/media/pdf/SC-55_OM.pdf#page=79
Host build from source directory (NASM 2.16; generated panel included):
  python LAYOUT.PY
  python VIEW.PY
  nasm -f bin STUDIO.ASM -o STUDIO.COM
  nasm -f bin SBTEST.ASM -o SBTEST.COM
  python TEST.PY
Tests require Python 3 and Unicorn 2 on the build host only. They use
synthetic DSP, timer, mouse and DOS file events. DOSBox SB2 used for UI
smoke test. Real SB 2.0, Genius and Yamaha bench verification pending.
