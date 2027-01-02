; M watches routed output. The configuration page supplies a snapshot
; of Yamaha assignments. It is never overwritten by GM program numbers.
mactive db 0
partsview db 0
native db 0
rownum dw 0
seen times 16 db 0
programs times 16 db 0
vols times 16 db 0
lastkey times 16 db 0
vels times 16 db 0
held times 256 db 0
heldend:
; Each channel owns 128 key velocities. Zero is a released key.
; Store program and volume plus one so a missing value differs from 0.
observe:
 pusha
 movzx si,al
 and si,15
 mov byte [seen+si],1
 cmp byte [mactive],0
 je .class
 mov byte [dirty],1
.class:
 and al,0f0h
 cmp al,0c0h
 jne .control
 inc bl
 mov [programs+si],bl
 ; A patch change can land between two playhead cells.
 cmp byte [roll],0
 je .done
 mov byte [lrefresh],1
 jmp .done
.control:
 cmp al,0b0h
 jne .note
 cmp bl,7
 jne .clear
 inc bh
 mov [vols+si],bh
 jmp .done
.clear:
 cmp bl,120
 je .reset
 cmp bl,123
 jb .done
.reset:
 push es
 push ds
 pop es
 imul di,si,16
 add di,held
 xor ax,ax
 mov cx,8
 rep stosw
 pop es
 jmp .done
.note:
 cmp al,80h
 je .off
 cmp al,90h
 jne .done
 test bh,bh
 jz .off
 mov [lastkey+si],bl
 mov [vels+si],bh
 jmp .save
.off:
 xor bh,bh
.save:
 imul di,si,128
 movzx ax,bl
 add di,ax
 ; Presence is one bit per pitch. The meter uses vels for velocity.
 test bh,bh
 jz .unset
 bts [held],di
 jmp .done
.unset:
 btr [held],di
.done:
 popa
 ret

; Always include Note CH for Panic. Do not disturb unrelated parts.
releaseall:
 pusha
 movzx si,byte [channel]
 mov byte [seen+si],1
 xor si,si
.ch:
 cmp byte [seen+si],0
 je .next
 mov ax,si
 or al,0b0h
 mov bx,64
 call msg
 imul di,si,128
 xor bx,bx
.key:
 bt [held],di
 jnc .skip
 mov ax,si
 or al,80h
 call msg
.skip:
 inc di
 inc bx
 cmp bx,128
 jb .key
 mov ax,si
 or al,0b0h
 mov bx,123
 call msg
 mov ax,si
 or al,0e0h
 mov bx,4000h
 call msg
.next:
 inc si
 cmp si,16
 jb .ch
 push es
 push ds
 pop es
 mov di,seen
 mov cx,heldend-seen
 xor ax,ax
 rep stosb
 pop es
 popa
 ret

mtoggle:
 cmp byte [waiting],0
 jne main
 xor byte [mactive],1
 jmp repaint
mroute:
 cmp byte [mode],0
 jne main
 ; TRIO -> FILE -> NOTE -> TRIO.
 dec byte [native]
 jns .known
 mov byte [native],2
 call rigName
 mov ax,si
 jmp status
.known:
 mov ax,onech
 cmp byte [native],0
 je status
 mov ax,filech
 jmp status
mmouse:
 cmp dx,160
 jb .other
 cmp dx,168
 jae .other
 cmp cx,136
 jae .other
 test bl,1
 jnz rtoggle
.other:
 test bl,4
 jnz stop
 test bl,2
 jnz mtoggle
 cmp dx,184
 jb main
 cmp cx,120
 jb mtoggle
 cmp cx,240
 jb mparts
 cmp cx,360
 jb mroute
 cmp cx,480
 jb stop
 mov al,' '
mkey:
 test al,al
 jz main
 cmp al,27
 je mtoggle
 cmp al,9
 je mparts
 cmp al,3
 je askExit
 or al,32
 cmp al,'k'
 je rtoggle
 cmp al,'c'
 je copen
 cmp al,'m'
 je mtoggle
 cmp al,'8'
 je mparts
 cmp al,'f'
 je mroute
 cmp al,'s'
 je stop
 cmp al,'p'
 je stop
 cmp al,' '
 jne main
 cmp byte [mode],0
 jne stop
 cmp word [count],0
 je main
 jmp play
mparts:
 xor byte [partsview],1
 jmp repaint

; Only paint the frame on entry or a transport change. Rebuild active
; rows at the main loop's UI rate. No DOS calls in the event stream.
mdraw:
 call hide
 xor di,di
 mov ax,0720h
 mov cx,2000
 rep stosw
 xor di,di
 mov ah,1fh
 mov si,mtitle
 call string
 mov di,122
 movzx bx,byte [mode]
 shl bx,1
 mov si,[states+bx]
 cmp word [notice],settingup
 jne .state
 mov si,duowait
.state:
 call string
 mov di,160+4
 mov si,bsource
 cmp byte [si],0
 jne .src
 mov si,filename
.src:
 mov ah,0eh
 call string
 mov di,160+40
 mov si,onech
 cmp byte [native],0
 je .route
 mov si,filech
 cmp byte [native],2
 jne .route
 call rigName
.route:
 mov ah,0bh
 call string
 cmp byte [native],0
 jne .buttons
 mov di,160+56
 movzx ax,byte [channel]
 inc ax
 mov cx,2
 call decimal
.buttons:
 mov di,20*160+4
 mov si,klabel
 mov ah,1fh
 call string
 mov di,23*160
 mov ah,30h
 mov si,mhelp
 call string
 mov di,3*160
 mov si,gmhead
 mov ah,1bh
 cmp byte [dualrun],0
 je .normal
 mov si,duohead
.normal:
 cmp byte [partsview],0
 je .header
 mov si,fbhead
.header:
 call string
 mov di,21*160+4
 mov ah,7
 mov si,gmhint
 cmp byte [dualrun],0
 je .regular
 mov si,duohint
.regular:
 cmp byte [partsview],0
 je .hint
 mov si,fbhint
 cmp byte [dualrun],0
 je .hint
 mov si,parthelp
.hint:
 call string
 jmp mrows
mrefresh:
 cmp byte [dirty],2
 je mdraw
 call hide
mrows:
 mov byte [dirty],0
 mov word [rownum],0
.row:
 mov si,[rownum]
 imul di,si,160
 add di,4*160+4
 cmp byte [partsview],0
 jne .part
 lea ax,[si+1]
 mov cx,2
 call decimal
 cmp byte [seen+si],0
 je .next
 push si
 push di
 add di,6
 mov ax,0f20h
 mov cx,27
 rep stosw
 pop di
 add di,6
 ; In TRIO show the physical output and its actual programmed FM patch.
 cmp byte [dualrun],0
 je .gm
 movzx bx,byte [srcchan+si]
 cmp byte [allocation+bx],0ffh
 je .gaia
 cmp byte [allocation+bx],0
 je .sc
 mov si,ylabel
 mov ah,0bh
 call string
 add di,6
 movzx si,byte [patch+bx]
 shl si,3
 add si,romnames
 mov ah,0eh
 call string
 pop si
 jmp .activity
.gaia:
 mov si,glabel
 mov ah,0ch
 call string
 add di,6
 mov al,[patch+bx]
 call shlabel
 mov ah,0eh
 call string
 pop si
 jmp .activity
.sc:
 mov si,slabel
 mov ah,0ah
 call string
 mov si,[rownum]
 jmp .dualname
.gm:
 movzx ax,byte [programs+si]
 test ax,ax
 jz .unknown
 push ax
 mov cx,3
 call decimal
 pop ax
 jmp .index
.dualname:
 movzx ax,byte [programs+si]
 test ax,ax
 jnz .index
 mov si,unspec
 jmp .label
.index:
 dec ax
 imul ax,21
 add ax,gmlist
 mov si,ax
 jmp .label
.unknown:
 add di,6
 mov si,unspec
.label:
 cmp word [rownum],9
 jne .name
 mov si,drumname
.name:
 add di,6
 mov ah,0fh
 call string
 pop si
 jmp .activity
.part:
 ; Display the transmitted assignments during playback. Never mark
 ; these as a received V reply.
 cmp byte [dualrun],0
 je .snapshot
 lea ax,[si+1]
 mov cx,2
 call decimal
 mov ax,[rownum]
 inc ax
 xor bx,bx
.search:
 cmp al,[partnum+bx]
 je .planned
 inc bx
 cmp bx,16
 jb .search
 jmp .next
.planned:
 movzx si,byte [outch+bx]
 push bx
 add di,6
 lea ax,[si+1]
 mov cx,2
 call decimal
 pop bx
 movzx ax,byte [patch+bx]
 mov bl,48
 div bl
 movzx dx,ah
 xor ah,ah
 add ax,2
 jmp .bank
.snapshot:
 ; Read only a checked reply for the currently selected system.
 cmp byte [cstate],2
 jne .missing
 mov al,[system]
 cmp al,[vreq+3]
 jne .missing
 lea ax,[si+1]
 mov cx,2
 call decimal
 imul bx,si,16
 add bx,cdata+32
 movzx si,byte [bx+1]
 cmp si,15
 ja .next
 push bx
 add di,6
 lea ax,[si+1]
 mov cx,2
 call decimal
 pop bx
 movzx ax,byte [bx+4]
 movzx dx,byte [bx+5]
 cmp ax,6
 ja .next
 cmp dx,47
 ja .next
.bank:
 push si
 push ax
 push dx
 add di,8
 inc ax
 mov cx,2
 call decimal
 add di,2
 pop dx
 push dx
 mov ax,dx
 inc ax
 mov cx,2
 call decimal
 pop dx
 pop ax
 mov si,ramname
 sub ax,2
 jb .rom
 imul ax,48
 add ax,dx
 shl ax,3
 add ax,romnames
 mov si,ax
.rom:
 add di,4
 mov ah,0eh
 call string
 pop si
 jmp .activity
.missing:
 mov si,needconf
 mov ah,0eh
 call string
 jmp showmouse
.activity:
 ; Count distinct held pitches. The meter shows the last attack
 ; velocity while keys are down, independent of pedal sustain.
 imul di,word [rownum],160
 add di,4*160+64
 mov ax,0f20h
 mov cx,46
 rep stosw
 sub di,92
 movzx ax,byte [vols+si]
 test ax,ax
 jz .novol
 dec ax
 mov cx,3
 call decimal
 jmp .keys
.novol:
 add di,6
.keys:
 imul bx,si,128
 mov cx,128
 xor ax,ax
.scan:
 bt [held],bx
 adc ax,0
 inc bx
 loop .scan
 test ax,ax
 jz .next
 add di,6
 mov cx,3
 call decimal
 add di,6
 movzx ax,byte [lastkey+si]
 mov cx,3
 call decimal
 add di,6
 movzx ax,byte [vels+si]
 mov cx,3
 call decimal
 add di,4
 movzx cx,byte [vels+si]
 add cx,5
 xor dx,dx
 mov ax,cx
 mov bx,6
 div bx
 mov cx,ax
 mov ax,0bdbh
.bar:
 cmp cx,4
 ja .pixel
 mov ah,0eh
.pixel:
 stosw
 loop .bar
.next:
 inc word [rownum]
 cmp byte [partsview],0
 je .sixteen
 cmp word [rownum],8
 jb .row
 jmp showmouse
.sixteen:
 cmp word [rownum],16
 jb .row
 jmp showmouse
duohead db '  OUT  DEV   INSTRUMENT         VOL   KEYS  LAST  VEL  ATTACK                   ',0
duohint db 'FM = FB-01   SC = SC-55   GA = SH-01   CH 10 = SC drums   8 = FM parts.',0
parthelp db 'Part assignments sent to the FB-01. Stop and use V to verify hardware.',0
ylabel db 'FM ',0
slabel db 'SC ',0
glabel db 'GA ',0
duowait db 'SETUP',0
klabel db ' K  Piano roll ',0
mtitle db '  STUDIO      /   MIDI MONITOR                               ',0
onech db 'NOTE CH    /   Single voice, bank and program changes skipped',0
filech db 'FILE CH   /   Original channels and program changes',0
gmhead db '  CH   PGM   GM INSTRUMENT      VOL   KEYS  LAST  VEL  ATTACK                   ',0
fbhead db '  PT   CH    BANK   VOICE       VOL   KEYS  LAST  VEL  ATTACK                   ',0
gmhint db 'GM names follow program numbers 001-128. CH 10 assumes GM drums.',0
fbhint db 'Last V snapshot. Meters follow channel traffic, including shared channels.',0
needconf db 'Return with M. Stop and press V to read the FB-01 configuration first.',0
mhelp db '  M  Back       8  Swap view   F  Route       S  Stop        Space  Play / Stop ',0
unspec db 'Unspecified',0
drumname db 'GM drums',0
ramname db 'RAM',0
romnames:
%include "ROM.INC"
gmlist:
%include "GM.INC"

