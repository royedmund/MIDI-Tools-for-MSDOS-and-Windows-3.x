; SCORE edits address the source channel and never change another part.
; The existing roll index may point at a retrigger or CC123 instead
; of an explicit release. Never edit that shared boundary as a note.
scendidx dw 0
scon times 8 db 0
scoff times 8 db 0
scnew db 0
scerr db 'No separate release. Check the raw Note On and Note Off events in E.',0
sccrash db 'Overlapping or ambiguous pitch. Use E to inspect the source events.',0
scbadtime db 'Gate must remain positive and the start must be on the timeline.',0
scpair:
 push fs
 call rseg
 mov bx,[edsel]
 shl bx,1
 mov bx,[fs:bx]
 pop fs
 dec bx
 cmp bx,[count]
 jae .bad
 mov [scendidx],bx
 mov di,bx
 call getevent
 mov al,[di+4]
 and al,15
 cmp al,[scpart]
 jne .bad
 mov al,[di+4]
 and al,0f0h
 cmp al,80h
 je .key
 cmp al,90h
 jne .bad
 cmp byte [di+6],0
 jne .bad
.key:
 mov al,[di+5]
 cmp al,[scselkey]
 jne .bad
 clc
 ret
.bad:
 stc
 ret
scup:
 mov dl,1
 jmp scshift
scdown:
 mov dl,-1
scshift:
 call screadpair
 add [scon+5],dl
 js main
 mov al,[scon+5]
 mov [scoff+5],al
 call scsafe
 call snapshot
 mov di,[edsel]
 mov si,scon
 call scwrite
 mov di,[scendidx]
 mov si,scoff
 call scwrite
 jmp scchanged
scshort:
 mov edx,-10
 jmp scgate
sclong:
 mov edx,10
scgate:
 call screadpair
 mov byte [scnew],1
 call scadjustend
 call scsafe
 call snapshot
 mov bp,[scendidx]
 call sccut
 mov si,scoff
 call scinsert
 jmp scchanged
scearly:
 mov edx,-10
 jmp scmove
sclate:
 mov edx,10
scmove:
 call screadpair
 mov byte [scnew],1
 add [scon],edx
 js sctimeerror
 call scadjustend
 call scsafe
 call snapshot
 call scdrop
 mov si,scon
 call scinsert
 mov [edsel],bp
 mov si,scoff
 call scinsert
 jmp scchanged
scadjustend:
 add [scoff],edx
 js .bad
 mov eax,[scoff]
 cmp eax,[scon]
 jbe .bad
 ret
.bad:
 pop ax
sctimeerror:
 mov word [scwarn],scbadtime
 jmp xpaint
screadpair:
 mov byte [scnew],0
 cmp byte [scvalid],0
 je .cancel
 cmp byte [sclane],0
 jne .cancel
 push edx
 mov di,[edsel]
 call getevent
 mov eax,[di]
 mov [scon],eax
 mov eax,[di+4]
 mov [scon+4],eax
 call scpair
 pop edx
 jc .bad
 mov eax,[di]
 mov [scoff],eax
 mov eax,[di+4]
 mov [scoff+4],eax
 jmp scsafe
.cancel:
 pop ax
 jmp main
.bad:
 pop ax
 mov word [scwarn],scerr
 jmp xpaint
; Refuse collisions with notes held at the new start or struck before
; the proposed end. Exclude both records of the pair being moved.
scsafe:
 xor si,si
 xor cx,cx
.next:
 cmp si,[count]
 jae .done
 cmp byte [scnew],2
 je .check
 cmp si,[edsel]
 je .skip
 cmp si,[scendidx]
 je .skip
.check:
 mov di,si
 call getevent
 mov al,[di+5]
 cmp al,[scon+5]
 jne .skip
 mov al,[di+4]
 and al,15
 cmp al,[scpart]
 jne .skip
 mov al,[di+4]
 and al,0f0h
 cmp al,80h
 je .off
 cmp al,90h
 jne .skip
 cmp byte [di+6],0
 je .off
 mov eax,[di]
 cmp eax,[scoff]
 ja .done
 jb .inside
 cmp byte [scnew],0
 jne .bad
 cmp si,[scendidx]
 ja .done
.inside:
 cmp eax,[scon]
 jae .bad
 inc cx
 jmp .skip
.off:
 mov eax,[di]
 cmp eax,[scon]
 ja .done
 jcxz .skip
 dec cx
.skip:
 inc si
 jmp .next
.done:
 test cx,cx
 jnz .bad
 ret
.bad:
 pop ax
 mov word [scwarn],sccrash
 jmp xpaint
scwrite:
 mov eax,[si]
 mov [currentEvt],eax
 mov eax,[si+4]
 mov [currentEvt+4],eax
 jmp putcurrent
scinsert:
 mov eax,[si]
 mov [currentEvt],eax
 mov eax,[si+4]
 mov [currentEvt+4],eax
 jmp edone
scdrop:
 mov bp,[scendidx]
 call sccut
 mov bp,[edsel]
sccut:
 dec word [count]
.next:
 cmp bp,[count]
 jae .done
 mov di,bp
 inc di
 call getevent
 mov di,bp
 call putcurrent
 inc bp
 jmp .next
.done:
 ret
; Insert a new 250 ms pair immediately following the selected gate.
; The collision scan includes the original pair on this path.
scadd:
 cmp word [count],16382
 jbe .ok
 mov word [scwarn],edwarn
 jmp xpaint
.ok:
 call screadpair
 mov eax,[scoff]
 mov [scon],eax
 add eax,250
 jc sctimeerror
 mov [scoff],eax
 mov byte [scnew],2
 call scsafe
 call snapshot
 mov si,scon
 call scinsert
 mov [edsel],bp
 mov si,scoff
 call scinsert
 jmp scchanged
scdelete:
 cmp byte [sclane],0
 jne .single
 call screadpair
 call snapshot
 call scdrop
 jmp scchanged
.single:
 call snapshot
 mov bp,[edsel]
 call sccut
 jmp scchanged
scinc:
 mov dl,1
 jmp scvalue
scdec:
 mov dl,-1
scvalue:
 mov di,[edsel]
 call getevent
 mov bx,6
 cmp byte [sclane],3
 jne .edit
 dec bx
.edit:
 add [di+bx],dl
 js main
 jnz .save
 cmp byte [sclane],0
 je main
.save:
 call snapshot
 mov di,[edsel]
 call putcurrent
scchanged:
 mov byte [unsaved],1
 mov byte [pending],0
 mov ax,[edsel]
 cmp ax,[count]
 jb .index
 mov ax,[count]
 test ax,ax
 jz .set
 dec ax
.set:
 mov [edsel],ax
.index:
 call editrefresh
 jmp scsync

; Preview uses the bench audition channel. Explicit H in FILE CH
; reconstructs the latched bank / program and latest performance CCs.
; Navigation itself sends no program, bank or controller changes.
schint db 'H requires FILE CH. Press Esc then F to choose FILE CH before chasing.',0
scsent db 'FILE preview. Program and CCs remain set. Pedal releases after preview.',0
schold db 0
scout db 0
scctl times 128 db 255
sclatch db 255,255,255
scpreview:
 cmp byte [sclane],0
 jne main
 call testoff
 mov al,[channel]
 mov [scout],al
 jmp scsound
scchase:
 cmp byte [sclane],0
 jne main
 cmp byte [native],1
 je .file
 mov word [scwarn],schint
 jmp xpaint
.file:
 call testoff
 mov al,[scpart]
 mov [scout],al
 mov di,scctl
 mov al,255
 mov cx,131
 rep stosb
 xor si,si
.seek:
 cmp si,[edsel]
 jae .apply
 mov di,si
 call getevent
 inc si
 mov al,[di+4]
 and al,15
 cmp al,[scpart]
 jne .seek
 mov al,[di+4]
 and al,0f0h
 cmp al,0c0h
 je .pc
 cmp al,0b0h
 jne .seek
 movzx bx,byte [di+5]
 mov al,[di+6]
 mov [scctl+bx],al
 cmp bx,121
 jne .seek
 mov byte [scctl+64],0
 mov byte [scctl+1],0
 mov byte [scctl+11],127
 jmp .seek
.pc:
 mov al,[scctl]
 mov [sclatch],al
 mov al,[scctl+32]
 mov [sclatch+1],al
 mov al,[di+5]
 mov [sclatch+2],al
 jmp .seek
.apply:
 mov bl,0
 mov bh,[sclatch]
 call scsendcc
 mov bl,32
 mov bh,[sclatch+1]
 call scsendcc
 mov bl,[sclatch+2]
 cmp bl,255
 je .controls
 mov al,[scout]
 or al,0c0h
 call emit
.controls:
 mov si,scchasecc
.next:
 lodsb
 cmp al,255
 je .play
 movzx bx,al
 mov bh,[scctl+bx]
 call scsendcc
 jmp .next
.play:
 mov word [scwarn],scsent
 mov byte [schold],1
scsound:
 mov di,[edsel]
 call getevent
 mov bx,[di+5]
 mov [testkey],bl
 mov al,[scout]
 or al,90h
 call emit
 mov eax,[clock]
 mov [testtime],eax
 mov byte [teston],2
 jmp xpaint
scchasecc db 0,32,1,5,7,10,11,64,91,93,255
scsendcc:
 cmp bh,255
 je .done
 mov al,[scout]
 or al,0b0h
 jmp emit
.done:
 ret
scquiet:
 cmp byte [teston],2
 jne .done
 mov byte [teston],0
 mov al,[scout]
 or al,80h
 movzx bx,byte [testkey]
 call emit
 cmp byte [schold],0
 je .done
 mov byte [schold],0
 mov bx,64
 call scsendcc
.done:
 ret
