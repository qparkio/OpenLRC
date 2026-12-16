; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcHdrWaterInfo00654914:BYTE
EXTERN lrcHdrWaterInfo00654d04:BYTE
EXTERN lrcHdrWaterInfo00659864:BYTE
EXTERN lrcHdrWaterInfo0065998c:BYTE
EXTERN lrcHdrWaterInfo0065569c:BYTE
.code
lrcHdrWaterHandler00654914 PROC
    MOV EAX, OFFSET lrcHdrWaterInfo00654914
    JMP __CxxFrameHandler3
lrcHdrWaterHandler00654914 ENDP
.SAFESEH lrcHdrWaterHandler00654914
lrcHdrWaterHandler00654d04 PROC
    MOV EAX, OFFSET lrcHdrWaterInfo00654d04
    JMP __CxxFrameHandler3
lrcHdrWaterHandler00654d04 ENDP
.SAFESEH lrcHdrWaterHandler00654d04
lrcHdrWaterHandler00659864 PROC
    MOV EAX, OFFSET lrcHdrWaterInfo00659864
    JMP __CxxFrameHandler3
lrcHdrWaterHandler00659864 ENDP
.SAFESEH lrcHdrWaterHandler00659864
lrcHdrWaterHandler0065998c PROC
    MOV EAX, OFFSET lrcHdrWaterInfo0065998c
    JMP __CxxFrameHandler3
lrcHdrWaterHandler0065998c ENDP
.SAFESEH lrcHdrWaterHandler0065998c
lrcHdrWaterHandler0065569c PROC
    MOV EAX, OFFSET lrcHdrWaterInfo0065569c
    JMP __CxxFrameHandler3
lrcHdrWaterHandler0065569c ENDP
.SAFESEH lrcHdrWaterHandler0065569c
END
