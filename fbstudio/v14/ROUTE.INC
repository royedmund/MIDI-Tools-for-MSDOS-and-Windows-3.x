; Hybrid playback on one DIN cable. The file stays in its original form.
; Index assignments by source channel, and keep output channels unique.
; A zero allocation selects the SC-55. A positive one reserves FB-01
; notes. 0ffh selects the GAIA SH-01 VA synth on fixed channel 15.
; A new import uses the last applied rig. The live draft can have
; a different rig until Enter applies it or Esc cancels.
planGaia db 1
useGaia db 1
hasGaia db 0
hybrid db 'TRIO  /   FB-01 + SC-55 + SH-01     C  Configure',0
twoRig db 'DUO   /   FB-01 + SC-55             C  Configure',0
rigName:
 mov si,hybrid
 cmp byte [hasGaia],0
 jne .ok
 mov si,twoRig
.ok:
 ret
duoload db 'Take loaded. C checks module settings before playback. F route / Space play',0
dualrun db 0
allocation times 16 db 0
outch db 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
patch times 16 db 0
srcchan times 16 db 0
partnum times 16 db 0
budget db 8
; All scan fields are consecutive for clearing in a single pass.
peak times 16 db 0
downcount times 16 dw 0
firstpg times 16 db 0
changing times 16 db 0
rankfm times 16 db 0
scanend:
; GM program (one-based), Yamaha bank, voice, priority. Zero ends
; the table. The ROM name table follows the same bank and voice order.
matches:
 db 17,7,1,1, 18,3,14,1, 19,7,5,1, 20,7,13,1, 21,7,15,1
 db 5,4,21,2, 6,4,17,2, 3,4,12,2
 db 1,4,8,3, 2,4,3,3, 4,4,13,3, 7,4,42,3, 8,4,32,3
 db 9,4,47,4, 10,6,36,4, 11,6,14,4, 12,6,34,4
 db 13,6,31,4, 14,6,33,4, 15,6,37,4
 db 39,6,24,4, 40,6,27,4, 63,4,31,4, 64,5,9,4
 db 81,6,7,4, 82,6,12,4, 85,6,1,4, 86,7,33,4
 db 89,7,32,4, 91,6,2,4, 92,7,33,4, 93,4,30,4
 db 99,6,14,4, 102,6,15,4, 113,3,27,4
 db 34,3,10,5, 35,6,16,5, 36,6,21,5, 37,6,22,5, 38,6,22,5
 db 0
; GM program (one-based), GAIA priority. Synth leads first, then
; bass, pads and effects. Zero ends the table.
shmatches:
 db 81,1, 82,1, 83,1, 84,1, 85,1, 86,1, 87,1, 88,1
 db 39,2, 40,2
 db 89,3, 90,3, 91,3, 92,3, 93,3, 94,3, 95,3, 96,3
 db 51,4, 52,4, 63,4, 64,4
 db 99,5, 100,5, 101,5, 102,5, 103,5, 104,5
 db 0

; Scan once after loading. Count overlapping notes, ignoring sustain
; and release tails. Leave nonzero bank selections and changing patches
; on Roland, where all original program messages can be honoured.
autoplan:
 mov al,[useGaia]
planrig:
 mov [planGaia],al
 push ds
 pop es
 mov di,peak
 mov cx,scanend-peak
 xor ax,ax
 rep stosb
 xor bp,bp
.loop:
 cmp bp,[count]
 jae .assign
 mov di,bp
 call getevent
 inc bp
 mov al,[di+4]
 movzx si,al
 and si,15
 and al,0f0h
 mov bx,[di+5]
 cmp al,0c0h
 jne .bank
 inc bl
 cmp byte [firstpg+si],0
 jne .compare
 cmp byte [peak+si],0
 jne .varies
 mov [firstpg+si],bl
 jmp .loop
.compare:
 cmp bl,[firstpg+si]
 je .loop
.varies:
 mov byte [changing+si],1
 jmp .loop
.bank:
 cmp al,0b0h
 jne .note
 test bh,bh
 jz .loop
 cmp bl,0
 je .varies
 cmp bl,32
 je .varies
 jmp .loop
.note:
 mov di,si
 shl di,1
 cmp al,80h
 je .off
 cmp al,90h
 jne .loop
 test bh,bh
 jz .off
 inc word [downcount+di]
 mov ax,[downcount+di]
 cmp ax,127
 jbe .cap
 mov ax,127
.cap:
 cmp al,[peak+si]
 jbe .loop
 mov [peak+si],al
 jmp .loop
.off:
 cmp word [downcount+di],0
 je .loop
 dec word [downcount+di]
 jmp .loop
.assign:
 xor si,si
.next:
 mov ax,si
 mov [outch+si],al
 mov byte [allocation+si],0
 mov byte [patch+si],68       ; EPiano1 if manually choosing an unknown sound
 cmp si,9
 je .skip
 mov al,[firstpg+si]
 mov bx,matches
.find:
 cmp byte [bx],0
 je .skip
 cmp al,[bx]
 je .found
 add bx,4
 jmp .find
.found:
 mov al,[bx+1]
 sub al,3
 imul ax,48
 add al,[bx+2]
 dec al
 mov [patch+si],al
 cmp byte [changing+si],0
 jne .skip
 mov al,[bx+3]
 mov [rankfm+si],al
.skip:
 inc si
 cmp si,16
 jb .next
 cmp byte [planGaia],0
 je .shdone
 ; Give exactly one source to the GAIA. Prefer a synth lead, bass
 ; or pad whose patch never changes; otherwise take the busiest
 ; melodic channel, so channel 15 never doubles the VA synth.
 mov dl,6
 mov bp,-1
 xor si,si
.shscan:
 cmp si,9
 je .shnext
 cmp byte [peak+si],0
 je .shnext
 cmp byte [changing+si],0
 jne .shnext
 mov al,[firstpg+si]
 mov bx,shmatches
.shfind:
 cmp byte [bx],0
 je .shnext
 cmp al,[bx]
 je .shhit
 add bx,2
 jmp .shfind
.shhit:
 cmp [bx+1],dl
 jae .shnext
 mov dl,[bx+1]
 mov bp,si
.shnext:
 inc si
 cmp si,16
 jb .shscan
 cmp bp,-1
 jne .shassign
 ; No synth part: park the GAIA on an empty channel if one exists,
 ; otherwise the quietest melodic channel, losing the fewest notes.
 xor si,si
.shempty:
 cmp si,9
 je .shenext
 cmp byte [peak+si],0
 je .shpark
.shenext:
 inc si
 cmp si,16
 jb .shempty
 xor si,si
 mov dl,255
.shbusy:
 cmp si,9
 je .shmore
 cmp [peak+si],dl
 jae .shmore
 mov dl,[peak+si]
 mov bp,si
.shmore:
 inc si
 cmp si,16
 jb .shbusy
 jmp .shassign
.shpark:
 mov bp,si
.shassign:
 mov si,bp
 mov byte [allocation+si],0ffh
 mov byte [patch+si],128      ; Preset A-1 until edited in Config
 mov byte [rankfm+si],0
 mov al,[outch+si]
 mov byte [outch+si],GAIA_CH
 movzx bx,al
 ; The row that held channel 15 takes the GAIA row's old output.
 xor si,si
.showner:
 cmp si,bp
 je .shswap
 cmp byte [outch+si],GAIA_CH
 jne .shswap
 mov [outch+si],bl
 jmp .shdone
.shswap:
 inc si
 cmp si,16
 jb .showner
.shdone:
 ; Reserve each part's whole peak, highest preference first. A chord
 ; too large for the remaining budget stays intact on Roland.
 mov dl,8
 mov dh,1
.pass:
 xor si,si
.pick:
 cmp [rankfm+si],dh
 jne .more
 mov al,[peak+si]
 cmp al,dl
 ja .more
 mov [allocation+si],al
 sub dl,al
.more:
 inc si
 cmp si,16
 jb .pick
 inc dh
 cmp dh,6
 jb .pass
; Build the inverse channel lookup used by the output monitor.
reindex:
 mov byte [hasGaia],0
 mov byte [budget],8
 xor si,si
 xor cx,cx
.row:
 movzx bx,byte [outch+si]
 mov ax,si
 mov [srcchan+bx],al
 mov byte [partnum+si],0
 mov al,[allocation+si]
 test al,al
 jz .skip
 cmp al,0ffh
 jne .fm
 mov byte [hasGaia],1
 jmp .skip
.fm:
 sub [budget],al
 inc cl
 mov [partnum+si],cl
.skip:
 inc si
 cmp si,16
 jb .row
 ret

; Process a due event at DS:DI. Yamaha ROM selection is already set
; during preroll. Passing through GM programs would undo that work.
dualemit:
 movzx si,al
 and si,15
 and al,0f0h
 mov bx,[di+5]
 cmp byte [allocation+si],0
 je .output
 cmp al,0c0h
 je .skip
 cmp al,0b0h
 jne .output
 cmp bl,0
 je .skip
 cmp bl,32
 je .skip
.output:
 or al,[outch+si]
 jmp emit
.skip:
 ret

; Leave time between SysEx messages. This runs before starting the
; transport clock or after releaseall, never in the timed event path.
ypacket db 0f0h,43h,75h,0,18h,0,0,0f7h
rpacket db 0f0h,41h,10h,42h,12h,40h,10h,2,0,0,0f7h
; AL = Yamaha parameter, AH = data. Instrument is in ypacket+4.
yset:
 pusha
 mov [ypacket+5],ax
 mov si,ypacket
 mov cx,8
 jmp packetout
; AL = channel (zero based), AH = receive channel, 16 disables.
; Roland block zero is part 10. Parts 1 through 9 use blocks 1..9.

rset:
 pusha
 mov byte [rpacket+2],10h
rbody:
 cmp al,9
 ja .block
 je .drum
 inc al
 jmp .block
.drum:
 xor al,al
.block:
 add al,10h
 mov [rpacket+6],al
 mov byte [rpacket+7],2
 mov [rpacket+8],ah
 jmp rcheck
rhythm:
 pusha
 mov byte [rpacket+2],10h
 mov byte [rpacket+6],10h
 mov word [rpacket+7],0115h
rcheck:
 mov al,40h
 sub al,[rpacket+7]
 ; Negative sum of address and data modulo 128.
 sub al,[rpacket+6]
 sub al,[rpacket+8]
 and al,127
 mov [rpacket+9],al
 mov si,rpacket
 mov cx,11
packetout:
 lodsb
 call send
 loop packetout
 mov cx,1
 call waitticks
 popa
 ret
; Clear all allocations first so that reassigning eight notes cannot
; momentarily exceed the hardware limit. No memory-store command.
yzero:
 mov byte [ypacket+4],18h
.clear:
 xor ax,ax
 call yset
 inc byte [ypacket+4]
 cmp byte [ypacket+4],20h
 jb .clear
 ret
; SI indexes the source. AL selects ROM patch 0..239.
yvoice:
 xor ah,ah
 mov bl,48
 div bl
 mov bh,ah
 mov ah,al
 add ah,2
 mov al,4
 call yset
 mov al,5
 mov ah,bh
 jmp yset
dualstart:
 mov byte [dualrun],1
 mov byte [synced],0
 mov dword [voice],'READ'
 mov dword [voice+4],' G  '
 mov byte [stale],1
 mov byte [cstate],0
 mov al,[system]
 mov [ypacket+3],al
 call yzero
 ; Explicitly enable Roland rhythm map 1 on part 10.
 call rhythm
 xor si,si
.next:
 mov al,[outch+si]
 mov ah,al
 cmp byte [allocation+si],0ffh
 je .gaia
 cmp byte [allocation+si],0
 je .roland
 mov ah,16
 call rset
 mov al,[partnum+si]
 add al,17h
 mov [ypacket+4],al
 mov al,1
 mov ah,[outch+si]
 call yset
 mov ax,7f02h               ; full keyboard, polyphonic, centred octave
 call yset
 mov ax,3
 call yset
 mov ax,0207h
 call yset
 mov ax,13
 call yset
 mov ax,020ch                ; two-semitone pitch bend
 call yset
 mov ax,6408h
 call yset
 mov ax,4009h
 call yset
 mov al,[patch+si]
 call yvoice
 xor al,al
 mov ah,[allocation+si]
 call yset
 jmp .more
.gaia:
 mov al,GAIA_CH
 mov ah,16
 call rset
 mov al,[patch+si]
 call shselect
 jmp .more
.roland:
 call rset
.more:
 inc si
 cmp si,16
 jb .next
 ret

; Restore the documented bench split after the last note. These are
; explicit defaults, not a backup of user-defined front-panel edits.
dualend:
 cmp byte [dualrun],0
 je .done
 mov byte [dualrun],0
 call yzero
 xor si,si
.next:
 cmp byte [allocation+si],0
 je .more
 cmp byte [allocation+si],0ffh
 je .more
 mov al,[outch+si]
 cmp al,15
 je .more
 mov ah,al
 call rset
.more:
 inc si
 cmp si,16
 jb .next
 mov ax,0e0eh
 cmp byte [hasGaia],0
 je .part15
 mov ah,16
.part15:
 call rset
 mov ax,100fh
 call rset
 mov byte [ypacket+4],18h
 mov ax,0f01h
 call yset
 mov al,68
 call yvoice
 mov ax,0800h
 call yset
.done:
 ret

