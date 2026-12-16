; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcRefTexInfo0042b210:BYTE
.code
lrcRefTexHandler0042b210 PROC
    MOV EAX, OFFSET lrcRefTexInfo0042b210
    JMP __CxxFrameHandler3
lrcRefTexHandler0042b210 ENDP
.SAFESEH lrcRefTexHandler0042b210
END
