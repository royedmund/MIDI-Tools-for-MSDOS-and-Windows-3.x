"""Host-only comparison test. Run in this folder with Python, NASM and Unicorn.
Exercises the compiled import path up to the commit boundary. No MIDI output.
"""
from pathlib import Path
import re, struct, subprocess, sys, tempfile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INTR
from unicorn.x86_const import *

with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp)/'check.com'
    listing = Path(tmp)/'check.lst'
    subprocess.run([sys.argv[1] if len(sys.argv)>1 else 'nasm', '-f','bin',
                    'STUDIO.ASM','-l',str(listing),'-o',str(binary)],check=True)
    code = binary.read_bytes()
    rows = listing.read_text().splitlines()

def offset(name):
    for i,line in enumerate(rows):
        if re.search(r'\s'+name+r'(:|\s+dw\s)',line):
            for row in rows[i:]:
                m = re.match(r'\s*\d+ ([A-F0-9]{8}) ',row)
                if m:
                    return 256 + int(m[1],16)
    raise KeyError(name)

def delta(n):
    digits = [n & 127]
    while n > 127:
        n >>= 7
        digits.insert(0, 128 | (n & 127))
    return bytes(digits)

def track(*events):
    payload = b''.join(delta(t)+bytes.fromhex(e) for t,e in events)
    payload += bytes.fromhex('00ff2f00')
    return b'MTrk'+struct.pack('>I',len(payload))+payload

def parse(*tracks,check_grid=False):
    file = b'MThd'+struct.pack('>IHHH',6,int(len(tracks)>1),len(tracks),480)+b''.join(tracks)
    u = Uc(UC_ARCH_X86,UC_MODE_16)
    u.mem_map(0,0x100000)
    u.mem_write(256,code)
    u.reg_write(UC_X86_REG_SP,65532)
    u.mem_write(offset('stagebank'),struct.pack('<H',0x4000))
    def dos(emu,number,ctx):
        assert number==33
        f = emu.reg_read(UC_X86_REG_AH)
        if f==61:
            emu.reg_write(UC_X86_REG_AX,5)
        elif f==63:
            emu.mem_write(emu.reg_read(UC_X86_REG_DS)*16,file)
            emu.reg_write(UC_X86_REG_AX,len(file))
        else:
            assert f==62
        emu.reg_write(UC_X86_REG_EFLAGS,emu.reg_read(UC_X86_REG_EFLAGS)&~1)
    u.hook_add(UC_HOOK_INTR,dos)
    stop = offset('mcommit')
    u.emu_start(offset('importmid'),stop,count=2000000)
    assert u.reg_read(UC_X86_REG_IP)==stop
    n = int.from_bytes(u.mem_read(offset('stageN'),2),'little')
    if check_grid:
        # Simulate the normal successful import, then ask the real
        # display routine where the two quarter boundaries belong.
        def call(name):
            u.reg_write(UC_X86_REG_SP,65532)
            u.mem_write(65532,struct.pack('<H',0xfff0))
            u.emu_start(offset(name),0xfff0,count=10000)
            assert u.reg_read(UC_X86_REG_IP)==0xfff0
        call('beatcommit')
        u.reg_write(UC_X86_REG_FS,0x2000)
        for ms,position in ((250,24),(500,48),(1000,72),(1500,96)):
            u.reg_write(UC_X86_REG_EAX,ms)
            call('beatpos')
            assert u.reg_read(UC_X86_REG_EAX)==position
        print('PASS display quarters across a 120 to 60 BPM change')
    return [int.from_bytes(u.mem_read(0x40000+i*8,4),'little') for i in range(n)]

# Controller events mark time without synthesising a tune.
assert parse(track((480,'ff51030f4240')),track((480,'b10701'),(480,'b10702')),check_grid=True)==[500,1500]
assert parse(track((96000,'b00704')))==[100000]
assert parse(track(*[(1,'b00701')]*480))[-1]==500
assert parse(track((480,'b00701'),(480,'b00702')),track((240,'b10703')))==[250,500,1000]
print('PASS: Type 1 tempo track, long delta, fractional carry and chronological merge')


# Exercise both halves of the undo snapshot, including a full bank.
for count in (0,1,8191,8192,8193,16384):
    u=Uc(UC_ARCH_X86,UC_MODE_16)
    u.mem_map(0,0x100000)
    u.mem_write(256,code)
    u.reg_write(UC_X86_REG_SP,65532)
    u.mem_write(65532,struct.pack('<H',0xfff0))
    u.mem_write(offset('livebank'),struct.pack('<H',0x2000))
    u.mem_write(offset('stagebank'),struct.pack('<H',0x4000))
    u.mem_write(offset('count'),struct.pack('<H',count))
    source=bytes(range(251))*523
    u.mem_write(0x20000,source)
    u.mem_write(0x40000,b'\xaa'*131080)
    u.emu_start(offset('snapshot'),0xfff0,count=50000)
    assert u.reg_read(UC_X86_REG_IP)==0xfff0
    assert u.mem_read(0x40000,count*8+8)==source[:count*8]+b'\xaa'*8
print('PASS undo buffer boundaries through 16384 events')
