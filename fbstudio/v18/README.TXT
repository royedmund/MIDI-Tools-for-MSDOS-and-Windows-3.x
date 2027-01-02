MIDI STUDIO 1.8   /   MS-DOS BASELINE    /    FB-01 + SC-55 + GAIA SH-01
========================================================================
Extract DOS18SRC.ZIP with folders enabled under C:\FBPLAYER.
Run from a fresh folder so earlier editions and takes stay independent.

  C:
  CD \FBPLAYER\FB18
  BUILD
  STUDIO

Pentium 100 bench target. Requires a 386 or newer, VGA colour text, DOS
6.22, 452 KiB free conventional memory plus DOS overhead and a Sound
Blaster DSP 2.x MIDI adapter. Keep your working BLASTER setting and GM-6
driver on COM2. The 386 instructions and FS/GS registers are intentional.
Build locally before starting Studio. No Python is needed on DOS. Use
BUILD.BAT with NASM.EXE on your PATH and its DOS extender available.
The batch file assembles temporary outputs before rotating the binaries.

NEW IN 1.8   /   D DRUMS AND SOUND BLASTER METRONOME
-----------------------------------------------------
First session
  1. Connect Axiom DIN OUT to SB MIDI IN and SB MIDI OUT to RD-6 MIDI IN.
     For the first test, use the RD-6 alone. Monitor the RD-6 audio AND
     the Sound Blaster audio output. Keep the RD-6 sequencer stopped.
     Set RD-6 receive to channel 10. On the RD-6 hold FUNCTION and press
     PATTERN GROUP, select receive and use step 10. See the Quick Start
     Guide under MIDI Channel Selection for the transmit/receive switch.
  2. Stop Studio's take. Press D, then T for the selected voice. F on an
     empty page adds kicks on 1/5/9/13, snares on 5/13 and offbeat hats.
     C enables the internal FM click. Space starts the repeating grid.
  3. Esc or D returns to Studio with drums still running. The red Drums
     button means the loop is active. B on the main panel toggles drums
     independently. S stops everything. P also stops on the main panel.
  4. To record with ONLY the click, switch Loop and Arm off, Click on,
     and go back to Studio. Press R for a new MIDI take or O to overdub.
     S stops. Main W saves the take. No click or generated drum events
     are inserted into the take. Save the pattern separately with drum W.

Pattern controls
  Left/Right       Move one sixteenth. Up/Down selects one of eight rows.
  Enter or X       Toggle hit. A switches accent (velocity 127) / normal.
  V or Shift-V     Raise/lower row velocity 1-127 and selected hit if set.
  M / T / Delete   Mute row / audition voice / clear row on displayed page.
  +/-              30-240 BPM. Click tempo follows these manual settings.
  [ and ]          1-16 steps per page. Hidden hits survive shortening.
  H / I            Cycle MIDI output / Axiom pad input channel (1-16).
  C / G / Q        Click toggle / beats per accent cycle 1-8 / FM level.
  Space / S        Toggle continuous loop / stop and disarm pad recording.
  B                Arm drums to start with main R, O or playback. A running
                   loop also restarts on step 1 at transport start.
                   S cancels current sound. Turn off ARM to cancel autostart.
  Y / J            Swap A/B / chain A then B repeatedly. Chain starts on A.
  K                Copy current page OVER the other page. No undo.
  F                Starter beat only if all 128 cells on the page are empty.
  Comma / period   Select independent pattern slot from 01 through 99.
  W / O            Write new BEATnn.RD6 / open selected slot. Stop first
                   for best timing. Choose an unused number for variations.
                   Save changes before opening another pattern.

Mouse
  Click the values under the headings to adjust. Right-click BPM or LEN
  to decrease. Click name to mute, velocity to adjust (right decreases),
  pad to learn, OUT to audition. Left-click a cell to toggle or right-click
  to accent. Click Page or Chain below the grid. Middle button stops drums.
  O is a hit, ! an accent. Grey cells are beyond the end. The highlighted
  step above the grid follows playback. The white cell is the edit cursor.

Axiom pads
  Select an instrument. Press 1-8 to swap its pad with another row.
  L then strike a pad to learn the transmitted MIDI key for that pad
  number. Repeat for the other seven pads if required. Use I to match
  the pad channel. Learning a key already used swaps the assignments.
  Learn while stopped. A learned hit is audible. These are Studio mappings,
  not edits to the Axiom's internal presets.

  In D, press R to start loop recording. Play the pads to add hits at
  the nearest sixteenth, retaining velocity. Later hits replace the same
  cell. R again leaves the loop playing. Esc ends pad capture and leaves
  a running loop playing. Main-panel recording uses the original live
  channel / split settings. Editor pad mapping is local to the D page.

  Pad   Axiom default key    Instrument     RD-6 note
   1            36           Bass drum          36
   2            38           Clap               39
   3            42           Snare drum         40
   4            46           Closed hat         42
   5            49           Low tom            45
   6            45           Open hat           46
   7            41           High tom           50
   8            51           Cymbal             51

Files and hardware
  Both pages, mute, levels, pad assignments, click, channels, length,
  tempo and chain are saved together. An asterisk means unsaved edits.
  Arm and run are session controls. Exit asks about unsaved BEAT changes.
  If exit save finds an occupied slot, choose a free slot and save again.
  Patterns are explicit saves in Studio. No RD-6 pattern RAM is written.
  Native RD-6 audio controls stay on the instrument. Accent sends high
  velocity. Check the audible response and shared voices on your unit.

  Studio clocks MIDI notes directly. No MIDI clock or start is sent.
  Fixed tempo is independent of file tempo changes. Align manually.
  The metronome uses OPL2 channel 0 at 388h/389h. Keep other FM software
  idle. Click defaults off. The DSP stays in polled MIDI UART mode.
  Disk access, slow machines and busy MIDI traffic can cause timing jitter.
  The drums bypass the song router. Other modules receiving the same
  channel may double the sound. Reserve the output channel and disable
  competing parts, especially SC-55 drums on 10, or isolate the RD-6.
  No automatic external module muting is performed by the drum editor.

FROM 1.7   /   HIGH-RESOLUTION PIANO ROLL
-------------------------------------------
Stop playback. Press H on the main panel or G in E Events or N Score.
F11 toggles between Score and graphics on enhanced keyboards. Main G
still reads an FB-01 voice. Esc returns to the screen that opened H
or G. K on the main screen keeps the previous text roll.

  Space          Play from the start / stop. White line = playhead.
  Tab            Next source with notes. Other parts are locked.
  F / B          Hide surrounding parts / use neutral notes
  Z              Cycle eight, four and two display bars
  PgUp/PgDn      Earlier/later page. Home jumps to the beginning.
  W / S          Scroll the keyboard up/down by an octave
  Left / Right   Select previous/next note on the active source
  Up / Down      Transpose one semitone
  +/-            Adjust velocity
  , / .          Move the whole pair by 10 ms
  [ / ]          Trim or extend the gate by 10 ms
  I / D / U      Insert after selection / delete / undo one edit
  A              Preview selected pitch on NOTE CH
  E / G          Event list / Score
  F6 / F12       Stop and return to the panel

While stopped, click a piano key to hear it. Click an active note to
select it. Drag the body to move time and pitch. Drag its last two
pixels to set the release time. Release inside the grid to commit.
Right-click adds a 250 ms note at velocity 90 on the active source.
On an empty take this uses NOTE CH. The crosshair tracks the mouse.
Use Z for short notes. Changes commit on release. The grid is not a
rubber-band preview. U reverses one change. Return to the main screen
before W to write a new file. W in graphics only shifts the keyboard.

Rows cover 64 consecutive MIDI pitches. Octave labels use C4 = 60.
Colour identifies source channels. Gold marks the selected note.
The source program label may differ from C routing. Ruler divisions
are four-quarter display bars, not decoded meter changes. Mouse time
uses the score tempo map with 48 subdivisions per quarter. Pitch and
velocity edits leave millisecond timing untouched. A note clipped by
a page boundary still refers to the entire pair. Ambiguous retriggers
remain available in E. The mouse indexes up to 3849 focused bars on
a page. Narrow the time window or use arrows for dense passages.

H requires a 1024 x 768 packed 8-bit VESA mode with a readable and
writable 64 KiB window A. If absent, Studio stays in text mode. Only
the graphic editor switches resolution. No protected-mode extender
or custom CRT timings are used by STUDIO.COM. Test on your hardware
before a session. Dense page redraws can affect playback timing.

PIANO.INC enumerates VBE modes and uses returned pitch, video segment
and granularity. It reuses directory workspace for hits. ROLL.INC uses
that same scratch area for open notes only during recording or index
construction. The browser and graphics editor never run together.
The name and time inspector shows the selection during playback.

NEW IN 1.6   /   AXIOM LIVE INSTRUMENT PICKER
---------------------------------------------
Stop, release all keys, then press A. Try 2 then Enter for the Yamaha
EPiano1 on CH 16. Play the Axiom. A or Esc returns to the main screen.
This is a live audition target for NOTE CH. C still assigns song parts.
The GAIA remains an output module. No keyboard merger is required.

  Axiom control             Equivalent on the A page
  CC 20, values 0/1/2       1 SC-55 / 2 FB-01 / 3 GAIA
  CC 21, bank index         B cycles banks and resets PC to zero
  Program Change            +/- selects a program, Enter sends it

These are Studio assignments. Configure the controller to send these
values on DIN OUT. Use a small range for each encoder. Commands work
only inside A. The Remote transport switch is independent. You can
also click the device, bank, +/- or Enter on row 18. Right-click
the +/- area to decrement. Release held notes before switching.
Choosing a device or bank stages a selection. A valid Program Change
sends it immediately and changes NOTE CH. Numbers here are zero based.
If the controller displays 1-128, its program 21 sends PC 20.

  Module     Live CH    Bank index      Program        Meaning
  SC55.INI      1       0               0-127          GM capital tones
  FB01.INI     16       0-4             0-47           ROM banks 3-7
  GAIA.INI     15       0/1/2           0-63           User/USB/Preset
                        3               0-7            Preset PCM

Example for EPiano1: CC20=1, CC21=1, Program Change 20. Studio sends
the FB-01 instrument 1 channel, bank and voice parameters with Yamaha
SysEx. Use the normal bench split with voices allocated to part 1.
The SC-55 receives GS channel setup and bank 0/0. Studio switches off
its matching part before targeting Yamaha or GAIA. The GAIA uses
87/0, 87/32, 87/64 and 88/64. Keep GM Parts disabled on the GAIA
itself. Its labels are slot addresses. USB needs the matching media.
The profile describes a device; Studio cannot detect connected gear.
Skip GAIA when absent. Routing or playback can replace live patches.
For percussion use D in A and channel 10 pads, not a melodic patch.

PROFILE FILES AND STARTUP
-------------------------
Keep the four ASCII INI files beside STUDIO.COM and launch from that
folder. These use a fixed layout for DOS. Keep key order, case, widths,
CRLF and the final newline. Use a copy for custom profiles.

STUDIO.INI loads on startup. Saved settings include NOTE CH, system,
part, slot, drum split, jam, remote, loop, TRIO preference, device
(001-003), mono/ghost/flats and each live bank/program. Values are
three digits, switches 000/001. Settings are staged in memory. On
confirmed save Studio writes STUDIO.NEW and rotates the prior INI to
STUDIO.OLD. Reserve these two filenames for Studio. A missing INI uses
compiled defaults. A malformed file blocks replacement in that session.
Restart restores selections without transmitting the patches.

The A page loads one device file at a time. [1], [2] and [3] identify
SC-55, Yamaha and GAIA. Channel=01 through 14 is available for SC-55
(use a melodic channel other than 10). The bench reserves 16 and 15
for Yamaha and GAIA. Lines after Init= contain a three-digit absolute
index, an equals sign and a 20-character label padded with spaces.
Preserve row order. Studio uses position, not a search by name.
Device limits and bank-select protocols stay in DEVICES.INC.

Init= is empty by default. Y inside A explicitly transmits one packet.
Use 5-64 bytes in uppercase hexadecimal, without spaces, including F0,
manufacturer, device, model, required checksum and F7 in device order.
Studio checks framing, data bytes and model. It cannot check the
meaning, device ID or checksum. Only use a verified non-destructive
message for your hardware. No packet is sent from Init= on startup.

EXIT AND SAVE
-------------
Esc on the idle main screen asks before leaving. With no changes Y
exits and N or Esc returns. With changes, check the pending list.
Y saves all listed items then exits. N discards pending changes and
exits. Esc cancels. You can click these options. A failed save keeps
Studio open. Files already written remain saved. Use a free SLOT if
a tone or routing file exists. Do not power off during disk activity.

MIDI uses the next free TAKE##.MID. ROUTING writes applied settings to
STR##.CFG. Recall these separately in C. VOICE saves the last edited
Yamaha image as TONE##.SYX after a verified G read. Unconfirmed local
edits get a 64-byte TONE##.RAW snapshot, not a loadable SysEx file.
Only the latest edit buffer is held. Use X before changing sounds.
This is a disk save, not a store to a synthesizer. N cannot reverse
hardware changes already sent. A draft cancelled with Esc is discarded.

SCORE FUNCTION KEYS
-------------------
In E press F1 for the linked Score. In Score use the second sheet of
FKEYS.PDF. F1 Event list, F2 Roll, F3 Lane, F4 Grid, F5 Focus,
F6 Stop, F7 Preview, F8 Undo, F9 Insert, F10 Mono, F12 Panic.
F11 opens the graphic roll. The main screen keeps its previous shortcuts.

SCORE AND PERFORMANCE EDITOR  /  1.5
------------------------------------
Stop with S. Press N or click Score. Start with L and TAKE01.MID if
you have no recording. The red cell and inspector show the same event.
IN is a source part, OUT is its current destination. The instrument
label follows the source program. C (on the main screen) controls the
actual rig and fixed hardware patches. Changing focus never reroutes.

  Tab       Next source with notes, near the selected time
  Left/Right  Previous/next event in this lane, including chord tones
  K         Toggle staff and chromatic roll without changing selection
  E         Inspect the selected raw event. N returns to the score.
  L         Velocity, expression, pedal, program, mod, volume, pan
  F / B     Hide/show other parts / use white active notes
  X / Q     Sharps or flats / Free, 1/16, 1/8, eighth triplets
  N / Esc   Main panel. W there saves a new numbered file.

Click a note or bar to select it. Chords share a bar, so use the
arrows to reach every member. Only the focused source has hit targets.
F is visual isolation. It does not mute playback. The main K overview
is separate. When stopped there, N finds a note from its time window.

  +/-       Velocity (1-127), CC or program (0-127)
  Up/Down   Transpose both note events one semitone
  [ / ]     Shorten / lengthen the key gate by 10 ms
  , / .     Move the pair earlier / later by 10 ms
  I         Insert a 250 ms copy after the selected note's release
  D         Delete both events or a single controller/program
  U         Undo one change before saving
  A         Preview the selected note on NOTE CH
  H         Audition with source state in FILE CH only

Gate measures key down to release, excluding pedal and synth decay.
Gaps represent rests. Pair edits require a matching Note Off or zero
velocity Note On. If a same-key overlap is ambiguous, inspect it in E.
E edits individual messages across all channels. On an empty take,
E then I creates a first middle C on NOTE CH. E is also the place
for unlisted CCs and other MIDI messages.

For H, select FILE CH with F on the main screen. Studio sends the
bank latched by the last program, the program, then available CCs
0/32/1/5/7/10/11/64/91/93 up to the selection. Preview releases the
note and clears sustain after about 480 ms. Patch and other CC changes
remain on the module. Missing state, earlier sounding notes, bends,
RPN/NRPN and device SysEx are not reconstructed. Moving the selection
does not transmit edits or chase automatically.

DISPLAY AND FILE LIMITS
Four quarters per page. Time starts at the first tick, including any
leading gap. A vertical rule marks each quarter, not a bar line.
The staff shows five octave-adjusted reference lines with pitch labels.
Channel 10 shows percussion by MIDI number. Colours, spelling, pitch
range and snapping are display choices only. Free still has text cell
resolution. K draws gates for notes starting on this page. Events can
share a cell. Check the inspector for the exact stored milliseconds.

Type 0 and merged Type 1 use one part per source channel. Tracks on
the same channel share a staff. There are no independent voices,
meter, pickup detection, ties, printed rests or tuplet inference.
The triplet grid is a visual aid. Import keeps a display map for up
to 120 tempo events. Longer maps and fresh recordings use a 120 BPM
grid. Playback retains the imported timing even in that fallback.
W writes Type 0 at 500 PPQN and 120 BPM, preserving channel event
times to Studio's millisecond resolution. Original track boundaries,
tempo map, metadata, SysEx and spelling are not exported. Reopening
a saved take can therefore change beat positions. Keep the original.

SCORE.INC draws the staff and lanes. NOTES.INC edits event pairs and
previews notes. BEATS.INC maps event times to display positions.

FEATURES RETAINED FROM STUDIO 1.4
-----------------------------------
C then D plans DUO for the FB-01 and SC-55. C then A plans TRIO with
GAIA. Press Enter to apply or Esc to cancel. The applied rig becomes
the default for new imports in this session. Startup defaults to TRIO.
For DUO unplug the GAIA MIDI input or mute its audio. DUO can use CH 15.
The strip below the screen buttons shows the route, pad mode and remote
switch. A star next to TAKE indicates unsaved events. KEYS means pads
follow NOTE CH. Select A then D for separate channel 10 percussion.

U undoes one event edit or one complete overdub while stopped. It works
in the event editor and from the main panel. It does not reverse synth
settings, files, or a new recording. W clears undo on a successful save.
A new take, another edit or overdub, or staging a MIDI import reuses
the snapshot buffer. Even an unsuccessful parse can clear undo, though
it leaves the current take intact. Save valuable recordings first.

FIRST PASS
----------
Try L and Enter on TAKE01.MID, then Space. K shows the instrument roll.
Stop with S before opening A, E, C or V. Save your synth edits first.
DUO and TRIO playback send temporary setup changes. Read C below before using it.
The Axiom is the keyboard. GAIA OUT stays disconnected. With a MERGE-3,
use Axiom OUT and FB-01 OUT on separate inputs and merger OUT to SB IN.
Keep the keys released during SysEx reads. Without a merger, swap the
SB input between Axiom OUT and Yamaha OUT for voice reads.

A   /   AXIOM 25
----------------
Click a setting or use its key. A, Esc or right click returns. The supplied
settings start all four switches off. The lower row shows last velocities for CH 10 notes
36, 38, 42, 46, 49, 45, 41 and 51. Other drum notes still play.
D keeps CH 10 percussion separate from keys mapped to NOTE CH. Set pads
to transmit on 10 and keys to a different channel. Record with R on the
main screen. A split recording plays in FILE CH. A reloaded multichannel
file uses the active rig. Use F to select FILE CH for direct playback.
T enables playing along during normal playback. TRIO maps the selected
source via C. NOTE CH playback folds everything onto one channel.
R enables optional remote control on the main screen. Map buttons to
CC 116 Stop, 117 Play, 118 Loop, 119 Record. Send nonzero for a press.
MMC 01/07/09 stop, 02/03 play and 06 record. Pause acts as Stop.
Remote Record is blocked with unsaved work. Use the main panel to stop
remotely. F6 or F12 stops from the keyboard. No remote seek or assumed
factory button mapping. Normal CC forwarding uses the live channel.
J repeats regular playback from the beginning after release at the end.
Looping is intended for practice. It includes the 100 ms end margin.

E   /   EVENT EDITOR
--------------------
Up/Down or PgUp/PgDn selects an event. Home/End jumps to either end.
Left/Right, Tab or a click selects a cell. +/- changes the value. Time
moves by 10 ms up to neighbouring events. Channel, type and data wrap.
Data are raw MIDI numbers. Program and channel pressure use one byte.
I adds a 250 ms middle C at the highlighted time on NOTE CH. D deletes
one event. Edit the Note On and Off together to avoid unmatched notes.
A auditions a note on NOTE CH. E, Esc or right click returns. F6 stops.
Edits are immediate in RAM. U undoes the last edit. W creates a separate file.
Editing preserves channel assignments. Use C then A to replan if needed.

O   /   OVERDUB
---------------
Load or record a backing take. Press O from the main panel. Play along
and release notes before S. Capture continues beyond the last backing
event. S merges new events chronologically, backing first on ties. A
combined 4096-event limit applies. If full, capture stops and merges.
The roll shows the original until merge. J does not loop an overdub.
Use W to save a fresh copy. W starts at SLOT and scans up to 99 names,
wrapping through TAKE01.MID. The status shows the actual saved name.
SLOT follows it. Configuration and voice exports still use a chosen slot.

4   /   GAIA SOUND MODULE
-------------------------
4 opens the controller directly. V then 4 opens the same page after
requesting Yamaha data. B selects a group. P steps through its patches.
Space sends the selection. Up/Down and +/- edit a local control. Enter
sends that CC. The six controls are modulation, portamento time, volume,
pan, expression and hold. Click a meter to change a local value.
The panel shows local settings only. Use C for playback assignments.
Each explicit send disables SC-55 part 15 reception until reconfigured.
Bank MSB/LSB pairs are User 87/0, USB 87/32, Preset 87/64 and PCM 88/64.
GAIA uses CH 15. Set GM Parts OFF on the instrument (firmware 1.04+).
No automatic GAIA GS part-off or restore is attempted. If GM Parts
cannot be disabled, isolate the GAIA for tests to avoid doubled voices.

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
In Configuration F2 recalls a routing preset and F3 saves a preset.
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

The overview shows all 16 input channels in order. OUT is the routed
channel. Unused rows stay blank beside the number. Names follow program
changes during playback. When stopped, the page uses the first known
program and any changes up to its start.

TRIO shows Yamaha ROM names in cyan, Roland GM names in green and
the GAIA patch (group and A-1 to H-8) in red.
FILE CH uses cyan for melodic parts. Both highlight the channel 10
kit and hits in yellow. NOTE CH shows a single voice in cyan.
Names reflect Studio settings and may differ from front-panel edits.

The red playhead follows the song. Each bar runs to key release.
Overlapping notes share a row. Click a name to see separate pitches.
The keyboard shows 19 pitches with high notes at the top. C4 is 60.

I               Switch layouts. Returning shows all 16 channels.
Tab             Cycle through populated channels and ALL.
Up / Down       Select channel or shift the pitch window.
Left / Right    Browse time pages while stopped. Home returns to start.
+ / -           Zoom in or out (50, 100 or 200 milliseconds per cell).
Space           Play from the beginning or stop the active transport.
S / P           Stop or panic. Middle click also stops.
Mouse           Click the bottom strip for the labelled actions.

Pages span 2.5, 5 or 10 seconds in overview and 3.5, 7 or 14 seconds
in pitch view. Browsing the display never changes notes or timing.

C   /   MIDI CONFIGURATION AND DUO OR TRIO PLAYBACK
--------------------------------------------
Before playing, preserve unsaved synth edits. Routed playback changes temporary
settings on all three units. The program cannot recover your previous setup.
No patch memory store, factory reset or configuration save is sent.

SB MIDI OUT -> SC-55 MIDI IN -> SC-55 MIDI THRU -> FB-01 MIDI IN
FB-01 MIDI THRU -> GAIA SH-01 MIDI IN. Axiom 25 DIN OUT -> SB MIDI IN.
Connect all three audio outputs to your mixer. Enable SysEx reception.
Use SC-55 device ID 17 with a standard GS part layout, FB-01 System
Channel matching SYSTEM (default 1), key receive ALL, normal tuning.
Set the GAIA Rx/Tx channel to 15, device ID 18, Rx Program Change and
Rx Bank Select ON, Soft Thru OFF. The GAIA has no MIDI THRU socket,
so it goes last in the chain.

1. L opens the browser. Load a Standard MIDI File with Enter.
2. Press C while stopped to see the assignments. Enter or C applies
   the current draft. Esc or middle click cancels the draft.
3. Press M then Space. Allow several seconds for the setup messages.
   FM, SC and GA indicate the output device. Press 8 for Yamaha parts.
   These are the settings Studio sent. No hardware reply is required.
4. S stops. In TRIO Studio sets SC parts 1-14 to their numbered channels,
   part 10 to rhythm map 1, and parts 15 and 16 receive OFF (GAIA
   and FB-01 own those channels). Yamaha instrument
   1 gets eight notes on channel 16 with bank 4 voice 21 EPiano1.
   The other seven Yamaha instruments have zero notes. This is the
   project's bench setup. DUO restores part 15 to CH 15. Other controller values and edits can remain.
   Reconnect Yamaha OUT to SB IN and use G before editing a voice.

F cycles the applied rig, FILE CH and NOTE CH while stopped. TRIO is the default
for ordinary MIDI imports. FILE CH sends without module setup.
Channel 15 still reaches the GAIA. NOTE CH is the single-voice option: set NOTE CH 15 to play the
GAIA live from the Axiom, 16 for the FB-01 bench voice. Live playing
and recording still use NOTE CH. The configuration screen applies to
routed playback. Zero GAIA rows selects DUO. One selects TRIO.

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

In TRIO one source also goes to the GAIA VA synth on fixed channel 15.
Auto prefers a synth lead, then bass, pad, synth strings/brass and
effects whose patch never changes, and selects Preset A-1 until you
edit BANK and VOICE. With no synth part it parks the GAIA on an empty
channel, or the quietest melodic channel, so channel 15 never doubles
the VA synth by accident. File bank and program changes on the GAIA
row are suppressed, like FB-01 rows. GAIA pitch bend range depends
on the patch (up to 24 semitones); files usually assume 2, so bends
may sound wider than written.

Up/down selects the source. Left/right or Tab selects a column.
Use + or - to adjust, or click a field with left/right mouse buttons.
MODULE   Cycle SC-55, FB-01 and GAIA with + and -. Free a note
         elsewhere if all eight FM notes are in use. Choosing GAIA
         moves the previous GAIA row back to SC-55 and swaps OUT
         so the GAIA row owns channel 15.
OUT      Swap with another output. Channels 10 and 15 are reserved
         for SC-55 drums and the GAIA while a GAIA row exists.
BANK     FB-01: Yamaha ROM bank 3 to 7. GAIA: USER, USB, PRST or
         PCM patch group.
VOICE    FB-01: step through all 240 ROM sounds. GAIA: patch A-1
         to H-8, or PCM 1 to 8. Roland follows file programs.
PART     Studio assigns these automatically in source-channel order.
NOTES    Reserve 1 to 8 Yamaha notes. Reduce another part to free notes.
A        Recalculate for TRIO. D recalculates for DUO.

W in this screen creates STR01.CFG through STR99.CFG in the launch
folder, using the editor SLOT. Choose a free SLOT before opening C.
L recalls that preset into the draft, falling back to a v0.9
DUO01.CFG to DUO99.CFG preset in the same slot if no STR file exists.
A recalled DUO preset works directly. Enter applies it. Loading a new MIDI file recalculates the defaults. Presets can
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

For an earlier take in C:\FBPLAYER press Backspace, select the file,
then press Enter and Space.
Watch the source name in the transport row. The bottom SAVE name
is the destination for W. Occupied MIDI slots advance automatically.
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

Outside TRIO playback, first stop and press V with FB-01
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

V   /   YAMAHA READ-ONLY TABS 1-3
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
during a read. Middle click or S stops and exits. P steps patches on page 4.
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
   the instrument receive channel. The program does not assign parts or load a patch at startup.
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
and stops. Esc stops active transport or asks to exit from idle.
Repeat R or L within three seconds to discard an
unsaved take when prompted. S cancels the prompt. W writes TAKE01.MID
through TAKE99.MID. Pick a free SLOT. Existing files are never replaced.
L opens the file browser. SLOT selects the output number for
both MIDI and voice files. Studio saves one track in standard MIDI
format 0 at 500 PPQN, default 120 bpm, with trailing pedal and notes off.
You can open the exported MIDI in a sequencer. Use E for individual event edits.

By default all input channels merge to Note CH. Use one zone. Notes, poly and
channel pressure, CC and bend are monitored live and captured. Program
changes are filtered outside the A screen. SysEx edits are separate from the
take. Live takes follow Note CH by default. Stop releases pedal,
tracked keys, all notes and centres bend. Capacity 4096 channel events.
The recorder times from R and ends playback 100 ms after the last event.
Release notes before S. Dense streams can lose bytes on polling hardware.
Avoid competing software and MIDI loops. No external clock sync.

IMPLEMENTATION / BUILD
PREFS.INC validates startup settings. EXIT.INC drives the save dialog.
DEVICES.INC handles Axiom patch selection.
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
the screen and mouse. MONITOR.INC handles M and note cleanup. SH01.INC handles the GAIA
bank-select table and patch labels. GAIAPAGE.INC draws the controller.
AXIOM.INC handles controls and merge. EDITOR.INC handles event edits.
TOOLS.INC decompresses the five generated VGA panels from PACKVGA.PY.
Host build from source directory (NASM 2.16; generated panel included):
  python LAYOUT.PY
  python VIEW.PY
  nasm -f bin STUDIO.ASM -o STUDIO.COM
  nasm -f bin SBTEST.ASM -o SBTEST.COM
  python TEST.PY
  python TIMING.PY
Use Python 3 with Unicorn 2. OVERLAY.PY optionally regenerates the PDF
using ReportLab. TEST.PY runs eighteen synthetic DSP, DOS, mouse and key
scenarios. TIMING.PY checks conductor tempo, long deltas, stable merge
and fractional carry, plus undo at segment boundaries. DOSBox checks cover VGA and the DOS NASM build.
Real SB 2.0, Axiom, GM-6 and synth checks remain for this release.

Run python RELEASE.PY on a modern build host for a tested source ZIP.
Use a clean checkout. The five BIN files are compressed screen data.
COM files stay in the temporary test directory.
HISTORY.INC stores one undo point in the inactive bank. During overdub,
the backing take occupies at most 32 KiB of that bank. New events start
64 KiB above it. Undo swaps banks, preserving the 452 KiB requirement.

TOOLS AND REFERENCES
--------------------
The v0.9 NASM project and the supplied MUSE FBST10 build provided the
DOS engine and TRIO routing. Google AI Studio STUDIO12 inspired the
event editor, pad and transport options, overdub and controller layout.
FB Studio 1.01 supplied the six-controller selection. New code adapts
those ideas to the staged banks. No runtime dependency on either fork.
https://github.com/royedmund/MIDI-Tools-for-MSDOS-and-Windows-3.x
https://www.nasm.us/
https://www.dosbox.com/
https://www.unicorn-engine.org/
https://www.python.org/
https://www.reportlab.com/
Roland SH-01 MIDI Implementation and GM Parts instructions
https://static.roland.com/assets/media/pdf/SH-01_MI.pdf
https://support.roland.com/hc/en-us/articles/201973589-GAIA-SH-01-How-to-Turn-Off-the-GM-Parts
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

Score and performance editor design references supplied by Roy
https://www.soundonsound.com/techniques/midi-score-editors
https://www.ableton.com/en/live-manual/12/editing-midi/
https://acoustica.com/mixcraft-10-manual/midi-editors-score-editor

VESA VBE Core Standard, banking and mode information
https://www.ecsdump.net/wp-content/uploads/2020/12/vbe20.pdf
Graphic roll design reference supplied by Roy.

RD-6 and Sound Blaster references
Behringer RD-6 Quick Start Guide, MIDI Note No. and MIDI Channel Selection
https://www.behringer.com/en/products/0704-AAI
https://www.sweetwater.com/sweetcare/articles/behringer-rd-6-setup-guide/
Yamaha YM3812 application manual
https://www.xentax.org/images/LSI-2438124-Yamaha-YM3812-OPL2-Application-Manual.pdf
