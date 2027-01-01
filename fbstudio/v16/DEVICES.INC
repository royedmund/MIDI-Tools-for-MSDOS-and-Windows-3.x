; The stopped Axiom screen owns FS (the idle SMF buffer). A device
; change loads its labels. Only a valid selection can reach MIDI OUT.
adev db 0
achan db 0
abank db 0,1,2
aprog db 0,20,0
alim db 128,48,64
amax db 1,5,4
afiles dw asc,afb,aga
amodel dw asci,afbi,agai
asci db 'SC55.INI   Roland',0
afbi db 'FB01.INI   Yamaha',0
agai db 'GAIA.INI   Roland',0
asc db 'SC55.INI',0
afb db 'FB01.INI',0
aga db 'GAIA.INI',0
acap db 'Device                 CH       Bank       PC       Instrument',0
anav db '1 SC-55  2 FB-01  3 GAIA   B Bank   +/- PC   Enter Send   Y Init',0
amap db 'Axiom CC20 device 0-2    CC21 bank index    Program Change selects and sends',0
aerr db 'Check device INI, channel or bank/program range.',0
aok db 'Sent. Play the Axiom. Release keys before changing device.',0
aready db 'Selection ready. Enter sends the patch and sets NOTE CH.',0
ano db 'No valid Init string. Nothing sent.',0
amsg dw aready
aheader db '[1]',13,10,'Channel=00',13,10,'Init='
aheadlen equ $-aheader
aname dw 0

ainit times 64 db 0
aload:
 mov byte [achan],255
 mov word [amsg],aerr
 movzx bx,byte [adev]
 mov al,bl
 add al,'1'
 mov [aheader+1],al
 shl bx,1
 mov dx,[afiles+bx]
 mov cx,8192
 call readini
 jc .bad
 cmp ax,8192
 jae .bad
 cmp ax,aheadlen+2
 jb .bad
 mov bp,ax
 mov ax,[fs:13]
 mov [aheader+13],ax
 call twoDigits
 jc .bad
 dec al
 cmp al,15
 ja .bad
 mov dl,al
 movzx bx,byte [adev]
 test bl,bl
 jnz .fixed
 cmp al,14
 jae .bad
 jmp .check
.fixed:
 add al,bl
 cmp al,16
 jne .bad
.check:
 xor si,si
.h:
 mov al,[aheader+si]
 cmp al,[fs:si]
 jne .bad
 inc si
 cmp si,aheadlen
 jb .h
.line:
 cmp si,bp
 jae .bad
 inc si
 cmp byte [fs:si-1],10
 jne .line
 mov [aname],si
 ; SC-55 has 128 slots, FB-01 has 240, GAIA has 200.
 mov ax,128
 test bx,bx
 jz .size
 mov ax,240
 cmp bx,1
 je .size
 mov ax,200
.size:
 imul ax,26
 add ax,si
 cmp ax,bp
 jne .bad
 mov [achan],dl
 mov word [amsg],aready
.bad:
 ret
; Program change on the A page is a command, never a recorded event.
; Keep running status intact while releasing any held keys.
acontrol:
 cmp ah,0c0h
 je .pc
 cmp ah,0b0h
 jne parse.normalmsg
 cmp bl,20
 jne .bank
 cmp bh,2
 ja .reject
 mov [adev],bh
 call aload
 jmp .paint
.bank:
 cmp bl,21
 jne parse.normalmsg
 movzx si,byte [adev]
 cmp bh,[amax+si]
 jae .reject
 mov [abank+si],bh
 mov byte [aprog+si],0
 mov word [amsg],aready
 jmp .paint
.pc:
 movzx si,byte [adev]
 call alimit
 cmp bl,al
 jae .reject
 mov [aprog+si],bl
 call asend
 jmp .paint
.reject:
 mov word [amsg],aerr
.paint:
 mov byte [dirty],1
 ret
alimit:
 mov al,[alim+si]
 cmp si,2
 jne .end
 cmp byte [abank+2],3
 jne .end
 mov al,8
.end:
 ret
adevicekey:
 movzx si,byte [adev]
 cmp al,13
 je .send
 or al,32
 cmp al,'y'
 je ainitgo
 cmp al,'b'
 je .bank
 cmp al,'+'
 je .plus
 cmp al,'='
 je .plus
 cmp al,'-'
 je .minus
 sub al,'1'
 cmp al,2
 ja main
 mov [adev],al
 call aload
 jmp xpaint
.bank:
 inc byte [abank+si]
 mov al,[abank+si]
 cmp al,[amax+si]
 jb .reset
 mov byte [abank+si],0
.reset:
 mov byte [aprog+si],0
 jmp .ready
.plus:
 call alimit
 inc byte [aprog+si]
 cmp [aprog+si],al
 jb .ready
 jmp .reset
.minus:
 cmp byte [aprog+si],0
 jne .dec
 call alimit
 mov [aprog+si],al
.dec:
 dec byte [aprog+si]
.ready:
 mov word [amsg],aready
 jmp xpaint
.send:
 call asend
 jmp xpaint
aindex:
 movzx ax,byte [abank+si]
 mul byte [alim+si]
 add al,[aprog+si]
 ret
asend:
 mov word [amsg],aerr
 cmp byte [achan],255
 je .end
 call releaseall
 mov al,[achan]
 mov [channel],al
 mov ah,al
 test si,si
 jz .sc
 mov ah,16
 call rset
 call aindex
 cmp si,2
 je .gaia
 push ax
 mov al,[system]
 mov [ypacket+3],al
 mov byte [ypacket+4],18h
 mov ax,0f01h
 call yset
 pop ax
 call yvoice
 mov byte [synced],0
 mov byte [stale],1
 jmp .ok
.gaia:
 call shselect
 jmp .ok
.sc:
 call rset
 mov al,[achan]
 or al,0b0h
 xor bx,bx
 call msg
 mov al,[achan]
 or al,0b0h
 mov bl,32
 call msg
 mov al,[achan]
 or al,0c0h
 mov bl,[aprog]
 call emit
.ok:
 mov word [amsg],aok
.end:
 ret
; Only Y can send an optional complete, validated manufacturer packet.
ainitgo:
 mov word [amsg],ano
 cmp byte [achan],255
 je xpaint
 mov si,aheadlen
 xor di,di
.next:
 cmp di,64
 jae xpaint
 call .hex
 shl al,4
 mov ah,al
 call .hex
 or al,ah
 mov [ainit+di],al
 inc di
 cmp al,0f7h
 je .complete
 cmp di,1
 jne .data
 cmp al,0f0h
 jne xpaint
 jmp .next
.data:
 test al,128
 jnz xpaint
 jmp .next
.complete:
 cmp di,5
 jb xpaint
 cmp byte [fs:si],13
 jne xpaint
 add si,2
 cmp si,[aname]
 jne xpaint
 ; Match manufacturer and model before forwarding custom data.
 mov al,41h
 cmp byte [adev],1
 je .yamaha
 cmp byte [adev],2
 je .gaia
 cmp byte [ainit+3],42h
 jne xpaint
 jmp .id
.gaia:
 cmp di,9
 jb xpaint
 cmp word [ainit+3],0
 jne xpaint
 cmp byte [ainit+5],41h
 jne xpaint
 jmp .id
.yamaha:
 cmp byte [ainit+2],75h
 jne xpaint
 mov al,43h
.id:
 cmp al,[ainit+1]
 jne xpaint
 mov si,ainit
 mov cx,di
 call atransmit
 mov word [amsg],aok
 jmp xpaint
.hex:
 mov al,[fs:si]
 inc si
 sub al,48
 cmp al,9
 jbe .ok
 sub al,17
 cmp al,5
 ja .bad
 add al,10
.ok:
 ret
.bad:
 pop ax
 jmp xpaint
adraw:
 mov ax,1b0ah
 mov si,acap
 call bartext
 movzx bx,byte [adev]
 shl bx,1
 mov si,[amodel+bx]
 mov ax,0f0bh
 call bartext
 mov ax,0b11h
 mov si,anav
 call bartext
 mov ax,0712h
 mov si,amap
 call bartext
 mov ax,0e16h
 mov si,[amsg]
 call bartext
 cmp byte [achan],255
 jne .ok
 mov si,aerr
 mov ax,0c16h
 jmp bartext
.ok:
 mov di,11*160+50
 movzx ax,byte [achan]
 inc ax
 mov cx,2
 call decimal
 movzx si,byte [adev]
 mov di,11*160+68
 movzx ax,byte [abank+si]
 mov cx,2
 call decimal
 cmp si,1
 jne .bankLabel
 mov di,11*160+76
 movzx ax,byte [abank+1]
 add ax,3
 mov cx,1
 call decimal
 mov word [es:11*160+74],0742h
.bankLabel:
 cmp si,2
 jne .pc
 movzx ax,byte [abank+2]
 imul ax,5
 push si
 mov si,shgroup
 add si,ax
 mov di,11*160+74
 mov ah,0bh
 call string
 pop si
.pc:
 mov di,11*160+90
 movzx ax,byte [aprog+si]
 mov cx,3
 call decimal
 call aindex
 imul si,ax,26
 add si,[aname]
 add si,4
 mov di,11*160+108
 mov cx,20
 mov ah,0bh
.label:
 mov al,[fs:si]
 inc si
 stosw
 loop .label
 ret

atransmit:
 pusha
 jmp packetout
