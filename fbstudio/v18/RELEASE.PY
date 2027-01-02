"""Build and test in a temporary folder. Run with Python 3, NASM and Unicorn."""
import os, shutil, subprocess, sys, tempfile, zipfile
from pathlib import Path

root = Path(__file__).resolve().parent
assembler = shutil.which(sys.argv[1] if len(sys.argv)>1 else 'nasm')
if not assembler:
    raise SystemExit('Supply a path to NASM or add it to PATH.')
assembler = str(Path(assembler).resolve())
with tempfile.TemporaryDirectory() as folder:
    work = Path(folder)
    # Only include source and distribution assets. Never include takes,
    # configuration, voice exports or other files from a bench session.
    for p in root.iterdir():
        if p.suffix in ('.ASM','.INC','.PY') or p.name in ('STUDIO.INI','SC55.INI','FB01.INI','GAIA.INI','README.TXT','BUILD.BAT'):
            shutil.copyfile(p, work/p.name)
    def run(*args):
        subprocess.run(args, cwd=work, check=True)
    for script in ('LAYOUT.PY','VIEW.PY','MAKEDEMO.PY'):
        run(sys.executable, script)
    for p in work.iterdir():
        if p.suffix in ('.ASM','.INC','.PY','.TXT','.BAT'):
            p.write_bytes(p.read_text('ascii').replace('\n','\r\n').encode('ascii'))
    for app in ('STUDIO','SBTEST'):
        run(assembler,'-f','bin',app+'.ASM','-o',app+'.COM')
    run(sys.executable,'TEST.PY')
    run(sys.executable,'TIMING.PY',assembler)
    # Confirm the supplied screens are the same as the generated data.
    for screen in work.glob('*.BIN'):
        if screen.read_bytes() != (root/screen.name).read_bytes():
            raise SystemExit('Stale screen: '+screen.name)

# Explicit inputs only. Never collect local build outputs or personal takes.
files = """
AXIOM.INC BEATS.INC BROWSER.INC BUILD.BAT CONFIG.INC
DEVICES.INC DISK.INC DRUM.INC EDITOR.INC EXIT.INC FB01.INC
FB01.INI FKEYS.BIN FKEYS.INC GAIA.INI GAIAPAGE.INC
GM.INC HISTORY.INC INPUT.INC LANES.INC LAYOUT.PY
MAKEDEMO.PY MAPS.INC MONITOR.INC NOTES.INC OVERLAY.PY
PACKVGA.PY PAGE0.BIN PAGE1.BIN PAGE2.BIN PANEL.BIN
PANEL.INC PIANO.INC PREFS.INC README.TXT RELEASE.PY
ROLL.INC ROM.INC ROUTE.INC SB.INC SBTEST.ASM
SC55.INI SCORE.INC SH01.INC SMF.INC STUDIO.ASM
STUDIO.INI TAKE.INC TAKE01.MID TEST.PY TIMING.PY
TOOLS.INC UI.INC VIEW.INC VIEW.PY
""".split()
result = root.parent / "DOS18SRC.ZIP"
with zipfile.ZipFile(result,'w') as archive:
    for name in sorted(files):
        source = root / name
        data = source.read_bytes()
        if source.suffix not in ('.MID','.BIN'):
            data = source.read_text('ascii').replace('\n','\r\n').encode('ascii')
        info = zipfile.ZipInfo("FB18/"+name,(2027,1,2,0,0,0))
        info.create_system = 0
        info.external_attr = 0x20
        archive.writestr(info,data,zipfile.ZIP_DEFLATED)
print(result)
