; Each config field is decimal 000-255. Offsets point into the template.
inifile db 'FBKEYS.INI',0
tempfile db 'FBKEYS.$$$',0
bakfile db 'FBKEYS.BAK',0
badfile db 'INI invalid / unavailable. Defaults active. W replaces.',0
loaded db 'FBKEYS.INI loaded',0
saved db 'Saved FBKEYS.INI',0
failed db 'Save failed. Check disk, permissions and FBKEYS.$$$',0
; One byte per setting in the same order as layout. The first eight
; mapping slots are knobs, the next eight are pads. Channel zero
; denotes an unused assignment.
settings:
bank db 4
voice db 21
volume db 102
pan db 64
floor db 1
ceiling db 127
kind times 16 db 0
channels times 16 db 0
ids times 16 db 0
favbank times 8 db 4
favvoice db 17,19,21,23,25,26,30,31
modes times 8 db 0
steps times 8 db 1
fields equ $-settings
%include "LAYOUT.INC"
buffer times inilen+1 db 0
candidate times fields db 0

; A missing file leaves the compiled defaults active. Read one extra
; byte so an overlong file cannot look like a valid settings file.
loadini:
 mov dx,inifile
 mov ax,3d00h
 int 21h
 jnc .open
 cmp ax,2
 je .done
 jmp .bad
.open:
 mov bx,ax
 mov dx,buffer
 mov cx,inilen+1
 mov ah,3fh
 int 21h
 pushf
 push ax
 mov ah,3eh
 int 21h
 pop ax
 popf
 jc .bad
; A version 1.2 file ends after 702 bytes. Supply default encoder
; modes and steps from the new template, then validate as usual.
 cmp ax,702
 jne .full
 mov si,template+702
 mov di,buffer+702
 mov cx,inilen-702
 rep movsb
 jmp .decode
.full:
 cmp ax,inilen
 jne .bad
.decode:
 xor bx,bx
 mov si,layout
.loop:
 mov di,[si]
 xor ax,ax
 mov cx,3
; Accumulate three decimal digits, then put back the template digits
; in the read buffer. A later whole-file comparison checks every other
; character.
.num:
 mov dl,[buffer+di]
 sub dl,48
 cmp dl,9
 ja .bad
 imul ax,ax,10
 xor dh,dh
 add ax,dx
 mov dl,[template+di]
 mov [buffer+di],dl
 inc di
 loop .num
 test ah,ah
 jnz .bad
 cmp al,[si+2]
 jb .bad
 cmp al,[si+3]
 ja .bad
 mov [candidate+bx],al
 inc bx
 add si,4
 cmp bx,fields
 jb .loop
 mov si,template
 mov di,buffer
 mov cx,inilen
 repe cmpsb
 jne .bad
 mov al,[candidate+4]
 cmp al,[candidate+5]
 ja .bad
 xor bx,bx
; Check the velocity bounds and each active mapping before replacing
; live settings. Reject duplicate type, channel and number
; combinations.
.validate:
 mov al,[candidate+6+bx]
 test al,al
 jz .next
 cmp byte [candidate+22+bx],0
 je .bad
 cmp al,2
 jne .pad
 cmp byte [candidate+38+bx],119
 ja .bad
 jmp .check
.pad:
 cmp bx,8
 jb .bad
.check:
 mov di,bx
.dup:
 test di,di
 jz .next
 dec di
 cmp al,[candidate+6+di]
 jne .dup
 mov dl,[candidate+22+di]
 cmp dl,[candidate+22+bx]
 jne .dup
 mov dl,[candidate+38+di]
 cmp dl,[candidate+38+bx]
 je .bad
.next:
 inc bx
 cmp bx,16
 jb .validate
 mov si,candidate
 mov di,settings
 mov cx,fields
 rep movsb
 mov word [notice],loaded
.done:
 ret
.bad:
 mov word [notice],badfile
 ret

; W silences the instrument and encodes the current settings into the
; template. Work from right to left to keep leading zeroes.
saveini:
 call panic
 mov byte [learning],255
 mov word [notice],failed
 push ds
 pop es
 xor bx,bx
 mov si,layout
.encode:
 mov di,[si]
 add di,2
 movzx ax,byte [settings+bx]
 mov cx,3
 mov dl,10
.digit:
 div dl
 add ah,48
 mov [template+di],ah
 xor ah,ah
 dec di
 loop .digit
 inc bx
 add si,4
 cmp bx,fields
 jb .encode
 xor cx,cx
; DOS create-new refuses to overwrite a leftover temporary file. Check
; the full write and close before renaming the existing INI to BAK.
 mov dx,tempfile
 mov ah,5bh
 int 21h
 jc main
 mov bx,ax
 mov cx,inilen
 mov dx,template
 mov ah,40h
 int 21h
 pushf
 push ax
 mov ah,3eh
 int 21h
 jc .closefail
 pop ax
 popf
 jc .remove
 cmp ax,inilen
 jne .remove
 mov dx,inifile
 mov ax,4300h
 int 21h
 jc .missing
 mov dx,bakfile
 mov ah,41h
 int 21h
 mov dx,inifile
 mov di,bakfile
 mov ah,56h
 int 21h
 jc .remove
 mov dx,tempfile
 mov di,inifile
 mov ah,56h
 int 21h
 jnc .ok
; The final rename failed. Try to restore the old file from the
; backup. The failure notice remains visible.
 mov dx,bakfile
 mov di,inifile
 mov ah,56h
 int 21h
 jmp main
.missing:
 cmp ax,2
 jne .remove
 mov dx,tempfile
 mov di,inifile
 mov ah,56h
 int 21h
 jc .remove
.ok:
 mov word [notice],saved
 jmp main
.closefail:
 pop ax
 popf
.remove:
 mov dx,tempfile
 mov ah,41h
 int 21h
 jmp main
