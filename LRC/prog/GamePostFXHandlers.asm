; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcPostFXInfo00427914:BYTE
EXTERN lrcPostFXInfo004279f8:BYTE
EXTERN lrcPostFXInfo00427d94:BYTE
EXTERN lrcPostFXInfo00427f98:BYTE
EXTERN lrcPostFXInfo00428034:BYTE
EXTERN lrcPostFXInfo00428140:BYTE
EXTERN lrcPostFXInfo0042883c:BYTE
EXTERN lrcPostFXInfo00428c1c:BYTE
EXTERN lrcPostFXInfo00428c7c:BYTE
EXTERN lrcPostFXInfo00428f4c:BYTE
EXTERN lrcPostFXInfo00428fa8:BYTE
EXTERN lrcPostFXInfo00429360:BYTE
EXTERN lrcPostFXInfo00429a50:BYTE
.code
lrcPostFXHandler00427914 PROC
    MOV EAX, OFFSET lrcPostFXInfo00427914
    JMP __CxxFrameHandler3
lrcPostFXHandler00427914 ENDP
.SAFESEH lrcPostFXHandler00427914
lrcPostFXHandler004279f8 PROC
    MOV EAX, OFFSET lrcPostFXInfo004279f8
    JMP __CxxFrameHandler3
lrcPostFXHandler004279f8 ENDP
.SAFESEH lrcPostFXHandler004279f8
lrcPostFXHandler00427d94 PROC
    MOV EAX, OFFSET lrcPostFXInfo00427d94
    JMP __CxxFrameHandler3
lrcPostFXHandler00427d94 ENDP
.SAFESEH lrcPostFXHandler00427d94
lrcPostFXHandler00427f98 PROC
    MOV EAX, OFFSET lrcPostFXInfo00427f98
    JMP __CxxFrameHandler3
lrcPostFXHandler00427f98 ENDP
.SAFESEH lrcPostFXHandler00427f98
lrcPostFXHandler00428034 PROC
    MOV EAX, OFFSET lrcPostFXInfo00428034
    JMP __CxxFrameHandler3
lrcPostFXHandler00428034 ENDP
.SAFESEH lrcPostFXHandler00428034
lrcPostFXHandler00428140 PROC
    MOV EAX, OFFSET lrcPostFXInfo00428140
    JMP __CxxFrameHandler3
lrcPostFXHandler00428140 ENDP
.SAFESEH lrcPostFXHandler00428140
lrcPostFXHandler0042883c PROC
    MOV EAX, OFFSET lrcPostFXInfo0042883c
    JMP __CxxFrameHandler3
lrcPostFXHandler0042883c ENDP
.SAFESEH lrcPostFXHandler0042883c
lrcPostFXHandler00428c1c PROC
    MOV EAX, OFFSET lrcPostFXInfo00428c1c
    JMP __CxxFrameHandler3
lrcPostFXHandler00428c1c ENDP
.SAFESEH lrcPostFXHandler00428c1c
lrcPostFXHandler00428c7c PROC
    MOV EAX, OFFSET lrcPostFXInfo00428c7c
    JMP __CxxFrameHandler3
lrcPostFXHandler00428c7c ENDP
.SAFESEH lrcPostFXHandler00428c7c
lrcPostFXHandler00428f4c PROC
    MOV EAX, OFFSET lrcPostFXInfo00428f4c
    JMP __CxxFrameHandler3
lrcPostFXHandler00428f4c ENDP
.SAFESEH lrcPostFXHandler00428f4c
lrcPostFXHandler00428fa8 PROC
    MOV EAX, OFFSET lrcPostFXInfo00428fa8
    JMP __CxxFrameHandler3
lrcPostFXHandler00428fa8 ENDP
.SAFESEH lrcPostFXHandler00428fa8
lrcPostFXHandler00429360 PROC
    MOV EAX, OFFSET lrcPostFXInfo00429360
    JMP __CxxFrameHandler3
lrcPostFXHandler00429360 ENDP
.SAFESEH lrcPostFXHandler00429360
lrcPostFXHandler00429a50 PROC
    MOV EAX, OFFSET lrcPostFXInfo00429a50
    JMP __CxxFrameHandler3
lrcPostFXHandler00429a50 ENDP
.SAFESEH lrcPostFXHandler00429a50
END
