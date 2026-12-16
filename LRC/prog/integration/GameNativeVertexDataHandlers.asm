; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcVertexDataInfo00647178:BYTE
EXTERN lrcVertexDataInfo00647a18:BYTE
EXTERN lrcVertexDataInfo00647074:BYTE
.code
lrcVertexDataHandler00647178 PROC
    MOV EAX, OFFSET lrcVertexDataInfo00647178
    JMP __CxxFrameHandler3
lrcVertexDataHandler00647178 ENDP
.SAFESEH lrcVertexDataHandler00647178
lrcVertexDataHandler00647a18 PROC
    MOV EAX, OFFSET lrcVertexDataInfo00647a18
    JMP __CxxFrameHandler3
lrcVertexDataHandler00647a18 ENDP
.SAFESEH lrcVertexDataHandler00647a18
lrcVertexDataHandler00647074 PROC
    MOV EAX, OFFSET lrcVertexDataInfo00647074
    JMP __CxxFrameHandler3
lrcVertexDataHandler00647074 ENDP
.SAFESEH lrcVertexDataHandler00647074
END
