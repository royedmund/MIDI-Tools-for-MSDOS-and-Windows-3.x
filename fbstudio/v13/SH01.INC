; Roland GAIA SH-01. The VA synth is one part on a fixed channel.
; allocation 0ffh marks its source row; patch encodes group*64+index.
; Groups follow the SH-01 MIDI implementation bank-select table:
; User 87/0, USB memory 87/32, Preset 87/64, Preset PCM 88/64.
 ; Switch GM Parts off at the GAIA panel. No automatic GM2 writes.
%define GAIA_CH 14
shmsb db 87,87,87,88
shlsb db 0,32,64,64
shgroup db 'USER',0,'USB ',0,'PRST',0,'PCM ',0
shbuf db 'PRST A-1',0

; AL = patch byte (group*64+index). Select it on the VA channel.
shselect:
 pusha
 movzx di,al
 mov si,di
 shr si,6
 and di,63
 mov al,0b0h+GAIA_CH
 mov bh,[shmsb+si]
 xor bl,bl
 call msg
 mov al,0b0h+GAIA_CH
 mov bh,[shlsb+si]
 mov bl,32
 call msg
 mov al,0c0h+GAIA_CH
 call send
 mov ax,di
 call send
 mov cx,1
 call waitticks
 popa
 ret

; AL = patch byte. Format "PRST A-1" (or "PCM 1") into shbuf, SI=shbuf.
shlabel:
 push ax
 push bx
 push si
 push di
 movzx bx,al
 mov si,bx
 shr si,6
 imul si,5
 add si,shgroup
 mov di,shbuf
 mov cx,4
.copy:
 mov al,[si]
 mov [di],al
 inc si
 inc di
 loop .copy
 mov byte [di],' '
 inc di
 and bx,63
 cmp byte [shbuf],'P'
 jne .va
 cmp byte [shbuf+1],'C'
 je .pcm
.va:
 mov ax,bx
 shr ax,3
 add al,'A'
 mov [di],al
 inc di
 mov byte [di],'-'
 inc di
 mov ax,bx
 and ax,7
 add al,'1'
 mov [di],al
 inc di
 jmp .end
.pcm:
 mov ax,bx
 and ax,7
 add al,'1'
 mov [di],al
 inc di
.end:
 mov byte [di],0
 pop di
 pop si
 pop bx
 pop ax
 mov si,shbuf
 ret


