; Only the normal foreground may save. The DOS break vector sets a flag.
; Show the pending file classes and require a deliberate response.
exitSave db 0
toneDirty db 0
routeDirty db 0
askClean db 'Exit MIDI Studio?          Y Yes           N No           Esc Return',0
askDirty db 'Save before exit?          Y Save all      N Discard      Esc Cancel',0
exitTitle db 'MIDI STUDIO 1.8   /   EXIT',0
exitTip db 'Save creates new take, tone and routing files as needed.',0
exitItems db 'Pending    ',0
exitTake db 'MIDI',0
exitTone db 'VOICE',0
exitRig db 'ROUTING',0
exitPrefs db 'STUDIO.INI',0
exitCancel db 'Exit cancelled.',0
askExit:
 call drumHalt
 call pclose
 mov byte [abort],0
 cmp byte [config],0
 jne ccancel
 mov byte [bactive],0
 mov ax,cs
 add ax,1000h
 mov fs,ax
 mov byte [viewing],0
 mov byte [fshown],0
 mov byte [mactive],0
 mov byte [roll],0
 mov byte [listen],0
 mov byte [extra],4
 call silence
 call prefCompare
 setne byte [prefDirty]
 mov al,[prefDirty]
 or al,[unsaved]
 or al,[toneDirty]
 or al,[routeDirty]
 or al,[dDirty]
 mov [exitDirty],al
 jmp xpaint
prefDirty db 0
exitDirty db 0
exitDraw:
 mov ax,1b00h
 mov si,exitTitle
 call bartext
 mov ax,1f0bh
 mov si,askClean
 cmp byte [exitDirty],0
 je .print
 mov si,askDirty
.print:
 call bartext
 cmp byte [exitDirty],0
 je showmouse
 mov ax,0710h
 mov si,exitTip
 call bartext
 mov ax,0e09h
 mov si,exitItems
 call bartext
 cmp byte [unsaved],0
 je .voice
 mov si,exitTake
 call string
.voice:
 mov di,9*160+44
 cmp byte [toneDirty],0
 je .route
 mov si,exitTone
 call string
.route:
 mov di,9*160+64
 cmp byte [routeDirty],0
 je .ini
 mov si,exitRig
 call string
.ini:
 mov di,9*160+88
 cmp byte [prefDirty],0
 je .dr
 mov si,exitPrefs
 call string
.dr:
 mov di,9*160+120
 cmp byte [dDirty],0
 je showmouse
 mov si,dLabel
 call string
 jmp showmouse
exitMouse:
 test bl,1
 jz exitBack
 shr dx,3
 cmp dx,11
 jne main
 shr cx,3
 cmp cx,29
 jb main
 cmp cx,39
 jb exitYes
 cmp cx,45
 jb main
 cmp cx,55
 jb exitNo
 cmp cx,60
 jb main
 jmp exitBack
exitKey:
 cmp al,27
 je exitBack
 or al,32
 cmp al,'y'
 je exitYes
 cmp al,'n'
 jne main
exitNo:
 cmp byte [exitDirty],0
 jne quit
exitBack:
 mov byte [extra],0
 mov ax,exitCancel
 jmp status
exitYes:
 mov byte [extra],0
 mov byte [exitSave],1
exitMore:
 cmp byte [dDirty],0
 jne drumSave
 cmp byte [unsaved],0
 jne save
 cmp byte [toneDirty],0
 jne export
 cmp byte [routeDirty],0
 je .prefs
 call namefile
 mov ax,[filename+4]
 mov [cfile+3],ax
 jmp cw
.prefs:
 call prefCompare
 je quit
 call prefSave
 jnc quit
 mov ax,prefErr
 jmp status
