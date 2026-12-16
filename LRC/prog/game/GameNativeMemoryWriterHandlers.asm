; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcGeneralSaveInfo007a1890:BYTE
EXTERN lrcGeneralSaveInfo007a19bc:BYTE
EXTERN lrcGeneralSaveInfo007a2550:BYTE
.code
lrcGeneralSaveHandler007a1890 PROC
    MOV EAX, OFFSET lrcGeneralSaveInfo007a1890
    JMP __CxxFrameHandler3
lrcGeneralSaveHandler007a1890 ENDP
.SAFESEH lrcGeneralSaveHandler007a1890
lrcGeneralSaveHandler007a19bc PROC
    MOV EAX, OFFSET lrcGeneralSaveInfo007a19bc
    JMP __CxxFrameHandler3
lrcGeneralSaveHandler007a19bc ENDP
.SAFESEH lrcGeneralSaveHandler007a19bc
lrcGeneralSaveHandler007a2550 PROC
    MOV EAX, OFFSET lrcGeneralSaveInfo007a2550
    JMP __CxxFrameHandler3
lrcGeneralSaveHandler007a2550 ENDP
.SAFESEH lrcGeneralSaveHandler007a2550
END
