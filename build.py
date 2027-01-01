"""Package the five project-specific DOS converter outputs."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import sys

ROOT = Path(__file__).resolve().parent
# The five ASC2CAKE outputs have a known opening chunk. The template
# below uses 240 ticks per quarter note. Three projects use 120
# instead.
HEADER = b'CAKEWALK\x1a\x00\x02' + bytes.fromhex('0a 02 00 00 00 f0 00 03 59 00 00 00')


# Check both the file layout and a project-specific label before using
# fixed offsets. See docs/BUILD.md for the observed input filter.
def project(folder, name, marker):
    raw = (folder / (name + '.WRK')).read_bytes()
    expected = HEADER if name.startswith("FB") else HEADER[:16] + bytes([120]) + HEADER[17:]
    if not raw.startswith(expected) or marker not in raw or len(raw) < 120:
        raise ValueError('Unexpected converter output for ' + name)
# Set all 16 receive bits in the packaged copy. Leave the original
# converter output untouched so the masks can be compared.
    return raw[:58] + b'\xff\xff' + raw[60:]


def build(folder):
# The converter uses ASC basenames. The distribution uses shorter
# names that tell players which WRK to open.
    piano = project(folder, 'FBKEYS', b'AXIOM LIVE')
    files = {'FBPLAY.WRK': piano,
             'FBIN16.WRK': project(folder, 'FBLIVE16', b'TWO TESTS'),
             'CHECK16.WRK': project(folder, 'CHECK16', b'FB01 CH16'),
             'SCFBTEST.WRK': project(folder, 'SCFBTEST', b'SC16OFF'),
             'SCBACK.WRK': project(folder, 'SCBACK', b'SC16ON')}
# Find the exact eight-byte Yamaha voice packet and its label once
# before substitution. Both replacements must preserve field lengths.
    voice = bytes.fromhex('F0 43 75 00 18 05 14 F7')
    if piano.count(voice) != 1 or piano.count(b'EPIANO1') != 1:
        raise ValueError('Unexpected EPiano1 setup')
# The front panel starts at one. Convert the displayed number to the
# zero-based byte immediately before the SysEx terminator.
    for n in range(17, 32):
        data = piano.replace(voice, voice[:-2] + bytes([n - 1, 247]))
        files[f'VOICES/KEYS{n}.WRK'] = data.replace(b'EPIANO1', f'B4 EP{n}'.encode())
# Roland address, data and checksum must sum to zero modulo 128. Check
# each standalone message against its corresponding WRK as well.
    for name in ('FB16', 'FBROM3', 'FBBRASS', 'SC16OFF', 'SC16ON'):
        data = (ROOT / 'src' / (name + '.SYX')).read_bytes()
        if name.startswith('SC') and sum(data[5:-1]) % 128:
            raise ValueError('Invalid Roland checksum for ' + name)
        target = 'SCBACK.WRK' if name == 'SC16ON' else 'SCFBTEST.WRK'
        if not data or data not in files[target]:
            raise ValueError('Missing SysEx in ' + target)
        files['SYSEX/' + name + '.SYX'] = data
    files['SCFBTEST.MID'] = (ROOT / 'src/SCFBTEST.MID').read_bytes()
    for name in ('START.TXT', 'PAIR.TXT'):
        files[name] = (ROOT / 'docs' / name).read_text(encoding='ascii').replace('\n', '\r\n').encode()
    dest = ROOT / 'downloads/FB01KIT.ZIP'
    dest.parent.mkdir(exist_ok=True)
# Use a stable entry order and DOS metadata, then reopen the archive
# and compare each payload with the bytes prepared above.
    with ZipFile(dest, 'w') as archive:
        for name, data in sorted(files.items()):
            entry = ZipInfo(name)
            entry.create_system = 0
            archive.writestr(entry, data, compress_type=ZIP_DEFLATED)
    with ZipFile(dest) as archive:
        if archive.testzip() or any(archive.read(k) != v for k, v in files.items()):
            raise ValueError('Archive verification failed')
    print(dest, len(files), 'files verified')


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit('Usage: python build.py DOS_OUTPUT_DIRECTORY')
    build(Path(sys.argv[1]))
