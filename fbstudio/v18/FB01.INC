; Local parameter image. Do not transmit initial values at startup.
voice db 'LOCAL  ',0,45,128,0,78h,0c7h,0,0,0
%rep 4
 db 32,0,0,1,31,8,0,6
%endrep
 times 16 db 0
; System and part address Yamaha SysEx. Channel routes played notes.
; Store all four selectors from zero and display them from one.
system db 0
part db 0
channel db 15
slot db 0
request db 0f0h,43h,75h,0,28h,0,0,0f7h
change db 0f0h,43h,75h,0,18h,0,0,0,0f7h
sx times 171 db 0
used dw 0
waiting db 0
asked dd 0
; G requests one instrument. The status line changes first so a fast
; reply can be received without another full redraw.
getvoice:
 call silence
 mov al,[system]
 mov [request+3],al
 mov al,[part]
 add al,28h
 mov [request+4],al
 mov word [used],0
 mov byte [waiting],1
 mov word [notice],asking
 call draw
 mov eax,[clock]
 mov [asked],eax
 mov si,request
 mov cx,8
.tx:
 lodsb
 call send
 loop .tx
 jmp main
; BX byte offset into the current voice
; The FB-01 accepts a whole parameter byte at offset plus 40h. Send
; the low and high four-bit halves in that order. Read with G before
; editing shared bits.
edit:
 mov al,[system]
 mov [change+3],al
 mov al,[part]
 add al,18h
 mov [change+4],al
 mov al,bl
 add al,40h
 mov [change+5],al
 mov al,[voice+bx]
 mov ah,al
 and al,15
 shr ah,4
 mov [change+6],ax
 mov si,change
 mov cx,9
.tx:
 lodsb
 call send
 loop .tx
 ; Keep the last edited image independently of playback and G.
 mov byte [toneDirty],1
 mov si,voice
 mov di,pendingTone
 mov cx,64
 rep movsb
 mov al,[synced]
 mov [toneValid],al
 mov ax,[system]
 mov [toneTarget],ax
 mov ax,edited
 jmp status
; Only accept a requested single voice with valid header, size and checksum.
dump:
 cmp byte [viewing],0
 jne vdump
 cmp byte [waiting],1
 jne .end
 cmp word [used],138
 jne .end
 mov eax,[request]
 cmp [sx],eax
 jne .end
 mov al,[part]
 add al,8
 cmp [sx+4],al
 jne .end
 cmp dword [sx+5],00010000h
 jne .end
 mov si,sx+9
 mov cx,128
 xor ah,ah
; The final F7 was consumed by the parser. The remaining 138 bytes
; contain a header, 128 nibbles and a checksum. Reject invalid nibbles
; before changing the voice.
.sum:
 lodsb
 cmp al,15
 ja .end
 add ah,al
 loop .sum
 add ah,[si]
 test ah,127
 jnz .end
 mov si,sx+9
 mov di,voice
 mov cx,64
; Combine each pair into one byte. This loop runs only after the full
; response has passed the seven-bit checksum test.
.unpack:
 lodsw
 shl ah,4
 or al,ah
 stosb
 loop .unpack
 mov byte [waiting],0
 mov byte [synced],1
 mov byte [stale],0
 mov word [notice],received
 mov byte [dirty],2
.end:
 ret
asking db 'Listening for one voice ... connect FB-01 OUT to SB IN.',0
received db 'Voice received. Adjust a field to send it to the edit buffer.',0
edited db 'Parameter sent. Shared bits come from the displayed voice.',0
timeout db 'No valid voice. Check return cable, system channel and SysEx.',0
; Export a complete, received voice only. Never send a store command.
synced db 0
patchname db 'TONE01.SYX',0
patchok db 'Voice saved to TONE##.SYX in the selected slot.',0
needread db 'Read the current voice with G before exporting a patch.',0
; X uses the last valid editor image. Encode exactly 64 bytes and use
; DOS create-new so an existing patch cannot be overwritten.
pendingTone times 64 db 0
toneTarget dw 0
toneValid db 0
export:
 cmp byte [exitSave],0
 jne .pending
 cmp byte [synced],1
 jne .no
 cmp byte [waiting],0
 jne .no
 call silence
.pending:
 call namefile
 mov ax,[filename+4]
 mov [patchname+4],ax
 mov dword [patchname+7],'SYX'
 cmp byte [exitSave],0
 je .current
 cmp byte [toneValid],0
 jne .current
 ; Local edits have no confirmed Yamaha dump. Preserve raw bytes only.
 mov dword [patchname+7],'RAW'
 mov si,pendingTone
 mov di,sx
 mov cx,64
 rep movsb
 mov bp,64
 jmp .write
.current:
 mov eax,[request]
 mov [sx],eax
 mov al,[part]
 add al,8
 mov [sx+4],al
 mov dword [sx+5],10000h
 mov si,voice
 cmp byte [exitSave],0
 je .encode
 mov si,pendingTone
 mov ax,[toneTarget]
 mov [sx+3],al
 add ah,8
 mov [sx+4],ah
.encode:
 mov di,sx+9
 mov cx,64
 xor bl,bl
; Subtract each nibble from zero. The low seven bits of the result
; cancel the packet sum at the receiver.
.pack:
 lodsb
 mov ah,al
 shr ah,4
 and al,15
 sub bl,al
 sub bl,ah
 stosw
 loop .pack
 and bl,127
 mov al,bl
 mov ah,0f7h
 stosw
 mov bp,139
.write:
 mov dx,patchname
 xor cx,cx
 mov ah,5bh
 int 21h
 jc save.exists
 mov bx,ax
 mov dx,sx
 mov cx,bp
 mov ah,40h
 int 21h
 jc save.short
 cmp ax,bp
 jne save.short
 mov ah,3eh
 int 21h
 jc ioerr
 cmp byte [exitSave],0
 jne .clear
 mov si,voice
 mov di,pendingTone
 mov cx,64
 repe cmpsb
 jne .manual
.clear:
 mov byte [toneDirty],0
.manual:
 cmp byte [exitSave],0
 jne exitMore
 mov ax,patchok
 jmp status
.no:
 mov ax,needread
 jmp status

stale db 0
readagain db 'Routing changed the voice. Press G to read it before editing.',0

