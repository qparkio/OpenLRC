; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcMaterialDescriptionInfo00652ad8:BYTE
EXTERN lrcMaterialDescriptionInfo00650dd4:BYTE
.code
lrcMaterialDescriptionHandler00652ad8 PROC
    MOV EAX, OFFSET lrcMaterialDescriptionInfo00652ad8
    JMP __CxxFrameHandler3
lrcMaterialDescriptionHandler00652ad8 ENDP
.SAFESEH lrcMaterialDescriptionHandler00652ad8
lrcMaterialDescriptionHandler00650dd4 PROC
    MOV EAX, OFFSET lrcMaterialDescriptionInfo00650dd4
    JMP __CxxFrameHandler3
lrcMaterialDescriptionHandler00650dd4 ENDP
.SAFESEH lrcMaterialDescriptionHandler00650dd4
END
