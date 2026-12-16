; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcLegacyTextureFactoryInfo0071382c:BYTE
.code
lrcLegacyTextureFactoryHandler0071382c PROC
    MOV EAX, OFFSET lrcLegacyTextureFactoryInfo0071382c
    JMP __CxxFrameHandler3
lrcLegacyTextureFactoryHandler0071382c ENDP
.SAFESEH lrcLegacyTextureFactoryHandler0071382c
END
