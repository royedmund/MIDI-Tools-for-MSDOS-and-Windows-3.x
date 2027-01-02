MIDI Studio DOS 1.9  /  RD-6 graphical companion
================================================
This separate preview leaves Studio 1.8 intact. For loops underneath
live melodic recording use D in 1.8. DRUM19 records pads independently.
It does not alter the RD-6 pattern memory or send transport or clock.

Build
-----
Extract FB19 separately. Start the Open Watcom DOS environment, change
to FB19, run BUILD and then DRUM19. Requires WCC386, WLINK, DOS4GW.EXE
on PATH, a 386 or newer with adequate extended memory (target 16 MB),
banked VESA 105h (1024x768x256, A000, pitch 1024) and a compatible
BLASTER setting for your SB 2.0. Leave your DOS mouse driver loaded.
Uses DSP UART 34h, FM port 388h and PIT 0. Run under plain DOS without
other sound or timer software. The editor also opens without MIDI.

Linker troubleshooting
----------------------
If the old build reports undefined symbols like fputc_ and int386_,
replace BUILD.BAT and run BUILD again. This revision explicitly selects
the flat register model and the 32-bit DOS runtime library. Check with
  DIR %WATCOM%\LIB386\DOS\CLIB3R.LIB
If absent, check that WATCOM names the DOS toolkit root. If correct,
add the 32-bit DOS target libraries using Open Watcom setup. Keep
DOS4GW.EXE on PATH to run the program after a successful link.

Bench setup
-----------
Power down before patching. Connect Axiom DIN OUT to SB MIDI IN and SB
MIDI OUT to RD-6 MIDI IN. For the first test disconnect other modules.
Monitor MIX OUT and the separate SB audio output for the FM click.
Start with volume low, voice levels halfway up, distortion off, MODE
on Pattern Play and the sequencer stopped. Leave sync jacks empty.
Hold FUNCTION and press PATTERN GROUP. Use PATTERN GROUP to select
receive (IN), then step 10. Leave transmit alone. Internal clock is
fine. To set it, press FUNCTION while stopped, then PATTERN GROUP and
WRITE/NEXT together. Within three seconds press 1 for INT and wait.
Leave the clock rate alone. Disable other drums on channel 10 if the
SC-55 shares this cable. T tests the selected row. Check both cymbal
and clap on your unit with the CY/CP switch. The eight output notes
in row order are 36, 39, 40, 42, 45, 46, 50 and 51.

Playing and recording
---------------------
F fills an empty pattern. K toggles the SB click. Space loops until
Space, S or middle click. U taps tempo, +/- adjusts BPM. Click or
right-click the controls for swing, click level, tone, beats per accent,
subdivisions and count-in bars. Swing only delays alternate sixteenths.
The click is local, including count-in when the regular click is off.
Use arrows and Enter or click cells. Right-click or A accents a hit.
Click the lower velocity strip to set one step. M mutes, Z solos,
Delete clears a row. N switches 16/32 steps, Tab changes page.
Pad input and RD-6 output default to CH10. I and H change them when
stopped. Select a row and press 1-8 to swap pad assignments. Press L
then hit a pad sending a unique Note On to learn its note number.
R starts pattern capture from the beginning, rounding to the nearest
step. Existing hits remain except where replaced. R ends capture and
keeps looping. S stops. No melodic MIDI thru in this companion.

Projects
--------
[ and ] select patterns 1-32. C copies and V replaces the destination.
J toggles pattern/song. While stopped D adds an order row, B advances
the row, G chooses pattern and Q sets repeats. Right-click to reduce.
The song loops. The editable pattern may differ from the playing PAT.
Comma/period choose project 01-99. W saves DRUMnn.R19 including all
patterns and pad settings. O opens a saved project with edits saved.
E exports one pattern or song pass as Type 0 DRUMnn.MID at 480 PPQN
with swing and mute/solo applied. Load it in Studio 1.8 within its
event capacity. R19 differs from 1.8 RD6 files. Use unused numbers
for each write. Esc prompts before exit. CHECK.C is a host-only test.
Compile with gcc -x c CHECK.C -o check and run in an empty folder.

Tools and references
--------------------
Open Watcom https://github.com/open-watcom/open-watcom-v2
DOSBox https://www.dosbox.com/ and GCC https://gcc.gnu.org/
Python 3 for packaging https://www.python.org/
Behringer RD-6 Quick Start Guide pp. 34-35
https://mediadl.musictribe.com/media/PLM/data/docs/RD-6/RD-6_QSG_WW.pdf
https://www.sweetwater.com/sweetcare/articles/behringer-rd-6-setup-guide/
Design references suggested for pattern and velocity editing
https://github.com/hydrogen-music/hydrogen
https://github.com/revisto/drum-machine
https://googlechromelabs.github.io/web-audio-samples/demos/shiny-drum-machine/
