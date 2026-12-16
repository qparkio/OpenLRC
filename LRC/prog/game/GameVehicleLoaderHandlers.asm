; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcVehicleLoaderInfo005602c0:BYTE
EXTERN lrcVehicleLoaderInfo00561d24:BYTE
EXTERN lrcVehicleLoaderInfo00561a9c:BYTE
EXTERN lrcVehicleLoaderInfo00564460:BYTE
EXTERN lrcVehicleLoaderInfo00564800:BYTE
EXTERN lrcVehicleLoaderInfo00565840:BYTE
.code
lrcVehicleLoaderHandler005602c0 PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo005602c0
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler005602c0 ENDP
.SAFESEH lrcVehicleLoaderHandler005602c0
lrcVehicleLoaderHandler00561d24 PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo00561d24
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler00561d24 ENDP
.SAFESEH lrcVehicleLoaderHandler00561d24
lrcVehicleLoaderHandler00561a9c PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo00561a9c
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler00561a9c ENDP
.SAFESEH lrcVehicleLoaderHandler00561a9c
lrcVehicleLoaderHandler00564460 PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo00564460
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler00564460 ENDP
.SAFESEH lrcVehicleLoaderHandler00564460
lrcVehicleLoaderHandler00564800 PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo00564800
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler00564800 ENDP
.SAFESEH lrcVehicleLoaderHandler00564800
lrcVehicleLoaderHandler00565840 PROC
    MOV EAX, OFFSET lrcVehicleLoaderInfo00565840
    JMP __CxxFrameHandler3
lrcVehicleLoaderHandler00565840 ENDP
.SAFESEH lrcVehicleLoaderHandler00565840
END
