; RD-6 host sequencer. Pattern files store values only, never port numbers.
dFile db 'BEAT01.RD6',0
dData db 'RD61'
dTempo db 120
dLength db 16
dMeter db 4
dVolume db 40
dClick db 0
dChannel db 10
dVel times 8 db 90
dPads db 1,2,3,4,5,6,7,8
dKeys db 36,38,42,46,49,45,41,51
dMute times 8 db 0
dGrid times 256 db 0
dPage dw 0                  ; offset 0 or 128, never a raw pointer
dChain db 0
dIn db 10
dSize equ $-dData
dNotes db 36,39,40,42,45,46,50,51
dNames db 'Bass drum ',0,'Clap      ',0,'Snare drum',0,'Closed hat',0
 db 'Low tom   ',0,'Open hat  ',0,'High tom  ',0,'Cymbal    ',0
dRow dw 0
dCol dw 0
dRun db 0
dArm db 0
dRec db 0
dLearn db 0
dDirty db 0
dActive db 0
dFm db 0
dHeld db 0
dStep db 0
dBeat db 0
dLast dd 0
dGate dd 0
dPhase dw 0
dInfo dw dHelp

; OPL2 channel zero. Address/data settling delays use status reads.
; The DSP remains in UART mode. No clock or click bytes go to MIDI.
fmWrite:
 push dx
 push cx
 mov dx,388h
 out dx,al
 mov cx,6
.a:
 in al,dx
 loop .a
 inc dx
 mov al,ah
 out dx,al
 dec dx
 mov cx,36
.b:
 in al,dx
 loop .b
 pop cx
 pop dx
 ret
fmOff:
 cmp byte [dFm],0
 je .done
 mov ax,00b0h
 call fmWrite
 mov byte [dFm],0
.done:
 ret
fmSetup dw 00b0h,0120h,0123h,3f40h,0f060h,0f063h,0ff80h,0ff83h,00c0h,58a0h
fmHit:
 mov si,fmSetup
 mov cx,10
.reg:
 lodsw
 call fmWrite
 loop .reg
 mov ax,3f43h
 sub ah,[dVolume]
 call fmWrite
 mov ax,36b0h
 cmp byte [dBeat],0
 jne .key
 add ah,4
.key:
 mov byte [dFm],1
 jmp fmWrite

; Emit matching Note Off after 28 ms, including when a loop is cancelled.
drumRelease:
 call fmOff
 xor si,si
.key:
 shr byte [dHeld],1
 jnc .next
 mov al,[dChannel]
 add al,7fh
 movzx bx,byte [dNotes+si]
 call emit
.next:
 inc si
 cmp si,8
 jb .key
 ret
drumHalt:
 mov byte [dRun],0
 mov byte [dRec],0
 mov byte [dLearn],0
 mov byte [dActive],0
 jmp drumRelease
drumSync:
 mov al,[dArm]
 or [dRun],al
drumStart:
 mov eax,[clock]
 mov [dLast],eax
 mov word [dPhase],15000
 cmp byte [dChain],0
 je .page
 mov word [dPage],0
.page:
 mov byte [dStep],255
 mov byte [dBeat],0
 mov byte [dActive],1
 ret
; Accumulate elapsed milliseconds times BPM. 15000 units = a sixteenth.
; Preserve the division remainder to avoid accumulating rounding error.
drumTick:
 mov eax,[clock]
 sub eax,[dGate]
 cmp eax,28
 jb .need
 mov al,[dFm]
 or al,[dHeld]
 jz .need
 call drumRelease
.need:
 cmp byte [dRun],0
 jne .go
 cmp byte [dClick],0
 je .end
 cmp byte [mode],1
 je .go
 cmp byte [over],0
 jne .go
.end:
 mov byte [dActive],0
 ret
.go:
 cmp byte [dActive],0
 jne .elapsed
 call drumStart
.elapsed:
 mov eax,[clock]
 mov edx,eax
 sub eax,[dLast]
 jz .check
 mov [dLast],edx
 movzx ecx,byte [dTempo]
 imul eax,ecx
 movzx edx,word [dPhase]
 add eax,edx
 cmp eax,30000
 jb .store
 ; Skip missed pulses after a disk or display stall instead of bursting.
 xor edx,edx
 mov ecx,15000
 div ecx
 lea eax,[edx+15000]
.store:
 mov [dPhase],ax
.check:
 cmp word [dPhase],15000
 jae .pulse
 ret
.pulse:
 sub word [dPhase],15000
 call drumRelease
 mov eax,[clock]
 mov [dGate],eax
 test byte [dBeat],3
 jnz .beat
 cmp byte [dClick],0
 je .beat
 call fmHit
.beat:
 inc byte [dBeat]
 mov al,[dMeter]
 shl al,2
 cmp [dBeat],al
 jb .step
 mov byte [dBeat],0
.step:
 inc byte [dStep]
 mov al,[dStep]
 cmp al,[dLength]
 jb .valid
 mov byte [dStep],0
 cmp byte [dChain],0
 je .valid
 xor byte [dPage],128
.valid:
 cmp byte [dRun],0
 je .done
 cmp byte [extra],5
 jne .hits
 mov byte [dirty],1
.hits:
 xor si,si
 movzx di,byte [dStep]
 add di,[dPage]
.row:
 cmp byte [dMute+si],0
 jne .next
 mov bh,[dGrid+di]
 test bh,bh
 jz .next
 mov bl,[dNotes+si]
 call drumHit
.next:
 add di,16
 inc si
 cmp si,8
 jb .row
.done:
 ret
drumHit:
 mov cx,si
 mov al,1
 shl al,cl
 or [dHeld],al
 mov eax,[clock]
 mov [dGate],eax
 mov al,[dChannel]
 add al,8fh
 jmp emit

; Only the drum page captures the selected input channel for pad attacks. Learn stores a
; physical note for the pad number assigned to the selected instrument.
drumInput:
 sub al,8fh
 cmp al,[dIn]
 jne .done
 test bh,bh
 jz .done
 mov si,[dRow]
 cmp byte [dLearn],0
 je .find
 mov byte [dLearn],0
 movzx di,byte [dPads+si]
 dec di
 mov al,[dKeys+di]
 xor si,si
.swap:
 cmp [dKeys+si],bl
 jne .skip
 mov [dKeys+si],al
.skip:
 inc si
 cmp si,8
 jb .swap
 mov [dKeys+di],bl
 mov byte [dDirty],1
 mov word [dInfo],dHelp
.find:
 xor si,si
.scan:
 movzx di,byte [dPads+si]
 cmp bl,[dKeys+di-1]
 je .tap
 inc si
 cmp si,8
 jb .scan
.done:
 ret
.tap:
 mov [dRow],si
 cmp byte [dRec],0
 je .sound
 mov dx,[dPage]
 movzx di,byte [dStep]
 cmp word [dPhase],7500
 jb .snap
 inc di
.snap:
 mov ax,di
 cmp al,[dLength]
 jb .put
 xor di,di
 cmp byte [dChain],0
 je .put
 xor dl,128
.put:
 mov [dCol],di
 add di,dx
 imul ax,si,16
 add di,ax
 mov [dGrid+di],bh
 mov byte [dDirty],1
.sound:
 mov bl,[dNotes+si]
 jmp drumHit

drumOpen:
 cmp byte [waiting],0
 jne main
 cmp byte [mode],0
 jne main
 call testoff
 mov byte [extra],5
 mov word [dInfo],dHelp
 jmp xpaint
drumToggle:
 cmp byte [dRun],0
 jne .off
 mov byte [dRun],1
 call drumStart
 jmp .show
.off:
 call drumHalt
.show:
 cmp byte [extra],5
 je xpaint
 jmp repaint
drumMouse:
 test bl,4
 jnz .stop
 shr dx,3
 shr cx,3
 cmp dx,3
 je .options
 cmp dx,14
 je .pages
 cmp dx,6
 jb .done
 cmp dx,14
 jae .done
 sub dx,6
 mov [dRow],dx
 cmp cx,32
 jb .left
 sub cx,32
 xor dx,dx
 mov ax,cx
 mov cx,3
 div cx
 mov [dCol],ax
 mov al,'x'
 test bl,2
 jz drumKey
 mov al,'a'
 jmp drumKey
.left:
 mov al,'m'
 cmp cx,11
 jb drumKey
 mov al,'v'
 cmp cx,17
 jb .vel
 mov al,'l'
 cmp cx,27
 jb drumKey
 mov al,'t'
 jmp drumKey
.vel:
 test bl,2
 jz drumKey
 mov al,'V'
 jmp drumKey
.stop:
 mov al,'s'
 jmp drumKey
.done:
 jmp main
.pages:
 mov al,'y'
 cmp cx,10
 jb drumKey
 cmp cx,23
 jae main
 mov al,'j'
 jmp drumKey
.options:
 mov al,'+'
 test bl,2
 jz .tempo
 mov al,'-'
.tempo:
 cmp cx,9
 jb drumKey
 mov al,']'
 test bl,2
 jz .length
 mov al,'['
.length:
 cmp cx,16
 jb drumKey
 mov al,'h'
 cmp cx,23
 jb drumKey
 mov al,'c'
 cmp cx,32
 jb drumKey
 mov al,'g'
 cmp cx,41
 jb drumKey
 mov al,'q'
 cmp cx,48
 jb drumKey
 mov al,' '
 cmp cx,56
 jb drumKey
 mov al,'r'
 cmp cx,63
 jb drumKey
 mov al,'b'
 cmp cx,70
 jb drumKey
 mov al,'i'
 jmp drumKey
drumKey:
 cmp al,44
 je dPrev
 cmp al,46
 je dNext
 cmp ah,53h
 je dClear
 mov si,[dRow]
 imul di,si,16
 add di,[dCol]
 add di,[dPage]
 cmp ah,48h
 je .up
 cmp ah,50h
 je .down
 cmp ah,4bh
 je .left
 cmp ah,4dh
 je .right
 cmp al,3
 je askExit
 test al,al
 jz main
 cmp al,0e0h
 je main
 cmp al,27
 je .back
 cmp al,'V'
 je .lower
 cmp al,'+'
 je .faster
 cmp al,'='
 je .faster
 cmp al,'-'
 je .slower
 cmp al,'['
 je .short
 cmp al,']'
 je .long
 cmp al,13
 je .hit
 or al,32
 cmp al,'i'
 je dInput
 cmp al,'f'
 je dFill
 cmp al,'k'
 je dCopy
 cmp al,'y'
 je dFlip
 cmp al,'j'
 je dJoin
 cmp al,'d'
 je .back
 cmp al,' '
 je drumToggle
 cmp al,'p'
 je .stop
 cmp al,'s'
 je .stop
 cmp al,'r'
 je .rec
 cmp al,'b'
 je .arm
 cmp al,'c'
 je .click
 cmp al,'g'
 je .meter
 cmp al,'q'
 je .volume
 cmp al,'h'
 je .channel
 cmp al,'w'
 je drumSave
 cmp al,'o'
 je drumLoad
 cmp al,'l'
 je .learn
 cmp al,'v'
 je .higher
 cmp al,'m'
 je .mute
 cmp al,'a'
 je .accent
 cmp al,'t'
 je .test
 cmp al,'x'
 je .hit
 cmp al,'1'
 jb main
 cmp al,'8'
 ja main
 sub al,48
 mov ah,[dPads+si]
 xor di,di
.find:
 cmp al,[dPads+di]
 je .swap
 inc di
 jmp .find
.swap:
 mov [dPads+di],ah
 mov [dPads+si],al
 jmp .change
.up:
 dec word [dRow]
 jmp .wrap
.down:
 inc word [dRow]
 jmp .wrap
.left:
 dec word [dCol]
 jmp .wrap
.right:
 inc word [dCol]
.wrap:
 and word [dRow],7
 and word [dCol],15
 jmp xpaint
.back:
 mov byte [dLearn],0
 mov byte [dRec],0
 jmp xleave
.test:
 mov bl,[dNotes+si]
 mov bh,[dVel+si]
 call drumHit
 jmp xpaint
.learn:
 mov byte [dLearn],1
 mov word [dInfo],dListen
 jmp xpaint
.stop:
 call drumHalt
 mov word [dInfo],dHelp
 jmp xpaint
.rec:
 xor byte [dRec],1
 cmp byte [dRun],0
 je drumToggle
 jmp xpaint
.arm:
 xor byte [dArm],1
 jmp xpaint
.click:
 xor byte [dClick],1
 jmp .change
.meter:
 inc byte [dMeter]
 cmp byte [dMeter],8
 jbe .change
 mov byte [dMeter],1
 jmp .change
.volume:
 add byte [dVolume],8
 cmp byte [dVolume],63
 jbe .change
 mov byte [dVolume],8
 jmp .change
.channel:
 call drumRelease
 inc byte [dChannel]
 cmp byte [dChannel],16
 jbe .change
 mov byte [dChannel],1
 jmp .change
.mute:
 xor byte [dMute+si],1
 jmp .change
.faster:
 cmp byte [dTempo],240
 jae main
 inc byte [dTempo]
 jmp .change
.slower:
 cmp byte [dTempo],30
 jbe main
 dec byte [dTempo]
 jmp .change
.short:
 cmp byte [dLength],1
 jbe main
 dec byte [dLength]
 jmp .change
.long:
 cmp byte [dLength],16
 jae main
 inc byte [dLength]
 jmp .change
.higher:
 cmp byte [dVel+si],127
 jae main
 inc byte [dVel+si]
 jmp .editVel
.lower:
 cmp byte [dVel+si],1
 jbe main
 dec byte [dVel+si]
.editVel:
 cmp byte [dGrid+di],0
 je .change
 jmp .normal
.accent:
 mov al,127
 cmp [dGrid+di],al
 jne .put
 jmp .normal
.hit:
 xor al,al
 cmp [dGrid+di],al
 jne .put
.normal:
 mov al,[dVel+si]
.put:
 mov [dGrid+di],al
.change:
 mov byte [dDirty],1
 mov word [dInfo],dHelp
 jmp xpaint

; Fixed record. Read an extra byte into scratch so even oversized files
; are rejected before changing a single live setting.
dLabel db 'BEAT',0
dButton db ' D  Drums  ',0
dHelp db 'W Save new slot   O Open   , . Slot   Del Clear row   Esc Back (keeps loop)',0
dListen db 'Strike an Axiom pad on the selected input channel to learn its note.',0
dError db 'Check slot or disk. Save changes before opening. No overwrites.',0
dOK db 'Pattern saved.',0
dRead db 'Pattern loaded.',0
drumName:
 mov al,[dSlot]
 aam
 add ax,3030h
 xchg al,ah
 mov [dFile+4],ax
 ret
dSlot db 1
drumSave:
 call drumName
 mov dx,dFile
 xor cx,cx
 mov ah,5bh
 int 21h
 jc drumFail
 mov bx,ax
 mov dx,dData
 mov cx,dSize
 mov ah,40h
 int 21h
 call drumClose
 jc drumFail
 mov byte [dDirty],0
 cmp byte [exitSave],0
 jne exitMore
 mov word [dInfo],dOK
 jmp xpaint
drumClose:
 pushf
 push ax
 mov ah,3eh
 int 21h
 jc .bad
 pop ax
 popf
 jc .err
 cmp ax,dSize
 jne .err
 ret
.bad:
 pop ax
 popf
.err:
 stc
 ret
drumFail:
 cmp byte [exitSave],0
 je .normal
 mov byte [exitSave],0
 mov byte [extra],5
.normal:
 mov word [dInfo],dError
 jmp xpaint
drumLoad:
 cmp byte [dDirty],0
 jne drumFail
 call drumName
 mov dx,dFile
 mov ax,3d00h
 int 21h
 jc drumFail
 mov bx,ax
 mov dx,rbuffer
 mov cx,dSize+1
 mov ah,3fh
 int 21h
 call drumClose
 jc drumFail
 cmp dword [rbuffer],'RD61'
 jne drumFail
 mov si,rbuffer+4
 mov di,.bounds
 mov cx,6
.limits:
 lodsb
 cmp al,[di]
 jb drumFail
 cmp al,[di+1]
 ja drumFail
 add di,2
 loop .limits
 xor bx,bx
 xor dx,dx
.check:
 mov al,[si+bx]
 dec al
 cmp al,126
 ja drumFail
 movzx ax,byte [si+bx+8]
 dec ax
 cmp ax,7
 ja drumFail
 bts dx,ax
 jc drumFail
 cmp byte [si+bx+24],1
 ja drumFail
 inc bx
 cmp bx,8
 jb .check
 add si,16
 mov cx,272
.keys:
 lodsb
 test al,al
 js drumFail
 loop .keys
 test word [si],0ff7fh
 jnz drumFail
 cmp byte [si+2],1
 ja drumFail
 mov al,[si+3]
 dec al
 cmp al,15
 ja drumFail
 call drumHalt
 push ds
 pop es
 mov si,rbuffer
 mov di,dData
 mov cx,dSize
 rep movsb
 mov word [dInfo],dRead
 jmp xpaint
.bounds db 30,240,1,16,1,8,1,63,0,1,1,16

; 80 x 25 display. Preserve a full 3 cells for every sixteenth note.
dHead db 'MIDI STUDIO 1.8    /    RD-6    +    SB FM CLICK',0
dLine db 'BPM     LEN    CH     CLICK    METER    VOL    LOOP    REC    ARM   I PAD IN',0
dLine2 db 'INSTRUMENT VEL  PAD KEY OUT   ',0
dSteps db '01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',0
dHow db 'Enter Hit   A Accent   M Mute   V/Shift-V Velocity   T Test   1-8 Pad',0
dHow2 db 'L Learn pad   R Record pads   Space Loop   S Stop   B Arm main transport',0
dHow3 db '+/- Tempo   [ ] Length   H MIDI out channel   C Click   G Meter   Q Volume',0
dHow4 db 'Mouse   Name mute   Vel +/-   Pad learn   Out test   Grid hit / right accent',0
dFoot db 'D / Esc  Studio       B on main panel starts or cancels the drum loop',0
%macro dBar 3
 mov ax,(%2*256)+%1
 mov si,%3
 call bartext
%endmacro
%macro dNum 2
 movzx ax,byte [%2]
 mov di,3*160+2*%1
 call dDecimal
%endmacro
dDecimal:
 mov cx,3
 jmp decimal
dFlag:
 mov si,lpno
 test al,al
 jz .print
 mov si,lpyes
.print:
 mov ah,0bh
 jmp string
drumDraw:
 dBar 0,1fh,dHead
 call drumName
 mov di,128
 mov si,dFile
 mov ah,1eh
 call string
 cmp byte [dDirty],0
 je .clean
 mov ax,1e2ah
 stosw
.clean:
 dBar 2,17h,dLine
 mov ax,0f03h
 call stripe
 dNum 2,dTempo
 dNum 10,dLength
 dNum 17,dChannel
 dNum 33,dMeter
 dNum 42,dVolume
 dNum 73,dIn
 mov di,3*160+48
 mov al,[dClick]
 call dFlag
 mov di,3*160+98
 mov al,[dRun]
 call dFlag
 mov di,3*160+114
 mov al,[dRec]
 call dFlag
 mov di,3*160+128
 mov al,[dArm]
 call dFlag
 dBar 5,1fh,dLine2
 mov di,5*160+64
 mov si,dSteps
 mov ah,1fh
 call string
 cmp byte [dRun],0
 je .rows
 movzx di,byte [dStep]
 cmp di,16
 jae .rows
 imul di,6
 mov byte [es:di+5*160+65],30h
 mov byte [es:di+5*160+67],30h
.rows:
 xor si,si
.row:
 push si
 mov ax,si
 add al,6
 mov ah,0fh
 cmp si,[dRow]
 jne .bar
 mov ah,1fh
.bar:
 call stripe
 mov bp,di
 cmp byte [dMute+si],0
 je .name
 mov byte [es:di],33
 mov ah,8
.name:
 inc di
 inc di
 push si
 imul si,11
 add si,dNames
 call string
 pop si
 lea di,[bp+24]
 push bp
 movzx ax,byte [dVel+si]
 call dDecimal
 pop bp
 movzx bx,byte [dPads+si]
 mov al,bl
 add al,48
 mov [es:bp+36],al
 lea di,[bp+42]
 movzx ax,byte [dKeys+bx-1]
 push bp
 call dDecimal
 pop bp
 lea di,[bp+52]
 movzx ax,byte [dNotes+si]
 call dDecimal
 add di,6
 imul bx,si,16
 add bx,[dPage]
 xor dx,dx
.cell:
 mov ax,082eh
 test dl,3
 jnz .base
 mov ah,07h
.base:
 cmp byte [dGrid+bx],0
 je .dim
 mov ax,304fh
 cmp byte [dGrid+bx],127
 jne .dim
 mov ax,4e21h
.dim:
 cmp dl,[dLength]
 jb .sel
 mov ah,8
.sel:
 cmp si,[dRow]
 jne .put
 cmp dx,[dCol]
 jne .put
 mov ah,70h
.put:
 stosw
 mov al,32
 stosw
 add di,2
 inc bx
 inc dx
 cmp dx,16
 jb .cell
 pop si
 inc si
 cmp si,8
 jb .row
 dBar 14,17h,dVariation
 mov ax,[dPage]
 shr ax,7
 add al,65
 mov [es:14*160+14],al
 mov di,14*160+36
 mov al,[dChain]
 call dFlag
 dBar 15,0bh,dHow
 dBar 17,0fh,dHow2
 dBar 18,0fh,dHow3
 dBar 20,07h,dHow4
 mov si,[dInfo]
 mov ax,1e16h
 call bartext
 dBar 24,30h,dFoot
 jmp showmouse
dInput:
 inc byte [dIn]
 cmp byte [dIn],16
 jbe drumKey.change
 mov byte [dIn],1
 jmp drumKey.change
dPrev:
 cmp byte [dSlot],1
 je main
 dec byte [dSlot]
 jmp dSlotChange
dNext:
 cmp byte [dSlot],99
 je main
 inc byte [dSlot]
dSlotChange:
 mov word [dInfo],dHelp
 jmp xpaint
dClear:
 imul di,word [dRow],16
 add di,dGrid
 add di,[dPage]
 push ds
 pop es
 xor ax,ax
 mov cx,8
 rep stosw
 jmp drumKey.change

dVariation db 'Page A   Chain       Y Swap   J Chain   K Copy over other page   F Fill empty',0
dFlip:
 xor byte [dPage],128
 jmp xpaint
dJoin:
 xor byte [dChain],1
 jmp drumKey.change
dCopy:
 mov si,[dPage]
 mov di,si
 xor di,128
 add si,dGrid
 add di,dGrid
 push ds
 pop es
 mov cx,64
 rep movsw
 jmp drumKey.change
; Provide a four-on-the-floor starting point only on a blank page.
dFill:
 mov di,[dPage]
 add di,dGrid
 push ds
 pop es
 mov cx,128
 xor al,al
 mov bx,di
 repe scasb
 jne main
 mov cx,4
.fill:
 mov byte [bx],105
 mov byte [bx+82],78
 add bx,4
 loop .fill
 mov byte [bx+20],110
 mov byte [bx+28],110
 jmp drumKey.change
