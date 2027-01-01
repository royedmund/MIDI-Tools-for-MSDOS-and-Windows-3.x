# Repeated middle C for checking channel 16, timing, disk and playback.
from pathlib import Path
# At 500 ticks per quarter and the default 120 BPM each tick is one
# millisecond. End with pedal release, All Notes Off and End of Track.
track=bytes.fromhex('009f3c50 81748f3c00 81749f3c50 81748f3c00 64bf4000 00bf7b00 00ff2f00')
Path('TAKE01.MID').write_bytes(bytes.fromhex('4d546864000000060000000101f44d54726b')+len(track).to_bytes(4,'big')+track)

