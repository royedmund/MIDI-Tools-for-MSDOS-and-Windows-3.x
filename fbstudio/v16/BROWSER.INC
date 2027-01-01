; Non-modal DOS file picker. All paths are absolute, no CHDIR or drive change.
; FS is the second scratch segment while browsing. Upper half holds the list.
; Each directory entry costs a two-byte sorted pointer plus a 20-byte
; record. The lower half is reserved. Imports use separate banks.
BMAX equ 1400
ROWS equ 16
BBASE equ 32768
BSIZE equ 20
bactive db 0
bpath times 100 db 0
bmask db '*.*',0
bdata times 43 db 0
bdta dd 0
bsel dw 0
btop dw 0
bcount dw 0
bmsg dw 0
bdrives db 'Drives   A B C D E F G H I J K L M N O P Q R S T U V W X Y Z',0
btotal db ' / ',0
bname times 13 db 0
bsource times 13 db 0
bfull times 128 db 0
btitle db 'STUDIO      /    LOAD MIDI                                .MID   .SMF',0
bhead db '    NAME                  TYPE                 BYTES             MODIFIED',0
bhelp db 'Arrows move    PgUp/Dn scroll    Home/End    A-Z drive    F5 refresh',0
bkeys db ' Enter  Open     Backspace  Up     PgUp      PgDn      Home      Esc  Back ',0
bempty db 'No MIDI files or folders here. Backspace goes up. A-Z selects a drive.',0
blimit db 'List full. Showing the first 1400 entries only.',0
berr db 'Cannot read this directory. Check the drive or press Backspace.',0
blong db 'Directory path too long for DOS.',0
bdir db '<DIR>',0
bmid db 'MIDI',0
bready db 'Select a folder or MIDI file. Click a selected row to open it.',0
; L checks unsaved work first. Only a successful import replaces the
; take. Reuse the last folder, or ask DOS for the current drive and
; directory on first entry.
load:
 cmp byte [waiting],0
 jne main
 mov al,'l'
 call protect
 call silence
 mov byte [bactive],1
 mov ax,cs
 add ax,2000h
 mov fs,ax
 cmp byte [bpath],0
 jne bscan
 mov ah,19h
 int 21h
 add al,'A'
 mov [bpath],al
 mov word [bpath+1],5c3ah
 mov si,bpath+3
 xor dl,dl
 mov ah,47h
 int 21h
 jc broot
 mov di,bpath
 call bend
 cmp di,bpath+3
 je bscan
 mov word [di],92
 jmp bscan
broot:
 mov byte [bpath+3],0
 jmp bscan
bend:
 cmp byte [di],0
 je .done
 inc di
 jmp bend
.done:
 ret
bcopy:
 lodsb
 stosb
 test al,al
 jnz bcopy
 dec di
 ret
; Give DOS a private disk transfer area (DTA) for FindFirst and
; FindNext. Save the caller's ES:BX pointer for restoration on every
; exit.
bscan:
 mov word [bcount],0
 mov word [bsel],0
 mov word [btop],0
 mov word [bmsg],bready
 mov si,bpath
 mov di,bfull
 call bcopy
 mov si,bmask
 call bcopy
 mov ah,2fh
 int 21h
 mov [bdta],bx
 mov [bdta+2],es
 push ds
 pop es
 mov dx,bdata
 mov ah,1ah
 int 21h
 mov cx,11h
 mov dx,bfull
 mov ah,4eh
 int 21h
 jc .finish
; The DTA stores attributes at byte 21 and the ASCIIZ name at 30. Skip
; the current directory and hide the parent at the drive root.
.entry:
 mov si,bdata+30
 cmp byte [si],'.'
 jne .notdot
 cmp byte [si+1],0
 je .next
 cmp byte [bpath+3],0
 je .next
.notdot:
 test byte [bdata+21],16
 jnz .add
 mov di,si
 call bend
 sub di,si
 cmp di,5
 jb .next
 mov bx,si
 mov eax,[bx+di-4]
 and eax,0dfdfdfffh
 cmp eax,'.MID'
 je .add
 cmp eax,'.SMF'
 jne .next
; The first record byte sorts directories before files. Store the
; 13-byte name, 32-bit size and packed DOS date beside it.
.add:
 cmp word [bcount],BMAX
 jae .limit
 mov ax,fs
 mov es,ax
 imul di,[bcount],word BSIZE
 add di,BBASE+BMAX*2
 mov bp,di
 mov al,[bdata+21]
 and al,16
 xor al,16
 stosb
 mov cx,13
 rep movsb
 mov eax,[bdata+26]
 stosd
 mov ax,[bdata+24]
 stosw
 push ds
 pop es
 ; Insertion sort offsets, directories before files.
 mov bx,[bcount]
 shl bx,1
 add bx,BBASE
.sort:
 cmp bx,BBASE
 je .place
 mov si,[fs:bx-2]
 mov di,bp
.cmp:
 mov al,[fs:si]
 cmp al,[fs:di]
 jb .place
 ja .shift
 test al,al
 jz .place
 inc si
 inc di
 jmp .cmp
.shift:
 mov ax,[fs:bx-2]
 mov [fs:bx],ax
 sub bx,2
 jmp .sort
.place:
 mov [fs:bx],bp
 inc word [bcount]
.next:
 mov ah,4fh
 int 21h
 jnc .entry
.finish:
 cmp ax,18
 je .ok
 cmp ax,2
 je .ok
 mov word [bmsg],berr
 jmp .restore
.limit:
 mov word [bmsg],blimit
 jmp .restore
.ok:
 cmp word [bcount],0
 jne .restore
 mov word [bmsg],bempty
; Release the private DTA even on an empty directory or error. Select
; the current TAKE filename if the folder contains it.
.restore:
 push ds
 lds dx,[bdta]
 mov ah,1ah
 int 21h
 pop ds
 call namefile
 xor bx,bx
.match:
 cmp bx,[bcount]
 jae bpaint
 call bptr
 cmp byte [fs:si],0
 je .skip
 inc si
 mov di,filename
 mov cx,11
 fs repe cmpsb
 je bselect
.skip:
 inc bx
 jmp .match
bptr:
 mov si,bx
 shl si,1
 mov si,[fs:si+BBASE]
 ret
bparent:
 mov di,bpath
 call bend
 cmp di,bpath+3
 jbe main
 dec di
.find:
 dec di
 cmp byte [di],92
 jne .find
 mov byte [di+1],0
 jmp bscan
; Copy the selected name out of the list before switching segments. A
; directory extends bpath. A file goes into bfull for read-only open.
benter:
 mov bx,[bsel]
 cmp bx,[bcount]
 jae main
 call bptr
 mov dl,[fs:si]
 inc si
 mov di,bname
 mov cx,13
 fs rep movsb
 cmp word [bname],'..'
 je bparent
 test dl,dl
 jnz .file
 mov di,bpath
 call bend
 mov si,bname
 call bcopy
 cmp di,bpath+65
 ja .long
 mov word [di],92
 jmp bscan
.long:
 mov di,bpath
 call bend
.back:
 dec di
 cmp byte [di],92
 jne .back
 mov byte [di+1],0
 mov ax,blong
 jmp berror
.file:
 mov si,bpath
 mov di,bfull
 call bcopy
 mov si,bname
 call bcopy
 jmp importmid
berror:
 mov [bmsg],ax
 jmp bpaint
bexit:
 call breset
 jmp repaint
; Return FS to the normal scratch segment. Drop any partial message
; and bytes that accumulated while live playing was suspended.
breset:
 mov byte [bactive],0
 mov ax,cs
 add ax,1000h
 mov fs,ax
 mov byte [running],0
 mov byte [half],0
 mov al,[head]
 mov [rear],al
 ret
bkey:
 cmp al,3
 je askExit
 cmp al,27
 je bexit
 cmp al,13
 je benter
 cmp al,8
 je bparent
 cmp al,92
 je broot
 cmp ah,3fh
 je bscan
 mov bx,[bsel]
 cmp ah,48h
 je bup
 cmp ah,50h
 je bdown
 cmp ah,49h
 je bpgup
 cmp ah,51h
 je bpgdn
 cmp ah,47h
 je bfirst
 cmp ah,4fh
 je blast
 and al,0dfh
 cmp al,'A'
 jb main
 cmp al,'Z'
 ja main
 mov [bpath],al
 jmp broot
bup:
 dec bx
 jmp bselect
bdown:
 inc bx
 jmp bselect
bpgup:
 sub bx,ROWS
 jmp bselect
bpgdn:
 add bx,ROWS
 jmp bselect
blast:
 mov bx,[bcount]
 dec bx
 jmp bselect
bfirst:
 xor bx,bx
; Clamp the selection to the available entries, then move the viewport
; only if the highlight would leave its 16 rows.
bselect:
 cmp word [bcount],0
 je main
 test bx,bx
 js bfirst
 cmp bx,[bcount]
 jae blast
 cmp word [bmsg],blimit
 je .retain
 mov word [bmsg],bready
.retain:
 mov [bsel],bx
 cmp bx,[btop]
 jb .set
 sub bx,ROWS-1
 js bpaint
 cmp bx,[btop]
 jbe bpaint
.set:
 mov [btop],bx
 jmp bpaint
; Right click goes to the parent. Middle click cancels. A first left
; click selects a row and a second click opens the same entry.
bmouse:
 test bl,2
 jnz bparent
 test bl,4
 jnz bexit
 shr dx,3
 shr cx,3
 mov bx,[bsel]
 cmp dl,2
 jne .rows
 sub cx,11
 cmp cx,51
 ja main
 shr cx,1
 add cl,'A'
 mov [bpath],cl
 jmp broot
.rows:
 cmp dl,24
 je .buttons
 sub dl,4
 cmp dl,ROWS
 jae main
 movzx bx,dl
 add bx,[btop]
 cmp bx,[bcount]
 jae main
 cmp bx,[bsel]
 je benter
 jmp bselect
.buttons:
 cmp cl,17
 jb benter
 cmp cl,36
 jb bparent
 cmp cl,46
 jb bpgup
 cmp cl,56
 jb bpgdn
 cmp cl,66
 jb bfirst
 jmp bexit
; Draw directly into B800h text memory. A row occupies 160 bytes. The
; date word holds year since 1980, month and day in 7, 4 and 5 bits.
bpaint:
 call hide
 xor di,di
 mov ax,0720h
 mov cx,2000
 rep stosw
 mov si,btitle
 xor di,di
 call bbar
 mov di,164
 mov si,bpath
 mov ah,0bh
 call string
 mov di,324
 mov si,bdrives
 mov ah,7
 call string
 movzx eax,byte [bpath]
 sub ax,'A'
 shl ax,2
 mov di,ax
 mov byte [es:di+343],30h
 mov di,2*160+134
 movzx eax,word [bsel]
 cmp word [bcount],0
 je .total
 inc ax
.total:
 mov cx,4
 call bnumber
 mov si,btotal
 mov ah,0bh
 call string
 movzx eax,word [bcount]
 mov cx,4
 call bnumber
 mov di,480
 mov si,bhead
 call bbar
 mov di,21*160+4
 mov si,[bmsg]
 mov ah,0eh
 call string
 mov di,22*160+4
 mov si,bhelp
 mov ah,7
 call string
 mov di,24*160
 mov si,bkeys
 call bbar
 mov di,4*160
 mov bx,[btop]
.row:
 cmp bx,[bcount]
 jae .done
 cmp di,20*160
 jae .done
 push bx
 push di
 mov ax,0720h
 cmp bx,[bsel]
 jne .color
 mov ah,30h
.color:
 push di
 mov cx,80
 rep stosw
 pop di
 call bptr
 mov bp,di
 add di,12
 mov dl,[fs:si]
 test dl,dl
 jnz .filecolor
 cmp bx,[bsel]
 je .filecolor
 mov ah,0bh
.filecolor:
 inc si
.name:
 fs lodsb
 test al,al
 jz .type
 stosw
 jmp .name
.type:
 lea di,[bp+56]
 mov si,bdir
 test dl,dl
 jz .dir
 mov si,bmid
 call string
 call bptr
 mov eax,[fs:si+14]
 lea di,[bp+88]
 mov cx,10
 call bnumber
 jmp .date
.dir:
 call string
.date:
 call bptr
 movzx eax,word [fs:si+18]
 test ax,ax
 jz .next
 lea di,[bp+134]
 push ax
 shr ax,9
 add ax,1980
 mov cx,4
 call bnumber
 mov byte [es:di],'-'
 add di,2
 pop ax
 push ax
 shr ax,5
 and ax,15
 mov cx,2
 call bnumber
 mov byte [es:di],'-'
 add di,2
 pop ax
 and ax,31
 mov cx,2
 call bnumber
.next:
 pop di
 pop bx
 inc bx
 add di,160
 jmp .row
.done:
 call showmouse
 jmp main
bbar:
 push di
 mov ax,1f20h
 mov cx,80
 rep stosw
 pop di
 add di,4
 jmp string
bnumber:
 push bx
 push bp
 mov bp,cx
 mov ebx,10
.digit:
 xor edx,edx
 div ebx
 push dx
 loop .digit
 mov cx,bp
.output:
 pop ax
 test ax,ax
 jnz .significant
 cmp bp,10
 jne .print
 cmp cx,1
 je .print
 mov al,-16
 jmp .print
.significant:
 xor bp,bp
.print:
 add al,48
 mov [es:di],al
 add di,2
 loop .output
 pop bp
 pop bx
 ret

