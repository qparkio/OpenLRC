; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcSceneFileOwnerInfo006d62a0:BYTE
EXTERN lrcSceneFileOwnerInfo006d6634:BYTE
EXTERN lrcSceneFileOwnerInfo006d6d18:BYTE
EXTERN lrcSceneFileOwnerInfo006d6e80:BYTE
EXTERN lrcSceneFileOwnerInfo006d7308:BYTE
EXTERN lrcSceneFileOwnerInfo006d81d8:BYTE
.code
lrcSceneFileOwnerHandler006d62a0 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d62a0
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d62a0 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d62a0
lrcSceneFileOwnerHandler006d6634 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d6634
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d6634 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d6634
lrcSceneFileOwnerHandler006d6d18 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d6d18
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d6d18 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d6d18
lrcSceneFileOwnerHandler006d6e80 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d6e80
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d6e80 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d6e80
lrcSceneFileOwnerHandler006d7308 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d7308
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d7308 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d7308
lrcSceneFileOwnerHandler006d81d8 PROC
    MOV EAX, OFFSET lrcSceneFileOwnerInfo006d81d8
    JMP __CxxFrameHandler3
lrcSceneFileOwnerHandler006d81d8 ENDP
.SAFESEH lrcSceneFileOwnerHandler006d81d8
END
