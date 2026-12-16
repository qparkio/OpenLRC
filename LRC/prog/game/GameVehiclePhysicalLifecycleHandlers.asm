; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcPhysicalLifetimeInfo00471ac8:BYTE
EXTERN lrcPhysicalLifetimeInfo0048e104:BYTE
EXTERN lrcPhysicalLifetimeInfo0048eb44:BYTE
EXTERN lrcPhysicalLifetimeInfo0054b9dc:BYTE
EXTERN lrcPhysicalLifetimeInfo0054ba7c:BYTE
EXTERN lrcPhysicalLifetimeInfo0054badc:BYTE
EXTERN lrcPhysicalLifetimeInfo00471e48:BYTE
EXTERN lrcPhysicalLifetimeInfo00471ea4:BYTE
EXTERN lrcPhysicalLifetimeInfo0048efe0:BYTE
EXTERN lrcPhysicalLifetimeInfo0048ea48:BYTE
EXTERN lrcPhysicalLifetimeInfo0048eaa4:BYTE
EXTERN lrcPhysicalLifetimeInfo00413604:BYTE
EXTERN lrcPhysicalLifetimeInfo00462a10:BYTE
EXTERN lrcPhysicalLifetimeInfo004c759c:BYTE
EXTERN lrcPhysicalLifetimeInfo004a221c:BYTE
EXTERN lrcPhysicalLifetimeInfo004c7244:BYTE
.code
lrcPhysicalLifetimeHandler00471ac8 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo00471ac8
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler00471ac8 ENDP
.SAFESEH lrcPhysicalLifetimeHandler00471ac8
lrcPhysicalLifetimeHandler0048e104 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0048e104
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0048e104 ENDP
.SAFESEH lrcPhysicalLifetimeHandler0048e104
lrcPhysicalLifetimeHandler0048eb44 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0048eb44
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0048eb44 ENDP
.SAFESEH lrcPhysicalLifetimeHandler0048eb44
lrcPhysicalLifetimeHandler0054b9dc PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0054b9dc
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0054b9dc ENDP
.SAFESEH lrcPhysicalLifetimeHandler0054b9dc
lrcPhysicalLifetimeHandler0054ba7c PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0054ba7c
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0054ba7c ENDP
.SAFESEH lrcPhysicalLifetimeHandler0054ba7c
lrcPhysicalLifetimeHandler0054badc PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0054badc
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0054badc ENDP
.SAFESEH lrcPhysicalLifetimeHandler0054badc
lrcPhysicalLifetimeHandler00471e48 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo00471e48
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler00471e48 ENDP
.SAFESEH lrcPhysicalLifetimeHandler00471e48
lrcPhysicalLifetimeHandler00471ea4 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo00471ea4
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler00471ea4 ENDP
.SAFESEH lrcPhysicalLifetimeHandler00471ea4
lrcPhysicalLifetimeHandler0048efe0 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0048efe0
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0048efe0 ENDP
.SAFESEH lrcPhysicalLifetimeHandler0048efe0
lrcPhysicalLifetimeHandler0048ea48 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0048ea48
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0048ea48 ENDP
.SAFESEH lrcPhysicalLifetimeHandler0048ea48
lrcPhysicalLifetimeHandler0048eaa4 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo0048eaa4
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler0048eaa4 ENDP
.SAFESEH lrcPhysicalLifetimeHandler0048eaa4
lrcPhysicalLifetimeHandler00413604 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo00413604
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler00413604 ENDP
.SAFESEH lrcPhysicalLifetimeHandler00413604
lrcPhysicalLifetimeHandler00462a10 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo00462a10
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler00462a10 ENDP
.SAFESEH lrcPhysicalLifetimeHandler00462a10
lrcPhysicalLifetimeHandler004c759c PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo004c759c
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler004c759c ENDP
.SAFESEH lrcPhysicalLifetimeHandler004c759c
lrcPhysicalLifetimeHandler004a221c PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo004a221c
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler004a221c ENDP
.SAFESEH lrcPhysicalLifetimeHandler004a221c
lrcPhysicalLifetimeHandler004c7244 PROC
    MOV EAX, OFFSET lrcPhysicalLifetimeInfo004c7244
    JMP __CxxFrameHandler3
lrcPhysicalLifetimeHandler004c7244 ENDP
.SAFESEH lrcPhysicalLifetimeHandler004c7244
END
