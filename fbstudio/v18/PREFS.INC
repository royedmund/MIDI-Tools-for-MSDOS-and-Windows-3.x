; Settings are deliberately small and fixed width. Validate every byte
; before applying ANY value. Save via a sibling file, then rename it.
prefFile db 'STUDIO.INI',0
prefTemp db 'STUDIO.NEW',0
prefBak db 'STUDIO.OLD',0
prefErr db 'Settings error. Check STUDIO.INI, STUDIO.NEW and STUDIO.OLD.',0
prefLock db 0
prefText db '[Studio]',13,10
%macro pref 5
 db %1,'='
%2 db %3,13,10
%endmacro
 pref 'NoteCH',pnote,'016',channel,16
 pref 'System',psys,'001',system,16
 pref 'Part',ppart,'001',part,8
 pref 'Slot',pslot,'001',slot,99
 pref 'Pads',ppads,'000',splitpad,1
 pref 'Jam',pjam,'000',jam,1
 pref 'Remote',prem,'000',remote,1
 pref 'Loop',ploop,'000',repeatplay,1
 pref 'Trio',ptrio,'001',useGaia,1
 pref 'Device',pdev,'001',adev,3
 pref 'Mono',pmono,'000',scmono,1
 pref 'Ghost',pghost,'001',scghost,1
 pref 'Flats',pflat,'000',scflat,1
 pref 'SCprog',pscp,'000',aprog,127
 pref 'FBbank',pfbb,'001',abank+1,4
 pref 'FBprog',pfbp,'020',aprog+1,47
 pref 'GAbank',pgab,'002',abank+2,3
 pref 'GAprog',pgap,'000',aprog+2,63
prefLen equ $-prefText
; offset, maximum, bias, live address. Live channels are zero based.
%macro setting 4
 db %1-prefText,%2,%3
 dw %4
%endmacro
prefs:
 setting pnote,16,1,channel
 setting psys,16,1,system
 setting ppart,8,1,part
 setting pslot,99,1,slot
 setting ppads,1,0,splitpad
 setting pjam,1,0,jam
 setting prem,1,0,remote
 setting ploop,1,0,repeatplay
 setting ptrio,1,0,useGaia
 setting pdev,3,1,adev
 setting pmono,1,0,scmono
 setting pghost,1,0,scghost
 setting pflat,1,0,scflat
 setting pscp,127,0,aprog
 setting pfbb,4,0,abank+1
 setting pfbp,47,0,aprog+1
 setting pgab,3,0,abank+2
 setting pgap,63,0,aprog+2
 db 255
; DS:DX filename, CX maximum. Read into the idle MIDI file segment.
readini:
 mov ax,3d00h
 int 21h
 jc .end
 mov bx,ax
 push ds
 push fs
 pop ds
 xor dx,dx
 mov ah,3fh
 int 21h
 pop ds
 pushf
 push ax
 mov ah,3eh
 int 21h
 pop ax
 popf
.end:
 ret
prefLoad:
 mov dx,prefFile
 mov cx,prefLen+1
 call readini
 jnc .check
 cmp ax,2
 je .done
 jmp .bad
.check:
 cmp ax,prefLen
 jne .bad
 mov si,prefs
 xor bx,bx
.next:
 cmp bl,[si]
 jne .fixed
 mov ax,[fs:bx+1]
 call twoDigits
 jc .bad
 mov ah,[fs:bx]
 sub ah,'0'
 cmp ah,1
 ja .bad
 aad 100
 cmp al,[si+1]
 ja .bad
 sub al,[si+2]
 jc .bad
 mov [rbuffer+bx],al
 add bx,3
 add si,5
 jmp .more
.fixed:
 mov al,[fs:bx]
 cmp al,[prefText+bx]
 jne .bad
 inc bx
.more:
 cmp bx,prefLen
 jb .next
 cmp byte [rbuffer+pgab-prefText],3
 jne .valid
 cmp byte [rbuffer+pgap-prefText],8
 jae .bad
.valid:
 mov si,prefs
.apply:
 movzx bx,byte [si]
 mov di,[si+3]
 mov al,[rbuffer+bx]
 mov [di],al
 mov eax,[fs:bx]
 mov [prefText+bx],eax
 add si,5
 cmp byte [si],255
 jne .apply
.done:
 ret
.bad:
 mov byte [prefLock],1
 mov word [notice],prefErr
 ret
twoDigits:
 sub ax,3030h
 cmp al,9
 ja .bad
 cmp ah,9
 ja .bad
 xchg al,ah
 aad
 clc
 ret
.bad:
 stc
 ret
; Build a candidate without changing the startup snapshot. ZF = unchanged.
prefCompare:
 mov si,prefText
 mov di,rbuffer
 mov cx,prefLen
 rep movsb
 mov si,prefs
.loop:
 movzx bx,byte [si]
 mov di,[si+3]
 mov al,[di]
 add al,[si+2]
 aam 100
 add ah,'0'
 mov [rbuffer+bx],ah
 inc bx
 aam
 xchg al,ah
 add ax,3030h
 mov [rbuffer+bx],ax
 add si,5
 cmp byte [si],255
 jne .loop
 mov si,prefText
 mov di,rbuffer
 mov cx,prefLen
 repe cmpsb
 ret
prefSave:
 cmp byte [prefLock],0
 jne .bad
 mov dx,prefTemp
 xor cx,cx
 mov ah,5bh
 int 21h
 jc .bad
 mov bx,ax
 mov dx,rbuffer
 mov cx,prefLen
 mov ah,40h
 int 21h
 jc .close
 cmp ax,prefLen
 jne .close
 mov ah,3eh
 int 21h
 jc .remove
 mov dx,prefBak
 mov ah,41h
 int 21h
 mov dx,prefFile
 mov di,prefBak
 mov ah,56h
 int 21h
 jnc .install
 cmp ax,2
 jne .remove
.install:
 mov dx,prefTemp
 mov di,prefFile
 mov ah,56h
 int 21h
 jc .restore
 mov si,rbuffer
 mov di,prefText
 mov cx,prefLen
 rep movsb
 clc
 ret
.restore:
 mov dx,prefBak
 mov di,prefFile
 mov ah,56h
 int 21h
 jmp .remove
.close:
 mov ah,3eh
 int 21h
.remove:
 mov dx,prefTemp
 mov ah,41h
 int 21h
.bad:
 stc
 ret
