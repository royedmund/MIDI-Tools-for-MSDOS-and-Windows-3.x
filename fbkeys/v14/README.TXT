FB KEYS 1.4   |   DOS / Yamaha FB-01   |   386 or later
=========================================================
Raw MIDI bytes counts all input. Up to 32 bytes are read per pass.
Use a NEW directory such as C:\FBPLAYER\KEYS14. Extract there, change to that
directory and run FBKEYS. No Windows components or TSR required.
Keep your old folder. Exit Windows, Cakewalk and MIDI2SAA first.
This package updates only the DOS edition.

Axiom OUT -> Sound Blaster IN. Sound Blaster OUT -> FB-01 IN directly
or via SC-55 IN and THRU with Roland Part 16 off. Monitor Yamaha audio.
Same BLASTER environment as 1.0 (A240 I5 D1 T3 on the test bench).
System channel 1, SysEx enabled, Instrument 1 on 16 with eight notes.
Save any unsaved module edits first. Setup changes current settings only.
Input accepts all 16 channels. Notes go to channel 16. T tests middle C.
Start with one zone. Release keys and pedal before learning or edits.

QUICK SETUP
Press A once. Move B1 slowly, then B2, through B8 as prompted.
On the photographed Axiom, B1-B4 are on the bottom row, B5-B8 on top.
Use unique CCs. Avoid pedals while learning.
For just one knob press 1-8 then turn it. K is another shortcut for B1.
Learn matches controller number AND MIDI channel. The first CC is
captured without applying it. Later movements apply the function.
If the CC is already taken, clear its old slot first or use a fresh
directory. Old knob messages from earlier steps are ignored in A mode.
Watch CC and VALUE on the PC. Absolute is the default. To set relative
knobs use M after learning. Release keys before entering the monitor.

MIDI MONITOR AND ENCODER TEST
M pauses MIDI forwarding, silences held notes and shows eight recent
channel events, newest first. Data 1 and 2 are decimal MIDI data bytes.
For a CC they are the controller number and its value. SLOT shows the
learned knob if both channel and CC match. No monitor event is echoed.
M or Esc returns to play. P remains available for panic.

1. Select a learned knob with PC keys 1-8. Check its channel and CC.
2. Press D. Turn slowly clockwise until three values appear. Press Space.
3. Turn slowly anticlockwise until three values appear. Press Space.
4. Review the suggestion. Press Enter to apply, D to retest, or R to
   cycle manually. An ambiguous sample leaves the mode unchanged.
5. Use + or - for relative step size 1-8. Start at 1. Repeat per knob.
6. Press M then W to save in the current directory.

Detection uses the first three matching messages each way. Start near
the middle for absolute controls. Accelerated or reversed encoders can
give inconclusive or misleading results. Verify both directions by ear
and on screen. The modes use these clockwise / anticlockwise examples:
 000  Absolute          rising / falling positions between 0 and 127
 001  Relative 64       65 / 63    (64 is neutral)
 002  Twos complement   1 / 127    (0 is neutral)
 003  Sign magnitude    1 / 65     (0 and 64 are neutral)
Relative deltas are multiplied by Step and limited to the control range.
Modulation and expression start at 0 and 127 internally. The app does
not read the Yamaha's actual state. Program changes remain filtered.

B1 voice 1-48       B2 ROM bank 3-7    B3 volume CC7    B4 pan CC10
B5 modulation CC1   B6 expression CC11 B7 minimum velocity B8 maximum
Minimum cannot exceed maximum. Set B7 low and B8 high for full dynamics.
If pitch or loudness seems static, check the voice's controller support.
Bank/voice changes wait briefly for a pause and silence held notes.
Banks 3-7 contain 240 ROM voices. Labels are abbreviated from the
Yamaha FB-01 owner's manual p7. Bright piano starting point: 4 / 21.

PAD FAVOURITES (optional)
Press F1 then tap C14. Repeat F2-C15, F3-C16, F4-C17 on the bottom
row. Use F5-C18, F6-C19, F7-C20, F8-C21 for the top row.
Tap that pad again to recall. Note and CC pads are supported. Use
momentary CC pads with a nonzero press and zero release. Avoid keys
that send the same note on the same channel as a learned pad. The
program cannot distinguish identical messages. A separate pad channel
such as 10 is useful. Unassigned note pads play ordinary notes.
Shift+F1 through Shift+F8 put the current bank and voice into a slot.
Defaults are bank 4 voices 17,19,21,23,25,26,30,31 respectively.

W writes FBKEYS.INI in the CURRENT directory. Write again to replace
the previous FBKEYS.BAK with the last INI. Use a writable folder.
Esc cancels learning or exits without saving further changes.
Clear one binding by pressing its slot key and X. W saves the change.
B/N previous/next voice. [ and ] change bank. C/V adjust volume.
S resends setup. P releases notes and centres pitch. T plays one note.
Heavy MIDI traffic during disk writes, test notes and setup can lose
events. Release all keys before these operations. Use Esc to exit.
The learned assignments are local to this app. No keyboard store or
FB-01 memory write occurs. For the Akai, use a separate directory.

SETTINGS
To migrate from DOS 1.2, copy FBKEYS.INI to your new directory.
1.4 reads the 702-byte 1.2 layout with absolute mode and step 1.
W writes 846 bytes with [Mode] and [Step] for B1-B8. Older programs
cannot load the longer file. Keep your old copy separate.
No INI required at startup. DEFAULT.INI is the template used at build
time. Leave it alone. If editing FBKEYS.INI use exactly three decimal
digits, original section order, and DOS CRLF line endings including the
last line. Type 000=off, 001=pad note, 002=CC. Channel 001-016,
Number 000-127 for notes, 000-119 for CC. Avoid duplicate mappings.
Malformed files fall back to defaults. Move a stale FBKEYS.$$$ aside
after an interrupted write. Restore from FBKEYS.BAK if required.
Voice, bank, volume, pan, velocity limits, assignments and favourites
persist. Live modulation, expression, pitch and pedals are transient.

BUILD AND TEST (modern host, run from extracted folder)
nasm -f bin FBKEYS.ASM -o FBKEYS.COM
python -m pip install unicorn
python TEST.PY
Tests run the actual x86 binary against simulated DSP, BIOS and DOS
reads. Test saving and reloading on your own DOS installation.
Target hardware testing is still required for this version.
