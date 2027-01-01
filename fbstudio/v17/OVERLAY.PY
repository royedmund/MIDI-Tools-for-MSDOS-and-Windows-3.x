"""Build the A4 function-key overlay with Python 3 and ReportLab.
Optional argument is the measured centre-to-centre key pitch in mm.
Example on a modern host: python OVERLAY.PY 19.05
"""
import sys
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.pagesizes import A4, landscape
from reportlab.lib.units import mm
from reportlab.lib.colors import HexColor

pitch = float(sys.argv[1]) if len(sys.argv)>1 else 19.05
if not 16 <= pitch <= 20.5:
    raise SystemExit("Choose a pitch from 16 to 20.5 mm")
gap = 8
left = (297 - (12*pitch + 2*gap))/2
ink, grey, blue, teal, red = '#11203B','#45556C','#14409D','#006965','#AE243F'
white = '#FFFFFF'
sheet = Canvas('FKEYS.PDF', pagesize=landscape(A4), invariant=1)
sheet.setTitle('Studio 1.7  /  DOS function-key overlay')
sheet.setAuthor('Studio')
def label(x,y,s,size=10,colour=ink,font='Helvetica',align='left'):
    sheet.setFillColor(HexColor(colour))
    sheet.setFont(font,size)
    method={'left':sheet.drawString,'right':sheet.drawRightString,'centre':sheet.drawCentredString}
    method[align](x*mm,y*mm,s)
def line(x,y,x2,y2,colour=grey,width=.55):
    sheet.setLineWidth(width)
    sheet.setStrokeColor(HexColor(colour))
    sheet.line(x*mm,y*mm,x2*mm,y2*mm)
def box(x,y,w,h,colour):
    sheet.setFillColor(HexColor(colour))
    sheet.rect(x*mm,y*mm,w*mm,h*mm,fill=1,stroke=0)
keys=[('Guide','?'),('Load','L'),('Save','W'),('Config','C'),
      ('Play','SPACE'),('Stop','S'),('Record','R'),('Test note','T'),
      ('Channels','M'),('Piano roll','K'),('FB-01 view','V'),('Panic','P')]
bold='Helvetica-Bold'
mono='Courier-Bold'
label(left,192,'STUDIO      /    MS-DOS    /    1.7',11,blue,mono)
label(left,178,'Function-key overlay',26,ink,bold)
label(297-left,193,'A4   /   LANDSCAPE   /   100%',10,grey,mono,'right')
label(297-left,181,'Print at actual size. Turn off Fit to page.',11,ink,bold,'right')
label(297-left,175,'Cut out either set and align each group above four keys.',10,grey,'Helvetica','right')
line(left,169,297-left,169,ink,1)
for y,colour in [(127,True),(78,False)]:
    label(left,y+32,'01   COLOUR' if colour else '02   BLACK AND WHITE',10,ink,mono)
    label(297-left,y+32,'F1 - F4     /     F5 - F8     /     F9 - F12',9,grey,mono,'right')
    for group in range(3):
        x=left+group*(4*pitch+gap)
        w=4*pitch
        for i in range(4):
            n=group*4+i
            title,key=keys[n]
            xx=x+i*pitch
            bg=[blue,teal,ink][group]
            if n in [6,11]:bg=red
            if not colour:bg='#000000' if n in [6,11] else white
            fg=white if bg!=white else '#000000'
            box(xx,y,pitch,26,bg)
            if i:line(xx,y+1.5,xx,y+24.5,white if colour else '#000000',.45)
            mid=xx+pitch/2
            label(mid,y+18.5,'F'+str(n+1),15,fg,bold,'centre')
            size=10
            while sheet.stringWidth(title,bold,size)>(pitch-1.8)*mm:size-=.25
            label(mid,y+11,title,size,fg,bold,'centre')
            label(mid,y+4,key,9,fg,mono,'centre')
        for a,b,c,d in [(x,y,x+w,y),(x,y+26,x+w,y+26),(x,y,x,y+26),(x+w,y,x+w,y+26)]:
            line(a,b,c,d,ink)
        # Cut marks sit outside each group to avoid obscuring a label.
        for px,dx in [(x,-1),(x+w,1)]:
            for py,dy in [(y,-1),(y+26,1)]:
                line(px+dx*.6,py,px+dx*2.3,py)
                line(px,py+dy*.6,px,py+dy*2.3)
line(left,68,297-left,68,ink,1)
label(left,58,'USING THE KEYS',10,blue,mono)
for i,s in enumerate(['F1 opens the clickable guide. F1 or Esc returns to your screen.',
                    'In the file browser F5 refreshes the folder.',
                    'In Configuration F2 recalls a preset and F3 saves a preset.',
                    'Use F6 to stop. F12 or P releases notes and centres pitch bend.',
                    'On a ten-key function row use V for the viewer and P for Panic.']):
    label(left,49-i*7,s,10,ink)
x=297-left-88
label(x,58,'CHECK THE SCALE',10,blue,mono)
label(x,49,'The line below should measure 50 mm.',10)
line(x,40,x+50,40,ink,1)
for i in range(6):line(x+i*10,38,x+i*10,42,ink,1)
label(x,30,'Key spacing   %.2f mm centre to centre'%pitch,10,ink,bold)
label(x,22,'For a different spacing, rebuild with OVERLAY.PY.',9,grey)
sheet.showPage()
keys=[('Event list','E'),('Roll','K'),('Lane','L'),('Grid','Q'),
      ('Focus','F'),('Stop','S'),('Preview','A'),('Undo','U'),
      ('Insert','I'),('Mono','B'),('Graphic','G'),('Panic','STOP')]
label(left,192,'STUDIO      /    MS-DOS    /    1.7',11,blue,mono)
label(left,178,'Score editor overlay',26,ink,bold)
label(297-left,193,'A4   /   LANDSCAPE   /   100%',10,grey,mono,'right')
label(297-left,181,'Print at actual size. Turn off Fit to page.',11,ink,bold,'right')
label(297-left,175,'Cut out either set and align each group above four keys.',10,grey,'Helvetica','right')
line(left,169,297-left,169,ink,1)
for y,colour in [(127,True),(78,False)]:
    label(left,y+32,'01   COLOUR' if colour else '02   BLACK AND WHITE',10,ink,mono)
    label(297-left,y+32,'F1 - F4     /     F5 - F8     /     F9 - F12',9,grey,mono,'right')
    for group in range(3):
        x=left+group*(4*pitch+gap)
        w=4*pitch
        for i in range(4):
            n=group*4+i
            title,key=keys[n]
            xx=x+i*pitch
            bg=[blue,teal,ink][group]
            if n in [6,11]:bg=red
            if not colour:bg='#000000' if n in [6,11] else white
            fg=white if bg!=white else '#000000'
            box(xx,y,pitch,26,bg)
            if i:line(xx,y+1.5,xx,y+24.5,white if colour else '#000000',.45)
            mid=xx+pitch/2
            label(mid,y+18.5,'F'+str(n+1),15,fg,bold,'centre')
            size=10
            while sheet.stringWidth(title,bold,size)>(pitch-1.8)*mm:size-=.25
            label(mid,y+11,title,size,fg,bold,'centre')
            label(mid,y+4,key,9,fg,mono,'centre')
        for a,b,c,d in [(x,y,x+w,y),(x,y+26,x+w,y+26),(x,y,x,y+26),(x+w,y,x+w,y+26)]:
            line(a,b,c,d,ink)
        # Cut marks sit outside each group to avoid obscuring a label.
        for px,dx in [(x,-1),(x+w,1)]:
            for py,dy in [(y,-1),(y+26,1)]:
                line(px+dx*.6,py,px+dx*2.3,py)
                line(px,py+dy*.6,px,py+dy*2.3)
line(left,68,297-left,68,ink,1)
label(left,58,'USING THE KEYS',10,blue,mono)
for i,s in enumerate(['In the raw event editor F1 returns to Score.',
                    'Tab changes part. Left and right select events.',
                    'Up and down transpose paired notes. D deletes a pair.',
                    'Comma and period move the pair. Brackets trim the gate.',
                    'Esc returns to Studio. W saves a new MIDI file there.']):
    label(left,49-i*7,s,10,ink)
x=297-left-88
label(x,58,'CHECK THE SCALE',10,blue,mono)
label(x,49,'The line below should measure 50 mm.',10)
line(x,40,x+50,40,ink,1)
for i in range(6):line(x+i*10,38,x+i*10,42,ink,1)
label(x,30,'Key spacing   %.2f mm centre to centre'%pitch,10,ink,bold)
label(x,22,'For a different spacing, rebuild with OVERLAY.PY.',9,grey)
sheet.showPage()
sheet.save()
