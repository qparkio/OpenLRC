; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcLightingInfo00421d80:BYTE
EXTERN lrcLightingInfo004221b0:BYTE
EXTERN lrcLightingInfo004235a0:BYTE
EXTERN lrcLightingInfo00423708:BYTE
EXTERN lrcLightingInfo00421f5c:BYTE
EXTERN lrcLightingInfo004220bc:BYTE
EXTERN lrcLightingInfo00421bb8:BYTE
EXTERN lrcLightingInfo00423fd0:BYTE
.code
lrcLightingHandler00421d80 PROC
    MOV EAX, OFFSET lrcLightingInfo00421d80
    JMP __CxxFrameHandler3
lrcLightingHandler00421d80 ENDP
.SAFESEH lrcLightingHandler00421d80
lrcLightingHandler004221b0 PROC
    MOV EAX, OFFSET lrcLightingInfo004221b0
    JMP __CxxFrameHandler3
lrcLightingHandler004221b0 ENDP
.SAFESEH lrcLightingHandler004221b0
lrcLightingHandler004235a0 PROC
    MOV EAX, OFFSET lrcLightingInfo004235a0
    JMP __CxxFrameHandler3
lrcLightingHandler004235a0 ENDP
.SAFESEH lrcLightingHandler004235a0
lrcLightingHandler00423708 PROC
    MOV EAX, OFFSET lrcLightingInfo00423708
    JMP __CxxFrameHandler3
lrcLightingHandler00423708 ENDP
.SAFESEH lrcLightingHandler00423708
lrcLightingHandler00421f5c PROC
    MOV EAX, OFFSET lrcLightingInfo00421f5c
    JMP __CxxFrameHandler3
lrcLightingHandler00421f5c ENDP
.SAFESEH lrcLightingHandler00421f5c
lrcLightingHandler004220bc PROC
    MOV EAX, OFFSET lrcLightingInfo004220bc
    JMP __CxxFrameHandler3
lrcLightingHandler004220bc ENDP
.SAFESEH lrcLightingHandler004220bc
lrcLightingHandler00421bb8 PROC
    MOV EAX, OFFSET lrcLightingInfo00421bb8
    JMP __CxxFrameHandler3
lrcLightingHandler00421bb8 ENDP
.SAFESEH lrcLightingHandler00421bb8
lrcLightingHandler00423fd0 PROC
    MOV EAX, OFFSET lrcLightingInfo00423fd0
    JMP __CxxFrameHandler3
lrcLightingHandler00423fd0 ENDP
.SAFESEH lrcLightingHandler00423fd0
END
