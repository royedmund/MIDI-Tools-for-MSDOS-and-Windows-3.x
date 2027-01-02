; BIOS keyboard service. Standard BIOS calls can discard F11 and F12.
; GS is zero, so 0496h is the BIOS data byte at 0040:0096.
; Only use enhanced reads when the BIOS reports an enhanced keyboard.
fshown db 0
fboard incbin "FKEYS.BIN"
fread:
 mov ah,1
 test byte [gs:496h],10h
 jz .legacy
 mov ah,11h
 int 16h
 jz checkmouse
 mov ah,10h
 int 16h
 jmp .check
.legacy:
 int 16h
 jz checkmouse
 xor ah,ah
 int 16h
.check:
 cmp byte [extra],4
 je exitKey
 cmp byte [extra],0
 je .standard
 cmp ah,40h
 je xstop
 cmp ah,86h
 je xstop
 cmp byte [graph],0
 je .text
 cmp ah,85h
 jne .text
 mov al,27
 jmp xkey
.text:
 cmp byte [extra],3
 jne .event
 cmp ah,85h
 jne .number
 mov al,'g'
 jmp xkey
.number:
 cmp ah,3bh
 jb .x
 cmp ah,44h
 ja .x
 movzx bx,ah
 mov al,[.scoreKeys+bx-3bh]
 xor ah,ah
 jmp xkey
.event:
 cmp byte [extra],1
 jne .x
 cmp ah,3bh
 jne .x
 mov al,'n'
.x:
 jmp xkey
.scoreKeys db 'eklqf auib' 
.standard:
 cmp al,3
 je askExit
 cmp al,'?'
 je fhelp
 test al,al
 jz .scan
 cmp al,0e0h
 jne .normal
.scan:
 ; F1..F10 use consecutive scan codes. Enhanced arrows have AL=E0h.
 cmp ah,85h
 je .eleven
 cmp ah,86h
 je .twelve
 cmp ah,3bh
 jb .extended
 cmp ah,44h
 ja .extended
 mov al,ah
 sub al,3ah
 jmp fdispatch
.eleven:
 mov al,11
 jmp fdispatch
.twelve:
 mov al,12
 jmp fdispatch
.extended:
 ; Preserve arrow/Home/Tab behavior. Never translate an unknown scan
 ; into a space (Play) in the channel monitor.
 cmp ah,47h
 jb main
 cmp ah,51h
 ja main
 xor al,al
.normal:
 cmp byte [fshown],0
 je normalkey
 cmp al,27
 je fback
 or al,32
 cmp al,"p"
 je fstop
 cmp al,"s"
 je fstop
 jmp main

; Never wait for a key in this panel. MIDI input and the sequencer
; continue to run in main while the reference is on screen.
fhelp:
 cmp byte [fshown],0
 jne fback
 mov byte [fshown],1
 call hide
 xor di,di
 mov si,fboard
 call unpack
 mov si,fnormal
 cmp byte [bactive],0
 jne .browser
 cmp byte [config],0
 jne .preset
 cmp byte [viewing],0
 jne .inspect
 cmp byte [listen],0
 jne .listen
 cmp byte [mode],0
 je .draw
 mov si,frunning
 jmp .draw
.browser:
 mov di,12*160+6
 mov si,frefresh
 mov ah,30h
 call string
 mov di,10*160+28
 mov si,fblank
 call string
 mov si,fbrowse
 jmp .draw
.preset:
 mov di,6*160+44
 mov si,frecall
 mov ah,1fh
 call string
 mov di,6*160+82
 mov si,fwrite
 call string
 mov si,fpreset
 jmp .draw
.inspect:
 mov si,finspect
 jmp .draw
.listen:
 mov si,flisten
.draw:
 mov di,20*160+4
 mov ah,0eh
 call string
 call showmouse
 jmp main
frefresh db 'Refresh',0
fblank db '     ',0
frecall db 'Recall preset',0
fwrite db 'Save preset',0
fnormal db 'Choose a shortcut or press Esc to return. Existing letter keys still work.',0
frunning db 'Transport active. F6 stops. F9 and F10 change views without stopping.',0
fbrowse db 'File browser    F5 refreshes the folder. Esc returns to the browser.',0
fpreset db 'Configuration   F2 recalls a preset. F3 saves a preset. Enter applies.',0
finspect db 'Viewer    F11 returns to Studio. 1-3 Yamaha    4 GAIA controller.',0
flisten db 'Input test      F6 ends the test and resumes live MIDI.',0
fback:
 mov byte [fshown],0
 cmp byte [bactive],0
 jne bpaint
 cmp byte [viewing],0
 jne vrepaint
 jmp repaint

; The board has three rows of four targets, matching the paper strip.
fmouse:
 test bl,4
 jnz fstop
 test bl,2
 jnz fback
 test bl,1
 jz main
 shr dx,3
 cmp dx,22
 jae fback
 sub dx,4
 cmp dx,14
 ja main
 mov ax,dx
 mov dl,6
 div dl
 cmp ah,2
 ja main
 shl al,2
 mov bl,al
 shr cx,3
 sub cx,2
 cmp cx,75
 ja main
 mov ax,cx
 mov dl,19
 div dl
 cmp ah,17
 ja main
 add al,bl
 inc al

; AL is the one-based key. Close the guide before dispatch so a
; disabled action cannot leave an invisible modal screen behind.
fdispatch:
 cmp al,1
 je fhelp
 cmp al,6
 je fstop
 cmp al,12
 je fstop
 cmp byte [bactive],0
 je .config
 cmp al,5
 jne fback
 mov byte [fshown],0
 jmp bscan
.config:
 cmp byte [config],0
 je .view
 mov byte [fshown],0
 cmp al,2
 je cload
 cmp al,3
 je cw
 jmp repaint
.view:
 cmp byte [viewing],0
 je .main
 cmp al,11
 jne fback
 mov byte [fshown],0
 jmp vclose
.main:
 cmp byte [listen],0
 jne fback
 cmp byte [waiting],0
 jne fback
 cmp al,9
 je .monitor
 cmp al,10
 je .roll
 cmp byte [mode],0
 jne fback
 mov byte [fshown],0
 cmp al,5
 je play
 ; File operations and editing use the main panel so its status line
 ; can show confirmation prompts, file errors and the saved slot.
 mov byte [roll],0
 mov byte [mactive],0
 cmp al,2
 je load
 cmp al,3
 je save
 cmp al,4
 je copen
 cmp al,7
 je record
 cmp al,8
 je audition
 jmp openview
.monitor:
 mov byte [fshown],0
 cmp byte [roll],0
 je mtoggle
 mov byte [roll],0
 mov byte [mactive],1
 jmp repaint
.roll:
 mov byte [fshown],0
 jmp rtoggle
fstop:
 call drumHalt
 mov byte [fshown],0
 cmp byte [bactive],0
 je .normal
 ; The directory listing owns FS until the browser closes.
 call silence
 jmp bpaint
.normal:
 cmp byte [viewing],0
 jne vpanic
 jmp stop

