# Reading the Cakewalk projects

The ASC files are inputs to the DOS ASC2CAKE converter. Keep explanatory text here so it cannot be mistaken for a record, a byte or a count. The SYX and MID files are binary MIDI data.

| Input | What to look for |
| --- | --- |
| [FBLIVE16.ASC](FBLIVE16.ASC) | The live keyboard track, three Yamaha setup packets and two audible test notes. The kit calls this FBIN16.WRK. |
| [FBKEYS.ASC](FBKEYS.ASC) | A silent setup that selects bank 4, voice 21. The kit calls this FBPLAY.WRK. The build script also uses it for the voice variations. |
| [CHECK16.ASC](CHECK16.ASC) | Tests channel routing using the current instrument settings. No System Exclusive messages are sent. |
| [SCFBTEST.ASC](SCFBTEST.ASC) | The setup track sends four messages before the two instruments play. The Roland plays first, the Yamaha follows, then both play. |
| [SCBACK.ASC](SCBACK.ASC) | Sends the SC16ON packet to restore the Roland part 16 receive channel. It does not restore other synth settings. |

## Read FBLIVE16.ASC from top to bottom

- **TIMEBASE** gives 240 ticks per quarter note. The other timing numbers are positions or durations in ticks.
- **VARS** supplies the transport settings. With AutoStop enabled, StopTime determines when playback stops.
- **THRU** maps live input to port 1, channel 16. Cakewalk still has to accept the input channel before it can forward it.
- **SYSX** defines a numbered packet. The last field in the packet header gives its byte count. The following decimal values 240 and 247 at either end mean hexadecimal F0 and F7.
- **TRACK** names a track. **STREAM** begins with its track number and the number of event lines. If you insert or remove events, update that count.
- **METERMAP** and **TEMPOMAP** describe metre and tempo. **END** terminates the project.

| Event from the file | Meaning |
| --- | --- |
| `1 60 X 0` | At tick 60, send SysEx packet 0. The packet itself addresses Yamaha Instrument 1. |
| `16 420 C 7 102` | At tick 420, set channel 16 volume controller 7 to 102. |
| `16 600 N 60 90 260` | At tick 600, play note 60 on channel 16 at velocity 90 for 260 ticks. |

The track header's final value 15 and the event channel 16 refer to the same channel in this example. Their numbering conventions differ. The patch bytes use zero-based numbering too. The ROM4 packet contains 3 and EPIANO1 contains 20.

## Check the standalone packets

The pair test uses SC16OFF to silence the Roland part that would otherwise double the Yamaha. FB16, FBROM3 and FBBRASS select the Yamaha channel, bank and sound. SC16ON belongs to the separate restore project. [PAIR.TXT](../docs/PAIR.TXT) describes the cable route and test order.

[Rebuild the kit](../docs/BUILD.md) · [Read the player source](../docs/SOURCE.md)
