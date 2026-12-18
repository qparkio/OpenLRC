#pragma once
struct lua_State;
int RegisterRaceTiler(lua_State*);
void BeginNetworkRaceSession();
void DrawRaceDriverLabels(bool includeCurrent);
void __fastcall UpdateFixedRaceCamera(void*, void*, float);
extern "C" {
void lrcFn_004db3d4(); // original 004db3d4
void lrcFn_004061fc(); // original 004061fc
void lrcFn_00557598(); // original 00557598
void lrcFn_0055833c(); // original 0055833c
void lrcFn_0040442c(); // original 0040442c
void lrcFn_00459f0c(); // original 00459f0c
void lrcFn_00537df4(); // original 00537df4
void lrcFn_00422220(); // original 00422220
void lrcFn_004571bc(); // original 004571bc
void lrcFn_0045754c(); // original 0045754c
void lrcFn_00457950(); // original 00457950
void lrcFn_00459128(); // original 00459128
void lrcFn_00458398(); // original 00458398
void lrcFn_0046af44(); // original 0046af44
void lrcFn_00492ed8(); // original 00492ed8
void lrcFn_00491630(); // original 00491630
void lrcFn_004b5888(); // original 004b5888
void lrcFn_004b73b8(); // original 004b73b8
void lrcFn_004c27d0(); // original 004c27d0
void lrcFn_00474448(); // original 00474448
void lrcFn_00454e00(); // original 00454e00
void lrcFn_0046ca38(); // original 0046ca38
extern void* lrcVt_00901a00[];
extern void* lrcVt_00901a2c[];
extern void* lrcVt_00901a58[];
extern void* lrcVt_00901a7c[];
extern void* lrcVt_009bc038[];
extern void* lrcVt_009bc3d4[];
extern void* lrcVt_009bc3e0[];
extern void* lrcVt_009bc3f8[];
extern void* lrcVt_009bc410[];
extern void* lrcVt_009bc440[];
extern void* lrcVt_009bc4c0[];
extern void* lrcVt_009bc694[];
extern void* lrcVt_009bc780[];
extern void* lrcVt_009be070[];
extern void* lrcVt_009becb0[];
extern void* lrcVt_009beccc[];
extern void* lrcVt_009becd0[];
extern void* lrcVt_009bed20[];
extern void* lrcVt_009bf120[];
extern void* lrcVt_009bf800[];
extern void* lrcVt_009c1068[];
extern void* lrcVt_009c1108[];
extern void* lrcVt_009c1150[];
extern void* lrcVt_009c1158[];
extern void* lrcVt_009c6160[];
extern void* lrcVt_009c6b88[];
extern void* lrcVt_009c6b9c[];
extern void* lrcVt_009c72e0[];
extern void* lrcVt_009c72f8[];
extern void* lrcVt_009c7370[];
extern void* lrcVt_009c7714[];
extern void* lrcVt_009c7730[];
extern void* lrcVt_009c7d60[];
extern void* lrcVt_009c9388[];
extern void* lrcVt_009c93a4[];
extern void* lrcVt_009c93d8[];
extern void* lrcVt_009c9460[];
extern void* lrcVt_009c9520[];
extern void* lrcVt_009c9600[];
extern void* lrcVt_009c96e0[];
extern void* lrcVt_009c97c0[];
extern void* lrcVt_009c97c8[];
extern void* lrcVt_009c97d0[];
extern void* lrcVt_009c97e0[];
extern void* lrcVt_009c9818[];
extern void* lrcVt_009cb3b0[];
extern void* lrcVt_009cb414[];
extern void* lrcVt_009cb44c[];
extern void* lrcVt_009cb484[];
extern void* lrcVt_009cb4bc[];
extern void* lrcVt_009cb4f4[];
extern void* lrcVt_009cb52c[];
extern void* lrcVt_009cb564[];
extern void* lrcVt_009cb59c[];
extern void* lrcVt_009cb5d4[];
extern void* lrcVt_009cb60c[];
extern void* lrcVt_009cb644[];
extern void* lrcVt_009d08a0[];
extern void* lrcVt_009d11b0[];
extern void* lrcVt_009d11b4[];
extern void* lrcVt_009d28c8[];
extern void* lrcVt_009d32f8[];
extern void* lrcVt_009d3330[];
extern void* lrcVt_009d3338[];
extern void* lrcVt_009d6218[];
extern void* lrcVt_009d6228[];
extern void* lrcVt_009d78f0[];
extern void* lrcVt_009d78f8[];
extern void* lrcVt_009d7900[];
extern void* lrcVt_009d7908[];
extern void* lrcVt_009d7910[];
extern void* lrcVt_009d85e0[];
extern void* lrcVt_009d861c[];
extern void* lrcVt_009d8638[];
extern void* lrcVt_009dc400[];
extern void* lrcVt_009dc4e0[];
extern void* lrcVt_009dc5c0[];
extern void* lrcVt_009dc6a0[];
extern void* lrcVt_009dc6b0[];
extern void* lrcVt_009e2d90[];
extern void* lrcVt_009e5500[];
extern void* lrcVt_009e7a20[];
extern void* lrcVt_009e7a40[];
extern void* lrcVt_009e7ac0[];
extern void* lrcVt_009e7ac4[];
extern void* lrcVt_009e7b00[];
extern void* lrcVt_009e7ba0[];
extern void* lrcVt_009e7c20[];
extern void* lrcVt_009e7c40[];
extern void* lrcVt_009e7c60[];
extern void* lrcVt_009e7ce0[];
extern void* lrcVt_009e7d60[];
extern void* lrcVt_009e7de0[];
extern void* lrcVt_009e7e60[];
extern void* lrcVt_009eb590[];
extern void* lrcVt_009eb5c0[];
extern void* lrcVt_009eb720[];
extern void* lrcVt_009ec4a0[];
extern void* lrcVt_009ed9c0[];
extern void* lrcVt_009eda20[];
extern void* lrcVt_009f95e8[];
extern void* lrcVt_009f9620[];
extern void* lrcVt_009fa3b0[];
extern void* lrcVt_009fdc80[];
extern void* lrcVt_00a02dd8[];
extern void* lrcVt_00a02ddc[];
extern void* lrcVt_00a0fabc[];
extern void* lrcVt_00a0faec[];
extern void* lrcVt_00a0fb1c[];
extern void* lrcVt_00a0fb4c[];
extern void* lrcVt_00a0fb94[];
extern void* lrcVt_00a13208[];
extern void* lrcVt_00a13220[];
extern void* lrcVt_00a132e8[];
extern void* lrcVt_00a13c88[];
extern void* lrcVt_00a13c98[];
extern void* lrcVt_00a13ce0[];
extern void* lrcVt_00a13d60[];
extern void* lrcVt_00a13dc0[];
extern void* lrcVt_00a13e40[];
extern void* lrcVt_00a13ec0[];
extern void* lrcVt_00a13f40[];
extern void* lrcVt_00a13f80[];
extern void* lrcVt_00a14000[];
extern void* lrcVt_00a1f09c[];
extern void* lrcVt_00a1fc80[];
extern void* lrcVt_00a20290[];
extern void* lrcVt_00a202c0[];
extern void* lrcVt_00a20d60[];
extern void* lrcVt_00a21140[];
extern void* lrcVt_00a213c0[];
extern void* lrcVt_00a214a0[];
extern void* lrcVt_00a21a18[];
extern void* lrcVt_00a21a20[];
extern void* lrcVt_00a21a34[];
extern void* lrcVt_00a21a48[];
extern void* lrcVt_00a21f1c[];
extern void* lrcVt_00a21f20[];
extern void* lrcVt_00a23318[];
}
