"""Run from FB199A on the host. Only named source and docs are included."""
from hashlib import sha256
manifest = []
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
files = 'STUDIO.C PADS.H PADVIEW.H GROOVES.H LIBRARY.H SC55.H TAKE.H NAME.H FILES.H MIXER.H KEYS.H SONG.C SONG.H GM.H BEAT.H VIDEO.H SOUND.H BUILD.BAT README.TXT'
with ZipFile('../DOS199A.ZIP','w') as out:
    for name in files.split():
        data = Path(name).read_text('ascii').replace('\n','\r\n')
        out.writestr(ZipInfo('FB199A/'+name),data.encode('ascii'),ZIP_DEFLATED)
        manifest.append(sha256(data.encode('ascii')).hexdigest()+'  '+name+'\r\n')
    out.writestr(ZipInfo('FB199A/MANIFEST.TXT'),''.join(manifest).encode('ascii'),ZIP_DEFLATED)
