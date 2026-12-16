; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcFrameCaptureInfo0068f204:BYTE
EXTERN lrcFrameCaptureInfo0068f950:BYTE
.code
lrcFrameCaptureHandler0068f204 PROC
    MOV EAX, OFFSET lrcFrameCaptureInfo0068f204
    JMP __CxxFrameHandler3
lrcFrameCaptureHandler0068f204 ENDP
.SAFESEH lrcFrameCaptureHandler0068f204
lrcFrameCaptureHandler0068f950 PROC
    MOV EAX, OFFSET lrcFrameCaptureInfo0068f950
    JMP __CxxFrameHandler3
lrcFrameCaptureHandler0068f950 ENDP
.SAFESEH lrcFrameCaptureHandler0068f950
END
