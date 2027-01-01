FB KEYS 1.0    |    MIDI keyboard to Yamaha FB-01    |    16-bit PC
==================================================================

FIRST RUN - MS-DOS 6.22
1. Save any unsaved Yamaha edits. Turn the amplifier down. Close
   Cakewalk and exit Windows to real DOS. Close MIDI2SAA. No TSR,
   MPU-401 emulator, MIDI mapper, EMM386 change or disk install needed.
2. Axiom 25 MIDI OUT -> Sound Blaster adaptor MIDI IN.
   Adaptor OUT -> FB-01 MIDI IN. Listen to the FB-01's audio outputs.
   If the SC-55 is inline, connect SB OUT to SC-55 IN, then THRU
   to FB-01 IN. Leave Roland Part 16 receive OFF. No return cable.
3. On the Yamaha, use System Channel 1, SysEx reception enabled and
   Instrument 1 with eight notes for solo play. Check key range and
   release sustain. Other instruments should not receive on 16.
4. Run SET at the DOS prompt. On the original bench this included
   BLASTER=A240 I5 D1 T3. The program reads the A field and checks
   the DSP. Only use settings that match the card's physical jumpers.
5. From the extracted directory type FBKEYS and press Enter.
   Wait one second. Press T for middle C, then play the keyboard.
   Press Esc before running another sound program.

KEYS
 B / N    Previous / next factory voice (stops at the ends)
 C / V    Volume down / up (hold to repeat)
 K        Learn a voice knob, or clear/cancel learning
 S        Resend Yamaha setup and current volume
 T        Play one short test note
 P        Release sustain and notes, centre pitch
 Esc      Silence and exit UART mode

The screen shows the last input channel, note-on, velocity and forwarded
event count. Zero means no input yet at startup. The event counter wraps
after 65535. Events count software sends, not a reply from the FB-01.
A test note is generated locally and does not count as keyboard input.

VOICES - BANK 4, factory sounds
17 NewEP2   18 NewEP3   19 NewEP4   20 NewEP5   21 EPiano1 (start)
22 EPiano2  23 EPiano3  24 EPiano4  25 EPiano5  26 HighTin
27 HardTin  28 PercPf   29 WoodPf   30 EPStrng  31 EPBrass

KNOB LEARN
Release all keys. Press K or click Knob learn. Move one continuous
controller set to absolute values 0-127. Use a spare CC such as 75.
The next CC 0-119 is captured on any channel. Do not touch sustain
or modulation during learning. The CC is consumed for voice selection
until cleared. Pause for about a third of a second after turning.
0 selects voice 17, 127 selects 31. Press K again or click CC off to
clear. Relative encoders need an absolute preset. No assignments are
written to the controller. Restarting forgets the learned CC.

BOTH KEYBOARDS
Use one active zone and the physical five-pin output. Any MIDI channel
works. For the Akai Advance 61 use standalone DIN transmission with
appropriate power. No USB host or VIP software is provided. The Akai
has not been bench tested. Multiple zones and pads also go to channel
16 and overlapping copies of one note can cut each other off.

All incoming channel notes, note-off and note-on velocity zero, pitch,
key/channel pressure and CC 1,7,10,11,64 are routed to channel 16.
Module response depends on the preset. CC120/123 trigger panic.
Other CCs, program changes, incoming SysEx and clock are ignored.
Volume uses CC7. Setup sends bank 4, the voice, pan centre and volume.
It changes current settings without storing a bank or resetting memory.
Release keys during setup, voice changes and test notes. Incoming data
may be missed during these operations. Press P if a note hangs.
The DOS app is foreground polling. Heavy continuous MIDI traffic can
overrun a hardware buffer. Use Esc for normal exit. A crash may leave
the DSP in UART mode until reset. Use an 80x25 colour text display.

TROUBLESHOOTING
T sounds, but no key activity: check keyboard DIN OUT and the adaptor
IN. Try the same connection with Midi2SAA after quitting FBKEYS.
Activity but no sound: check Yamaha channel 16, instrument allocation,
audio cable, level and expression pedal. Try S, then T.
Double sound: bypass the Roland or disable its receive channel 16.
No DSP response: check SET BLASTER and close other MIDI software.
This build targets genuine Sound Blaster 2.0 DSP UART, not MPU-401.

WINDOWS 3.1x - source edition in WIN31
Choose one compiler. Build from a clean WIN31 folder for each toolchain.
Borland C++ 3.1: run BORLAND.BAT from DOS with Windows development
tools installed. Defaults are C:\BORLANDC and C:\WINDOWS. If needed
set BCROOT and WINROOT to your own directories before running.
The script uses the multimedia import library if present, otherwise
tries IMPLIB on the installed MMSYSTEM.DLL or relies on IMPORT.LIB.
FBMM.LIB, if made, is a local build intermediate. The Borland build
script was checked against the 3.1 Tools and Utilities guide but has
not been run with the original compiler.

Microsoft: use the 16-bit Visual C++ 1.52c environment with compiler, linker, RC,
Windows headers, LIBW, SLIBCEW and MMSYSTEM import library on the paths.
From its DOS command environment run BUILD.BAT in WIN31. If necessary
run your installation's MSVCVARS.BAT first. Launch FBWIN.EXE inside
Windows with Program Manager > File > Run. This package does not
contain a compiled Windows EXE. No Microsoft SDK files are bundled.

Close Cakewalk and select external Sound Blaster input AND output.
Click Connect, wait for Ready, click Test note, then play. Use Send
setup after powering the Yamaha back on. Disconnect before reopening
Cakewalk. Older drivers can reserve a device for one application.
Disconnect uses midiOutReset, so avoid sharing this output.
If there is no input device, check Control Panel > Drivers for the
Creative Sound Blaster 2.0 Wave and MIDI driver. No WRK file required.

FOR DEVELOPERS
Build the DOS binary with NASM 2.16, from the top-level directory:
  nasm -f bin FBKEYS.ASM -o FBKEYS.COM
Modern test host with Python 3 and Unicorn 2:
  python -m pip install unicorn
  python TEST.PY
The harness executes the actual COM in 16-bit x86 emulation. Its DSP
and BIOS are simulated. It verifies both ports, all input channels,
running status, realtime interleaving, note release, voice messages,
knob learning, timing, panic, shutdown and missing-DSP handling.
DOSBox SB2 was used for a display and keyboard smoke test only.
Windows C was syntax checked using the supplied SDK headers with
16-bit compiler extensions stubbed on a modern host. No Win16 link,
physical MIDI timing or real keyboard test has been performed here.

MIDI2SAA.C uses DSP 31h interrupt input with local synthesis. This
program needs bidirectional DIN, so DOS uses 34h UART polling with
DSP reset at entry and exit. No IRQ or DMA programming is needed.
The Windows implementation uses MMSYSTEM window callbacks instead.
Yamaha messages in hex, with vv = displayed voice minus one:
 F0 43 75 00 18 01 0F F7    Instrument 1 receives on 16
 F0 43 75 00 18 04 03 F7    Bank 4
 F0 43 75 00 18 05 vv F7    Voice selection

Technical references and related projects
https://www.scs.stanford.edu/05au-cs240c/lab/hardware/SoundBlaster.pdf
https://www.pcjs.org/software/pcx86/sdk/windows/3.10/
https://ericexperiment.com/windows3x
https://llamamusic.com/fb01/index.html
https://github.com/esc2dos/Midi2SAA-M2SPCT
https://github.com/MusicallyInspired/FB01-CC2Sysex
https://github.com/bjt42/softmpu
https://github.com/Tronix286/DOSMID
https://github.com/jhump/midi-compozer
https://github.com/qb40/sound-blaster
