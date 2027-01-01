; Type 0, 500 PPQN at default 120 bpm. One tick per millisecond.
header db 'MThd',0,0,0,6,0,0,0,1,1,244,'MTrk',0,0,0,0
filename db 'TAKE01.MID',0
filelen dw 0
stamp dd 0
; Convert the one-based slot to two decimal digits. The same slot
; supplies the number for TAKE and TONE files.
namefile:
 mov al,[slot]
 inc al
 aam
 add ax,3030h
 xchg al,ah
 mov [filename+4],ax
 ret
; Build the complete track in scratch memory first. Events in RAM use
; absolute milliseconds. MIDI tracks store elapsed ticks from the
; previous event.
save:
 cmp byte [unsaved],0
 jne .start
 cmp word [count],0
 je empty
.start:
 call silence
 mov al,[slot]
 mov [oldslot],al
 mov byte [attempts],99
 call namefile
 push fs
 pop es
 xor di,di
 mov si,header
 mov cx,22
 rep movsb
 mov word [saveidx],0
 cmp word [count],0
 je .trailer
 xor edx,edx
.event:
 ; Reserve the largest delta plus message and all 12 trailer bytes.
 cmp di,65515
 ja .range
 push di
 mov di,[saveidx]
 call getevent
 mov si,di
 pop di
 lodsd
 mov ecx,eax
 sub eax,edx
 mov edx,ecx
 cmp eax,0fffffffh
 ja .range
 xor cx,cx
; Split the interval into seven-bit groups. The stack reverses their
; order so the most significant group goes out first.
.groups:
 mov bl,al
 and bx,127
 push bx
 inc cx
 shr eax,7
 jnz .groups
; Bit 7 promises another group. Clear it on the final byte, including
; when two events have the same timestamp.
.bytes:
 pop ax
 cmp cx,1
 je .last
 or al,80h
.last:
 stosb
 loop .bytes
 lodsb
 stosb
 and al,0f0h
 movsb
 cmp al,0c0h
 je .skip
 cmp al,0d0h
 je .skip
 movsb
 jmp .next
.skip:
 inc si
.next:
 inc word [saveidx]
 mov ax,[saveidx]
 cmp ax,[count]
 jb .event
.trailer:
 ; Release sustain and dangling notes at the end of exported takes.
 mov ah,[channel]
 or ah,0b0h
 mov al,100
 stosw
 mov ax,64
 stosw
 xor al,al
 mov ah,[channel]
 or ah,0b0h
 stosw
 mov ax,123
 stosw
 mov eax,002fff00h
 stosd
 mov ax,di
 sub ax,22
 xchg al,ah
; The high two length bytes are zero at this capacity. The low two are
; big endian and count everything after the 22-byte header.
 mov [es:20],ax
 push ds
 pop es
; Create a new file in the launch directory. A short write can leave a
; partial file, so keep the unsaved flag until a successful close.
.create:
 mov ah,5bh
 xor cx,cx
 mov dx,filename
 int 21h
 jc .exists
 mov bx,ax
 mov cx,di
 xor dx,dx
 push ds
 push fs
 pop ds
 mov ah,40h
 int 21h
 pop ds
 jc .short
 cmp ax,di
 jne .short
 mov ah,3eh
 int 21h
 jc ioerr
 mov byte [canUndo],0
 mov byte [unsaved],0
 mov si,filename
 mov di,savedname
 mov cx,10
 rep movsb
 cmp byte [exitSave],0
 jne exitMore
 mov ax,saved
 jmp status
.short:
 mov ah,3eh
 int 21h
 jmp ioerr
.exists:
 cmp ax,80
 je .occupied
 mov al,[oldslot]
 mov [slot],al
 jmp ioerr
.occupied:
 dec byte [attempts]
 jz .full
 inc byte [slot]
 cmp byte [slot],99
 jb .retry
 mov byte [slot],0
.retry:
 call namefile
 jmp .create
.full:
 mov ax,noslots
 jmp status
.range:
 push ds
 pop es
 mov ax,exportlimit
 jmp status
saveidx dw 0
exportlimit db 'Export exceeds MIDI size or time limit. No file created.',0
ioerr:
 mov ax,diskerr
 jmp status
diskerr db 'File error. Check the slot, disk space and current directory.',0
exists db 'Cannot create file. Choose a free slot. Existing files are protected.',0
loaded db 'Take loaded. M channels / F route / Space play / W save copy.',0
oldslot db 0
attempts db 0
noslots db 'All 99 TAKE slots are in use. No file written.',0
saved db 'Saved as '
savedname db 'TAKE00.MID  /  Standard MIDI format 0',0

