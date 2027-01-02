; Stopped event editor. Event index is a word, time is an unsigned dword.
; Write through eventaddr so shifts can cross the 8192-event boundary.
edsel dw 0
edtop dw 0
edcol dw 0
edpos dw 10,25,33,50,63
edtitle db 'MIDI STUDIO 1.8   /   EVENT EDITOR                              EVENTS',0
edhdr db ' INDEX   TIME ms        CH      TYPE             DATA 1       DATA 2',0
edfoot db 'Esc Back   Arrows Select   +/- Edit   I Insert pair   D Delete   A Audition',0
edhelp db 'U Undo   /   N Score   /   G Graphic roll   /   10 ms step   /   Raw events',0
ednone db 'No events. Press I to insert a middle C.',0
edwarn db 'Full event bank. Save or delete an event first.',0
ednames db 'Note off','Note on ','Key AT  ','Control ','Program ','Chan AT ','Bend    '
edopen:
 cmp byte [waiting],0
 jne main
 call silence
 cmp word [count],0
 jne .ready
 call autoplan
.ready:
 mov byte [extra],1
 cmp byte [scvalid],0
 jne edbound
 mov word [edsel],0
 mov word [edtop],0
 jmp xpaint
edmouse:
 sub dx,4
 cmp dx,16
 ja main
 add dx,[edtop]
 cmp dx,[count]
 jae main
 mov [edsel],dx
 mov bx,8
.next:
 cmp cx,[edpos+bx]
 jae .got
 sub bx,2
 jnz .next
.got:
 mov [edcol],bx
 jmp xpaint
edkey:
 cmp al,9
 je .right
 cmp ah,4dh
 je .right
 cmp ah,4bh
 je .left
 cmp ah,48h
 je .up
 cmp ah,50h
 je .down
 cmp ah,49h
 je .prev
 cmp ah,51h
 je .next
 cmp ah,47h
 je .home
 cmp ah,4fh
 je .end
 or al,32
 cmp al,'g'
 je pfromevent
 cmp al,'n'
 je scfromevent
 cmp al,'u'
 je undo
 cmp al,'e'
 je xleave
 cmp al,'i'
 je edinsert
 cmp word [count],0
 je main
 cmp al,'d'
 je eddelete
 cmp al,'a'
 je edaudition
 mov dx,1
 cmp al,'+'
 je ededit
 cmp al,'='
 je ededit
 dec dx
 dec dx
 cmp al,'-'
 je ededit
 jmp main
.left:
 add word [edcol],6
.right:
 add word [edcol],2
 cmp word [edcol],10
 jb xpaint
 sub word [edcol],10
 jmp xpaint
.up:
 dec word [edsel]
 jmp edbound
.down:
 inc word [edsel]
 jmp edbound
.prev:
 sub word [edsel],17
 jmp edbound
.next:
 add word [edsel],17
 jmp edbound
.home:
 mov word [edsel],0
 jmp edbound
.end:
 mov ax,[count]
 mov [edsel],ax
edbound:
 mov ax,[edsel]
 cmp ax,[count]
 jl .low
 mov ax,[count]
 dec ax
.low:
 test ax,ax
 jns .ok
 xor ax,ax
.ok:
 mov [edsel],ax
 cmp ax,[edtop]
 jb .set
 sub ax,16
 cmp ax,[edtop]
 jle xpaint
.set:
 mov [edtop],ax
 jmp xpaint
edaudition:
 mov di,[edsel]
 call getevent
 mov al,[di+4]
 and al,0e0h
 cmp al,80h
 jne main
 call testoff
 mov bl,[currentEvt+5]
 mov [testkey],bl
 mov bh,90
 mov al,[channel]
 or al,90h
 call emit
 mov eax,[clock]
 mov [testtime],eax
 mov byte [teston],1
 jmp main
ededit:
 mov di,[edsel]
 call getevent
 mov bx,[edcol]
 cmp bx,0
 je .time
 cmp bx,2
 je .ch
 cmp bx,4
 je .type
 cmp bx,8
 jne .data
 mov al,[di+4]
 and al,0e0h
 cmp al,0c0h
 je main
.data:
 shr bx,1
 add [di+bx+2],dl
 and byte [di+bx+2],127
 jmp .save
.ch:
 mov al,[di+4]
 add al,dl
 and al,15
 and byte [di+4],0f0h
 or [di+4],al
 jmp .save
.type:
 shl dl,4
 add [di+4],dl
 mov al,[di+4]
 and al,0f0h
 cmp al,70h
 jne .upper
 add byte [di+4],70h
.upper:
 cmp al,0f0h
 jne .save
 sub byte [di+4],70h
 jmp .save
.time:
 mov eax,[di]
 mov di,[edsel]
 test dl,dl
 js .earlier
 add eax,10
 jc main
 inc di
 cmp di,[count]
 jae .store
 call eventaddr
 cmp eax,[es:di]
 jbe .store
 mov eax,[es:di]
 jmp .store
.earlier:
 sub eax,10
 jnc .check
 xor eax,eax
.check:
 test di,di
 jz .store
 dec di
 call eventaddr
 cmp eax,[es:di]
 jae .store
 mov eax,[es:di]
.store:
 mov [currentEvt],eax
.save:
 call snapshot
 mov di,[edsel]
 call putcurrent
 jmp edchanged
putcurrent:
 call eventaddr
 mov eax,[currentEvt]
 mov [es:di],eax
 mov eax,[currentEvt+4]
 mov [es:di+4],eax
 push ds
 pop es
 ret
eddelete:
 call snapshot
 mov bp,[edsel]
 dec word [count]
.shift:
 cmp bp,[count]
 jae edchanged
 mov di,bp
 inc di
 call getevent
 mov di,bp
 call putcurrent
 inc bp
 jmp .shift
edinsert:
 cmp word [count],16382
 jbe .room
 mov byte [extra],0
 mov ax,edwarn
 jmp status
.room:
 xor eax,eax
 cmp word [count],0
 je .start
 mov di,[edsel]
 call getevent
 mov eax,[di]
 cmp eax,0fffffeffh
 ja main
.start:
 call snapshot
 mov [currentEvt],eax
 mov dword [currentEvt+4],005a3c90h
 mov al,[channel]
 or [currentEvt+4],al
 call edone
 add dword [currentEvt],250
 and byte [currentEvt+4],0efh
 mov byte [currentEvt+6],0
 call edone
edchanged:
 mov byte [scvalid],0
 mov byte [unsaved],1
 mov byte [pending],0
 call editrefresh
 jmp edbound
; Preserve the user's route, while rescanning program changes and peaks.
; draft is only used while C is open. The stopped editors cannot overlap.
editrefresh:
 push ds
 pop es
 mov si,allocation
 mov di,draft
 mov cx,48
 rep movsb
 call autoplan
 mov si,draft
 mov di,allocation
 mov cx,48
 rep movsb
 call reindex
 call rindex
 ret
; Sorted insertion. Existing equal-time events precede new ones.
edone:
 mov bp,[count]
.loop:
 test bp,bp
 jz .write
 mov di,bp
 dec di
 call eventaddr
 mov eax,[es:di]
 cmp eax,[currentEvt]
 jbe .write
 mov edx,[es:di+4]
 mov di,bp
 call eventaddr
 mov [es:di],eax
 mov [es:di+4],edx
 dec bp
 jmp .loop
.write:
 inc word [count]
 mov di,bp
 jmp putcurrent
eddraw:
 mov ax,1f00h
 mov si,edtitle
 call bartext
 mov di,146
 mov ax,[count]
 mov cx,5
 call decimal
 mov ax,1b02h
 mov si,edhdr
 call bartext
 mov ax,0b16h
 mov si,edhelp
 call bartext
 mov ax,3018h
 mov si,edfoot
 call bartext
 cmp word [count],0
 jne .rows
 mov ax,0f04h
 mov si,ednone
 call bartext
 jmp showmouse
.rows:
 mov si,[edtop]
.row:
 cmp si,[count]
 jae showmouse
 mov ax,si
 sub ax,[edtop]
 cmp ax,17
 jae showmouse
 add al,4
 mov ah,07h
 cmp si,[edsel]
 jne .color
 mov ah,4fh
.color:
 call stripe
 mov bp,di
 push bp
 cmp si,[edsel]
 jne .skip
 mov bx,[edcol]
 add di,[edpos+bx]
 add di,[edpos+bx]
 mov ax,3020h
 mov cx,10
 rep stosw
.skip:
 mov di,si
 call getevent
 mov di,bp
 add di,4
 mov ax,si
 inc ax
 mov cx,5
 call decimal
 pop bp
 mov di,bp
 add di,38
 mov eax,[currentEvt]
 mov ebx,10
 mov cx,10
.digits:
 xor edx,edx
 div ebx
 add dl,48
 mov [es:di],dl
 sub di,2
 loop .digits
 mov di,bp
 add di,50
 mov al,[currentEvt+4]
 and ax,15
 inc ax
 mov cx,2
 call decimal
 add di,12
 mov al,[currentEvt+4]
 and ax,0f0h
 sub ax,80h
 shr ax,1
 mov bx,ax
 mov cx,8
.type:
 mov al,[ednames+bx]
 mov [es:di],al
 inc bx
 add di,2
 loop .type
 add di,18
 movzx ax,byte [currentEvt+5]
 mov cx,3
 call decimal
 mov al,[currentEvt+4]
 and al,0e0h
 cmp al,0c0h
 je .next
 add di,20
 movzx ax,byte [currentEvt+6]
 mov cx,3
 call decimal
.next:
 inc si
 jmp .row
