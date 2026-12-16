; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcSceneShadowInfo0066a574:BYTE
EXTERN lrcSceneShadowInfo0066a5e4:BYTE
EXTERN lrcSceneShadowInfo0066ca3c:BYTE
EXTERN lrcSceneShadowInfo0066a714:BYTE
EXTERN lrcSceneShadowInfo0066d81c:BYTE
EXTERN lrcSceneShadowInfo0066d980:BYTE
EXTERN lrcSceneShadowInfo0066e1fc:BYTE
EXTERN lrcSceneShadowInfo0066a7dc:BYTE
.code
lrcSceneShadowHandler0066a574 PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066a574
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066a574 ENDP
.SAFESEH lrcSceneShadowHandler0066a574
lrcSceneShadowHandler0066a5e4 PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066a5e4
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066a5e4 ENDP
.SAFESEH lrcSceneShadowHandler0066a5e4
lrcSceneShadowHandler0066ca3c PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066ca3c
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066ca3c ENDP
.SAFESEH lrcSceneShadowHandler0066ca3c
lrcSceneShadowHandler0066a714 PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066a714
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066a714 ENDP
.SAFESEH lrcSceneShadowHandler0066a714
lrcSceneShadowHandler0066d81c PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066d81c
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066d81c ENDP
.SAFESEH lrcSceneShadowHandler0066d81c
lrcSceneShadowHandler0066d980 PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066d980
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066d980 ENDP
.SAFESEH lrcSceneShadowHandler0066d980
lrcSceneShadowHandler0066e1fc PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066e1fc
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066e1fc ENDP
.SAFESEH lrcSceneShadowHandler0066e1fc
lrcSceneShadowHandler0066a7dc PROC
    MOV EAX, OFFSET lrcSceneShadowInfo0066a7dc
    JMP __CxxFrameHandler3
lrcSceneShadowHandler0066a7dc ENDP
.SAFESEH lrcSceneShadowHandler0066a7dc
END
