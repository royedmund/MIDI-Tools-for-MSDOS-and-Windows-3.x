; Decode the generated screen into ES:DI. Each run is 1..127 cells.
unpack:
 lodsb
 test al,al
 jz .end
 movzx cx,al
 js .repeat
 rep movsw
 jmp unpack
.repeat:
 and cl,127
 lodsw
 rep stosw
 jmp unpack
.end:
 ret

; Row helpers. AL=row, AH=attribute. bartext also takes DS:SI.
bartext:
 call stripe
 add di,4
 jmp string
stripe:
 movzx di,al
 imul di,160
 push di
 mov al,32
 mov cx,80
 rep stosw
 pop di
 ret
blank:
 xor di,di
 mov ax,0720h
 mov cx,2000
 rep stosw
 ret
extra db 0                    ; 1 = events, 2 = controller, 3 = score
xstop:
 call pclose
 mov byte [extra],0
 jmp stop
xleave:
 cmp byte [extra],1
 jne .return
 mov byte [scvalid],0
.return:
 call scquiet
 mov byte [extra],0
 jmp repaint
xmouse:
 cmp byte [extra],5
 je drumMouse
 cmp byte [extra],4
 je exitMouse
 cmp byte [extra],2
 jne .normal
 cmp dx,136
 jb .normal
 cmp dx,144
 jae .normal
 test bl,4
 jnz xstop
 shr cx,3
 shr dx,3
 jmp axmouse
.normal:
 test bl,4
 jnz xstop
 test bl,2
 jnz xleave
 shr dx,3
 shr cx,3
 cmp byte [extra],1
 je edmouse
 cmp byte [extra],3
 je scmouse
 jmp axmouse
xkey:
 cmp byte [extra],5
 je drumKey
 cmp byte [graph],0
 jne pkey
 cmp byte [extra],4
 je exitKey
 cmp al,3
 je askExit
 cmp al,27
 je xleave
 cmp byte [extra],1
 je edkey
 cmp byte [extra],3
 je sckey
 jmp axkey
xpaint:
 call xdraw
 jmp main
xdraw:
 cmp byte [graph],0
 jne pdraw
 call hide
 mov byte [dirty],0
 call blank
 cmp byte [extra],5
 je drumDraw
 cmp byte [extra],4
 je exitDraw
 cmp byte [extra],1
 je eddraw
 cmp byte [extra],3
 je scdraw
 jmp axdraw

; Toggle repeat for ordinary playback. Overdub never wraps.
repeatplay db 0
loopkey:
 xor byte [repeatplay],1
 jmp repaint
looptext:
 mov si,lpno
 cmp byte [repeatplay],0
 je string
 mov si,lpyes
 jmp string
lpno db 'OFF',0
lpyes db 'ON ',0
