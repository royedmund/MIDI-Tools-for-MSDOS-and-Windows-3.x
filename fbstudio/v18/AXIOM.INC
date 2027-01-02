; Axiom input preferences. Preserve the original single-channel workflow
; until explicitly enabled. Remote controls are never recorded as music.
remote db 0
jam db 0
splitpad db 0
axcmd db 0
axhits times 8 db 0
axkeys db 36,38,42,46,49,45,41,51
axtitle db 'MIDI STUDIO 1.8   /   M-AUDIO AXIOM 25                          MIDI INPUT',0
axinfo db 'CH 10 DRUM PADS    /    LAST VELOCITY',0
axopts dw ax1,ax2,ax3,ax4
axflags dw splitpad,jam,remote,repeatplay
ax1 db 'D    Route incoming CH 10 to SC-55 drums',0
ax2 db 'T    Play along with the song',0
ax3 db 'R    Remote transport via MMC and CC',0
ax4 db 'J    Repeat playback',0
axhint db 'CC 116 Stop   117 Play   118 Loop   119 Record     /    MMC Stop Play Record',0
axfoot db 'A/Esc Back     D Drums     T Jam     R Remote     J Loop     Middle Stop',0

axopen:
 cmp byte [waiting],0
 jne main
 call silence
 call aload
 mov byte [extra],2
 jmp xpaint
axmouse:
 cmp dl,17
 jne .switch
 mov al,'1'
 cmp cl,10
 jb axkey
 inc al
 cmp cl,19
 jb axkey
 inc al
 cmp cl,28
 jb axkey
 mov al,'b'
 cmp cl,37
 jb axkey
 mov al,'+'
 test bl,2
 jz .plus
 mov al,'-'
.plus:
 cmp cl,45
 jb axkey
 cmp cl,58
 jae main
 mov al,13
 jmp axkey
.switch:
 sub dl,3
 cmp dl,6
 ja main
 shr dl,1
 movzx bx,dl
 mov al,[axchars+bx]
 jmp axkey
axchars db 'dtrj'
axkey:
 cmp al,13
 je adevicekey
 or al,32
 cmp al,'a'
 je xleave
 mov bx,3
.find:
 cmp al,[axchars+bx]
 je .hit
 dec bx
 jns .find
 jmp adevicekey
.hit:
 shl bx,1
 mov bx,[axflags+bx]
 push bx
 call silence
 pop bx
 xor byte [bx],1
 jmp xpaint
axdraw:
 mov ax,1f00h
 mov si,axtitle
 call bartext
 xor bx,bx
.opt:
 mov ax,bx
 add al,3
 mov ah,0fh
 mov si,[axopts+bx]
 call bartext
 imul di,bx,160
 add di,3*160+104
 mov si,[axflags+bx]
 cmp byte [si],0
 mov si,lpno
 mov ah,7
 je .label
 mov ah,0ah
 mov si,lpyes
.label:
 call string
 add bx,2
 cmp bx,8
 jb .opt
 mov ax,1b0ch
 mov si,axinfo
 call bartext
 xor si,si
.pad:
 imul di,si,20
 add di,14*160+6
 movzx ax,byte [axkeys+si]
 mov cx,2
 call decimal
 add di,312
 movzx ax,byte [axhits+si]
 mov cx,3
 call decimal
 inc si
 cmp si,8
 jb .pad
 mov ax,0b14h
 mov si,axhint
 call bartext
 call adraw
 mov ax,3018h
 mov si,axfoot
 call bartext
 jmp showmouse

; Only consume six-byte MMC commands. The parser excludes the final F7.
axmmc:
 cmp byte [remote],0
 je .done
 cmp word [used],5
 jne .done
 cmp word [sx],7ff0h
 jne .done
 cmp byte [sx+3],6
 jne .done
 mov al,[sx+4]
 cmp al,3
 jne .map
 mov al,2
.map:
 cmp al,6
 jne .stop
 mov al,4
 jmp .store
.stop:
 cmp al,9
 je .one
 cmp al,7
 je .one
 cmp al,2
 ja .done
 jmp .store
.one:
 mov al,1
.store:
 mov [axcmd],al
.done:
 ret
; Dispatch after parse has returned, so no extra stack frames accumulate.
axdispatch:
 xor al,al
 xchg [axcmd],al
 cmp byte [extra],0
 jne .end
 cmp byte [fshown],0
 jne .end
 cmp byte [viewing],0
 jne .end
 cmp byte [config],0
 jne .end
 cmp byte [roll],0
 jne .end
 cmp byte [mactive],0
 jne .end
 cmp byte [listen],0
 jne .end
 cmp byte [waiting],0
 jne .end
 cmp al,1
 je stop
 cmp byte [mode],0
 jne .end
 cmp al,2
 je play
 cmp al,3
 je loopkey
 cmp byte [unsaved],0
 je record
.end:
 jmp main

; The backing take remains intact while new events accumulate in the upper
; half of stagebank, above the undo snapshot. On stop, merge from the end to avoid moving unread
; records. For equal times the backing event plays first.
over db 0
overN dw 0
ovlabel db 'DUB',0
ovmsg db 'Overdub   /   S finishes and merges. Release keys before stopping.',0
ovlimit db 'Overdub supports up to 4096 combined events. Current take retained.',0
overstart:
 cmp word [count],0
 je empty
 cmp word [count],4096
 jae .limit
 cmp byte [waiting],0
 jne main
 call silence
 call snapshot
 ; With pad splitting, keep drums on 10 during single-channel playback.
 cmp byte [native],0
 jne .go
 cmp byte [splitpad],0
 je .go
 mov byte [native],1
.go:
 mov byte [over],1
 mov word [overN],0
 jmp playgo
.limit:
 mov ax,ovlimit
 jmp status
ovcapture:
 push es
 mov dx,[stagebank]
 add dx,1000h
 mov es,dx
 mov di,[overN]
 shl di,3
 mov edx,[clock]
 sub edx,[origin]
 mov [es:di],edx
 mov [es:di+4],al
 mov [es:di+5],bx
 pop es
 inc word [overN]
 mov byte [unsaved],1
 call axecho
 mov ax,[overN]
 add ax,[count]
 cmp ax,4096
 jb .end
 call silence
 mov word [notice],full
 mov byte [dirty],2
.end:
 ret
axecho:
 cmp byte [dualrun],0
 jne .route
 cmp byte [native],0
 jne emit
 and al,0f0h
 or al,[channel]
 jmp emit
.route:
 movzx si,al
 and si,15
 and al,0f0h
 or al,[outch+si]
 jmp emit
ovmerge:
 mov byte [over],0
 cmp word [overN],0
 je .done
 push fs
 push es
 mov es,[livebank]
 mov dx,[stagebank]
 add dx,1000h
 mov fs,dx
 mov si,[count]
 mov bx,[overN]
 add [count],bx
 mov di,[count]
 shl si,3
 shl bx,3
 shl di,3
.next:
 sub di,8
 test si,si
 jz .new
 mov eax,[es:si-8]
 cmp eax,[fs:bx-8]
 jbe .new
 sub si,8
 mov edx,[es:si+4]
 jmp .write
.new:
 sub bx,8
 mov eax,[fs:bx]
 mov edx,[fs:bx+4]
.write:
 mov [es:di],eax
 mov [es:di+4],edx
 test bx,bx
 jnz .next
 pop es
 pop fs
 mov word [overN],0
 mov byte [scvalid],0
 call editrefresh
.done:
 ret
