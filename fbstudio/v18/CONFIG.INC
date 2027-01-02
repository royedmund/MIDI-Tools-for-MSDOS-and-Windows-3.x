; C is a stopped-transport editor. Nothing goes to any synth until
; Space starts TRIO playback. Esc discards the draft, even after Auto.
config db 0
crow dw 0
ccol dw 0
cold db 0
draft times 48 db 0
ctext dw chint
ctitle db '  STUDIO      /   MIDI CONFIGURATION       TRIO                FREE FM NOTES    ',0
chead db '  IN   GM SOURCE             PEAK   MODULE    OUT   BANK  VOICE      PART  NOTES',0
chint db 'D Auto DUO    A Auto TRIO    Arrows move    +/- change    Tab next field',0
cfull db 'All 8 FM notes reserved. Reduce NOTES or change another part to SC-55.',0
cdrum db 'Channel 10 is reserved for SC-55 percussion.',0
csc db 'SC-55 follows the original file. Switch MODULE to FB-01 or GAIA for controls.',0
clegend db 'OUT swaps channels. FB-01 fixed ROM voice. GAIA fixed CH15. SC-55 follows file.',0
cgfixed db 'GAIA SH-01 is fixed on channel 15. Its BANK and VOICE choose the patch.',0
duoLegend db 'DUO uses all 16 channels. Disconnect GAIA MIDI IN to prevent doubling.',0
cfoot db '  Enter Apply    A TRIO    W Save    L Recall    Esc Cancel    - Less    + More ',0
cfb db 'FB-01',0
crol db 'SC-55',0
cgaia db 'GAIA ',0
cauto db 'File',0
cchange db 'Multiple / bank',0
cblank db '---',0
cpos dw 36,46,52,58,75
cwidth dw 7,4,4,13,4
beforeDirty db 0
copen:
 mov al,[routeDirty]
 mov [beforeDirty],al
 cmp byte [mode],0
 jne main
 cmp byte [waiting],0
 jne main
 cmp word [count],0
 je empty
 call namefile
 mov ax,[filename+4]
 mov [cfile+3],ax
 mov al,[native]
 mov [cold],al
 mov si,allocation
 mov di,draft
 mov cx,48
 rep movsb
 mov byte [config],1
 mov word [ctext],chint
 jmp repaint
ckey:
 cmp al,3
 je askExit
 cmp al,27
 je ccancel
 cmp al,13
 je capply
 cmp ah,48h
 je .up
 cmp ah,50h
 je .down
 cmp ah,4bh
 je .left
 cmp ah,4dh
 je .right
 cmp al,9
 je .right
 cmp al,'-'
 je cless
 cmp al,'+'
 je cmore
 cmp al,'='
 je cmore
 or al,32
 cmp al,'c'
 je capply
 cmp al,'w'
 je cw
 cmp al,'l'
 je cload
 cmp al,'d'
 je cduo
 cmp al,'a'
 je creset
 jmp main
.up:
 dec word [crow]
 jmp .wrap
.down:
 inc word [crow]
.wrap:
 and word [crow],15
 jmp cgood
.left:
 sub word [ccol],2
 jns cgood
 mov word [ccol],8
 jmp cgood
.right:
 add word [ccol],2
 cmp word [ccol],10
 jb cgood
 mov word [ccol],0
 jmp cgood
cmouse:
 test bl,4
 jnz ccancel
 shr cx,3
 shr dx,3
 cmp dx,21
 jne .foot
 cmp cx,15
 jb cduo
 cmp cx,30
 jb creset
 jmp main
.foot:
 cmp dx,23
 jb .row
 cmp cx,16
 jb capply
 cmp cx,26
 jb creset
 cmp cx,36
 jb cw
 cmp cx,48
 jb cload
 cmp cx,61
 jb ccancel
 cmp cx,71
 jb cless
 jmp cmore
.row:
 sub dx,3
 cmp dx,15
 ja main
 mov [crow],dx
 cmp cx,36
 jb cgood
 mov si,8
.find:
 cmp cx,[cpos+si]
 jae .found
 sub si,2
 jmp .find
.found:
 mov [ccol],si
 test bl,2
 jnz cless
 jmp cmore
cduo:
 xor al,al
 call planrig
 jmp cgood
creset:
 mov al,1
 call planrig
 jmp cgood
ccancel:
 mov al,[beforeDirty]
 mov [routeDirty],al
 mov si,draft
 mov di,allocation
 mov cx,48
 rep movsb
 call reindex
 mov al,[cold]
 mov [native],al
 mov byte [config],0
 jmp repaint
capply:
 mov si,draft
 mov di,allocation
 mov cx,48
 repe cmpsb
 je .same
 mov si,cfrows
 mov di,allocation
 mov cx,48
 repe cmpsb
 setne byte [routeDirty]
.same:
 ; reindex counts the sole GAIA owner, if present. The editor and the
 ; preset validator enforce unique outputs and a maximum of one owner.
 mov al,[hasGaia]
 mov [useGaia],al
 mov byte [config],0
 mov byte [native],2
 mov byte [partsview],0
 call rigName
 mov ax,si
 jmp status
cless:
 mov dl,-1
 jmp cadjust
cmore:
 mov dl,1
cadjust:
 mov si,[crow]
 mov ax,cdrum
 cmp si,9
 je cwarn
 mov bx,[ccol]
 test bx,bx
 jz .module
 cmp bx,2
 je .swap
 mov ax,csc
 cmp byte [allocation+si],0
 je cwarn
 cmp byte [allocation+si],0ffh
 je .gaiaedit
 cmp bx,8
 je .notes
 ; Bank changes retain the voice number, wrapping across banks 3..7.
 cmp bx,4
 jne .step
 imul dx,48
.step:
 mov al,[patch+si]
 add al,dl
 test dl,80h
 jnz .negative
 jc .over
 cmp al,240
 jb .store
.over:
 sub al,240
 jmp .store
.negative:
 jc .store
 add al,240
.store:
 mov [patch+si],al
 jmp cgood
.gaiaedit:
 cmp bx,8
 jne .gpatch
 mov ax,cgfixed
 jmp cwarn
.gpatch:
 movzx ax,byte [patch+si]
 mov cx,ax
 shr cx,6
 and ax,63
 cmp bx,4
 jne .gvoice
 add cl,dl
 and cl,3
 cmp cl,3
 jne .gstore
 cmp ax,7
 jbe .gstore
 mov ax,7
 jmp .gstore
.gvoice:
 add al,dl
 cmp cl,3
 je .gpcm
 and al,63
 jmp .gstore
.gpcm:
 and al,7
.gstore:
 shl cx,6
 or ax,cx
 mov [patch+si],al
 jmp cgood
.module:
 cmp byte [allocation+si],0ffh
 je .fromgaia
 cmp byte [allocation+si],0
 je .fromsc
 cmp dl,1
 je .togaia
 mov byte [allocation+si],0
 jmp cgood
.fromsc:
 cmp dl,1
 je .reserve
 jmp .togaia
.fromgaia:
 cmp dl,1
 jne .tofb
 mov byte [allocation+si],0
 jmp cgood
.tofb:
 mov byte [allocation+si],0
 mov byte [patch+si],68
 jmp .reserve
.togaia:
 xor bx,bx
.gclear:
 cmp bx,si
 je .gnext
 cmp byte [allocation+bx],0ffh
 jne .gnext
 mov byte [allocation+bx],0
.gnext:
 inc bx
 cmp bx,16
 jb .gclear
 mov byte [allocation+si],0ffh
 mov byte [patch+si],128
 mov al,[outch+si]
 cmp al,GAIA_CH
 je cgood
 xor bx,bx
.gowner:
 cmp bx,si
 je .gonext
 cmp byte [outch+bx],GAIA_CH
 je .goswap
.gonext:
 inc bx
 cmp bx,16
 jb .gowner
 jmp cgood
.goswap:
 mov [outch+bx],al
 mov byte [outch+si],GAIA_CH
 jmp cgood
.reserve:
 cmp byte [patch+si],240
 jb .peak
 mov byte [patch+si],68
.peak:
 mov al,[peak+si]
 test al,al
 jnz .limit
 inc al
.limit:
 cmp al,[budget]
 jbe .take
 mov al,[budget]
.take:
 test al,al
 jz .full
 mov [allocation+si],al
 jmp cgood
.notes:
 cmp dl,1
 jne .reduce
 cmp byte [budget],0
 je .full
 inc byte [allocation+si]
 jmp cgood
.reduce:
 cmp byte [allocation+si],1
 jbe cgood
 dec byte [allocation+si]
 jmp cgood
.full:
 mov ax,cfull
 jmp cwarn
.swap:
 cmp byte [allocation+si],0ffh
 jne .swapok
 mov ax,cgfixed
 jmp cwarn
.swapok:
 ; Swap, never duplicate, so controllers and Note Off stay together.
 ; Channel 15 belongs to the GAIA while a GAIA row exists.
 mov al,[outch+si]
.advance:
 add al,dl
 and al,15
 cmp al,9
 je .advance
 cmp al,GAIA_CH
 jne .owner0
 xor bx,bx
.gscan:
 cmp byte [allocation+bx],0ffh
 je .advance
 inc bx
 cmp bx,16
 jb .gscan
.owner0:
 xor bx,bx
.owner:
 cmp [outch+bx],al
 je .switch
 inc bx
 cmp bx,16
 jb .owner
 jmp main
.switch:
 xchg al,[outch+si]
 mov [outch+bx],al
cgood:
 call reindex
 mov ax,chint
cwarn:
 mov [ctext],ax
 jmp repaint

; Screen cells contain a character and a colour. Decimal writes only
; characters, so the highlight can be applied after drawing the row.
cdraw:
 call hide
 mov byte [dirty],0
 xor di,di
 mov ax,0720h
 mov cx,2000
 rep stosw
 xor di,di
 mov ah,1fh
 mov si,ctitle
 call string
 mov di,86
 call rigName
 mov cx,4
.rigname:
 lodsb
 stosw
 loop .rigname
 mov di,154
 movzx ax,byte [budget]
 mov cx,1
 call decimal
 mov di,160+4
 mov ah,0eh
 mov si,cfile
 call string
 mov di,160+40
 mov si,bsource
 cmp byte [si],0
 jne .src
 mov si,filename
.src:
 mov ah,0bh
 call string
 mov di,320
 mov ah,1bh
 mov si,chead
 call string
 mov di,20*160+4
 mov si,clegend
 cmp byte [hasGaia],1
 je .legend
 mov si,duoLegend
.legend:
 mov ah,0bh
 call string
 mov di,21*160+4
 mov si,[ctext]
 mov ah,0eh
 call string
 mov di,23*160
 mov si,cfoot
 mov ah,30h
 call string
 mov word [rownum],0
.row:
 mov si,[rownum]
 imul di,si,160
 add di,3*160
 push di
 add di,4
 lea ax,[si+1]
 mov cx,2
 call decimal
 add di,6
 push si
 movzx ax,byte [firstpg+si]
 cmp si,9
 je .drums
 cmp byte [changing+si],0
 jne .variable
 mov si,cblank
 test ax,ax
 jz .name
 dec ax
 imul ax,21
 add ax,gmlist
 mov si,ax
 jmp .name
.drums:
 mov si,drumname
 jmp .name
.variable:
 mov si,cchange
.name:
 mov ah,0fh
 call string
 pop si
 pop di
 push di
 add di,58
 movzx ax,byte [peak+si]
 mov cx,3
 call decimal
 add di,8
 push si
 cmp byte [allocation+si],0ffh
 jne .notgaia
 mov si,cgaia
 mov ah,0ch
 jmp .module
.notgaia:
 mov ah,0bh
 cmp byte [allocation+si],0
 mov si,cfb
 jne .module
 mov si,crol
 mov ah,0ah
.module:
 call string
 pop si
 add di,10
 movzx ax,byte [outch+si]
 inc ax
 mov cx,2
 call decimal
 add di,8
 cmp byte [allocation+si],0ffh
 je .gaia
 cmp byte [allocation+si],0
 jne .yam
 mov si,cauto
 mov ah,8
 call string
 jmp .highlight
.gaia:
 movzx ax,byte [patch+si]
 shr ax,6
 imul ax,5
 add ax,shgroup
 mov si,ax
 mov ah,0eh
 call string
 add di,8
 mov si,[rownum]
 mov al,[patch+si]
 call shlabel
 add si,5
 mov ah,0ch
 call string
 jmp .highlight
.yam:
 movzx ax,byte [patch+si]
 mov bl,48
 div bl
 push ax
 xor ah,ah
 add ax,3
 mov cx,2
 call decimal
 add di,8
 pop ax
 movzx ax,ah
 inc ax
 mov cx,2
 call decimal
 add di,2
 push si
 movzx si,byte [patch+si]
 shl si,3
 add si,romnames
 mov ah,0eh
 call string
 pop si
 add di,2
 movzx ax,byte [partnum+si]
 mov cx,2
 call decimal
 add di,8
 movzx ax,byte [allocation+si]
 mov cx,2
 call decimal
.highlight:
 pop di
 mov si,[rownum]
 cmp si,[crow]
 jne .next
 mov byte [es:di+1],0eh
 mov byte [es:di],'>'
 mov bx,[ccol]
 add di,[cpos+bx]
 add di,[cpos+bx]
 mov cx,[cwidth+bx]
.hi:
 mov byte [es:di+1],30h
 add di,2
 loop .hi
.next:
 inc word [rownum]
 cmp word [rownum],16
 jb .row
 jmp showmouse

; W saves the visible draft. L validates into a temporary buffer before
; touching the draft. A file contains 'TRI1', then three 16-byte arrays:
; allocations, output channels and patch indexes. Older 'DUO1' presets
; still recall. Never overwrite a preset.
cfile db 'STR01.CFG',0
cfdata db 'TRI1'
cfrows times 49 db 0
csaved db 'Preset saved. Enter applies it. Esc leaves the saved file on disk.',0
cread db 'Preset recalled. Check the channels, then Enter applies or Esc cancels.',0
cerr db 'Save failed. Choose a free SLOT on the editor. Existing files are protected.',0
cbad db 'Missing or invalid preset. No assignments changed.',0
cw:
 mov dx,cfile
 xor cx,cx
 mov ah,5bh
 int 21h
 jc .bad
 mov bx,ax
 mov dword [cfdata],'TRI1'
 cmp byte [hasGaia],0
 jne .trio
 mov dword [cfdata],'DUO1'
.trio:
 mov si,allocation
 mov di,cfrows
 mov cx,48
 rep movsb
 mov cx,52
 mov dx,cfdata
 mov ah,40h
 int 21h
 jc .close
 cmp ax,52
 jne .close
 mov ah,3eh
 int 21h
 jc .bad
 mov byte [routeDirty],0
 mov si,draft
 mov di,allocation
 mov cx,48
 repe cmpsb
 jne .new
 mov byte [beforeDirty],0
.new:
 cmp byte [exitSave],0
 jne exitMore
 mov ax,csaved
 jmp cwarn
.close:
 mov ah,3eh
 int 21h
.bad:
 mov ax,cerr
 cmp byte [exitSave],0
 jne status
 jmp cwarn
cload:
 mov dx,cfile
 mov ax,3d00h
 int 21h
 jnc .opened
 ; Fall back to a v0.9 DUO preset in the same slot.
 mov word [cfile],'DU'
 mov byte [cfile+2],'O'
 mov dx,cfile
 mov ax,3d00h
 int 21h
 pushf
 push ax
 mov word [cfile],'ST'
 mov byte [cfile+2],'R'
 pop ax
 popf
 jc .bad
.opened:
 mov bx,ax
 mov cx,53
 mov dx,cfdata
 mov ah,3fh
 int 21h
 pushf
 push ax
 mov ah,3eh
 int 21h
 pop ax
 popf
 jc .bad
 cmp ax,52
 jne .bad
 cmp dword [cfdata],'TRI1'
 je .header
 cmp dword [cfdata],'DUO1'
 jne .bad
.header:
 cmp byte [cfrows+9],0
 jne .bad
 cmp byte [cfrows+16+9],9
 jne .bad
 xor dx,dx
 mov cx,8
 xor bp,bp
 xor si,si
.row:
 movzx ax,byte [cfrows+si]
 cmp ax,0ffh
 je .grow
 sub cx,ax
 jc .bad
 cmp byte [cfrows+32+si],240
 jae .bad
 jmp .outchk
.grow:
 inc bp
 cmp bp,1
 ja .bad
 cmp byte [cfrows+16+si],GAIA_CH
 jne .bad
 cmp byte [cfrows+32+si],199
 ja .bad
.outchk:
 movzx ax,byte [cfrows+16+si]
 cmp ax,15
 ja .bad
 bts dx,ax
 jc .bad
 inc si
 cmp si,16
 jb .row
 mov di,allocation
 mov si,cfrows
 mov cx,48
 rep movsb
 call reindex
 mov ax,cread
 jmp cwarn
.bad:
 mov ax,cbad
 jmp cwarn

