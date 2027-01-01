; learning is a zero-based control slot. Value 255 means normal
; playing. In series mode each successful assignment arms the next
; knob.
series db 0
learning db 255
lastcc db 0
lastval db 0
notice dw ready
ready db 'Ready. Learn controls or play the keyboard.',0
knmsg db 'Move knob B',0
pdmsg db 'Tap pad C',0
picked db 'Learned. W saves your assignments.',0
duplicate db 'Used! Retry',0
stored db 'Favourite set. Press W to keep it.',0
ccmap db 0,0,7,10,1,11
cancel:
 mov byte [series],0
 mov byte [learning],255
 mov word [notice],ready
 jmp main
clear:
 movzx bx,byte [learning]
 cmp bl,255
 je main
 mov byte [kind+bx],0
 mov byte [channels+bx],0
 mov byte [ids+bx],0
 jmp cancel
; BIOS scan codes distinguish F1 to F8 (learn a pad) from Shift plus
; F1 to F8 (remember the current bank and voice). W saves them to
; disk.
function:
 mov al,ah
 sub al,3bh
 cmp al,8
 jb .pad
 sub al,54h-3bh
 cmp al,8
 jae main
 movzx bx,al
 mov al,[bank]
 mov [favbank+bx],al
 mov al,[voice]
 mov [favvoice+bx],al
 mov word [notice],stored
 mov byte [learning],255
 jmp main
.pad:
 add al,8
arm:
 mov byte [series],0
armall:
 mov [learning],al
 mov byte [delaycc],0
 mov word [notice],knmsg
 cmp al,8
 jb .go
 mov word [notice],pdmsg
.go:
 call panic
 jmp main

; AH command, BL number, BH value. CF means consumed.
controls:
 cmp ah,0b0h
 jne .note
 mov [lastcc],bl
 mov [lastval],bh
 cmp bl,120
 jae .pass
 mov dl,2
 jmp .find
.note:
 cmp ah,80h
 je .off
 cmp ah,90h
 jne .pass
 mov dl,1
 jmp .find
.off:
 ; preserve release velocity
 mov dl,1
; Match the message type, source channel and number together. The same
; CC number on another Axiom zone can control a different function.
.find:
 mov dh,[channel]
 xor si,si
.scan:
 cmp dl,[kind+si]
 jne .next
 cmp dh,[channels+si]
 jne .next
 cmp bl,[ids+si]
 je .match
.next:
 inc si
 cmp si,16
 jb .scan
 cmp byte [learning],255
 je .pass
 cmp dl,2
 je .assign
 cmp byte [learning],8
 jb .skip
 cmp ah,80h
 je .skip
 test bh,bh
 jz .skip
; Store the mapping without also changing the sound. Ignore note
; releases while assigning pads.
.assign:
 movzx si,byte [learning]
 cmp si,8
 jb .store
 cmp ah,80h
 je .skip
 test bh,bh
 jz .skip
.store:
 mov [kind+si],dl
 mov [channels+si],dh
 mov [ids+si],bl
 cmp byte [series],1
 jne .done
 cmp si,7
 jae .done
 inc byte [learning]
 mov word [notice],knmsg
 jmp .skip
.done:
 mov byte [series],0
 mov byte [learning],255
 mov word [notice],picked
.skip:
 stc
 ret
.pass:
 clc
 ret
; During a learn session, a duplicate control must not overwrite
; another slot. During play, a matching pad recalls a favourite.
.match:
 cmp byte [learning],255
 je .apply
 movzx di,byte [learning]
 cmp di,si
 je .assign
 cmp byte [series],1
 jne .duplicate
 cmp si,di
 jb .skip
.duplicate:
 mov word [notice],duplicate
 jmp .skip
.apply:
 cmp si,8
 jb .rotary
 cmp ah,80h
 je .skip
 test bh,bh
 jz .skip
 mov al,[favbank+si-8]
 mov [bank],al
 mov al,[favvoice+si-8]
 mov [voice],al
 mov byte [delaycc],2
 jmp .skip
; The first two knobs select voice and bank. Absolute values use
; integer scaling from 128 possible positions to 48 voices or five ROM
; banks.
.rotary:
 cmp byte [modes+si],0
 je .absolute
 call relative
 jc .skip
 test si,si
 jz .voice
 cmp si,1
 je .bank
 mov bh,al
 mov ah,0b0h
 jmp .live
.absolute:
 cmp si,2
 jae .live
 mov al,bh
 mov dl,48
 test si,si
 jz .scale
 mov dl,5
.scale:
 mul dl
 shr ax,7
 inc al
 test si,si
 jz .voice
 add al,2
.bank:
 cmp al,[bank]
 je .skip
 mov [bank],al
 jmp .later
.voice:
 cmp al,[voice]
 je .skip
 mov [voice],al
; Restart a short delay on each change. Send only the final selection
; once the knob settles.
.later:
 mov byte [delaycc],6
 jmp .skip
; B3 to B6 translate to volume, pan, modulation and expression. B7 and
; B8 set local limits on note velocity. Zero must remain available for
; note releases.
.live:
 cmp si,6
 jae .velocity
 mov bl,[ccmap+si]
 mov al,bh
 clc
 ret
.velocity:
 cmp ah,80h
 je .skip
 test bh,bh
 jnz .nz
 inc bh
.nz:
 cmp si,6
 jne .max
 cmp bh,[ceiling]
 ja .skip
 mov [floor],bh
 jmp .skip
.max:
 cmp bh,[floor]
 jb .skip
 mov [ceiling],bh
 jmp .skip
