MIDI STUDIO 2.0.1 /   WINDOWS 3.1x   /   FIRST WIN16 PREVIEW
=============================================================

Security hold - review only
---------------------------
Defender blocked the previous Windows archive. The same source builds
the same program. Defer running it pending independent review. Keep
protection enabled. The steps below document the workflow after review.

Quick start
-----------
Extract WIN20SRC.ZIP to a fresh folder with paths enabled. In WIN20,
review the source and BUILD.BAT first. From an Open Watcom DOS prompt
with Win16 support, run BUILD and check for success. Keep the INI files
beside WINSTUD.EXE. Start it from Windows File Manager. Leave DOS
Studio installed in its own folder. No Win32s or DOS extender is needed.

1. Choose MIDI Out and select the Windows Sound Blaster external MIDI
   driver. If busy, close other MIDI programs. MIDI Mapper uses your
   Windows mapping. Leave both ports disconnected to edit offline.
   A check mark and OUT ON mean the driver opened. T sends a test
   without a song and reports the driver name, channel and key. If the
   driver rejects a test, Studio displays its error. If the test is
   silent, check the module receive channel and MIDI activity indicator.
2. Press L and open TAKE01.MID. Space plays or stops. It plays CH16. Check the channel
   against the receiver. The file's channel is used even after a live
   instrument change. Press P for panic.
3. Choose MIDI In for the Axiom. Click a channel or use Tab. Check Live
   Thru and avoid returning the output to the input. T tests the selected
   pitch or middle C. The Axiom DIN output goes to the SB MIDI input.
4. R starts a fresh take. Play a phrase and press S, Space, then W and
   choose a NEW filename. Reopen that file with L. Save As refuses an
   existing file. If a write fails, check for a partial file.
5. Exit asks to save a changed take or confirm a clean exit. Cancel
   returns to the window. WINSTUD.INI stores the live choices on exit.
   Driver selections always start disconnected.

Editor
------
K piano roll     E event list     F focus    Z zoom    F1 help
Click a channel to select its first note. Other parts are dimmed and
drums are red. Gold marks the selection. Click a piano key to audition.
Right-click the grid to add a 250 ms note. Drag a note to move and
transpose it. Drag its rightmost two pixels to change its sounding gate.
Left/Right select notes. Up/Down change pitch. Shift+Up/Down changes
velocity. Comma/period move by 10 ms. Brackets adjust gate by 10 ms.
Delete removes a pair. U or Ctrl+Z undoes one edit before saving.
Overlapping attacks with ambiguous releases cannot be edited.
PgUp/PgDn page through time. Home/End shift the keyboard by an octave.
E shows all channel messages. Click an event or use Up/Down and then K
to find it on the roll. Only notes have editing tools in this preview.

Live instruments
----------------
Live menu selects a module. B cycles banks. +/- chooses a program.
Enter sends the selection and selects its channel. Programs and bank
indices start at zero. Profile INIs supply names. The following output
channels and packet formats are defined in PORTS.C.

SC-55   CH1    GM program 0-127
FB-01   CH16   System 1, part 1. Bank index 0-4 maps to ROM banks 3-7.
                Default EPiano1. Ensure part 1 has notes allocated.
GAIA    CH15   User, USB, Preset, PCM. Set the VA receive channel to 15.
                The PCM bank has eight choices.

While stopped, Axiom CC20 values 0/1/2 select SC-55/FB-01/GAIA.
CC21 chooses a bank index. A Program Change sends the patch. While
recording, channel messages are recorded on the selected channel.
Keep CH10 pads preserves incoming channel 10 for drums.
Patch selection is live only. Start with one receiver. A shared cable
can double sounds since the preview does not mute other modules.

Scope
-----
Windows multimedia drivers handle the ports. No BLASTER, UART or PIT
programming. Playback uses a Windows message timer and can jitter under
load. Avoid opening menus during recording. No automatic TRIO allocation,
FB-01 voice dump editor, overdub, SysEx recording or Cakewalk WRK import.
DOS 1.7 remains available for its hardware-specific functions.

Open Type 0 or 1 PPQN files up to 60000 bytes, 64 tracks, 7000 channel
events. Recording reserves 160 events for releases. The parser merges
tracks and applies tempo changes. Save writes a single Type 0 track at
500 PPQN and 120 BPM, preserving channel event times to milliseconds.
Original track divisions, metadata, tempo events, trailing silence and
SysEx are omitted. Keep originals. An empty take has no playable events.

Rebuild
-------
Install Open Watcom WCC with the Win16 target, headers, libraries and
WLINK. From the DOS Watcom environment in WIN20 run BUILD.BAT.
Close the Windows copy before replacing the executable. The script
sets INCLUDE for Win16 and links PREVIEW.EXE before copying it.
WINSTUD.C handles the GUI and transport. PORTS.C handles drivers and
patches. SONG.C is the portable file and note engine.

Local build required. No executable is distributed.
The previous ZIP triggered a Defender alert. Independent review is pending.
Leave flagged files blocked. Do not override security warnings.
Cross-built with Open Watcom 2.0. Win16 NE header and imports checked.
CHECK.C passed with 16-bit Watcom DOS in DOSBox and with GCC. To repeat
in an empty DOS test folder, copy CHECK.C, SONG.C, SONG.H and TAKE01.MID.
Run wcl -bt=dos -ml check.c song.c then CHECK. Reserve UNIT.BIN and
UNIT.MID for the test. Windows GUI and physical MIDI tests are pending.

Tools and references
--------------------
Open Watcom C and linker   https://github.com/open-watcom/open-watcom-v2
DOSBox                     https://www.dosbox.com/
GCC                        https://gcc.gnu.org/
Windows 3.1 SDK interfaces in windows.h, commdlg.h and mmsystem.h
MIDI Studio DOS 1.7 profiles, test file and routing examples
https://github.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x/tree/main/fbstudio/v17
PicoMIDI design ideas      https://github.com/royedmund/picoMIDI
DOSMid monitor reference   https://mateusz.fr/dosmid/
