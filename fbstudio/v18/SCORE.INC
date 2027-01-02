; N opens a stopped, source-focused score. ES is VGA while drawing.
; edsel is shared with E. scpart is a zero-based SOURCE, never the
; physical MIDI output from C. A channel change only changes focus.
scvalid db 0
scpart db 0
scgrid db 0
scmono db 0
scghost db 1
scflat db 0
scroll db 0
sclane db 0
scopts db 255,11,64,254,1,7,10
scnames dw scVel,scExpr,scPed,scPgm,scMod,scVol,scPan
scVel db 'Velocity',0
scExpr db 'CC11 Exp',0
scPed db 'CC64 Ped',0
scPgm db 'Program',0
scMod db 'CC01 Mod',0
scVol db 'CC07 Vol',0
scPan db 'CC10 Pan',0
sctitle db 'MIDI STUDIO 1.8    /    SCORE   IN      OUT       ',0
scbar db 'Quarter             Grid             View             Focus',0
scfree db 'Free',0
sc16 db '1/16',0
sc8 db '1/8',0
sctrip db '1/8T',0
scstaff db 'Staff',0
scpitch db 'Roll',0
scdrum db 'Drums',0
scsolo db 'Solo',0
scdim db 'Ghost',0
scfoot db 'Tab Part   L Lane   K Roll   E List   Q Grid   F Focus   B Mono   Esc Back',0
schelp db 'L/R select     +/- value   Up/Dn pitch   [ ] gate   , . move   D del   U undo',0
scinfo db 'Time             ms   K     Value             Gate            ms   ',0
sccontrol db 'Time             ms           Value                          Event',0
sclegend db 'A Preview   H Chase (FILE)   X #/b   I Insert   G Graphic roll',0
scfallback db 'Display map too large. Using 120 BPM. Original event times retained.',0
scempty db 'No notes. Press E then I to insert on NOTE CH.',0
scnone db 'No events on this lane. L changes lane. Tab changes source.',0
scwarn dw 0
scpage dd 0
scindex dw 0
scrow dw 0
sccol dw 0
sctop dw 0
scselkey db 0
scpass db 0
sckeys db 'C C#D D#E F F#G G#A A#B '
scsteps db 0,0,1,1,2,3,3,4,4,5,5,6
scletters db 'CDEFGAB'
scfromroll:
 cmp byte [mode],0
 jne main
 mov byte [roll],0
 mov byte [mactive],0
 mov byte [extra],3
 mov byte [sclane],0
 mov ax,[rfilter]
 dec ax
 mov [scpart],al
 xor si,si
.seek:
 cmp si,[count]
 jae scfirst
 mov di,si
 call getevent
 mov eax,[di]
 cmp eax,[rbase]
 jb .skip
 call scmatch
 jnc scchoose
.skip:
 inc si
 jmp .seek
scopen:
 cmp byte [waiting],0
 jne main
 call silence
 mov byte [extra],3
 cmp byte [scvalid],0
 jne scsync
 mov byte [sclane],0
 mov byte [scpart],255
scfirst:
 xor si,si
 jmp scforward
scfromevent:
 mov byte [extra],3
 mov byte [sclane],0
 mov si,[edsel]
 cmp si,[count]
 jae scfirst
 mov di,si
 call getevent
 mov al,[di+4]
 mov ah,al
 and al,15
 mov [scpart],al
 and ah,0f0h
 cmp byte [graph],0
 jne .note
 cmp ah,0c0h
 jne .cc
 mov byte [sclane],3
 jmp scchoose
.cc:
 cmp ah,0b0h
 jne .note
 mov al,[di+5]
 mov bx,1
.find:
 cmp al,[scopts+bx]
 je .lane
 inc bx
 cmp bx,7
 jb .find
 jmp .note
.lane:
 mov [sclane],bl
 jmp scchoose
.note:
 cmp ah,80h
 je .release
 cmp ah,90h
 jne scsync
 cmp byte [di+6],0
 jne scchoose
.release:
 ; A release maps to the note that owns it, when present.
 mov bx,si
 inc bx
 push fs
 call rseg
 xor di,di
.pair:
 cmp di,si
 jae .unpaired
 mov bp,di
 shl bp,1
 cmp [fs:bp],bx
 je .paired
 inc di
 jmp .pair
.paired:
 mov [edsel],di
.unpaired:
 pop fs
scsync:
 mov si,[edsel]
scforward:
 cmp si,[count]
 jae .back
 mov di,si
 call getevent
 call scmatch
 jnc scchoose
 inc si
 jmp scforward
.back:
 mov si,[count]
scback:
 test si,si
 jz scblank
 dec si
 mov di,si
 call getevent
 call scmatch
 jc scback
scchoose:
 mov [edsel],si
 mov di,si
 call getevent
 mov al,[di+4]
 and al,15
 mov [scpart],al
 mov byte [scvalid],1
 jmp xpaint
scblank:
 mov byte [scvalid],0
 jmp xpaint

; CF clear for a member of the active lane and source. 255 means
; any source during the initial search only.
scmatch:
 mov al,[di+4]
 mov ah,al
 and al,15
 cmp byte [scpart],255
 je .type
 cmp al,[scpart]
 jne .no
.type:
 and ah,0f0h
 movzx bx,byte [sclane]
 test bx,bx
 jz .note
 cmp bx,3
 je .program
 cmp ah,0b0h
 jne .no
 mov al,[di+5]
 cmp al,[scopts+bx]
 je .yes
 jmp .no
.program:
 cmp ah,0c0h
 je .yes
 jmp .no
.note:
 cmp ah,90h
 jne .no
 cmp byte [di+6],0
 je .no
.yes:
 clc
 ret
.no:
 stc
 ret

sckey:
 mov word [scwarn],0
 cmp al,9
 je scnextpart
 cmp ah,4dh
 je .next
 cmp ah,4bh
 je .prev
 cmp ah,48h
 je scup
 cmp ah,50h
 je scdown
 cmp al,'['
 je scshort
 cmp al,']'
 je sclong
 cmp al,','
 je scearly
 cmp al,'.'
 je sclate
 or al,32
 cmp al,'g'
 je pfromscore
 cmp al,'n'
 je xleave
 cmp al,'e'
 je sclist
 cmp al,'u'
 je undo
 cmp al,'k'
 je .roll
 cmp al,'f'
 je .ghost
 cmp al,'b'
 je .mono
 cmp al,'x'
 je .flat
 cmp al,'q'
 je .grid
 cmp al,'l'
 je .lane
 cmp byte [scvalid],0
 je main
 cmp al,'i'
 je scadd
 cmp al,'a'
 je scpreview
 cmp al,'h'
 je scchase
 cmp al,'d'
 je scdelete
 cmp al,'+'
 je scinc
 cmp al,'='
 je scinc
 cmp al,'-'
 je scdec
 jmp main
.next:
 mov si,[edsel]
 inc si
 jmp scforward
.prev:
 mov si,[edsel]
 test si,si
 jz main
 mov bp,si
.again:
 dec si
 mov di,si
 call getevent
 call scmatch
 jnc scchoose
 test si,si
 jnz .again
 jmp main
.roll:
 xor byte [scroll],1
 jmp xpaint
.ghost:
 xor byte [scghost],1
 jmp xpaint
.mono:
 xor byte [scmono],1
 jmp xpaint
.flat:
 xor byte [scflat],1
 jmp xpaint
.grid:
 mov al,[scgrid]
 mov ah,12
 test al,al
 jz .set
 mov ah,24
 cmp al,12
 je .set
 mov ah,16
 cmp al,24
 je .set
 xor ah,ah
.set:
 mov [scgrid],ah
 jmp xpaint
.lane:
 inc byte [sclane]
 cmp byte [sclane],7
 jb scsync
 mov byte [sclane],0
 jmp scsync
scnextpart:
 ; Start near the same time and skip channels without notes.
 mov byte [sclane],0
 mov cx,16
.try:
 inc byte [scpart]
 and byte [scpart],15
 mov si,[edsel]
 cmp si,[count]
 jae .prior
.forward:
 mov di,si
 call getevent
 call scmatch
 jnc scchoose
 inc si
 cmp si,[count]
 jb .forward
.prior:
 mov si,[edsel]
 cmp si,[count]
 jb .scan
 mov si,[count]
.scan:
 test si,si
 jz .other
 dec si
 mov di,si
 call getevent
 call scmatch
 jnc scchoose
 jmp .scan
.other:
 loop .try
 jmp scblank
sclist:
 mov byte [extra],1
 jmp edbound
scundo:
 cmp word [count],0
 je scblank
 jmp scsync

; A cell holds index+1. Ghosts never receive a hit target.
scmouse:
 cmp dx,24
 jne .body
 cmp cx,13
 jb scnextpart
 mov al,'l'
 cmp cx,22
 jb .key
 mov al,'k'
 cmp cx,31
 jb .key
 mov al,'e'
 cmp cx,40
 jb .key
 mov al,'q'
 cmp cx,49
 jb .key
 mov al,'f'
 cmp cx,59
 jb .key
 mov al,'b'
 cmp cx,68
 jae xleave
.key:
 xor ah,ah
 jmp sckey
.body:
 imul bx,dx,80
 add bx,cx
 shl bx,1
 cmp bx,4000
 jae main
 mov si,[rbuffer+bx]
 test si,si
 jz main
 dec si
 cmp dx,17
 jae scchoose
 mov byte [sclane],0
 jmp scchoose

; Convert pitch to a diatonic step or a chromatic semitone. AL is
; the pitch, DL the accidental (or space), AX the resulting step.
scstep:
 and ax,127
 mov dl,32
 cmp byte [scroll],0
 jne .end
 cmp byte [scpart],9
 je .end
 mov bl,12
 div bl
 movzx ebx,ah
 movzx ax,al
 imul ax,7
 movzx cx,byte [scsteps+bx]
 add ax,cx
 cmp byte [sckeys+ebx*2+1],32
 je .end
 mov dl,'#'
 cmp byte [scflat],0
 je .end
 inc ax
 mov dl,'b'
.end:
 ret

; Rows 3..15 are the staff, 17..19 the active performance lane.
; Render ghost notes before the focused part and selection last.
scdraw:
 push fs
 call rseg
 push es
 push ds
 pop es
 mov di,rbuffer
 xor ax,ax
 mov cx,2000
 rep stosw
 pop es
 mov ax,1f00h
 mov si,sctitle
 call bartext
 mov ax,3018h
 mov si,scfoot
 call bartext
 mov ax,0716h
 mov si,schelp
 call bartext
 mov ax,0b17h
 mov si,sclegend
 cmp byte [beatbad],0
 je .warn
 mov si,scfallback
.warn:
 cmp word [scwarn],0
 je .text
 mov si,[scwarn]
 mov ah,0eh
.text:
 call bartext
 movzx bx,byte [sclane]
 shl bx,1
 mov si,[scnames+bx]
 mov ax,1b10h
 call bartext
 mov ah,1fh
 mov si,sclabel
 mov di,16*160+28
 call string
 cmp byte [scvalid],0
 jne .active
 mov si,scnone
 cmp byte [scpart],15
 ja .empty
 mov ax,[edsel]
 cmp ax,[count]
 jb .active
.empty:
 cmp word [count],0
 jne .msg
 mov si,scempty
.msg:
 mov ax,0e08h
 call bartext
 jmp scdone
.active:
 mov di,[edsel]
 call getevent
 mov eax,[di]
 mov [sctime],eax
 call beatpos
 xor edx,edx
 mov ecx,192
 div ecx
 imul eax,192
 mov [scpage],eax
 mov al,[di+5]
 cmp byte [sclane],0
 je .anchor
 mov al,[scselkey]
 test al,al
 jnz .anchor
 mov al,60
.anchor:
 mov [scselkey],al
 call scstep
 ; Keep five lines visible. Move the reference by octaves
 ; outside the standard treble and bass ranges.
 cmp byte [scroll],0
 jne .chromatic
 cmp byte [scpart],9
 je .chromatic
 mov bx,37
 cmp ax,35
 jae .raise
 mov bx,18
.raise:
 lea cx,[bx+10]
 cmp ax,cx
 jbe .lower
 add bx,7
 jmp .raise
.lower:
 lea cx,[bx-2]
 cmp ax,cx
 jae .lines
 cmp bx,7
 jb .lines
 sub bx,7
 jmp .lower
.lines:
 mov [scbase],bx
 lea ax,[bx+10]
 jmp .top
.chromatic:
 add ax,6
 cmp ax,127
 jbe .low
 mov ax,127
.low:
 cmp ax,12
 jae .top
 mov ax,12
.top:
 mov [sctop],ax
 mov ax,0b01h
 mov si,scbar
 call bartext
 mov eax,[scpage]
 xor edx,edx
 mov ecx,48
 div ecx
 inc eax
 mov di,160+20
 call scnum
 mov di,160+54
 mov ah,0fh
 mov si,scfree
 cmp byte [scgrid],0
 je .grid
 mov si,sc16
 cmp byte [scgrid],12
 je .grid
 mov si,sc8
 cmp byte [scgrid],24
 je .grid
 mov si,sctrip
.grid:
 call string
 mov di,160+92
 mov si,scpitch
 cmp byte [scroll],0
 jne .view
 mov si,scstaff
 cmp byte [scpart],9
 jne .view
 mov si,scdrum
.view:
 call string
 mov di,160+126
 mov si,scdim
 cmp byte [scghost],0
 jne .focus
 mov si,scsolo
.focus:
 call string
 mov di,76
 movzx ax,byte [scpart]
 inc ax
 mov cx,2
 call decimal
 mov di,96
 movzx bx,byte [scpart]
 mov ax,bx
 cmp byte [native],1
 je .out
 mov al,[channel]
 cmp byte [native],0
 je .out
 mov al,[outch+bx]
.out:
 inc ax
 mov cx,2
 call decimal
 call scstaffdraw
 movzx bx,byte [scpart]
 mov byte [lpg+bx],0
 mov byte [scpass],0
 cmp byte [scghost],0
 jne .pass
 inc byte [scpass]
.pass:
 mov word [scindex],0
.scan:
 mov si,[scindex]
 cmp si,[count]
 jae .nextpass
 mov di,si
 call getevent
 mov al,[di+4]
 and al,15
 cmp al,[scpart]
 sete al
 cmp al,[scpass]
 jne .skip
 cmp byte [scpass],1
 jne .draw
 cmp si,[edsel]
 ja .draw
 mov al,[di+4]
 and al,0f0h
 cmp al,0c0h
 jne .draw
 movzx bx,byte [scpart]
 mov al,[di+5]
 inc al
 mov [lpg+bx],al
.draw:
 call scplot
.skip:
 inc word [scindex]
 jmp .scan
.nextpass:
 inc byte [scpass]
 cmp byte [scpass],2
 jb .pass
 cmp byte [scvalid],0
 jne .selected
 mov ax,0e15h
 mov si,scnone
 call bartext
 jmp scdone
.selected:
 mov si,[edsel]
 mov [scindex],si
 mov di,si
 call getevent
 call scplot
 movzx bx,byte [scpart]
 mov di,110
 call lname
 mov ax,1f15h
 mov si,scinfo
 cmp byte [sclane],0
 je .info
 mov si,sccontrol
.info:
 call bartext
 mov di,21*160+14
 mov eax,[sctime]
 call scnum
 cmp byte [sclane],0
 jne .val
 mov di,21*160+50
 movzx ax,byte [currentEvt+5]
 mov cx,3
 call decimal
.val:
 mov di,21*160+82
 movzx ax,byte [currentEvt+6]
 cmp byte [sclane],3
 jne .value
 mov al,[currentEvt+5]
.value:
 mov cx,3
 call decimal
 mov di,21*160+140
 mov ax,[edsel]
 inc ax
 mov cx,5
 call decimal
 cmp byte [sclane],0
 jne scdone
 call scpair
 jc scdone
 mov eax,[currentEvt]
 sub eax,[sctime]
 mov di,21*160+102
 call scnum
scdone:
 pop fs
 jmp showmouse
scbase dw 0
sctime dd 0
sclabel db 'L cycles velocity, expression, pedal, program, mod, volume, pan',0
; Right aligned unsigned dword in ten cells.
scnum:
 add di,18
 mov ebx,10
.num:
 xor edx,edx
 div ebx
 add dl,48
 mov [es:di],dl
 sub di,2
 test eax,eax
 jnz .num
 ret

scstaffdraw:
 mov word [scrow],0
.row:
 mov ax,[sctop]
 sub ax,[scrow]
 imul di,[scrow],word 160
 add di,3*160+4
 mov dl,7
 cmp byte [scroll],0
 jne .chrom
 cmp byte [scpart],9
 je .chrom
 mov bx,ax
 sub bx,[scbase]
 cmp bx,8
 ja .plain
 test bl,1
 jnz .plain
 push ax
 push di
 add di,16
 mov ax,08c4h
 mov cx,65
 rep stosw
 pop di
 pop ax
 mov dl,15
.plain:
 mov bl,7
 div bl
 movzx bx,ah
 mov cl,[scletters+bx]
 mov ch,dl
 mov [es:di],cx
 test al,al
 jnz .oct
 mov byte [es:di+2],'-'
 add di,2
 mov al,2
.oct:
 add al,'0'-1
 mov ah,dl
 add di,2
 stosw
 jmp .more
.chrom:
 mov cx,3
 call decimal
.more:
 inc word [scrow]
 cmp word [scrow],13
 jb .row
 mov di,2*160+20
 mov cx,5
.line:
 push di
 push cx
 mov ax,08b3h
 mov cx,18
.col:
 cmp di,16*160
 jb .mark
 cmp di,17*160
 jb .advance
.mark:
 mov [es:di],ax
.advance:
 add di,160
 loop .col
 pop cx
 pop di
 add di,32
 loop .line
 ret

; A velocity or CC bar shares its horizontal coordinate with the score.
scplot:
 mov eax,[di]
 call beatpos
 sub eax,[scpage]
 cmp eax,192
 jae .end
 xor dx,dx
 mov bx,3
 div bx
 add ax,10
 shl ax,1
 mov [sccol],ax
 mov ah,8
 cmp byte [scpass],0
 je .attr
 mov ah,0bh
 cmp byte [scpart],9
 jne .mono
 mov ah,0eh
.mono:
 cmp byte [scmono],0
 je .sel
 mov ah,0fh
.sel:
 cmp byte [scpass],2
 jne .attr
 mov ah,4fh
.attr:
 mov [scattr],ah
 cmp byte [scpass],0
 je .head
 call scmatch
 jc .head
 mov al,[currentEvt+6]
 cmp byte [sclane],3
 jne .level
 mov al,[currentEvt+5]
.level:
 ; Multiple chord members can share one column. Clear it first
 ; so the highlighted bar always represents exactly one velocity.
 mov di,[sccol]
 mov word [es:di+17*160],0720h
 mov word [es:di+18*160],0720h
 mov word [es:di+19*160],0720h
 mov word [rbuffer+di+17*160],0
 mov word [rbuffer+di+18*160],0
 mov word [rbuffer+di+19*160],0
 movzx ax,al
 imul ax,6
 shr ax,7
 inc ax
 mov cx,ax
 mov di,19*160
 add di,[sccol]
.meter:
 mov al,0dch
 cmp cx,1
 je .half
 mov al,0dbh
.half:
 call scput
 sub di,160
 sub cx,2
 ja .meter
.head:
 mov al,[currentEvt+4]
 and al,0f0h
 cmp al,90h
 jne .end
 cmp byte [currentEvt+6],0
 je .end
 mov al,[currentEvt+5]
 call scstep
 mov bx,[sctop]
 sub bx,ax
 cmp bx,12
 ja .end
 imul di,bx,160
 add di,3*160
 add di,[sccol]
 cmp dl,32
 je .dot
 mov dh,[scattr]
 mov [es:di-2],dx
.dot:
 mov al,7
 cmp byte [scpart],9
 jne .plot
 mov al,'x'
.plot:
 call scput
 cmp byte [scroll],0
 je .end
 ; Roll tails run to the indexed release or the edge of this page.
 mov bx,[scindex]
 shl bx,1
 mov bx,[fs:bx]
 dec bx
 cmp bx,[count]
 jae .end
 push di
 push es
 mov di,bx
 call eventaddr
 mov eax,[es:di]
 pop es
 pop di
 call beatpos
 sub eax,[scpage]
 cmp eax,192
 jbe .clip
 mov ax,192
.clip:
 xor dx,dx
 mov bx,3
 div bx
 add ax,10
 shl ax,1
 sub ax,[sccol]
 jbe .end
 shr ax,1
 dec ax
 jz .end
 mov cx,ax
.tail:
 add di,2
 mov al,196
 call scput
 loop .tail
.end:
 ret
scattr db 0
scput:
 mov ah,[scattr]
 mov [es:di],ax
 cmp byte [scpass],0
 je .done
 mov ax,[scindex]
 inc ax
 mov [rbuffer+di],ax
.done:
 ret
