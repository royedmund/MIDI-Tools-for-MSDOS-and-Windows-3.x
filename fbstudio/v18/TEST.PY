"""Run with Python 3 and Unicorn 2. A virtual DSP and DOS file API."""
from pathlib import Path
from unicorn import *
from unicorn.x86_const import *
from collections import deque
import re
app=Path(__file__).with_name('STUDIO.COM').read_bytes()
# Load the real COM into a virtual DOS address space. Simulate I/O in
# Python so these tests do not need an attached synth or sound card.
def verify(base,multi=False,fold=False,duo=False,roll=False,fkeys=False,trio=False,features=False,baseline=False,score=False,devices=False,graphics=False,drums=False):
 u=Uc(UC_ARCH_X86,UC_MODE_16)
 u.mem_map(0,1048576)
 u.mem_write(0x10100,app)
 for reg in (UC_X86_REG_CS,UC_X86_REG_DS,UC_X86_REG_ES,UC_X86_REG_SS):u.reg_write(reg,0x1000)
 R=u.reg_read;W=u.reg_write
 W(UC_X86_REG_SP,65534)
 u.mem_write(0x10002,b'\0\x90')
 u.mem_write(0x1002c,b'\0\x30')
 u.mem_write(0x30000,b'PATH=X\0BLASTER=A%03X I5 D1 T3\0\0'%base)
 u.mem_write(0xcc,b'\1\0\0\0')
 data=deque();tx=[];uart=False;t=0;mouse=0;disk=[];done=[]
 fm=[];pulses=[]
 def read(u,p,size,arg):
  if drums and p==0x388:return 0
  if p==base+14:return 128 if data else 0
  if p==base+10:return data.popleft()
  assert p in (base+6,base+12)
  return 0
 # Model the DSP reset reply and version before switching to MIDI. Save
 # every outgoing byte for the assertions after exit.
 def write(u,p,size,v,arg):
  nonlocal uart
  if drums and p in (0x388,0x389):
   fm.append((t,p,v));return
  if graphics and p in (0x3c8,0x3c9):return
  if p in (64,67):return
  if p==base+6:
   if not v:
    data.clear();data.append(170);uart=False
  elif p==base+12:
   if uart:
    tx.append(v)
    if drums and len(tx)>=3 and tx[-3]==0x99:pulses.append((t,tx[-2],v))
   elif v==225:data.extend([2,1])
   elif v==52:uart=True
   else:raise AssertionError(v)
  else:raise AssertionError(p)
 def flag(mask,on):
  f=R(UC_X86_REG_EFLAGS);W(UC_X86_REG_EFLAGS,f|mask if on else f&~mask)
 def display():return bytes(u.mem_read(0xb8000,4000))[::2]
 voice=b'BENCH  '+bytes(5)+bytes([0xd2])+bytes(51)
 nibbles=bytes(n for b in voice for n in (b&15,b>>4))
 packet=bytes.fromhex('F04375000800000100')+nibbles+bytes([-sum(nibbles)&127,247])
 # Synthetic data with a distinct voice, negative transpose and part config
 sample=bytearray(64)
 sample[:16]=b'EPiano1'+bytes([0,205,128,0,120,194,48,64,244])
 for j,l in enumerate([62,43,35,20]):sample[16+8*j:24+8*j]=bytes([l,128,0,129,31,28,4,8])
 pairs=bytes(n for b in sample for n in (b&15,b>>4))
 vp=bytes.fromhex('F04375000800000100')+pairs+bytes([-sum(pairs)&127,247])
 cfg=b'BENCH 01'+bytes([1,80,2,3,2,0])+bytes(18)+b''.join(bytes([1,15-i,127,0,3,i,64,2,110,64,1,0,2,0,i%5,0]) for i in range(8))
 cp=bytes.fromhex('F04375000001000120')+cfg+bytes([-sum(cfg)&127,247])
 actions=deque([(30,'g'),(40,packet[:-2]+bytes([1,247])),(210,b'\xf0'+bytes(160)+b'\xf7'),(400,packet),(600,1),(650,0),(700,'r'),(750,bytes.fromhex('923c f8 50 3e51 d230 b20145')),(1100,bytes.fromhex('923c00 3e00')),(1200,4),(1250,0),(1300,'w'),(1400,'r'),(1500,'s'),(1570,'l'),(1620,chr(13)),(1700,' '),(1800,'m'),(2030,'m'),(2300,'x'),(2400,'i'),(2450,bytes.fromhex('f8 91 35 7f 35 00')),(2550,'s'),(2650,bytes.fromhex('91 36 7e 36 00')),(2720,'l'),(2770,chr(13)),(2860,chr(27)),(2900,'v'),(2940,vp),(3110,cp[:-2]+bytes([(cp[-2]+1)&127,247])),(3340,cp),(3600,'2'),(3700,'3'),(3800,'v'),(3840,'m'),(3870,'8'),(3900,'8'),(3930,'m'),(4000,1),(4050,0),(4100,2),(4150,0),(4200,'v'),(7450,chr(27)),(7550,3+256)])
 if multi:
  # Exercise FILE and NOTE modes after the TRIO default on standard files.
  actions.insert(next(i for i,e in enumerate(actions) if e[0]==1700),(1650,'f'))
  if fold:actions.insert(next(i for i,e in enumerate(actions) if e[0]==1700),(1660,'f'))
  actions=deque((t+2500 if t>=2300 else t,k) for t,k in actions)
 if base==0x220:
  actions=deque(sorted([(t,k) for t,k in actions if t not in (1570,1620)]+[(1550,1),(1580,0),(1610,1),(1640,0)]))
 if duo:
  # All notes share one start time. The organ and EP take priority
  # over a six-note acoustic piano. Drum channel 10 stays on Roland.
  track=bytearray()
  for ch,pg,keys in [(0,16,2),(1,4,2),(2,0,6),(3,28,1),(9,0,1),(15,33,1)]:
   track.extend([0,192+ch,pg])
   for j in range(keys):track.extend([0,144+ch,60+j,64])
  track.extend(bytes.fromhex('8300c31b60833c0000ff2f00'))
  fixture=bytes.fromhex('4d546864000000060000000101e04d54726b')+len(track).to_bytes(4,'big')+track
  # Swap 1 and 2, change the first ROM voice, reserve an extra note.
  # Save, reject an overwrite, reset, recall and reject a bad copy.
  actions=deque([(30,'l'),(80,chr(13)),(140,'c'),(220,chr(9)),(270,'+'),
   (320,chr(9)),(360,chr(9)),(400,'+'),(450,chr(9)),(500,'+'),
   (560,'w'),(630,'w'),(690,'a'),(760,'l'),(840,'l'),(910,chr(13)),
   (960,'c'),(1010,'a'),(1060,chr(27)),(1120,'m'),(1180,' '),
   (1220,'k'),(1350,'k'),(1450,'8'),(1550,'8'),(1560,'k'),(1740,'k'),(2100,chr(27)),(2200,259)])
 if trio:
  # Lead takes the GAIA, organ the FB-01, piano and drums the SC-55.
  track=bytearray()
  for ch,pg,keys in [(0,80,2),(1,16,2),(2,0,3),(9,0,1)]:
   track.extend([0,192+ch,pg])
   for j in range(keys):track.extend([0,144+ch,60+j,64])
  track.extend(bytes.fromhex('8300c31b60833c0000ff2f00'))
  fixture=bytes.fromhex('4d546864000000060000000101e04d54726b')+len(track).to_bytes(4,'big')+track
  actions=deque([(30,'l'),(80,chr(13)),(140,'c'),(260,chr(13)),(340,'m'),
   (420,' '),(700,'k'),(900,'k'),(1100,chr(27)),(1250,259)])
 if not duo and not trio:
  # K can be opened while recording. Toggle from the monitor during
  # playback, then return there without affecting the output stream.
  extra=[(810,'k'),(1050,chr(27)),(1930,'k'),(1990,'k')]
  if not multi:
   extra += [(2130,'k'),(2210,chr(9)),(2265,'k')]
  actions=deque(sorted(list(actions)+extra))
 if roll:
  # A held note straddles seven seconds. Another ends exactly on
  # that boundary. Use mouse entry, BIOS arrow keys and channel zoom.
  track=bytes.fromhex('00c01000c11c00903c6000913e5000c90000992460b658813e00008924008374903c0000ff2f00')
  fixture=bytes.fromhex('4d546864000000060000000101f4'+'4d54726b')+len(track).to_bytes(4,'big')+track
  actions=deque([(30,'l'),(100,chr(13)),(170,1),(230,0),(275,'i'),(320,256+0x4d00),
                 (420,chr(9)),(530,'+'),(630,256+0x4700),(740,2),(800,0),(920,259)])
 if fkeys:
  # Simulate the enhanced keyboard flag and BIOS scan codes, including
  # enhanced F11 and F12. The first help click selects Test note.
  u.mem_write(0x496,bytes([16]))
  def fn(n):
   scan=0x3a+n if n<=10 else 0x85+n-11
   return 256+(scan<<8)
  actions=deque([(40,fn(1)),(130,1),(180,0),(240,fn(12)),(320,fn(7)),
   (400,bytes.fromhex('913c40')),(460,fn(1)),(600,bytes.fromhex('813c00')),
   (720,fn(6)),(800,fn(3)),(900,fn(2)),(970,fn(5)),(1060,chr(13)),
   (1150,fn(4)),(1250,chr(27)),(1320,fn(9)),(1400,fn(10)),(1500,fn(5)),
   (1620,fn(9)),(1730,fn(6)),(1810,fn(9)),(1900,fn(11)),(2000,fn(11)),
   (2100,fn(8)),(2200,fn(12)),(2340,259)])
 if features:
  actions=deque([(30,'e'),(90,'i'),(150,'+'),(200,'a'),(250,'i'),(300,'d'),(360,'d'),
   (420,'e'),(480,'a'),(540,'d'),(600,'r'),(660,bytes.fromhex('992464892400')),
   (730,chr(27)),(800,'r'),(870,'r'),(920,bytes.fromhex('903c50')),
   (1240,bytes.fromhex('803c00')),(1300,bytes.fromhex('f07f7f0601f7')),
   (1380,'o'),(1430,bytes.fromhex('992460')),(1510,bytes.fromhex('892400')),
   (1800,'s'),(1890,'w'),(1970,'v'),(2040,'4'),(2100,'+'),(2160,chr(13)),
   (2220,' '),(2300,'v'),(2390,bytes.fromhex('b0767f')),
   (2460,bytes.fromhex('f07f7f0602f7')),(3510,bytes.fromhex('b0747f')),(3650,259)])
 if baseline:
  # Record a two-event take, undo one edit and one overdub, then
  # switch routing and confirm a cancelled TRIO draft cannot leak.
  actions=deque([(30,'r'),(100,bytes.fromhex('903c50')),(400,bytes.fromhex('803c00')),
    (480,'s'),(540,'e'),(610,'d'),(680,'u'),(750,'e'),(810,'o'),
    (890,bytes.fromhex('913970')),(970,bytes.fromhex('813900')),(1130,'s'),
    (1220,'u'),(1300,'c'),(1370,'d'),(1440,chr(13)),(1520,'c'),(1590,'a'),
    (1660,chr(27)),(1740,' '),(2340,'s'),(2420,'w'),(2580,259)])
 if score:
  # Two simultaneous sources. Only the focused note should move.
  track=bytes.fromhex('00b0000200b0200300c01000b00b6400b0407f00903c50009140508360803c000081400000ff2f00')
  fixture=bytes.fromhex('4d546864000000060000000101e04d54726b')+len(track).to_bytes(4,'big')+track
  actions=deque((30+70*i,v) for i,v in enumerate([
   'l',chr(13),'f','n','h',256+0x4800,'+',']','.',256+0x3b00,256+0x3b00,256+0x3e00,256+0x3c00,256+0x3f00,256+0x4400,
   'd','u',chr(9),chr(9),'l','+',chr(27),'w','n',chr(9),chr(9),'i','u',chr(27),259]))
 if devices:
  actions=deque((30+i*80,v) for i,v in enumerate([
   chr(27),'n','a',bytes.fromhex('b01401c014'),bytes.fromhex('c030'),
   bytes.fromhex('b014021503c007'),bytes.fromhex('c008'),
   bytes.fromhex('b01400c010'), 'y', 'd',chr(27), 'e','i',chr(27),
   chr(27),chr(27),chr(27),'y',chr(27),'y']))
 iniFiles={p.name:p.read_bytes() for p in Path('.').glob('*.INI')}
 if devices:
  iniFiles['SC55.INI']=iniFiles['SC55.INI'].replace(b'Init=',b'Init=F041104212401002103EF7')
 if devices=='reload':
  actions=deque([(30,'a'),(110,chr(27)),(190,chr(27)),(270,'y')])
  iniFiles['STUDIO.INI']=iniFiles['STUDIO.INI'].replace(b'Device=001',b'Device=003').replace(b'Pads=000',b'Pads=001').replace(b'GAbank=002',b'GAbank=003').replace(b'GAprog=000',b'GAprog=007')
 if devices=='all':
  actions=deque((30+i*100,v) for i,v in enumerate([
    'g',packet,0x0f09,0x0f09,'+','e','i',chr(27),'c','+',chr(13),chr(27),'y']))
 opened=['']
 if graphics:
  # The fake BIOS supplies a nonstandard mode number and a padded
  # scan line. Move one note by a quarter and a semitone, trim its
  # release, add another note, undo it, then inspect the SMF bytes.
  banks=set()
  track=bytes.fromhex('00903c508360803c0000ff2f00')
  fixture=bytes.fromhex('4d546864000000060000000101e04d54726b')+len(track).to_bytes(4,'big')+track
  actions=deque([(40,'l'),(120,chr(13)),(200,'h'),(830,'u'),(920,'z'),
                 (1010,' '),(1110,' '),(1200,chr(27)),(1290,'w'),(1400,chr(27)),(1490,'y')])
  if graphics=='missing':actions=deque([(40,'h'),(150,chr(27)),(240,'y')])
 if drums:
  # Swap bass to pad 2 and learn note 60. Record a live snare and
  # test drum loop carry into Studio, cancellation, file and exit.
  actions=deque([(30,'d'),(100,'2'),(170,'l'),(240,b'\x99\x3c\x61'),
    (310,'x'),(380,'c'),(450,'r'),(601,bytes([153,42,109])),
    (745,'r'),(835,chr(27)),(2650,'b'),(2750,'d'),(2850,'w'),
    (2910,'o'),(3000,chr(27)),(3100,'r'),(3270,bytes([144,64,81])),
    (3390,bytes([128,64,0])),(4320,'s'),(4450,'w'),(4590,chr(27)),(4690,'y')])
 if drums=='chain':
  # Short A/B loop. Right mouse adds an accent to B on step two.
  actions=deque([(40,'d'),(100,'f'),(160,'k'),(220,'y'),(280,'j'),
    (340,'['),(400,'-'),(460,'+'),(520,'c'),(580,'g'),(640,'q'),
    (710,' '),(2820,'s'),(2920,chr(27)),(3010,chr(27)),(3100,'y')])
 key=[]
 # Advance a synthetic clock at the main loop. Inject timed input, then
 # read alternating character bytes from the VGA text buffer.
 def tick(u,a,size,arg):
  nonlocal t,mouse
  t+=1
  u.mem_write(clock,t.to_bytes(4,'little'))
  if drums:
   if t==90:
    for row in (b'Bass drum',b'Snare drum',b'Clap',b'Low tom',b'High tom',b'Cymbal',b'Open hat',b'Closed hat'):
     assert row in display(), display()
   if drums=='chain':
    if t==600:assert b'Page B' in display() and b'Chain  ON' in display(),display()
    if t==2900:assert b'Page B' in display()
    if t==3070:assert b'BEAT' in display()
   elif t==1000:assert b'D  Drums' in display()
   if t==2980 and drums is True:assert b'Pattern loaded' in display(),display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    else:key.append(ord(v))
   assert t<4900,display()
   return
  if graphics:
   if t==100 and graphics=='missing':assert b'VESA unavailable' in display()
   if actions and t>=actions[0][0]:key.append(ord(actions.popleft()[1]))
   assert t<1600
   return
  if devices=='all':
   if t==1190:
    for token in (b'MIDI',b'VOICE',b'ROUTING',b'Save before exit?'):
     assert token in display()[640:],display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    else:key.append(ord(v) if isinstance(v,str) else v)
   assert t<1650
   return
  if devices=='reload':
   if t==85:assert b'GAIA.INI' in display() and b'PCM 8' in display() and b'ON' in display()
   if t==245:assert b'Exit MIDI Studio?' in display()
   if actions and t>=actions[0][0]:key.append(ord(actions.popleft()[1]))
   assert t<450
   return
  if devices:
   checks={75:b'Exit MIDI Studio?',235:b'SC55.INI',315:b'EPiano1',395:b'Check device',
    475:b'PCM 8',555:b'Check device',635:b'Drawbar Organ',715:b'Sent.',
    1195:b'Save before exit?',1275:b'Exit cancelled',1355:b'Save before exit?',
    1435:b'File error',1515:b'Save before exit?'}
   if t in checks:assert checks[t] in display(),(t,display())
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    else:key.append(ord(v))
   assert t<1900
   return
  if not key and not actions:
   if b'Exit MIDI Studio?' in display():key.append(ord('y'))
   elif b'Save before exit?' in display():key.append(ord('n'))
  if score:
   checks={270:b'Drawbar Organ',340:b'FILE preview',410:b'K061',480:b'081',
           550:b'510',620:b'10  ms',690:b'EVENT EDITOR',760:b'K061',
           830:b'1/16',900:b'Roll',970:b'Solo',1110:b'No events',
           1180:b'K061',1250:b'K064',1320:b'K061',1390:b'CC11 Exp',
           1460:b'101',1600:b'Saved as',1880:b'250',1950:b'510'}
   if t in checks:assert checks[t] in display(),(t,display())
   if t==900:assert bytes([196])*12 in display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    key.append(ord(v) if isinstance(v,str) else v-256)
   assert t<2300
   return
  if baseline:
   checks={650:b'00001',720:b'Note on',1180:b'EVENTS 0004',
           1270:b'EVENTS 0002',1410:b'DUO uses all',1490:b'DUO   /',
           1625:b'GAIA fixed',1700:b'DUO',2500:b'Saved as TAKE01.MID'}
   if t in checks:assert checks[t] in display(),(t,display())
   if t==650:assert b'Note on' not in display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    elif isinstance(v,str):key.append(ord(v))
    else:key.append(v-256)
   assert t<2700
   return
  if features:
   checks={120:b'Note on',180:b'0000000010',700:b'100',960:b'REC',1360:b'Stopped.',
           1470:b'DUB',1850:b'EVENTS 0004',1940:b'Saved as TAKE02.MID',
           2090:b'LIVE CONTROLLER',2210:b'Control sent',2270:b'program sent',
           2520:b'PLAY',3580:b'Stopped.'}
   if t in checks:assert checks[t] in display(),(t,display())
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    elif isinstance(v,str):key.append(ord(v))
    else:key.append(v-256)
   assert t<3800
   return
  if fkeys:
   checks={100:b'FUNCTION KEYS',215:b'Middle C sent',290:b'Stopped.',
           380:b'Recording',660:b'FUNCTION KEYS',775:b'Stopped.',
           860:b'Saved as',1020:b'LOAD MIDI',1110:b'Take loaded',
           1210:b'MIDI CONFIGURATION',1375:b'MIDI MONITOR',1470:b'PIANO ROLL',
           1570:b'PLAY',1680:b'MIDI MONITOR',1950:b'READ ONLY',
           2080:b'EDIT BUFFER',2160:b'Middle C sent',2290:b'Stopped.'}
   if t in checks:assert checks[t] in display(),(t,display())
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,bytes):data.extend(v)
    elif isinstance(v,str):key.append(ord(v))
    elif v>255:key.append(v-256)
    else:mouse=v
   assert t<2500
   return
  if roll:
   if t==270:
    assert b'PIANO ROLL' in display() and b'IN  INSTRUMENT' in display()
    assert b'JOrgan1' in display() and b'Muted Guitar' in display()
    assert b'Standard Kit' in display()
    # Read VGA attributes for the instrument and the first note cell.
    for row,colour in [(3,11),(4,10),(12,14)]:
     for col in (5,28):
      assert u.mem_read(0xb8000+2*(80*row+col)+1,1)[0]==colour
    for ch in range(16):
     assert display()[80*(3+ch)+1:80*(3+ch)+3]==b'%02d'%(ch+1)
   if t==380:
    assert b'000:07.0' in display()
    assert display().count(bytes([0xdb]))==5 and bytes([0xde]) not in display()
   if t==500:assert b'IN 01' in display() and b'JOrgan1' in display()
   if t==600:assert b'050 ms/cell' in display()
   if t==700:assert b'000:00.0' in display()
   if t==880:assert b'PIANO ROLL' not in display() and b'TAKE01.MID' in display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    if isinstance(v,str):key.append(ord(v))
    elif v>255:key.append(v-256)
    else:mouse=v
   assert t<1000
   return
  if trio:
   if t==220:
    assert b'GAIA' in display() and b'PRST' in display() and b'A-1' in display(),display()
    assert b'TRIO' in display()
   if t==620:
    assert b'15   GA    PRST A-1' in display(),display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    key.append(ord(v) if isinstance(v,str) else v-256)
   assert t<1400
   return
  if duo:
   if t in (190,740):
    assert b'JOrgan1' in display() and b'EPiano1' in display()
    assert b'006    SC-55' in display() and b'GM drums' in display()
    assert b'FREE FM NOTES 3' in display()
   if t==610:assert b'Preset saved' in display()
   if t==670:assert b'Save failed' in display()
   if t==755:assert b'reserved for SC-55 percussion' in display()
   if t==810:assert b'Preset recalled' in display()
   if t==890:assert b'invalid preset' in display() and b'JOrgan2' in display()
   if t==1300:assert b'Muted Guitar' in display()
   if t==1640:assert b'Clean Guitar' in display()
   if t==1400:assert b'02   FM    JOrgan2' in display() and b'10   SC    GM drums' in display()
   if t==1530:assert b'01   02    07 02  JOrgan2' in display()
   if actions and t>=actions[0][0]:
    v=actions.popleft()[1]
    key.append(ord(v) if isinstance(v,str) else v-256)
   assert t<2300
   return
  if t==1000:
   assert b'PIANO ROLL' in display() and b'REC' in display()
   assert bytes([0xde]) in display()
  if t==1970:
   assert b'PIANO ROLL' in display() and b'PLAY' in display()
  if t==2025:assert b'MIDI MONITOR' in display()
  if not multi and t==2250:assert b'IN 16' in display()
  if t==1920:
   assert b'MIDI MONITOR' in display()
   if fold:
    assert b'NOTE CH 16' in display() and b'Clavinet' not in display(),display()
   elif multi:
    assert b'Clavinet' in display(),display()
    assert b'001   060   085' in display(),display()
  if fold and t==4270:assert bytes.fromhex('9f3c55bf07609f3c009f3c449f3c00') in bytes(tx) and bytes.fromhex('c207') not in bytes(tx)
  if multi and not fold and t==4270:assert bytes.fromhex('c207923c55b40760923c00923c44923c00') in bytes(tx)
  if multi and t>=2300 and t<4800:return
  if t==3310:assert b'BENCH 01' not in display()
  if t==3550:assert b'EPiano1' in display() and b'-012' in display() and display().count(b'Received')==2
  if t==3650:assert b'020         035         043         062' in display()
  if t==3898 and not multi:assert b'UpPiano' in display(),display()
  if t==3750:assert b'BENCH 01' in display() and b'016    015' in display()
  if not multi and t in (3970,4180,7510):assert b'BENCH  ' in display() and b'Stopped. Take retained' in display()
  if t==4080:assert b'READ ONLY' in display()
  if not multi and t==7430:assert display().count(b'No valid reply')==2
  if multi and not fold and t==2250:
   assert bytes.fromhex('c207923c55b40760923c00') in bytes(tx)
   assert bytes.fromhex('923c44') not in bytes(tx)
  if t==2520:
   assert b'RX bytes 00006' in display() and b'Notes 00001' in display(),display()
  if t==2850:assert b'DOS could not open' in display(),display()
  if t==390:assert b'LOCAL' in display()
  if t==580:assert b'BENCH' in display()
  if t==1370:assert b'Saved as' in display(),display()
  if multi and t==1670:assert b'EVENTS 0006' in display()
  if t==1670 and not multi:assert b'Take loaded' in display(),display()
  if actions and t>=actions[0][0]:
   v=actions.popleft()[1]
   if isinstance(v,bytes):data.extend(v)
   elif isinstance(v,str):key.append(ord(v))
   elif v>255:key.append(v-256)
   else:mouse=v
  assert t<10200
 dta=[0x10080]
 # Model BIOS keyboard, time, INT 33h mouse and the DOS file calls. A
 # missing file tests the return to the browser with the take retained.
 def intr(u,n,arg):
  f=R(UC_X86_REG_AH);ax=R(UC_X86_REG_AX)
  if n==16:
   if not graphics or graphics=='missing':return
   ptr=R(UC_X86_REG_ES)*16+R(UC_X86_REG_DI)
   if ax==0x4f00:
    u.mem_write(ptr,b'VESA')
    u.mem_write(ptr+14,bytes.fromhex('000000c0'))
    u.mem_write(0xc0000,bytes.fromhex('2301ffff'))
   elif ax==0x4f01:
    assert R(UC_X86_REG_CX)==0x123
    u.mem_write(ptr,bytes.fromhex('190007001000400000a0')+bytes(6)+bytes.fromhex('100400040003000000080004'))
   elif ax==0x4f02:assert R(UC_X86_REG_BX)==0x123
   elif ax==0x4f05:banks.add(R(UC_X86_REG_DX))
   elif ax==0x1130:
    W(UC_X86_REG_ES,0xd000);W(UC_X86_REG_BP,0)
   W(UC_X86_REG_AX,0x4f)
   return
  if n==26:W(UC_X86_REG_DX,(R(UC_X86_REG_DX)+1)&65535);return
  if n==51:
   if ax==0:W(UC_X86_REG_AX,65535);W(UC_X86_REG_BX,3)
   if ax==3:
    if drums=='chain':
     W(UC_X86_REG_BX,2 if 650<=t<700 else 0)
     W(UC_X86_REG_CX,35*8);W(UC_X86_REG_DX,6*8)
     return
    if graphics:
     b,x,y=0,0,0
     if 300<=t<360:b,x,y=1,70,363
     elif 360<=t<460:x,y=100,353
     elif 460<=t<520:b,x,y=1,122,353
     elif 520<=t<620:x,y=139,353
     elif 640<=t<720:b,x,y=2,184,323
     W(UC_X86_REG_BX,b);W(UC_X86_REG_CX,x);W(UC_X86_REG_DX,y)
     return
    if fkeys:
     W(UC_X86_REG_BX,mouse);W(UC_X86_REG_CX,64*8);W(UC_X86_REG_DX,11*8)
     return
    if roll:
     W(UC_X86_REG_BX,mouse);W(UC_X86_REG_CX,49*8);W(UC_X86_REG_DX,20*8)
     return
    # Click the module field in the drum row following Auto.
    if duo and 737<=t<755:
     W(UC_X86_REG_BX,1);W(UC_X86_REG_CX,37*8);W(UC_X86_REG_DX,12*8)
     return
    if base==0x220 and 1550<=t<=1650:
     W(UC_X86_REG_BX,mouse);W(UC_X86_REG_CX,54*8 if t<1610 else 8*8);W(UC_X86_REG_DX,18*8 if t<1610 else 4*8)
     return
    W(UC_X86_REG_BX,mouse);W(UC_X86_REG_CX,(52 if t>=3900 else 18)*8);W(UC_X86_REG_DX,(24 if t>=3900 else 6)*8)
   return
  if n==22:
   assert f in ((16,17) if fkeys else (0,1))
   if f in (1,17):flag(64,not key)
   else:W(UC_X86_REG_AX,key.pop())
   return
  assert n==33
  flag(1,False)
  addr=R(UC_X86_REG_DS)*16+R(UC_X86_REG_DX)
  name=bytes(u.mem_read(addr,13)).split(b'\0')[0].decode('ascii','ignore') if f in (61,91,65,86) else ''
  if f==61 and name.endswith('.INI'):
   opened[0]=name
   W(UC_X86_REG_AX,7)
  elif f==63 and R(UC_X86_REG_BX)==7:
   buf=iniFiles[opened[0]]
   u.mem_write(addr,buf)
   W(UC_X86_REG_AX,len(buf))
  elif devices is True and f==91 and t<1500:
   flag(1,True);W(UC_X86_REG_AX,5)
  elif f==91 and name=='STUDIO.NEW':W(UC_X86_REG_AX,8)
  elif f==64 and R(UC_X86_REG_BX)==8:
   size=R(UC_X86_REG_CX)
   iniFiles['STUDIO.NEW']=bytes(u.mem_read(addr,size));W(UC_X86_REG_AX,size)
  elif f==65:iniFiles.pop(name,None)
  elif f==86:
   dest=R(UC_X86_REG_ES)*16+R(UC_X86_REG_DI)
   iniFiles[bytes(u.mem_read(dest,13)).split(b'\0')[0].decode()]=iniFiles.pop(name)
  elif f==53:W(UC_X86_REG_ES,0);W(UC_X86_REG_BX,1)
  elif f==25:W(UC_X86_REG_AL,2)
  elif f==71:u.mem_write(R(UC_X86_REG_DS)*16+R(UC_X86_REG_SI),b'FBPLAYER\\FB09\0')
  elif f==47:W(UC_X86_REG_ES,0x1000);W(UC_X86_REG_BX,128)
  elif f==26:dta[0]=addr
  elif f==78:
   assert bytes(u.mem_read(addr,21)).split(b'\0')[0]==b'C:\\FBPLAYER\\FB09\\*.*'
   u.mem_write(dta[0],bytes(30)+b'TAKE01.MID\0\0\0')
  elif f==79:flag(1,True);W(UC_X86_REG_AX,18)
  elif features and f==91 and bytes(u.mem_read(addr,10))==b'TAKE01.MID':
   flag(1,True);W(UC_X86_REG_AX,80)
  elif (duo or trio) and f==91 and disk:flag(1,True);W(UC_X86_REG_AX,80)
  elif drums and f==61:W(UC_X86_REG_AX,5)
  elif f==61 and t>2700:flag(1,True);W(UC_X86_REG_AX,2)
  elif f in (91,61):W(UC_X86_REG_AX,5)
  elif f==64:
   disk.append(bytes(u.mem_read(addr,R(UC_X86_REG_CX))));W(UC_X86_REG_AX,len(disk[-1]))
  elif f==63:
   if graphics or roll or score:buf=fixture
   elif duo or trio:
    buf=fixture if not disk else disk[0]
    if t>=840:buf=buf[:13]+bytes([1])+buf[14:]  # Yamaha on ch 10 is invalid
   else:buf=disk[0]
   if multi:buf=bytes.fromhex('4d546864000000060001000301e04d54726b0000001300ff510307a1208360ff51030f424000ff2f004d54726b0000001700c20700923c5583603c0083603c4483603c0000ff2f004d54726b0000001500ff01046162636400f00201f700b4076000ff2f00')
   u.mem_write(addr,buf);W(UC_X86_REG_AX,len(buf))
  elif f==62:pass
  elif f==76:done.append(ax);u.emu_stop()
  else:raise AssertionError(f)
 # The hook finds the main loop by its first instructions. If that code
 # changes, update the pattern alongside the timer address lookup.
 main=0x10100+re.search(rb'\x80\x3e..\x00\x0f\x85..\x9c\xfa\xe8..\x72',app,re.S).start()
 clock=0x10000+int.from_bytes(app.split(b'\x2e\x66\xff\x06')[1][:2],'little')
 u.hook_add(UC_HOOK_CODE,tick,None,main,main)
 u.hook_add(UC_HOOK_INTR,intr)
 u.hook_add(UC_HOOK_INSN,read,None,1,0,UC_X86_INS_IN)
 u.hook_add(UC_HOOK_INSN,write,None,1,0,UC_X86_INS_OUT)
 u.emu_start(0x10100,0xfffff,count=60000000 if graphics else 5000000)
 assert dta[0]==0x10080
 assert done==[0x4c00] and not uart and bytes(u.mem_read(32,4))==bytes(4)
 # Check the wire bytes rather than relying on the status message
 # alone. Verify the voice checksum, forwarding and release sequence.
 out=bytes(tx)
 assert bytes.fromhex("f041114212") not in out
 if drums=='chain':
  assert len(disk)==1 and disk[0][4:9]==bytes([120,15,5,48,1])
  assert disk[0][42+129]==127 and disk[0][-2:]==bytes([1,10]),disk
  kicks=[(t,v) for t,n,v in pulses if n==36]
  assert len(kicks)==6 and kicks[-1][1]==127 and 1874<=kicks[4][0]-kicks[0][0]<=1876,kicks
  print('PASS RD-6 mouse accent, preset fill, copy, A/B chain, short bar, exit save')
  return
 if drums:
  assert len(disk)==2 and disk[0][:4]==b'RD61' and disk[1][:4]==b'MThd',disk
  assert disk[0][18:20]==bytes([2,1]) and disk[0][27]==60
  assert disk[0][42]==90 and disk[0][42+32+1]==109,disk[0]
  assert bytes([0x9f,64,81]) in disk[1] and bytes([153,36,90]) not in disk[1]
  kicks=[t for t,n,v in pulses if (n,v)==(36,90)]
  assert len(kicks)==2 and 1999<=kicks[1]-kicks[0]<=2001,pulses
  assert (242,36,97) in pulses and all(t<2650 for t,n,v in pulses),pulses
  clicks=[(t,v) for (t,p,v),(_,q,r) in zip(fm[1:],fm) if p==0x389 and r==0xb0 and v]
  assert len(clicks)==8 and clicks[0][1]!=clicks[1][1] and clicks[5][0]>=3100,clicks
  assert fm[-1][2]==0 and fm[-1][0]<4320
  print('PASS RD-6 grid, learn, recording, loop, save/load, FM accent and isolated take')
  return
 if graphics:
  if graphics=='missing':
   assert not banks
   print('PASS no VESA, text mode restored')
   return
  assert banks==set(range(0,49,4)),banks
  assert len(disk)==1 and bytes.fromhex('8374903d50856e803d00') in disk[0],disk[0].hex()
  print('PASS VBE enumeration, bank granularity, note drag, trim, insert/undo and save')
  return
 if devices=='all':
  assert [len(d) for d in disk[1:]]==[139,52]
  assert disk[0][:4]==b'MThd' and disk[1][0]==240 and disk[1][-1]==247
  assert sum(disk[1][9:-1])%128==0 and disk[2][:4] in (b'DUO1',b'TRI1')
  print('PASS exit writes take, edited FB-01 SysEx and applied routing')
  return
 if devices=='reload':
  assert bytes.fromhex('be0058') not in out
  print('PASS restart restores profile and patch without sending program or SysEx')
  return
 if devices:
  for msg in ('f0437500180403f7f0437500180514f7','be0058be2040ce07','b00000b02000c010','f041104212401002103ef7'):
   assert bytes.fromhex(msg) in out,(msg,out.hex())
  assert b'Pads=001' in iniFiles['STUDIO.INI'] and b'Pads=000' in iniFiles['STUDIO.OLD']
  assert len(disk)==1
  print('PASS device profiles, Axiom selection, range rejection, save retry and exit')
  return
 if score:
  assert bytes.fromhex('b00002b02003c010') in out
  assert bytes.fromhex('b00b64b0407f903c50803c00b04000') in out
  assert len(disk)==1
  assert bytes.fromhex('b00b6500b0407f009140500a903d51836a81400014803d00') in disk[0]
  assert bytes.fromhex('903c50') not in disk[0]
  print('PASS linked score, gate, paired edits, ghost isolation, chase, CC and save')
  return
 if baseline:
  assert len(disk)==1 and bytes.fromhex('9f3c50') in disk[0]
  assert bytes.fromhex('9f3970') not in disk[0] and bytes.fromhex('9f3970') in out
  assert bytes.fromhex('be0057') not in out
  assert bytes.fromhex('f041104212401e020e') in out
  print('PASS event undo, overdub undo, DUO playback, TRIO cancel and save')
  return
 if features:
  assert len(disk)==1
  mid=disk[0]
  assert [mid.index(bytes.fromhex(h)) for h in ['9f3c50','992460','892400','8f3c00']]==sorted(mid.index(bytes.fromhex(h)) for h in ['9f3c50','992460','892400','8f3c00'])
  assert bytes.fromhex('be0101') in out and bytes.fromhex('be0057be2040ce00') in out
  assert out.count(bytes.fromhex('992460'))>=3
  print('PASS editor, pads, MMC, overdub merge, collision, GAIA, loop and CC stop')
  return
 if fkeys:
  assert out.count(bytes.fromhex('9f3c60'))==2
  assert out.count(bytes.fromhex('9f3c40'))==2
  assert bytes.fromhex('8f3c00') in out
  print('F1-F12 PASS - enhanced BIOS, guide click, record, save, reload, playback and panic')
  return
 if roll:
  assert not any(b&0xf0==0x90 for b in out)
  print('ROLL PASS - mouse, boundary, filter, zoom and return')
  return
 if duo:
  packets=re.findall(rb'\xf0[^\xf7]*\xf7',out)
  for msg in packets:
   if msg[1]==65:assert len(msg)==11 and sum(msg[5:-1])%128==0
  for packet in ('f0437500180101f7','f0437500180406f7','f0437500180501f7',
                 'f0437500180003f7','f0437500190100f7','f0437500190514f7',
                 'f041104212401f02100ff7','f043750018010ff7','f0437500180008f7'):
   assert bytes.fromhex(packet) in packets,packet
  assert bytes.fromhex('4110421240101501') in out
  assert bytes.fromhex('4110421240120210') in out
  assert bytes.fromhex('4110421240120201') in out
  assert bytes.fromhex('913c40913d40903c40903d40c200') in out
  assert bytes.fromhex('c900993c40') in out
  assert bytes.fromhex('813c00') in out and bytes.fromhex('893c00') in out
  assert len(disk)==1 and disk[0][:4]==b'TRI1'
  assert bytes.fromhex('f041104212401e021010f7') in packets
  assert bytes.fromhex('be0057be2040ce00') in out
  print('TRIO PASS - priority, preset validation, channel swap, drums, GAIA setup, release and restore')
  return
 if trio:
  packets=re.findall(rb'\xf0[^\xf7]*\xf7',out)
  for msg in packets:
   if msg[1]==65:assert len(msg)==11 and sum(msg[5:-1])%128==0
  # SC-55 part 15 off before the GAIA patch select and notes.
  assert out.index(bytes.fromhex('f041104212401e021010f7'))<out.index(bytes.fromhex('be0057be2040ce00'))<out.index(bytes.fromhex('9e3c40'))
  assert bytes.fromhex('9e3d40') in out and bytes.fromhex('c050') not in out
  # No FB-01 instrument is assigned channel 15; organ still gets one.
  assert not any(len(m)==8 and m[1]==0x43 and m[5]==1 and m[6]==14 for m in packets)
  assert any(len(m)==8 and m[1]==0x43 and m[5]==1 and m[6]==1 for m in packets)
  print('GAIA PASS - autoplan lead, bank select, no GAIA GS writes, SC part 15 off, restore')
  return
 assert bytes.fromhex('9f357f') not in out and bytes.fromhex('9f367e') in out
 assert bytes.fromhex('f0437500184c030df7') in out,out.hex()
 assert out.count(bytes.fromhex('9f3c509f3e51df30bf0145'))==(1 if multi else 2),out.hex()
 assert disk[0][:4]==b'MThd' and int.from_bytes(disk[0][18:22],'big')==len(disk[0])-22
 assert len(disk[1])==139 and disk[1][33:35]==bytes([3,13]) and sum(disk[1][9:-1])%128==0
 print(hex(base),'PASS',disk[0].hex())
verify(0x240,drums=True)
verify(0x240,drums='chain')
for base in [0x220,0x240]:verify(base)

verify(0x240,True)

# Repeat the multi-track case through the single Yamaha audition channel.
verify(0x240,True,True)

verify(0x240,duo=True)

verify(0x240,trio=True)

verify(0x240,roll=True)

verify(0x240,fkeys=True)

verify(0x240,features=True)

verify(0x240,baseline=True)

verify(0x240,score=True)

verify(0x240,devices=True)
verify(0x240,devices='reload')
verify(0x240,devices='all')
verify(0x240,graphics=True)
verify(0x240,graphics='missing')
