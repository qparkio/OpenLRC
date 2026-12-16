#pragma once
namespace lrc::game {
//007abdb8 calls the actual ACOS algorithm. The old Engine dispatch label
//AsinDouble disagrees with the original tiny-x and +/-1 branches.
double __cdecl NativeGameAcosDouble(double); //native argument8 bytes; RET0/liveST0
float __cdecl NativeGameAcosFloat(float); //007abd68,argument4 bytes;RET0/liveST0
float __cdecl NativeGamePowFloat007abf20(float,float); //original CPU-selected powf
}
