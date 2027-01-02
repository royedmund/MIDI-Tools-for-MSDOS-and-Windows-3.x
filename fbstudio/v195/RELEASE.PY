"""Run from FB195 on the host. Only named source and docs are included."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
files = 'STUDIO.C SC55.H TAKE.H NAME.H FILES.H MIXER.H KEYS.H SONG.C SONG.H GM.H BEAT.H VIDEO.H SOUND.H BUILD.BAT CHECK.C README.TXT RELEASE.PY'
with ZipFile('../DOS195.ZIP','w') as out:
    for name in files.split():
        data = Path(name).read_text('ascii').replace('\n','\r\n')
        out.writestr(ZipInfo('FB195/'+name),data.encode('ascii'),ZIP_DEFLATED)
