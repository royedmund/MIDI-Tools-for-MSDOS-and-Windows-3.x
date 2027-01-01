bits 16
org 100h
; A COM file starts at offset 100h. DOS leaves a pointer to the
; environment at PSP offset 2Ch. Find BLASTER there before touching
; any I/O ports.
start:
 cld
 mov es,[2ch]
 xor di,di
.next:
 cmp byte [es:di],0
 je badenv
 mov si,envname
 mov cx,8
 push di
 repe cmpsb
 pop di
 je .found
 xor al,al
 mov cx,0ffffh
 repne scasb
 jmp .next
.found:
 add di,8
; Read the A field as a hexadecimal base address. For A240 the reset,
; data, write and status ports are 246h, 24Ah, 24Ch and 24Eh.
.scan:
 mov al,[es:di]
 inc di
 test al,al
 jz badenv
 and al,0dfh
 cmp al,'A'
 jne .scan
 cmp byte [es:di],'2'
 jne badenv
 cmp byte [es:di+2],'0'
 jne badenv
 mov al,[es:di+1]
 sub al,'0'
 cmp al,1
 jb badenv
 cmp al,8
 ja badenv
 mov ah,2
 shl al,4
 mov [base],ax
 push ds
 pop es
 call reset
 jc fail
; Ask for the DSP version. Read both reply bytes so the minor version
; cannot be mistaken for the first MIDI byte.
 mov al,0e1h
 call send
 call readwait
 jc fail
 mov [ver],al
 call readwait
 jc fail
 cmp byte [ver],2
 jb fail
; Command 34h selects polled MIDI UART mode. Until reset, subsequent
; writes are MIDI bytes for the external instrument.
 mov al,34h
 call send
 jmp ready
badenv:
 mov dx,envmsg
 jmp error
fail:
 mov dx,err
error:
 mov ah,9
 int 21h
 mov ax,4c01h
 int 21h

; DSP reset, minimum pulse using port reads, bounded status waits
reset:
 mov dx,[base]
 add dx,6
 mov al,1
 out dx,al
 mov cx,64
.r:
 in al,dx
 loop .r
 xor al,al
 out dx,al
 call readwait
 jc .bad
 cmp al,0aah
 jne .bad
 clc
 ret
.bad:
 stc
 ret
; Wait for bit 7 of the read status port to become set. On success AL
; holds a byte and carry is clear. Carry set reports a timeout.
readwait:
 mov dx,[base]
 add dx,14
 xor cx,cx
.r:
 in al,dx
 test al,80h
 jnz .ok
 loop .r
 stc
 ret
.ok:
 sub dx,4
 in al,dx
 clc
 ret
; AL is one outgoing byte. Bit 7 at base + 0Ch means busy, the
; opposite sense to the receive flag. Preserve the caller's loop
; count.
send:
%ifdef STUDIO_RX
 cmp byte [online],0
 je .skiprx
 pusha
 pushf
 cli
 call receive
 jc .emptyrx
 call enqueue
.emptyrx:
 popf
 popa
.skiprx:
%endif
 push ax
 push cx
 mov dx,[base]
 add dx,12
%ifdef STUDIO_RX
 ; With PIT running, use elapsed milliseconds independent of CPU speed.
 cmp byte [online],0
 je .boot
 mov cx,[clock]
.poll:
 in al,dx
 test al,80h
 jz .ok
 mov ax,[clock]
 sub ax,cx
 cmp ax,250
 jb .poll
 jmp fault
.boot:
%endif
 xor cx,cx
.busy:
 in al,dx
 test al,80h
 jz .ok
 loop .busy
 jmp fault
.ok:
 pop cx
 pop ax
 out dx,al
 ret
; CX is the requested delay in BIOS ticks (about 55 ms each). This
; routine uses SI for the start time. Save SI around calls inside a
; packet loop.
waitticks:
 push bp
 mov bp,cx
 xor ah,ah
 int 1ah
 mov si,dx
.w:
 xor ah,ah
 int 1ah
 sub dx,si
 cmp dx,bp
 jb .w
 pop bp
 ret
; AL status BL data1 BH data2
msg:
 call send
 mov al,bl
 call send
 mov al,bh
 jmp send
envname db 'BLASTER='
envmsg db 'Set BLASTER to your actual card settings (A220 or A240 etc).',13,10,'$'
err db 'SB DSP 2.x or newer not responding. Check BLASTER and close MIDI software.',13,10,'$'
base dw 0
ver db 0
; Carry clear if byte available
; Either the timer or the foreground can reach this code. Save the
; interrupt state while checking readiness and taking a byte from the
; same DSP.
receive:
 pushf
 cli
 mov dx,[base]
 add dx,14
 in al,dx
 test al,80h
 jz .empty
 sub dx,4
 in al,dx
 popf
 clc
 ret
.empty:
 popf
 stc
 ret

