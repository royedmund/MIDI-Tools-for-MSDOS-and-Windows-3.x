MIDI STUDIO 1.97   /   MS-DOS 6.22   /   Graphical preview
============================================================
Unpack FB197 to a fresh folder. Leave the 1.8 STUDIO.COM and 1.9
DRUM19.EXE installations separate. Run BUILD then STUDIO in FB197.
Requires Open Watcom WCC386, WLINK, LIB386\DOS\CLIB3R.LIB and DOS4GW.EXE
on PATH for execution. Target hardware is a Pentium with 16 MB RAM,
banked VESA 105h (1024 x 768 x 256, 1024 pitch), DOS mouse driver and
SB 2.0. Keep your current BLASTER setting and Genius COM2 driver.

F7  /  Axiom 25 pads for RD-6 and RD-8
---------------------------------------
Use S to stop, then F7. The mapping is in Studio. Nothing is sent to
reprogram the Axiom. Set pads to distinct Note On messages on CH10.
Keep the keyboard on another channel such as 1. The RD-8 has additional
voices. This layout selects the eight shared with our RD-6 patterns.

Pad   Studio input   Drum output   Voice
 1        36              36       Bass drum
 2        38              39       Clap
 3        42              40       Snare
 4        46              42       Closed hat
 5        49              45       Low tom
 6        45              46       Open hat
 7        41              50       High tom
 8        51              51       Cymbal

Test the physical pads. Each should highlight its tile. Computer keys
1-8 and mouse clicks test output only. If your Axiom preset differs,
press L. Hit pads 1 to 4 from left to right across the bottom, then
5 to 8 across the top. Repeat hits do not advance learning. Use I
before learning to change the expected pad channel. D stages Studio
defaults. Enter applies, Esc discards setup changes. W saves this
mapping in the drum project. Reopen it with O. Loading another project
loads its own mapping. In the editor L still learns one selected row.
On RD-8 select tom and clap instead of the alternate conga and maracas
voices. Confirm its MIDI receive channel and note map. If both machines
share a cable and the same channel, both can play these notes.

F6   /   RD-6 groove library
----------------------------
Stop both transports with S. Press F6 or choose Library on the RD-6
screen. Click a row or use Up/Down. Space starts or stops a preview.
Change selection during playback to restart from the new first beat.
Blue marks soft hits, green normal and yellow accents. The preview
plays all lanes with the click off. On exit your mix returns.
Esc cancels. Enter copies to the first available empty 16-step slot
from your selection, wrapping around. Slots with hidden hits, 32-step
patterns and slots used in multi-row arrangements are protected.
If all slots are occupied you can still preview. No files are written.
The editor switches to pattern mode on copy. W saves a new project
and E exports MIDI. The master grooves always remain unchanged.

T switches between suggested BPM/swing and your project timing.
Copying groove timing affects the WHOLE project. Existing patterns or
a changed tempo default to keeping the project timing. Each groove
uses 16 sixteenth notes. Swing 50 percent is straight.

Slot  Groove                BPM   Swing
01    Four-floor House      124     50%
02    Acid Techno           132     50%
03    Boom Bap               90     56%
04    Electro Breaks        128     50%
05    Post-punk             148     50%
06    Darkwave              112     50%
07    New Wave              136     50%
08    Synthpop              118     50%
09    Straight Rock         116     50%
10    Indie Shuffle         122     65%
11    Disco                 120     50%
12    Funk Pocket           103     55%
13    Soul Backbeat          94     58%
14    Reggae One Drop        76     53%
15    Dub Space              72     57%
16    Latin Pop             104     50%
17    Half-time Trap        142     50%
18    Drum and Bass         172     50%
19    Industrial            126     50%
20    Tom Turnaround        120     50%

Optional GROOVES.R19 is a separate starter project for Studio 1.95
through 1.97. Save your work first. F3 then O opens it. Choose patterns
01-20 on the bank strip. Slots 21-32 are free. All slots share the
project tempo (120 BPM, straight) and default pad assignments. Use
the table above to set BPM/swing manually. MIDI in and out use CH10.
BANK.C regenerates the optional project on a host using GCC.
The first four grooves adapt Roy's drum sketches, retaining simultaneous
hat hits. The remaining sixteen were composed for this editor.

One shared transport loop
-------------------------
F2 Studio and F3 RD-6 switch screens without stopping either part.
The same buttons work with the mouse. S or middle click stops both.
F4 starts or stops just the drum loop. Space toggles the visible part.
A running drum loop continues after take playback ends. Starting a take
does not restart or beat-match a running loop. MIDI file tempo changes
are honoured in the take. Set drum BPM separately. K toggles FM click.
With no loop, K supplies a straight click during Studio recording.
Monitor the SB audio for click and the instrument audio for notes.

Quick test
----------
1. F3 then F on an empty pattern, Space starts looping.
2. F2, select channel 16 with the mouse for the FB-01, T tests a note.
3. R records the Axiom keys. Flip to F3 and back while recording.
4. S stops both. W and Enter save a new MIDI take in the launch folder.
5. F3 then W saves the whole drum project. E exports a MIDI pass.
6. F2 then L opens the MIDI browser. Choose the export, Enter, Space.
   Loading requires saved edits. Avoid doubling exported drums with F4.

Files
-----
Press S before disk access. W in Studio saves a Type 0 MIDI take.
W in RD-6 saves a complete R19 project compatible with DRUM19.
E in RD-6 exports the selected pattern or one pass of the song to MIDI.
It applies swing, mute and solo. It does not save other patterns or
clear project edits. Studio takes and drum projects are separate files.
Enter accepts the suggested unused name. To replace the suggestion,
just type 1-8 letters, digits, hyphens or underscores WITHOUT extension.
Backspace edits. Esc cancels. Existing files cannot be overwritten.
Use the launch folder for writes. L in Studio browses MID/SMF and
O in RD-6 browses R19. Up/Down, PgUp/Dn, Enter, Backspace for parent,
Esc to cancel. A click opens the item. Current drive, 1024 entries max.
Exit with Esc. Y saves pending take and project in sequence. N discards
pending changes. Esc cancels. Clean exit asks for confirmation.

Studio controls
---------------
Tab or Up/Down selects one of 16 MIDI output channels for live keys.
Pad input (default 10) belongs to RD-6 even on F2. Set Axiom keys on
another input channel. The input is for channel messages, no SysEx.
Labels assume SC-55 on ordinary channels, GAIA 15, FB-01 16, RD-6 10.
They are wiring hints. Set module receive channels manually and mute
competing parts on the SC-55. No device auto-detection or isolation.
P sends a program change and stores it at the beginning of the take.
Program numbers shown are one-based. GM names are hints for the SC-55.
M mutes the focused channel during monitoring and playback.
R records or overdubs in real time from zero. Press R again to finish.
N clears a saved take. Space plays on file channels. U undoes one edit.
V toggles tracks and piano roll. Select notes with Left/Right or click.
Click empty space in the roll to insert on the focused channel.
Ins adds a note at the cursor. Del removes a selected pair. Edit
pitch with +/-, velocity with B, gate with G and time with A.
Left/right click increments/decrements. Z zooms, PgUp/Dn pages time.
Files support Type 0/1 PPQN, 64 tracks, 2 MB, 65536 channel events.
Saving flattens channel performance to milliseconds at 500 PPQN,
120 BPM. Original tempo events, text, SysEx and track layout are not
retained. Use new names. Unpaired or ambiguous notes may be uneditable.
The 1.8 FB-01 SysEx editor, score and automatic TRIO routing remain
in the earlier release. This preview does not yet port those pages.

RD-6 controls
-------------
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
keeps looping. S stops. Keys use the F2 channel.

[ and ] select patterns 1-32. C copies and V replaces the destination.
J toggles pattern/song. D adds an order row, B advances the row,
G chooses pattern and Q sets repeats. Right-click to reduce values.
T tests a voice. Drum arm R restarts pattern capture. No MIDI clock,
transport or pattern RAM writes to the RD-6. O now opens the browser.

Optional F5 SC-55 routing
-------------------------
Start with standard SC-55 Part 10 receiving channel 10, device 17.
Keep other GS units on different IDs. Stop both transports and press
F5 then Y to send Part 10 Rx OFF. This remains across F2/F3, including
when playing a MIDI file. F5 then Y again or normal exit sends Part 10
back to channel 10. This assumes the standard mapping. It cannot read
or restore a custom mapping. The button reflects a send, not an ACK.
A crash or MIDI cable failure can leave Part 10 off. Restore manually.
This does not mute any additional parts reassigned to channel 10.
Set RD-6 receive to 10 at the panel. Keep all active FB-01 instruments
off channel 10. For GAIA SH-01 firmware 1.04 or newer, leave VA on 15
and turn GM Parts off in System settings if using only the VA engine.
No messages are sent to reconfigure those three devices.

Source notes
------------
STUDIO.C owns video and input. TAKE.H handles live keys and recording.
SONG.C is included once, adapted from our portable MIDI source.
MIXER.H draws Studio. KEYS.H dispatches shared commands. NAME.H handles
save prompts. FILES.H lists DOS files. BEAT.H stores the RD-6 project.
CHECK.C runs host tests in a fresh empty folder (gcc -x c CHECK.C).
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
https://cdn.roland.com/assets/media/pdf/SC-55_OM.pdf
https://support.roland.com/hc/en-us/articles/201973589
RD-8 User Manual, MAP settings, page 15
https://notebook.zoeblade.com/Downloads/Documentation/Behringer/RD-8_owners_manual.pdf
