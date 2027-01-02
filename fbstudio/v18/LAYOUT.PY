import runpy; pack=runpy.run_path("PACKVGA.PY")["pack"]
# Generate CP437 screen, field metadata and button hit regions.
from pathlib import Path
screen=bytearray(b' \x07'*2000)
fields=[]; buttons=[]
# Use zero-based text cells. Each character is followed by its VGA
# colour attribute in the same order used by B800h video memory.
def put(x,y,s,c=7):
 assert x+len(s)<=80,(x,y,s)
 for i,b in enumerate(s.encode('cp437')):
  a=2*(y*80+x+i);screen[a:a+2]=bytes([b,c])
def bar(y,c,x=0,n=80):put(x,y,' '*n,c)
# The right edge is exclusive. Both a mouse click and the matching
# keyboard shortcut enter the same action handler.
def button(x,y,s,k,c=0x1f):
 put(x,y,s,c);buttons.append([x,y,x+len(s),ord(k)])
# The byte offset is relative to voice. The last four selectors occupy
# offsets 64 to 67. The bias converts stored values to screen numbers.
def field(x,y,addr,mask,shift,offset=0):
 fields.append([x,y,addr,mask,shift,offset]);put(x,y,' - 000 + ',0x17)
bar(0,0x1f);put(2,0,'MIDI STUDIO',0x1f);put(15,0, '1.8  /   FB-01 + SC-55 + SH-01',0x1b);put(49,0,'SB MIDI    h',0x1f);put(65,0,'MOUSE',0x1f)
for x,title in [(2,'SYSTEM'),(21,'PART'),(40,'NOTE CH'),(59,'SLOT')]:
 put(x,2,title,11);field(x+9,2,64+len(fields),[15,7,15,98][len(fields)],0,1)
bar(4,0x18);put(2,4,'VOICE',0x1f);put(21,4,'EDIT BUFFER',0x1b)
button(46,4,' G  Get voice ','g',0x30);button(62,4,' T  Test note ','t',0x70)
for i,(s,a,m,b,o) in enumerate([('Algorithm',12,7,0,1),('Feedback',12,7,3,0),('LFO rate',8,255,0,0),('Wave',14,3,5,0),('AM depth',9,127,0,0),('PM depth',10,127,0,0),('AM sens',13,3,0,0),('PM sens',13,7,4,0)]):
 x=2+19*(i%4);y=6+2*(i//4);put(x,y,s,15);field(x+9,y,a,m,b,o)
put(2,10,'OPERATOR',11)
cols=[(' TL',0,127,0),('MULT',3,15,0),(' ATK',4,31,0),(' D1R',5,31,0),(' D2R',6,31,0),('  SL',7,15,4),(' REL',7,15,0)]
for j,(s,d,m,b) in enumerate(cols):put(12+10*j,10,s,11)
# The Yamaha packet stores operator 4 first. Display operator 1 at the
# top by walking the four eight-byte blocks backwards.
for i in range(4):
 put(3,11+i,'OP '+str(i+1),15)
 for j,(s,d,m,b) in enumerate(cols):field(10+10*j,11+i,40-8*i+d,m,b)
bar(16,0x17);put(2,16,'TAKE',0x1f);put(21,16,'EVENTS',0x1b);put(41,16,'MIDI IN',0x1b);put(63,16,'            ',0x1f)
for x,label,k,c in [(2,' R  Record ','r',0x4f),(15,' Space  Play ',' ',0x30),(30,' S  Stop ','s',0x70),(41,' W  Save ','w',0x1f),(52,' L  Load ','l',0x1f),(63,' P  Panic ','p',0x4f)]:button(x,18,label,k,c)
put(2,14+1,'RX bytes        Notes        Last        ',11)
button(45,15,' Z  Clear RX ','z',0x17)
button(60,15,' I  Input test ','i',0x17)
button(2,20,' M  Channels ','m',0x30)
button(17,20,' F  Route ','f',0x1f)
button(29,20,' C  Configure ','c',0x1f)
button(45,20,' K  Piano roll ','k',0x30)
button(62,20,' F1  Key guide ','?',0x70)
bar(23,0x30)
button(2,23,' A  Axiom ','a',0x30)
button(17,23,' E  Events ','e',0x30)
button(32,23,' O  Overdub ','o',0x30)
button(48,23,' J  Loop ','j',0x30)
button(63,23,' 4  GAIA ','4',0x30)
bar(21,0x17)
button(1,21,' U Undo ','u',0x1f)
button(9,21,' N Score ','n',0x30)
put(18,21,'ROUTE',0x1b)
put(39,21,'PADS',0x1b)
put(59,21,'REMOTE',0x1b)
bar(22,0x17);button(2,24,' D  Drums  ','d',0x30);button(15,24,' H Graph roll ','h',0x30);button(50,24,' V  View ','v',0x30);button(31,24,' X  Export voice ', 'x',0x1f);button(65,24,' Esc  Exit ',chr(27))
Path('PANEL.BIN').write_bytes(pack(screen))
Path('PANEL.INC').write_text('fields:\n'+''.join(' db '+','.join(map(str,row))+'\n' for row in fields)+'buttons:\n'+''.join(' db '+','.join(map(str,row))+'\n' for row in buttons)+' db 255\n')

# F1 guide. The same key order is used by the printable overlay.
screen=bytearray(b' \x07'*2000)
bar(0,0x1f)
put(2,0,'STUDIO      /    FUNCTION KEYS',0x1f)
put(59,0,'MS-DOS    /    1.8',0x1b)
keys=[('Guide','?'),('Load','L'),('Save','W'),('Configure','C'),
      ('Play','Space'),('Stop','S'),('Record','R'),('Test note','T'),
      ('Channels','M'),('Piano roll','K'),('FB-01 view','V'),('Panic','P')]
for group,title in enumerate(['SETUP','TRANSPORT','VIEWS AND PANIC']):
 y=2+group*6
 put(2,y,title,11)
 put(19,y,'\u2500'*58,8)
 for col in range(4):
  i=group*4+col
  x=2+col*19
  colour=[0x1f,0x30,0x1f][group]
  if i in (6,11):colour=0x4f
  if i==5:colour=0x70
  for row in range(3):bar(y+2+row,colour,x,18)
  title,shortcut=keys[i]
  put(x+1,y+2,'F'+str(i+1),colour)
  put(x+17-len(shortcut),y+2,shortcut,colour)
  put(x+1,y+4,title,colour)
bar(23,0x17)
put(2,23,'F1 / Esc  Back       Left click  Select       Right click  Back',0x1f)
put(2,21,'D  RD-6 editor + Sound Blaster click       B  Start / cancel pattern loop',11)
Path('FKEYS.BIN').write_bytes(pack(screen))

