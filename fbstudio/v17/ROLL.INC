; K - read-only piano roll. Time is measured in milliseconds because
; the importer has already applied the tempo map. Channels refer to
; the source take. Colour follows the destination selected in C.
roll db 0
rfilter dw 0                    ; 0 = all, 1..16 = input channel
rhigh dw 69                     ; highest visible key
rstep dd 100                    ; 50, 100 or 200 milliseconds per cell
rspan dd 5000
rbase dd 0
rnow dd 0
rlast dd 0
rhead dw 0
rfirst dw 0
rnext dw 0
rcol dw 0
rrow dw 0
rpitch dw 0
rkeymap db 'C C#D D#E F F#G G#A A#B '
rtitle db '  STUDIO      /   PIANO ROLL                                                 ',0
routlabel db 'OUT ',0
rall db 'ALL',0
rch db 'IN ',0
rscale db 'ms/cell',0
rhelp db '  I  Instruments    Up/Dn Pitch    Left/Right Page    Tab Channel    +/- Zoom',0
rfoot db '  K Back    Space Play/Stop   < Page >   v Key ^   Tab CH    - Zoom +    S Stop ',0
rblank db 'No take yet. Press K to return, then L to load or R to record.',0
rfm db 'FM',0
rsc db 'SC',0
rga db 'GA',0
rdrum db 'Drums',0
rfile db 'File',0
rsingle db 'Note CH',0
rsetup db 'SETUP',0
rbuffer times 2000 dw 0
; Each key remembers a one-based Note On index. The spare lower half
; of the directory segment holds one 16-bit release index per event.
; The browser starts at 32768. Neither a cancelled nor a failed load
; can disturb this table. No extra DOS memory allocation is needed.
; Building a take and browsing are mutually exclusive. Reuse the
; directory workspace for open-key tracking, then for VGA hit tests.
ropen equ 32768
rtotal times 17 dd 0
rnkeys times 17 dw 0
rseg:
 mov ax,cs
 add ax,2000h
 mov fs,ax
 ret
rindex:
 pushad
 push fs
 push es
 push ds
 pop es
 xor ax,ax
 mov di,rtotal
 mov cx,34+17
 rep stosw
 mov [rfilter],ax
 mov dword [rbase],0
 mov dword [rlast],0
 mov word [rfirst],0
 call rseg
 push fs
 pop es
 mov di,ropen
 mov cx,2048
 xor ax,ax
 rep stosw
 xor bp,bp
.loop:
 cmp bp,[count]
 jae .done
 call rpair
 inc bp
 jmp .loop
.done:
 call rcenter
 pop es
 pop fs
 popad
 ret
; Record mode extends the same index incrementally. Preserve AL/BX
; because the live MIDI echo is still waiting for this message.
rappend:
 pushad
 push fs
 push es
 call rseg
 mov bp,[count]
 dec bp
 call rpair
 pop es
 pop fs
 popad
 ret
rpair:
 mov di,bp
 call eventaddr
 mov eax,[es:di]
 mov [rlast],eax
 mov si,bp
 shl si,1
 mov word [fs:si],0
 mov al,[es:di+4]
 movzx bx,al
 and bx,15
 movzx cx,byte [es:di+5]
 and al,0f0h
 cmp al,80h
 je .key
 cmp al,90h
 jne .other
.key:
 imul si,bx,256
 add si,cx
 add si,cx
 ; End an earlier instance on retrigger, including velocity-zero
 ; Note On messages. Open notes extend to Stop or the end of the take.
 call .close
 cmp al,80h
 je .exit
 cmp byte [es:di+6],0
 je .exit
 mov [fs:ropen+si],bp
 inc word [fs:ropen+si]
 movzx ecx,cx
 inc bx
 shl bx,1
 inc word [rnkeys+bx]
 shl bx,1
 add [rtotal+bx],ecx
 ; Centre the combined view on melodic notes when possible.
 cmp bx,40
 je .exit
 inc word [rnkeys]
 add [rtotal],ecx
.exit:
 ret
.other:
 cmp al,0b0h
 jne .exit
 cmp cl,120
 je .all
 cmp cl,123
 jb .exit
.all:
 imul si,bx,256
 mov cx,128
.each:
 call .close
 add si,2
 loop .each
 ret
.close:
 push bx
 mov bx,[fs:ropen+si]
 test bx,bx
 jz .empty
 dec bx
 shl bx,1
 mov [fs:bx],bp
 inc word [fs:bx]
 mov word [fs:ropen+si],0
.empty:
 pop bx
 ret

rcenter:
 mov bx,[rfilter]
 shl bx,1
 cmp word [rnkeys+bx],0
 jne .avg
 mov bx,20
 cmp word [rnkeys+bx],0
 jne .avg
 mov word [rhigh],69
 ret
.avg:
 movzx ecx,word [rnkeys+bx]
 shl bx,1
 mov eax,[rtotal+bx]
 xor edx,edx
 div ecx
 add ax,9
 cmp ax,18
 jae .max
 mov ax,18
.max:
 cmp ax,127
 jbe .ok
 mov ax,127
.ok:
 mov [rhigh],ax
 ret

; Keep mactive intact beneath the roll so K returns to the caller.
rtoggle:
 cmp byte [waiting],0
 jne main
 xor byte [roll],1
 jmp repaint
rkey:
 cmp al,3
 je askExit
 cmp al,27
 je rtoggle
 cmp al,9
 je rchannel
 cmp ah,48h
 je rup
 cmp ah,50h
 je rdown
 cmp ah,4bh
 je rprev
 cmp ah,4dh
 je rforward
 cmp ah,47h
 je rhome
 cmp al,'-'
 je rout
 cmp al,'+'
 je rin
 cmp al,'='
 je rin
 cmp al,' '
 je rplay
 or al,32
 cmp al,'n'
 je scfromroll
 cmp al,'i'
 je ltoggle
 cmp al,'k'
 je rtoggle
 cmp al,'s'
 je stop
 cmp al,'p'
 je stop
 jmp main
rmouse:
 test bl,4
 jnz stop
 test bl,2
 jnz rtoggle
 cmp dx,176
 jb lpick
 cmp dx,184
 jae .strip
 cmp cx,144
 jb ltoggle
 jmp main
.strip:
 shr cx,3
 cmp cx,11
 jb rtoggle
 cmp cx,29
 jb rplay
 cmp cx,34
 jb rprev
 cmp cx,40
 jb rforward
 cmp cx,50
 jae .filter
 cmp byte [lanes],0
 jne ltoggle
 cmp cx,45
 jb rdown
 cmp cx,50
 jb rup
.filter:
 cmp cx,60
 jb rchannel
 cmp cx,65
 jb rout
 cmp cx,72
 jb rin
 jmp stop
rplay:
 cmp byte [mode],0
 jne stop
 cmp word [count],0
 je main
 jmp play
rchannel:
 inc word [rfilter]
 cmp word [rfilter],16
 jbe .test
 mov word [rfilter],0
 jmp .show
.test:
 mov bx,[rfilter]
 shl bx,1
 cmp word [rnkeys+bx],0
 je rchannel
.show:
 call rcenter
 jmp repaint
; Walk backwards through populated rows, including ALL at zero.
rprevious:
 dec word [rfilter]
 jns .check
 mov word [rfilter],16
.check:
 mov bx,[rfilter]
 test bx,bx
 jz rchannel.show
 shl bx,1
 cmp word [rnkeys+bx],0
 je rprevious
 jmp rchannel.show
rup:
 cmp byte [lanes],0
 jne rprevious
 cmp word [rhigh],127
 jae main
 inc word [rhigh]
 jmp repaint
rdown:
 cmp byte [lanes],0
 jne rchannel
 cmp word [rhigh],18
 jbe main
 dec word [rhigh]
 jmp repaint
rprev:
 cmp byte [mode],0
 jne main
 mov eax,[rspan]
 sub [rbase],eax
 jc rhome
 jmp rrewind
rhome:
 cmp byte [mode],0
 jne main
 mov dword [rbase],0
 jmp rrewind
rforward:
 cmp byte [mode],0
 jne main
 mov eax,[rbase]
 add eax,[rspan]
 jc main
 cmp eax,[rlast]
 ja main
 mov [rbase],eax
 jmp repaint
rin:
 cmp dword [rstep],50
 jbe main
 shr dword [rstep],1
 jmp rzoom
rout:
 cmp dword [rstep],200
 jae main
 shl dword [rstep],1
rzoom:
 movzx eax,word [rwidth]
 imul eax,[rstep]
 mov [rspan],eax
 mov eax,[rbase]
 xor edx,edx
 div dword [rspan]
 sub [rbase],edx
rrewind:
 mov word [rfirst],0
 jmp repaint

; Derive the cursor from the same absolute clock as transport. Do not
; consume events, change the playback cursor or touch currentEvt here.
rtime:
 mov eax,[clock]
 sub eax,[origin]
 mov [rnow],eax
 xor edx,edx
 div dword [rspan]
 mov eax,[rnow]
 sub eax,edx
 cmp eax,[rbase]
 je .same
 ja .forward
 mov word [rfirst],0
.forward:
 mov [rbase],eax
 mov byte [dirty],2
.same:
 mov eax,edx
 xor edx,edx
 div dword [rstep]
 ret
rtick:
 cmp byte [lrefresh],0
 jne rdraw
 cmp byte [mode],0
 je .idle
 call rtime
 cmp ax,[rhead]
 je .idle
 cmp byte [mode],1
 je rdraw
 cmp byte [dirty],2
 je rdraw
 ; Playback changes just two columns between page boundaries.
 push ax
 call hide
 mov bx,[rhead]
 call rrestore
 pop ax
 mov [rhead],ax
 call rpaint
 mov byte [dirty],0
 jmp showmouse
.idle:
 cmp byte [dirty],2
 je rdraw
 mov byte [dirty],0
 ret
rrestore:
 imul di,bx,2
 add di,2*160
 add di,[rleft]
 mov cx,[rheight]
.loop:
 mov ax,[rbuffer+di]
 mov [es:di],ax
 add di,160
 loop .loop
 ret
rpaint:
 mov di,[rhead]
 shl di,1
 add di,2*160
 add di,[rleft]
 mov cx,[rheight]
.loop:
 mov ax,[rbuffer+di]
 mov ah,4fh
 cmp cx,[rheight]
 je .write
 cmp al,0dbh
 je .bar
 cmp al,0deh
 je .bar
 mov ax,4f20h
 jmp .write
.bar:
 mov ax,4fdbh
.write:
 mov [es:di],ax
 add di,160
 loop .loop
 ret

; Assemble an 80x25 text frame in RAM. Only the final copy and the
; playhead updates touch the graphics adapter.
rdraw:
 mov byte [lrefresh],0
 cmp byte [mode],0
 je .frame
 call rtime
 mov [rhead],ax
.frame:
 push ds
 pop es
 call lprograms
 mov di,rbuffer
 mov cx,2000
 mov ax,0720h
 rep stosw
 mov di,rbuffer
 mov ah,1fh
 mov si,rtitle
 call string
 mov di,rbuffer+64
 mov si,bsource
 cmp byte [si],0
 jne .source
 mov si,filename
.source:
 mov ah,1eh
 call string
 mov di,rbuffer+140
 movzx bx,byte [mode]
 shl bx,1
 mov si,[states+bx]
 cmp word [notice],settingup
 jne .status
 mov si,rsetup
.status:
 mov ah,1fh
 call string
 mov di,rbuffer+164
 mov si,rall
 mov ah,0fh
 cmp word [rfilter],0
 je .all
 mov si,rch
 call string
 mov ax,[rfilter]
 mov cx,2
 call decimal
 jmp .legend
.all:
 call string
.legend:
 mov di,rbuffer+182
 mov si,rsingle
 mov ah,0bh
 cmp byte [native],0
 je .one
 mov si,rfile
 cmp byte [native],1
 je .file
 mov si,rfm
 call string
 add di,4
 mov ah,0ah
 mov si,rsc
 call string
 add di,4
 cmp byte [hasGaia],0
 je .drumlabel
 mov ah,0ch
 mov si,rga
.file:
 call string
 add di,4
.drumlabel:
 mov si,rdrum
 mov ah,0eh
.one:
 call string
 ; The header and channel rows share one routed label lookup.
 mov si,[rfilter]
 test si,si
 jz .scale
 dec si
 mov di,rbuffer+222
 push si
 mov si,routlabel
 mov ah,0fh
 call string
 pop si
 mov ax,si
 cmp byte [native],2
 jne .plain
 mov al,[outch+si]
 jmp .out
.plain:
 cmp byte [native],0
 jne .out
 mov al,[channel]
.out:
 inc ax
 mov cx,2
 call decimal
 add di,4
 mov bx,si
 call lname
.scale:
 mov di,rbuffer+292
 mov ax,[rstep]
 mov cx,3
 call decimal
 add di,2
 mov si,rscale
 mov ah,0bh
 call string
 mov di,rbuffer+22*160
 mov si,rhelp
 cmp byte [lanes],0
 je .help
 mov si,lhelp
.help:
 mov ah,07h
 call string
 mov di,rbuffer+23*160
 mov si,rfoot
 cmp byte [lanes],0
 je .footer
 mov si,lfoot
.footer:
 mov ah,30h
 call string
 ; One ruler tick every ten cells. The labels are time from start, never beats.
 mov di,rbuffer+2*160
 add di,[rleft]
 mov word [rcol],0
.ruler:
 movzx eax,word [rcol]
 mul dword [rstep]
 add eax,[rbase]
 jc .keys
 xor edx,edx
 mov ecx,100
 div ecx
 xor edx,edx
 mov ecx,10
 div ecx
 push dx
 xor edx,edx
 mov ecx,60
 div ecx
 push dx
 push di
 mov cx,3
 call decimal
 mov ax,083ah
 stosw
 pop si
 pop ax
 mov cx,2
 call decimal
 mov ax,082eh
 stosw
 pop ax
 add al,48
 mov ah,08h
 stosw
 lea di,[si+20]
 add word [rcol],10
 mov ax,[rcol]
 cmp ax,[rwidth]
 jb .ruler
.keys:
 cmp byte [lanes],0
 je .keyboard
 call ldraw
 jmp .content
.keyboard:
 mov ax,[rhigh]
 mov [rpitch],ax
 mov di,rbuffer+3*160
 mov word [rrow],19
.key:
 mov ax,[rpitch]
 mov bl,12
 div bl
 movzx bx,ah
 shl bx,1
 mov dl,al
 mov ax,7020h
 cmp byte [rkeymap+bx+1],'#'
 jne .white
 mov ax,1720h
.white:
 test bx,bx
 jnz .fill
 mov ah,30h
.fill:
 stosw
 stosw
 mov al,[rkeymap+bx]
 stosw
 mov al,[rkeymap+bx+1]
 stosw
 mov al,dl
 add al,'0'-1
 test dl,dl
 jnz .octave
 mov al,'-'
.octave:
 stosw
 mov al,32
 test dl,dl
 jnz .space
 mov al,'1'
.space:
 stosw
 mov al,32
 stosw
 add di,2
 mov dx,7
.group:
 mov ax,08b3h
 stosw
 mov cx,9
 mov ax,0820h
 test bx,bx
 jnz .rest
 mov al,250
.rest:
 rep stosw
 dec dx
 jnz .group
 add di,4
 dec word [rpitch]
 dec word [rrow]
 jnz .key
.content:
 cmp word [count],0
 jne .notes
 mov di,rbuffer+12*160+22
 mov si,rblank
 mov ah,1fh
 call string
 jmp .copy
.notes:
 call rnotes
.copy:
 call hide
 mov si,rbuffer
 xor di,di
 mov cx,2000
 rep movsw
 cmp byte [mode],0
 je .done
 call rpaint
.done:
 mov byte [dirty],0
 jmp showmouse

; Start the next page with the earliest overlapping note. Save this
; position before applying the pitch or channel filters so that a
; different filter can show a long note carried from a previous page.
rnotes:
 push fs
 push es
 call rseg
 mov bp,[rfirst]
 mov word [rnext],0ffffh
.scan:
 cmp bp,[count]
 jae .finish
 mov di,bp
 call eventaddr
 mov byte [rcontinued],0
 mov eax,[es:di]
 sub eax,[rbase]
 jc .before
 cmp eax,[rspan]
 jae .finish
 jmp .inside
.before:
 inc byte [rcontinued]
 xor eax,eax
.inside:
 mov [rstart],eax
 mov bl,[es:di+4]
 mov bh,bl
 and bh,0f0h
 cmp bh,90h
 jne .next
 cmp byte [es:di+6],0
 je .next
 and bx,15
 movzx cx,byte [es:di+5]
 mov si,bp
 shl si,1
 mov di,[fs:si]
 test di,di
 jz .open
 dec di
 call eventaddr
 mov eax,[es:di]
 jmp .end
.open:
 mov eax,[rlast]
 cmp byte [mode],1
 jne .end
 mov eax,[rnow]
.end:
 sub eax,[rbase]
 jc .next
 jnz .overlap
 cmp byte [rcontinued],0
 jne .next
.overlap:
 cmp word [rnext],0ffffh
 jne .filter
 mov [rnext],bp
.filter:
 mov si,bx
 inc si
 cmp word [rfilter],0
 je .pitch
 cmp si,[rfilter]
 jne .next
.pitch:
 mov dx,bx
 cmp byte [lanes],0
 jne .place
 mov dx,[rhigh]
 sub dx,cx
 cmp dx,18
 ja .next
.place:
 imul di,dx,160
 add di,rbuffer+3*160
 add di,[rleft]
 ; Divide the clipped start and rounded-up exclusive end by cell
 ; duration. A very short hit is always at least one cell wide.
 cmp eax,[rspan]
 jbe .clip
 mov eax,[rspan]
.clip:
 add eax,[rstep]
 dec eax
 xor edx,edx
 div dword [rstep]
 mov cx,ax
 mov eax,[rstart]
 xor edx,edx
 div dword [rstep]
 add di,ax
 add di,ax
 sub cx,ax
 ja .colour
 mov cx,1
.colour:
 call lcolour
.draw:
 mov al,0deh
 cmp byte [rcontinued],0
 je .attack
 mov al,0dbh
.attack:
 mov [di],ax
 add di,2
 dec cx
 jz .next
 mov al,0dbh
.tail:
 mov [di],ax
 add di,2
 loop .tail
.next:
 inc bp
 jmp .scan
.finish:
 cmp word [rnext],0ffffh
 jne .remember
 mov [rnext],bp
.remember:
 mov ax,[rnext]
 mov [rfirst],ax
 pop es
 pop fs
 ret
rstart dd 0
rcontinued db 0

%include "LANES.INC"

