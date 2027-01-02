; The inactive import bank doubles as one level of undo. The largest
; 16384-event song spans two segments. Copy each half separately so
; 16-bit string offsets never wrap in the middle of a record.
canUndo db 0
oldCount dw 0
oldDirty db 0
oldRoute db 0
undoOK db 'Previous events restored. W saves a new MIDI file.',0
noUndo db 'No previous edit or overdub available.',0
snapshot:
 pushad
 push ds
 push es
 mov byte [canUndo],1
 mov al,[unsaved]
 mov [oldDirty],al
 mov al,[native]
 mov [oldRoute],al
 mov cx,[count]
 mov [oldCount],cx
 mov ax,[livebank]
 mov dx,[stagebank]
.half:
 mov bp,cx
 cmp cx,8192
 jbe .copy
 mov cx,8192
.copy:
 sub bp,cx
 shl cx,1
 mov ds,ax
 mov es,dx
 xor si,si
 xor di,di
 rep movsd
 add ax,1000h
 add dx,1000h
 mov cx,bp
 test cx,cx
 jnz .half
 pop es
 pop ds
 popad
 ret

; Undo swaps pointers, then rebuilds the pitch index and channel peaks
; without resetting the user's routing table.
undo:
 cmp byte [waiting],0
 jne main
 cmp byte [canUndo],0
 jne .restore
 cmp byte [extra],0
 jne main
 mov ax,noUndo
 jmp status
.restore:
 call silence
 mov byte [canUndo],0
 mov byte [pending],0
 mov ax,[stagebank]
 xchg ax,[livebank]
 mov [stagebank],ax
 mov ax,[oldCount]
 mov [count],ax
 mov al,[oldDirty]
 mov [unsaved],al
 mov al,[oldRoute]
 mov [native],al
 call editrefresh
 cmp byte [extra],3
 je scundo
 mov byte [scvalid],0
 cmp byte [extra],1
 je edbound
 mov ax,undoOK
 jmp status
