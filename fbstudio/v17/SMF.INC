; SMF 0/1 import. Each track has a cursor, exclusive end, absolute tick
; and private running status. Merge the next lowest tick across tracks.
; All staging is separate from the live take until the last track ends.
TRMAX equ 64
tracks times TRMAX*10 db 0
trstop dw 0
chosen dw 0
ticks dd 0
tempo dd 0
carrytime dd 0
divisor dd 0
stageN dw 0
multiple db 0
firstch db 0
savedSP dw 0
merr db 'Invalid or truncated MIDI file. Current take retained.',0
mformat db 'Use SMF 0 or 1 with PPQN timing and up to 64 tracks.',0
msize db 'File too large. Maximum 65534 bytes. Current take retained.',0
mcount db 'More than 16384 playable events. Current take retained.',0
mnone db 'No supported channel events found in this file.',0
mio db 'DOS could not open or read that file. F5 refreshes the list.',0
mlong db 'MIDI time exceeds the supported range.',0
; Open the selected path for reading. A full 65535-byte read signals
; an oversized file. Keep the previous take until mcommit.
importmid:
 mov [savedSP],sp
 mov dx,bfull
 mov ax,3d00h
 int 21h
 jc mreaderr
 mov bx,ax
 mov ax,cs
 add ax,1000h
 push ds
 mov ds,ax
 xor dx,dx
 mov cx,65535
 mov ah,3fh
 int 21h
 pop ds
 pushf
 push ax
 mov ah,3eh
 int 21h
 pop ax
 popf
 jc mreaderr
 cmp ax,65535
 je mlarge
 cmp ax,22
 jb mbad
 mov [filelen],ax
; FS reads the file. ES stages events independently of the directory.
 mov byte [canUndo],0     ; import reuses the snapshot space
 mov es,[stagebank]
 mov ax,cs
 add ax,1000h
 mov fs,ax
 cmp dword [fs:0],'MThd'
 jne mbad
 cmp word [fs:4],0
 jne mbad
 mov si,[fs:6]
 xchg si,ax
 xchg al,ah
 cmp ax,6
 jb mbad
 add ax,8
 jc mbad
 mov si,ax
 cmp word [fs:8],0100h
 ja munsupported
 cmp byte [fs:8],0
 jne munsupported
 mov ax,[fs:10]
 xchg al,ah
 test ax,ax
 jz mbad
 cmp ax,TRMAX
 ja munsupported
 cmp byte [fs:9],1
 je .multi
 cmp ax,1
 jne mbad
.multi:
 imul ax,10
 add ax,tracks
 mov [trstop],ax
 movzx eax,word [fs:12]
 xchg al,ah
 test ax,ax
 jle munsupported
 imul eax,1000
 mov [divisor],eax
 mov dword [tempo],500000
 xor eax,eax
 mov [ticks],eax
 mov [stamp],eax
 mov [carrytime],eax
 mov [stageN],ax
 mov word [beatstage],0
 mov [multiple],al
 mov bp,tracks
; Each ten-byte descriptor holds cursor, track end, absolute tick,
; saved running status and one spare byte. Read the initial delta
; before merging.
.track:
 mov ax,si
 add ax,8
 jc mbad
 cmp ax,[filelen]
 ja mbad
 cmp dword [fs:si],'MTrk'
 jne mbad
 cmp word [fs:si+4],0
 jne mbad
 mov dx,[fs:si+6]
 xchg dl,dh
 mov si,ax
 add ax,dx
 jc mbad
 cmp ax,[filelen]
 ja mbad
 mov [ds:bp+2],ax
 mov byte [ds:bp+8],0
 call mvlq
 mov [ds:bp+4],eax
 mov [ds:bp],si
 mov si,[ds:bp+2]
 add bp,10
 cmp bp,[trstop]
 jb .track
 xor di,di
; The earliest track wins. Equal times keep track order. A zero cursor
; marks an ended track, so a short track cannot stop longer ones.
.pick:
 mov bp,tracks
 mov eax,-1
 mov word [chosen],0
.scan:
 cmp word [ds:bp],0
 je .skip
 cmp [ds:bp+4],eax
 jae .skip
 mov eax,[ds:bp+4]
 mov [chosen],bp
.skip:
 add bp,10
 cmp bp,[trstop]
 jb .scan
 mov bp,[chosen]
 test bp,bp
 jz mcommit
 mov si,[ds:bp]
 mov ebx,eax
 sub eax,[ticks]
 mov [ticks],ebx
; Convert ticks to milliseconds using microseconds per quarter note
; divided by 1000 times PPQN. Carry the remainder forward to avoid
; rounding drift.
 mul dword [tempo]
 add eax,[carrytime]
 adc edx,0
 cmp edx,[divisor]
 jae mrange
 div dword [divisor]
 mov [carrytime],edx
 add [stamp],eax
 jc mrange
 call mbyte
 test al,80h
 jnz .status
 dec si
 mov al,[ds:bp+8]
 test al,al
 jz mbad
; Running status belongs to this track alone. Preserve program changes.
.status:
 cmp al,0f0h
 jae .system
 mov [ds:bp+8],al
 mov bl,al
 call mdata
 mov bh,al
 mov al,bl
 and al,0f0h
 cmp al,0c0h
 je .one
 cmp al,0d0h
 je .one
 call mdata
 jmp .pack
.one:
 xor al,al
; DI wraps at exactly 8192 records. Move to the second segment
; before writing the next status, without disturbing AL or BX.
.pack:
 mov dl,bl
 and dl,15
 cmp word [stageN],0
 jne .compare
 mov [firstch],dl
.compare:
 cmp dl,[firstch]
 je .same
 mov byte [multiple],1
.same:
 cmp word [stageN],16384
 jae mfull
 cmp word [stageN],8192
 jne .room
 mov dx,[stagebank]
 add dx,1000h
 mov es,dx
.room:
 mov [es:di+6],al
 mov eax,[stamp]
 stosd
 mov ax,bx
 stosw
 add di,2
 inc word [stageN]
 jmp .next
.system:
 mov byte [ds:bp+8],0
 cmp al,0ffh
 je .meta
 cmp al,0f0h
 je .skipblock
 cmp al,0f7h
 jne mbad
.skipblock:
 call mvlq
.advance:
 cmp eax,65535
 ja mbad
 add si,ax
 jc mbad
 cmp si,[ds:bp+2]
 ja mbad
 jmp .next
; A tempo event sets the rate for subsequent tick intervals. Skip
; other metadata by length and require a complete end-of-track marker.
.meta:
 call mbyte
 mov bl,al
 call mvlq
 cmp bl,2fh
 je .end
 cmp bl,51h
 jne .advance
 cmp eax,3
 jne mbad
 xor ebx,ebx
 mov cx,3
.tempo:
 call mbyte
 shl ebx,8
 mov bl,al
 loop .tempo
 test ebx,ebx
 jz mbad
 mov [tempo],ebx
 call beatstore
.next:
 call mvlq
 add [ds:bp+4],eax
 jc mrange
 cmp dword [ds:bp+4],-1
 je mrange
 mov [ds:bp],si
 jmp .pick
.end:
 test eax,eax
 jnz mbad
 cmp si,[ds:bp+2]
 jne mbad
 mov word [ds:bp],0
 jmp .pick
mbyte:
 cmp si,[ds:bp+2]
 jae mbad
 fs lodsb
 ret
mdata:
 call mbyte
 test al,80h
 jnz mbad
 ret
; A MIDI variable-length quantity has one to four seven-bit groups,
; most significant first. Bit 7 tells us whether another group
; follows.
mvlq:
 xor edx,edx
 mov cx,4
.loop:
 call mbyte
 shl edx,7
 mov ah,al
 and ah,127
 or dl,ah

 test al,80h
 jz .done
 loop .loop
 jmp mbad
.done:
 mov eax,edx
 ret
; At this point all tracks ended successfully. Test for the expected
; release pair to avoid appending another pair on every save and
; reload.
mcommit:
 mov dl,1
 ; Remove the paired release trailer only from Studio's own export layout.
 cmp word [stageN],3
 jb .keep
 cmp dword [fs:10],0f4010100h
 jne .keep
 mov si,[filelen]
 sub si,12
 cmp byte [fs:si],100
 jne .keep
 mov al,[fs:si+1]
 mov ah,al
 and ah,0f0h
 cmp ah,0b0h
 jne .keep
 cmp [fs:si+5],al
 jne .keep
 cmp word [fs:si+2],64
 jne .keep
 cmp byte [fs:si+4],0
 jne .keep
 cmp word [fs:si+6],123
 jne .keep
 sub word [stageN],2
 ; A single-channel Studio recording follows the selected Note CH.
 ; Retain native routing for exported multichannel performances.
 cmp byte [multiple],0
 jne .keep
 xor dl,dl
.keep:
 mov ax,[stageN]
 test ax,ax
 jz munsupportedempty
 mov [native],dl
 call beatcommit
 mov [count],ax
 ; Publish only after validating every track, including its end marker.
 mov ax,[stagebank]
 xchg ax,[livebank]
 mov [stagebank],ax
 push ds
 pop es
 mov byte [routeDirty],0
 mov byte [unsaved],0
 mov si,bname
 mov di,bsource
 mov cx,13
 rep movsb
 call breset
 call autoplan
 call rindex
 mov ax,loaded
 cmp byte [native],0
 je .ready
 mov byte [native],2
 mov ax,duoload
.ready:
 jmp status
mbad:
 mov ax,merr
 jmp mfail
mrange:
 mov ax,mlong
 jmp mfail
mfull:
 mov ax,mcount
 jmp mfail
munsupported:
 mov ax,mformat
 jmp mfail
munsupportedempty:
 mov ax,mnone
 jmp mfail
mlarge:
 mov ax,msize
 jmp mfail
mreaderr:
 mov ax,mio
; A read helper may jump here from inside another call. Restore the
; entry stack and both segment registers before displaying the error.
mfail:
 mov sp,[savedSP]
 push ds
 pop es
 mov dx,cs
 add dx,2000h
 mov fs,dx
 jmp berror

