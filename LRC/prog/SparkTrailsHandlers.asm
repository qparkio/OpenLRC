; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcSparkInfo00419ad4:BYTE
EXTERN lrcSparkInfo00419c80:BYTE
EXTERN lrcSparkInfo00419f74:BYTE
.code
lrcSparkHandler00419ad4 PROC
    MOV EAX, OFFSET lrcSparkInfo00419ad4
    JMP __CxxFrameHandler3
lrcSparkHandler00419ad4 ENDP
.SAFESEH lrcSparkHandler00419ad4
lrcSparkHandler00419c80 PROC
    MOV EAX, OFFSET lrcSparkInfo00419c80
    JMP __CxxFrameHandler3
lrcSparkHandler00419c80 ENDP
.SAFESEH lrcSparkHandler00419c80
lrcSparkHandler00419f74 PROC
    MOV EAX, OFFSET lrcSparkInfo00419f74
    JMP __CxxFrameHandler3
lrcSparkHandler00419f74 ENDP
.SAFESEH lrcSparkHandler00419f74
END
