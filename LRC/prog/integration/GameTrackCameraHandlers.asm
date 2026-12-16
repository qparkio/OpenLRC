; Source ownership trampolines for the recovered camera frames.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcTrackCameraInfo006edd6c:BYTE
EXTERN lrcTrackCameraInfo006e79cc:BYTE
EXTERN lrcTrackCameraInfo006e84d8:BYTE
EXTERN lrcTrackCameraInfo006f05d0:BYTE
.code
lrcTrackCameraHandler006edd6c PROC
    MOV EAX, OFFSET lrcTrackCameraInfo006edd6c
    JMP __CxxFrameHandler3
lrcTrackCameraHandler006edd6c ENDP
.SAFESEH lrcTrackCameraHandler006edd6c
lrcTrackCameraHandler006e79cc PROC
    MOV EAX, OFFSET lrcTrackCameraInfo006e79cc
    JMP __CxxFrameHandler3
lrcTrackCameraHandler006e79cc ENDP
.SAFESEH lrcTrackCameraHandler006e79cc
lrcTrackCameraHandler006e84d8 PROC
    MOV EAX, OFFSET lrcTrackCameraInfo006e84d8
    JMP __CxxFrameHandler3
lrcTrackCameraHandler006e84d8 ENDP
.SAFESEH lrcTrackCameraHandler006e84d8
lrcTrackCameraHandler006f05d0 PROC
    MOV EAX, OFFSET lrcTrackCameraInfo006f05d0
    JMP __CxxFrameHandler3
lrcTrackCameraHandler006f05d0 ENDP
.SAFESEH lrcTrackCameraHandler006f05d0
END
