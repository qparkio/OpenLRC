; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcMeshPackingInfo0069b4cc:BYTE
EXTERN lrcMeshPackingInfo0069f48c:BYTE
EXTERN lrcMeshPackingInfo0069f3e8:BYTE
.code
lrcMeshPackingHandler0069b4cc PROC
    MOV EAX, OFFSET lrcMeshPackingInfo0069b4cc
    JMP __CxxFrameHandler3
lrcMeshPackingHandler0069b4cc ENDP
.SAFESEH lrcMeshPackingHandler0069b4cc
lrcMeshPackingHandler0069f48c PROC
    MOV EAX, OFFSET lrcMeshPackingInfo0069f48c
    JMP __CxxFrameHandler3
lrcMeshPackingHandler0069f48c ENDP
.SAFESEH lrcMeshPackingHandler0069f48c
lrcMeshPackingHandler0069f3e8 PROC
    MOV EAX, OFFSET lrcMeshPackingInfo0069f3e8
    JMP __CxxFrameHandler3
lrcMeshPackingHandler0069f3e8 ENDP
.SAFESEH lrcMeshPackingHandler0069f3e8
END
