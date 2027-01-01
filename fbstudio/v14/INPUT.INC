; Single foreground consumer. All producers run with interrupts masked.
online db 0
listen db 0
rxcount dw 0
notes dw 0
lastbyte db 0
overflow db 0
head db 0
rear db 0
fifo times 256 db 0
; AL is a raw byte. The byte-sized indices wrap naturally at 256. One
; slot stays free to distinguish a full queue from an empty one.
enqueue:
 inc word [rxcount]
 mov [lastbyte],al
 cmp byte [dirty],0
 jne .queue
 mov byte [dirty],1
.queue:
 movzx bx,byte [head]
; Publish the new head only if there is room. When full, keep unread
; entries intact and show a warning on the screen.
 mov [fifo+bx],al
 inc bl
 cmp bl,[rear]
 je .lost
 mov [head],bl
 ret
.lost:
 mov byte [overflow],1
 ret
; The main loop is the only reader. Carry set means no input.
; Otherwise AL is ready for the running-status decoder.
dequeue:
 movzx bx,byte [rear]
 cmp bl,[head]
 je .none
 mov al,[fifo+bx]
 inc byte [rear]
 clc
 ret
.none:
 stc
 ret
; I temporarily disables forwarding. The counters still show whether
; the cable delivers bytes and whether they form Note On messages.
input_test:
 call silence
 mov byte [listen],1
clear_rx:
 cli
 mov word [rxcount],0
 mov word [notes],0
 mov byte [lastbyte],0
 mov byte [overflow],0
 mov byte [head],0
 mov byte [rear],0
 mov byte [running],0
 mov byte [half],0
 mov word [midibytes],0
 mov byte [midibytes+2],0
 sti
 mov ax,cleared
 cmp byte [listen],0
 je status
 mov ax,listening
 jmp status
cleared db 'Counters reset. Play the Axiom. Notes counts incoming Note On events.',0
listening db 'INPUT ONLY / No echo. Play Axiom. Z clears counters. S returns to live.',0

