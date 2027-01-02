mouse db 0
previous db 0
dirty db 0
selected dw fields+12
notice dw welcome
welcome db 'G reads the voice. Local values are estimates until a valid reply.',0
changed db 'Local settings changed. G reads the selected instrument.',0
idle db 'READY',0
rec db 'REC',0
run db 'PLAY',0
states dw idle,rec,run
%include "PANEL.INC"
panel incbin "PANEL.BIN"
; AX points to a zero-terminated status message. This path jumps back
; to the input loop, so callers enter with JMP rather than CALL.
status:
 mov byte [exitSave],0
 mov [notice],ax
 call draw
 jmp main
; Each six-byte field descriptor contains column, row, byte offset,
; mask, bit shift and display bias. The buttons label marks the end.
nextfield:
 add word [selected],6
 cmp word [selected],buttons
 jb repaint
 mov word [selected],fields
 jmp repaint
prevfield:
 cmp word [selected],fields
 jne .dec
 mov word [selected],buttons
.dec:
 sub word [selected],6
repaint:
 call draw
 jmp main
minus:
 mov dl,-1
 jmp adjust
plus:
 mov dl,1
; The keyboard and mouse both arrive here with DL set to +1 or -1.
; Block changes during input tests, transport and pending voice reads.
adjust:
 cmp byte [listen],0
 jne main
 cmp byte [mode],0
 jne main
 cmp byte [waiting],0
 jne main
 mov si,[selected]
 cmp byte [si+2],64
 jae .allowed
 cmp byte [stale],0
 je .allowed
 mov ax,readagain
 jmp status
.allowed:
 push dx
 cmp byte [si+2],66
 jne .go
 call silence
.go:
 pop dx
 call value
 add al,dl
 cmp dl,1
 jne .down
 cmp al,[si+3]
 ja main
 test al,al
 jz main
 jmp .merge
.down:
 cmp al,255
 je main
; Clear only the selected bits, then insert the shifted value. For
; example feedback and algorithm occupy the same Yamaha byte. The slot
; is a full byte with a decimal limit of 98.
.merge:
 mov ah,[si+3]
 cmp bx,67
 jne .mask
 mov ah,255
.mask:
 shl ah,cl
 not ah
 and [voice+bx],ah
 shl al,cl
 or [voice+bx],al
; Offsets 0 to 63 are voice data. The four bytes after them belong to
; the PC selectors. Changing the target invalidates the previous
; voice.
 cmp bx,64
 jb edit
 cmp bx,66
 jae .local
 mov byte [synced],0
 mov dword [voice],"LOCA"
 mov dword [voice+4],"L  "
.local:
 mov ax,changed
 jmp status
value:
 movzx bx,byte [si+2]
 mov al,[voice+bx]
 mov cl,[si+4]
 shr al,cl
 cmp bx,67
 je .slot
 and al,[si+3]
.slot:
 ret
; INT 33h returns button bits and coordinates. Keep newly pressed
; buttons only, so holding a button does not repeat an edit.
checkmouse:
 cmp byte [mouse],0
 je main
 mov ax,3
 int 33h
 cmp byte [graph],0
 jne pmouse
 mov al,[previous]
 mov [previous],bl
 not al
 and bl,al
 jz main
 cmp byte [fshown],0
 jne fmouse
 cmp byte [extra],0
 jne xmouse
 cmp byte [bactive],0
 jne bmouse
 cmp byte [roll],0
 jne rmouse
 cmp byte [config],0
 jne cmouse
 cmp byte [viewing],0
 jne vmouse
 cmp byte [mactive],0
 jne mmouse
 test bl,4
 jnz stop
 shr cx,3
 shr dx,3
 mov si,buttons
.button:
 cmp byte [si],255
 je .fields
 cmp dh,0
 jne main
 cmp dl,[si+1]
 jne .next
 cmp cl,[si]
 jb .next
 cmp cl,[si+2]
 jae .next
 test bl,1
 jz main
 mov al,[si+3]
 jmp action
.next:
 add si,4
 jmp .button
; Compare the pointer with the nine cells of each value control. Right
; click always subtracts, even over the plus symbol.
.fields:
 mov si,fields
.find:
 cmp dl,[si+1]
 jne .more
 mov al,cl
 sub al,[si]
 cmp al,9
 jae .more
 mov [selected],si
 test bl,2
 jnz minus
 cmp al,3
 jb minus
 jmp plus
.more:
 add si,6
 cmp si,buttons
 jb .find
 jmp main
hide:
 cmp byte [mouse],0
 je .video
 mov ax,2
 int 33h
.video:
 push word 0b800h
 pop es
 cld
 ret
; Hide the text mouse while changing video memory. Copy the static
; panel first and overlay the live field values and file names.
draw:
 cmp byte [graph],0
 jne pdraw
 cmp byte [roll],0
 jne rdraw
 cmp byte [config],0
 jne cdraw
 cmp byte [mactive],0
 jne mdraw
 call hide
 xor di,di
 mov si,panel
 call unpack
 call dashboard
 mov di,23*160+114
 mov ah,30h
 call looptext
 mov di,2*57
 mov ax,[base]
 call hexword
 mov di,2*71
 mov ah,1bh
 mov al,[mouse]
 test al,al
 jz .absent
 cmp al,3
 jbe .buttons
 mov al,2
.buttons:
 add al,48
 stosw
 mov al,'B'
 stosw
 jmp .fields
.absent:
 mov al,'-'
 stosw
.fields:
 mov si,fields
.field:
 movzx di,byte [si+1]
 imul di,160
 movzx ax,byte [si]
 shl ax,1
 add di,ax
 mov ah,1fh
 cmp si,[selected]
 jne .normal
 mov ah,30h
.normal:
 push di
 mov cx,9
.col:
 mov [es:di+1],ah
 add di,2
 loop .col
 pop di
 add di,6
 call value
 add al,[si+5]
 movzx ax,al
 mov cx,3
 call decimal
 add si,6
 cmp si,buttons
 jb .field
 mov di,4*160+20
 mov si,voice
 mov cx,7
 mov ah,1eh
.name:
 lodsb
 cmp al,32
 jb .dot
 cmp al,126
 jbe .ok
.dot:
 mov al,'.'
.ok:
 stosw
 loop .name
 call namefile
 mov di,24*160+28
 mov si,filename
 mov ah,0bh
 call string
 mov di,16*160+126
 mov ah,1fh
 mov si,filename
 cmp byte [bsource],0
 je .nosrc
 mov si,bsource
.nosrc:
 call string
 mov di,16*160+16
 movzx bx,byte [mode]
 shl bx,1
 mov si,[states+bx]
 cmp byte [over],0
 je .regular
 mov si,ovlabel
.regular:
 call string
 mov di,22*160+4
 mov si,[notice]
 call string
 jmp dynamic
; Each full-screen tool owns its display. On the editor, dirty = 1
; refreshes the counters only and dirty = 2 repaints the panel.
refresh:
 cmp byte [extra],0
 jne xdraw
 cmp byte [config],0
 jne .clear
 cmp byte [bactive],0
 je .normal
.clear:
 mov byte [dirty],0
 ret
.normal:
 cmp byte [viewing],0
 jne vrefresh
 cmp byte [mactive],0
 jne mrefresh
 cmp byte [dirty],2
 je draw
 call hide
dynamic:
 mov word [es:16*160+12],1f20h
 cmp byte [unsaved],0
 je .clean
 mov word [es:16*160+12],1e2ah
.clean:
 mov byte [dirty],0
 mov di,16*160+56
 mov ax,[count]
 mov cx,4
 cmp ax,10000
 jb .short
 inc cx
.short:
 call decimal
 mov di,15*160+22
 mov ax,[rxcount]
 mov cx,5
 call decimal
 mov di,15*160+48
 mov ax,[notes]
 mov cx,5
 call decimal
 mov di,15*160+74
 mov al,[lastbyte]
 call hexbyte
 mov byte [es:di],32
 cmp byte [overflow],0
 je .okrx
 mov byte [es:di],'!'
.okrx:
 mov si,midibytes
 mov di,16*160+98
 mov cx,3
.loop:
 lodsb
 call hexbyte
 add di,2
 loop .loop
showmouse:
 push ds
 pop es
 cmp byte [mouse],0
 je .done
 mov ax,1
 int 33h
.done:
 ret
string:
 lodsb
 test al,al
 jz .done
 stosw
 jmp string
.done:
 ret
; Write AX in exactly CX decimal cells. Change characters only so the
; selection colour underneath stays intact.
decimal:
 mov bx,10
 mov bp,cx
.more:
 xor dx,dx
 div bx
 push dx
 loop .more
 mov cx,bp
.out:
 pop ax
 add al,48
 mov [es:di],al
 add di,2
 loop .out
 ret
hexword:
 push ax
 mov al,ah
 call nibble
 pop ax
hexbyte:
 push ax
 shr al,4
 call nibble
 pop ax
nibble:
 and al,15
 add al,48
 cmp al,57
 jbe .write
 add al,7
.write:
 mov [es:di],al
 add di,2
 ret


; Keep the active playback mode visible even after transient status
; messages replace the bottom help line. The star marks a RAM-only edit.
dashNote db 'NOTE CH',0
dashFile db 'FILE CH',0
dashPad db 'CH 10',0
dashKeys db 'KEYS',0
dashboard:
 mov di,24*160+4
 mov ah,30h
 cmp byte [dRun],0
 je .dr
 mov ah,4fh
.dr:
 mov si,dButton
 call string
 mov ah,1fh
 mov di,21*160+50
 mov si,dashNote
 cmp byte [native],0
 je .route
 mov si,dashFile
 cmp byte [native],1
 je .route
 call rigName
 mov cx,4
.short:
 lodsb
 stosw
 loop .short
 jmp .pads
.route:
 call string
.pads:
 mov di,21*160+90
 mov si,dashKeys
 cmp byte [splitpad],0
 je .label
 mov si,dashPad
.label:
 call string
 mov di,21*160+134
 mov si,lpno
 cmp byte [remote],0
 je .remote
 mov si,lpyes
.remote:
 call string
 cmp byte [canUndo],0
 jne .done
 mov di,21*160+2
 mov ax,1720h
 mov cx,8
 rep stosw
.done:
 ret
