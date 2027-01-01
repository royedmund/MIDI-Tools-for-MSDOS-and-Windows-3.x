; GAIA sound module. Use the receive list from the SH-01 implementation.
; Settings are local until explicitly transmitted. Keep C presets separate.
; Direct shortcut avoids requesting unrelated FB-01 dumps on a GAIA-only rig.
gadirect:
 cmp byte [waiting],0
 jne main
 mov byte [viewing],1
 mov byte [vpage],3
 mov al,[part]
 mov [vpart],al
 mov byte [vstate],3
 mov byte [cstate],3
 jmp vrepaint
garow db 0
gapatch db 128
gaval db 0,24,100,64,127,0
gacc db 1,5,7,10,11,64
ganames dw ga1,ga2,ga3,ga4,ga5,ga6
ga1 db 'Modulation',0
ga2 db 'Portamento time',0
ga3 db 'Volume',0
ga4 db 'Pan',0
ga5 db 'Expression',0
ga6 db 'Hold pedal',0
gatitle db 'MIDI STUDIO 1.5   /   VIEW',0
gatabs db ' 1  Voice    2  Operators     3  Configuration ',0
gafour db ' 4  SH-01 ',0
gahead db 'ROLAND GAIA SH-01    /    LIVE CONTROLLER                          TX CH 15',0
gacol db '   PARAMETER             CC     VALUE       LEVEL',0
gafoot db 'V/Esc Back   1-4 View   Up/Dn Row   +/- Value   Enter CC   B Bank   P Patch',0
gaslot db 'BANK / PATCH                  [ B ] Bank    [ P ] Next    [ Space ] Send',0
gamsg db 'Set GM Parts OFF at the GAIA. Sends mute the SC-55 part on channel 15.',0
gastatus dw galocal
galocal db 'Local preview. Space sends the patch. Enter sends the highlighted control.',0
gaccok db 'Control sent on channel 15.',0
gapok db 'Bank and program sent. Use C to assign the patch for playback.',0
gadraw:
 call blank
 mov ax,1f00h
 mov si,gatitle
 call bartext
 mov ax,1f02h
 mov si,gatabs
 call bartext
 mov di,320+96
 mov ah,30h
 mov si,gafour
 call string
 mov ax,4f04h
 mov si,gahead
 call bartext
 mov ax,0b06h
 mov si,gaslot
 call bartext
 mov al,[gapatch]
 call shlabel
 mov di,6*160+34
 mov ah,0eh
 call string
 mov ax,1f08h
 mov si,gacol
 call bartext
 xor si,si
.row:
 push si
 mov ax,si
 add al,10
 mov ah,0fh
 mov bx,si
 cmp bl,[garow]
 jne .normal
 mov ah,4fh
.normal:
 call stripe
 cmp ah,4fh
 jne .name
 mov word [es:di+4],4e3eh
.name:
 add di,10
 push di
 shl bx,1
 mov si,[ganames+bx]
 call string
 pop di
 add di,48
 pop si
 movzx ax,byte [gacc+si]
 mov cx,2
 call decimal
 add di,10
 movzx ax,byte [gaval+si]
 mov cx,3
 call decimal
 add di,14
 movzx cx,byte [gaval+si]
 add cx,3
 shr cx,2
 jcxz .next
 mov ax,0bb0h
 mov bx,si
 cmp bl,[garow]
 jne .fill
 mov ax,4edbh
.fill:
 rep stosw
.next:
 inc si
 cmp si,6
 jb .row
 mov ax,0a13h
 mov si,[gastatus]
 call bartext
 mov ax,0e15h
 mov si,gamsg
 call bartext
 mov ax,3018h
 mov si,gafoot
 call bartext
 jmp showmouse
gamouse:
 cmp dl,2
 jne .row
 mov al,'1'
 cmp cl,14
 jb .key
 inc al
 cmp cl,30
 jb .key
 inc al
 cmp cl,44
 jb .key
 jmp main
.key:
 xor ah,ah
 jmp vkey
.row:
 cmp dl,24
 je vclose
 cmp dl,6
 jne .select
 cmp cl,44
 jb gabank
 cmp cl,58
 jb gaplus
 jmp gaplay
.select:
 sub dl,10
 cmp dl,5
 ja main
 mov [garow],dl
 cmp cl,46
 jb vrepaint
 sub cl,46
 cmp cl,31
 ja vrepaint
 shl cl,2
 movzx bx,dl
 mov [gaval+bx],cl
 jmp gadirty
gakey:
 ; vkey lowercases AL with OR 20h. Enter becomes '-' so use scan
 ; and original AL, preserved by vkey in DL.
 cmp dl,13
 je gasend
 cmp ah,48h
 je .up
 cmp ah,50h
 je .down
 cmp al,'b'
 je gabank
 cmp al,'p'
 je gaplus
 cmp dl,32
 je gaplay
 cmp al,'s'
 je vpanic
 movzx bx,byte [garow]
 cmp al,'-'
 je .less
 cmp al,'+'
 je .more
 cmp al,'='
 jne main
.more:
 cmp byte [gaval+bx],127
 jae main
 inc byte [gaval+bx]
 jmp gadirty
.less:
 cmp byte [gaval+bx],0
 je main
 dec byte [gaval+bx]
 jmp gadirty
.up:
 add byte [garow],4
.down:
 inc byte [garow]
 cmp byte [garow],6
 jb vrepaint
 sub byte [garow],6
 jmp vrepaint
gabank:
 and byte [gapatch],0c0h
 add byte [gapatch],64
 jmp gadirty
gaplus:
 mov al,[gapatch]
 inc al
 cmp al,200
 jb .normal
 mov al,192
.normal:
 and al,63
 and byte [gapatch],0c0h
 or [gapatch],al
gadirty:
 mov word [gastatus],galocal
 jmp vrepaint
gamute:
 mov ax,100eh
 jmp rset
gaplay:
 call gamute
 mov al,[gapatch]
 call shselect
 mov word [gastatus],gapok
 jmp vrepaint
gasend:
 call gamute
 movzx si,byte [garow]
 mov bl,[gacc+si]
 mov bh,[gaval+si]
 mov al,0beh
 call emit
 mov word [gastatus],gaccok
 jmp vrepaint
