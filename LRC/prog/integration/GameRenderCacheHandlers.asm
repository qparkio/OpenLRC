; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcRenderCacheInfo0064f188:BYTE
EXTERN lrcRenderCacheInfo0064f364:BYTE
EXTERN lrcRenderCacheInfo00650058:BYTE
EXTERN lrcRenderCacheInfo00650114:BYTE
EXTERN lrcRenderCacheInfo0065cbb0:BYTE
.code
lrcRenderCacheHandler0064f188 PROC
    MOV EAX, OFFSET lrcRenderCacheInfo0064f188
    JMP __CxxFrameHandler3
lrcRenderCacheHandler0064f188 ENDP
.SAFESEH lrcRenderCacheHandler0064f188
lrcRenderCacheHandler0064f364 PROC
    MOV EAX, OFFSET lrcRenderCacheInfo0064f364
    JMP __CxxFrameHandler3
lrcRenderCacheHandler0064f364 ENDP
.SAFESEH lrcRenderCacheHandler0064f364
lrcRenderCacheHandler00650058 PROC
    MOV EAX, OFFSET lrcRenderCacheInfo00650058
    JMP __CxxFrameHandler3
lrcRenderCacheHandler00650058 ENDP
.SAFESEH lrcRenderCacheHandler00650058
lrcRenderCacheHandler00650114 PROC
    MOV EAX, OFFSET lrcRenderCacheInfo00650114
    JMP __CxxFrameHandler3
lrcRenderCacheHandler00650114 ENDP
.SAFESEH lrcRenderCacheHandler00650114
lrcRenderCacheHandler0065cbb0 PROC
    MOV EAX, OFFSET lrcRenderCacheInfo0065cbb0
    JMP __CxxFrameHandler3
lrcRenderCacheHandler0065cbb0 ENDP
.SAFESEH lrcRenderCacheHandler0065cbb0
END
