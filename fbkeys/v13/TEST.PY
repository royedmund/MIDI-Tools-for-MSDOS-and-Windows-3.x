"""Modern host only. Run with Python 3 and unicorn 2 installed."""
from pathlib import Path
from unicorn import *
from unicorn.x86_const import *
from collections import deque

# Run the assembled program in memory with a synthetic BLASTER
# environment. keyboard supplies hex MIDI bytes and keys supplies PC
# keystrokes. No physical ports are opened.
def run(base, keyboard, keys, present=True, ini=None):
    u=Uc(UC_ARCH_X86,UC_MODE_16)
    u.mem_map(0,1048576)
    u.mem_write(0x10100,Path(__file__).with_name("FBKEYS.COM").read_bytes())
    for reg in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
        u.reg_write(reg,0x1000)
    u.reg_write(UC_X86_REG_SP,0xfffe)
    u.mem_write(0x1002c,b'\x00\x30')
    u.mem_write(0x30000,b'PATH=X\0BLASTER=A%03X I5 D1 T3\0\0'%base)
    data=deque()
    out=[]
    times=[]
    keys=deque(keys)
    mode=[False]
    ticks=[0]
    until=[0]
    result=[]
    # Model the DSP ready flag and its input queue. A status read reports
    # availability without consuming the byte.
    def read(u,p,size,arg):
        if p==base+14:return 128 if data else 0
        if p==base+10:return data.popleft()
        assert p in (base+6,base+12)
        return 0
    # Before UART mode the DSP answers reset and version requests. After
    # command 34h, collect the outgoing stream for comparison.
    def write(u,p,size,v,arg):
        if p==base+6:
            if v==0 and present:
                data.clear()
                data.append(170)
                mode[0]=False
            return
        assert p==base+12
        if mode[0]:
            out.append(v)
            if v==240:times.append(ticks[0])
        elif v==225:data.extend([2,1])
        elif v==52:
            mode[0]=True
            data.extend(bytes.fromhex(keyboard))
        else:raise AssertionError(v)
    # Provide the BIOS keyboard and clock services used by the COM file.
    # Advancing simulated time lets setup and knob delays finish without
    # sleeping.
    def intr(u,n,arg):
        func=u.reg_read(UC_X86_REG_AH)
        if n==16:return
        if n==26:
            ticks[0]+=1
            u.reg_write(UC_X86_REG_CX,0)
            u.reg_write(UC_X86_REG_DX,ticks[0])
        elif n==22:
            if func==1:
                flags=u.reg_read(UC_X86_REG_EFLAGS)
                u.reg_write(UC_X86_REG_EFLAGS,(flags|64) if data or ticks[0]<until[0] else (flags&~64))
            else:
                k=keys.popleft()
                if isinstance(k,dict):
                    display=bytes(u.mem_read(0xb8000,4000))[::2]
                    for word in k['check']:
                        assert word.encode() in display,(word,display)
                    k=k['key']
                if isinstance(k,tuple):
                    k,stream=k
                    data.extend(bytes.fromhex(stream))
                    until[0]=ticks[0]+10
                if k=='k':
                    data.extend(bytes.fromhex('b2 4b 00 4b 7f'))
                    until[0]=ticks[0]+12
                u.reg_write(UC_X86_REG_AX,ord(k) if isinstance(k,str) else k)
        elif n==33:
            if func==76:
                result.append(u.reg_read(UC_X86_REG_AL))
                u.emu_stop()
            elif func==61 and ini is not None:
                u.reg_write(UC_X86_REG_EFLAGS,u.reg_read(UC_X86_REG_EFLAGS)&~1)
                u.reg_write(UC_X86_REG_AX,5)
            elif func==63:
                u.mem_write(0x10000+u.reg_read(UC_X86_REG_DX),ini)
                u.reg_write(UC_X86_REG_AX,len(ini))
                u.reg_write(UC_X86_REG_EFLAGS,u.reg_read(UC_X86_REG_EFLAGS)&~1)
            elif func==62:pass
            elif func==61:
                u.reg_write(UC_X86_REG_EFLAGS,u.reg_read(UC_X86_REG_EFLAGS)|1)
                u.reg_write(UC_X86_REG_AX,2)
            else:assert func==9
        else:raise AssertionError(n)
    u.hook_add(UC_HOOK_INTR,intr)
    u.hook_add(UC_HOOK_INSN,read,None,1,0,UC_X86_INS_IN)
    u.hook_add(UC_HOOK_INSN,write,None,1,0,UC_X86_INS_OUT)
    u.emu_start(0x10100,0,count=1500000)
    assert result==[0 if present else 1] and not mode[0]
    if present:
        assert len(times)>=3 and times[1]-times[0]>=5 and times[2]-times[1]>=5
    return bytes(out)

# Exercise both bench addresses. The F8 clock byte interrupts a note
# pair to test running status. The trailing Esc also checks cleanup.
for base in (0x240,0x220):
    out=run(base,'90 3c f8 64 3c 00 81 42 01 b7 40 7f 40 00 ef 21 45 d0 45 c0 22 f0 43 01 f7 92 31 41','pntbscv\x1b')
    for seq in ('f0 43 75 00 18 01 0f f7 f0 43 75 00 18 04 03 f7 f0 43 75 00 18 05 14 f7',
                '9f 3c 64 9f 3c 00 8f 42 01 bf 40 7f bf 40 00 ef 21 45 df 45 9f 31 41',
                '8f 31 00','f0 43 75 00 18 05 15 f7','9f 3c 58','bf 07 65 bf 07 66'):
        assert bytes.fromhex(seq) in out,seq
    learned=run(base,'','k\x1b')
    assert learned.count(bytes.fromhex('f0 43 75 00 18 05'))==2
    assert bytes.fromhex('f0 43 75 00 18 05 2f f7') in learned
    assert not run(base,'','',False)
    for ch in range(16):
        assert bytes([159,65,90]) in run(base,'%02x 41 5a'%(144+ch),'\x1b')
print('PASS: compiled COM, both ports, all channels, SysEx, running status, controls, panic, missing DSP')
end=chr(27)
base=0x240
learn='b2 '+' '.join('%02x 30 %02x 31'%(i,i) for i in range(26,34))
a=run(base,'',[('a',learn),(' ','b2 1c 55 1d 31 1e 32 1f 33 20 21 21 61 92 3c 70 3c 00'),end])
assert bytes.fromhex('bf 07 55 bf 0a 31 bf 01 32 bf 0b 33 9f 3c 61 9f 3c 00') in a
for i,v in enumerate([17,19,21,23,25,26,30,31]):
    for stream in ['99 24 70 24 00 24 70 24 00','b9 18 7f 18 00 18 7f 18 00']:
        a=run(base,'',[((59+i)<<8,stream),end])
        assert bytes([240,67,117,0,24,5,v-1,247]) in a
        assert bytes.fromhex('9f 24') not in a
ini=Path(__file__).with_name('DEFAULT.INI').read_bytes()
# Change one fixed-width value in a test copy. Keep all later fields
# at their original byte offsets.
def change(b,section,key,value):
    pre,post=b.split(('['+section+']').encode())
    return pre+('['+section+']').encode()+post.replace((key+'=000').encode(),('%s=%03d'%(key,value)).encode(),1)
for section,val in [('Type',2),('Channel',3),('Number',26)]:
    ini=change(ini,section,'B3',val)
for cfg,valid in [(ini,True),(ini[:-1],False),(ini.replace(b'Voice=021',b'Voice=099'),False)]:
    a=run(base,'b2 1a 46 b1 1a 47',end,ini=cfg)
    assert (bytes.fromhex('bf 07 46') in a)==valid
    assert bytes.fromhex('bf 07 47') not in a
print('PASS: automatic calibration, velocity limits, eight favourites, note/CC triggers, INI filtering')

# The v1.2 prefix ends at byte 702. B3 in this fixture is CH3 / CC26.
legacy=ini[:702]
assert bytes.fromhex('bf 07 2a') in run(base,'b2 1a 2a',end,ini=legacy)
for mode,inc,dec in [(1,65,63),(2,1,127),(3,1,65)]:
    cfg=change(ini,'Mode','B3',mode)
    cfg=cfg.replace(b'B3=001\r\nB4=001',b'B3=002\r\nB4=001')
    a=run(base,'b2 1a %02x 1a %02x'%(inc,dec),end,ini=cfg)
    assert bytes.fromhex('bf 07 68 bf 07 66') in a,(mode,a.hex())
    # Three clockwise ticks, space, three anticlockwise, space.
    cw='b2 '+('1a %02x '%inc)*3
    ccw='b2 '+('1a %02x '%dec)*3
    a=run(base,'',['m','3',('d',cw),(' ',ccw),' ','\r',('m',cw),end],ini=ini)
    assert bytes.fromhex('bf 07 67 bf 07 68 bf 07 69') in a,(mode,a.hex())
    assert a.count(bytes.fromhex('bf 07'))==4
    for extreme,want in [(0,0),(127,127)]:
        edge=cfg.replace(b'Volume=102',b'Volume=%03d'%extreme)
        a=run(base,'b2 1a %02x'%(inc if extreme else dec),end,ini=edge)
        assert a.count(bytes.fromhex('bf 07'))==1
a=run(base,'',[('m','92 3c 40 3c 00 b2 1a 23 c2 42 e2 00 40 d2 40 a2 41 51 82 41 00'),'m',end],ini=ini)
assert bytes.fromhex('9f 3c') not in a and bytes.fromhex('bf 07 23') not in a
for knob in range(1,9):
    cfg=Path(__file__).with_name('DEFAULT.INI').read_bytes()
    for section,val in [('Type',2),('Channel',3),('Number',26),('Mode',1)]:
        cfg=change(cfg,section,'B%d'%knob,val)
    a=run(base,'',[(' ','b2 1a 41' if knob not in (6,8) else 'b2 1a 3f'),(' ','92 42 01 42 00 43 7f 43 00'),end],ini=cfg)
    marker=['18 05 15 f7','18 04 04 f7','bf 07 67','bf 0a 41','bf 01 01','bf 0b 7e','9f 42 02','9f 43 7e'][knob-1]
    assert bytes.fromhex(marker) in a,(knob,a.hex())
print('PASS: v1.2 migration, monitor isolation, three relative modes, detection, limits, all eight knobs')

for cw,ccw,word in [('1a 20 1a 21 1a 22','1a 21 1a 20 1a 1f','Absolute'),
                    ('1a 00 1a 00 1a 00','1a 00 1a 00 1a 00','Ambiguous')]:
    verify={'check':[word,'MONITOR','B3','CCW'],'key':'m'}
    run(base,'',['m','3',('d','b2 '+cw),(' ','b2 '+ccw),(' ',''),verify,end],ini=ini)
print('PASS: diagnostic screen, absolute and inconclusive samples')
