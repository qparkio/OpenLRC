; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcHardwareInputInfo00544624:BYTE
EXTERN lrcHardwareInputInfo00592614:BYTE
EXTERN lrcHardwareInputInfo00592818:BYTE
EXTERN lrcHardwareInputInfo00592d5c:BYTE
EXTERN lrcHardwareInputInfo00592f64:BYTE
EXTERN lrcHardwareInputInfo00593018:BYTE
EXTERN lrcHardwareInputInfo005933c4:BYTE
EXTERN lrcHardwareInputInfo005937d0:BYTE
EXTERN lrcHardwareInputInfo00593a48:BYTE
EXTERN lrcHardwareInputInfo00544758:BYTE
.code
lrcHardwareInputHandler00544624 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00544624
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00544624 ENDP
.SAFESEH lrcHardwareInputHandler00544624
lrcHardwareInputHandler00592614 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00592614
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00592614 ENDP
.SAFESEH lrcHardwareInputHandler00592614
lrcHardwareInputHandler00592818 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00592818
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00592818 ENDP
.SAFESEH lrcHardwareInputHandler00592818
lrcHardwareInputHandler00592d5c PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00592d5c
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00592d5c ENDP
.SAFESEH lrcHardwareInputHandler00592d5c
lrcHardwareInputHandler00592f64 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00592f64
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00592f64 ENDP
.SAFESEH lrcHardwareInputHandler00592f64
lrcHardwareInputHandler00593018 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00593018
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00593018 ENDP
.SAFESEH lrcHardwareInputHandler00593018
lrcHardwareInputHandler005933c4 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo005933c4
    JMP __CxxFrameHandler3
lrcHardwareInputHandler005933c4 ENDP
.SAFESEH lrcHardwareInputHandler005933c4
lrcHardwareInputHandler005937d0 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo005937d0
    JMP __CxxFrameHandler3
lrcHardwareInputHandler005937d0 ENDP
.SAFESEH lrcHardwareInputHandler005937d0
lrcHardwareInputHandler00593a48 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00593a48
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00593a48 ENDP
.SAFESEH lrcHardwareInputHandler00593a48
lrcHardwareInputHandler00544758 PROC
    MOV EAX, OFFSET lrcHardwareInputInfo00544758
    JMP __CxxFrameHandler3
lrcHardwareInputHandler00544758 ENDP
.SAFESEH lrcHardwareInputHandler00544758
END
