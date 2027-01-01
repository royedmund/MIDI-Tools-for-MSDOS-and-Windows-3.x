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
        if p.suffix in ('.ASM','.INC','.PY') or p.name in ('STUDIO.INI','SC55.INI','FB01.INI','GAIA.INI','README.TXT','BUILD.BAT','FKEYS.PDF'):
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
    result = root.parent/'FBST17.ZIP'
    with zipfile.ZipFile(result,'w') as archive:
        for p in sorted(work.iterdir()):
            if not p.is_file():continue
            assert len(p.stem)<=8 and len(p.suffix)<=4
            info=zipfile.ZipInfo('FB17/'+p.name,(2027,1,2,0,0,0))
            info.create_system=0
            info.external_attr=0x20
            archive.writestr(info,p.read_bytes(),zipfile.ZIP_DEFLATED)
    print(result)
