"""Package reviewed inputs from a clean checkout on a modern host."""
import zipfile
from pathlib import Path
root = Path(__file__).resolve().parent

# Explicit inputs only. Never collect local build outputs or personal takes.
files = """
BUILD.BAT CHECK.C FB01.INI GAIA.INI PORTS.C
PORTS.H README.TXT SC55.INI SONG.C SONG.H
TAKE01.MID WINSTUD.C WINSTUD.INI WINSTUD.LNK RELEASE.PY
""".split()
result = root.parent / "WIN20SRC.ZIP"
with zipfile.ZipFile(result,'w') as archive:
    for name in sorted(files):
        source = root / name
        data = source.read_bytes()
        if source.suffix not in ('.MID','.BIN'):
            data = source.read_text('ascii').replace('\n','\r\n').encode('ascii')
        info = zipfile.ZipInfo("WIN20/"+name,(2027,1,2,0,0,0))
        info.create_system = 0
        info.external_attr = 0x20
        archive.writestr(info,data,zipfile.ZIP_DEFLATED)
print(result)
