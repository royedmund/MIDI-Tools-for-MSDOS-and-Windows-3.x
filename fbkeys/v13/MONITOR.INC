; Relative input decoders. Operate in actual parameter units, not CC bins.
modvalue db 0
exprvalue db 127
sources dw voice,bank,volume,pan,modvalue,exprvalue,floor,ceiling
lower db 1,3,0,0,0,0,1,1
upper db 48,7,127,127,127,127,127,127
; SI selects the knob and BH is the incoming CC value. Decode the
; signed movement, multiply by the step and clamp to the parameter
; range. Return carry set if nothing changed.
relative:
 movzx ax,bh
 cmp byte [modes+si],1
 jne .twos
 sub ax,64
 jmp .delta
; In seven-bit two's complement, 127 means minus one. In sign
; magnitude, 65 means minus one.
.twos:
 cmp byte [modes+si],2
 jne .sign
 cmp al,64
 jb .delta
 sub ax,128
 jmp .delta
.sign:
 cmp al,64
 jb .delta
 sub ax,64
 neg ax
.delta:
 test ax,ax
 jz .zero
 movzx dx,byte [steps+si]
 imul ax,dx
 mov di,si
 shl di,1
 mov di,[sources+di]
 movzx dx,byte [di]
 add ax,dx
 movzx dx,byte [lower+si]
 cmp ax,dx
 jge .hi
 mov ax,dx
.hi:
 movzx dx,byte [upper+si]
 cmp ax,dx
 jle .ok
 mov ax,dx
.ok:
 cmp al,[di]
 je .zero
 clc
 ret
.zero:
 stc
 ret

monactive db 0
selected dw 0
probephase db 0
suggest db 255
samplecount dw 0
samples times 6 db 0
tracebuf times 32 db 0
hint dw intro
intro db 'Select B1-B8 with 1-8. D tests a learned knob. Raw input only.',0
noroute db 'Unassigned. Return with M, press the knob number, then turn it.',0
rightmsg db 'Turn slowly CLOCKWISE at least 3 clicks. Press Space when done.',0
leftmsg db 'Turn slowly ANTICLOCKWISE at least 3 clicks. Press Space when done.',0
unknown db 'Ambiguous. Retry with D or choose manually with R.',0
applied db 'Mode set. M returns to play. W on the play screen saves settings.',0
titlem db 'FB KEYS   /   MIDI MONITOR                         1.3   |   THRU PAUSED',0
headm db 'KNOB      IN CH       CC       MODE                   STEP',0
colsm db 'NEWEST FIRST       CHANNEL       DATA 1      DATA 2       SLOT',0
rightlab db 'CW',0
leftlab db 'CCW',0
guide db 'Suggested',0
keysm db '[1-8] Knob    [D] Detect    [Enter] Apply suggestion    [R] Cycle mode',0
morem db '[+/-] Step 1-8     [M/Esc] Return to play    [P] Panic',0
modelist dw mabs,centre,twos,sign
mabs db 'Absolute',0
centre db 'Relative 64',0
twos db 'Twos complement',0
sign db 'Sign magnitude',0
evnames dw noff,non,poly,cclabel,program,pressure,bend
noff db 'Note off',0
non db 'Note on',0
poly db 'Poly press',0
cclabel db 'CC',0
program db 'Program',0
pressure db 'Pressure',0
bend db 'Bend',0
none db '   --',0
erase db '                                                                        ',0

; Entry from parser with AH status high nibble, BL and BH data.
; Move seven four-byte rows down before inserting the newest event.
; Copy backwards because the regions overlap, then restore forward
; string operations.
capture:
 push bx
 push ax
 push ds
 pop es
 mov si,tracebuf+27
 mov di,tracebuf+31
 mov cx,28
 std
 rep movsb
 cld
 pop ax
 pop bx
 mov [tracebuf],ah
 mov dl,[channel]
 mov [tracebuf+1],dl
 mov [tracebuf+2],bx
 cmp ah,0b0h
 jne .done
 cmp byte [probephase],0
 je .done
 mov si,[selected]
 cmp dl,[channels+si]
 jne .done
 cmp bl,[ids+si]
 jne .done
 mov di,[samplecount]
 cmp di,6
 jae .done
 cmp byte [probephase],1
 jne .record
 cmp di,3
 jae .done
.record:
 mov [samples+di],bh
 inc word [samplecount]
.done:
 ret

; Release any held keys before pausing forwarding. The parser sends
; events to capture while this screen owns the keyboard.
enterMonitor:
 call panic
 mov byte [learning],255
 mov byte [series],0
 mov byte [monactive],1
 call screen
 xor di,di
 mov ax,1720h
 mov cx,2000
 rep stosw
 line 1,4,1fh,titlem
 line 3,4,1bh,headm
 line 6,4,1bh,colsm
 line 16,4,1bh,rightlab
 line 16,25,1bh,leftlab
 line 16,47,1bh,guide
 line 21,4,1fh,keysm
 line 23,4,1fh,morem
 jmp resetguide
; Monitor key handler. Number keys change the selected knob. R cycles
; modes manually and Enter accepts a proposed mode.
monkey:
 cmp al,27
 je leaveMonitor
 cmp al,13
 je accept
 cmp al,' '
 je advance
 cmp al,'+'
 je faster
 cmp al,'='
 je faster
 cmp al,'-'
 je slower
 cmp al,'1'
 jb .cmd
 cmp al,'8'
 ja .cmd
 sub al,'1'
 mov [selected],al
 jmp resetguide
.cmd:
 or al,20h
 cmp al,'m'
 je leaveMonitor
 cmp al,'d'
 je detect
 cmp al,'p'
 jne .cycle
 call panic
 jmp main
.cycle:
 cmp al,'r'
 jne main
 mov si,[selected]
 inc byte [modes+si]
 and byte [modes+si],3
 jmp resetguide
faster:
 mov si,[selected]
 cmp byte [steps+si],8
 jae main
 inc byte [steps+si]
 jmp main
slower:
 mov si,[selected]
 cmp byte [steps+si],1
 jbe main
 dec byte [steps+si]
 jmp main
leaveMonitor:
 mov byte [monactive],0
 mov word [notice],ready
 call paint
 jmp main
resetguide:
 mov word [hint],intro
 mov byte [probephase],0
 mov word [samplecount],0
 mov byte [suggest],255
 jmp main
; Collect three matching clockwise CC values, then three anticlockwise
; values. Other channel traffic can still appear in the event list.
detect:
 mov si,[selected]
 mov word [hint],noroute
 cmp byte [kind+si],2
 jne main
 mov word [hint],rightmsg
 mov byte [probephase],1
 mov word [samplecount],0
 mov byte [suggest],255
 jmp main
accept:
 mov al,[suggest]
 cmp al,3
 ja main
 mov si,[selected]
 mov [modes+si],al
 mov word [hint],applied
 jmp main
; Space moves to the next direction only once three values have
; arrived. A suggestion of 255 means the samples do not identify a
; mode reliably.
advance:
 cmp byte [probephase],1
 jne .finish
 cmp word [samplecount],3
 jne main
 mov word [hint],leftmsg
 inc byte [probephase]
 jmp main
.finish:
 cmp byte [probephase],2
 jne main
 cmp word [samplecount],6
 jne main
 mov byte [probephase],0
 mov word [hint],unknown
 ; An unbroken rise followed by a fall suggests absolute mode.
 mov al,[samples+1]
 cmp al,[samples]
 jbe .relative
 cmp al,[samples+2]
 jae .relative
 mov al,[samples+4]
 cmp al,[samples+3]
 jae .relative
 cmp al,[samples+5]
 jbe .relative
 ; Prefer ambiguity over guessing absolute across a large boundary jump.
 movzx ax,byte [samples+2]
 movzx dx,byte [samples+3]
 sub ax,dx
 cmp ax,0
 jl .relative
 cmp ax,8
 jg .relative
 mov byte [suggest],0
 jmp .ok
.relative:
 ; Restrict guesses to small deltas with consistent direction.
 mov cx,3
 xor si,si
 xor dl,dl
.loop:
 mov al,[samples+si]
 mov ah,[samples+si+3]
 cmp al,65
 jb .low
 cmp al,71
 ja main
 cmp ah,57
 jb main
 cmp ah,63
 ja main
 mov dh,1
 jmp .record
.low:
 cmp al,1
 jb main
 cmp al,7
 ja main
 mov dh,2
 cmp ah,121
 jae .record
 cmp ah,65
 jb main
 cmp ah,71
 ja main
 mov dh,3
.record:
 test si,si
 jz .first
 cmp dh,dl
 jne main
.first:
 mov dl,dh
 inc si
 loop .loop
 mov [suggest],dl
.ok:
 mov word [hint],proposal
 jmp main
proposal db 'Check the suggestion above. Enter applies it. D restarts the test.',0
; Draw the selected assignment, newest events and calibration samples.
; A missing second data byte is represented internally by 255.
monvalues:
 call screen
 line 4,4,1eh,erase
 mov bp,[selected]
 mov di,2*(4*80+4)
 mov ax,bp
 inc ax
 call number
 cmp byte [kind+bp],0
 ; BP addresses the stack by default. DOS COM starts with SS = DS.
 je .unassigned
 field 4,14,channels+bp
 field 4,25,ids+bp
 jmp .mode
.unassigned:
 line 4,14,1eh,none
 line 4,25,1eh,none
.mode:
 movzx bx,byte [modes+bp]
 shl bx,1
 line 4,35,1eh,[modelist+bx]
 field 4,56,steps+bp
 xor bp,bp
.row:
 cmp byte [tracebuf+bp],0
 je .summary
 imul di,bp,40
 add di,2*(7*80+4)
 push di
 mov si,erase
 mov ah,17h
 call puts
 pop di
 push di
 movzx bx,byte [tracebuf+bp]
 sub bx,80h
 shr bx,3
 mov si,[evnames+bx]
 mov ah,1fh
 call puts
 pop di
 add di,38
 mov al,[tracebuf+bp+1]
 call number
 add di,18
 mov al,[tracebuf+bp+2]
 call number
 add di,14
 mov al,[tracebuf+bp+3]
 cmp al,255
 je .next
 call number
 cmp byte [tracebuf+bp],0b0h
 jne .next
 xor si,si
.find:
 cmp byte [kind+si],2
 jne .advance
 mov al,[channels+si]
 cmp al,[tracebuf+bp+1]
 jne .advance
 mov al,[ids+si]
 cmp al,[tracebuf+bp+2]
 jne .advance
 add di,18
 mov ax,1b42h
 stosw
 mov ax,si
 add ax,1e31h
 stosw
 jmp .next
.advance:
 inc si
 cmp si,8
 jb .find
.next:
 add bp,4
 cmp bp,32
 jb .row
.summary:
 line 17,4,1eh,erase
 xor bp,bp
 mov di,2*(17*80+4)
.samples:
 cmp bp,[samplecount]
 jae .result
 cmp bp,3
 jne .one
 mov di,2*(17*80+25)
.one:
 mov al,[samples+bp]
 call number
 inc bp
 jmp .samples
.result:
 movzx bx,byte [suggest]
 cmp bx,3
 ja .hint
 shl bx,1
 line 17,47,1eh,[modelist+bx]
.hint:
 line 19,4,1eh,erase
 line 19,4,1eh,[hint]
 ret
