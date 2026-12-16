; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcPhysicalRuntimeInfo00461034:BYTE
EXTERN lrcPhysicalRuntimeInfo00465fdc:BYTE
EXTERN lrcPhysicalRuntimeInfo004881f0:BYTE
EXTERN lrcPhysicalRuntimeInfo004884b8:BYTE
EXTERN lrcPhysicalRuntimeInfo00489850:BYTE
EXTERN lrcPhysicalRuntimeInfo0048d318:BYTE
EXTERN lrcPhysicalRuntimeInfo004aaf94:BYTE
EXTERN lrcPhysicalRuntimeInfo0046445c:BYTE
EXTERN lrcPhysicalRuntimeInfo00487ed4:BYTE
EXTERN lrcPhysicalRuntimeInfo00488150:BYTE
EXTERN lrcPhysicalRuntimeInfo0042d1f0:BYTE
EXTERN lrcPhysicalRuntimeInfo00462e1c:BYTE
EXTERN lrcPhysicalRuntimeInfo00465a04:BYTE
EXTERN lrcPhysicalRuntimeInfo006dfc08:BYTE
EXTERN lrcPhysicalRuntimeInfo0046acec:BYTE
EXTERN lrcPhysicalRuntimeInfo0046ad80:BYTE
EXTERN lrcPhysicalRuntimeInfo0046a464:BYTE
.code
lrcPhysicalRuntimeHandler00461034 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00461034
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00461034 ENDP
.SAFESEH lrcPhysicalRuntimeHandler00461034
lrcPhysicalRuntimeHandler00465fdc PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00465fdc
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00465fdc ENDP
.SAFESEH lrcPhysicalRuntimeHandler00465fdc
lrcPhysicalRuntimeHandler004881f0 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo004881f0
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler004881f0 ENDP
.SAFESEH lrcPhysicalRuntimeHandler004881f0
lrcPhysicalRuntimeHandler004884b8 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo004884b8
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler004884b8 ENDP
.SAFESEH lrcPhysicalRuntimeHandler004884b8
lrcPhysicalRuntimeHandler00489850 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00489850
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00489850 ENDP
.SAFESEH lrcPhysicalRuntimeHandler00489850
lrcPhysicalRuntimeHandler0048d318 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0048d318
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0048d318 ENDP
.SAFESEH lrcPhysicalRuntimeHandler0048d318
lrcPhysicalRuntimeHandler004aaf94 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo004aaf94
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler004aaf94 ENDP
.SAFESEH lrcPhysicalRuntimeHandler004aaf94
lrcPhysicalRuntimeHandler0046445c PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0046445c
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0046445c ENDP
.SAFESEH lrcPhysicalRuntimeHandler0046445c
lrcPhysicalRuntimeHandler00487ed4 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00487ed4
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00487ed4 ENDP
.SAFESEH lrcPhysicalRuntimeHandler00487ed4
lrcPhysicalRuntimeHandler00488150 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00488150
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00488150 ENDP
.SAFESEH lrcPhysicalRuntimeHandler00488150
lrcPhysicalRuntimeHandler0042d1f0 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0042d1f0
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0042d1f0 ENDP
.SAFESEH lrcPhysicalRuntimeHandler0042d1f0
lrcPhysicalRuntimeHandler00462e1c PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00462e1c
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00462e1c ENDP
.SAFESEH lrcPhysicalRuntimeHandler00462e1c
lrcPhysicalRuntimeHandler00465a04 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo00465a04
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler00465a04 ENDP
.SAFESEH lrcPhysicalRuntimeHandler00465a04
lrcPhysicalRuntimeHandler006dfc08 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo006dfc08
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler006dfc08 ENDP
.SAFESEH lrcPhysicalRuntimeHandler006dfc08
lrcPhysicalRuntimeHandler0046acec PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0046acec
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0046acec ENDP
.SAFESEH lrcPhysicalRuntimeHandler0046acec
lrcPhysicalRuntimeHandler0046ad80 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0046ad80
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0046ad80 ENDP
.SAFESEH lrcPhysicalRuntimeHandler0046ad80
lrcPhysicalRuntimeHandler0046a464 PROC
    MOV EAX, OFFSET lrcPhysicalRuntimeInfo0046a464
    JMP __CxxFrameHandler3
lrcPhysicalRuntimeHandler0046a464 ENDP
.SAFESEH lrcPhysicalRuntimeHandler0046a464
END
