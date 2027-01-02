"""Run from FB19 on the host. Only named source and docs are included."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
files = 'DRUM19.C BEAT.H VIDEO.H SOUND.H BUILD.BAT CHECK.C README.TXT RELEASE.PY'
with ZipFile('../DOS19SRC.ZIP','w') as out:
    for name in files.split():
        data = Path(name).read_text('ascii').replace('\n','\r\n')
        out.writestr(ZipInfo('FB19/'+name),data.encode('ascii'),ZIP_DEFLATED)
