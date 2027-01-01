import runpy; pack=runpy.run_path("PACKVGA.PY")["pack"]
# Compact text templates and value descriptors for the DOS inspector.
from pathlib import Path
out=[]
def put(x,y,s,c=7):
 assert 0<=x and x+len(s)<=80,(x,y,s)
 for i,ch in enumerate(s):screen[2*(80*y+x+i):2*(80*y+x+i)+2]=bytes([ord(ch),c])
# Record the destination byte offset and the source bit field. Dashes
# remain visible until the corresponding SysEx reply passes
# validation.
def val(x,y,a,m=255,b=0,t=0):
 # 0 decimal, 1 one-based, 2 signed, 3 hex, 4 scaling type,
 # 5 octave, 6 name char, 7 boolean, 8 mono, 9 controller, 10 key mode
 fields.append((160*y+2*x,a,m,b,t))
 put(x,y,'-'*(1 if t==6 else 2 if t==3 else 4 if t in (2,5,8,9,10) else 3),15)
def name(x,y,n):
 for i in range(n):val(x+i,y,i,t=6)
def band(y,s):
 put(0,y,' '*80,0x17);put(2,y,s,0x1b)
# Pages 0 and 1 share the voice image. Page 2 reads a separate
# configuration image with eight 16-byte instrument blocks at offset
# 32.
for p in range(3):
 screen=bytearray(b' \x07'*2000);fields=[]
 band(0,'MIDI STUDIO 1.7    /    YAMAHA FB-01                         READ ONLY')
 band(2,'');put(0,24,' '*80,0x30)
 for i,(x,s) in enumerate([(2,' 1  Voice '),(14,' 2  Operators '),(30,' 3  Config '),(44,' 4  SH-01 ')]):put(x,2,s,0x30 if p==i else 0x1f)
 put(53,2,'System',11);put(67,2,'Part',11)
 band(22,'Voice                     Configuration')
 for x,s in [(2,' G  Refresh '),(16,' -  Prev part '),(32,' +  Next part '),(48,' Tab  Page '),(61,' V / Esc  Back ')]:put(x,24,s,0x30)
 if p==0:
  band(4,'VOICE');name(11,4,7)
  rows=[('Algorithm',12,7,0,1),('Feedback',12,7,3,0),('Transpose',15,255,0,2),('User code',7,255,0,0),('Left out bit',12,1,7,7),('Right out bit',12,1,6,7),
  ('LFO speed',8,255,0,0),('Waveform',14,3,5,0),('Load LFO',9,1,7,7),('Key sync',10,1,7,7),('AM depth',9,127,0,0),('PM depth',10,127,0,0),
  ('AM sensitivity',13,3,0,0),('PM sensitivity',13,7,4,0),('Key mode',58,1,7,8),('Portamento',58,127,0,0),('Bend range',59,15,0,0),('PM source',59,7,4,9)]
  for i,(s,*f) in enumerate(rows):
   x=2+26*(i//6);y=6+i%6;put(x,y,s);val(x+17,y,*f)
  band(13,'VOICE DATA   /   64 bytes in hexadecimal')
  for i in range(64):
   y=15+i//16
   if i%16==0:put(3,y,'%02X'%i,11)
   val(10+4*(i%16),y,i,t=3)
  put(2,20,'Transpose in semitones. Waveform and user code use Yamaha values.',8)
 if p==1:
  band(4,'OPERATOR');name(15,4,7)
  for i in range(4):put(33+12*i,4,'OP '+str(i+1),0x1f)
  for j,(s,a,m,b,t) in enumerate([('Enabled',-1,1,0,7),('Total level',0,127,0,0),('Level adjust',2,15,0,0),('Velocity / level',1,7,4,0),('Key scaling type',1,1,7,4),('Key scaling depth',2,15,4,0),('Rate scaling',4,3,6,0),('Multiple',3,15,0,0),('Detune 1',3,7,4,0),('Detune 2',6,3,6,0),('AM enable',5,1,7,7),('Velocity / attack',5,3,5,0),('Attack rate',4,31,0,0),('Decay 1 rate',5,31,0,0),('Decay 2 rate',6,31,0,0),('Sustain level',7,15,4,0),('Release rate',7,15,0,0)]):
   put(2,5+j,s,11 if j in (0,7,12) else 7)
   for i in range(4):val(33+12*i,5+j,11 if a<0 else 40-8*i+a,m,6-i if a<0 else b,t)
 if p==2:
  band(4,'CONFIG');name(11,4,8)
  for x,s,a,t in [(22,'Combine',8,7),(36,'Rate',9,0),(46,'AM',10,0),(54,'PM',11,0),(62,'Wave',12,0),(72,'KC',13,10)]:
   put(x,4,s,0x1b);val(x+len(s)+1,4,a,t=t)
  put(2,6,'INSTRUMENT',11)
  for i in range(8):put(21+i*7,6,'# '+str(i+1),11)
  for j,s in enumerate(['Notes','MIDI channel','High key','Low key','Voice bank','Voice number','Detune code','Octave','Output level','Pan','LFO enable','Portamento','Bend range','Key mode','PM source']):
   put(2,7+j,s)
   for i in range(8):val(21+7*i,7+j,32+16*i+j,t={1:1,4:1,5:1,7:5,10:7,13:8,14:9}.get(j,0))
 Path('PAGE%d.BIN'%p).write_bytes(pack(screen))
 out.extend(['page%d incbin "PAGE%d.BIN"'%(p,p),'map%d:'%p])
 for pos,*f in fields:out.extend([' dw '+str(pos),' db '+','.join(map(str,f))])
 # A zero destination offset ends the map. Keep the top-left cell free
 # of dynamic values.
 out.append(' dw 0')
Path('MAPS.INC').write_text('\n'.join(out)+'\n')

