; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcShaderMeshInfo00647e68:BYTE
EXTERN lrcShaderMeshInfo00647fe0:BYTE
EXTERN lrcShaderMeshInfo0064c1dc:BYTE
EXTERN lrcShaderMeshInfo0064c2d4:BYTE
EXTERN lrcShaderMeshInfo0064c4c4:BYTE
EXTERN lrcShaderMeshInfo00647da0:BYTE
EXTERN lrcShaderMeshInfo00648d08:BYTE
EXTERN lrcShaderMeshInfo0064a754:BYTE
EXTERN lrcShaderMeshInfo0064a7d4:BYTE
EXTERN lrcShaderMeshInfo0069b148:BYTE
EXTERN lrcShaderMeshInfo0069b4cc:BYTE
EXTERN lrcShaderMeshInfo0069e288:BYTE
.code
lrcShaderMeshHandler00647e68 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo00647e68
    JMP __CxxFrameHandler3
lrcShaderMeshHandler00647e68 ENDP
.SAFESEH lrcShaderMeshHandler00647e68
lrcShaderMeshHandler00647fe0 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo00647fe0
    JMP __CxxFrameHandler3
lrcShaderMeshHandler00647fe0 ENDP
.SAFESEH lrcShaderMeshHandler00647fe0
lrcShaderMeshHandler0064c1dc PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0064c1dc
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0064c1dc ENDP
.SAFESEH lrcShaderMeshHandler0064c1dc
lrcShaderMeshHandler0064c2d4 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0064c2d4
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0064c2d4 ENDP
.SAFESEH lrcShaderMeshHandler0064c2d4
lrcShaderMeshHandler0064c4c4 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0064c4c4
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0064c4c4 ENDP
.SAFESEH lrcShaderMeshHandler0064c4c4
lrcShaderMeshHandler00647da0 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo00647da0
    JMP __CxxFrameHandler3
lrcShaderMeshHandler00647da0 ENDP
.SAFESEH lrcShaderMeshHandler00647da0
lrcShaderMeshHandler00648d08 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo00648d08
    JMP __CxxFrameHandler3
lrcShaderMeshHandler00648d08 ENDP
.SAFESEH lrcShaderMeshHandler00648d08
lrcShaderMeshHandler0064a754 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0064a754
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0064a754 ENDP
.SAFESEH lrcShaderMeshHandler0064a754
lrcShaderMeshHandler0064a7d4 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0064a7d4
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0064a7d4 ENDP
.SAFESEH lrcShaderMeshHandler0064a7d4
lrcShaderMeshHandler0069b148 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0069b148
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0069b148 ENDP
.SAFESEH lrcShaderMeshHandler0069b148
lrcShaderMeshHandler0069b4cc PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0069b4cc
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0069b4cc ENDP
.SAFESEH lrcShaderMeshHandler0069b4cc
lrcShaderMeshHandler0069e288 PROC
    MOV EAX, OFFSET lrcShaderMeshInfo0069e288
    JMP __CxxFrameHandler3
lrcShaderMeshHandler0069e288 ENDP
.SAFESEH lrcShaderMeshHandler0069e288
END
