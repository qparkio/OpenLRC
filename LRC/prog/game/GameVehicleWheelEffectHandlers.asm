; Compiled source trampolines; no pointer into the original executable.
.386
.model flat, C
option casemap:none
EXTERN __CxxFrameHandler3:PROC
EXTERN lrcVehicleWheelEffectInfo004c9e50:BYTE
.code
lrcVehicleWheelEffectHandler004c9e50 PROC
    MOV EAX, OFFSET lrcVehicleWheelEffectInfo004c9e50
    JMP __CxxFrameHandler3
lrcVehicleWheelEffectHandler004c9e50 ENDP
.SAFESEH lrcVehicleWheelEffectHandler004c9e50
END
