; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcParticleInfo00417134:BYTE
EXTERN lrcParticleInfo00417328:BYTE
EXTERN lrcParticleInfo0041797c:BYTE
.code
lrcParticleHandler00417134 PROC
    MOV EAX, OFFSET lrcParticleInfo00417134
    JMP __CxxFrameHandler3
lrcParticleHandler00417134 ENDP
.SAFESEH lrcParticleHandler00417134
lrcParticleHandler00417328 PROC
    MOV EAX, OFFSET lrcParticleInfo00417328
    JMP __CxxFrameHandler3
lrcParticleHandler00417328 ENDP
.SAFESEH lrcParticleHandler00417328
lrcParticleHandler0041797c PROC
    MOV EAX, OFFSET lrcParticleInfo0041797c
    JMP __CxxFrameHandler3
lrcParticleHandler0041797c ENDP
.SAFESEH lrcParticleHandler0041797c
END
