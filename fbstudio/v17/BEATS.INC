; Import stages tempo segments in the unused roll screen. Commit only
; after a complete parse. FS at CS+2000h contains the note index below
; 32768, folder entries through 63567 and the display map from 64000.
; Each record holds ms, 1/48-quarter position and us/quarter.
beatstage dw 0
beatbytes dw 0
beatbad db 0
beatstore:
 pushad
 mov bx,[beatstage]
 cmp bx,1440
 jae .full
 mov eax,[tempo]
 mov [rbuffer+bx+8],eax
 mov eax,[stamp]
 mov [rbuffer+bx],eax
 mov eax,[ticks]
 mov ecx,48000
 mul ecx
 cmp edx,[divisor]
 jae .full
 div dword [divisor]
 mov [rbuffer+bx+4],eax
 add word [beatstage],12
 popad
 ret
.full:
 mov word [beatstage],-1
 popad
 ret
beatreset:
 mov byte [scvalid],0
 mov word [edsel],0
 mov word [beatbytes],0
 mov byte [beatbad],0
 ret
beatcommit:
 call beatreset
 pushad
 push es
 mov cx,[beatstage]
 cmp cx,-1
 jne .copy
 mov byte [beatbad],1
 jmp .done
.copy:
 mov [beatbytes],cx
 mov ax,cs
 add ax,2000h
 mov es,ax
 mov di,64000
 mov si,rbuffer
 rep movsb
.done:
 pop es
 popad
 ret
; EAX milliseconds to absolute 1/48-quarter display units. The map
; affects drawing only. Long/unsupported maps use the 120 BPM grid.
beatpos:
 push ebx
 push ecx
 push edx
 mov bx,[beatbytes]
.scan:
 test bx,bx
 jz .default
 cmp eax,[fs:bx+63988]
 jae .match
 sub bx,12
 jmp .scan
.match:
 sub eax,[fs:bx+63988]
 mov ecx,[fs:bx+63996]
 jmp .scale
.default:
 mov ecx,500000
.scale:
 mov edx,48000
 mul edx
 cmp edx,ecx
 jae .sat
 div ecx
 test bx,bx
 jz .snap
 add eax,[fs:bx+63992]
 jc .sat
.snap:
 movzx ecx,byte [scgrid]
 test ecx,ecx
 jz .out
 mov edx,ecx
 shr edx,1
 add eax,edx
 jc .sat
 xor edx,edx
 div ecx
 imul eax,ecx
 jmp .out
.sat:
 mov eax,-1
.out:
 pop edx
 pop ecx
 pop ebx
 ret
