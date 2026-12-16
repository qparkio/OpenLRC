; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcMaterialSourceInfo006971d4:BYTE
EXTERN lrcMaterialSourceInfo00697278:BYTE
.code
lrcMaterialSourceHandler006971d4 PROC
    MOV EAX, OFFSET lrcMaterialSourceInfo006971d4
    JMP __CxxFrameHandler3
lrcMaterialSourceHandler006971d4 ENDP
.SAFESEH lrcMaterialSourceHandler006971d4
lrcMaterialSourceHandler00697278 PROC
    MOV EAX, OFFSET lrcMaterialSourceInfo00697278
    JMP __CxxFrameHandler3
lrcMaterialSourceHandler00697278 ENDP
.SAFESEH lrcMaterialSourceHandler00697278
END
