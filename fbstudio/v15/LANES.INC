; Default roll layout. Each source has a stable row even if C swaps
; its physical output. The optional keyboard layout uses the same take.
lanes db 1
rwidth dw 50
rleft dw 56                     ; column 28, expressed in VGA bytes
rheight dw 17                   ; ruler + 16 channels
rheading db ' IN  INSTRUMENT         OUT',0
lhelp db '  I  Pitch view     Click a name for pitches     Left/Right Page    +/- Zoom',0
lfoot db '  K Back    Space Play/Stop   < Page >   I Pitch   Tab CH    - Zoom +    S Stop ',0
lunknown db 'Unspecified',0
lpatch db 'Single voice',0
lkit db 'Standard Kit',0
ldrum db 'Drum Kit ',0
; GM drum programs are zero-based on the wire. Unrecognised kits
; keep their one-based number rather than borrowing a melodic name.
lkits db 8,16,24,25,32,40,48,56,255
lkitptr dw lroom,lpower,lelect,l808,ljazz,lbrush,lorch,lsfx
lroom db 'Room Kit',0
lpower db 'Power Kit',0
lelect db 'Electronic Kit',0
l808 db 'TR-808 Kit',0
ljazz db 'Jazz Kit',0
lbrush db 'Brush Kit',0
lorch db 'Orchestra Kit',0
lsfx db 'SFX Kit',0
lpg times 16 db 0
lrefresh db 0

; While playing, observe supplies the program most recently sent to
; each output. When stopped, replay only program metadata up to the
; page start. This scan never dispatches MIDI or touches currentEvt.
lprograms:
 mov si,firstpg
 mov di,lpg
 mov cx,16
 rep movsb
 cmp byte [mode],2
 je .live
 cmp dword [rbase],0
 je .done
 push es
 xor bp,bp
.scan:
 cmp bp,[count]
 jae .finish
 mov di,bp
 call eventaddr
 mov eax,[es:di]
 cmp eax,[rbase]
 ja .finish
 inc bp
 mov al,[es:di+4]
 mov ah,al
 and ah,0f0h
 cmp ah,0c0h
 jne .scan
 and ax,15
 mov bx,ax
 mov al,[es:di+5]
 inc al
 mov [lpg+bx],al
 jmp .scan
.finish:
 pop es
 ret
.live:
 xor si,si
.next:
 mov bx,si
 cmp byte [native],2
 jne .read
 movzx bx,byte [outch+si]
.read:
 mov al,[programs+bx]
 test al,al
 jz .more
 mov [lpg+si],al
.more:
 inc si
 cmp si,16
 jb .next
.done:
 ret

; BX = source (0..15). Use the same colour for its name and bars.
lcolour:
 mov ah,0bh
 cmp byte [native],0
 je .done
 cmp bx,9
 jne .melody
 mov ah,0eh
 ret
.melody:
 cmp byte [native],2
 jne .done
 cmp byte [allocation+bx],0ffh
 jne .notgaia
 mov ah,0ch
 ret
.notgaia:
 cmp byte [allocation+bx],0
 jne .done
 mov ah,0ah
.done:
 ret

; Print the selected patch at ES:DI. A single-channel take may have
; no program at all. Only use a Yamaha name after a validated read.
lname:
 call lcolour
 cmp byte [native],0
 jne .multi
 mov si,lpatch
 cmp byte [synced],0
 je string
 mov si,voice
 mov cx,7
.print:
 lodsb
 cmp al,32
 jb .dot
 cmp al,126
 jbe .put
.dot:
 mov al,'.'
.put:
 stosw
 loop .print
 ret
.multi:
 cmp bx,9
 je .drums
 cmp byte [native],2
 jne .gm
 cmp byte [allocation+bx],0ffh
 jne .notgaia
 mov al,[patch+bx]
 call shlabel
 jmp string
.notgaia:
 cmp byte [allocation+bx],0
 je .gm
 movzx si,byte [patch+bx]
 shl si,3
 add si,romnames
 jmp string
.gm:
 movzx si,byte [lpg+bx]
 test si,si
 jnz .lookup
 mov si,lunknown
 jmp string
.lookup:
 dec si
 imul si,21
 add si,gmlist
 jmp string
.drums:
 mov al,[lpg+bx]
 mov si,lkit
 cmp al,1
 jbe string
 dec al
 xor si,si
.kit:
 cmp byte [lkits+si],255
 je .number
 cmp al,[lkits+si]
 je .found
 inc si
 jmp .kit
.found:
 shl si,1
 mov si,[lkitptr+si]
 jmp string
.number:
 mov si,ldrum
 call string
 movzx ax,byte [lpg+9]
 mov cx,3
 jmp decimal

; 28 text columns for IN, patch and OUT. Five groups of ten cells
; give a 2.5, 5 or 10 second page, depending on the zoom level.
ldraw:
 mov di,rbuffer+320
 mov si,rheading
 mov ah,1bh
 call string
 mov word [rrow],0
.row:
 mov bx,[rrow]
 imul di,bx,160
 add di,rbuffer+3*160
 push di
 add di,2
 lea ax,[bx+1]
 mov cx,2
 call decimal
 add di,4
 mov bx,[rrow]
 mov si,bx
 shl si,1
 cmp word [rnkeys+si+2],0
 je .grid
 call lname
 pop di
 push di
 mov bx,[rrow]
 lea ax,[bx+1]
 cmp ax,[rfilter]
 jne .out
 mov word [es:di],0f10h
.out:
 add di,50
 mov ax,bx
 cmp byte [native],2
 jne .other
 mov al,[outch+bx]
 jmp .number
.other:
 cmp byte [native],0
 jne .number
 mov al,[channel]
.number:
 inc ax
 mov cx,2
 call decimal
.grid:
 pop di
 add di,56
 mov dx,5
.group:
 mov ax,08b3h
 stosw
 mov ax,0820h
 mov cx,9
 rep stosw
 dec dx
 jnz .group
 inc word [rrow]
 cmp word [rrow],16
 jb .row
 ret

; A left click on an active name isolates that channel in pitch view.
; Returning to the instrument layout restores the full ensemble.
lpick:
 cmp byte [lanes],0
 je main
 cmp cx,224
 jae main
 shr dx,3
 sub dx,3
 cmp dx,15
 ja main
 mov bx,dx
 shl bx,1
 cmp word [rnkeys+bx+2],0
 je main
 inc dx
 mov [rfilter],dx
 call rcenter
ltoggle:
 xor byte [lanes],1
 jz .pitch
 mov word [rfilter],0
 mov word [rwidth],50
 mov word [rleft],56
 mov word [rheight],17
 jmp rzoom
.pitch:
 mov word [rwidth],70
 mov word [rleft],16
 mov word [rheight],20
 jmp rzoom

