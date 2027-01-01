%include "SB.INC"
; Test output first. 9Fh selects Note On for channel 16 and 3Ch is
; middle C. Send the matching Note Off after ten BIOS ticks.
ready:
 mov dx,info
 mov ah,9
 int 21h
 mov al,9fh
 mov bx,603ch
 call msg
 mov cx,10
 call waitticks
 mov al,8fh
 mov bx,60
 call msg
; Display the high and low hex digits of each received byte. Nothing
; is echoed, so this isolates the input cable from the player.
.poll:
 mov ah,1
 int 16h
 jnz .exit
 call receive
 jc .poll
 mov bl,al
 shr al,4
 call digit
 mov al,bl
 call digit
 mov al,32
 call put
 jmp .poll
; Consume the exit key, release channel 16, allow time for
; transmission and return the DSP to normal operation.
.exit:
 xor ah,ah
 int 16h
 mov al,0bfh
 mov bx,123
 call msg
 mov cx,2
 call waitticks
 call reset
 mov ax,4c00h
 int 21h
digit:
 and al,15
 add al,'0'
 cmp al,'9'
 jbe put
 add al,7
put:
 push bx
 mov ah,0eh
 mov bx,7
 int 10h
 pop bx
 ret
fault:
 call reset
 jmp fail
info db 'DSP UART   |   Middle C on CH16   |   MIDI IN hex after note   |   Any key exits',13,10,'$'

