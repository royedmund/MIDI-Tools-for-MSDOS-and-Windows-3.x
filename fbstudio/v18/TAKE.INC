; Running status decoder. Real-time bytes can occur anywhere.
; AL holds the next raw byte. A clock or active-sensing byte may
; appear even inside SysEx. Ignore it without losing a partial
; message.
parse:
 cmp al,0f8h
 jae .done
 cmp al,0f7h
 jne .normal
 call axmmc
 call dump
.clear:
 mov word [used],0
 mov byte [running],0
 ret
.normal:
 test al,80h
 jz .data
 mov word [used],0
 mov byte [half],0
 cmp al,0f0h
 ja .clear
 jb .voice
 mov byte [running],0
 cmp byte [remote],0
 jne .startpacket
 cmp byte [waiting],0
 je .done
.startpacket:
 mov byte [sx],al
 mov word [used],1
 ret
.voice:
 mov [running],al
 ret
.data:
 mov bx,[used]
 test bx,bx
 jz .regular
 cmp bx,170
 jae .clear
 mov [sx+bx],al
 inc word [used]
.done:
 ret
; A saved channel status applies to following data groups. Program
; change and channel pressure have one data byte. Other commands need
; two.
.regular:
 mov ah,[running]
 test ah,ah
 jz .done
 cmp byte [half],0
 jne .second
 mov [data1],al
 and ah,0e0h
 cmp ah,0c0h
 je .single
 inc byte [half]
 ret
.single:
 xor al,al
.second:
 mov byte [half],0
 mov bh,al
 mov bl,[data1]
 mov al,[running]
 mov [midibytes],al
 mov [midibytes+1],bx
 cmp byte [dirty],2
 je .check
 mov byte [dirty],1
; Count positive Note On messages before deciding whether to forward
; them. Monitor-only input and live keys during playback stop here.
.check:
 mov ah,al
 and ah,0f0h
 cmp ah,90h
 jne .other
 test bh,bh
 jz .other
 inc word [notes]
 cmp al,99h
 jne .other
 mov si,7
.pad:
 cmp bl,[axkeys+si]
 je .found
 dec si
 jns .pad
 jmp .other
.found:
 mov [axhits+si],bh
.other:
 cmp byte [extra],5
 je drumInput
 cmp byte [extra],2
 je acontrol
 cmp ah,0b0h
 jne .normalmsg
 cmp byte [remote],0
 je .normalmsg
 cmp bl,116
 jb .normalmsg
 cmp bl,119
 ja .normalmsg
 test bh,bh
 jz .done
 sub bl,115
 mov [axcmd],bl
 ret
.normalmsg:
 cmp byte [listen],0
 jne .done
 mov dl,al
 and dl,15
 and al,0f0h
 cmp al,0c0h
 je .done
 cmp byte [splitpad],0
 je .notech
 cmp dl,9
 jne .notech
 or al,9
 jmp .mapped
.notech:
 or al,[channel]
.mapped:
 cmp byte [mode],2
 jne .live
 cmp byte [over],0
 jne ovcapture
 cmp byte [jam],0
 jne axecho
 ret
.live:
 cmp byte [mode],1
 jne emit
; Live capture shares the bank layout with imports. Keep the recording
; limit small enough that even long delta times fit the export buffer.
 push es
 mov di,[count]
 call eventaddr
 mov edx,[clock]
 sub edx,[origin]
 mov [es:di],edx
 mov [es:di+4],al
 mov [es:di+5],bx
 pop es
 inc word [count]
 call rappend
 mov byte [unsaved],1
 call emit
 cmp word [count],4096
 jb .done
 call silence
 mov word [notice],full
 mov byte [dirty],2
 ret
; DI is a record number. An eight-byte stride lets the low 13 bits
; index a segment exactly. Bit 13 selects its upper neighbour.
livebank dw 0
stagebank dw 0
currentEvt times 8 db 0
eventaddr:
 push ax
 mov ax,[livebank]
 test di,2000h
 jz .low
 add ax,1000h
.low:
 mov es,ax
 shl di,3
 pop ax
 ret
; Bring one record into DS so playback and save can share the reader.
getevent:
 push es
 call eventaddr
 mov eax,[es:di]
 mov [currentEvt],eax
 mov eax,[es:di+4]
 mov [currentEvt+4],eax
 pop es
 mov di,currentEvt
 ret
; The monitor sees exactly the channel messages sent to the synth.
emit:
 call observe
 mov ah,al
 and ah,0e0h
 cmp ah,0c0h
 jne msg
 call send
 mov al,bl
 jmp send
; T starts middle C and sets a deadline. The main loop sends the
; release so an audition does not block input for half a second.
testkey db 60
audition:
 call testoff
 mov al,[channel]
 or al,90h
 mov byte [testkey],60
 mov bx,603ch
 call emit
 mov eax,[clock]
 mov [testtime],eax
 mov byte [teston],1
 mov ax,testing
 jmp status
testoff:
 call scquiet
 cmp byte [teston],0
 je .done
 mov byte [teston],0
 mov al,[channel]
 or al,80h
 movzx bx,byte [testkey]
 call emit
.done:
 ret
; Clear pending requests and release sustain before sending individual
; note releases. Finish with All Notes Off and a centred bend.
silence:
 call drumRelease
 call scquiet
 cmp byte [over],0
 je .normal
 call ovmerge
.normal:
 ; A new live take has no program events. Its peaks still help when
 ; manually choosing an instrument on the configuration screen.
 cmp byte [mode],1
 jne .release
 call autoplan
 call rindex
.release:
 mov byte [mode],0
 mov byte [teston],0
 mov byte [waiting],0
 mov byte [running],0
 mov word [used],0
 call releaseall
 cmp byte [dualrun],0
 je .done
 call dualend
 ; Ignore keys received during the setup/restore intervals. Otherwise
 ; the first queued live notes could sound after Stop.
 mov al,[head]
 mov [rear],al
.done:
 ret
stop:
 call drumHalt
 mov byte [listen],0
 mov byte [pending],0
 call silence
 mov ax,stopped
 jmp status
record:
 mov al,"r"
 call protect
 mov byte [canUndo],0
 mov byte [routeDirty],0
 call beatreset
 mov byte [unsaved],0
 call silence
 mov byte [bsource],0
 mov byte [native],0
 cmp byte [splitpad],0
 je .single
 mov byte [native],1
.single:
 mov word [count],0
 call autoplan
 call rindex
 mov byte [mode],1
 mov ax,recording
 jmp begin
play:
 cmp word [count],0
 je empty
 call silence
playgo:
 cmp byte [native],2
 jne .start
 mov word [notice],settingup
 call draw
 call dualstart
 mov al,[head]
 mov [rear],al
.start:
 mov word [cursor],0
 mov byte [mode],2
 mov ax,playing
 cmp byte [over],0
 je begin
 mov ax,ovmsg
; Draw the transport state before starting the clock so painting the
; screen does not consume the first playback interval.
begin:
 mov dword [rbase],0
 mov word [rfirst],0
 mov [notice],ax
 mov eax,[clock]
 mov [origin],eax
 call draw
 mov eax,[clock]
 mov [origin],eax
 call drumSync
 jmp main
empty:
 mov ax,nothing
 jmp status
; Check SysEx deadlines and dispatch at most one due event per pass. A
; late event is sent immediately and later events retain their
; original times.
transport:
 cmp byte [waiting],0
 je .tick
 mov eax,[clock]
 sub eax,[asked]
 cmp eax,1600
 jb .tick
 cmp byte [viewing],0
 jne vtimeout
 mov byte [waiting],0
 mov word [used],0
 mov word [notice],timeout
 mov byte [dirty],2
.tick:
 cmp byte [mode],2
 jne .done
 mov di,[cursor]
 cmp di,[count]
 jae .finish
 call getevent
 mov eax,[clock]
 sub eax,[origin]
 cmp eax,[di]
 jb .done
 inc word [cursor]
 mov al,[di+4]
 cmp byte [native],2
 je dualemit
 cmp byte [native],0
 jne .send
 ; Single-voice audition keeps the edited patch and ignores bank selects.
 and al,0f0h
 cmp al,0c0h
 je .done
 cmp al,0b0h
 jne .map
 cmp byte [di+5],0
 je .done
 cmp byte [di+5],32
 je .done
.map:
 or al,[channel]
.send:
 mov bx,[di+5]
 jmp emit
.finish:
 cmp byte [over],0
 jne .done
 mov eax,[clock]
 sub eax,[origin]
 sub eax,[rlast]
 cmp eax,100
 jb .done
 cmp byte [repeatplay],0
 je .endplay
 call releaseall
 mov byte [lrefresh],1
 mov word [cursor],0
 mov word [rfirst],0
 mov dword [rbase],0
 mov eax,[clock]
 mov [origin],eax
 ret
.endplay:
 call silence
 mov word [notice],stopped
 mov byte [dirty],2
.done:
 ret
running db 0
half db 0
data1 db 0
midibytes db 0,0,0
mode db 0
count dw 0
cursor dw 0
origin dd 0
testtime dd 0
teston db 0
testing db 'Middle C sent on the selected note channel.',0
stopped db 'Stopped. Take retained in memory.',0
full db '4096 events reached. Recording stopped. W saves the take.',0
recording db 'Recording  /  S to finish. Input is routed to the note channel.',0
settingup db 'Setting up assigned modules. Please wait for playback.',0
playing db 'Playing  /  S to stop. Axiom jam follows A settings.',0
nothing db 'No events. Record with R or load a studio take with L.',0
unsaved db 0
pending db 0
confirmtime dd 0
warning db 'Unsaved take. Repeat within 3 seconds to discard, or S then W to save.',0
leave:
 cmp byte [mode],0
 jne stop
 jmp askExit
; A repeated command within three seconds confirms an unsaved take. On
; a first attempt discard the return address and jump to the status
; display instead of continuing the destructive operation.
protect:
 cmp byte [unsaved],0
 je .ok
 cmp al,[pending]
 jne .ask
 mov edx,[clock]
 sub edx,[confirmtime]
 cmp edx,3000
 jb .ok
.ask:
 mov [pending],al
 mov edx,[clock]
 mov [confirmtime],edx
 pop ax
 mov ax,warning
 jmp status
.ok:
 mov byte [pending],0
 ret

