; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcVehicleEngineSoundInfo0045d094:BYTE
EXTERN lrcVehicleEngineSoundInfo0045d3b0:BYTE
EXTERN lrcVehicleEngineSoundInfo0045d740:BYTE
.code
lrcVehicleEngineSoundHandler0045d094 PROC
    MOV EAX, OFFSET lrcVehicleEngineSoundInfo0045d094
    JMP __CxxFrameHandler3
lrcVehicleEngineSoundHandler0045d094 ENDP
.SAFESEH lrcVehicleEngineSoundHandler0045d094
lrcVehicleEngineSoundHandler0045d3b0 PROC
    MOV EAX, OFFSET lrcVehicleEngineSoundInfo0045d3b0
    JMP __CxxFrameHandler3
lrcVehicleEngineSoundHandler0045d3b0 ENDP
.SAFESEH lrcVehicleEngineSoundHandler0045d3b0
lrcVehicleEngineSoundHandler0045d740 PROC
    MOV EAX, OFFSET lrcVehicleEngineSoundInfo0045d740
    JMP __CxxFrameHandler3
lrcVehicleEngineSoundHandler0045d740 ENDP
.SAFESEH lrcVehicleEngineSoundHandler0045d740
END
