# Rebuild the kit

The downloads folder contains the ready-to-use ZIP. Rebuilding requires your own DOS ASC2CAKE converter and a modern machine with Python 3.9 or later.

1. Copy the five ASC files from src into a scratch directory with the converter.
2. Run the following commands there.

```bat
ASC2CAKE FBKEYS.ASC FBKEYS.WRK
ASC2CAKE FBLIVE16.ASC FBLIVE16.WRK
ASC2CAKE CHECK16.ASC CHECK16.WRK
ASC2CAKE SCFBTEST.ASC SCFBTEST.WRK
ASC2CAKE SCBACK.ASC SCBACK.WRK
```

3. From the repository root run `python build.py path/to/scratch`. This creates downloads/FB01KIT.ZIP and leaves the originals unchanged.

## Input filter finding

In our FBLIVE16.WRK, bytes 58 and 59 (decimal, zero-based) were 72 DE in hex. Reading the low bit as channel 1 reproduces the sixteen checkboxes photographed in Cakewalk 3.01. The build script sets both bytes to FF for these projects. The converter produced different masks for different files. This is an observation about these specific outputs, not a universal WRK specification.

The script checks the version header, first chunk layout and project markers. Use only the listed ASC sources. It also checks Roland checksums and generates voice variants from the EPiano1 setup. The final test on Windows is to open FBIN16.WRK, inspect all sixteen input boxes, listen for two notes and play the keyboard.

Yamaha reference material includes the FB-01 owner's manual (voice list on printed page 7) and the [service manual](https://www.opl3.com/wp-content/uploads/2018/11/FB-01_SERVICE_MANUAL.pdf). No Yamaha voice dumps are needed.
