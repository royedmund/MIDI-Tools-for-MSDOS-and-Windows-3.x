; Independent read-only inspector. Never write the editor's voice or part.
viewing db 0
vpage db 0
vpart db 0
vstate db 0
cstate db 0
vdata times 64 db 0
cdata times 160 db 0
vreq db 0f0h,43h,75h,0,28h,0,0,0f7h
; V copies the editor part once. Browsing another instrument
; subsequently changes only vpart and never changes the recording
; destination.
openview:
 cmp byte [waiting],0
 jne main
 mov byte [viewing],1
 mov byte [vpage],0
 mov al,[part]
 mov [vpart],al
; Start with the instrument voice, then request the current
; configuration. Each status is 0 pending, 1 reading, 2 validated or 3
; unavailable.
vread:
 mov byte [vstate],1
 mov byte [cstate],0
 mov al,[system]
 mov [vreq+3],al
 mov al,[vpart]
 add al,28h
 mov [vreq+4],al
 mov byte [vreq+5],0
 mov byte [waiting],2
 call vrequest
 jmp vrepaint
vconfig:
 mov word [vreq+4],0120h
 mov byte [waiting],3
 mov byte [cstate],1
vrequest:
 mov word [used],0
 mov byte [dirty],2
 mov eax,[clock]
 mov [asked],eax
 mov si,vreq
 mov cx,8
.send:
 lodsb
 call send
 loop .send
 ret
; A silent voice request must not prevent the independent
; configuration query. Keep unavailable data hidden behind
; placeholders.
vtimeout:
 cmp byte [waiting],2
 jne .cfg
 mov byte [vstate],3
 jmp vconfig
.cfg:
 mov byte [cstate],3
 jmp vfinish
; Match the manufacturer, device, requested part or configuration and
; packet length before using the data. F7 is handled by the parser.
vdump:
 mov eax,[vreq]
 cmp eax,[sx]
 jne .bad
 cmp byte [waiting],3
 je .cfg
 cmp word [used],138
 jne .bad
 mov al,[vpart]
 add al,8
 cmp [sx+4],al
 jne .bad
 cmp dword [sx+5],10000h
 jne .bad
 mov cx,128
 mov dl,15
 jmp .sum
.cfg:
 cmp word [used],170
 jne .bad
 cmp dword [sx+4],01000100h
 jne .bad
 cmp byte [sx+8],20h
 jne .bad
 mov cx,160
 mov dl,127
; Configuration bytes use seven bits each. Voice bytes are split into
; two four-bit halves. In both cases the sum plus checksum must be
; zero modulo 128.
.sum:
 mov si,sx+9
 xor ah,ah
.loop:
 lodsb
 cmp al,dl
 ja .bad
 add ah,al
 loop .loop
 add ah,[si]
 test ah,127
 jnz .bad
 mov si,sx+9
 cmp byte [waiting],3
 je .copy
 mov di,vdata
 mov cx,64
.unpack:
 lodsw
 shl ah,4
 or al,ah
 stosb
 loop .unpack
 mov byte [vstate],2
 jmp vconfig
.bad:
 ret
.copy:
 mov di,cdata
 mov cx,160
 rep movsb
 mov byte [cstate],2
vfinish:
 mov byte [waiting],0
 mov word [used],0
 mov byte [dirty],2
 ret
; Cancel any outstanding read and redraw from the original editor
; state. The independently received data stays in the viewer buffers.
vclose:
 mov byte [viewing],0
 mov byte [waiting],0
 mov word [used],0
 jmp repaint
vkey:
 cmp al,3
 je askExit
 cmp al,27
 je vclose
 cmp al,9
 je vnext
 cmp ah,4dh
 je vnext
 cmp ah,4bh
 je vprev
 cmp al,'1'
 jb .cmd
 cmp al,'4'
 ja .cmd
 sub al,'1'
 mov [vpage],al
 jmp vrepaint
.cmd:
 mov dl,al
 or al,32
 cmp al,'v'
 je vclose
 cmp byte [vpage],3
 je gakey
 cmp al,'p'
 je vpanic
 cmp al,'s'
 je vpanic
 cmp byte [waiting],0
 jne main
 cmp al,'g'
 je vread
 cmp al,'-'
 je .lower
 cmp al,'+'
 je .higher
 cmp al,'='
 jne main
.higher:
 inc byte [vpart]
 jmp .wrap
.lower:
 dec byte [vpart]
.wrap:
 and byte [vpart],7
 jmp vread
vpanic:
 mov byte [viewing],0
 jmp stop
vprev:
 add byte [vpage],2
vnext:
 inc byte [vpage]
 cmp byte [vpage],4
 jb vrepaint
 sub byte [vpage],4
vrepaint:
 call vdraw
 jmp main
vmouse:
 test bl,4
 jnz vpanic
 test bl,2
 jnz vclose
 shr cx,3
 shr dx,3
 cmp byte [vpage],3
 je gamouse
 mov si,vlinks
.loop:
 cmp byte [si],255
 je main
 cmp dl,[si]
 jne .next
 cmp cl,[si+1]
 jb .next
 cmp cl,[si+2]
 jae .next
 movzx ax,byte [si+3]
 jmp vkey
.next:
 add si,4
 jmp .loop
vlinks db 2,44,54,'4',2,2,12,'1',2,14,28,'2',2,30,44,'3'
 db 24,2,14,'g',24,16,30,'-',24,32,46,'+',24,48,59,9,24,61,77,'v',255
vrefresh:
 cmp byte [dirty],2
 je vdraw
 mov byte [dirty],0
 ret
; VIEW.PY builds a static page and a map of values for each tab. The
; map selects a source byte, mask, shift and display format.
vdraw:
 call hide
 mov byte [dirty],0
 cmp byte [vpage],3
 je gadraw
 movzx bx,byte [vpage]
 shl bx,1
 mov si,[pages+bx]
 xor di,di
 call unpack
 mov si,[maps+bx]
 mov di,2*160+120
 movzx ax,byte [system]
 inc ax
 mov cx,2
 call decimal
 mov di,2*160+146
 movzx ax,byte [vpart]
 inc ax
 mov cx,2
 call decimal
 push si
 mov di,22*160+18
 movzx bx,byte [vstate]
 call vlabel
 mov di,22*160+84
 movzx bx,byte [cstate]
 call vlabel
 pop si
 mov word [src],vdata
 mov al,[vstate]
 cmp byte [vpage],2
 jne .valid
 mov word [src],cdata
 mov al,[cstate]
.valid:
 cmp al,2
 jne .end
.loop:
 lodsw
 test ax,ax
 jz .end
 mov di,ax
 movzx bx,byte [si]
 add bx,[src]
 mov al,[bx]
 mov cl,[si+2]
 shr al,cl
 and al,[si+1]
 mov dl,[si+3]
 add si,4
 call vformat
 jmp .loop
.end:
 jmp showmouse
src dw 0
vlabel:
 shl bx,1
 mov si,[labelsV+bx]
 mov ah,1eh
 cmp bx,4
 jne .print
 mov ah,1bh
.print:
 jmp string
labelsV dw queued,reading,valid,absent
queued db 'Pending',0
reading db 'Reading...',0
valid db 'Received',0
absent db 'No valid reply',0
pages dw page0,page1,page2
maps dw map0,map1,map2
; DL selects the format defined in VIEW.PY. Handle signed
; transposition and the two separate key-scaling bits before falling
; back to decimal.
vformat:
 cmp dl,1
 je .one
 cmp dl,2
 je .signed
 cmp dl,3
 je hexbyte
 cmp dl,4
 je .type
 cmp dl,5
 je .oct
 cmp dl,6
 je .char
 cmp dl,7
 jae .enum
.num:
 movzx ax,al
 mov cx,3
 jmp decimal
.one:
 inc al
 jmp .num
.type:
 mov ah,[bx+2]
 shr ah,6
 and ah,2
 or al,ah
 jmp .num
.oct:
 sub al,2
.signed:
 mov byte [es:di],'+'
 test al,al
 jns .pos
 mov byte [es:di],'-'
 neg al
.pos:
 add di,2
 jmp .num
.char:
 cmp al,32
 jb .dot
 cmp al,126
 jbe .put
.dot:
 mov al,'.'
.put:
 mov [es:di],al
 ret
.enum:
 mov bx,flagsV
 cmp dl,7
 je .bool
 mov bx,modesV
 cmp dl,8
 je .bool
 mov bx,sources
 cmp dl,9
 je .lookup
 mov bx,keysV
 jmp .lookup
.bool:
 and al,1
.lookup:
 cmp al,4
 ja .num
 movzx ax,al
 shl ax,2
 add bx,ax
 mov cx,4
.loop:
 mov al,[bx]
 test al,al
 jz .done
 mov [es:di],al
 add di,2
 inc bx
 loop .loop
.done:
 ret
flagsV db 'Off',0,'On ',0
modesV db 'PolyMono'
sources db 'NoneAtchMod BrthFoot'
keysV db 'All EvenOdd 003 004 '
%include "MAPS.INC"

