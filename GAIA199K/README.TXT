GAIA Studio 1.99k - Roland SH-01 for MS-DOS
==========================================
Unzip to a new DOS directory. Start your normal Open Watcom 32-bit DOS
environment with BLASTER set as before. Type GO to compile and run.
GO /DSP retains the DSP option. Run ROWS after a successful build.
No compiler, extender or executable is included.

Recording on a selected row
---------------------------
F2 Studio. Click an instrument and select a voice. To keep the existing
sound, click in the timeline on its row or use Up / Down. Look for ARM.
Clicking an existing note also arms its channel. Esc cancels the picker.
R locks the destination. PRE means count-in, REC means recording.
Gold bars show incoming notes even with H Echo off. S merges the layer.
Choose another row to overdub. W saves a fresh MIDI file.
I releases the arm and retains incoming channels until you select a row.
When no row is armed, the highlight by itself is only the editing focus.
F3 opens the GAIA GM percussion grid. New patterns match the input
keys to the GM pitches on the grid. F7 learns a different GAIA key.
W saves the pattern project, O opens it and E exports a MIDI pass.
F4 toggles the loop, F6 opens the groove library. S stops both.
F5 asks before sending GM System On. This may reset part settings.
F8 tests playback with animation, F9 with a static display. Press S
to stop the test. The timing report measures software dispatch.

New recording
-------------
In F2 Studio press N. Type 95 and Enter for a quick 95 BPM take.
Or type the BPM then Tab through Title, Author and Date. Date defaults
to the DOS clock. Click a field to replace its value. Del clears it.
Press Enter to create the take or Esc to keep the old one. Save any
unsaved music with W before N. The BPM range is 30 to 240.

When stopped, click the BPM display or press D to edit these details.
Changing tempo adjusts the shared click, grid and drum pattern speed.
It does not stretch existing notes. Choose tempo before the first pass.
W saves after you add music. Use a new DOS filename for each version.
L restores the track name, Author and Date text events and initial BPM.
Imported tempo changes are played as timed events. Export uses a single
tempo and keeps performance timing to approximately one millisecond.
The title is independent of the short DOS filename.

First session
-------------
Connect both MIDI directions between GAIA and Sound Blaster. Make the
Sound Blaster audio output audible alongside the GAIA for the FM click.
Keep GAIA Soft Thru off. For monitoring the selected GM instrument
during recording set GAIA Local Switch OFF and turn on H Echo in F2.
With Local ON leave H off. You hear your local patch while playing.
Restore Local ON when finished if you normally play the GAIA by itself.

1. F2 Studio. Set a comfortable BPM with the -/+ buttons beside BPM.
   K toggles the recording click. Click Lead 1 (toggle with zero) for
   one bar before recording. Enabling Lead turns the click on. Leave
   the F4 drum loop stopped for count-in. F3 has the click settings.
2. While stopped click the instrument on channel 1 and choose piano.
   Keyboard alternative: up/down to a channel, P, arrows, Enter.
   T auditions a note. Avoid the GAIA's own synth channel for GM parts.
   Channel 10 arms the drum kit directly.
3. R records from the start. Play after the count. S stops and merges.
4. Pick bass on channel 2. R again and play over the piano. S stops.
   U undoes the latest recording before another edit. The instrument
   choice is a separate edit and stays in place after that undo.
5. Space plays the result. W saves a new Type 0 MIDI file. Save often.

Q cycles off, eighths and sixteenths. Choose before R. Only new armed
notes snap to the fixed Studio BPM grid. Releases follow the note shift.
The grid and click do not follow tempo changes in imported files.
The picker sets a program at song start. Later program changes remain.
Each pass adds notes, even on an occupied channel. Use a fresh channel
for a distinct sound. I returns to original input channels without echo.
GM names are program labels, not a browser for GAIA synth presets.

Physical MIDI and audio testing on your DOS machine is still needed.
