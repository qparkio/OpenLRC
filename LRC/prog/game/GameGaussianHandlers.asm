; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcGaussianInfo00659f54:BYTE
EXTERN lrcGaussianInfo0065a354:BYTE
.code
lrcGaussianHandler00659f54 PROC
    MOV EAX, OFFSET lrcGaussianInfo00659f54
    JMP __CxxFrameHandler3
lrcGaussianHandler00659f54 ENDP
.SAFESEH lrcGaussianHandler00659f54
lrcGaussianHandler0065a354 PROC
    MOV EAX, OFFSET lrcGaussianInfo0065a354
    JMP __CxxFrameHandler3
lrcGaussianHandler0065a354 ENDP
.SAFESEH lrcGaussianHandler0065a354
END
