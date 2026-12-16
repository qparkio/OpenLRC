; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcSceneFlareInfo0069fb1c:BYTE
EXTERN lrcSceneFlareInfo006a0564:BYTE
EXTERN lrcSceneFlareInfo006a08c8:BYTE
EXTERN lrcSceneFlareInfo006a1544:BYTE
EXTERN lrcSceneFlareInfo006a1fd4:BYTE
.code
lrcSceneFlareHandler0069fb1c PROC
    MOV EAX, OFFSET lrcSceneFlareInfo0069fb1c
    JMP __CxxFrameHandler3
lrcSceneFlareHandler0069fb1c ENDP
.SAFESEH lrcSceneFlareHandler0069fb1c
lrcSceneFlareHandler006a0564 PROC
    MOV EAX, OFFSET lrcSceneFlareInfo006a0564
    JMP __CxxFrameHandler3
lrcSceneFlareHandler006a0564 ENDP
.SAFESEH lrcSceneFlareHandler006a0564
lrcSceneFlareHandler006a08c8 PROC
    MOV EAX, OFFSET lrcSceneFlareInfo006a08c8
    JMP __CxxFrameHandler3
lrcSceneFlareHandler006a08c8 ENDP
.SAFESEH lrcSceneFlareHandler006a08c8
lrcSceneFlareHandler006a1544 PROC
    MOV EAX, OFFSET lrcSceneFlareInfo006a1544
    JMP __CxxFrameHandler3
lrcSceneFlareHandler006a1544 ENDP
.SAFESEH lrcSceneFlareHandler006a1544
lrcSceneFlareHandler006a1fd4 PROC
    MOV EAX, OFFSET lrcSceneFlareInfo006a1fd4
    JMP __CxxFrameHandler3
lrcSceneFlareHandler006a1fd4 ENDP
.SAFESEH lrcSceneFlareHandler006a1fd4
END
