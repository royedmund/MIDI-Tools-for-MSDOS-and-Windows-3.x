; 386+ real mode. Separate device, transport and UI modules.
%define STUDIO_RX 1
%include "SB.INC"
; Seven consecutive 64 KiB regions: COM, file, directory, then two
; 128 KiB banks. Import writes only to the inactive bank.
ready:
 mov ax,cs
 add ax,7100h
 jc .low
 cmp ax,[2]
 jbe .room
.low:
 call reset
 mov dx,lowmem
 mov ah,9
 int 21h
 mov ax,4c01h
 int 21h
.room:
 ; The extra 4 KiB above the two event banks holds the runtime stack.
 sub ax,100h
 mov ss,ax
 mov sp,1000h
 sub ax,2000h
 mov [stagebank],ax
 sub ax,2000h
 mov [livebank],ax
 sub ax,2000h
 mov fs,ax
 mov ax,3
 int 10h
 mov ah,1
 mov cx,2000h
 int 10h
; Check the INT 33h vector before calling the mouse driver. Each text
; cell spans eight driver coordinates on both axes.
 mov ax,3533h
 int 21h
 mov ax,es
 or ax,bx
 jz .nom
 xor ax,ax
 int 33h
 test ax,ax
 jz .nom
 mov [mouse],bl
 mov ax,7
 xor cx,cx
 mov dx,639
 int 33h
 mov ax,8
 xor cx,cx
 mov dx,199
 int 33h
 ; Park the pointer away from the operator fields until first movement.
 mov ax,4
 mov cx,632
 mov dx,192
 int 33h
 mov ax,1
 int 33h
.nom:
 push ds
 pop es
 call prefLoad
 ; PIT channel 0, 1 ms, chain BIOS on accumulator overflow.
 cli
 xor ax,ax
 mov gs,ax
; GS addresses the interrupt table at physical zero. Save the timer,
; critical error and Ctrl+Break vectors for the common exit path.
 mov eax,[gs:32]
 mov [old8],eax
 mov word [gs:32],timer
 mov [gs:34],cs
 mov eax,[gs:90h]
 mov [old24],eax
 mov word [gs:90h],critical
 mov [gs:92h],cs
 mov eax,[gs:8ch]
 mov [old23],eax
 mov word [gs:8ch],brk
 mov [gs:8eh],cs
 mov al,34h
 out 43h,al
 mov ax,1193
 out 40h,al
 mov al,ah
 out 40h,al
 mov byte [online],1
 sti
 call draw
; The foreground and timer share the DSP. Keep the read and enqueue
; together. Enable interrupts again before parsing or drawing.
main:
 cmp byte [abort],0
 jne askExit
 pushf
 cli
 call receive
 jc .idle
 ; Stage incoming traffic before forwarding. Poll between transmit bytes too.
 call enqueue
.idle:
 popf
 call dequeue
 jc .none
 cmp byte [bactive],0
 jne .none
 cmp byte [extra],4
 je .none
 call parse
 cmp byte [axcmd],0
 jne axdispatch
; Service playback and test-note release even when no live MIDI
; arrives. Screen and keyboard checks run at a slower rate.
.none:
 call drumTick
 call transport
 mov eax,[clock]
 cmp byte [teston],0
 je .ui
 sub eax,[testtime]
 cmp eax,480
 jb .ui
 call testoff
.ui:
 mov eax,[clock]
 sub eax,[lastui]
 cmp eax,24
 jb main
 mov eax,[clock]
 mov [lastui],eax
 cmp byte [graph],0
 je .plain
 call ptick
 jmp .key
.plain:
 cmp byte [fshown],0
 jne .key
 cmp byte [roll],0
 je .panel
 call rtick
 jmp .key
.panel:
 cmp byte [dirty],0
 je .key
 call refresh
.key:
 jmp fread
normalkey:
 cmp byte [extra],0
 jne xkey
 cmp byte [bactive],0
 jne bkey
 cmp byte [roll],0
 jne rkey
 cmp byte [config],0
 jne ckey
 cmp byte [viewing],0
 jne vkey
 cmp byte [mactive],0
 jne mkey
 cmp ah,0fh
 je nextfield
 cmp ah,48h
 je prevfield
 cmp ah,50h
 je nextfield
 cmp ah,4bh
 je minus
 cmp ah,4dh
 je plus
; Keyboard shortcuts and mouse button labels meet here. The browser
; and inspector intercept their own keys first.
action:
 cmp al,63
 je fhelp
 cmp al,3
 je askExit
 cmp byte [listen],0
 je .regular
 or al,32
 cmp al,"z"
 je clear_rx
 jmp stop
.regular:
 cmp al,27
 je leave
 cmp al,'+'
 je plus
 cmp al,'='
 je plus
 cmp al,'-'
 je minus
 or al,32
 cmp al,'p'
 je stop
 cmp al,'s'
 je stop
 cmp al,'d'
 je drumOpen
 cmp al,'b'
 je drumToggle
 cmp al,'k'
 je rtoggle
 cmp al,'c'
 je copen
 cmp al,'m'
 je mtoggle
 cmp al,'f'
 je mroute
 cmp byte [mode],0
 jne main
 cmp al,'u'
 je undo
 cmp al,'4'
 je gadirect
 cmp al,'a'
 je axopen
 cmp al,'h'
 je popen
 cmp al,'n'
 je scopen
 cmp al,'e'
 je edopen
 cmp al,'o'
 je overstart
 cmp al,'j'
 je loopkey
 cmp al,'z'
 je clear_rx
 cmp al,"v"
 je openview
 cmp al,'i'
 je input_test
 cmp al,"x" 
 je export
 cmp al,'g'
 je getvoice
 cmp al,'t'
 je audition
 cmp al,'r'
 je record
 cmp al,' '
 je play
 cmp al,'w'
 je save
 cmp al,'l'
 je load
 jmp main
; Return DOS Fail on a device error so a missing disk can be handled
; by the browser instead of opening the DOS retry prompt.
critical:
 mov al,3
 iret
brk:
 mov byte [cs:abort],1
 iret
; This hardware interrupt only counts milliseconds and queues input.
; Never call DOS from here. The BIOS still needs its own timer ticks.
timer:
 inc dword [cs:clock]
 ; Keep collecting during screen redraws and DOS calls.
 push ds
 push cs
 pop ds
 pusha
 mov cx,8
.poll:
 call receive
 jc .done
 call enqueue
 loop .poll
.done:
 popa
 pop ds
; An overflow represents 65536 PIT input clocks. Chain to the previous
; handler on those ticks. Otherwise acknowledge the interrupt here.
 add word [cs:phase],1193
 jc .bios
 push ax
 mov al,20h
 out 20h,al
 pop ax
 iret
.bios:
 jmp far [cs:old8]
fault:
 cmp dword [old8],0
 je .early
 mov byte [failed],1
 jmp cleanup
.early:
 call reset
 jmp fail
quit:
 call silence
 mov cx,2
 call waitticks
; Restore the standard DOS timer and all saved vectors before exiting.
; Leaving a vector pointing into a freed COM segment would crash DOS.
cleanup:
 call fmOff
 cli
 mov al,36h
 out 43h,al
 xor al,al
 out 40h,al
 out 40h,al
 mov eax,[old8]
 mov [gs:32],eax
 mov eax,[old24]
 mov [gs:90h],eax
 mov eax,[old23]
 mov [gs:8ch],eax
 sti
 cmp byte [mouse],0
 je .no
 mov ax,2
 int 33h
.no:

 call reset
 mov ax,3
 int 10h
 cmp byte [failed],0
 jne fail
 mov ax,4c00h
 int 21h
old8 dd 0
old24 dd 0
old23 dd 0
phase dw 0
clock dd 0
lastui dd 0
abort db 0
failed db 0
%include "INPUT.INC"
%include "FB01.INC"
%include "TAKE.INC"
%include "DISK.INC"
%include "UI.INC"
%include "VIEW.INC"
%include "BROWSER.INC"
%include "SMF.INC"
%include "MONITOR.INC"
%include "SH01.INC"
%include "ROUTE.INC"
%include "CONFIG.INC"
%include "ROLL.INC"
%include "FKEYS.INC"
lowmem db 'Studio needs 452 KiB free conventional memory.',13,10,'$'

%include "HISTORY.INC"
%include "TOOLS.INC"
%include "GAIAPAGE.INC"
%include "EDITOR.INC"
%include "AXIOM.INC"
%include "SCORE.INC"
%include "NOTES.INC"
%include "BEATS.INC"
%include "PREFS.INC"
%include "DEVICES.INC"
%include "EXIT.INC"
%include "PIANO.INC" 
%include "DRUM.INC"
; Retain 768 bytes for the startup stack until ready switches SS.
%if ($-$$) > 64512
 %error COM_overlaps_stack
%endif

