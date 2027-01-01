; FBKEYS 1.0 - standalone DOS Sound Blaster DSP MIDI bridge
; nasm -f bin FBKEYS.ASM -o FBKEYS.COM
bits 16
org 100h
start:
 cld
 mov es,[2ch]
 xor di,di
.next:
 cmp byte [es:di],0
 je badenv
 mov si,envname
 mov cx,8
 push di
 repe cmpsb
 pop di
 je .found
 xor al,al
 mov cx,0ffffh
 repne scasb
 jmp .next
.found:
 add di,8
.scan:
 mov al,[es:di]
 inc di
 test al,al
 jz badenv
 and al,0dfh
 cmp al,'A'
 jne .scan
 cmp byte [es:di],'2'
 jne badenv
 cmp byte [es:di+2],'0'
 jne badenv
 mov al,[es:di+1]
 sub al,'0'
 cmp al,1
 jb badenv
 cmp al,8
 ja badenv
 mov ah,2
 shl al,4
 mov [base],ax
 push ds
 pop es
 call reset
 jc fail
 mov al,0e1h
 call send
 call readwait
 jc fail
 mov [ver],al
 call readwait
 jc fail
 cmp byte [ver],2
 jb fail
 mov al,34h
 call send
 mov ax,3
 int 10h
 mov ah,1
 mov cx,2000h
 int 10h
 call paint
 call setup
main:
 mov dx,[base]
 add dx,14
 in al,dx
 test al,80h
 jz .keys
 sub dx,4
 in al,dx
 call parse
.keys:
 mov ah,1
 int 16h
 jnz key
 xor ah,ah
 int 1ah
 cmp dx,[last]
 je main
 mov [last],dx
 cmp byte [delaycc],0
 je .draw
 dec byte [delaycc]
 jnz .draw
 mov al,[target]
 cmp al,[voice]
 je .draw
 mov [voice],al
 call setup
.draw:
 call values
 jmp main
key:
 xor ah,ah
 int 16h
 cmp al,27
 je quit
 or al,20h
 cmp al,'k'
 jne .normal
 mov byte [delaycc],0
 cmp byte [knob],255
 je .learn
 mov byte [knob],255
 jmp main
.learn:
 mov byte [knob],254
 jmp main
.normal:
 cmp al,'p'
 je .panic
 cmp al,'t'
 je .test
 cmp al,'s'
 je .set
 cmp al,'n'
 je .next
 cmp al,'b'
 je .prev
 cmp al,'v'
 je .up
 cmp al,'c'
 je .down
 jmp main
.panic:
 mov byte [delaycc],0
 call panic
 jmp main
.test:
 call panic
 mov bl,60
 mov bh,88
 mov al,9fh
 call msg
 mov cx,7
 call waitticks
 call panic
 jmp main
.next:
 cmp byte [voice],30
 jae main
 inc byte [voice]
 jmp .set
.prev:
 cmp byte [voice],16
 jbe main
 dec byte [voice]
.set:
 call setup
 jmp main
.up:
 cmp byte [volume],127
 jae main
 inc byte [volume]
 jmp .vol
.down:
 cmp byte [volume],0
 je main
 dec byte [volume]
.vol:
 call level
 jmp main
quit:
 call panic
 mov cx,2
 call waitticks
 call reset
 mov ax,3
 int 10h
 mov ax,4c00h
 int 21h
badenv:
 mov dx,envmsg
 jmp error
fail:
 mov dx,err
error:
 mov ah,9
 int 21h
 mov ax,4c01h
 int 21h

; DSP reset, minimum pulse using port reads, bounded status waits
reset:
 mov dx,[base]
 add dx,6
 mov al,1
 out dx,al
 mov cx,64
.r:
 in al,dx
 loop .r
 xor al,al
 out dx,al
 call readwait
 jc .bad
 cmp al,0aah
 jne .bad
 clc
 ret
.bad:
 stc
 ret
readwait:
 mov dx,[base]
 add dx,14
 xor cx,cx
.r:
 in al,dx
 test al,80h
 jnz .ok
 loop .r
 stc
 ret
.ok:
 sub dx,4
 in al,dx
 clc
 ret
send:
 push ax
 push cx
 mov dx,[base]
 add dx,12
 xor cx,cx
.busy:
 in al,dx
 test al,80h
 jz .ok
 loop .busy
 call reset
 jmp fail
.ok:
 pop cx
 pop ax
 out dx,al
 ret
waitticks:
 push bp
 mov bp,cx
 xor ah,ah
 int 1ah
 mov si,dx
.w:
 xor ah,ah
 int 1ah
 sub dx,si
 cmp dx,bp
 jb .w
 pop bp
 ret
; AL status BL data1 BH data2
msg:
 call send
 mov al,bl
 call send
 mov al,bh
 jmp send
panic:
 mov byte [delaycc],0
 mov bx,64
 mov al,0bfh
 call msg
 mov bx,123
 mov al,0bfh
 call msg
 ; Explicit note-offs for all forwarded keys still down
 xor bx,bx
.loop:
 cmp byte [held+bx],0
 je .next
 mov byte [held+bx],0
 mov al,8fh
 call msg
.next:
 inc bx
 cmp bx,128
 jb .loop
 mov bx,4000h
 mov al,0efh
 jmp msg
setup:
 call panic
 mov cx,2
 call waitticks
 mov al,[voice]
 mov [patch],al
 mov si,syx
 mov bp,3
.more:
 mov cx,8
.byte:
 lodsb
 call send
 loop .byte
 push si
 mov cx,5
 call waitticks
 pop si
 dec bp
 jnz .more
 mov bx,400ah
 mov al,0bfh
 call msg
level:
 mov bl,7
 mov bh,[volume]
 mov al,0bfh
 jmp msg

; Running status survives real-time bytes. System common and SysEx cancel it.
parse:
 cmp al,0f8h
 jae .ret
 test al,80h
 jz .data
 mov byte [partial],0
 cmp al,0f0h
 jb .save
 xor al,al
.save:
 mov [status],al
.ret:
 ret
.data:
 mov ah,[status]
 test ah,ah
 jz .ret
 mov dl,ah
 and dl,15
 inc dl
 mov [channel],dl
 and ah,0f0h
 cmp ah,0c0h
 je .ret
 cmp ah,0d0h
 je .pressure
 cmp byte [partial],0
 jne .complete
 mov [first],al
 inc byte [partial]
 ret
.pressure:
 mov bl,al
 mov al,0dfh
 call send
 mov al,bl
 call send
 jmp .count
.complete:
 mov byte [partial],0
 mov bl,[first]
 mov bh,al
 cmp ah,0b0h
 jne .notes
 cmp bl,120
 jae .cc
 cmp byte [knob],254
 jne .mapped
 mov [knob],bl
.mapped:
 cmp bl,[knob]
 jne .ordinary
 ; Absolute 0..127 selects 15 factory voices. Debounce using BIOS clock.
 mov dl,15
 mul dl
 shr ax,7
 add al,16
 mov [target],al
 mov byte [delaycc],6
 ret
.ordinary:
 cmp bl,7
 jne .cc
 mov [volume],al
 jmp .forward
.cc:
 cmp bl,1
 je .forward
 cmp bl,10
 je .forward
 cmp bl,11
 je .forward
 cmp bl,64
 je .forward
 cmp bl,120
 je .stop
 cmp bl,123
 jne .ret
.stop:
 call panic
 ret
.notes:
 cmp ah,90h
 ja .forward
 xor dx,dx
 mov dl,bl
 mov si,dx
 mov byte [held+si],0
 cmp ah,90h
 jne .forward
 test al,al
 jz .forward
 mov [held+si],al
 mov [note],bl
 mov [vel],al
.forward:
 mov al,ah
 or al,15
 call msg
.count:
 inc word [events]
 ret

; 80x25 colour text screen
%macro line 4
 mov di,(%1*80+%2)*2
 mov ah,%3
 mov si,%4
 call puts
%endmacro
puts:
 lodsb
 test al,al
 jz .done
 stosw
 jmp puts
.done:
 ret
screen:
 mov ax,0b800h
 mov es,ax
 ret
paint:
 call screen
 xor di,di
 mov cx,2000
 mov ax,1720h
 rep stosw
 line 1,4,1fh,title1
 line 3,4,1bh,route
 line 6,4,17h,labels
 line 10,4,17h,labels2
 line 14,4,1bh,info
 line 15,4,1bh,learn
 line 17,4,1fh,keys
 line 19,4,1fh,keys2
 line 22,4,70h,footer
values:
 call screen
 line 15,31,1eh,offtext
 mov al,[knob]
 cmp al,255
 je .ready
 cmp al,254
 jne .mapped
 line 15,31,1eh,waiting
 jmp .ready
.mapped:
 line 15,31,1eh,active
 mov di,(15*80+34)*2
 mov al,[knob]
 call number
.ready:
 mov di,(7*80+4)*2
 mov al,[voice]
 inc al
 call number
 mov al,[voice]
 sub al,16
 mov ah,8
 mul ah
 mov si,names
 add si,ax
 mov di,(7*80+10)*2
 mov ah,1eh
 call puts
 mov di,(7*80+31)*2
 mov al,[volume]
 call number
 mov di,(7*80+51)*2
 mov al,[channel]
 call number
 mov di,(11*80+4)*2
 mov al,[note]
 call number
 mov di,(11*80+31)*2
 mov al,[vel]
 call number
 mov di,(11*80+51)*2
 mov ax,[events]
 jmp decimal
number:
 xor ah,ah
decimal:
 mov cx,5
 mov bx,10
.d:
 xor dx,dx
 div bx
 push dx
 loop .d
 mov cx,5
 xor bx,bx
.o:
 pop ax
 or bl,al
 jnz .digit
 cmp cx,1
 je .digit
 mov al,32
 jmp .show
.digit:
 add al,48
.show:
 mov ah,1eh
 stosw
 loop .o
 ret

envname db 'BLASTER='
envmsg db 'Set BLASTER to match the card, e.g. SET BLASTER=A240 I5 D1 T3',13,10,'$'
err db 'No compatible Sound Blaster DSP response. Check BLASTER and reboot.',13,10,'$'
title1 db 'FB KEYS    /    YAMAHA FB-01                                 DOS 1.0',0
route db 'MIDI IN   All channels     >     Instrument 1    /    MIDI OUT   16',0
labels db 'BANK 4   VOICE             VOLUME              INPUT CHANNEL',0
labels2 db 'LAST NOTE                  VELOCITY            SENT EVENTS',0
info db 'System 1   |   Sound Blaster DSP UART   |   Release keys before edits',0
keys db '[B] Previous     [N] Next voice       [C] Volume -     [V] Volume +',0
keys2 db '[T] Test note    [S] Send setup       [P] Panic        [Esc] Exit',0
learn db '[K] Voice knob learn/off',0
offtext db 'Off                              ',0
waiting db 'Move an absolute knob            ',0
active db 'CC        (K clears)             ',0
knob db 255
target db 20
delaycc db 0
footer db '  Play the keyboard. Use P to release held notes and centre pitch.  ',0
names db 'NewEP2 ',0,'NewEP3 ',0,'NewEP4 ',0,'NewEP5 ',0
 db 'EPiano1',0,'EPiano2',0,'EPiano3',0,'EPiano4',0,'EPiano5',0
 db 'HighTin',0,'HardTin',0,'PercPf ',0,'WoodPf ',0,'EPStrng',0,'EPBrass',0
syx db 0f0h,43h,75h,0,18h,1,15,0f7h
 db 0f0h,43h,75h,0,18h,4,3,0f7h
 db 0f0h,43h,75h,0,18h,5
patch db 20,0f7h
base dw 0
ver db 0
last dw 0
voice db 20
volume db 102
channel db 0
note db 0
vel db 0
events dw 0
status db 0
partial db 0
first db 0
held times 128 db 0
