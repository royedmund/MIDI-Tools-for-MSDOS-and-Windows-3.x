; VESA 1024 x 768. All edits still go through the Score pair
; validator. No additional MIDI file or duplicate event model.
graph db 0
preturn db 0
ptop dw 91
pbase dd 0                      ; left edge in 48ths of a quarter
punit dw 30                     ; pixels per quarter
pspan dd 1536
pfollow db 0
pfont dd 0
phead dw 0
pdrag db 0
pidx dw 0
phits dw 0
pdown dw 0
pvisible db 0
pedge dw 0
pcol db 0
pgrid db 0
pBrand db '1024 x 768   /   VESA     G Score     E Events     A Preview',0
pprogram db 0
pAside db 'Selection off page. Left/right returns to notes.',0
pRun db 'Playback   /   Space stops   /   Esc returns   /   Editing paused',0
pTitle db 'STUDIO 1.8   /   PIANO ROLL      CH',0
pPlay db 'PLAY',0
pStop db 'EDIT',0
pZoom db 'bars',0
pData db 'Key       Velocity       Start          ms     Gate          ms',0
pTips db 'Drag note to move | Drag tip to trim | Right-click grid to add | U Undo    W/S Octave    D Delete    +/- Velocity',0
pFoot db 'Space Play    Tab Part    Z Zoom    PgUp/Dn Time    F Focus    Esc Back',0
pKeys db 'C C#D D#E F F#G G#A A#B '
pNotes db 11,10,13,9,12,14,3,2,5,12,6,11,10,13,9,14
; RGB, six bits per component. Dark row stripes, major divisions,
; cyan and mint parts, coral drums and a warm selection.
pRGB db 3,4,7, 5,7,10, 10,34,26, 9,29,39, 13,17,22, 30,18,38, 40,22,18, 37,43,49
 db 9,12,16, 25,34,63, 20,55,39, 16,47,62, 61,24,25, 49,32,60, 63,52,20, 60,61,63

popen:
 cmp byte [waiting],0
 jne main
 call silence
 mov byte [preturn],0
 jmp penter
pfromevent:
 mov byte [preturn],1
 call pinit
 jmp scfromevent
pfromscore:
 mov byte [preturn],3
penter:
 call pinit
 mov byte [sclane],0
 cmp byte [scvalid],0
 jne scsync
 mov byte [scpart],255
 jmp scfirst
pinit:
 mov word [pointerX],-1
 mov byte [graph],1
 mov byte [extra],3
 mov byte [pfollow],1
 mov word [scwarn],0
 mov byte [pdrag],0
 mov dword [pbase],0
 call hide
 call vinit
 jnc .mode
 pop ax
 call pclose
 mov byte [extra],0
 mov ax,vmissing
 jmp status
.mode:
 mov ax,1130h
 mov bh,3
 int 10h
 mov [pfont],bp
 mov [pfont+2],es
 xor bx,bx
.pal:
 mov bh,bl
 mov ax,1000h
 int 10h
 inc bl
 cmp bl,16
 jb .pal
 mov dx,3c8h
 xor al,al
 out dx,al
 inc dx
 mov si,pRGB
 mov cx,48
 rep outsb
 mov dx,767
 jmp pmode
pclose:
 cmp byte [graph],0
 je .done
 mov byte [graph],0
 call hide
 mov ax,3
 int 10h
 mov ah,1
 mov cx,2000h
 int 10h
 mov dx,199
 jmp pmode
.done:
 ret
pmode:
 cmp byte [mouse],0
 je .done
 push dx
 xor ax,ax
 int 33h
 mov ax,7
 xor cx,cx
 mov dx,1023
 cmp byte [graph],0
 jne .wide
 mov dx,639
.wide:
 int 33h
 pop dx
 mov ax,8
 xor cx,cx
 int 33h
 cmp byte [graph],0
 jne .done
 mov ax,1
 int 33h
.done:
 push ds
 pop es
 ret

; Request a banked packed-pixel mode from the BIOS mode list. Keep
; the sequencer in real mode. rbuffer doubles as two VBE info blocks.
%define mi rbuffer+512
vbank dw -1
vstep dw 1
vpitch dw 1024
vseg dw 0
vfail db 0
vmissing db '1024x768 banked 256-colour VESA unavailable. Use K or N for text editing.',0
vinit:
 push fs
 push ds
 pop es
 mov di,rbuffer
 mov dword [di],'VBE2'
 mov ax,4f00h
 int 10h
 cmp ax,004fh
 jne .bad
 cmp dword [rbuffer],'VESA'
 jne .bad
 lfs si,[rbuffer+14]
 mov bp,512
.try:
 dec bp
 jz .bad
 mov cx,[fs:si]
 add si,2
 cmp cx,0ffffh
 je .bad
 mov di,mi
 pusha
 push fs
 push es
 mov ax,4f01h
 int 10h
 cmp ax,004fh
 pop es
 pop fs
 popa
 jne .try
 cmp dword [di+18],03000400h
 jne .try
 cmp byte [di+25],8
 jne .try
 cmp byte [di+27],4
 jne .try
 mov al,[di]
 and al,59h
 cmp al,19h
 jne .try
 mov al,[di+2]
 and al,7
 cmp al,7
 jne .try
 cmp word [di+6],64
 jne .try
 mov ax,[di+16]
 cmp ax,1024
 jb .try
 mov [vpitch],ax
 mov ax,[di+8]
 test ax,ax
 jz .try
 mov [vseg],ax
 cmp word [di+4],0
 je .try
 xor dx,dx
 mov ax,64
 div word [di+4]
 test dx,dx
 jnz .try
 mov [vstep],ax
 mov bx,cx
 mov ax,4f02h
 int 10h
 cmp ax,004fh
 jne .bad
 pop fs
 mov word [vbank],-1
 mov byte [vfail],0
 clc
 ret
.bad:
 pop fs
 stc
 ret
; EBP = absolute byte offset. Only change banks on a 64 KiB crossing.
vwindow:
 mov eax,ebp
 shr eax,16
 cmp ax,[vbank]
 je .ok
 mov [vbank],ax
 pushad
 push es
 push fs
 mul word [vstep]
 mov dx,ax
 xor bx,bx
 mov ax,4f05h
 int 10h
 cmp ax,004fh
 pop fs
 pop es
 popad
 je .ok
 mov byte [vfail],1
.ok:
 mov di,bp
 ret
pbegin:
 mov es,[vseg]
 mov word [vbank],-1
 jmp pointer
pend:
 call pointer
 push ds
 pop es
 ret
; Some DOS mouse drivers cannot draw in SVGA. Keep their cursor hidden
; and XOR our own crosshair around the absolute INT 33h position.
pointerX dw -1
pointerY dw 0
pointer:
 cmp word [pointerX],-1
 je .done
 pushad
 movzx ebx,word [vpitch]
 movzx ebp,word [pointerY]
 imul ebp,ebx
 movzx eax,word [pointerX]
 add ebp,eax
 mov cx,1
.next:
 mov ax,[pointerX]
 cmp ax,cx
 jb .right
 movzx edx,cx
 sub ebp,edx
 call .dot
 add ebp,edx
.right:
 mov ax,[pointerX]
 add ax,cx
 cmp ax,1024
 jae .top
 movzx edx,cx
 add ebp,edx
 call .dot
 sub ebp,edx
.top:
 movzx edx,cx
 imul edx,ebx
 mov ax,[pointerY]
 cmp ax,cx
 jb .bottom
 sub ebp,edx
 call .dot
 add ebp,edx
.bottom:
 ; vwindow overwrites AX. Reload the vertical position.
 mov ax,[pointerY]
 add ax,cx
 cmp ax,768
 jae .more
 add ebp,edx
 call .dot
 sub ebp,edx
.more:
 inc cx
 cmp cx,8
 jb .next
 popad
.done:
 ret
.dot:
 call vwindow
 xor byte [es:di],15
 ret
; Packed 8-bit rectangles. Pitch may include padding and a row may
; cross a bank boundary. AX=x BX=y CX=width DX=height SI=colour.
prect:
 pushad
 movzx ebp,word [vpitch]
 movzx ebx,bx
 imul ebp,ebx
 movzx eax,ax
 add ebp,eax
 movzx ebx,word [vpitch]
.row:
 push cx
 call vwindow
 mov ax,si
 add di,cx
 jnc .fit
 test di,di
 jz .fit
 push di
 sub cx,di
 mov di,bp
 rep stosb
 push ebp
 add ebp,65536
 call vwindow
 pop ebp
 xor di,di
 pop cx
 mov ax,si
 jmp .fill
.fit:
 mov di,bp
.fill:
 rep stosb
 add ebp,ebx
 pop cx
 dec dx
 jnz .row
 popad
 ret
; DI = y*80 + character column. Draw eight BIOS font rows in colour AL.
ptext:
 pushad
 push fs
 mov [pcol],al
 mov ax,di
 xor dx,dx
 cmp ax,28*80
 jb .regular
 cmp ax,30*80
 jae .regular
 sub ax,28*80
 mov dx,ax
 mov ax,28
 jmp .address
.regular:
 mov bx,80
 div bx
.address:
 movzx ebp,ax
 movzx ebx,word [vpitch]
 imul ebp,ebx
 shl dx,3
 movzx eax,dx
 add ebp,eax
 mov fs,[pfont+2]
.char:
 lodsb
 test al,al
 jz .done
 movzx bx,al
 shl bx,3
 add bx,[pfont]
 mov cx,8
 push ebp
.line:
 mov dl,[fs:bx]
 test dl,dl
 jz .skip
 push ebp
 mov dh,8
.bit:
 shl dl,1
 jnc .off
 call vwindow
 mov al,[pcol]
 mov [es:di],al
.off:
 inc ebp
 dec dh
 jnz .bit
 pop ebp
.skip:
 movzx eax,word [vpitch]
 add ebp,eax
 inc bx
 loop .line
 pop ebp
 add ebp,8
 jmp .char
.done:
 pop fs
 popad
 ret
pDigits times 12 db 0
pnum:
 pushad
 mov si,pDigits+11
 mov ebx,10
.next:
 xor edx,edx
 div ebx
 add dl,'0'
 dec si
 mov [si],dl
 test eax,eax
 jnz .next
 mov al,15
 call ptext
 popad
 ret
; 64 visible semitones. Scan source events, including gates that
; began on an earlier page. The last pass paints the selection on top.
pdraw:
 mov byte [dirty],0
 mov word [phead],0
 mov byte [pvisible],0
 mov byte [pprogram],0
 mov word [phits],32768
 push fs
 call rseg
 mov al,[scgrid]
 mov [pgrid],al
 mov byte [scgrid],0
 cmp byte [scpart],15
 jbe .valid
 mov al,[channel]
 mov [scpart],al
.valid:
 cmp byte [scvalid],0
 je .layout
 mov di,[edsel]
 call getevent
 mov al,[di+5]
 mov [scselkey],al
 cmp byte [pfollow],0
 je .layout
 call pcenter
 mov eax,[currentEvt]
 call beatpos
 call ppage
.layout:
 mov byte [pfollow],0
 call pbegin
 xor ax,ax
 xor bx,bx
 mov cx,1024
 mov dx,768
 xor si,si
 call prect
 mov bx,48
 mov bp,[ptop]
.row:
 mov ax,bp
 mov dl,12
 div dl
 movzx di,ah
 shl di,1
 mov si,1
 cmp byte [pKeys+di+1],'#'
 jne .light
 xor si,si
.light:
 mov ax,64
 mov cx,960
 mov dx,10
 call prect
 xor ax,ax
 mov cx,60
 mov dx,9
 mov si,15
 cmp byte [pKeys+di+1],'#'
 je .black
 test di,di
 jnz .white
 push di
 imul di,bx,80
 mov word [pDigits],'C0'
 mov ax,bp
 mov cl,12
 div cl
 add [pDigits+1],al
 dec byte [pDigits+1]
 mov byte [pDigits+2],0
 test al,al
 jnz .oct
 mov word [pDigits+1],'-1'
 mov byte [pDigits+3],0
.oct:
 mov si,pDigits
 mov al,7
 call ptext
 pop di
 xor ax,ax
 mov cx,60
 mov si,7
.white:
 mov ax,24
 mov cx,36
 call prect
 jmp .next
.black:
 mov ax,24
 mov cx,36
 mov si,7
 call prect
 mov cx,23
 mov si,0
 call prect
.next:
 add bx,10
 dec bp
 cmp bx,688
 jb .row
 mov ax,64
 xor bp,bp
.grid:
 mov bx,48
 mov dx,640
 mov cx,1
 mov si,8
 test bp,3
 jnz .rule
 mov si,4
 push ax
 mov di,ax
 shr di,3
 add di,28*80
 movzx eax,bp
 shr eax,2
 push eax
 mov eax,[pbase]
 xor edx,edx
 mov ecx,192
 div ecx
 pop edx
 add eax,edx
 inc eax
 call pnum
 pop ax
 mov dx,662
 mov bx,26
 mov cx,1
.rule:
 call prect
 add ax,[punit]
 inc bp
 cmp ax,1024
 jb .grid
 mov byte [scpass],0
 cmp byte [scghost],0
 jne .pass
 inc byte [scpass]
.pass:
 mov word [pidx],0
.scan:
 mov di,[pidx]
 cmp di,[count]
 jae .end
 call getevent
 mov al,[di+4]
 and al,15
 cmp al,[scpart]
 sete al
 cmp al,[scpass]
 jne .skip
 cmp byte [scpass],1
 jne .paint
 mov ax,[pidx]
 cmp ax,[edsel]
 ja .paint
 mov al,[currentEvt+4]
 and al,0f0h
 cmp al,0c0h
 jne .paint
 mov al,[currentEvt+5]
 inc al
 mov [pprogram],al
.paint:
 call paintNote
.skip:
 inc word [pidx]
 jmp .scan
.end:
 inc byte [scpass]
 cmp byte [scpass],2
 jb .pass
 cmp byte [scvalid],0
 je .labels
 mov di,[edsel]
 mov [pidx],di
 call getevent
 call paintNote
 cmp byte [pvisible],0
 jne .data
 mov si,pAside
 mov di,700*80+2
 mov al,7
 call ptext
 jmp .labels
.data:
 mov di,700*80+2
 mov si,pData
 mov al,7
 call ptext
 movzx eax,byte [currentEvt+5]
 add di,4
 call pnum
 movzx eax,byte [currentEvt+6]
 add di,15
 call pnum
 mov eax,[currentEvt]
 mov [sctime],eax
 add di,12
 call pnum
 call scpair
 jc .labels
 mov eax,[currentEvt]
 sub eax,[sctime]
 mov di,700*80+54
 call pnum
.labels:
 mov di,8*80+2
 mov si,pTitle
 mov al,11
 call ptext
 add di,36
 movzx eax,byte [scpart]
 inc eax
 call pnum
 add di,6
 mov si,pStop
 cmp byte [mode],2
 jne .state
 mov si,pPlay
.state:
 mov al,10
 call ptext
 add di,8
 mov eax,[pspan]
 xor edx,edx
 mov ecx,192
 div ecx
 call pnum
 add di,2
 mov si,pZoom
 mov al,7
 call ptext
 mov di,8*80+66
 mov si,pBrand
 mov al,7
 call ptext
 mov di,700*80+72
 mov si,drumname
 cmp byte [scpart],9
 je .name
 mov si,unspec
 movzx ax,byte [pprogram]
 test ax,ax
 jz .name
 dec ax
 imul si,ax,21
 add si,gmlist
.name:
 movzx bx,byte [scpart]
 mov al,[pNotes+bx]
 call ptext
 mov di,726*80+2
 mov si,pTips
 cmp byte [mode],2
 jne .edit
 mov si,pRun
.edit:
 mov al,7
 cmp word [scwarn],0
 je .tips
 mov si,[scwarn]
 mov al,14
.tips:
 call ptext
 mov di,748*80+2
 mov si,pFoot
 mov al,11
 call ptext
 mov al,[pgrid]
 mov [scgrid],al
 pop fs
 jmp pend
pcenter:
 movzx ax,al
 add ax,31
 cmp ax,127
 jbe .low
 mov ax,127
.low:
 cmp ax,63
 jae .end
 mov ax,63
.end:
 mov [ptop],ax
 ret
ppage:
 xor edx,edx
 div dword [pspan]
 imul eax,[pspan]
 mov [pbase],eax
 ret
; Clip absolute beat position to the 960-pixel viewport.
px:
 sub eax,[pbase]
 jc .left
 cmp eax,[pspan]
 jae .right
 mul word [punit]
 mov cx,48
 div cx
 add ax,64
 ret
.left:
 mov ax,64
 ret
.right:
 mov ax,1024
 ret
paintNote:
 mov al,[di+4]
 and al,0f0h
 cmp al,90h
 jne .end
 cmp byte [di+6],0
 je .end
 movzx bx,byte [di+5]
 neg bx
 add bx,[ptop]
 cmp bx,63
 ja .end
 imul bx,10
 add bx,49
 mov eax,[di]
 call beatpos
 call px
 cmp ax,1024
 jae .end
 mov bp,ax
 mov di,[pidx]
 shl di,1
 mov di,[fs:di]
 dec di
 mov eax,[rlast]
 cmp di,[count]
 jae .open
 push es
 call eventaddr
 mov eax,[es:di]
 pop es
.open:
 call beatpos
 cmp eax,[pbase]
 jb .end
 call px
 sub ax,bp
 cmp ax,3
 ja .width
 mov ax,4
.width:
 dec ax
 mov cx,1024
 sub cx,bp
 cmp ax,cx
 ja .size
 mov cx,ax
.size:
 movzx si,byte [currentEvt+4]
 and si,15
 movzx si,byte [pNotes+si]
 cmp byte [scmono],0
 je .colour
 mov si,7
.colour:
 cmp byte [scpass],0
 je .paint
 mov di,[phits]
 cmp di,63560
 ja .selected
 mov [fs:di],bp
 mov ax,bp
 add ax,cx
 mov [fs:di+2],ax
 mov [fs:di+4],bx
 mov ax,[pidx]
 mov [fs:di+6],ax
 add word [phits],8
.selected:
 cmp byte [scpass],2
 jne .paint
 mov byte [pvisible],1
 mov si,14
.paint:
 mov ax,bp
 mov dx,8
 call prect
 cmp byte [scpass],2
 jne .end
 add ax,cx
 dec ax
 mov cx,1
 mov si,15
 call prect
.end:
 ret
; Editor commands. Keep navigation available while stopped. When
; playing only stop and exit are allowed, so the take cannot move.
pkey:
 cmp al,3
 je askExit
 cmp al,27
 je pback
 mov word [scwarn],0
 cmp al,32
 je ptoggle
 cmp byte [mode],0
 jne main
 cmp byte [pdrag],0
 jne main
 cmp ah,49h
 je pprev
 cmp ah,51h
 je pnext
 cmp ah,47h
 je phome
 cmp ah,48h
 je .valid
 cmp ah,50h
 je .valid
 cmp ah,4bh
 je .follow
 cmp ah,4dh
 je .follow
 cmp al,9
 je .follow
 or al,32
 cmp al,'g'
 je pscore
 cmp al,'e'
 je plist
 cmp al,'z'
 je pzoom
 cmp al,'f'
 je sckey
 cmp al,'b'
 je sckey
 cmp al,'u'
 je sckey
 cmp al,'w'
 je .higher
 cmp al,'s'
 je .lower
 cmp al,'l'
 je main
 cmp al,'x'
 je main
 cmp al,'q'
 je main
 cmp al,'k'
 je main
 cmp al,'n'
 je main
.valid:
 cmp byte [pvisible],0
 je main
.follow:
 mov byte [pfollow],1
 jmp sckey
.higher:
 add word [ptop],12
 cmp word [ptop],127
 jbe xpaint
 mov word [ptop],127
 jmp xpaint
.lower:
 sub word [ptop],12
 cmp word [ptop],63
 jae xpaint
 mov word [ptop],63
 jmp xpaint
ptoggle:
 cmp byte [mode],0
 jne .stop
 cmp word [count],0
 je main
 mov dword [pbase],0
 jmp play
.stop:
 call silence
 jmp xpaint
pback:
 call silence
 cmp byte [preturn],3
 je pscore
 cmp byte [preturn],1
 je plist
 call pclose
 jmp xleave
pscore:
 call pclose
 jmp xpaint
plist:
 call pclose
 jmp sclist
pzoom:
 shl word [punit],1
 shr dword [pspan],1
 cmp word [punit],120
 jbe .ok
 mov word [punit],30
 mov dword [pspan],1536
.ok:
 mov byte [pfollow],1
 jmp xpaint
pprev:
 mov eax,[pspan]
 sub [pbase],eax
 jnc xpaint
phome:
 mov dword [pbase],0
 jmp xpaint
pnext:
 mov eax,[pspan]
 add [pbase],eax
 jc phome
 jmp xpaint

; Only redraw the playhead column on a normal playback tick. Store
; its previous pixels away from the hit records and restore on move.
ptick:
 cmp byte [vfail],0
 jne .fault
 cmp byte [dirty],2
 je pdraw
 cmp byte [mode],2
 jne .done
 push fs
 call rseg
 mov eax,[clock]
 sub eax,[origin]
 call pbeat
 mov edx,eax
 sub edx,[pbase]
 cmp edx,[pspan]
 jb .inside
 call ppage
 pop fs
 jmp pdraw
.inside:
 call px
 pop fs
 cmp ax,[phead]
 je .done
 push ax
 call pbegin
 movzx ebp,word [phead]
 test bp,bp
 jz .new
 mov word [phead],-1
 call pline
.new:
 pop bp
 mov [phead],bp
 movzx ebp,bp
 call pline
 jmp pend
.done:
 ret
.fault:
 call silence
 call pclose
 mov byte [extra],0
 mov word [notice],vmissing
 jmp draw
pline:
 movzx ebx,word [vpitch]
 imul eax,ebx,48
 add ebp,eax
 mov si,rbuffer+1100
 mov cx,640
.row:
 call vwindow
 mov al,[si]
 mov ah,[es:di]
 cmp byte [phead+1],255
 je .restore
 mov [si],ah
 mov al,15
.restore:
 mov [es:di],al
 inc si
 add ebp,ebx
 loop .row
 ret
pbeat:
 push word [scgrid]
 mov byte [scgrid],0
 call beatpos
 pop word [scgrid]
 ret

; Pixel to absolute milliseconds, using the same piecewise tempo map
; as beatpos. Round to the nearest millisecond for new boundaries.
ptime:
 push fs
 call rseg
 movzx eax,cx
 sub eax,64
 imul eax,48
 movzx ecx,word [punit]
 xor edx,edx
 div ecx
 add eax,[pbase]
 mov bx,[beatbytes]
.search:
 test bx,bx
 jz .plain
 cmp eax,[fs:bx+63992]
 jae .hit
 sub bx,12
 jmp .search
.hit:
 sub eax,[fs:bx+63992]
 mov ecx,[fs:bx+63996]
 jmp .convert
.plain:
 mov ecx,500000
.convert:
 mul ecx
 add eax,24000
 adc edx,0
 mov ecx,48000
 cmp edx,ecx
 jae .bad
 div ecx
 test bx,bx
 jz .end
 add eax,[fs:bx+63988]
 jc .bad
.end:
 pop fs
 ret
.bad:
 pop fs
 pop ax
 jmp sctimeerror

; The GM-6 driver supplies pixels in graphics mode. A press arms a
; transaction. Only a release inside the grid commits the new pair.
pmouse:
 cmp cx,1023
 ja main
 cmp dx,767
 ja main
 cmp cx,[pointerX]
 jne .pointer
 cmp dx,[pointerY]
 je .keys
.pointer:
 call pbegin
 mov [pointerX],cx
 mov [pointerY],dx
 call pend
.keys:
 mov al,[previous]
 mov [previous],bl
 test bl,4
 jnz xstop
 cmp byte [mode],0
 jne .playing
 cmp byte [pdrag],0
 je .press
 test bl,1
 jnz main
 jmp pdrop
.playing:
 test al,1
 jnz main
 test bl,1
 jz main
 cmp dx,740
 jb main
 jmp ptoggle
.press:
 test al,3
 jnz main
 test bl,3
 jz main
 mov word [scwarn],0
 cmp dx,740
 jb .body
 cmp cx,112
 jb ptoggle
 cmp cx,200
 jb scnextpart
 cmp cx,291
 jb pzoom
 cmp cx,323
 jb pprev
 cmp cx,410
 jb pnext
 cmp cx,510
 jae pback
 mov al,'f'
 jmp sckey
.body:
 cmp dx,48
 jb main
 cmp dx,688
 jae main
 mov [pdown],cx

 call ppitch
 cmp cx,64
 jb .hear
 test bl,2
 jnz padd
 push fs
 call rseg
 mov si,[phits]
.find:
 cmp si,32768
 jbe .miss
 sub si,8
 cmp cx,[fs:si]
 jb .find
 cmp cx,[fs:si+2]
 jae .find
 mov ax,dx
 sub ax,[fs:si+4]
 cmp ax,8
 jae .find
 mov ax,[fs:si+2]
 mov si,[fs:si+6]
 pop fs
 sub ax,cx
 mov byte [pdrag],1
 cmp ax,2
 ja .select
 inc byte [pdrag]
.select:
 jmp scchoose
.miss:
 pop fs
 jmp main
.hear:
 call testoff
 mov bl,[ppitchval]
 mov bh,90
 mov [testkey],bl
 mov al,[channel]
 mov [scout],al
 or al,90h
 call emit
 mov eax,[clock]
 mov [testtime],eax
 mov byte [teston],2
 jmp main
ppitchval db 0
ppitch:
 push ax
 push dx
 mov ax,dx
 sub ax,48
 mov dl,10
 div dl
 neg al
 add al,[ptop]
 mov [ppitchval],al
 pop dx
 pop ax
 ret
padd:
 cmp word [count],16382
 ja main
 call ptime
 mov [scon],eax
 add eax,250
 jc sctimeerror
 mov [scoff],eax
 mov al,[scpart]
 or al,90h
 mov ah,[ppitchval]
 mov [scon+4],ax
 mov word [scon+6],90
 sub al,10h
 mov [scoff+4],ax
 mov word [scoff+6],0
 mov byte [scnew],2
 call scsafe
 call snapshot
 jmp pcommit
pdrop:
 xor al,al
 xchg al,[pdrag]
 cmp cx,64
 jb main
 cmp cx,1024
 jae main
 cmp dx,48
 jb main
 cmp dx,688
 jae main
 mov [pedge],cx
 call ppitch
 cmp cx,[pdown]
 jne .move
 cmp al,2
 je main
 mov ah,[ppitchval]
 cmp ah,[scselkey]
 je main
.move:
 mov [pdragtype],al
 call screadpair
 mov byte [scnew],1
 mov cx,[pedge]
 call ptime
 cmp byte [pdragtype],2
 je .trim
 mov [pnewtime],eax
 mov cx,[pdown]
 call ptime
 mov edx,[pnewtime]
 sub edx,eax
 add [scon],edx
 js sctimeerror
 add [scoff],edx
 mov al,[ppitchval]
 mov [scon+5],al
 mov [scoff+5],al
 jmp .check
.trim:
 mov [scoff],eax
.check:
 mov eax,[scoff]
 cmp eax,[scon]
 jbe sctimeerror
 call scsafe
 call snapshot
 call scdrop
pcommit:
 mov si,scon
 call scinsert
 mov [edsel],bp
 mov si,scoff
 call scinsert
 jmp scchanged
pdragtype db 0
pnewtime dd 0
