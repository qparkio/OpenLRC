#include "game/GameVehiclePhysicalSolver.h"
#include "game/GameVehicleFactoryGeometry.h"
#include "game/GameVehiclePhysicalLoader.h"
#include "game/GameVehicleFactoryParameters.h"
#include "game/GameVehiclePhysicalDisplay.h"
#include "game/GameVehiclePhysicalDamage.h"
#include "game/GameVehicleFactoryEffects.h"
#include "game/GameVehicleFlareRenderer.h"
#include "game/GameVehiclePhysicalUpdate.h"
#include "game/GameVehiclePhysicalImpact.h"
#include "game/GameVehiclePhysicalAudio.h"
#include "game/GameVehiclePhysicalFrame.h"
#include "game/GameVehiclePhysicalInertia.h"
#include "game/GameVehiclePhysicalNativeEntries.h"
#include "game/GameVehiclePhysicalStep.h"
#include "game/GameVehicleFactoryPreparation.h"
// x86 race routines for the Win32 build. The register and stack layout
// follows the calling conventions of the surrounding engine adapters.
#include "game/GameVehiclePhysicalCallbacks.h"
#include "integration/GameState.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "RaceConstants.h"
#include "RaceRuntime.h"
// Frames without an FS:[0] registration reserve a zero handler slot.
// The disabled SEH prologues must still consume one word on the stack.
#include <stdexcept>
#include <string>
#include <cstdint>
#include <algorithm>
#include <iterator>

struct lua_State;

extern "C" {
void lrcTarget_00646b18();
void lrcTarget_006942b8();
void lrcTarget_004eb040();
void lrcTarget_004010c0();
void lrcTarget_004010c4();
void lrcTarget_00410824();
void lrcTarget_004108a0();
void lrcTarget_00412080();
void lrcTarget_00412d64();
void lrcTarget_00414c90();
void lrcTarget_0041aa5c();
void lrcTarget_0041b278();
void lrcTarget_0041b468();
void lrcTarget_0041f99c();
void lrcTarget_00420b08();
void lrcTarget_00421bb8();
void lrcTarget_00421d80();
void lrcTarget_00421efc();
void lrcTarget_004220bc();
void lrcTarget_004221b0();
void lrcTarget_004231ec();
void lrcTarget_0042320c();
void lrcTarget_004235a0();
void lrcTarget_00423708();
void lrcTarget_00423fd0();
void lrcTarget_004278d4();
void lrcTarget_004278f4();
void lrcTarget_00427a54();
void lrcTarget_00427a5c();
void lrcTarget_00427ba8();
void lrcTarget_00427c6c();
void lrcTarget_00427ca8();
void lrcTarget_00427d94();
void lrcTarget_00427ec4();
void lrcTarget_00427f98();
void lrcTarget_00428034();
void lrcTarget_00428140();
void lrcTarget_004287d8();
void lrcTarget_0042883c();
void lrcTarget_00428fa8();
void lrcTarget_00429070();
void lrcTarget_00429360();
void lrcTarget_00429a50();
void lrcTarget_0042a128();
void lrcTarget_0042a23c();
void lrcTarget_0042a460();
void lrcTarget_0042a490();
void lrcTarget_0042a5b0();
void lrcTarget_0042a6fc();
void lrcTarget_0042a74c();
void lrcTarget_0042a7d0();
void lrcTarget_0042ac34();
void lrcTarget_0042aec4();
void lrcTarget_0042b210();
void lrcTarget_0042b9b0();
void lrcTarget_0042e6dc();
void lrcTarget_0042f2f4();
void lrcTarget_0042f30c();
void lrcTarget_00431548();
void lrcTarget_00431568();
void lrcTarget_004315d0();
void lrcTarget_004350c8();
void lrcTarget_00435520();
void lrcTarget_004357bc();
void lrcTarget_00437e0c();
void lrcTarget_004398b4();
void lrcTarget_00439cac();
void lrcTarget_0043d020();
void lrcTarget_0043d6f4();
void lrcTarget_0043d70c();
void lrcTarget_0043d78c();
void lrcTarget_004519f8();
void lrcTarget_00453994();
void lrcTarget_004566d0();
void lrcTarget_00456e84();
void lrcTarget_004570d0();
void lrcTarget_00458340();
void lrcTarget_0045f510();
void lrcTarget_0046158c();
void lrcTarget_00467c2c();
void lrcTarget_00467e54();
void lrcTarget_0046808c();
void lrcTarget_0046860c();
void lrcTarget_0046879c();
void lrcTarget_00468d98();
void lrcTarget_00468dd4();
void lrcTarget_00469864();
void lrcTarget_00469cbc();
void lrcTarget_0046ac2c();
void lrcTarget_0046ea64();
void lrcTarget_00472060();
void lrcTarget_00472084();
void lrcTarget_004720a8();
void lrcTarget_004720b8();
void lrcTarget_0047281c();
void lrcTarget_00472968();
void lrcTarget_0047586c();
void lrcTarget_00483e0c();
void lrcTarget_004844fc();
void lrcTarget_00487390();
void lrcTarget_0048796c();
void lrcTarget_00487bc4();
void lrcTarget_00487be0();
void lrcTarget_0048f184();
void lrcTarget_0048f1f8();
void lrcTarget_0048fd6c();
void lrcTarget_0048fd74();
void lrcTarget_0048fda8();
void lrcTarget_0048fe68();
void lrcTarget_00490f4c();
void lrcTarget_00492c00();
void lrcTarget_00492c8c();
void lrcTarget_00492d58();
void lrcTarget_00492ed0();
void lrcTarget_00493fac();
void lrcTarget_0049627c();
void lrcTarget_0049ce60();
void lrcTarget_0049d140();
void lrcTarget_0049d194();
void lrcTarget_0049dc14();
void lrcTarget_0049feb0();
void lrcTarget_004a20d4();
void lrcTarget_004a20ec();
void lrcTarget_004a210c();
void lrcTarget_004a73f0();
void lrcTarget_004a7868();
void lrcTarget_004b5878();
void lrcTarget_004c57c8();
void lrcTarget_004c69d8();
void lrcTarget_004c72e8();
void lrcTarget_004c745c();
void lrcTarget_004c7488();
void lrcTarget_004cc6fc();
void lrcTarget_004cc8b8();
void lrcTarget_004d07e4();
void lrcTarget_004d1554();
void lrcTarget_004d1d64();
void lrcTarget_004d23d0();
void lrcTarget_004dab18();
void lrcTarget_004dad24();
void lrcTarget_004dad2c();
void lrcTarget_004dae18();
void lrcTarget_004dd240();
void lrcTarget_004de924();
void lrcTarget_004deaac();
void lrcTarget_004deb74();
void lrcTarget_004debe4();
void lrcTarget_004df670();
void lrcTarget_004df690();
void lrcTarget_004df930();
void lrcTarget_004dfb58();
void lrcTarget_004dfb90();
void lrcTarget_004dfdb4();
void lrcTarget_004e1b38();
void lrcTarget_004e2e14();
void lrcTarget_004ebe34();
void lrcTarget_004f4b44();
void lrcTarget_004f4fb8();
void lrcTarget_004f51b4();
void lrcTarget_004f5504();
void lrcTarget_004f5598();
void lrcTarget_004f5c18();
void lrcTarget_004f5f08();
void lrcTarget_004f72c8();
void lrcTarget_004f73a0();
void lrcTarget_004f7e08();
void lrcTarget_004fb24c();
void lrcTarget_004fba34();
void lrcTarget_004fba80();
void lrcTarget_004ff458();
void lrcTarget_0050139c();
void lrcTarget_005015a0();
void lrcTarget_00501b54();
void lrcTarget_00502224();
void lrcTarget_00502d48();
void lrcTarget_005039a4();
void lrcTarget_0050d2bc();
void lrcTarget_00510d50();
void lrcTarget_00516b00();
void lrcTarget_00516cc4();
void lrcTarget_005181e8();
void lrcTarget_0051fbb8();
void lrcTarget_0051fe50();
void lrcTarget_00520100();
void lrcTarget_00521a44();
void lrcTarget_00521efc();
void lrcTarget_00521fb8();
void lrcTarget_00525288();
void lrcTarget_0052c1f0();
void lrcTarget_0052c234();
void lrcTarget_0052c34c();
void lrcTarget_0052c640();
void lrcTarget_0052c788();
void lrcTarget_005307f0();
void lrcTarget_005307f8();
void lrcTarget_00530a34();
void lrcTarget_00530a98();
void lrcTarget_00530afc();
void lrcTarget_005347f4();
void lrcTarget_00536e60();
void lrcTarget_00536e6c();
void lrcTarget_005376c8();
void lrcTarget_00538720();
void lrcTarget_0053e624();
void lrcTarget_0053e804();
void lrcTarget_0053ed04();
void lrcTarget_0053f0b8();
void lrcTarget_0053f1f0();
void lrcTarget_0053f270();
void lrcTarget_0053f294();
void lrcTarget_0053f2c0();
void lrcTarget_00540570();
void lrcTarget_00540eb0();
void lrcTarget_0054189c();
void lrcTarget_00541ae8();
void lrcTarget_00542c5c();
void lrcTarget_0055fb58();
void lrcTarget_005602c0();
void lrcTarget_00561d24();
void lrcTarget_00565840();
void lrcTarget_005666c4();
void lrcTarget_00570cdc();
void lrcTarget_005a35a0();
void lrcTarget_005a35d4();
void lrcTarget_005c05c4();
void lrcTarget_005c9dfc();
void lrcTarget_005cb254();
void lrcTarget_005cd3e0();
void lrcTarget_005cd408();
void lrcTarget_005cdb20();
void lrcTarget_005cdb28();
void lrcTarget_005cddbc();
void lrcTarget_005cddc4();
void lrcTarget_005cefc0();
void lrcTarget_005cf650();
void lrcTarget_005cf734();
void lrcTarget_005cfd38();
void lrcTarget_005de238();
void lrcTarget_0060b094();
void lrcTarget_0060cfa8();
void lrcTarget_006122e8();
void lrcTarget_00614b30();
void lrcTarget_00622f0c();
void lrcTarget_00622f18();
void lrcTarget_00647054();
void lrcTarget_00647074();
void lrcTarget_00647178();
void lrcTarget_006471fc();
void lrcTarget_00647220();
void lrcTarget_00647228();
void lrcTarget_00647230();
void lrcTarget_00647254();
void lrcTarget_006479b0();
void lrcTarget_00647a18();
void lrcTarget_00647b9c();
void lrcTarget_00647d78();
void lrcTarget_00647e68();
void lrcTarget_00647fe0();
void lrcTarget_00648d08();
void lrcTarget_0064c0e0();
void lrcTarget_0064c1c4();
void lrcTarget_0064c1d0();
void lrcTarget_0064c1dc();
void lrcTarget_0064c2d4();
void lrcTarget_0064c4a8();
void lrcTarget_0064c4c4();
void lrcTarget_0064ce08();
void lrcTarget_0064d138();
void lrcTarget_0064d7ec();
void lrcTarget_0064f030();
void lrcTarget_0064f068();
void lrcTarget_0064f08c();
void lrcTarget_0064f134();
void lrcTarget_0064f160();
void lrcTarget_0064f170();
void lrcTarget_0064f180();
void lrcTarget_0064f188();
void lrcTarget_0064f364();
void lrcTarget_0064f3c0();
void lrcTarget_0064f3d0();
void lrcTarget_0064f3d8();
void lrcTarget_0064fc1c();
void lrcTarget_0064fdc8();
void lrcTarget_0064fee8();
void lrcTarget_00650058();
void lrcTarget_0065054c();
void lrcTarget_00650614();
void lrcTarget_0065062c();
void lrcTarget_00650660();
void lrcTarget_00650808();
void lrcTarget_0065081c();
void lrcTarget_00650dd4();
void lrcTarget_00650ef4();
void lrcTarget_00651b1c();
void lrcTarget_00651d08();
void lrcTarget_00652224();
void lrcTarget_006522b4();
void lrcTarget_006523f4();
void lrcTarget_00652410();
void lrcTarget_00652468();
void lrcTarget_0065249c();
void lrcTarget_006524cc();
void lrcTarget_006524e0();
void lrcTarget_00652630();
void lrcTarget_0065286c();
void lrcTarget_006529d4();
void lrcTarget_00652ad8();
void lrcTarget_00654914();
void lrcTarget_00654d04();
void lrcTarget_00655468();
void lrcTarget_0065569c();
void lrcTarget_0065719c();
void lrcTarget_006571b8();
void lrcTarget_006571f8();
void lrcTarget_006586d4();
void lrcTarget_006588b0();
void lrcTarget_006589e0();
void lrcTarget_00658a14();
void lrcTarget_00658bb4();
void lrcTarget_006594d8();
void lrcTarget_00659520();
void lrcTarget_00659584();
void lrcTarget_006595b8();
void lrcTarget_00659864();
void lrcTarget_0065998c();
void lrcTarget_00659eb0();
void lrcTarget_00659f54();
void lrcTarget_0065a008();
void lrcTarget_0065a118();
void lrcTarget_0065a354();
void lrcTarget_0065c6a4();
void lrcTarget_0065cbb0();
void lrcTarget_00661238();
void lrcTarget_00661f60();
void lrcTarget_0066314c();
void lrcTarget_00664f9c();
void lrcTarget_00665e04();
void lrcTarget_006660f4();
void lrcTarget_006660fc();
void lrcTarget_00666110();
void lrcTarget_00666198();
void lrcTarget_00667108();
void lrcTarget_00667234();
void lrcTarget_00667240();
void lrcTarget_006672a4();
void lrcTarget_00667554();
void lrcTarget_006683cc();
void lrcTarget_0066a544();
void lrcTarget_0066a574();
void lrcTarget_0066a5e4();
void lrcTarget_0066a698();
void lrcTarget_0066a700();
void lrcTarget_0066a714();
void lrcTarget_0066a88c();
void lrcTarget_0066af2c();
void lrcTarget_0066b664();
void lrcTarget_0066ca3c();
void lrcTarget_0066d4d4();
void lrcTarget_0066d688();
void lrcTarget_0066d7a8();
void lrcTarget_0066d81c();
void lrcTarget_0066d980();
void lrcTarget_0066e1fc();
void lrcTarget_0066e2a0();
void lrcTarget_0066fa48();
void lrcTarget_00671f04();
void lrcTarget_0067b220();
void lrcTarget_0067d06c();
void lrcTarget_0067df00();
void lrcTarget_00680464();
void lrcTarget_006806e4();
void lrcTarget_00680a04();
void lrcTarget_00680a1c();
void lrcTarget_00680b7c();
void lrcTarget_006812cc();
void lrcTarget_00681440();
void lrcTarget_0068155c();
void lrcTarget_00681680();
void lrcTarget_006817b8();
void lrcTarget_006818dc();
void lrcTarget_00681a1c();
void lrcTarget_00681b54();
void lrcTarget_00681c78();
void lrcTarget_00681d94();
void lrcTarget_00681eb0();
void lrcTarget_00684e80();
void lrcTarget_00686c5c();
void lrcTarget_00686c78();
void lrcTarget_00686cb0();
void lrcTarget_00686d04();
void lrcTarget_00686d20();
void lrcTarget_00686f54();
void lrcTarget_00686f7c();
void lrcTarget_00686fc4();
void lrcTarget_00686ff4();
void lrcTarget_00687028();
void lrcTarget_00687058();
void lrcTarget_00687098();
void lrcTarget_006870f0();
void lrcTarget_00687154();
void lrcTarget_006871c4();
void lrcTarget_0068721c();
void lrcTarget_00687278();
void lrcTarget_006873e0();
void lrcTarget_0068744c();
void lrcTarget_006874b8();
void lrcTarget_00687524();
void lrcTarget_00687598();
void lrcTarget_0068763c();
void lrcTarget_006876fc();
void lrcTarget_006877cc();
void lrcTarget_0068788c();
void lrcTarget_00687918();
void lrcTarget_00687a7c();
void lrcTarget_00687b18();
void lrcTarget_00687b98();
void lrcTarget_00687c18();
void lrcTarget_00687c98();
void lrcTarget_00687d28();
void lrcTarget_00687da4();
void lrcTarget_0068ca80();
void lrcTarget_0068dfb4();
void lrcTarget_00693488();
void lrcTarget_006934c4();
void lrcTarget_006934cc();
void lrcTarget_006934dc();
void lrcTarget_006934e8();
void lrcTarget_006934f4();
void lrcTarget_006935c8();
void lrcTarget_00694ca0();
void lrcTarget_00697064();
void lrcTarget_006971d4();
void lrcTarget_00697244();
void lrcTarget_00697278();
void lrcTarget_00697dcc();
void lrcTarget_0069842c();
void lrcTarget_00698440();
void lrcTarget_00698448();
void lrcTarget_006984a8();
void lrcTarget_006984c8();
void lrcTarget_006984e8();
void lrcTarget_00698508();
void lrcTarget_00698578();
void lrcTarget_00698968();
void lrcTarget_00698c88();
void lrcTarget_0069900c();
void lrcTarget_0069a740();
void lrcTarget_0069a968();
void lrcTarget_0069adc4();
void lrcTarget_0069ae14();
void lrcTarget_0069af88();
void lrcTarget_0069b148();
void lrcTarget_0069b394();
void lrcTarget_0069b4cc();
void lrcTarget_0069cea8();
void lrcTarget_0069d794();
void lrcTarget_0069e060();
void lrcTarget_0069e288();
void lrcTarget_0069e714();
void lrcTarget_0069e7f8();
void lrcTarget_0069f48c();
void lrcTarget_0069fb1c();
void lrcTarget_0069fcd0();
void lrcTarget_006a0564();
void lrcTarget_006a062c();
void lrcTarget_006a0688();
void lrcTarget_006a088c();
void lrcTarget_006a08c8();
void lrcTarget_006a1544();
void lrcTarget_006a1fd4();
void lrcTarget_006a31f8();
void lrcTarget_006a5824();
void lrcTarget_006a8680();
void lrcTarget_006a86bc();
void lrcTarget_006a8710();
void lrcTarget_006a87b0();
void lrcTarget_006a880c();
void lrcTarget_006a8900();
void lrcTarget_006a8920();
void lrcTarget_006a8d64();
void lrcTarget_006a8e08();
void lrcTarget_006a8f68();
void lrcTarget_006a9984();
void lrcTarget_006a9c58();
void lrcTarget_006aac80();
void lrcTarget_006aac88();
void lrcTarget_006ab704();
void lrcTarget_006ab8f0();
void lrcTarget_006abe94();
void lrcTarget_006ac0ac();
void lrcTarget_006ac21c();
void lrcTarget_006ac278();
void lrcTarget_006ae418();
void lrcTarget_006ae428();
void lrcTarget_006ae4bc();
void lrcTarget_006ae4e4();
void lrcTarget_006ae650();
void lrcTarget_006ae66c();
void lrcTarget_006ae8b8();
void lrcTarget_006b0078();
void lrcTarget_006b0594();
void lrcTarget_006b05ac();
void lrcTarget_006b0658();
void lrcTarget_006b06b4();
void lrcTarget_006b16cc();
void lrcTarget_006b1c3c();
void lrcTarget_006b3358();
void lrcTarget_006b3ff8();
void lrcTarget_006b504c();
void lrcTarget_006b5cd0();
void lrcTarget_006b5d18();
void lrcTarget_006b6064();
void lrcTarget_006b68d8();
void lrcTarget_006b6b00();
void lrcTarget_006b6d28();
void lrcTarget_006b6e2c();
void lrcTarget_006b6fb0();
void lrcTarget_006b715c();
void lrcTarget_006b7234();
void lrcTarget_006c03bc();
void lrcTarget_006c03d0();
void lrcTarget_006c03d8();
void lrcTarget_006c05e0();
void lrcTarget_006c0620();
void lrcTarget_006c1d4c();
void lrcTarget_006d127c();
void lrcTarget_006d22d8();
void lrcTarget_006d6280();
void lrcTarget_006d62a0();
void lrcTarget_006d6634();
void lrcTarget_006d6ad0();
void lrcTarget_006d6b20();
void lrcTarget_006d6cac();
void lrcTarget_006d6d18();
void lrcTarget_006d6e80();
void lrcTarget_006d6f88();
void lrcTarget_006d72d4();
void lrcTarget_006d7308();
void lrcTarget_006d81d8();
void lrcTarget_006d85b8();
void lrcTarget_006df4d0();
void lrcTarget_006dfa14();
void lrcTarget_006dfa3c();
void lrcTarget_006dfb6c();
void lrcTarget_006dfbb0();
void lrcTarget_006e00c4();
void lrcTarget_006e02ac();
void lrcTarget_006e040c();
void lrcTarget_006e0470();
void lrcTarget_006f1594();
void lrcTarget_006f9d34();
void lrcTarget_006fa74c();
void lrcTarget_006fa954();
void lrcTarget_006fac10();
void lrcTarget_0070f64c();
void lrcTarget_00710194();
void lrcTarget_00710a58();
void lrcTarget_00711754();
void lrcTarget_00711a8c();
void lrcTarget_00711c20();
void lrcTarget_00713150();
void lrcTarget_00714d50();
void lrcTarget_0071bb98();
void lrcTarget_0071bbb8();
void lrcTarget_0071bc94();
void lrcTarget_0071bd30();
void lrcTarget_0071bef0();
void lrcTarget_0071bf58();
void lrcTarget_0071c008();
void lrcTarget_0071c1e4();
void lrcTarget_0071c22c();
void lrcTarget_0071c254();
void lrcTarget_0071c2d4();
void lrcTarget_0071cb0c();
void lrcTarget_0071d388();
void lrcTarget_0071e010();
void lrcTarget_0071e020();
void lrcTarget_0071e17c();
void lrcTarget_0071e20c();
void lrcTarget_0071e3d8();
void lrcTarget_0071e580();
void lrcTarget_0071e5ac();
void lrcTarget_0071e5f8();
void lrcTarget_0071e724();
void lrcTarget_0071e898();
void lrcTarget_0071ed8c();
void lrcTarget_0071ee3c();
void lrcTarget_0071eed4();
void lrcTarget_0071eee4();
void lrcTarget_0071f5b0();
void lrcTarget_00770e14();
void lrcTarget_00772858();
void lrcTarget_00794774();
void lrcTarget_00794804();
void lrcTarget_00795a68();
void lrcTarget_00795b54();
void lrcTarget_00795be0();
void lrcTarget_00795c9c();
void lrcTarget_00795cc4();
void lrcTarget_00797328();
void lrcTarget_00797620();
void lrcTarget_00797f8c();
void lrcTarget_00798168();
void lrcTarget_007984dc();
void lrcTarget_007991cc();
void lrcTarget_0079999c();
void lrcTarget_0079cb54();
void lrcTarget_0079d02c();
void lrcTarget_007a0528();
void lrcTarget_007a0598();
void lrcTarget_007a09b8();
void lrcTarget_007a2ca4();
void lrcTarget_007a3260();
void lrcTarget_007a3274();
void lrcTarget_007a32c0();
void lrcTarget_007a7e74();
void lrcTarget_007bf570();
void lrcTarget_007c2fd0();
void lrcTarget_007ef7e8();
void lrcTarget_00803f64();
void lrcTarget_008076ec();
void lrcTarget_008963f4();
void lrcTarget_008a6138();
void lrcTarget_008d5024();
void lrcTarget_008d5cfc();
void lrcTarget_008d646c();
}

#pragma comment(linker, "/alternatename:_lrcTarget_006942b8=_lrcHost_006942b8@16")
#pragma comment(linker, "/include:_lrcHost_006942b8@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00646b18=@lrcHost_00646b18@4")
#pragma comment(linker, "/include:@lrcHost_00646b18@4")
#pragma comment(linker, "/alternatename:_lrcTarget_004010c0=_lrcPhysicalIgnoreThree@12")
#pragma comment(linker, "/include:_lrcPhysicalIgnoreThree@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004010c4=_lrcExp_004010c4")
#pragma comment(linker, "/include:_lrcExp_004010c4")
#pragma comment(linker, "/alternatename:_lrcTarget_00410824=?NativeUserOptions@game@lrc@@YAPAUNativeUserPreferences@@XZ")
#pragma comment(linker, "/include:?NativeUserOptions@game@lrc@@YAPAUNativeUserPreferences@@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004108a0=?writeProfile@NativeUserPreferences@@QAEXAAVDataBlock@foundation@lrc@@@Z")
#pragma comment(linker, "/include:?writeProfile@NativeUserPreferences@@QAEXAAVDataBlock@foundation@lrc@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00412080=?UpdateGameRadio@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?UpdateGameRadio@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00412d64=?GameRadioAction@game@lrc@@YIXH@Z")
#pragma comment(linker, "/include:?GameRadioAction@game@lrc@@YIXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00414c90=?StopGameAudio@game@lrc@@YIXE@Z")
#pragma comment(linker, "/include:?StopGameAudio@game@lrc@@YIXE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0041aa5c=?releaseAnyMemory@lrc_score_host@@YIXPAX@Z")
#pragma comment(linker, "/include:?releaseAnyMemory@lrc_score_host@@YIXPAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0041b278=_lrcExp_0041b278")
#pragma comment(linker, "/include:_lrcExp_0041b278")
#pragma comment(linker, "/alternatename:_lrcTarget_0041b468=?PrepareNativeVisualCopyData@GameProcessCarModelVisual@game@lrc@@QAEPAUNativeCarModelVisual@23@ABU423@@Z")
#pragma comment(linker, "/include:?PrepareNativeVisualCopyData@GameProcessCarModelVisual@game@lrc@@QAEPAUNativeCarModelVisual@23@ABU423@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0041f99c=@lrcGarageTint@16")
#pragma comment(linker, "/include:@lrcGarageTint@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00420b08=_lrcExp_00420b08")
#pragma comment(linker, "/include:_lrcExp_00420b08")
#pragma comment(linker, "/alternatename:_lrcTarget_00421bb8=_lrcExp_00421bb8")
#pragma comment(linker, "/include:_lrcExp_00421bb8")
#pragma comment(linker, "/alternatename:_lrcTarget_00421d80=_lrcExp_00421d80")
#pragma comment(linker, "/include:_lrcExp_00421d80")
#pragma comment(linker, "/alternatename:_lrcTarget_00421efc=_lrcExp_00421efc")
#pragma comment(linker, "/include:_lrcExp_00421efc")
#pragma comment(linker, "/alternatename:_lrcTarget_004220bc=_lrcExp_004220bc")
#pragma comment(linker, "/include:_lrcExp_004220bc")
#pragma comment(linker, "/alternatename:_lrcTarget_004221b0=_lrcExp_004221b0")
#pragma comment(linker, "/include:_lrcExp_004221b0")
#pragma comment(linker, "/alternatename:_lrcTarget_004231ec=_lrcExp_004231ec")
#pragma comment(linker, "/include:_lrcExp_004231ec")
#pragma comment(linker, "/alternatename:_lrcTarget_0042320c=_lrcExp_0042320c")
#pragma comment(linker, "/include:_lrcExp_0042320c")
#pragma comment(linker, "/alternatename:_lrcTarget_004235a0=_lrcExp_004235a0")
#pragma comment(linker, "/include:_lrcExp_004235a0")
#pragma comment(linker, "/alternatename:_lrcTarget_00423708=_lrcExp_00423708")
#pragma comment(linker, "/include:_lrcExp_00423708")
#pragma comment(linker, "/alternatename:_lrcTarget_00423fd0=_lrcExp_00423fd0")
#pragma comment(linker, "/include:_lrcExp_00423fd0")
#pragma comment(linker, "/alternatename:_lrcTarget_004278d4=_lrcExp_004278d4")
#pragma comment(linker, "/include:_lrcExp_004278d4")
#pragma comment(linker, "/alternatename:_lrcTarget_004278f4=_lrcExp_004278f4")
#pragma comment(linker, "/include:_lrcExp_004278f4")
#pragma comment(linker, "/alternatename:_lrcTarget_00427a54=_lrcExp_00427a54")
#pragma comment(linker, "/include:_lrcExp_00427a54")
#pragma comment(linker, "/alternatename:_lrcTarget_00427a5c=_lrcExp_00427a5c")
#pragma comment(linker, "/include:_lrcExp_00427a5c")
#pragma comment(linker, "/alternatename:_lrcTarget_00427ba8=_lrcExp_00427ba8")
#pragma comment(linker, "/include:_lrcExp_00427ba8")
#pragma comment(linker, "/alternatename:_lrcTarget_00427c6c=_lrcExp_00427c6c")
#pragma comment(linker, "/include:_lrcExp_00427c6c")
#pragma comment(linker, "/alternatename:_lrcTarget_00427ca8=_lrcExp_00427ca8")
#pragma comment(linker, "/include:_lrcExp_00427ca8")
#pragma comment(linker, "/alternatename:_lrcTarget_00427d94=_lrcExp_00427d94")
#pragma comment(linker, "/include:_lrcExp_00427d94")
#pragma comment(linker, "/alternatename:_lrcTarget_00427ec4=_lrcExp_00427ec4")
#pragma comment(linker, "/include:_lrcExp_00427ec4")
#pragma comment(linker, "/alternatename:_lrcTarget_00427f98=_lrcExp_00427f98")
#pragma comment(linker, "/include:_lrcExp_00427f98")
#pragma comment(linker, "/alternatename:_lrcTarget_00428034=_lrcExp_00428034")
#pragma comment(linker, "/include:_lrcExp_00428034")
#pragma comment(linker, "/alternatename:_lrcTarget_00428140=_lrcExp_00428140")
#pragma comment(linker, "/include:_lrcExp_00428140")
#pragma comment(linker, "/alternatename:_lrcTarget_004287d8=_lrcExp_004287d8")
#pragma comment(linker, "/include:_lrcExp_004287d8")
#pragma comment(linker, "/alternatename:_lrcTarget_0042883c=_lrcExp_0042883c")
#pragma comment(linker, "/include:_lrcExp_0042883c")
#pragma comment(linker, "/alternatename:_lrcTarget_00428fa8=_lrcExp_00428fa8")
#pragma comment(linker, "/include:_lrcExp_00428fa8")
#pragma comment(linker, "/alternatename:_lrcTarget_00429070=_lrcExp_00429070")
#pragma comment(linker, "/include:_lrcExp_00429070")
#pragma comment(linker, "/alternatename:_lrcTarget_00429360=_lrcExp_00429360")
#pragma comment(linker, "/include:_lrcExp_00429360")
#pragma comment(linker, "/alternatename:_lrcTarget_00429a50=_lrcExp_00429a50")
#pragma comment(linker, "/include:_lrcExp_00429a50")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a128=_lrcExp_0042a128")
#pragma comment(linker, "/include:_lrcExp_0042a128")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a23c=_lrcExp_0042a23c")
#pragma comment(linker, "/include:_lrcExp_0042a23c")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a460=_lrcExp_0042a460")
#pragma comment(linker, "/include:_lrcExp_0042a460")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a490=_lrcExp_0042a490")
#pragma comment(linker, "/include:_lrcExp_0042a490")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a5b0=_lrcExp_0042a5b0")
#pragma comment(linker, "/include:_lrcExp_0042a5b0")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a6fc=_lrcExp_0042a6fc")
#pragma comment(linker, "/include:_lrcExp_0042a6fc")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a74c=_lrcExp_0042a74c")
#pragma comment(linker, "/include:_lrcExp_0042a74c")
#pragma comment(linker, "/alternatename:_lrcTarget_0042a7d0=_lrcExp_0042a7d0")
#pragma comment(linker, "/include:_lrcExp_0042a7d0")
#pragma comment(linker, "/alternatename:_lrcTarget_0042ac34=_lrcExp_0042ac34")
#pragma comment(linker, "/include:_lrcExp_0042ac34")
#pragma comment(linker, "/alternatename:_lrcTarget_0042aec4=_lrcExp_0042aec4")
#pragma comment(linker, "/include:_lrcExp_0042aec4")
#pragma comment(linker, "/alternatename:_lrcTarget_0042b210=_lrcExp_0042b210")
#pragma comment(linker, "/include:_lrcExp_0042b210")
#pragma comment(linker, "/alternatename:_lrcTarget_0042b9b0=_lrcExp_0042b9b0")
#pragma comment(linker, "/include:_lrcExp_0042b9b0")
#pragma comment(linker, "/alternatename:_lrcTarget_0042e6dc=?DrawGameBackground@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?DrawGameBackground@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0042f2f4=?InitializeOnce@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?InitializeOnce@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0042f30c=?ShutdownOnce@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?ShutdownOnce@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00431548=?InitializeCreateCars@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?InitializeCreateCars@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00431568=?InitializeLatest@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?InitializeLatest@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004315d0=?ShutdownLatest@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?ShutdownLatest@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004350c8=?ShutdownRacers@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?ShutdownRacers@GameApplicationModules@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00435520=?AcceptsScene@GameApplicationBinaryDumpListener@game@lrc@@QBEIHI@Z")
#pragma comment(linker, "/include:?AcceptsScene@GameApplicationBinaryDumpListener@game@lrc@@QBEIHI@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004357bc=?DrawGameWorld@game@lrc@@YIXH@Z")
#pragma comment(linker, "/include:?DrawGameWorld@game@lrc@@YIXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00437e0c=?SaveSession@GameApplicationModules@game@lrc@@QAEXABUNativeScoreString@@@Z")
#pragma comment(linker, "/include:?SaveSession@GameApplicationModules@game@lrc@@QAEXABUNativeScoreString@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004398b4=_lrcExp_004398b4")
#pragma comment(linker, "/include:_lrcExp_004398b4")
#pragma comment(linker, "/alternatename:_lrcTarget_00439cac=@lrcUnloadGarageVinylTextures@4")
#pragma comment(linker, "/include:@lrcUnloadGarageVinylTextures@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0043d020=?WriteGameCarPathPosition@game@lrc@@YIXPAUNativeScorePath@@PAXPAUNativeScoreVector@@HM@Z")
#pragma comment(linker, "/include:?WriteGameCarPathPosition@game@lrc@@YIXPAUNativeScorePath@@PAXPAUNativeScoreVector@@HM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0043d6f4=?ReleaseGameCarPlayerPath@game@lrc@@YIXPAUNativeScorePath@@@Z")
#pragma comment(linker, "/include:?ReleaseGameCarPlayerPath@game@lrc@@YIXPAUNativeScorePath@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0043d70c=?FindGameCarPathWaypoint@game@lrc@@YIHPAUNativeCarPlayerPathRegistry@@PAXPBUNativeScoreVector@@@Z")
#pragma comment(linker, "/include:?FindGameCarPathWaypoint@game@lrc@@YIHPAUNativeCarPlayerPathRegistry@@PAXPBUNativeScoreVector@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0043d78c=?WriteGameCarCheckpointCenter@game@lrc@@YIXPAUNativeCarPlayerPathRegistry@@PAXPAUNativeScoreVector@@H@Z")
#pragma comment(linker, "/include:?WriteGameCarCheckpointCenter@game@lrc@@YIXPAUNativeCarPlayerPathRegistry@@PAXPAUNativeScoreVector@@H@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004519f8=?WriteAIPlayerTarget@game@lrc@@YIPAUNativeScoreVector@@PAUNativeAIPlayer@@PAXPAU3@ME@Z")
#pragma comment(linker, "/include:?WriteAIPlayerTarget@game@lrc@@YIPAUNativeScoreVector@@PAUNativeAIPlayer@@PAXPAU3@ME@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00453994=_lrcPhysicalIgnoreEvent")
#pragma comment(linker, "/include:_lrcPhysicalIgnoreEvent")
#pragma comment(linker, "/alternatename:_lrcTarget_004566d0=_lrcExp_004566d0")
#pragma comment(linker, "/include:_lrcExp_004566d0")
#pragma comment(linker, "/alternatename:_lrcTarget_00456e84=?WriteGameRoadPosition@game@lrc@@YIXPAUNativeScoreRoadRegistry@@PAXPAUNativeScoreVector@@MH@Z")
#pragma comment(linker, "/include:?WriteGameRoadPosition@game@lrc@@YIXPAUNativeScoreRoadRegistry@@PAXPAUNativeScoreVector@@MH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004570d0=?FindGameRoadStart004570d0@game@lrc@@YIIPAUNativeScoreRoadRegistry@@PAXPAUNativeGameSectorNode@12@PBD@Z")
#pragma comment(linker, "/include:?FindGameRoadStart004570d0@game@lrc@@YIIPAUNativeScoreRoadRegistry@@PAXPAUNativeGameSectorNode@12@PBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00458340=?ConstructGameRoad00458340@game@lrc@@YIPAUNativeScoreRoad@@PAU3@PAXPAUNativeScoreRoadRegistry@@@Z")
#pragma comment(linker, "/include:?ConstructGameRoad00458340@game@lrc@@YIPAUNativeScoreRoad@@PAU3@PAXPAUNativeScoreRoadRegistry@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0045f510=@lrcApplyGarageVinyls@4")
#pragma comment(linker, "/include:@lrcApplyGarageVinyls@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0046158c=?DrawGameRoadGeometry@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?DrawGameRoadGeometry@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00467c2c=?TracePhysicalGroundNormal@game@lrc@@YIEPBUNativeScoreVector@@0PAMPAU3@PAH@Z")
#pragma comment(linker, "/include:?TracePhysicalGroundNormal@game@lrc@@YIEPBUNativeScoreVector@@0PAMPAU3@PAH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00467e54=?CreateLocalCarPlayer@game@lrc@@YAPAUNativeLocalGameCarPlayer@12@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@@Z")
#pragma comment(linker, "/include:?CreateLocalCarPlayer@game@lrc@@YAPAUNativeLocalGameCarPlayer@12@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0046808c=?CreateLocalRaceCarPlayer@game@lrc@@YIPAUNativeLocalGameCarPlayer@12@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@@Z")
#pragma comment(linker, "/include:?CreateLocalRaceCarPlayer@game@lrc@@YIPAUNativeLocalGameCarPlayer@12@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0046860c=?AssignGameRacePlayerPath@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXPAUNativeScorePath@@@Z")
#pragma comment(linker, "/include:?AssignGameRacePlayerPath@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXPAUNativeScorePath@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0046879c=?AdvanceLocalCarPlayer@game@lrc@@YIXPAUNativeLocalGameCarPlayer@12@PAXM@Z")
#pragma comment(linker, "/include:?AdvanceLocalCarPlayer@game@lrc@@YIXPAUNativeLocalGameCarPlayer@12@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00468d98=?UpdateGameCarPlayerRoad@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/include:?UpdateGameCarPlayerRoad@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00468dd4=?UpdateGameCarPlayerSplineProgress@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/include:?UpdateGameCarPlayerSplineProgress@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00469864=?UpdateGameCarPlayerPathProgress@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/include:?UpdateGameCarPlayerPathProgress@game@lrc@@YIXPAUNativeGameCarPlayer@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00469cbc=?SelectLocalCarPlayerRoad@game@lrc@@YIXPAUNativeLocalGameCarPlayer@12@PAXPBUNativeScoreVector@@@Z")
#pragma comment(linker, "/include:?SelectLocalCarPlayerRoad@game@lrc@@YIXPAUNativeLocalGameCarPlayer@12@PAXPBUNativeScoreVector@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0046ac2c=?SetGameRaceNetworkCountdown@game@lrc@@YIXPAUNativeGameCarNetwork@12@PAXMH@Z")
#pragma comment(linker, "/include:?SetGameRaceNetworkCountdown@game@lrc@@YIXPAUNativeGameCarNetwork@12@PAXMH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0046ea64=?CreateRegisteredRaceCarPlayer@game@lrc@@YIPAUNativeGameCarPlayer@@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@PBUNativeScoreString@@PBD@Z")
#pragma comment(linker, "/include:?CreateRegisteredRaceCarPlayer@game@lrc@@YIPAUNativeGameCarPlayer@@PAUNativeScoreVehicle@@PAUNativeScorePlayer@@PBUNativeScoreString@@PBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00472060=@lrcPhysicalVelocity@12")
#pragma comment(linker, "/include:@lrcPhysicalVelocity@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00472084=@lrcPhysicalAngularVelocity@12")
#pragma comment(linker, "/include:@lrcPhysicalAngularVelocity@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004720a8=@lrcPhysicalSetOwner@12")
#pragma comment(linker, "/include:@lrcPhysicalSetOwner@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004720b8=?PhysicalVehicleSegmentBounds@game@lrc@@YIPAUNativeScoreBoundingBox@@PAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?PhysicalVehicleSegmentBounds@game@lrc@@YIPAUNativeScoreBoundingBox@@PAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0047281c=?SetPhysicalVehicleFlag800@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?SetPhysicalVehicleFlag800@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00472968=?InsertPhysicalVehicleInSpatialTree@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?InsertPhysicalVehicleInSpatialTree@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0047586c=?PhysicalVehiclesOverlap@game@lrc@@YIEPAUNativeScoreVehicle@@0@Z")
#pragma comment(linker, "/include:?PhysicalVehiclesOverlap@game@lrc@@YIEPAUNativeScoreVehicle@@0@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00483e0c=_lrcPhysicalNoMaterial@12")
#pragma comment(linker, "/include:_lrcPhysicalNoMaterial@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004844fc=?UpdatePhysicalObjectTransforms@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?UpdatePhysicalObjectTransforms@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00487390=?ActivatePhysicalVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?ActivatePhysicalVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0048796c=?RecomputePhysicalVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?RecomputePhysicalVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00487bc4=@lrcPhysicalHasSetup@4")
#pragma comment(linker, "/include:@lrcPhysicalHasSetup@4")
#pragma comment(linker, "/alternatename:_lrcTarget_00487be0=?PhysicalVehicleSpeed@game@lrc@@YIMPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?PhysicalVehicleSpeed@game@lrc@@YIMPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0048f184=?DestroyGameNativeConsoleProcessorBase@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/include:?DestroyGameNativeConsoleProcessorBase@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0048f1f8=_lrcPhysicalVehicleCommand@4")
#pragma comment(linker, "/include:_lrcPhysicalVehicleCommand@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0048fd6c=@lrcPhysicalImpactEffects@4")
#pragma comment(linker, "/include:@lrcPhysicalImpactEffects@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0048fd74=_lrcPhysicalCarCommand@4")
#pragma comment(linker, "/include:_lrcPhysicalCarCommand@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0048fda8=_lrcExp_0048fda8")
#pragma comment(linker, "/include:_lrcExp_0048fda8")
#pragma comment(linker, "/alternatename:_lrcTarget_0048fe68=@lrcPhysicalSceneActivate@8")
#pragma comment(linker, "/include:@lrcPhysicalSceneActivate@8")
#pragma comment(linker, "/alternatename:_lrcTarget_00490f4c=?DeactivatePhysicalScene00490F4C@game@lrc@@YIXPAUNativePhysicalSceneStorage@12@PAX@Z")
#pragma comment(linker, "/include:?DeactivatePhysicalScene00490F4C@game@lrc@@YIXPAUNativePhysicalSceneStorage@12@PAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00492c00=?ReversePhysicalVehicleDirection@game@lrc@@YIXPAUNativeScoreVehicle@@PAX@Z")
#pragma comment(linker, "/include:?ReversePhysicalVehicleDirection@game@lrc@@YIXPAUNativeScoreVehicle@@PAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00492c8c=?SetPhysicalVehicleTurn@game@lrc@@YIXPAUNativeScoreVehicle@@PAXM@Z")
#pragma comment(linker, "/include:?SetPhysicalVehicleTurn@game@lrc@@YIXPAUNativeScoreVehicle@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00492d58=?SetPhysicalVehicleFlag300@game@lrc@@YIXPAUNativeScoreVehicle@@PAXME@Z")
#pragma comment(linker, "/include:?SetPhysicalVehicleFlag300@game@lrc@@YIXPAUNativeScoreVehicle@@PAXME@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00492ed0=_lrcPhysicalRejectThree@12")
#pragma comment(linker, "/include:_lrcPhysicalRejectThree@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00493fac=?GetPhysicalSceneCamera00493FAC@game@lrc@@YIIPAUNativePhysicalSceneStorage@12@PAXPAUNativeScoreTransform@@@Z")
#pragma comment(linker, "/include:?GetPhysicalSceneCamera00493FAC@game@lrc@@YIIPAUNativePhysicalSceneStorage@12@PAXPAUNativeScoreTransform@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0049627c=_lrcPhysicalRejectTwo@8")
#pragma comment(linker, "/include:_lrcPhysicalRejectTwo@8")
#pragma comment(linker, "/alternatename:_lrcTarget_0049ce60=?DrawGamePhysicalDebugGeometry@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?DrawGamePhysicalDebugGeometry@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0049d140=?ActiveGameSceneContext@game@lrc@@YAPAXXZ")
#pragma comment(linker, "/include:?ActiveGameSceneContext@game@lrc@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0049d194=?aiSceneGate@game@lrc@@YAPAUNativeReplaySceneGate@12@XZ")
#pragma comment(linker, "/include:?aiSceneGate@game@lrc@@YAPAUNativeReplaySceneGate@12@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0049dc14=?PhysicalWheelIndexByName@game@lrc@@YIHPAUNativeScoreVehicle@@PAXPBD@Z")
#pragma comment(linker, "/include:?PhysicalWheelIndexByName@game@lrc@@YIHPAUNativeScoreVehicle@@PAXPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0049feb0=?RefreshPhysicalVehicleWheelState@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?RefreshPhysicalVehicleWheelState@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004a20d4=?SetPhysicalVehicleResetRate@game@lrc@@YIXPAUNativeScoreVehicle@@PAXHM@Z")
#pragma comment(linker, "/include:?SetPhysicalVehicleResetRate@game@lrc@@YIXPAUNativeScoreVehicle@@PAXHM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004a20ec=?PhysicalVehicleDirectionNegative@game@lrc@@YIIPAUNativeScoreVehicle@@PAX@Z")
#pragma comment(linker, "/include:?PhysicalVehicleDirectionNegative@game@lrc@@YIIPAUNativeScoreVehicle@@PAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004a210c=?PhysicalSegmentMaterial@game@lrc@@YIHPAUNativeScoreVehicle@@PAXH@Z")
#pragma comment(linker, "/include:?PhysicalSegmentMaterial@game@lrc@@YIHPAUNativeScoreVehicle@@PAXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004a73f0=?UpdatePhysicalVehicleScene@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?UpdatePhysicalVehicleScene@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004a7868=?UpdatePhysicalVehicleTransforms@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?UpdatePhysicalVehicleTransforms@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004b5878=?GamePhysicalCameraCatalog@game@lrc@@YAPAUNativeNewGamePreviewObject@12@XZ")
#pragma comment(linker, "/include:?GamePhysicalCameraCatalog@game@lrc@@YAPAUNativeNewGamePreviewObject@12@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004c57c8=?NativeGameCubemapOwner@game@lrc@@YAPAUNativeGameCubemap@12@XZ")
#pragma comment(linker, "/include:?NativeGameCubemapOwner@game@lrc@@YAPAUNativeGameCubemap@12@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004c69d8=?WriteGameCubemapFaceBasis@game@lrc@@YAXAAUNativeScoreTransform@@H@Z")
#pragma comment(linker, "/include:?WriteGameCubemapFaceBasis@game@lrc@@YAXAAUNativeScoreTransform@@H@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004c72e8=@lrcDamageDestroy@12")
#pragma comment(linker, "/include:@lrcDamageDestroy@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004c745c=@lrcDamageEnable@12")
#pragma comment(linker, "/include:@lrcDamageEnable@12")
#pragma comment(linker, "/alternatename:_lrcTarget_004c7488=@lrcDamageConstruct@16")
#pragma comment(linker, "/include:@lrcDamageConstruct@16")
#pragma comment(linker, "/alternatename:_lrcTarget_004cc6fc=?ResetPhysicalWheelEffects@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ResetPhysicalWheelEffects@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004cc8b8=?UpdatePhysicalWheelEffects@game@lrc@@YAXM@Z")
#pragma comment(linker, "/include:?UpdatePhysicalWheelEffects@game@lrc@@YAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004d07e4=?processAward@ScoreModifier@@QAEXMPAM@Z")
#pragma comment(linker, "/include:?processAward@ScoreModifier@@QAEXMPAM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004d1554=?addNamed@ScoreMods@@QAE_NPBUNativeScoreString@@@Z")
#pragma comment(linker, "/include:?addNamed@ScoreMods@@QAE_NPBUNativeScoreString@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004d1d64=?pushStatistics@ScoreMods@@QBEXPAUlua_State@@@Z")
#pragma comment(linker, "/include:?pushStatistics@ScoreMods@@QBEXPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004d23d0=_lrcRaceLoadScoreParameters")
#pragma comment(linker, "/include:_lrcRaceLoadScoreParameters")
#pragma comment(linker, "/alternatename:_lrcTarget_004dab18=?AdvanceGameCarPlayerRating@game@lrc@@YIXPAUNativeCarPlayerRating@@PAXM@Z")
#pragma comment(linker, "/include:?AdvanceGameCarPlayerRating@game@lrc@@YIXPAUNativeCarPlayerRating@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004dad24=?PlayerCount@lrc_score_players@@YAHXZ")
#pragma comment(linker, "/include:?PlayerCount@lrc_score_players@@YAHXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004dad2c=?PlayerAt@lrc_score_players@@YIPAUNativeScorePlayer@@H@Z")
#pragma comment(linker, "/include:?PlayerAt@lrc_score_players@@YIPAUNativeScorePlayer@@H@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004dae18=?BindLiveCar@lrc_score_players@@YIXPAUNativeScorePlayer@@PAUNativeScoreModifierOwner@@@Z")
#pragma comment(linker, "/include:?BindLiveCar@lrc_score_players@@YIXPAUNativeScorePlayer@@PAUNativeScoreModifierOwner@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004dd240=?PilotGuiColor@game@lrc@@YIPAIPAIH@Z")
#pragma comment(linker, "/include:?PilotGuiColor@game@lrc@@YIPAIPAIH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004de924=?rebuildActivePlayers@lrc_score_players@@YAXXZ")
#pragma comment(linker, "/include:?rebuildActivePlayers@lrc_score_players@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004deaac=?getLocalActiveIndex@lrc_score_players@@YAHXZ")
#pragma comment(linker, "/include:?getLocalActiveIndex@lrc_score_players@@YAHXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004deb74=?getSessionScore@ScoreHolder@@QBEMXZ")
#pragma comment(linker, "/include:?getSessionScore@ScoreHolder@@QBEMXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004debe4=?importEquipmentLevels@ScoreHolder@@QAEXPBUNativeScorePlayer@@@Z")
#pragma comment(linker, "/include:?importEquipmentLevels@ScoreHolder@@QAEXPBUNativeScorePlayer@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004df670=?getSnapshot@ScoreHolder@@QBEXPAUScoreSnapshot@@@Z")
#pragma comment(linker, "/include:?getSnapshot@ScoreHolder@@QBEXPAUScoreSnapshot@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004df690=?mergeSnapshot@ScoreHolder@@QAEXPBUScoreSnapshot@@@Z")
#pragma comment(linker, "/include:?mergeSnapshot@ScoreHolder@@QAEXPBUScoreSnapshot@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004df930=?loadScaleTable@ScoreHolder@@QAEXXZ")
#pragma comment(linker, "/include:?loadScaleTable@ScoreHolder@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004dfb58=?cancelSession@ScoreHolder@@QAEXXZ")
#pragma comment(linker, "/include:?cancelSession@ScoreHolder@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004dfb90=?getPendingScore@ScoreHolder@@QBEMH@Z")
#pragma comment(linker, "/include:?getPendingScore@ScoreHolder@@QBEMH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004dfdb4=_lrcExp_004dfdb4")
#pragma comment(linker, "/include:_lrcExp_004dfdb4")
#pragma comment(linker, "/alternatename:_lrcTarget_004e1b38=?InitializeGameMode@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?InitializeGameMode@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004e2e14=?MissingUpgrades@NativeCareerStage@game@lrc@@QBEXAAU?$ScoreNativeTable@PBD@@@Z")
#pragma comment(linker, "/include:?MissingUpgrades@NativeCareerStage@game@lrc@@QBEXAAU?$ScoreNativeTable@PBD@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004eb040=?WriteRaceResult@NativeGameCareer@game@lrc@@QAEXAAVDataBlock@foundation@3@EE@Z")
#pragma comment(linker, "/include:?WriteRaceResult@NativeGameCareer@game@lrc@@QAEXAAVDataBlock@foundation@3@EE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004ebe34=?WriteResult@NativeCareerRace@game@lrc@@QAEXAAVDataBlock@foundation@3@EEABUNativeCareerStage@23@@Z")
#pragma comment(linker, "/include:?WriteResult@NativeCareerRace@game@lrc@@QAEXAAVDataBlock@foundation@3@EEABUNativeCareerStage@23@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004f4b44=?releaseActors@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/include:?releaseActors@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004f4fb8=?setCharacter@NativeScorePlayer@@QAEXH@Z")
#pragma comment(linker, "/include:?setCharacter@NativeScorePlayer@@QAEXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004f51b4=?resetStatistics@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/include:?resetStatistics@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004f5504=?setLiveCar@NativeScorePlayer@@QAEXPAUNativeScoreModifierOwner@@@Z")
#pragma comment(linker, "/include:?setLiveCar@NativeScorePlayer@@QAEXPAUNativeScoreModifierOwner@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004f5598=?UpdateGamePlayerMaximumScore@game@lrc@@YIXPAUNativeScorePlayer@@PAXM@Z")
#pragma comment(linker, "/include:?UpdateGamePlayerMaximumScore@game@lrc@@YIXPAUNativeScorePlayer@@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004f5c18=?getSelectedCar@NativeScorePlayer@@QBEPAUNativeScoreCar@@XZ")
#pragma comment(linker, "/include:?getSelectedCar@NativeScorePlayer@@QBEPAUNativeScoreCar@@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004f5f08=?hasGarageModel@NativeScorePlayer@@QBE_NPBUNativeScoreEquipment@@@Z")
#pragma comment(linker, "/include:?hasGarageModel@NativeScorePlayer@@QBE_NPBUNativeScoreEquipment@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004f72c8=?resetRaceResult@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/include:?resetRaceResult@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004f73a0=?beginRace@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/include:?beginRace@NativeScorePlayer@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004f7e08=?ClearGaragePlacedVehicles@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ClearGaragePlacedVehicles@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_004fb24c=?InstantiateModel@GameVehicleFactory@game@lrc@@QAEPAUNativeScoreVehicle@@AAUNativeScoreEquipment@@H_N@Z")
#pragma comment(linker, "/include:?InstantiateModel@GameVehicleFactory@game@lrc@@QAEPAUNativeScoreVehicle@@AAUNativeScoreEquipment@@H_N@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004fba34=?AcquireGarageRaceVehicle@game@lrc@@YIPAUNativeScoreVehicle@@PAUNativeScoreCar@@PAXHE@Z")
#pragma comment(linker, "/include:?AcquireGarageRaceVehicle@game@lrc@@YIPAUNativeScoreVehicle@@PAUNativeScoreCar@@PAXHE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004fba80=?InstantiateGarageRaceResource@game@lrc@@YIXPAUNativeGarageCarResource@@PAXHE@Z")
#pragma comment(linker, "/include:?InstantiateGarageRaceResource@game@lrc@@YIXPAUNativeGarageCarResource@@PAXHE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_004ff458=@lrcTrackFinishCamera@8")
#pragma comment(linker, "/include:@lrcTrackFinishCamera@8")
#pragma comment(linker, "/alternatename:_lrcTarget_0050139c=?SavePlayer@NativeSavedProfileRecord@game@lrc@@QAE_NXZ")
#pragma comment(linker, "/include:?SavePlayer@NativeSavedProfileRecord@game@lrc@@QAE_NXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005015a0=?IsNew@NativeSavedProfileRecord@game@lrc@@QBEEXZ")
#pragma comment(linker, "/include:?IsNew@NativeSavedProfileRecord@game@lrc@@QBEEXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00501b54=?LoadExtension@NativeSavedProfiles@game@lrc@@QAEXPBD@Z")
#pragma comment(linker, "/include:?LoadExtension@NativeSavedProfiles@game@lrc@@QAEXPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00502224=?FindFilename@NativeSavedProfiles@game@lrc@@QBEHPBD@Z")
#pragma comment(linker, "/include:?FindFilename@NativeSavedProfiles@game@lrc@@QBEHPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00502d48=?SetEnabled@NativeSavedProfiles@game@lrc@@QAEXE@Z")
#pragma comment(linker, "/include:?SetEnabled@NativeSavedProfiles@game@lrc@@QAEXE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005039a4=@lrcRandomizeGarageUpgrades@16")
#pragma comment(linker, "/include:@lrcRandomizeGarageUpgrades@16")
#pragma comment(linker, "/alternatename:_lrcTarget_0050d2bc=?ReplayVehicleVelocity@game@lrc@@YIPAUNativeScoreVector@@PAU3@PAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?ReplayVehicleVelocity@game@lrc@@YIPAUNativeScoreVector@@PAU3@PAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00510d50=?ModeOwnerCall00510d50@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ModeOwnerCall00510d50@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00516b00=?SetGameInputEnabled@game@lrc@@YIXE@Z")
#pragma comment(linker, "/include:?SetGameInputEnabled@game@lrc@@YIXE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00516cc4=?AdvanceGameDemoPlayback@game@lrc@@YIXM@Z")
#pragma comment(linker, "/include:?AdvanceGameDemoPlayback@game@lrc@@YIXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005181e8=@lrcHost_005181e8@8")
#pragma comment(linker, "/include:@lrcHost_005181e8@8")
#pragma comment(linker, "/alternatename:_lrcTarget_0051fbb8=?SelectGameHudVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/include:?SelectGameHudVehicle@game@lrc@@YIXPAUNativeScoreVehicle@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0051fe50=?ShowGameMenuMessage@game@lrc@@YIXHPBD@Z")
#pragma comment(linker, "/include:?ShowGameMenuMessage@game@lrc@@YIXHPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00520100=?HiliteSelectedAdrenalinDevice@game@lrc@@YIXPAUNativeScoreVehicle@@PBD@Z")
#pragma comment(linker, "/include:?HiliteSelectedAdrenalinDevice@game@lrc@@YIXPAUNativeScoreVehicle@@PBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00521a44=?LoadGameHudMenu@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?LoadGameHudMenu@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00521efc=?IsGameGuiSimpleFontInputHandlerClass@game@lrc@@YAIH@Z")
#pragma comment(linker, "/include:?IsGameGuiSimpleFontInputHandlerClass@game@lrc@@YAIH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00521fb8=?AcquireGameGuiSimpleFontInputHandlerClass@game@lrc@@YAPAHPAH@Z")
#pragma comment(linker, "/include:?AcquireGameGuiSimpleFontInputHandlerClass@game@lrc@@YAPAHPAH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00525288=_lrcPhysicalTrue")
#pragma comment(linker, "/include:_lrcPhysicalTrue")
#pragma comment(linker, "/alternatename:_lrcTarget_0052c1f0=?multi_disconnectFromServer@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_disconnectFromServer@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0052c234=?multi_setClientReady@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_setClientReady@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0052c34c=?multi_sendChatMessage@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_sendChatMessage@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0052c640=?multi_applyCarPreset@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_applyCarPreset@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0052c788=?multi_storeCurrentCarPreset@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_storeCurrentCarPreset@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005307f0=?GameMenuScript@game@lrc@@YAPAUlua_State@@XZ")
#pragma comment(linker, "/include:?GameMenuScript@game@lrc@@YAPAUlua_State@@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005307f8=@lrcLoadGameMenu@4")
#pragma comment(linker, "/include:@lrcLoadGameMenu@4")
#pragma comment(linker, "/alternatename:_lrcTarget_00530a34=?ClearGameMenu@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ClearGameMenu@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00530a98=?InvokeGameMenuFunction@game@lrc@@YIXPBD@Z")
#pragma comment(linker, "/include:?InvokeGameMenuFunction@game@lrc@@YIXPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00530afc=?TickGameMenuTimers@game@lrc@@YGXM@Z")
#pragma comment(linker, "/include:?TickGameMenuTimers@game@lrc@@YGXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005347f4=?multi_quitToMainMenu@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/include:?multi_quitToMainMenu@GameMultiplayerLua@game@lrc@@YAHPAUlua_State@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00536e60=?RenderNewGamePreview@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?RenderNewGamePreview@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00536e6c=?AdvanceNewGamePreview@game@lrc@@YAXM@Z")
#pragma comment(linker, "/include:?AdvanceNewGamePreview@game@lrc@@YAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005376c8=_lrcHost_005376c8")
#pragma comment(linker, "/include:_lrcHost_005376c8")
#pragma comment(linker, "/alternatename:_lrcTarget_00538720=_lrcHost_00538720")
#pragma comment(linker, "/include:_lrcHost_00538720")
#pragma comment(linker, "/alternatename:_lrcTarget_0053e624=?OpenGameNetwork@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?OpenGameNetwork@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053e804=?ConnectGameNetwork@game@lrc@@YAEPBD@Z")
#pragma comment(linker, "/include:?ConnectGameNetwork@game@lrc@@YAEPBD@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0053ed04=?SynchronizeNetworkTrackTable@game@lrc@@YAEXZ")
#pragma comment(linker, "/include:?SynchronizeNetworkTrackTable@game@lrc@@YAEXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053f0b8=?NetworkParticipantCount@game@lrc@@YAHXZ")
#pragma comment(linker, "/include:?NetworkParticipantCount@game@lrc@@YAHXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053f1f0=?RequestNetworkRaceStart@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?RequestNetworkRaceStart@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053f270=?NetworkIsGameOwner@game@lrc@@YAEXZ")
#pragma comment(linker, "/include:?NetworkIsGameOwner@game@lrc@@YAEXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053f294=?NetworkEveryoneReady@game@lrc@@YA_NXZ")
#pragma comment(linker, "/include:?NetworkEveryoneReady@game@lrc@@YA_NXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0053f2c0=?SendActiveNetworkDatagram@game@lrc@@YIXPBX@Z")
#pragma comment(linker, "/include:?SendActiveNetworkDatagram@game@lrc@@YIXPBX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00540570=?ChangeNetworkTrack@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ChangeNetworkTrack@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00540eb0=?ProcessGameNetworkMessages@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ProcessGameNetworkMessages@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0054189c=?BeginNetworkServerSearch@game@lrc@@YAEXZ")
#pragma comment(linker, "/include:?BeginNetworkServerSearch@game@lrc@@YAEXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00541ae8=?EndNetworkServerSearch@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?EndNetworkServerSearch@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_00542c5c=?CloseGameNetwork@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?CloseGameNetwork@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0055fb58=@lrcFactoryPrepare@4")
#pragma comment(linker, "/include:@lrcFactoryPrepare@4")
#pragma comment(linker, "/alternatename:_lrcTarget_005602c0=@lrcFactoryLoadSegments@12")
#pragma comment(linker, "/include:@lrcFactoryLoadSegments@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00561d24=@lrcFactoryLoadWheels@12")
#pragma comment(linker, "/include:@lrcFactoryLoadWheels@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00565840=@lrcFactoryLoadBodyLinks@16")
#pragma comment(linker, "/include:@lrcFactoryLoadBodyLinks@16")
#pragma comment(linker, "/alternatename:_lrcTarget_005666c4=@lrcFactoryBindParameters@4")
#pragma comment(linker, "/include:@lrcFactoryBindParameters@4")
#pragma comment(linker, "/alternatename:_lrcTarget_00570cdc=@lrcFactoryFlareConstruct@16")
#pragma comment(linker, "/include:@lrcFactoryFlareConstruct@16")
#pragma comment(linker, "/alternatename:_lrcTarget_005a35a0=?UpdateActorFrustum@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?UpdateActorFrustum@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005a35d4=?CreateGameEngineCharacter@game@lrc@@YAPAUNativeActorEngineCharacter@@XZ")
#pragma comment(linker, "/include:?CreateGameEngineCharacter@game@lrc@@YAPAUNativeActorEngineCharacter@@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005c05c4=?ModeOwnerCall005c05c4@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ModeOwnerCall005c05c4@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005c9dfc=?AcquireGameGuiInputHubClass@game@lrc@@YAPAHPAH@Z")
#pragma comment(linker, "/include:?AcquireGameGuiInputHubClass@game@lrc@@YAPAHPAH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005cb254=?ShutdownGameGuiRuntime@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?ShutdownGameGuiRuntime@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_005cd3e0=_lrcGuiUpdateBlend")
#pragma comment(linker, "/include:_lrcGuiUpdateBlend")
#pragma comment(linker, "/alternatename:_lrcTarget_005cd408=@lrcGuiSetBlend@4")
#pragma comment(linker, "/include:@lrcGuiSetBlend@4")
#pragma comment(linker, "/alternatename:_lrcTarget_005cdb20=_lrcGuiClipRectangle")
#pragma comment(linker, "/include:_lrcGuiClipRectangle")
#pragma comment(linker, "/alternatename:_lrcTarget_005cdb28=@lrcGuiBegin@8")
#pragma comment(linker, "/include:@lrcGuiBegin@8")
#pragma comment(linker, "/alternatename:_lrcTarget_005cddbc=_lrcGuiDrawingActive")
#pragma comment(linker, "/include:_lrcGuiDrawingActive")
#pragma comment(linker, "/alternatename:_lrcTarget_005cddc4=_lrcGuiEnd")
#pragma comment(linker, "/include:_lrcGuiEnd")
#pragma comment(linker, "/alternatename:_lrcTarget_005cefc0=@lrcGuiColor@4")
#pragma comment(linker, "/include:@lrcGuiColor@4")
#pragma comment(linker, "/alternatename:_lrcTarget_005cf650=@lrcGuiCursor@4")
#pragma comment(linker, "/include:@lrcGuiCursor@4")
#pragma comment(linker, "/alternatename:_lrcTarget_005cf734=@lrcGuiMeasure@8")
#pragma comment(linker, "/include:@lrcGuiMeasure@8")
#pragma comment(linker, "/alternatename:_lrcTarget_005cfd38=?DrawGameGuiText@game@lrc@@YIXPBDH@Z")
#pragma comment(linker, "/include:?DrawGameGuiText@game@lrc@@YIXPBDH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_005de238=_lrcExp_005de238")
#pragma comment(linker, "/include:_lrcExp_005de238")
#pragma comment(linker, "/alternatename:_lrcTarget_0060b094=?SetScroll@GameGuiNodeList@game@lrc@@QAEX_NM@Z")
#pragma comment(linker, "/include:?SetScroll@GameGuiNodeList@game@lrc@@QAEX_NM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0060cfa8=?ComputeBounds@GameGuiNodeList@game@lrc@@QAEXXZ")
#pragma comment(linker, "/include:?ComputeBounds@GameGuiNodeList@game@lrc@@QAEXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_006122e8=?SubmitGameGuiBatch@game@lrc@@YIXPBUGuiBatchKey@gui@2@PBUGuiTextRectangle@42@PBUGuiTextVertex@42@HPBHH@Z")
#pragma comment(linker, "/include:?SubmitGameGuiBatch@game@lrc@@YIXPBUGuiBatchKey@gui@2@PBUGuiTextRectangle@42@PBUGuiTextVertex@42@HPBHH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00614b30=@lrcHost_00614b30@8")
#pragma comment(linker, "/include:@lrcHost_00614b30@8")
#pragma comment(linker, "/alternatename:_lrcTarget_00622f0c=_lrcExp_00622f0c")
#pragma comment(linker, "/include:_lrcExp_00622f0c")
#pragma comment(linker, "/alternatename:_lrcTarget_00622f18=_lrcExp_00622f18")
#pragma comment(linker, "/include:_lrcExp_00622f18")
#pragma comment(linker, "/alternatename:_lrcTarget_00647054=_lrcExp_00647054")
#pragma comment(linker, "/include:_lrcExp_00647054")
#pragma comment(linker, "/alternatename:_lrcTarget_00647074=_lrcExp_00647074")
#pragma comment(linker, "/include:_lrcExp_00647074")
#pragma comment(linker, "/alternatename:_lrcTarget_00647178=_lrcExp_00647178")
#pragma comment(linker, "/include:_lrcExp_00647178")
#pragma comment(linker, "/alternatename:_lrcTarget_006471fc=_lrcExp_006471fc")
#pragma comment(linker, "/include:_lrcExp_006471fc")
#pragma comment(linker, "/alternatename:_lrcTarget_00647220=_lrcExp_00647220")
#pragma comment(linker, "/include:_lrcExp_00647220")
#pragma comment(linker, "/alternatename:_lrcTarget_00647228=_lrcExp_00647228")
#pragma comment(linker, "/include:_lrcExp_00647228")
#pragma comment(linker, "/alternatename:_lrcTarget_00647230=_lrcExp_00647230")
#pragma comment(linker, "/include:_lrcExp_00647230")
#pragma comment(linker, "/alternatename:_lrcTarget_00647254=_lrcExp_00647254")
#pragma comment(linker, "/include:_lrcExp_00647254")
#pragma comment(linker, "/alternatename:_lrcTarget_006479b0=_lrcExp_006479b0")
#pragma comment(linker, "/include:_lrcExp_006479b0")
#pragma comment(linker, "/alternatename:_lrcTarget_00647a18=_lrcExp_00647a18")
#pragma comment(linker, "/include:_lrcExp_00647a18")
#pragma comment(linker, "/alternatename:_lrcTarget_00647b9c=_lrcExp_00647b9c")
#pragma comment(linker, "/include:_lrcExp_00647b9c")
#pragma comment(linker, "/alternatename:_lrcTarget_00647d78=_lrcExp_00647d78")
#pragma comment(linker, "/include:_lrcExp_00647d78")
#pragma comment(linker, "/alternatename:_lrcTarget_00647e68=_lrcExp_00647e68")
#pragma comment(linker, "/include:_lrcExp_00647e68")
#pragma comment(linker, "/alternatename:_lrcTarget_00647fe0=_lrcExp_00647fe0")
#pragma comment(linker, "/include:_lrcExp_00647fe0")
#pragma comment(linker, "/alternatename:_lrcTarget_00648d08=_lrcExp_00648d08")
#pragma comment(linker, "/include:_lrcExp_00648d08")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c0e0=_lrcExp_0064c0e0")
#pragma comment(linker, "/include:_lrcExp_0064c0e0")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c1c4=_lrcExp_0064c1c4")
#pragma comment(linker, "/include:_lrcExp_0064c1c4")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c1d0=_lrcExp_0064c1d0")
#pragma comment(linker, "/include:_lrcExp_0064c1d0")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c1dc=_lrcExp_0064c1dc")
#pragma comment(linker, "/include:_lrcExp_0064c1dc")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c2d4=_lrcExp_0064c2d4")
#pragma comment(linker, "/include:_lrcExp_0064c2d4")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c4a8=_lrcExp_0064c4a8")
#pragma comment(linker, "/include:_lrcExp_0064c4a8")
#pragma comment(linker, "/alternatename:_lrcTarget_0064c4c4=_lrcExp_0064c4c4")
#pragma comment(linker, "/include:_lrcExp_0064c4c4")
#pragma comment(linker, "/alternatename:_lrcTarget_0064ce08=_lrcExp_0064ce08")
#pragma comment(linker, "/include:_lrcExp_0064ce08")
#pragma comment(linker, "/alternatename:_lrcTarget_0064d138=?EngineBeginRenderCall0064d138@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?EngineBeginRenderCall0064d138@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0064d7ec=?EngineEndRenderCall0064d7ec@game@lrc@@YAXXZ")
#pragma comment(linker, "/include:?EngineEndRenderCall0064d7ec@game@lrc@@YAXXZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f030=_lrcExp_0064f030")
#pragma comment(linker, "/include:_lrcExp_0064f030")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f068=_lrcExp_0064f068")
#pragma comment(linker, "/include:_lrcExp_0064f068")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f08c=_lrcExp_0064f08c")
#pragma comment(linker, "/include:_lrcExp_0064f08c")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f134=_lrcExp_0064f134")
#pragma comment(linker, "/include:_lrcExp_0064f134")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f160=_lrcExp_0064f160")
#pragma comment(linker, "/include:_lrcExp_0064f160")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f170=_lrcExp_0064f170")
#pragma comment(linker, "/include:_lrcExp_0064f170")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f180=_lrcExp_0064f180")
#pragma comment(linker, "/include:_lrcExp_0064f180")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f188=_lrcExp_0064f188")
#pragma comment(linker, "/include:_lrcExp_0064f188")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f364=_lrcExp_0064f364")
#pragma comment(linker, "/include:_lrcExp_0064f364")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f3c0=_lrcExp_0064f3c0")
#pragma comment(linker, "/include:_lrcExp_0064f3c0")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f3d0=_lrcExp_0064f3d0")
#pragma comment(linker, "/include:_lrcExp_0064f3d0")
#pragma comment(linker, "/alternatename:_lrcTarget_0064f3d8=_lrcExp_0064f3d8")
#pragma comment(linker, "/include:_lrcExp_0064f3d8")
#pragma comment(linker, "/alternatename:_lrcTarget_0064fc1c=_lrcExp_0064fc1c")
#pragma comment(linker, "/include:_lrcExp_0064fc1c")
#pragma comment(linker, "/alternatename:_lrcTarget_0064fdc8=_lrcExp_0064fdc8")
#pragma comment(linker, "/include:_lrcExp_0064fdc8")
#pragma comment(linker, "/alternatename:_lrcTarget_0064fee8=_lrcExp_0064fee8")
#pragma comment(linker, "/include:_lrcExp_0064fee8")
#pragma comment(linker, "/alternatename:_lrcTarget_00650058=_lrcExp_00650058")
#pragma comment(linker, "/include:_lrcExp_00650058")
#pragma comment(linker, "/alternatename:_lrcTarget_0065054c=_lrcExp_0065054c")
#pragma comment(linker, "/include:_lrcExp_0065054c")
#pragma comment(linker, "/alternatename:_lrcTarget_00650614=_lrcExp_00650614")
#pragma comment(linker, "/include:_lrcExp_00650614")
#pragma comment(linker, "/alternatename:_lrcTarget_0065062c=_lrcExp_0065062c")
#pragma comment(linker, "/include:_lrcExp_0065062c")
#pragma comment(linker, "/alternatename:_lrcTarget_00650660=_lrcExp_00650660")
#pragma comment(linker, "/include:_lrcExp_00650660")
#pragma comment(linker, "/alternatename:_lrcTarget_00650808=_lrcExp_00650808")
#pragma comment(linker, "/include:_lrcExp_00650808")
#pragma comment(linker, "/alternatename:_lrcTarget_0065081c=_lrcExp_0065081c")
#pragma comment(linker, "/include:_lrcExp_0065081c")
#pragma comment(linker, "/alternatename:_lrcTarget_00650dd4=_lrcExp_00650dd4")
#pragma comment(linker, "/include:_lrcExp_00650dd4")
#pragma comment(linker, "/alternatename:_lrcTarget_00650ef4=_lrcExp_00650ef4")
#pragma comment(linker, "/include:_lrcExp_00650ef4")
#pragma comment(linker, "/alternatename:_lrcTarget_00651b1c=_lrcExp_00651b1c")
#pragma comment(linker, "/include:_lrcExp_00651b1c")
#pragma comment(linker, "/alternatename:_lrcTarget_00651d08=_lrcExp_00651d08")
#pragma comment(linker, "/include:_lrcExp_00651d08")
#pragma comment(linker, "/alternatename:_lrcTarget_00652224=_lrcExp_00652224")
#pragma comment(linker, "/include:_lrcExp_00652224")
#pragma comment(linker, "/alternatename:_lrcTarget_006522b4=_lrcExp_006522b4")
#pragma comment(linker, "/include:_lrcExp_006522b4")
#pragma comment(linker, "/alternatename:_lrcTarget_006523f4=_lrcExp_006523f4")
#pragma comment(linker, "/include:_lrcExp_006523f4")
#pragma comment(linker, "/alternatename:_lrcTarget_00652410=_lrcExp_00652410")
#pragma comment(linker, "/include:_lrcExp_00652410")
#pragma comment(linker, "/alternatename:_lrcTarget_00652468=_lrcExp_00652468")
#pragma comment(linker, "/include:_lrcExp_00652468")
#pragma comment(linker, "/alternatename:_lrcTarget_0065249c=_lrcExp_0065249c")
#pragma comment(linker, "/include:_lrcExp_0065249c")
#pragma comment(linker, "/alternatename:_lrcTarget_006524cc=_lrcExp_006524cc")
#pragma comment(linker, "/include:_lrcExp_006524cc")
#pragma comment(linker, "/alternatename:_lrcTarget_006524e0=_lrcExp_006524e0")
#pragma comment(linker, "/include:_lrcExp_006524e0")
#pragma comment(linker, "/alternatename:_lrcTarget_00652630=_lrcExp_00652630")
#pragma comment(linker, "/include:_lrcExp_00652630")
#pragma comment(linker, "/alternatename:_lrcTarget_0065286c=_lrcExp_0065286c")
#pragma comment(linker, "/include:_lrcExp_0065286c")
#pragma comment(linker, "/alternatename:_lrcTarget_006529d4=_lrcExp_006529d4")
#pragma comment(linker, "/include:_lrcExp_006529d4")
#pragma comment(linker, "/alternatename:_lrcTarget_00652ad8=_lrcExp_00652ad8")
#pragma comment(linker, "/include:_lrcExp_00652ad8")
#pragma comment(linker, "/alternatename:_lrcTarget_00654914=_lrcExp_00654914")
#pragma comment(linker, "/include:_lrcExp_00654914")
#pragma comment(linker, "/alternatename:_lrcTarget_00654d04=_lrcExp_00654d04")
#pragma comment(linker, "/include:_lrcExp_00654d04")
#pragma comment(linker, "/alternatename:_lrcTarget_00655468=_lrcExp_00655468")
#pragma comment(linker, "/include:_lrcExp_00655468")
#pragma comment(linker, "/alternatename:_lrcTarget_0065569c=_lrcExp_0065569c")
#pragma comment(linker, "/include:_lrcExp_0065569c")
#pragma comment(linker, "/alternatename:_lrcTarget_0065719c=_lrcExp_0065719c")
#pragma comment(linker, "/include:_lrcExp_0065719c")
#pragma comment(linker, "/alternatename:_lrcTarget_006571b8=_lrcExp_006571b8")
#pragma comment(linker, "/include:_lrcExp_006571b8")
#pragma comment(linker, "/alternatename:_lrcTarget_006571f8=_lrcExp_006571f8")
#pragma comment(linker, "/include:_lrcExp_006571f8")
#pragma comment(linker, "/alternatename:_lrcTarget_006586d4=_lrcExp_006586d4")
#pragma comment(linker, "/include:_lrcExp_006586d4")
#pragma comment(linker, "/alternatename:_lrcTarget_006588b0=_lrcExp_006588b0")
#pragma comment(linker, "/include:_lrcExp_006588b0")
#pragma comment(linker, "/alternatename:_lrcTarget_006589e0=_lrcExp_006589e0")
#pragma comment(linker, "/include:_lrcExp_006589e0")
#pragma comment(linker, "/alternatename:_lrcTarget_00658a14=_lrcExp_00658a14")
#pragma comment(linker, "/include:_lrcExp_00658a14")
#pragma comment(linker, "/alternatename:_lrcTarget_00658bb4=_lrcExp_00658bb4")
#pragma comment(linker, "/include:_lrcExp_00658bb4")
#pragma comment(linker, "/alternatename:_lrcTarget_006594d8=_lrcExp_006594d8")
#pragma comment(linker, "/include:_lrcExp_006594d8")
#pragma comment(linker, "/alternatename:_lrcTarget_00659520=_lrcExp_00659520")
#pragma comment(linker, "/include:_lrcExp_00659520")
#pragma comment(linker, "/alternatename:_lrcTarget_00659584=_lrcExp_00659584")
#pragma comment(linker, "/include:_lrcExp_00659584")
#pragma comment(linker, "/alternatename:_lrcTarget_006595b8=_lrcExp_006595b8")
#pragma comment(linker, "/include:_lrcExp_006595b8")
#pragma comment(linker, "/alternatename:_lrcTarget_00659864=_lrcExp_00659864")
#pragma comment(linker, "/include:_lrcExp_00659864")
#pragma comment(linker, "/alternatename:_lrcTarget_0065998c=_lrcExp_0065998c")
#pragma comment(linker, "/include:_lrcExp_0065998c")
#pragma comment(linker, "/alternatename:_lrcTarget_00659eb0=_lrcExp_00659eb0")
#pragma comment(linker, "/include:_lrcExp_00659eb0")
#pragma comment(linker, "/alternatename:_lrcTarget_00659f54=_lrcExp_00659f54")
#pragma comment(linker, "/include:_lrcExp_00659f54")
#pragma comment(linker, "/alternatename:_lrcTarget_0065a008=_lrcExp_0065a008")
#pragma comment(linker, "/include:_lrcExp_0065a008")
#pragma comment(linker, "/alternatename:_lrcTarget_0065a118=_lrcExp_0065a118")
#pragma comment(linker, "/include:_lrcExp_0065a118")
#pragma comment(linker, "/alternatename:_lrcTarget_0065a354=_lrcExp_0065a354")
#pragma comment(linker, "/include:_lrcExp_0065a354")
#pragma comment(linker, "/alternatename:_lrcTarget_0065c6a4=?GetNativeCitySceneMaterial@game@lrc@@YIPAUNativeGameShaderMaterial@12@PAUNativeCitySceneObjectGetter@12@PAXH@Z")
#pragma comment(linker, "/include:?GetNativeCitySceneMaterial@game@lrc@@YIPAUNativeGameShaderMaterial@12@PAUNativeCitySceneObjectGetter@12@PAXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0065cbb0=_lrcExp_0065cbb0")
#pragma comment(linker, "/include:_lrcExp_0065cbb0")
#pragma comment(linker, "/include:_lrcExp_0065d044")
#pragma comment(linker, "/alternatename:_lrcTarget_00661238=?RenderNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@@Z")
#pragma comment(linker, "/include:?RenderNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00661f60=?RenderAdditionalNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@@Z")
#pragma comment(linker, "/include:?RenderAdditionalNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0066314c=?ClipNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@PAXPBUSceneClip@streaming@2@@Z")
#pragma comment(linker, "/include:?ClipNativeCityScene@game@lrc@@YIXPAUNativeCityShaderSceneMemberData@12@PAXPBUSceneClip@streaming@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00664f9c=_lrcExp_00664f9c")
#pragma comment(linker, "/include:_lrcExp_00664f9c")
#pragma comment(linker, "/alternatename:_lrcTarget_00665e04=_lrcExp_00665e04")
#pragma comment(linker, "/include:_lrcExp_00665e04")
#pragma comment(linker, "/alternatename:_lrcTarget_006660f4=_lrcExp_006660f4")
#pragma comment(linker, "/include:_lrcExp_006660f4")
#pragma comment(linker, "/alternatename:_lrcTarget_006660fc=_lrcExp_006660fc")
#pragma comment(linker, "/include:_lrcExp_006660fc")
#pragma comment(linker, "/alternatename:_lrcTarget_00666110=_lrcExp_00666110")
#pragma comment(linker, "/include:_lrcExp_00666110")
#pragma comment(linker, "/alternatename:_lrcTarget_00666198=_lrcExp_00666198")
#pragma comment(linker, "/include:_lrcExp_00666198")
#pragma comment(linker, "/alternatename:_lrcTarget_00667108=_lrcExp_00667108")
#pragma comment(linker, "/include:_lrcExp_00667108")
#pragma comment(linker, "/alternatename:_lrcTarget_00667234=_lrcExp_00667234")
#pragma comment(linker, "/include:_lrcExp_00667234")
#pragma comment(linker, "/alternatename:_lrcTarget_00667240=_lrcExp_00667240")
#pragma comment(linker, "/include:_lrcExp_00667240")
#pragma comment(linker, "/alternatename:_lrcTarget_006672a4=_lrcExp_006672a4")
#pragma comment(linker, "/include:_lrcExp_006672a4")
#pragma comment(linker, "/alternatename:_lrcTarget_00667554=_lrcExp_00667554")
#pragma comment(linker, "/include:_lrcExp_00667554")
#pragma comment(linker, "/alternatename:_lrcTarget_006683cc=_lrcExp_006683cc")
#pragma comment(linker, "/include:_lrcExp_006683cc")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a544=_lrcExp_0066a544")
#pragma comment(linker, "/include:_lrcExp_0066a544")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a574=_lrcExp_0066a574")
#pragma comment(linker, "/include:_lrcExp_0066a574")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a5e4=_lrcExp_0066a5e4")
#pragma comment(linker, "/include:_lrcExp_0066a5e4")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a698=_lrcExp_0066a698")
#pragma comment(linker, "/include:_lrcExp_0066a698")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a700=_lrcExp_0066a700")
#pragma comment(linker, "/include:_lrcExp_0066a700")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a714=_lrcExp_0066a714")
#pragma comment(linker, "/include:_lrcExp_0066a714")
#pragma comment(linker, "/alternatename:_lrcTarget_0066a88c=_lrcExp_0066a88c")
#pragma comment(linker, "/include:_lrcExp_0066a88c")
#pragma comment(linker, "/alternatename:_lrcTarget_0066af2c=_lrcExp_0066af2c")
#pragma comment(linker, "/include:_lrcExp_0066af2c")
#pragma comment(linker, "/alternatename:_lrcTarget_0066b664=_lrcExp_0066b664")
#pragma comment(linker, "/include:_lrcExp_0066b664")
#pragma comment(linker, "/alternatename:_lrcTarget_0066ca3c=_lrcExp_0066ca3c")
#pragma comment(linker, "/include:_lrcExp_0066ca3c")
#pragma comment(linker, "/alternatename:_lrcTarget_0066d4d4=_lrcExp_0066d4d4")
#pragma comment(linker, "/include:_lrcExp_0066d4d4")
#pragma comment(linker, "/alternatename:_lrcTarget_0066d688=_lrcExp_0066d688")
#pragma comment(linker, "/include:_lrcExp_0066d688")
#pragma comment(linker, "/include:_lrcExp_0066d6c8")
#pragma comment(linker, "/alternatename:_lrcTarget_0066d7a8=_lrcExp_0066d7a8")
#pragma comment(linker, "/include:_lrcExp_0066d7a8")
#pragma comment(linker, "/alternatename:_lrcTarget_0066d81c=_lrcExp_0066d81c")
#pragma comment(linker, "/include:_lrcExp_0066d81c")
#pragma comment(linker, "/alternatename:_lrcTarget_0066d980=_lrcExp_0066d980")
#pragma comment(linker, "/include:_lrcExp_0066d980")
#pragma comment(linker, "/alternatename:_lrcTarget_0066e1fc=_lrcExp_0066e1fc")
#pragma comment(linker, "/include:_lrcExp_0066e1fc")
#pragma comment(linker, "/alternatename:_lrcTarget_0066e2a0=_lrcExp_0066e2a0")
#pragma comment(linker, "/include:_lrcExp_0066e2a0")
#pragma comment(linker, "/alternatename:_lrcTarget_0066fa48=_lrcExp_0066fa48")
#pragma comment(linker, "/include:_lrcExp_0066fa48")
#pragma comment(linker, "/alternatename:_lrcTarget_00671f04=?FindGameMaterialShaderClass@game@lrc@@YIPAUMaterialShaderClass@shaders@dagor_native@@PBD@Z")
#pragma comment(linker, "/include:?FindGameMaterialShaderClass@game@lrc@@YIPAUMaterialShaderClass@shaders@dagor_native@@PBD@Z")
#pragma comment(linker, "/include:?FindGroup@GameProcessSceneMaterialCache@game@lrc@@QAEHI_N@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0067b220=?DestroyGameNativeConsoleProcessorBase@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/include:?DestroyGameNativeConsoleProcessorBase@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0067d06c=_lrcGetNativeConsoleDisplay")
#pragma comment(linker, "/include:_lrcGetNativeConsoleDisplay")
#pragma comment(linker, "/alternatename:_lrcTarget_0067df00=?RegisterGameNativeConsoleProcessor@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/include:?RegisterGameNativeConsoleProcessor@game@lrc@@YIXPAUProcessorRecord@console@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00680464=@lrcHost_00680464@4")
#pragma comment(linker, "/include:@lrcHost_00680464@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006806e4=@lrcHost_006806e4@4")
#pragma comment(linker, "/include:@lrcHost_006806e4@4")
#pragma comment(linker, "/alternatename:_lrcTarget_00680a04=@lrcHost_00680a04@12")
#pragma comment(linker, "/include:@lrcHost_00680a04@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00680a1c=@lrcHost_00680a1c@12")
#pragma comment(linker, "/include:@lrcHost_00680a1c@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00680b7c=@lrcHost_00680b7c@12")
#pragma comment(linker, "/include:@lrcHost_00680b7c@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006812cc=@lrcHost_006812cc@16")
#pragma comment(linker, "/include:@lrcHost_006812cc@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681440=@lrcHost_00681440@16")
#pragma comment(linker, "/include:@lrcHost_00681440@16")
#pragma comment(linker, "/alternatename:_lrcTarget_0068155c=@lrcHost_0068155c@16")
#pragma comment(linker, "/include:@lrcHost_0068155c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681680=@lrcHost_00681680@16")
#pragma comment(linker, "/include:@lrcHost_00681680@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006817b8=@lrcHost_006817b8@16")
#pragma comment(linker, "/include:@lrcHost_006817b8@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006818dc=@lrcHost_006818dc@16")
#pragma comment(linker, "/include:@lrcHost_006818dc@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681a1c=@lrcHost_00681a1c@16")
#pragma comment(linker, "/include:@lrcHost_00681a1c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681b54=@lrcHost_00681b54@16")
#pragma comment(linker, "/include:@lrcHost_00681b54@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681c78=@lrcHost_00681c78@16")
#pragma comment(linker, "/include:@lrcHost_00681c78@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681d94=@lrcHost_00681d94@16")
#pragma comment(linker, "/include:@lrcHost_00681d94@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00681eb0=@lrcHost_00681eb0@16")
#pragma comment(linker, "/include:@lrcHost_00681eb0@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00684e80=@lrcHost_00684e80@8")
#pragma comment(linker, "/include:@lrcHost_00684e80@8")
#pragma comment(linker, "/alternatename:_lrcTarget_00686c5c=@lrcHost_00686c5c@12")
#pragma comment(linker, "/include:@lrcHost_00686c5c@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686c78=@lrcHost_00686c78@16")
#pragma comment(linker, "/include:@lrcHost_00686c78@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00686cb0=@lrcHost_00686cb0@12")
#pragma comment(linker, "/include:@lrcHost_00686cb0@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686d04=@lrcHost_00686d04@12")
#pragma comment(linker, "/include:@lrcHost_00686d04@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686d20=@lrcHost_00686d20@12")
#pragma comment(linker, "/include:@lrcHost_00686d20@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686f54=@lrcHost_00686f54@12")
#pragma comment(linker, "/include:@lrcHost_00686f54@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686f7c=@lrcHost_00686f7c@16")
#pragma comment(linker, "/include:@lrcHost_00686f7c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00686fc4=@lrcHost_00686fc4@12")
#pragma comment(linker, "/include:@lrcHost_00686fc4@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00686ff4=@lrcHost_00686ff4@12")
#pragma comment(linker, "/include:@lrcHost_00686ff4@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00687028=@lrcHost_00687028@12")
#pragma comment(linker, "/include:@lrcHost_00687028@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00687058=@lrcHost_00687058@12")
#pragma comment(linker, "/include:@lrcHost_00687058@12")
#pragma comment(linker, "/alternatename:_lrcTarget_00687098=@lrcHost_00687098@16")
#pragma comment(linker, "/include:@lrcHost_00687098@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006870f0=@lrcHost_006870f0@16")
#pragma comment(linker, "/include:@lrcHost_006870f0@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687154=@lrcHost_00687154@16")
#pragma comment(linker, "/include:@lrcHost_00687154@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006871c4=@lrcHost_006871c4@16")
#pragma comment(linker, "/include:@lrcHost_006871c4@16")
#pragma comment(linker, "/alternatename:_lrcTarget_0068721c=@lrcHost_0068721c@16")
#pragma comment(linker, "/include:@lrcHost_0068721c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687278=@lrcHost_00687278@16")
#pragma comment(linker, "/include:@lrcHost_00687278@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006873e0=@lrcHost_006873e0@16")
#pragma comment(linker, "/include:@lrcHost_006873e0@16")
#pragma comment(linker, "/alternatename:_lrcTarget_0068744c=@lrcHost_0068744c@16")
#pragma comment(linker, "/include:@lrcHost_0068744c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006874b8=@lrcHost_006874b8@16")
#pragma comment(linker, "/include:@lrcHost_006874b8@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687524=@lrcHost_00687524@16")
#pragma comment(linker, "/include:@lrcHost_00687524@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687598=@lrcHost_00687598@20")
#pragma comment(linker, "/include:@lrcHost_00687598@20")
#pragma comment(linker, "/alternatename:_lrcTarget_0068763c=@lrcHost_0068763c@20")
#pragma comment(linker, "/include:@lrcHost_0068763c@20")
#pragma comment(linker, "/alternatename:_lrcTarget_006876fc=@lrcHost_006876fc@20")
#pragma comment(linker, "/include:@lrcHost_006876fc@20")
#pragma comment(linker, "/alternatename:_lrcTarget_006877cc=@lrcHost_006877cc@20")
#pragma comment(linker, "/include:@lrcHost_006877cc@20")
#pragma comment(linker, "/alternatename:_lrcTarget_0068788c=@lrcHost_0068788c@20")
#pragma comment(linker, "/include:@lrcHost_0068788c@20")
#pragma comment(linker, "/alternatename:_lrcTarget_00687918=@lrcHost_00687918@20")
#pragma comment(linker, "/include:@lrcHost_00687918@20")
#pragma comment(linker, "/alternatename:_lrcTarget_00687a7c=@lrcHost_00687a7c@16")
#pragma comment(linker, "/include:@lrcHost_00687a7c@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687b18=@lrcHost_00687b18@16")
#pragma comment(linker, "/include:@lrcHost_00687b18@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687b98=@lrcHost_00687b98@16")
#pragma comment(linker, "/include:@lrcHost_00687b98@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687c18=@lrcHost_00687c18@16")
#pragma comment(linker, "/include:@lrcHost_00687c18@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687c98=@lrcHost_00687c98@16")
#pragma comment(linker, "/include:@lrcHost_00687c98@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687d28=@lrcHost_00687d28@16")
#pragma comment(linker, "/include:@lrcHost_00687d28@16")
#pragma comment(linker, "/alternatename:_lrcTarget_00687da4=@lrcHost_00687da4@12")
#pragma comment(linker, "/include:@lrcHost_00687da4@12")
#pragma comment(linker, "/include:?Required@GameActorEngineServices@game@lrc@@SAAAV123@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_0068ca80=?PrepareNativeLodData@GameProcessCarModelVisual@game@lrc@@QAEPAUNativeCarModelLodResource@23@ABUCarModelSceneData@23@IAAVMaterialTextureResolver@shaders@dagor_native@@@Z")
#pragma comment(linker, "/include:?PrepareNativeLodData@GameProcessCarModelVisual@game@lrc@@QAEPAUNativeCarModelLodResource@23@ABUCarModelSceneData@23@IAAVMaterialTextureResolver@shaders@dagor_native@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0068dfb4=@lrcRegisterManagedTexture@16")
#pragma comment(linker, "/include:@lrcRegisterManagedTexture@16")
#pragma comment(linker, "/include:?UnregisterManagedTexture@resources@lrc@@YAXAAVManagedTextureManager@12@H@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00693488=_lrcExp_00693488")
#pragma comment(linker, "/include:_lrcExp_00693488")
#pragma comment(linker, "/alternatename:_lrcTarget_006934c4=_lrcExp_006934c4")
#pragma comment(linker, "/include:_lrcExp_006934c4")
#pragma comment(linker, "/alternatename:_lrcTarget_006934cc=_lrcExp_006934cc")
#pragma comment(linker, "/include:_lrcExp_006934cc")
#pragma comment(linker, "/alternatename:_lrcTarget_006934dc=_lrcExp_006934dc")
#pragma comment(linker, "/include:_lrcExp_006934dc")
#pragma comment(linker, "/alternatename:_lrcTarget_006934e8=_lrcExp_006934e8")
#pragma comment(linker, "/include:_lrcExp_006934e8")
#pragma comment(linker, "/alternatename:_lrcTarget_006934f4=_lrcExp_006934f4")
#pragma comment(linker, "/include:_lrcExp_006934f4")
#pragma comment(linker, "/alternatename:_lrcTarget_006935c8=_lrcHost_006935c8")
#pragma comment(linker, "/include:_lrcHost_006935c8")
#pragma comment(linker, "/alternatename:_lrcTarget_00694ca0=@lrcHost_00694ca0@48")
#pragma comment(linker, "/include:@lrcHost_00694ca0@48")
#pragma comment(linker, "/alternatename:_lrcTarget_00697064=_lrcExp_00697064")
#pragma comment(linker, "/include:_lrcExp_00697064")
#pragma comment(linker, "/alternatename:_lrcTarget_006971d4=_lrcExp_006971d4")
#pragma comment(linker, "/include:_lrcExp_006971d4")
#pragma comment(linker, "/alternatename:_lrcTarget_00697244=_lrcExp_00697244")
#pragma comment(linker, "/include:_lrcExp_00697244")
#pragma comment(linker, "/alternatename:_lrcTarget_00697278=_lrcExp_00697278")
#pragma comment(linker, "/include:_lrcExp_00697278")
#pragma comment(linker, "/alternatename:_lrcTarget_00697dcc=_lrcExp_00697dcc")
#pragma comment(linker, "/include:_lrcExp_00697dcc")
#pragma comment(linker, "/alternatename:_lrcTarget_0069842c=_lrcExp_0069842c")
#pragma comment(linker, "/include:_lrcExp_0069842c")
#pragma comment(linker, "/alternatename:_lrcTarget_00698440=_lrcExp_00698440")
#pragma comment(linker, "/include:_lrcExp_00698440")
#pragma comment(linker, "/alternatename:_lrcTarget_00698448=_lrcExp_00698448")
#pragma comment(linker, "/include:_lrcExp_00698448")
#pragma comment(linker, "/alternatename:_lrcTarget_006984a8=_lrcExp_006984a8")
#pragma comment(linker, "/include:_lrcExp_006984a8")
#pragma comment(linker, "/alternatename:_lrcTarget_006984c8=_lrcExp_006984c8")
#pragma comment(linker, "/include:_lrcExp_006984c8")
#pragma comment(linker, "/alternatename:_lrcTarget_006984e8=_lrcExp_006984e8")
#pragma comment(linker, "/include:_lrcExp_006984e8")
#pragma comment(linker, "/alternatename:_lrcTarget_00698508=_lrcExp_00698508")
#pragma comment(linker, "/include:_lrcExp_00698508")
#pragma comment(linker, "/alternatename:_lrcTarget_00698578=_lrcExp_00698578")
#pragma comment(linker, "/include:_lrcExp_00698578")
#pragma comment(linker, "/alternatename:_lrcTarget_00698968=?releaseAnyMemory@lrc_score_host@@YIXPAX@Z")
#pragma comment(linker, "/include:?releaseAnyMemory@lrc_score_host@@YIXPAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_00698c88=@lrcHost_00698c88@12")
#pragma comment(linker, "/include:@lrcHost_00698c88@12")
#pragma comment(linker, "/alternatename:_lrcTarget_0069900c=?EntryText@GameLocalizationBridge@game@lrc@@SAPBDPBUNativeGameLocalizationEntry@23@@Z")
#pragma comment(linker, "/include:?EntryText@GameLocalizationBridge@game@lrc@@SAPBDPBUNativeGameLocalizationEntry@23@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0069a740=_lrcExp_0069a740")
#pragma comment(linker, "/include:_lrcExp_0069a740")
#pragma comment(linker, "/alternatename:_lrcTarget_0069a968=_lrcExp_0069a968")
#pragma comment(linker, "/include:_lrcExp_0069a968")
#pragma comment(linker, "/alternatename:_lrcTarget_0069adc4=_lrcExp_0069adc4")
#pragma comment(linker, "/include:_lrcExp_0069adc4")
#pragma comment(linker, "/alternatename:_lrcTarget_0069ae14=_lrcExp_0069ae14")
#pragma comment(linker, "/include:_lrcExp_0069ae14")
#pragma comment(linker, "/alternatename:_lrcTarget_0069af88=_lrcExp_0069af88")
#pragma comment(linker, "/include:_lrcExp_0069af88")
#pragma comment(linker, "/alternatename:_lrcTarget_0069b148=_lrcExp_0069b148")
#pragma comment(linker, "/include:_lrcExp_0069b148")
#pragma comment(linker, "/alternatename:_lrcTarget_0069b394=_lrcExp_0069b394")
#pragma comment(linker, "/include:_lrcExp_0069b394")
#pragma comment(linker, "/alternatename:_lrcTarget_0069b4cc=_lrcExp_0069b4cc")
#pragma comment(linker, "/include:_lrcExp_0069b4cc")
#pragma comment(linker, "/alternatename:_lrcTarget_0069cea8=_lrcExp_0069cea8")
#pragma comment(linker, "/include:_lrcExp_0069cea8")
#pragma comment(linker, "/alternatename:_lrcTarget_0069d794=_lrcExp_0069d794")
#pragma comment(linker, "/include:_lrcExp_0069d794")
#pragma comment(linker, "/alternatename:_lrcTarget_0069e060=_lrcExp_0069e060")
#pragma comment(linker, "/include:_lrcExp_0069e060")
#pragma comment(linker, "/alternatename:_lrcTarget_0069e288=_lrcExp_0069e288")
#pragma comment(linker, "/include:_lrcExp_0069e288")
#pragma comment(linker, "/alternatename:_lrcTarget_0069e714=_lrcExp_0069e714")
#pragma comment(linker, "/include:_lrcExp_0069e714")
#pragma comment(linker, "/alternatename:_lrcTarget_0069e7f8=_lrcExp_0069e7f8")
#pragma comment(linker, "/include:_lrcExp_0069e7f8")
#pragma comment(linker, "/alternatename:_lrcTarget_0069f48c=_lrcExp_0069f48c")
#pragma comment(linker, "/include:_lrcExp_0069f48c")
#pragma comment(linker, "/alternatename:_lrcTarget_0069fb1c=_lrcExp_0069fb1c")
#pragma comment(linker, "/include:_lrcExp_0069fb1c")
#pragma comment(linker, "/alternatename:_lrcTarget_0069fcd0=_lrcExp_0069fcd0")
#pragma comment(linker, "/include:_lrcExp_0069fcd0")
#pragma comment(linker, "/alternatename:_lrcTarget_006a0564=_lrcExp_006a0564")
#pragma comment(linker, "/include:_lrcExp_006a0564")
#pragma comment(linker, "/alternatename:_lrcTarget_006a062c=_lrcExp_006a062c")
#pragma comment(linker, "/include:_lrcExp_006a062c")
#pragma comment(linker, "/alternatename:_lrcTarget_006a0688=_lrcExp_006a0688")
#pragma comment(linker, "/include:_lrcExp_006a0688")
#pragma comment(linker, "/alternatename:_lrcTarget_006a088c=_lrcExp_006a088c")
#pragma comment(linker, "/include:_lrcExp_006a088c")
#pragma comment(linker, "/alternatename:_lrcTarget_006a08c8=_lrcExp_006a08c8")
#pragma comment(linker, "/include:_lrcExp_006a08c8")
#pragma comment(linker, "/alternatename:_lrcTarget_006a1544=_lrcExp_006a1544")
#pragma comment(linker, "/include:_lrcExp_006a1544")
#pragma comment(linker, "/alternatename:_lrcTarget_006a1fd4=_lrcExp_006a1fd4")
#pragma comment(linker, "/include:_lrcExp_006a1fd4")
#pragma comment(linker, "/alternatename:_lrcTarget_006a31f8=_lrcExp_006a31f8")
#pragma comment(linker, "/include:_lrcExp_006a31f8")
#pragma comment(linker, "/alternatename:_lrcTarget_006a5824=?PreloadAt@GameProcessStreamingEnvironment@game@lrc@@QAEXABUPosition@streaming@3@M@Z")
#pragma comment(linker, "/include:?PreloadAt@GameProcessStreamingEnvironment@game@lrc@@QAEXABUPosition@streaming@3@M@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8680=?DrawNativeGameSceneDiagnosticEnvironment@game@lrc@@YIXPAUNativeGameSceneDiagnosticEnvironment@12@PAXH@Z")
#pragma comment(linker, "/include:?DrawNativeGameSceneDiagnosticEnvironment@game@lrc@@YIXPAUNativeGameSceneDiagnosticEnvironment@12@PAXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006a86bc=?AdvanceNativeGameSceneDiagnosticEnvironment@game@lrc@@YIXPAUNativeGameSceneDiagnosticEnvironment@12@PAXM@Z")
#pragma comment(linker, "/include:?AdvanceNativeGameSceneDiagnosticEnvironment@game@lrc@@YIXPAUNativeGameSceneDiagnosticEnvironment@12@PAXM@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8710=_lrcExp_006a8710")
#pragma comment(linker, "/include:_lrcExp_006a8710")
#pragma comment(linker, "/alternatename:_lrcTarget_006a87b0=_lrcExp_006a87b0")
#pragma comment(linker, "/include:_lrcExp_006a87b0")
#pragma comment(linker, "/alternatename:_lrcTarget_006a880c=_lrcExp_006a880c")
#pragma comment(linker, "/include:_lrcExp_006a880c")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8900=_lrcExp_006a8900")
#pragma comment(linker, "/include:_lrcExp_006a8900")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8920=_lrcExp_006a8920")
#pragma comment(linker, "/include:_lrcExp_006a8920")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8d64=_lrcExp_006a8d64")
#pragma comment(linker, "/include:_lrcExp_006a8d64")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8e08=_lrcExp_006a8e08")
#pragma comment(linker, "/include:_lrcExp_006a8e08")
#pragma comment(linker, "/alternatename:_lrcTarget_006a8f68=_lrcExp_006a8f68")
#pragma comment(linker, "/include:_lrcExp_006a8f68")
#pragma comment(linker, "/alternatename:_lrcTarget_006a9984=_lrcExp_006a9984")
#pragma comment(linker, "/include:_lrcExp_006a9984")
#pragma comment(linker, "/alternatename:_lrcTarget_006a9c58=_lrcExp_006a9c58")
#pragma comment(linker, "/include:_lrcExp_006a9c58")
#pragma comment(linker, "/alternatename:_lrcTarget_006aac80=_lrcExp_006aac80")
#pragma comment(linker, "/include:_lrcExp_006aac80")
#pragma comment(linker, "/alternatename:_lrcTarget_006aac88=_lrcExp_006aac88")
#pragma comment(linker, "/include:_lrcExp_006aac88")
#pragma comment(linker, "/alternatename:_lrcTarget_006ab704=_lrcExp_006ab704")
#pragma comment(linker, "/include:_lrcExp_006ab704")
#pragma comment(linker, "/alternatename:_lrcTarget_006ab8f0=_lrcExp_006ab8f0")
#pragma comment(linker, "/include:_lrcExp_006ab8f0")
#pragma comment(linker, "/alternatename:_lrcTarget_006abe94=_lrcExp_006abe94")
#pragma comment(linker, "/include:_lrcExp_006abe94")
#pragma comment(linker, "/include:_lrcExp_006ac024")
#pragma comment(linker, "/alternatename:_lrcTarget_006ac0ac=_lrcExp_006ac0ac")
#pragma comment(linker, "/include:_lrcExp_006ac0ac")
#pragma comment(linker, "/alternatename:_lrcTarget_006ac21c=_lrcExp_006ac21c")
#pragma comment(linker, "/include:_lrcExp_006ac21c")
#pragma comment(linker, "/alternatename:_lrcTarget_006ac278=_lrcExp_006ac278")
#pragma comment(linker, "/include:_lrcExp_006ac278")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae418=_lrcExp_006ae418")
#pragma comment(linker, "/include:_lrcExp_006ae418")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae428=_lrcExp_006ae428")
#pragma comment(linker, "/include:_lrcExp_006ae428")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae4bc=_lrcExp_006ae4bc")
#pragma comment(linker, "/include:_lrcExp_006ae4bc")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae4e4=_lrcExp_006ae4e4")
#pragma comment(linker, "/include:_lrcExp_006ae4e4")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae650=_lrcExp_006ae650")
#pragma comment(linker, "/include:_lrcExp_006ae650")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae66c=_lrcExp_006ae66c")
#pragma comment(linker, "/include:_lrcExp_006ae66c")
#pragma comment(linker, "/alternatename:_lrcTarget_006ae8b8=_lrcExp_006ae8b8")
#pragma comment(linker, "/include:_lrcExp_006ae8b8")
#pragma comment(linker, "/alternatename:_lrcTarget_006b0078=_lrcExp_006b0078")
#pragma comment(linker, "/include:_lrcExp_006b0078")
#pragma comment(linker, "/alternatename:_lrcTarget_006b0594=_lrcExp_006b0594")
#pragma comment(linker, "/include:_lrcExp_006b0594")
#pragma comment(linker, "/alternatename:_lrcTarget_006b05ac=_lrcExp_006b05ac")
#pragma comment(linker, "/include:_lrcExp_006b05ac")
#pragma comment(linker, "/alternatename:_lrcTarget_006b0658=_lrcExp_006b0658")
#pragma comment(linker, "/include:_lrcExp_006b0658")
#pragma comment(linker, "/alternatename:_lrcTarget_006b06b4=_lrcExp_006b06b4")
#pragma comment(linker, "/include:_lrcExp_006b06b4")
#pragma comment(linker, "/alternatename:_lrcTarget_006b16cc=_lrcExp_006b16cc")
#pragma comment(linker, "/include:_lrcExp_006b16cc")
#pragma comment(linker, "/alternatename:_lrcTarget_006b1c3c=_lrcExp_006b1c3c")
#pragma comment(linker, "/include:_lrcExp_006b1c3c")
#pragma comment(linker, "/alternatename:_lrcTarget_006b3358=_lrcExp_006b3358")
#pragma comment(linker, "/include:_lrcExp_006b3358")
#pragma comment(linker, "/alternatename:_lrcTarget_006b3ff8=_lrcExp_006b3ff8")
#pragma comment(linker, "/include:_lrcExp_006b3ff8")
#pragma comment(linker, "/alternatename:_lrcTarget_006b504c=_lrcExp_006b504c")
#pragma comment(linker, "/include:_lrcExp_006b504c")
#pragma comment(linker, "/alternatename:_lrcTarget_006b5cd0=_lrcExp_006b5cd0")
#pragma comment(linker, "/include:_lrcExp_006b5cd0")
#pragma comment(linker, "/alternatename:_lrcTarget_006b5d18=_lrcExp_006b5d18")
#pragma comment(linker, "/include:_lrcExp_006b5d18")
#pragma comment(linker, "/alternatename:_lrcTarget_006b6064=_lrcExp_006b6064")
#pragma comment(linker, "/include:_lrcExp_006b6064")
#pragma comment(linker, "/alternatename:_lrcTarget_006b68d8=_lrcExp_006b68d8")
#pragma comment(linker, "/include:_lrcExp_006b68d8")
#pragma comment(linker, "/alternatename:_lrcTarget_006b6b00=_lrcExp_006b6b00")
#pragma comment(linker, "/include:_lrcExp_006b6b00")
#pragma comment(linker, "/alternatename:_lrcTarget_006b6d28=_lrcExp_006b6d28")
#pragma comment(linker, "/include:_lrcExp_006b6d28")
#pragma comment(linker, "/alternatename:_lrcTarget_006b6e2c=_lrcExp_006b6e2c")
#pragma comment(linker, "/include:_lrcExp_006b6e2c")
#pragma comment(linker, "/alternatename:_lrcTarget_006b6fb0=_lrcExp_006b6fb0")
#pragma comment(linker, "/include:_lrcExp_006b6fb0")
#pragma comment(linker, "/alternatename:_lrcTarget_006b715c=_lrcExp_006b715c")
#pragma comment(linker, "/include:_lrcExp_006b715c")
#pragma comment(linker, "/alternatename:_lrcTarget_006b7234=_lrcExp_006b7234")
#pragma comment(linker, "/include:_lrcExp_006b7234")
#pragma comment(linker, "/alternatename:_lrcTarget_006c03bc=@lrcResourceAcquireName@8")
#pragma comment(linker, "/include:@lrcResourceAcquireName@8")
#pragma comment(linker, "/alternatename:_lrcTarget_006c03d0=@lrcResourceId@4")
#pragma comment(linker, "/include:@lrcResourceId@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006c03d8=@lrcResourceAcquireId@4")
#pragma comment(linker, "/include:@lrcResourceAcquireId@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006c05e0=@lrcResourceRelease@4")
#pragma comment(linker, "/include:@lrcResourceRelease@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006c0620=@lrcResourceReleaseId@4")
#pragma comment(linker, "/include:@lrcResourceReleaseId@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006c1d4c=@lrcResourceId@4")
#pragma comment(linker, "/include:@lrcResourceId@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006d127c=?SelectRaceSceneTiming@game@lrc@@YIXPAUNativeHudSceneTiming@12@@Z")
#pragma comment(linker, "/include:?SelectRaceSceneTiming@game@lrc@@YIXPAUNativeHudSceneTiming@12@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006d22d8=?GameCurrentScene@game@lrc@@YAPAUNativeReplaySceneActivation@12@XZ")
#pragma comment(linker, "/include:?GameCurrentScene@game@lrc@@YAPAUNativeReplaySceneActivation@12@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6280=_lrcExp_006d6280")
#pragma comment(linker, "/include:_lrcExp_006d6280")
#pragma comment(linker, "/alternatename:_lrcTarget_006d62a0=_lrcExp_006d62a0")
#pragma comment(linker, "/include:_lrcExp_006d62a0")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6634=_lrcExp_006d6634")
#pragma comment(linker, "/include:_lrcExp_006d6634")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6ad0=_lrcExp_006d6ad0")
#pragma comment(linker, "/include:_lrcExp_006d6ad0")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6b20=_lrcExp_006d6b20")
#pragma comment(linker, "/include:_lrcExp_006d6b20")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6cac=_lrcExp_006d6cac")
#pragma comment(linker, "/include:_lrcExp_006d6cac")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6d18=_lrcExp_006d6d18")
#pragma comment(linker, "/include:_lrcExp_006d6d18")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6e80=_lrcExp_006d6e80")
#pragma comment(linker, "/include:_lrcExp_006d6e80")
#pragma comment(linker, "/alternatename:_lrcTarget_006d6f88=?UpdateGameSectorTree@game@lrc@@YIXPAUNativeGameSectorNode@12@@Z")
#pragma comment(linker, "/include:?UpdateGameSectorTree@game@lrc@@YIXPAUNativeGameSectorNode@12@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006d72d4=?InitializeGameSectorTree@game@lrc@@YIPAUNativeGameSectorTree@12@PAU312@@Z")
#pragma comment(linker, "/include:?InitializeGameSectorTree@game@lrc@@YIPAUNativeGameSectorTree@12@PAU312@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006d7308=_lrcExp_006d7308")
#pragma comment(linker, "/include:_lrcExp_006d7308")
#pragma comment(linker, "/alternatename:_lrcTarget_006d81d8=_lrcExp_006d81d8")
#pragma comment(linker, "/include:_lrcExp_006d81d8")
#pragma comment(linker, "/alternatename:_lrcTarget_006d85b8=_lrcExp_006d85b8")
#pragma comment(linker, "/include:_lrcExp_006d85b8")
#pragma comment(linker, "/alternatename:_lrcTarget_006df4d0=@lrcGlobalNameAcquire@12")
#pragma comment(linker, "/include:@lrcGlobalNameAcquire@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006dfa14=@lrcGlobalNameAddRef@12")
#pragma comment(linker, "/include:@lrcGlobalNameAddRef@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006dfa3c=@lrcGlobalNameRelease@12")
#pragma comment(linker, "/include:@lrcGlobalNameRelease@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006dfb6c=@lrcGlobalNameText@12")
#pragma comment(linker, "/include:@lrcGlobalNameText@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006dfbb0=@lrcGlobalNameReferences@12")
#pragma comment(linker, "/include:@lrcGlobalNameReferences@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006e00c4=@lrcCameraGateCreateGroup@12")
#pragma comment(linker, "/include:@lrcCameraGateCreateGroup@12")
#pragma comment(linker, "/alternatename:_lrcTarget_006e02ac=@lrcCameraGateAddStage@16")
#pragma comment(linker, "/include:@lrcCameraGateAddStage@16")
#pragma comment(linker, "/alternatename:_lrcTarget_006e040c=?BindRaceCameraController@game@lrc@@YIPAUNativeReplaySceneGroup@12@PAUNativeCameraGateBacking@12@PAXPBXE@Z")
#pragma comment(linker, "/include:?BindRaceCameraController@game@lrc@@YIPAUNativeReplaySceneGroup@12@PAUNativeCameraGateBacking@12@PAXPBXE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006e0470=?SelectRaceCameraGroup@game@lrc@@YIXPAUNativeCameraGateBacking@12@PAXHE@Z")
#pragma comment(linker, "/include:?SelectRaceCameraGroup@game@lrc@@YIXPAUNativeCameraGateBacking@12@PAXHE@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006f1594=?CreateNewGamePreviewPosition@game@lrc@@YAPAUNativeNewGamePreviewPosition@12@XZ")
#pragma comment(linker, "/include:?CreateNewGamePreviewPosition@game@lrc@@YAPAUNativeNewGamePreviewPosition@12@XZ")
#pragma comment(linker, "/alternatename:_lrcTarget_006f9d34=@lrcLegacyMaterialName@4")
#pragma comment(linker, "/include:@lrcLegacyMaterialName@4")
#pragma comment(linker, "/alternatename:_lrcTarget_006fa74c=?ReleaseGameGuiPicture@game@lrc@@YIXHPAX@Z")
#pragma comment(linker, "/include:?ReleaseGameGuiPicture@game@lrc@@YIXHPAX@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006fa954=?GetGameGuiPictureDimensions@game@lrc@@YIEHPAUGuiPicturePoint@gui@2@0@Z")
#pragma comment(linker, "/include:?GetGameGuiPictureDimensions@game@lrc@@YIEHPAUGuiPicturePoint@gui@2@0@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_006fac10=?AcquireGameGuiPicture@game@lrc@@YIHPBDPAHPAUGuiPicturePoint@gui@2@@Z")
#pragma comment(linker, "/include:?AcquireGameGuiPicture@game@lrc@@YIHPBDPAHPAUGuiPicturePoint@gui@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0070f64c=_lrcExp_0070f64c")
#pragma comment(linker, "/include:_lrcExp_0070f64c")
#pragma comment(linker, "/alternatename:_lrcTarget_00710194=_lrcExp_00710194")
#pragma comment(linker, "/include:_lrcExp_00710194")
#pragma comment(linker, "/alternatename:_lrcTarget_00710a58=_lrcExp_00710a58")
#pragma comment(linker, "/include:_lrcExp_00710a58")
#pragma comment(linker, "/alternatename:_lrcTarget_00711754=_lrcExp_00711754")
#pragma comment(linker, "/include:_lrcExp_00711754")
#pragma comment(linker, "/alternatename:_lrcTarget_00711a8c=_lrcExp_00711a8c")
#pragma comment(linker, "/include:_lrcExp_00711a8c")
#pragma comment(linker, "/alternatename:_lrcTarget_00711c20=_lrcExp_00711c20")
#pragma comment(linker, "/include:_lrcExp_00711c20")
#pragma comment(linker, "/alternatename:_lrcTarget_00713150=_lrcExp_00713150")
#pragma comment(linker, "/include:_lrcExp_00713150")
#pragma comment(linker, "/alternatename:_lrcTarget_00714d50=_lrcExp_00714d50")
#pragma comment(linker, "/include:_lrcExp_00714d50")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bb98=_lrcExp_0071bb98")
#pragma comment(linker, "/include:_lrcExp_0071bb98")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bbb8=_lrcExp_0071bbb8")
#pragma comment(linker, "/include:_lrcExp_0071bbb8")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bc94=_lrcExp_0071bc94")
#pragma comment(linker, "/include:_lrcExp_0071bc94")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bd30=_lrcExp_0071bd30")
#pragma comment(linker, "/include:_lrcExp_0071bd30")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bef0=_lrcExp_0071bef0")
#pragma comment(linker, "/include:_lrcExp_0071bef0")
#pragma comment(linker, "/alternatename:_lrcTarget_0071bf58=_lrcExp_0071bf58")
#pragma comment(linker, "/include:_lrcExp_0071bf58")
#pragma comment(linker, "/alternatename:_lrcTarget_0071c008=_lrcExp_0071c008")
#pragma comment(linker, "/include:_lrcExp_0071c008")
#pragma comment(linker, "/alternatename:_lrcTarget_0071c1e4=_lrcExp_0071c1e4")
#pragma comment(linker, "/include:_lrcExp_0071c1e4")
#pragma comment(linker, "/alternatename:_lrcTarget_0071c22c=_lrcExp_0071c22c")
#pragma comment(linker, "/include:_lrcExp_0071c22c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071c254=_lrcExp_0071c254")
#pragma comment(linker, "/include:_lrcExp_0071c254")
#pragma comment(linker, "/alternatename:_lrcTarget_0071c2d4=_lrcExp_0071c2d4")
#pragma comment(linker, "/include:_lrcExp_0071c2d4")
#pragma comment(linker, "/alternatename:_lrcTarget_0071cb0c=_lrcExp_0071cb0c")
#pragma comment(linker, "/include:_lrcExp_0071cb0c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071d388=_lrcExp_0071d388")
#pragma comment(linker, "/include:_lrcExp_0071d388")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e010=_lrcExp_0071e010")
#pragma comment(linker, "/include:_lrcExp_0071e010")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e020=_lrcExp_0071e020")
#pragma comment(linker, "/include:_lrcExp_0071e020")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e17c=_lrcExp_0071e17c")
#pragma comment(linker, "/include:_lrcExp_0071e17c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e20c=_lrcExp_0071e20c")
#pragma comment(linker, "/include:_lrcExp_0071e20c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e3d8=_lrcExp_0071e3d8")
#pragma comment(linker, "/include:_lrcExp_0071e3d8")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e580=_lrcExp_0071e580")
#pragma comment(linker, "/include:_lrcExp_0071e580")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e5ac=_lrcExp_0071e5ac")
#pragma comment(linker, "/include:_lrcExp_0071e5ac")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e5f8=_lrcExp_0071e5f8")
#pragma comment(linker, "/include:_lrcExp_0071e5f8")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e724=_lrcExp_0071e724")
#pragma comment(linker, "/include:_lrcExp_0071e724")
#pragma comment(linker, "/alternatename:_lrcTarget_0071e898=_lrcExp_0071e898")
#pragma comment(linker, "/include:_lrcExp_0071e898")
#pragma comment(linker, "/alternatename:_lrcTarget_0071ed8c=_lrcExp_0071ed8c")
#pragma comment(linker, "/include:_lrcExp_0071ed8c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071ee3c=_lrcExp_0071ee3c")
#pragma comment(linker, "/include:_lrcExp_0071ee3c")
#pragma comment(linker, "/alternatename:_lrcTarget_0071eed4=_lrcExp_0071eed4")
#pragma comment(linker, "/include:_lrcExp_0071eed4")
#pragma comment(linker, "/alternatename:_lrcTarget_0071eee4=_lrcExp_0071eee4")
#pragma comment(linker, "/include:_lrcExp_0071eee4")
#pragma comment(linker, "/alternatename:_lrcTarget_0071f5b0=_lrcExp_0071f5b0")
#pragma comment(linker, "/include:_lrcExp_0071f5b0")
#pragma comment(linker, "/alternatename:_lrcTarget_00770e14=_lrcExp_00770e14")
#pragma comment(linker, "/include:_lrcExp_00770e14")
#pragma comment(linker, "/alternatename:_lrcTarget_00772858=_lrcExp_00772858")
#pragma comment(linker, "/include:_lrcExp_00772858")
#pragma comment(linker, "/alternatename:_lrcTarget_00794774=_lrcExp_00794774")
#pragma comment(linker, "/include:_lrcExp_00794774")
#pragma comment(linker, "/alternatename:_lrcTarget_00794804=_lrcExp_00794804")
#pragma comment(linker, "/include:_lrcExp_00794804")
#pragma comment(linker, "/alternatename:_lrcTarget_00795a68=_lrcExp_00795a68")
#pragma comment(linker, "/include:_lrcExp_00795a68")
#pragma comment(linker, "/alternatename:_lrcTarget_00795b54=_lrcExp_00795b54")
#pragma comment(linker, "/include:_lrcExp_00795b54")
#pragma comment(linker, "/alternatename:_lrcTarget_00795be0=_lrcExp_00795be0")
#pragma comment(linker, "/include:_lrcExp_00795be0")
#pragma comment(linker, "/alternatename:_lrcTarget_00795c9c=_lrcExp_00795c9c")
#pragma comment(linker, "/include:_lrcExp_00795c9c")
#pragma comment(linker, "/alternatename:_lrcTarget_00795cc4=_lrcExp_00795cc4")
#pragma comment(linker, "/include:_lrcExp_00795cc4")
#pragma comment(linker, "/alternatename:_lrcTarget_00797328=@lrcHost_00797328@20")
#pragma comment(linker, "/include:@lrcHost_00797328@20")
#pragma comment(linker, "/alternatename:_lrcTarget_00797620=@lrcHost_00797620@20")
#pragma comment(linker, "/include:@lrcHost_00797620@20")
#pragma comment(linker, "/alternatename:_lrcTarget_00797f8c=@lrcHost_00797f8c@4")
#pragma comment(linker, "/include:@lrcHost_00797f8c@4")
#pragma comment(linker, "/alternatename:_lrcTarget_00798168=@lrcHost_00798168@16")
#pragma comment(linker, "/include:@lrcHost_00798168@16")
#pragma comment(linker, "/alternatename:_lrcTarget_007984dc=@lrcHost_007984dc@4")
#pragma comment(linker, "/include:@lrcHost_007984dc@4")
#pragma comment(linker, "/alternatename:_lrcTarget_007991cc=@lrcHost_007991cc@4")
#pragma comment(linker, "/include:@lrcHost_007991cc@4")
#pragma comment(linker, "/alternatename:_lrcTarget_0079999c=?PhysicalIniSectionPoint2@game@lrc@@YIPAUVector2@foundation@2@PBUIniSection@42@PAXPAU342@PBDPBU342@@Z")
#pragma comment(linker, "/include:?PhysicalIniSectionPoint2@game@lrc@@YIPAUVector2@foundation@2@PBUIniSection@42@PAXPAU342@PBDPBU342@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0079cb54=?openFile@lrc_score_host@@YIPAUNativeScoreFile@@PBDH@Z")
#pragma comment(linker, "/include:?openFile@lrc_score_host@@YIPAUNativeScoreFile@@PBDH@Z")
#pragma comment(linker, "/include:?readFile@lrc_score_host@@YIXPAUNativeScoreFile@@PAXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_0079d02c=?fileSize@lrc_score_host@@YIHPAUNativeScoreFile@@@Z")
#pragma comment(linker, "/include:?fileSize@lrc_score_host@@YIHPAUNativeScoreFile@@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_007a0528=_lrcExp_007a0528")
#pragma comment(linker, "/include:_lrcExp_007a0528")
#pragma comment(linker, "/alternatename:_lrcTarget_007a0598=_lrcExp_007a0598")
#pragma comment(linker, "/include:_lrcExp_007a0598")
#pragma comment(linker, "/alternatename:_lrcTarget_007a09b8=_lrcExp_007a09b8")
#pragma comment(linker, "/include:_lrcExp_007a09b8")
#pragma comment(linker, "/alternatename:_lrcTarget_007a2ca4=?DestroyGameNativeModuleBase@game@lrc@@YIXPAUModuleRecord@foundation@2@@Z")
#pragma comment(linker, "/include:?DestroyGameNativeModuleBase@game@lrc@@YIXPAUModuleRecord@foundation@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_007a3260=?ForceShutdownGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@@Z")
#pragma comment(linker, "/include:?ForceShutdownGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_007a3274=?InitializeGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@PAXI@Z")
#pragma comment(linker, "/include:?InitializeGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@PAXI@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_007a32c0=?ShutdownGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@PAXI@Z")
#pragma comment(linker, "/include:?ShutdownGameNativeModule@game@lrc@@YIXPAUModuleRecord@foundation@2@PAXI@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_007a7e74=_lrcExp_007a7e74")
#pragma comment(linker, "/include:_lrcExp_007a7e74")
#pragma comment(linker, "/alternatename:_lrcTarget_007bf570=__alloca_probe")
#pragma comment(linker, "/include:__alloca_probe")
#pragma comment(linker, "/alternatename:_lrcTarget_007c2fd0=__alldiv")
#pragma comment(linker, "/include:__alldiv")
#pragma comment(linker, "/alternatename:_lrcTarget_007ef7e8=_lrcPhysicalFalse")
#pragma comment(linker, "/include:_lrcPhysicalFalse")
#pragma comment(linker, "/alternatename:_lrcTarget_00803f64=_lrcExp_00803f64")
#pragma comment(linker, "/include:_lrcExp_00803f64")
#pragma comment(linker, "/alternatename:_lrcTarget_008076ec=_lrcExp_008076ec")
#pragma comment(linker, "/include:_lrcExp_008076ec")
#pragma comment(linker, "/alternatename:_lrcTarget_008963f4=?ResolveNativeCitySceneTexture@game@lrc@@YIHPAUNativeCitySceneTextureResolver@12@PAXH@Z")
#pragma comment(linker, "/include:?ResolveNativeCitySceneTexture@game@lrc@@YIHPAUNativeCitySceneTextureResolver@12@PAXH@Z")
#pragma comment(linker, "/alternatename:_lrcTarget_008a6138=_lrcExp_008a6138")
#pragma comment(linker, "/include:_lrcExp_008a6138")
#pragma comment(linker, "/alternatename:_lrcTarget_008d5024=_lrcExp_008d5024")
#pragma comment(linker, "/include:_lrcExp_008d5024")
#pragma comment(linker, "/alternatename:_lrcTarget_008d5cfc=_lrcExp_008d5cfc")
#pragma comment(linker, "/include:_lrcExp_008d5cfc")
#pragma comment(linker, "/alternatename:_lrcTarget_008d646c=_lrcExp_008d646c")
#pragma comment(linker, "/include:_lrcExp_008d646c")
extern "C" void* lrcVt_009bc038[15] = {};
extern "C" void* lrcVt_009bc3d4[3] = {};
extern "C" void* lrcVt_009bc3e0[10] = {};
extern "C" void* lrcVt_009bc3f8[13] = {};
extern "C" void* lrcVt_009bc410[7] = {};
extern "C" void* lrcVt_009bc440[27] = {};
extern "C" void* lrcVt_009bc4c0[18] = {};
extern "C" void* lrcVt_009bc780[29] = {};
extern "C" void* lrcVt_009be070[7] = {};
extern "C" void* lrcVt_009becb0[40] = {};
extern "C" void* lrcVt_009beccc[33] = {};
extern "C" void* lrcVt_009becd0[32] = {};
extern "C" void* lrcVt_009bed20[12] = {};
extern "C" void* lrcVt_009bf120[12] = {};
extern "C" void* lrcVt_009bf800[6] = {};
extern "C" void* lrcVt_009c1068[64] = {};
extern "C" void* lrcVt_009c1108[2] = {};
extern "C" void* lrcVt_009c1150[2] = {};
extern "C" void* lrcVt_009c1158[2] = {};
extern "C" void* lrcVt_009c6160[1] = {};
extern "C" void* lrcVt_009c6b88[4] = {};
extern "C" void* lrcVt_009c6b9c[9] = {};
extern "C" void* lrcVt_009c72e0[42] = {};
extern "C" void* lrcVt_009c72f8[36] = {};
extern "C" void* lrcVt_009c7370[6] = {};
extern "C" void* lrcVt_009c7714[7] = {};
extern "C" void* lrcVt_009c7730[5] = {};
extern "C" void* lrcVt_009c7d60[45] = {};
extern "C" void* lrcVt_009c9388[48] = {};
extern "C" void* lrcVt_009c93a4[41] = {};
extern "C" void* lrcVt_009c93d8[28] = {};
extern "C" void* lrcVt_009c9460[64] = {};
extern "C" void* lrcVt_009c9520[51] = {};
extern "C" void* lrcVt_009c9600[7] = {};
extern "C" void* lrcVt_009c96e0[6] = {};
extern "C" void* lrcVt_009c97c0[2] = {};
extern "C" void* lrcVt_009c97c8[2] = {};
extern "C" void* lrcVt_009c97d0[4] = {};
extern "C" void* lrcVt_009c97e0[14] = {};
extern "C" void* lrcVt_009c9818[2] = {};
extern "C" void* lrcVt_009cb3b0[14] = {};
extern "C" void* lrcVt_009cb414[14] = {};
extern "C" void* lrcVt_009cb44c[14] = {};
extern "C" void* lrcVt_009cb484[14] = {};
extern "C" void* lrcVt_009cb4bc[14] = {};
extern "C" void* lrcVt_009cb4f4[14] = {};
extern "C" void* lrcVt_009cb52c[14] = {};
extern "C" void* lrcVt_009cb564[14] = {};
extern "C" void* lrcVt_009cb59c[56] = {};
extern "C" void* lrcVt_009cb5d4[42] = {};
extern "C" void* lrcVt_009cb60c[28] = {};
extern "C" void* lrcVt_009cb644[14] = {};
extern "C" void* lrcVt_009d08a0[1] = {};
extern "C" void* lrcVt_009d11b0[2] = {};
extern "C" void* lrcVt_009d11b4[1] = {};
extern "C" void* lrcVt_009d32f8[13] = {};
extern "C" void* lrcVt_009d6218[4] = {};
extern "C" void* lrcVt_009d6228[7] = {};
extern "C" void* lrcVt_009d85e0[29] = {};
extern "C" void* lrcVt_009d861c[14] = {};
extern "C" void* lrcVt_009d8638[7] = {};
extern "C" void* lrcVt_009dc400[51] = {};
extern "C" void* lrcVt_009dc4e0[7] = {};
extern "C" void* lrcVt_009dc5c0[6] = {};
extern "C" void* lrcVt_009dc6a0[6] = {};
extern "C" void* lrcVt_009dc6b0[2] = {};
extern "C" void* lrcVt_009e2d90[15] = {};
extern "C" void* lrcVt_009e5500[4] = {};
extern "C" void* lrcVt_009e7a20[4] = {};
extern "C" void* lrcVt_009e7a40[47] = {};
extern "C" void* lrcVt_009e7ac0[15] = {};
extern "C" void* lrcVt_009e7ac4[14] = {};
extern "C" void* lrcVt_009e7b00[24] = {};
extern "C" void* lrcVt_009e7ba0[64] = {};
extern "C" void* lrcVt_009e7c20[64] = {};
extern "C" void* lrcVt_009e7c40[64] = {};
extern "C" void* lrcVt_009e7c60[64] = {};
extern "C" void* lrcVt_009e7ce0[64] = {};
extern "C" void* lrcVt_009e7d60[64] = {};
extern "C" void* lrcVt_009e7de0[64] = {};
extern "C" void* lrcVt_009e7e60[64] = {};
extern "C" void* lrcVt_009eb590[5] = {};
extern "C" void* lrcVt_009eb5c0[51] = {};
extern "C" void* lrcVt_009eb720[32] = {};
extern "C" void* lrcVt_009ec4a0[25] = {};
extern "C" void* lrcVt_009ed9c0[56] = {};
extern "C" void* lrcVt_009eda20[32] = {};
extern "C" void* lrcVt_009f95e8[7] = {};
extern "C" void* lrcVt_009f9620[18] = {};
extern "C" void* lrcVt_009fa3b0[7] = {};
extern "C" void* lrcVt_009fdc80[18] = {};
extern "C" void* lrcVt_00a02dd8[9] = {};
extern "C" void* lrcVt_00a02ddc[8] = {};
extern "C" void* lrcVt_00a0fabc[12] = {};
extern "C" void* lrcVt_00a0faec[12] = {};
extern "C" void* lrcVt_00a0fb1c[12] = {};
extern "C" void* lrcVt_00a13208[36] = {};
extern "C" void* lrcVt_00a13220[30] = {};
extern "C" void* lrcVt_00a132e8[8] = {};
extern "C" void* lrcVt_00a13c88[17] = {};
extern "C" void* lrcVt_00a13c98[13] = {};
extern "C" void* lrcVt_00a13ce0[64] = {};
extern "C" void* lrcVt_00a13d60[64] = {};
extern "C" void* lrcVt_00a13dc0[64] = {};
extern "C" void* lrcVt_00a13e40[64] = {};
extern "C" void* lrcVt_00a13ec0[45] = {};
extern "C" void* lrcVt_00a13f40[13] = {};
extern "C" void* lrcVt_00a13f80[64] = {};
extern "C" void* lrcVt_00a14000[32] = {};
extern "C" void* lrcVt_00a1f09c[14] = {};
extern "C" void* lrcVt_00a1fc80[32] = {};
extern "C" void* lrcVt_00a20290[5] = {};
extern "C" void* lrcVt_00a202c0[24] = {};
extern "C" void* lrcVt_00a20d60[32] = {};
extern "C" void* lrcVt_00a21140[32] = {};
extern "C" void* lrcVt_00a213c0[52] = {};
extern "C" void* lrcVt_00a214a0[53] = {};
extern "C" void* lrcVt_00a21a18[2] = {};
extern "C" void* lrcVt_00a21a20[5] = {};
extern "C" void* lrcVt_00a21a34[5] = {};
extern "C" void* lrcVt_00a21a48[3] = {};
extern "C" void* lrcVt_00a21f1c[3] = {};
extern "C" void* lrcVt_00a21f20[2] = {};
extern "C" void* lrcVt_00a23318[10] = {};

#include "RaceMethodData.h"
#include "RaceShaderParameters.h"
#include "RaceCallbacks.h"
#include "RaceCutscene.h"
#include "RaceCutsceneTrack.h"
#include "RaceLua.h"
#include "RaceRanking.h"
#include "RaceStreams.h"
#include "RaceServices.h"
#include "game/GameAIDebug.h"
using lrc::game::DrawAIPathPlanner;
#include "game/GameVehicleSceneServices.h"
using lrc::game::QueryVehicleSceneLighting;
#include "game/GameVehicleEffectWorld.h"
#include "RaceVehicleSetup.h"
#include "RaceConsoleCommands.h"
#include "game/GameVehicleSceneServices.h"
#include "integration/GameSkinnedMeshRuntime.h"
#include "game/GameTrackStorage.h"
#include "game/GameAISourceBindings.h"
using lrc::game::aiAddDebugText;
using lrc::game::track_storage::splitResourcePath;
#include "game/GameAIRoadMarkup.h"
using lrc::game::DrawRoadSections;
using lrc::game::DrawJumpSections;
#include "RaceDrawing.h"
#include "integration/GameTrackCameraSelection.h"
using lrc::game::track_catalog::bindTrackCameraPlayer;
using lrc::game::track_catalog::sampleTrackCamera;
using lrc::game::track_catalog::cameraIdentifier;
#include "integration/GameLensFlares.h"
using lrc::game::flares::drawRaceLine;
#include "integration/GameApplicationStartup.h"
#include "integration/GameApplicationWorld.h"
#include "integration/GameSceneSelection.h"
using lrc::game::ResolveConfiguredScene;
#include "RacePauseOverlay.h"
#include "RaceDriverLabels.h"
#include "game/GameVehicleGroundTrace.h"
using lrc::game::TraceGroundElements;
#include "integration/GameProcessCameraGate.h"
using lrc::game::ActivateCameraStage;
using lrc::game::ClearCameraGroups;
#include "integration/GameRacePhysicalSceneServices.h"
using lrc::game::ClearGameRacePhysicalPlacementRecords;
using lrc::game::ClearGameRacePhysicalVehicles;
#include "integration/GameReplayOrdinaryScene.h"
using lrc::game::StopGameReplayPlayback;
#include "game/ScoreRoadGeometry.h"
using lrc::game::RoadClosestParameter;
using lrc::game::ClosestPointOnRoad;
#include "RaceMeshCache.h"
#include "integration/GameRaceHorn.h"
using lrc::game::startRaceHorn;
using lrc::game::stopRaceHorn;
struct NativeAITrafficBox;
namespace { void __fastcall releaseEventName(int*); }
#include "integration/GameRaceRenderState.h"
using lrc::game::bindRaceCameraGate;
using lrc::game::resetRaceResources;

#include "RaceRoadGeometry.h"
#include "game/GameAIPathPlanner.h"
using lrc::game::SetAIPathPlannerOwner;
using lrc::game::SetAIPathPlannerOwnerAndRange;
using lrc::game::SetAIPathPlannerVehicleState;
using lrc::game::WriteAIPathInterval;
using lrc::game::ApplyAIPathPenalty;
using lrc::game::ChooseAIPathPlannerTarget;
using lrc::game::AIPathCallbackMinimum;
#include "game/GameCarPlayerPaths.h"
using lrc::game::FindGameCarPathParameter;
using lrc::game::WriteGameCarPathWidth;
using lrc::game::FindAIPathObstruction;
using lrc::game::AIPlayerPathClearance;
using lrc::game::UpdateAIPlayerRoadParameter;

extern "C" void* lrcPtr_00899a74_v = (void*)&initializeReference;

#include "RaceVirtualMethods.inc"

namespace {
struct VtInit_race { VtInit_race() {
    lrcVt_009bc038[0] = (void*)&deletePlayerTables;
    lrcVt_009bc038[1] = (void*)&releaseRaceObject;
    lrcVt_009bc038[2] = (void*)&traffic::advanceTrafficController;
    lrcVt_009bc038[3] = (void*)&actor_callbacks::matchesPlayer<0x70637274u>;
    lrcVt_009bc038[4] = (void*)&lrcTarget_004010c4;
    lrcVt_009bc038[5] = (void*)&lrcTarget_004010c0;
    lrcVt_009bc038[6] = (void*)&startCarPlayer;
    lrcVt_009bc038[7] = (void*)&deactivateCarPlayer;
    lrcVt_009bc038[8] = (void*)&startPlayerScore;
    lrcVt_009bc038[9] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009bc038[10] = (void*)&lrcTarget_00525288;
    lrcVt_009bc038[11] = (void*)&finishCarPlayer;
    lrcVt_009bc038[12] = (void*)&carRoadIndex;
    lrcVt_009bc038[13] = (void*)&carRoadParameter;
    lrcVt_009bc038[14] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().selectRoad);
    lrcVt_009bc3d4[0] = (void*)&controllerCount;
    lrcVt_009bc3d4[1] = (void*)&controllerAt;
    lrcVt_009bc3d4[2] = (void*)&actor_callbacks::releaseHandle;
    lrcVt_009bc3e0[0] = (void*)&queryTrafficModel;
    lrcVt_009bc3e0[1] = (void*)&actor_callbacks::trafficAction<0x28>;
    lrcVt_009bc3e0[2] = (void*)&actor_callbacks::trafficAction<8>;
    lrcVt_009bc3e0[3] = (void*)&actor_callbacks::updateTrafficLight;
    lrcVt_009bc3e0[4] = (void*)&setControllerEnabled;
    lrcVt_009bc3e0[5] = (void*)&isControllerEnabled;
    lrcVt_009bc3e0[6] = (void*)&actor_callbacks::queryTrafficInterface;
    lrcVt_009bc3e0[7] = (void*)&trafficModelBounds;
    lrcVt_009bc3e0[8] = (void*)&trafficModelPhysics;
    lrcVt_009bc3e0[9] = (void*)&trafficModelTransform;
    lrcVt_009bc3f8[0] = (void*)&actor_callbacks::queryTrafficInterface;
    lrcVt_009bc3f8[1] = (void*)&trafficModelBounds;
    lrcVt_009bc3f8[2] = (void*)&trafficModelPhysics;
    lrcVt_009bc3f8[3] = (void*)&trafficModelTransform;
    lrcVt_009bc3f8[4] = (void*)&trafficModelPosition;
    lrcVt_009bc3f8[5] = (void*)&trafficModelVelocity;
    lrcVt_009bc3f8[6] = (void*)&queryTrafficModel;
    lrcVt_009bc3f8[7] = (void*)&trafficModelBounds;
    lrcVt_009bc3f8[8] = (void*)&trafficModelPhysics;
    lrcVt_009bc3f8[9] = (void*)&trafficModelTransform;
    lrcVt_009bc3f8[10] = (void*)&trafficModelPosition;
    lrcVt_009bc3f8[11] = (void*)&trafficModelVelocity;
    lrcVt_009bc3f8[12] = (void*)&traffic::setBonus;
    lrcVt_009bc410[0] = (void*)&queryTrafficModel;
    lrcVt_009bc410[1] = (void*)&trafficModelBounds;
    lrcVt_009bc410[2] = (void*)&trafficModelPhysics;
    lrcVt_009bc410[3] = (void*)&trafficModelTransform;
    lrcVt_009bc410[4] = (void*)&trafficModelPosition;
    lrcVt_009bc410[5] = (void*)&trafficModelVelocity;
    lrcVt_009bc410[6] = (void*)&traffic::setBonus;
    lrcVt_009bc440[0] = (void*)&queryTrafficCar;
    lrcVt_009bc440[1] = (void*)&trafficCarBounds;
    lrcVt_009bc440[2] = (void*)&trafficCarPhysics;
    lrcVt_009bc440[3] = (void*)&trafficCarTransform;
    lrcVt_009bc440[4] = (void*)&trafficCarPosition;
    lrcVt_009bc440[5] = (void*)&trafficCarVelocity;
    lrcVt_009bc440[6] = (void*)&enableTrafficSimulation;
    lrcVt_009bc440[7] = (void*)&vehicleFlag800Clear;
    lrcVt_009bc440[8] = (void*)&queueTrafficPose;
    lrcVt_009bc440[9] = (void*)&steerTrafficCar;
    lrcVt_009bc440[10] = (void*)&driveTrafficToPoint;
    lrcVt_009bc440[11] = (void*)&setTrafficReverse;
    lrcVt_009bc440[12] = (void*)&trafficIsReversing;
    lrcVt_009bc440[13] = (void*)&setActorFlag;
    lrcVt_009bc440[14] = (void*)&traffic::paintBody;
    lrcVt_009bc440[15] = (void*)&controllerSpeed;
    lrcVt_009bc440[16] = (void*)&traffic::wheelbase;
    lrcVt_009bc440[17] = (void*)&traffic::trackWidth;
    lrcVt_009bc440[18] = (void*)&traffic::signal;
    lrcVt_009bc440[19] = (void*)&traffic::partVisible;
    lrcVt_009bc440[20] = (void*)&lrcTarget_004010c4;
    lrcVt_009bc440[21] = (void*)&noAcceleration;
    lrcVt_009bc440[22] = (void*)&traffic::setActive;
    lrcVt_009bc440[23] = (void*)&vehicleFlag10000Clear;
    lrcVt_009bc440[24] = (void*)&actor_callbacks::setTrafficClass;
    lrcVt_009bc440[25] = (void*)&setControllerState;
    lrcVt_009bc440[26] = (void*)&trafficAlarm;
    lrcVt_009bc4c0[0] = (void*)&traffic::createActor<0x20>;
    lrcVt_009bc4c0[1] = (void*)&traffic::createActor<0x10>;
    lrcVt_009bc4c0[2] = (void*)&traffic::createTrafficCar;
    lrcVt_009bc4c0[3] = (void*)&traffic::select;
    lrcVt_009bc4c0[4] = (void*)&traffic::bind;
    lrcVt_009bc4c0[5] = (void*)&traffic::unbind;
    lrcVt_009bc4c0[6] = (void*)&trafficMinimapScale;
    lrcVt_009bc4c0[7] = (void*)&actor_callbacks::networkPhase;
    lrcVt_009bc4c0[8] = (void*)&trafficCameraTransform;
    lrcVt_009bc4c0[9] = (void*)&trafficGroundTrace;
    lrcVt_009bc4c0[10] = (void*)&actor_callbacks::traceGround;
    lrcVt_009bc4c0[11] = (void*)&traffic::visibleSphere;
    lrcVt_009bc4c0[12] = (void*)&scriptBlockFromFile;
    lrcVt_009bc4c0[13] = (void*)&actor_callbacks::emitMessage;
    lrcVt_009bc4c0[14] = (void*)&AddTrafficLine;
    lrcVt_009bc4c0[15] = (void*)&drawTrafficPolyline;
    lrcVt_009bc4c0[16] = (void*)&actor_callbacks::queryScene;
    lrcVt_009bc4c0[17] = (void*)&trafficDifficulty;
    lrcVt_009bc780[0] = (void*)&block_findName;
    lrcVt_009bc780[1] = (void*)&raceChildCount; // 00406d80
    lrcVt_009bc780[2] = (void*)&scriptChildAt;
    lrcVt_009bc780[3] = (void*)&scriptChildByName;
    lrcVt_009bc780[4] = (void*)&raceBlockName; // 00406d88
    lrcVt_009bc780[5] = (void*)&raceBlockNameId; // 00406d94
    lrcVt_009bc780[6] = (void*)&raceParamCount; // 00406d3c
    lrcVt_009bc780[7] = (void*)&block_paramType;
    lrcVt_009bc780[8] = (void*)&raceParamName; // 00406d54
    lrcVt_009bc780[9] = (void*)&raceParamNameId; // 00406d70
    lrcVt_009bc780[10] = (void*)&block_GetStr;
    lrcVt_009bc780[11] = (void*)&block_stringAt;
    lrcVt_009bc780[12] = (void*)&block_GetBool;
    lrcVt_009bc780[13] = (void*)&block_boolAt;
    lrcVt_009bc780[14] = (void*)&block_GetInt;
    lrcVt_009bc780[15] = (void*)&block_integerAt;
    lrcVt_009bc780[16] = (void*)&block_GetReal;
    lrcVt_009bc780[17] = (void*)&block_realAt;
    lrcVt_009bc780[18] = (void*)&block_GetPoint2;
    lrcVt_009bc780[19] = (void*)&block_GetPoint2At;
    lrcVt_009bc780[20] = (void*)&block_GetPoint3;
    lrcVt_009bc780[21] = (void*)&block_GetPoint3At;
    lrcVt_009bc780[22] = (void*)&block_GetPoint4;
    lrcVt_009bc780[23] = (void*)&block_GetPoint4At;
    lrcVt_009bc780[24] = (void*)&block_GetColor;
    lrcVt_009bc780[25] = (void*)&block_GetColorAt;
    lrcVt_009bc780[26] = (void*)&block_GetMatrix;
    lrcVt_009bc780[27] = (void*)&block_GetMatrixAt;
    lrcVt_009bc780[28] = (void*)&releaseScriptBlock;
    lrcVt_009be070[0] = (void*)&lrcTarget_004010c4;
    lrcVt_009be070[1] = (void*)&lrcTarget_004010c4;
    lrcVt_009be070[2] = (void*)&drawPauseOverlay;
    lrcVt_009be070[3] = (void*)&lrcTarget_00453994;
    lrcVt_009be070[4] = (void*)&lrcTarget_00453994;
    lrcVt_009be070[5] = (void*)&lrcTarget_00453994;
    lrcVt_009be070[6] = (void*)&nameOfpause_helper;
    lrcVt_009becb0[0] = (void*)&lrcTarget_0041aa5c;
    lrcVt_009becb0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009becb0[2] = (void*)&traceReference<true>;
    lrcVt_009becb0[3] = (void*)&traceReference<false>;
    lrcVt_009becb0[4] = (void*)&isRaceObject;
    lrcVt_009becb0[5] = (void*)&nameOfDObject;
    lrcVt_009becb0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becb0[7] = (void*)&lrcTarget_0041b278;
    lrcVt_009becb0[8] = (void*)&film::destroyProperties;
    lrcVt_009becb0[9] = (void*)&lrcTarget_00453994;
    lrcVt_009becb0[10] = (void*)&traceReference<true>;
    lrcVt_009becb0[11] = (void*)&traceReference<false>;
    lrcVt_009becb0[12] = (void*)&isRaceObject;
    lrcVt_009becb0[13] = (void*)&nameOfDObject;
    lrcVt_009becb0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becb0[15] = (void*)&_purecall;
    lrcVt_009becb0[16] = (void*)&race_models::destroyLodModel;
    lrcVt_009becb0[17] = (void*)&lrcTarget_00453994;
    lrcVt_009becb0[18] = (void*)&traceReference<true>;
    lrcVt_009becb0[19] = (void*)&traceReference<false>;
    lrcVt_009becb0[20] = (void*)&isRaceClass<raceGameAudio, 0x2ec>;
    lrcVt_009becb0[21] = (void*)&nameOfDynamicRenderableSceneLodsResource;
    lrcVt_009becb0[22] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becb0[23] = (void*)&race_models::readModel<true>;
    lrcVt_009becb0[24] = (void*)&race_models::load<false>;
    lrcVt_009becb0[25] = (void*)&race_models::readLodLevels;
    lrcVt_009becb0[26] = (void*)&race_models::cloneLevels;
    lrcVt_009becb0[27] = (void*)&lrcTarget_0068ca80;
    lrcVt_009becb0[28] = (void*)&race_models::destroyPaintModel;
    lrcVt_009becb0[29] = (void*)&lrcTarget_00453994;
    lrcVt_009becb0[30] = (void*)&traceReference<true>;
    lrcVt_009becb0[31] = (void*)&traceReference<false>;
    lrcVt_009becb0[32] = (void*)&isPaintModelClass;
    lrcVt_009becb0[33] = (void*)&nameOfDynPaintResource;
    lrcVt_009becb0[34] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becb0[35] = (void*)&race_models::loadActor;
    lrcVt_009becb0[36] = (void*)&race_models::load<true>;
    lrcVt_009becb0[37] = (void*)&race_models::readPaintLevels;
    lrcVt_009becb0[38] = (void*)&race_models::cloneLevels;
    lrcVt_009becb0[39] = (void*)&lrcTarget_0041b468;
    lrcVt_009beccc[0] = (void*)&lrcTarget_0041b278;
    lrcVt_009beccc[1] = (void*)&film::destroyProperties;
    lrcVt_009beccc[2] = (void*)&lrcTarget_00453994;
    lrcVt_009beccc[3] = (void*)&traceReference<true>;
    lrcVt_009beccc[4] = (void*)&traceReference<false>;
    lrcVt_009beccc[5] = (void*)&isRaceObject;
    lrcVt_009beccc[6] = (void*)&nameOfDObject;
    lrcVt_009beccc[7] = (void*)&lrcTarget_0048fda8;
    lrcVt_009beccc[8] = (void*)&_purecall;
    lrcVt_009beccc[9] = (void*)&race_models::destroyLodModel;
    lrcVt_009beccc[10] = (void*)&lrcTarget_00453994;
    lrcVt_009beccc[11] = (void*)&traceReference<true>;
    lrcVt_009beccc[12] = (void*)&traceReference<false>;
    lrcVt_009beccc[13] = (void*)&isRaceClass<raceGameAudio, 0x2ec>;
    lrcVt_009beccc[14] = (void*)&nameOfDynamicRenderableSceneLodsResource;
    lrcVt_009beccc[15] = (void*)&lrcTarget_0048fda8;
    lrcVt_009beccc[16] = (void*)&race_models::readModel<true>;
    lrcVt_009beccc[17] = (void*)&race_models::load<false>;
    lrcVt_009beccc[18] = (void*)&race_models::readLodLevels;
    lrcVt_009beccc[19] = (void*)&race_models::cloneLevels;
    lrcVt_009beccc[20] = (void*)&lrcTarget_0068ca80;
    lrcVt_009beccc[21] = (void*)&race_models::destroyPaintModel;
    lrcVt_009beccc[22] = (void*)&lrcTarget_00453994;
    lrcVt_009beccc[23] = (void*)&traceReference<true>;
    lrcVt_009beccc[24] = (void*)&traceReference<false>;
    lrcVt_009beccc[25] = (void*)&isPaintModelClass;
    lrcVt_009beccc[26] = (void*)&nameOfDynPaintResource;
    lrcVt_009beccc[27] = (void*)&lrcTarget_0048fda8;
    lrcVt_009beccc[28] = (void*)&race_models::loadActor;
    lrcVt_009beccc[29] = (void*)&race_models::load<true>;
    lrcVt_009beccc[30] = (void*)&race_models::readPaintLevels;
    lrcVt_009beccc[31] = (void*)&race_models::cloneLevels;
    lrcVt_009beccc[32] = (void*)&lrcTarget_0041b468;
    lrcVt_009becd0[0] = (void*)&film::destroyProperties;
    lrcVt_009becd0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009becd0[2] = (void*)&traceReference<true>;
    lrcVt_009becd0[3] = (void*)&traceReference<false>;
    lrcVt_009becd0[4] = (void*)&isRaceObject;
    lrcVt_009becd0[5] = (void*)&nameOfDObject;
    lrcVt_009becd0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becd0[7] = (void*)&_purecall;
    lrcVt_009becd0[8] = (void*)&race_models::destroyLodModel;
    lrcVt_009becd0[9] = (void*)&lrcTarget_00453994;
    lrcVt_009becd0[10] = (void*)&traceReference<true>;
    lrcVt_009becd0[11] = (void*)&traceReference<false>;
    lrcVt_009becd0[12] = (void*)&isRaceClass<raceGameAudio, 0x2ec>;
    lrcVt_009becd0[13] = (void*)&nameOfDynamicRenderableSceneLodsResource;
    lrcVt_009becd0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becd0[15] = (void*)&race_models::readModel<true>;
    lrcVt_009becd0[16] = (void*)&race_models::load<false>;
    lrcVt_009becd0[17] = (void*)&race_models::readLodLevels;
    lrcVt_009becd0[18] = (void*)&race_models::cloneLevels;
    lrcVt_009becd0[19] = (void*)&lrcTarget_0068ca80;
    lrcVt_009becd0[20] = (void*)&race_models::destroyPaintModel;
    lrcVt_009becd0[21] = (void*)&lrcTarget_00453994;
    lrcVt_009becd0[22] = (void*)&traceReference<true>;
    lrcVt_009becd0[23] = (void*)&traceReference<false>;
    lrcVt_009becd0[24] = (void*)&isPaintModelClass;
    lrcVt_009becd0[25] = (void*)&nameOfDynPaintResource;
    lrcVt_009becd0[26] = (void*)&lrcTarget_0048fda8;
    lrcVt_009becd0[27] = (void*)&race_models::loadActor;
    lrcVt_009becd0[28] = (void*)&race_models::load<true>;
    lrcVt_009becd0[29] = (void*)&race_models::readPaintLevels;
    lrcVt_009becd0[30] = (void*)&race_models::cloneLevels;
    lrcVt_009becd0[31] = (void*)&lrcTarget_0041b468;
    lrcVt_009bed20[0] = (void*)&race_models::destroyPaintModel;
    lrcVt_009bed20[1] = (void*)&lrcTarget_00453994;
    lrcVt_009bed20[2] = (void*)&traceReference<true>;
    lrcVt_009bed20[3] = (void*)&traceReference<false>;
    lrcVt_009bed20[4] = (void*)&isPaintModelClass;
    lrcVt_009bed20[5] = (void*)&nameOfDynPaintResource;
    lrcVt_009bed20[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009bed20[7] = (void*)&race_models::loadActor;
    lrcVt_009bed20[8] = (void*)&race_models::load<true>;
    lrcVt_009bed20[9] = (void*)&race_models::readPaintLevels;
    lrcVt_009bed20[10] = (void*)&race_models::cloneLevels;
    lrcVt_009bed20[11] = (void*)&lrcTarget_0041b468;
    lrcVt_009bf120[0] = (void*)&actor_callbacks::releaseReplayInput;
    lrcVt_009bf120[1] = (void*)&readRaceMemory;
    lrcVt_009bf120[2] = (void*)&tryReadRaceMemory;
    lrcVt_009bf120[3] = (void*)&tellRaceMemory;
    lrcVt_009bf120[4] = (void*)&seekRaceMemory;
    lrcVt_009bf120[5] = (void*)&moveRaceMemory;
    lrcVt_009bf120[6] = (void*)&beginRaceBlock;
    lrcVt_009bf120[7] = (void*)&beginTaggedRaceBlock;
    lrcVt_009bf120[8] = (void*)&endRaceBlock;
    lrcVt_009bf120[9] = (void*)&raceBlockLength;
    lrcVt_009bf120[10] = (void*)&raceBlockRemaining;
    lrcVt_009bf120[11] = (void*)&raceBlockDepth;
    lrcVt_009bf800[0] = (void*)&_purecall;
    lrcVt_009bf800[1] = (void*)&_purecall;
    lrcVt_009bf800[2] = (void*)&_purecall;
    lrcVt_009bf800[3] = (void*)&_purecall;
    lrcVt_009bf800[4] = (void*)lrc::game::PhysicalSecondaryCarMethods().field04IsSet;
    lrcVt_009bf800[5] = (void*)&lrcTarget_00772858;
    lrcVt_009c1068[0] = (void*)&deleteOwnedRaceInput;
    lrcVt_009c1068[1] = (void*)&readRaceFile;
    lrcVt_009c1068[2] = (void*)&tryReadRaceFile;
    lrcVt_009c1068[3] = (void*)&tellRaceFile;
    lrcVt_009c1068[4] = (void*)&seekRaceFile<0>;
    lrcVt_009c1068[5] = (void*)&seekRaceFile<1>;
    lrcVt_009c1068[6] = (void*)&beginRaceBlock;
    lrcVt_009c1068[7] = (void*)&beginTaggedRaceBlock;
    lrcVt_009c1068[8] = (void*)&endRaceBlock;
    lrcVt_009c1068[9] = (void*)&raceBlockLength;
    lrcVt_009c1068[10] = (void*)&raceBlockRemaining;
    lrcVt_009c1068[11] = (void*)&raceBlockDepth;
    lrcVt_009c1068[12] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c1068[13] = (void*)&pointPropertyCount;
    lrcVt_009c1068[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c1068[15] = (void*)&testWorldPath;
    lrcVt_009c1068[16] = (void*)&acceptSceneEvent;
    lrcVt_009c1068[17] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c1068[18] = (void*)&assignWorldSky;
    lrcVt_009c1068[19] = (void*)&registerWorldScene;
    lrcVt_009c1068[20] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c1068[21] = (void*)&lrc::game::baseExtraBlock;
    lrcVt_009c1068[22] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c1068[23] = (void*)&removeWorldScene;
    lrcVt_009c1068[24] = (void*)&worldRegionDistanceSquared;
    lrcVt_009c1068[25] = (void*)&clearWorldScenes;
    lrcVt_009c1068[26] = (void*)&hasFloatingPointTarget;
    lrcVt_009c1068[27] = (void*)&worldTargetMode;
    lrcVt_009c1068[28] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c1068[29] = (void*)&testWorldPath;
    lrcVt_009c1068[30] = (void*)&acceptSceneEvent;
    lrcVt_009c1068[31] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c1068[32] = (void*)&assignWorldSky;
    lrcVt_009c1068[33] = (void*)&registerWorldScene;
    lrcVt_009c1068[34] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c1068[35] = (void*)&lrc::game::derivedExtraBlock;
    lrcVt_009c1068[36] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c1068[37] = (void*)&removeWorldSceneAndGround;
    lrcVt_009c1068[38] = (void*)&worldRegionDistanceSquared;
    lrcVt_009c1068[39] = (void*)&clearWorldGeometry;
    lrcVt_009c1068[40] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1068[41] = (void*)&_purecall;
    lrcVt_009c1068[42] = (void*)&actor_callbacks::releaseModules;
    lrcVt_009c1068[43] = (void*)&actor_callbacks::pauseMenu;
    lrcVt_009c1068[44] = (void*)&lrcTarget_004010c4;
    lrcVt_009c1068[45] = (void*)&lrcTarget_004010c4;
    lrcVt_009c1068[46] = (void*)&sceneRenderBackground;
    lrcVt_009c1068[47] = (void*)&lrcTarget_00453994;
    lrcVt_009c1068[48] = (void*)&lrcTarget_00453994;
    lrcVt_009c1068[49] = (void*)&lrcTarget_00453994;
    lrcVt_009c1068[50] = (void*)&nameOfenvironment;
    lrcVt_009c1068[51] = (void*)&prepareRaceFrame;
    lrcVt_009c1068[52] = (void*)&lrcTarget_004010c4;
    lrcVt_009c1068[53] = (void*)&sceneRenderOpaque;
    lrcVt_009c1068[54] = (void*)&sceneRenderTransparent;
    lrcVt_009c1068[55] = (void*)&lrcTarget_00453994;
    lrcVt_009c1068[56] = (void*)&sceneAct;
    lrcVt_009c1068[57] = (void*)&nameOfadrenalin_scene;
    lrcVt_009c1068[58] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1068[59] = (void*)&lrc::game::initializeMainMenuUid;
    lrcVt_009c1068[60] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1068[61] = (void*)&restoreSelectedProfile;
    lrcVt_009c1068[62] = (void*)&actor_callbacks::destroyModule;
    lrcVt_009c1068[63] = (void*)&lrcTarget_007a3260;
    lrcVt_009c1108[0] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1108[1] = (void*)&_purecall;
    lrcVt_009c1150[0] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1150[1] = (void*)&lrc::game::initializeMainMenuUid;
    lrcVt_009c1158[0] = (void*)&lrc::game::deleteUid;
    lrcVt_009c1158[1] = (void*)&restoreSelectedProfile;
    lrcVt_009c4640[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4640[1] = (void*)&_purecall;
    lrcVt_009c4640[2] = (void*)&_purecall;
    lrcVt_009c4640[3] = (void*)&_purecall;
    lrcVt_009c4640[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4640[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c4640[6] = (void*)&_purecall;
    lrcVt_009c4640[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4660[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4660[1] = (void*)&nameOfStandardRaceRoot;
    lrcVt_009c4660[2] = (void*)&lrc::game::ai_strategy::loadStandardRace;
    lrcVt_009c4660[3] = (void*)&lrc::game::ai_strategy::advanceStandardRaceAI;
    lrcVt_009c4660[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4660[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c4660[6] = (void*)&standardDriveWeight;
    lrcVt_009c4660[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4680[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4680[1] = (void*)&nameOfBlocking;
    lrcVt_009c4680[2] = (void*)&lrc::game::ai_strategy::loadBlocking;
    lrcVt_009c4680[3] = (void*)&lrc::game::ai_strategy::advanceBlocking;
    lrcVt_009c4680[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4680[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c4680[6] = (void*)&lrc::game::ai_strategy::blockingPriority;
    lrcVt_009c4680[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c46a0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c46a0[1] = (void*)&nameOfRaceAttack;
    lrcVt_009c46a0[2] = (void*)&lrcTarget_004010c4;
    lrcVt_009c46a0[3] = (void*)&lrc::game::ai_strategy::advanceRaceAttack;
    lrcVt_009c46a0[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c46a0[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c46a0[6] = (void*)&lrc::game::ai_strategy::attackPriority;
    lrcVt_009c46a0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c46c0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c46c0[1] = (void*)&nameOfNormalDrive;
    lrcVt_009c46c0[2] = (void*)&lrc::game::ai_strategy::loadNormalDrive;
    lrcVt_009c46c0[3] = (void*)&lrc::game::ai_strategy::advanceNormalDrive;
    lrcVt_009c46c0[4] = (void*)&lrc::game::ai_strategy::activateNormalDrive;
    lrcVt_009c46c0[5] = (void*)&lrc::game::ai_strategy::deactivateNormalDrive;
    lrcVt_009c46c0[6] = (void*)&lrc::game::ai_strategy::normalDrivePriority;
    lrcVt_009c46c0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c46e0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c46e0[1] = (void*)&nameOfAirAutoAdjust;
    lrcVt_009c46e0[2] = (void*)&lrc::game::ai_strategy::loadAirAdjust;
    lrcVt_009c46e0[3] = (void*)&lrc::game::ai_strategy::advanceAirAdjust;
    lrcVt_009c46e0[4] = (void*)&lrc::game::ai_strategy::resetAirAdjust;
    lrcVt_009c46e0[5] = (void*)&lrc::game::ai_strategy::resetAirAdjust;
    lrcVt_009c46e0[6] = (void*)&lrc::game::ai_strategy::airAdjustPriority;
    lrcVt_009c46e0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4700[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4700[1] = (void*)&nameOfSpringboardJump;
    lrcVt_009c4700[2] = (void*)&lrcTarget_004010c4;
    lrcVt_009c4700[3] = (void*)&lrc::game::ai_strategy::advanceSpringboardJump;
    lrcVt_009c4700[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4700[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c4700[6] = (void*)&lrc::game::ai_strategy::springboardPriority;
    lrcVt_009c4700[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4720[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4720[1] = (void*)&nameOfTurboSkidAlign;
    lrcVt_009c4720[2] = (void*)&lrc::game::ai_strategy::loadTurboAlign;
    lrcVt_009c4720[3] = (void*)&lrc::game::ai_strategy::advanceTurboAlign;
    lrcVt_009c4720[4] = (void*)&enableBehavior;
    lrcVt_009c4720[5] = (void*)&lrcExp_004492a0;
    lrcVt_009c4720[6] = (void*)&lrc::game::ai_strategy::turboAlignPriority;
    lrcVt_009c4720[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4870[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4870[1] = (void*)&nameOfDriftRaceRoot;
    lrcVt_009c4870[2] = (void*)&lrc::game::ai_strategy::loadDriftRace;
    lrcVt_009c4870[3] = (void*)&lrc::game::ai_strategy::advanceSelectedAIState;
    lrcVt_009c4870[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4870[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c4870[6] = (void*)&driftDriveWeight;
    lrcVt_009c4870[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4890[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4890[1] = (void*)&nameOfDriftDrive;
    lrcVt_009c4890[2] = (void*)&lrc::game::ai_strategy::loadDriftDrive;
    lrcVt_009c4890[3] = (void*)&lrc::game::ai_strategy::advanceDriftDrive;
    lrcVt_009c4890[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4890[5] = (void*)&lrc::game::ai_strategy::deactivateNormalDrive;
    lrcVt_009c4890[6] = (void*)&lrc::game::ai_strategy::driftDrivePriority;
    lrcVt_009c4890[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4b28[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4b28[1] = (void*)&nameOfTwoWheelTrick;
    lrcVt_009c4b28[2] = (void*)&resetTrickTimer;
    lrcVt_009c4b28[3] = (void*)&lrc::game::ai_strategy::advanceTwoWheel;
    lrcVt_009c4b28[4] = (void*)&activateRaceTwoWheel;
    lrcVt_009c4b28[5] = (void*)&lrc::game::ai_strategy::deactivateTwoWheel;
    lrcVt_009c4b28[6] = (void*)&lrc::game::ai_strategy::twoWheelPriority;
    lrcVt_009c4b28[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4f00[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4f00[1] = (void*)&nameOfDMRoot;
    lrcVt_009c4f00[2] = (void*)&lrc::game::ai_strategy::loadDeathMatch;
    lrcVt_009c4f00[3] = (void*)&lrc::game::ai_strategy::advanceDeathMatchRoot;
    lrcVt_009c4f00[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4f00[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c4f00[6] = (void*)&arenaDriveWeight;
    lrcVt_009c4f00[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4f40[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4f40[1] = (void*)&nameOfDMEvade;
    lrcVt_009c4f40[2] = (void*)&lrc::game::ai_strategy::loadEvade;
    lrcVt_009c4f40[3] = (void*)&advanceRaceEvade;
    lrcVt_009c4f40[4] = (void*)&resetArenaState;
    lrcVt_009c4f40[5] = (void*)&lrc::game::ai_strategy::deactivateEvade;
    lrcVt_009c4f40[6] = (void*)&lrc::game::ai_strategy::evadePriority;
    lrcVt_009c4f40[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4f60[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4f60[1] = (void*)&nameOfDMGatherSpeed;
    lrcVt_009c4f60[2] = (void*)&lrc::game::ai_strategy::loadGatherSpeed;
    lrcVt_009c4f60[3] = (void*)&lrc::game::ai_strategy::advanceGatherSpeed;
    lrcVt_009c4f60[4] = (void*)&lrc::game::ai_strategy::activateGatherSpeed;
    lrcVt_009c4f60[5] = (void*)&lrcExp_004492a0;
    lrcVt_009c4f60[6] = (void*)&lrc::game::ai_strategy::gatherSpeedPriority;
    lrcVt_009c4f60[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4f80[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4f80[1] = (void*)&nameOfDMAttackRoot;
    lrcVt_009c4f80[2] = (void*)&lrc::game::ai_strategy::loadAttackRoot;
    lrcVt_009c4f80[3] = (void*)&lrc::game::ai_strategy::advanceDeathMatchAI;
    lrcVt_009c4f80[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4f80[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c4f80[6] = (void*)&lrc::game::ai_strategy::deathMatchAttackPriority;
    lrcVt_009c4f80[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4fa0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4fa0[1] = (void*)&nameOfDMPush;
    lrcVt_009c4fa0[2] = (void*)&lrc::game::ai_strategy::loadPush;
    lrcVt_009c4fa0[3] = (void*)&lrc::game::ai_strategy::advancePush;
    lrcVt_009c4fa0[4] = (void*)&lrc::game::ai_strategy::activatePush;
    lrcVt_009c4fa0[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c4fa0[6] = (void*)&lrc::game::ai_strategy::pushPriority;
    lrcVt_009c4fa0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4fc0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4fc0[1] = (void*)&nameOfDMAdrAttack;
    lrcVt_009c4fc0[2] = (void*)&lrc::game::ai_strategy::loadAdrAttack;
    lrcVt_009c4fc0[3] = (void*)&lrc::game::ai_strategy::advanceAdrenalineAttack;
    lrcVt_009c4fc0[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4fc0[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c4fc0[6] = (void*)&lrc::game::ai_strategy::adrenalineAttackPriority;
    lrcVt_009c4fc0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c4fe0[0] = (void*)&destroyRaceAIState;
    lrcVt_009c4fe0[1] = (void*)&nameOfDMAdrShockWave;
    lrcVt_009c4fe0[2] = (void*)&lrc::game::ai_strategy::loadAdrShock;
    lrcVt_009c4fe0[3] = (void*)&lrc::game::ai_strategy::advanceShockWave;
    lrcVt_009c4fe0[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c4fe0[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c4fe0[6] = (void*)&lrc::game::ai_strategy::shockPriority;
    lrcVt_009c4fe0[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c5b00[0] = (void*)&deleteOpponent;
    lrcVt_009c5b00[1] = (void*)&releaseRaceObject;
    lrcVt_009c5b00[2] = (void*)&advanceRaceAIPlayer;
    lrcVt_009c5b00[3] = reinterpret_cast<void*>(lrc::game::AIPlayerMethods().query);
    lrcVt_009c5b00[4] = (void*)&lrcTarget_004010c4;
    lrcVt_009c5b00[5] = (void*)&lrcTarget_004010c0;
    lrcVt_009c5b00[6] = (void*)&initializeOpponent;
    lrcVt_009c5b00[7] = (void*)&deactivateCarPlayer;
    lrcVt_009c5b00[8] = (void*)&startPlayerScore;
    lrcVt_009c5b00[9] = reinterpret_cast<void*>(lrc::game::AIPlayerMethods().recordEvent);
    lrcVt_009c5b00[10] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c5b00[11] = reinterpret_cast<void*>(lrc::game::AIPlayerMethods().finish);
    lrcVt_009c5b00[12] = (void*)&carRoadIndex;
    lrcVt_009c5b00[13] = (void*)&carRoadParameter;
    lrcVt_009c5b00[14] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().selectRoad);
    lrcVt_009c5b3c[0] = (void*)&destroyRaceBase<lrcVt_009c5b3c>;
    lrcVt_009c5b3c[1] = (void*)&_purecall;
    lrcVt_009c5b3c[2] = (void*)&AIPathCallbackMinimum;
    lrcVt_009c5b48[0] = (void*)&destroyRaceBase<lrcVt_009c5b3c>;
    lrcVt_009c5b48[1] = (void*)&lrc::game::AIPathCallbackChoose;
    lrcVt_009c5b48[2] = (void*)&AIPathCallbackMinimum;
    lrcVt_009c5b54[0] = (void*)&destroyRaceAIState;
    lrcVt_009c5b54[1] = (void*)&nameOfMaxTricksRoot;
    lrcVt_009c5b54[2] = (void*)&lrc::game::ai_strategy::loadMaxTricks;
    lrcVt_009c5b54[3] = (void*)&lrc::game::ai_strategy::advanceJumpSelection;
    lrcVt_009c5b54[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c5b54[5] = (void*)&lrc::game::ai_strategy::strategyDeactivateChild;
    lrcVt_009c5b54[6] = (void*)&trickWeight;
    lrcVt_009c5b54[7] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c6160[0] = (void*)&destroyRoadSplines;
    lrcVt_009c6b88[0] = (void*)lrc::game::DestroyFactoryVehicleEffects;
    lrcVt_009c6b88[1] = (void*)lrc::game::AttachPhysicalEffectNode;
    lrcVt_009c6b88[2] = (void*)&lrcTarget_004010c4;
    lrcVt_009c6b88[3] = (void*)lrc::game::LoadPhysicalEffects;
    lrcVt_009c6b9c[0] = (void*)&destroyRaceBase<lrcVt_009c6b9c>;
    lrcVt_009c6b9c[1] = (void*)&_purecall;
    lrcVt_009c6b9c[2] = (void*)&_purecall;
    lrcVt_009c6b9c[3] = (void*)&defaultEffectClass;
    lrcVt_009c6b9c[4] = (void*)&matchesEffectClass;
    lrcVt_009c6b9c[5] = (void*)&_purecall;
    lrcVt_009c6b9c[6] = (void*)&_purecall;
    lrcVt_009c6b9c[7] = (void*)&_purecall;
    lrcVt_009c6b9c[8] = (void*)&lrcTarget_0049627c;
    lrcVt_009c72e0[0] = (void*)&destroyRaceBase<lrcVt_009c72e0>;
    lrcVt_009c72e0[1] = (void*)&_purecall;
    lrcVt_009c72e0[2] = (void*)&_purecall;
    lrcVt_009c72e0[3] = (void*)&_purecall;
    lrcVt_009c72e0[4] = (void*)&_purecall;
    lrcVt_009c72e0[5] = (void*)&lrcTarget_004010c0;
    lrcVt_009c72e0[6] = (void*)&deleteCarPlayer;
    lrcVt_009c72e0[7] = (void*)&_purecall;
    lrcVt_009c72e0[8] = (void*)&lrc::game::aiBaseAdvance;
    lrcVt_009c72e0[9] = (void*)&isCarPlayerClass;
    lrcVt_009c72e0[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009c72e0[11] = (void*)&lrcTarget_004010c0;
    lrcVt_009c72e0[12] = (void*)&startCarPlayer;
    lrcVt_009c72e0[13] = (void*)&deactivateCarPlayer;
    lrcVt_009c72e0[14] = (void*)&startPlayerScore;
    lrcVt_009c72e0[15] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009c72e0[16] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c72e0[17] = (void*)&finishCarPlayer;
    lrcVt_009c72e0[18] = (void*)&carRoadIndex;
    lrcVt_009c72e0[19] = (void*)&carRoadParameter;
    lrcVt_009c72e0[20] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().selectRoad);
    lrcVt_009c72e0[21] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().destroy);
    lrcVt_009c72e0[22] = (void*)&releaseRaceObject;
    lrcVt_009c72e0[23] = (void*)&lrcTarget_0046879c;
    lrcVt_009c72e0[24] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().query);
    lrcVt_009c72e0[25] = (void*)&lrcTarget_004010c4;
    lrcVt_009c72e0[26] = (void*)&lrcTarget_004010c0;
    lrcVt_009c72e0[27] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().initialize);
    lrcVt_009c72e0[28] = (void*)&deactivateCarPlayer;
    lrcVt_009c72e0[29] = (void*)&startPlayerScore;
    lrcVt_009c72e0[30] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009c72e0[31] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c72e0[32] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().finish);
    lrcVt_009c72e0[33] = (void*)&carRoadIndex;
    lrcVt_009c72e0[34] = (void*)&carRoadParameter;
    lrcVt_009c72e0[35] = (void*)&lrcTarget_00469cbc;
    lrcVt_009c72e0[36] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c72e0[37] = (void*)&_purecall;
    lrcVt_009c72e0[38] = (void*)&_purecall;
    lrcVt_009c72e0[39] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c72e0[40] = (void*)&lrcTarget_00467e54;
    lrcVt_009c72e0[41] = (void*)&nameOflocal;
    lrcVt_009c72f8[0] = (void*)&deleteCarPlayer;
    lrcVt_009c72f8[1] = (void*)&_purecall;
    lrcVt_009c72f8[2] = (void*)&lrc::game::aiBaseAdvance;
    lrcVt_009c72f8[3] = (void*)&isCarPlayerClass;
    lrcVt_009c72f8[4] = (void*)&lrcTarget_004010c4;
    lrcVt_009c72f8[5] = (void*)&lrcTarget_004010c0;
    lrcVt_009c72f8[6] = (void*)&startCarPlayer;
    lrcVt_009c72f8[7] = (void*)&deactivateCarPlayer;
    lrcVt_009c72f8[8] = (void*)&startPlayerScore;
    lrcVt_009c72f8[9] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009c72f8[10] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c72f8[11] = (void*)&finishCarPlayer;
    lrcVt_009c72f8[12] = (void*)&carRoadIndex;
    lrcVt_009c72f8[13] = (void*)&carRoadParameter;
    lrcVt_009c72f8[14] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().selectRoad);
    lrcVt_009c72f8[15] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().destroy);
    lrcVt_009c72f8[16] = (void*)&releaseRaceObject;
    lrcVt_009c72f8[17] = (void*)&lrcTarget_0046879c;
    lrcVt_009c72f8[18] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().query);
    lrcVt_009c72f8[19] = (void*)&lrcTarget_004010c4;
    lrcVt_009c72f8[20] = (void*)&lrcTarget_004010c0;
    lrcVt_009c72f8[21] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().initialize);
    lrcVt_009c72f8[22] = (void*)&deactivateCarPlayer;
    lrcVt_009c72f8[23] = (void*)&startPlayerScore;
    lrcVt_009c72f8[24] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009c72f8[25] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c72f8[26] = reinterpret_cast<void*>(lrc::game::LocalCarPlayerMethods().finish);
    lrcVt_009c72f8[27] = (void*)&carRoadIndex;
    lrcVt_009c72f8[28] = (void*)&carRoadParameter;
    lrcVt_009c72f8[29] = (void*)&lrcTarget_00469cbc;
    lrcVt_009c72f8[30] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c72f8[31] = (void*)&_purecall;
    lrcVt_009c72f8[32] = (void*)&_purecall;
    lrcVt_009c72f8[33] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c72f8[34] = (void*)&lrcTarget_00467e54;
    lrcVt_009c72f8[35] = (void*)&nameOflocal;
    lrcVt_009c7370[0] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c7370[1] = (void*)&_purecall;
    lrcVt_009c7370[2] = (void*)&_purecall;
    lrcVt_009c7370[3] = (void*)&destroyRaceBase<lrcVt_009c7370>;
    lrcVt_009c7370[4] = (void*)&lrcTarget_00467e54;
    lrcVt_009c7370[5] = (void*)&nameOflocal;
    lrcVt_009c7714[0] = (void*)&lrcTarget_004010c4;
    lrcVt_009c7714[1] = (void*)&lrcTarget_004010c4;
    lrcVt_009c7714[2] = (void*)&lrcTarget_00453994;
    lrcVt_009c7714[3] = (void*)&road_debug::draw;
    lrcVt_009c7714[4] = (void*)&lrcTarget_00453994;
    lrcVt_009c7714[5] = (void*)&lrcTarget_00453994;
    lrcVt_009c7714[6] = (void*)&nameOfcarai;
    lrcVt_009c7730[0] = (void*)&destroyConsoleProcessor;
    lrcVt_009c7730[1] = (void*)&lrcTarget_00453994;
    lrcVt_009c7730[2] = (void*)&listRoadCommands;
    lrcVt_009c7730[3] = (void*)&lrcTarget_0049627c;
    lrcVt_009c7730[4] = (void*)&runRoadCommand;
    lrcVt_009c7d60[0] = (void*)lrc::game::WritePhysicalTransform;
    lrcVt_009c7d60[1] = (void*)&lrcTarget_00472060;
    lrcVt_009c7d60[2] = (void*)&lrcTarget_00472084;
    lrcVt_009c7d60[3] = (void*)&lrcTarget_004720a8;
    lrcVt_009c7d60[4] = (void*)lrc::game::DestroyPhysicalObject;
    lrcVt_009c7d60[5] = (void*)lrc::game::UpdatePhysicalObjectSounds;
    lrcVt_009c7d60[6] = (void*)lrc::game::PredictPhysicalMotion;
    lrcVt_009c7d60[7] = (void*)&lrcTarget_00453994;
    lrcVt_009c7d60[8] = (void*)lrc::game::RefreshPhysicalPose;
    lrcVt_009c7d60[9] = (void*)lrc::game::PreparePhysicalSegments;
    lrcVt_009c7d60[10] = (void*)lrc::game::SolvePhysicalContacts;
    lrcVt_009c7d60[11] = (void*)&lrcTarget_00453994;
    lrcVt_009c7d60[12] = (void*)lrc::game::RespondToGround;
    lrcVt_009c7d60[13] = (void*)lrc::game::RespondToObject;
    lrcVt_009c7d60[14] = (void*)&lrcTarget_00492ed0;
    lrcVt_009c7d60[15] = (void*)lrc::game::SolvePhysicalConstraints;
    lrcVt_009c7d60[16] = (void*)&lrcTarget_004010c0;
    lrcVt_009c7d60[17] = (void*)&lrcTarget_004010c0;
    lrcVt_009c7d60[18] = (void*)&lrcTarget_00483e0c;
    lrcVt_009c7d60[19] = (void*)lrc::game::ApplyPhysicalTransform;
    lrcVt_009c7d60[20] = (void*)&lrcTarget_00453994;
    lrcVt_009c7d60[21] = (void*)&lrcTarget_004844fc;
    lrcVt_009c7d60[22] = (void*)&lrcTarget_004010c4;
    lrcVt_009c7d60[23] = (void*)lrc::game::SubmitPhysicalObject;
    lrcVt_009c7d60[24] = (void*)lrc::game::SubmitPhysicalObjectSecondary;
    lrcVt_009c7d60[25] = (void*)&lrcTarget_004010c4;
    lrcVt_009c7d60[26] = (void*)lrc::game::ApplyPhysicalDamage;
    lrcVt_009c7d60[27] = (void*)lrc::game::ApplySegmentDamage;
    lrcVt_009c7d60[28] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c7d60[29] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c7d60[30] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c7d60[31] = (void*)&lrcTarget_00487390;
    lrcVt_009c7d60[32] = (void*)&lrcTarget_00487bc4;
    lrcVt_009c7d60[33] = (void*)&lrcTarget_00453994;
    lrcVt_009c7d60[34] = (void*)&lrcTarget_00487be0;
    lrcVt_009c7d60[35] = (void*)&lrcTarget_004720b8;
    lrcVt_009c7d60[36] = (void*)&lrcTarget_00525288;
    lrcVt_009c7d60[37] = (void*)lrc::game::LoadPhysicalObject;
    lrcVt_009c7d60[38] = (void*)lrc::game::AddPhysicalScenePart;
    lrcVt_009c7d60[39] = (void*)lrc::game::LoadPhysicalNode;
    lrcVt_009c7d60[40] = (void*)lrc::game::LinkPhysicalPoints;
    lrcVt_009c7d60[41] = (void*)&lrcTarget_0049627c;
    lrcVt_009c7d60[42] = (void*)lrc::game::LoadPhysicalObjectIni;
    lrcVt_009c7d60[43] = (void*)lrc::game::FinishPhysicalObject;
    lrcVt_009c7d60[44] = (void*)lrc::game::ObjectSegmentMaterial;
    lrcVt_009c9388[0] = (void*)lrc::game::PhysicalPrimaryBaseMethods().destroy;
    lrcVt_009c9388[1] = (void*)&_purecall;
    lrcVt_009c9388[2] = (void*)&_purecall;
    lrcVt_009c9388[3] = (void*)&_purecall;
    lrcVt_009c9388[4] = (void*)&_purecall;
    lrcVt_009c9388[5] = (void*)&_purecall;
    lrcVt_009c9388[6] = (void*)&_purecall;
    lrcVt_009c9388[7] = (void*)&destroyRaceCamera;
    lrcVt_009c9388[8] = (void*)&_purecall;
    lrcVt_009c9388[9] = (void*)&_purecall;
    lrcVt_009c9388[10] = (void*)&_purecall;
    lrcVt_009c9388[11] = (void*)&_purecall;
    lrcVt_009c9388[12] = (void*)&_purecall;
    lrcVt_009c9388[13] = (void*)&_purecall;
    lrcVt_009c9388[14] = (void*)&_purecall;
    lrcVt_009c9388[15] = (void*)&_purecall;
    lrcVt_009c9388[16] = (void*)&lrcTarget_004010c4;
    lrcVt_009c9388[17] = (void*)&lrcTarget_004010c4;
    lrcVt_009c9388[18] = (void*)&acceptSceneRequest;
    lrcVt_009c9388[19] = (void*)&_purecall;
    lrcVt_009c9388[20] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c9388[21] = (void*)&_purecall;
    lrcVt_009c9388[22] = (void*)&_purecall;
    lrcVt_009c9388[23] = (void*)&_purecall;
    lrcVt_009c9388[24] = (void*)&_purecall;
    lrcVt_009c9388[25] = (void*)&_purecall;
    lrcVt_009c9388[26] = (void*)&_purecall;
    lrcVt_009c9388[27] = (void*)&_purecall;
    lrcVt_009c9388[28] = (void*)&_purecall;
    lrcVt_009c9388[29] = (void*)&_purecall;
    lrcVt_009c9388[30] = (void*)&_purecall;
    lrcVt_009c9388[31] = (void*)&_purecall;
    lrcVt_009c9388[32] = (void*)&_purecall;
    lrcVt_009c9388[33] = (void*)&_purecall;
    lrcVt_009c9388[34] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c9388[35] = (void*)&_purecall;
    lrcVt_009c9388[36] = (void*)&lrcTarget_00453994;
    lrcVt_009c9388[37] = (void*)&lrcTarget_00453994;
    lrcVt_009c9388[38] = (void*)&declineSceneRequest;
    lrcVt_009c9388[39] = (void*)&lrcTarget_00492ed0;
    lrcVt_009c9388[40] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c9388[41] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c9388[42] = (void*)&lrcTarget_00453994;
    lrcVt_009c9388[43] = (void*)&lrcTarget_00453994;
    lrcVt_009c9388[44] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c9388[45] = (void*)&lrcTarget_004010c4;
    lrcVt_009c9388[46] = (void*)&lrcTarget_00525288;
    lrcVt_009c9388[47] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c93a4[0] = (void*)&destroyRaceCamera;
    lrcVt_009c93a4[1] = (void*)&_purecall;
    lrcVt_009c93a4[2] = (void*)&_purecall;
    lrcVt_009c93a4[3] = (void*)&_purecall;
    lrcVt_009c93a4[4] = (void*)&_purecall;
    lrcVt_009c93a4[5] = (void*)&_purecall;
    lrcVt_009c93a4[6] = (void*)&_purecall;
    lrcVt_009c93a4[7] = (void*)&_purecall;
    lrcVt_009c93a4[8] = (void*)&_purecall;
    lrcVt_009c93a4[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009c93a4[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009c93a4[11] = (void*)&acceptSceneRequest;
    lrcVt_009c93a4[12] = (void*)&_purecall;
    lrcVt_009c93a4[13] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c93a4[14] = (void*)&_purecall;
    lrcVt_009c93a4[15] = (void*)&_purecall;
    lrcVt_009c93a4[16] = (void*)&_purecall;
    lrcVt_009c93a4[17] = (void*)&_purecall;
    lrcVt_009c93a4[18] = (void*)&_purecall;
    lrcVt_009c93a4[19] = (void*)&_purecall;
    lrcVt_009c93a4[20] = (void*)&_purecall;
    lrcVt_009c93a4[21] = (void*)&_purecall;
    lrcVt_009c93a4[22] = (void*)&_purecall;
    lrcVt_009c93a4[23] = (void*)&_purecall;
    lrcVt_009c93a4[24] = (void*)&_purecall;
    lrcVt_009c93a4[25] = (void*)&_purecall;
    lrcVt_009c93a4[26] = (void*)&_purecall;
    lrcVt_009c93a4[27] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c93a4[28] = (void*)&_purecall;
    lrcVt_009c93a4[29] = (void*)&lrcTarget_00453994;
    lrcVt_009c93a4[30] = (void*)&lrcTarget_00453994;
    lrcVt_009c93a4[31] = (void*)&declineSceneRequest;
    lrcVt_009c93a4[32] = (void*)&lrcTarget_00492ed0;
    lrcVt_009c93a4[33] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c93a4[34] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c93a4[35] = (void*)&lrcTarget_00453994;
    lrcVt_009c93a4[36] = (void*)&lrcTarget_00453994;
    lrcVt_009c93a4[37] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c93a4[38] = (void*)&lrcTarget_004010c4;
    lrcVt_009c93a4[39] = (void*)&lrcTarget_00525288;
    lrcVt_009c93a4[40] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c93d8[0] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c93d8[1] = (void*)&_purecall;
    lrcVt_009c93d8[2] = (void*)&_purecall;
    lrcVt_009c93d8[3] = (void*)&_purecall;
    lrcVt_009c93d8[4] = (void*)&_purecall;
    lrcVt_009c93d8[5] = (void*)&_purecall;
    lrcVt_009c93d8[6] = (void*)&_purecall;
    lrcVt_009c93d8[7] = (void*)&_purecall;
    lrcVt_009c93d8[8] = (void*)&_purecall;
    lrcVt_009c93d8[9] = (void*)&_purecall;
    lrcVt_009c93d8[10] = (void*)&_purecall;
    lrcVt_009c93d8[11] = (void*)&_purecall;
    lrcVt_009c93d8[12] = (void*)&_purecall;
    lrcVt_009c93d8[13] = (void*)&_purecall;
    lrcVt_009c93d8[14] = (void*)&destroyRaceBase<lrcVt_009c93d8>;
    lrcVt_009c93d8[15] = (void*)&_purecall;
    lrcVt_009c93d8[16] = (void*)&lrcTarget_00453994;
    lrcVt_009c93d8[17] = (void*)&lrcTarget_00453994;
    lrcVt_009c93d8[18] = (void*)&declineSceneRequest;
    lrcVt_009c93d8[19] = (void*)&lrcTarget_00492ed0;
    lrcVt_009c93d8[20] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c93d8[21] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_009c93d8[22] = (void*)&lrcTarget_00453994;
    lrcVt_009c93d8[23] = (void*)&lrcTarget_00453994;
    lrcVt_009c93d8[24] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c93d8[25] = (void*)&lrcTarget_004010c4;
    lrcVt_009c93d8[26] = (void*)&lrcTarget_00525288;
    lrcVt_009c93d8[27] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c9460[0] = (void*)lrc::game::WritePhysicalTransform;
    lrcVt_009c9460[1] = (void*)&lrcTarget_00472060;
    lrcVt_009c9460[2] = (void*)&lrcTarget_00472084;
    lrcVt_009c9460[3] = (void*)&lrcTarget_004720a8;
    lrcVt_009c9460[4] = (void*)lrc::game::DestroyPhysicalVehicle;
    lrcVt_009c9460[5] = (void*)lrc::game::UpdatePhysicalVehicleSounds;
    lrcVt_009c9460[6] = (void*)lrc::game::PredictPhysicalMotion;
    lrcVt_009c9460[7] = (void*)lrc::game::BeginPhysicalVehicleStep;
    lrcVt_009c9460[8] = (void*)lrc::game::RefreshPhysicalPose;
    lrcVt_009c9460[9] = (void*)lrc::game::PreparePhysicalWheels;
    lrcVt_009c9460[10] = (void*)lrc::game::SolvePhysicalContacts;
    lrcVt_009c9460[11] = (void*)lrc::game::AdvancePhysicalTransmission;
    lrcVt_009c9460[12] = (void*)lrc::game::CarAgainstGround;
    lrcVt_009c9460[13] = (void*)lrc::game::CarAgainstObject;
    lrcVt_009c9460[14] = (void*)lrc::game::ResolvePhysicalWheelContact;
    lrcVt_009c9460[15] = (void*)lrc::game::SolvePhysicalConstraints;
    lrcVt_009c9460[16] = (void*)&lrcTarget_004010c0;
    lrcVt_009c9460[17] = (void*)&lrcTarget_004010c0;
    lrcVt_009c9460[18] = (void*)&lrcTarget_00483e0c;
    lrcVt_009c9460[19] = (void*)lrc::game::ApplyPhysicalTransform;
    lrcVt_009c9460[20] = (void*)lrc::game::PositionPhysicalSteeringWheel;
    lrcVt_009c9460[21] = (void*)&lrcTarget_004a7868;
    lrcVt_009c9460[22] = (void*)lrc::game::UpdatePhysicalWheelPose;
    lrcVt_009c9460[23] = (void*)lrc::game::SubmitPhysicalObject;
    lrcVt_009c9460[24] = (void*)lrc::game::SubmitPhysicalObjectSecondary;
    lrcVt_009c9460[25] = (void*)&lrcTarget_004010c4;
    lrcVt_009c9460[26] = (void*)lrc::game::ApplyPhysicalDamage;
    lrcVt_009c9460[27] = (void*)lrc::game::ApplySegmentDamage;
    lrcVt_009c9460[28] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c9460[29] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c9460[30] = (void*)&lrcTarget_0048f1f8;
    lrcVt_009c9460[31] = (void*)&lrcTarget_00487390;
    lrcVt_009c9460[32] = (void*)&lrcTarget_00487bc4;
    lrcVt_009c9460[33] = (void*)&lrcTarget_00453994;
    lrcVt_009c9460[34] = (void*)&lrcTarget_00487be0;
    lrcVt_009c9460[35] = (void*)&lrcTarget_004720b8;
    lrcVt_009c9460[36] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c9460[37] = (void*)lrc::game::LoadPhysicalObject;
    lrcVt_009c9460[38] = (void*)lrc::game::AddPhysicalScenePart;
    lrcVt_009c9460[39] = (void*)lrc::game::LoadPhysicalNode;
    lrcVt_009c9460[40] = (void*)lrc::game::LinkPhysicalPoints;
    lrcVt_009c9460[41] = (void*)&lrcTarget_0049627c;
    lrcVt_009c9460[42] = (void*)lrc::game::LoadPhysicalObjectIni;
    lrcVt_009c9460[43] = (void*)lrc::game::FinishPhysicalObject;
    lrcVt_009c9460[44] = (void*)&lrcTarget_004a210c;
    lrcVt_009c9460[45] = (void*)&lrcTarget_0049dc14;
    lrcVt_009c9460[46] = (void*)&lrcTarget_0049feb0;
    lrcVt_009c9460[47] = (void*)lrc::game::IntegrateWheelSpeed;
    lrcVt_009c9460[48] = (void*)lrc::game::WritePhysicalTransform;
    lrcVt_009c9460[49] = (void*)&lrcTarget_00472060;
    lrcVt_009c9460[50] = (void*)&lrcTarget_00472084;
    lrcVt_009c9460[51] = (void*)lrc::game::SetPhysicalOwner;
    lrcVt_009c9460[52] = (void*)lrc::game::DestroyPhysicalCar;
    lrcVt_009c9460[53] = (void*)lrc::game::UpdatePhysicalVehicleSounds;
    lrcVt_009c9460[54] = (void*)lrc::game::PredictPhysicalMotion;
    lrcVt_009c9460[55] = (void*)lrc::game::StartPhysicalCarStep;
    lrcVt_009c9460[56] = (void*)lrc::game::FinishPhysicalCarStep;
    lrcVt_009c9460[57] = (void*)lrc::game::PreparePhysicalWheels;
    lrcVt_009c9460[58] = (void*)lrc::game::SolvePhysicalContacts;
    lrcVt_009c9460[59] = (void*)lrc::game::AdvancePhysicalTransmission;
    lrcVt_009c9460[60] = (void*)lrc::game::CarAgainstGround;
    lrcVt_009c9460[61] = (void*)lrc::game::CarAgainstObject;
    lrcVt_009c9460[62] = (void*)lrc::game::ResolvePhysicalWheelContact;
    lrcVt_009c9460[63] = (void*)lrc::game::SolvePhysicalConstraints;
    lrcVt_009c9520[0] = (void*)lrc::game::WritePhysicalTransform;
    lrcVt_009c9520[1] = (void*)&lrcTarget_00472060;
    lrcVt_009c9520[2] = (void*)&lrcTarget_00472084;
    lrcVt_009c9520[3] = (void*)lrc::game::SetPhysicalOwner;
    lrcVt_009c9520[4] = (void*)lrc::game::DestroyPhysicalCar;
    lrcVt_009c9520[5] = (void*)lrc::game::UpdatePhysicalVehicleSounds;
    lrcVt_009c9520[6] = (void*)lrc::game::PredictPhysicalMotion;
    lrcVt_009c9520[7] = (void*)lrc::game::StartPhysicalCarStep;
    lrcVt_009c9520[8] = (void*)lrc::game::FinishPhysicalCarStep;
    lrcVt_009c9520[9] = (void*)lrc::game::PreparePhysicalWheels;
    lrcVt_009c9520[10] = (void*)lrc::game::SolvePhysicalContacts;
    lrcVt_009c9520[11] = (void*)lrc::game::AdvancePhysicalTransmission;
    lrcVt_009c9520[12] = (void*)lrc::game::CarAgainstGround;
    lrcVt_009c9520[13] = (void*)lrc::game::CarAgainstObject;
    lrcVt_009c9520[14] = (void*)lrc::game::ResolvePhysicalWheelContact;
    lrcVt_009c9520[15] = (void*)lrc::game::SolvePhysicalConstraints;
    lrcVt_009c9520[16] = (void*)lrc::game::PhysicalMaterialContact;
    lrcVt_009c9520[17] = (void*)lrc::game::PhysicalCarContact;
    lrcVt_009c9520[18] = (void*)&lrcTarget_00483e0c;
    lrcVt_009c9520[19] = (void*)lrc::game::ApplyPhysicalTransform;
    lrcVt_009c9520[20] = (void*)lrc::game::PositionPhysicalSteeringWheel;
    lrcVt_009c9520[21] = (void*)&lrcTarget_004a73f0;
    lrcVt_009c9520[22] = (void*)lrc::game::UpdatePhysicalWheelPose;
    lrcVt_009c9520[23] = (void*)lrc::game::SubmitPhysicalVehicle;
    lrcVt_009c9520[24] = (void*)lrc::game::SubmitPhysicalCarSecondary;
    lrcVt_009c9520[25] = (void*)lrc::game::UpdatePhysicalProjector;
    lrcVt_009c9520[26] = (void*)lrc::game::ApplyPhysicalDamage;
    lrcVt_009c9520[27] = (void*)lrc::game::DamagePhysicalCarSegment;
    lrcVt_009c9520[28] = (void*)lrc::game::PhysicalResetRequested;
    lrcVt_009c9520[29] = (void*)&lrcTarget_0048fd6c;
    lrcVt_009c9520[30] = (void*)&lrcTarget_0048fd74;
    lrcVt_009c9520[31] = (void*)&lrcTarget_00487390;
    lrcVt_009c9520[32] = (void*)lrc::game::PhysicalCarVisible;
    lrcVt_009c9520[33] = (void*)lrc::game::DetachPhysicalCar;
    lrcVt_009c9520[34] = (void*)&lrcTarget_00487be0;
    lrcVt_009c9520[35] = (void*)&lrcTarget_004720b8;
    lrcVt_009c9520[36] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009c9520[37] = (void*)lrc::game::LoadPhysicalObject;
    lrcVt_009c9520[38] = (void*)lrc::game::AddPhysicalScenePart;
    lrcVt_009c9520[39] = (void*)lrc::game::LoadPhysicalNode;
    lrcVt_009c9520[40] = (void*)lrc::game::LinkPhysicalPoints;
    lrcVt_009c9520[41] = (void*)&lrcTarget_0049627c;
    lrcVt_009c9520[42] = (void*)lrc::game::LoadPhysicalObjectIni;
    lrcVt_009c9520[43] = (void*)lrc::game::FinishPhysicalObject;
    lrcVt_009c9520[44] = (void*)&lrcTarget_004a210c;
    lrcVt_009c9520[45] = (void*)&lrcTarget_0049dc14;
    lrcVt_009c9520[46] = (void*)&lrcTarget_0049feb0;
    lrcVt_009c9520[47] = (void*)lrc::game::IntegrateWheelSpeed;
    lrcVt_009c9520[48] = (void*)lrc::game::EngineSpeedToRpm;
    lrcVt_009c9520[49] = (void*)lrc::game::EngineSpeedToRadians;
    lrcVt_009c9520[50] = (void*)lrc::game::UpdatePhysicalCarAdrenalin;
    lrcVt_009c9600[0] = (void*)lrc::game::PhysicalPrimaryCarMethods().destroy;
    lrcVt_009c9600[1] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeTransform;
    lrcVt_009c9600[2] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeVelocity;
    lrcVt_009c9600[3] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeAngularVelocity;
    lrcVt_009c9600[4] = (void*)lrc::game::PhysicalPrimaryCarMethods().setEnabled;
    lrcVt_009c9600[5] = (void*)lrc::game::PhysicalPrimaryCarMethods().vehicle;
    lrcVt_009c9600[6] = (void*)lrc::game::PhysicalPrimaryCarMethods().queryValue;
    lrcVt_009c96e0[0] = (void*)lrc::game::PhysicalSecondaryCarMethods().writeBounds;
    lrcVt_009c96e0[1] = (void*)lrc::game::PhysicalSecondaryCarMethods().queryState;
    lrcVt_009c96e0[2] = (void*)lrc::game::PhysicalSecondaryCarMethods().writePresentation;
    lrcVt_009c96e0[3] = (void*)lrc::game::PhysicalSecondaryCarMethods().submit;
    lrcVt_009c96e0[4] = (void*)lrc::game::PhysicalSecondaryCarMethods().field04IsSet;
    lrcVt_009c96e0[5] = (void*)&lrcTarget_00772858;
    lrcVt_009c97c0[0] = reinterpret_cast<void*>(lrc::game::GameDeferredActionBaseMethods().destroy);
    lrcVt_009c97c0[1] = (void*)&_purecall;
    lrcVt_009c97c8[0] = reinterpret_cast<void*>(lrc::game::GameDeferredActionBaseMethods().destroy);
    lrcVt_009c97c8[1] = (void*)&restorePlayerInputState;
    lrcVt_009c97d0[0] = (void*)&lrcTarget_00525288;
    lrcVt_009c97d0[1] = (void*)&lrcTarget_0048fda8;
    lrcVt_009c97d0[2] = (void*)&raceBodyName;
    lrcVt_009c97d0[3] = (void*)&acceptSceneRequest;
    lrcVt_009c97e0[0] = (void*)&deletePhysicalScene;
    lrcVt_009c97e0[1] = (void*)&nameOfadrenalin2;
    lrcVt_009c97e0[2] = (void*)&lrcTarget_0048fe68;
    lrcVt_009c97e0[3] = (void*)&lrcTarget_00490f4c;
    lrcVt_009c97e0[4] = (void*)&declineSceneRequest;
    lrcVt_009c97e0[5] = (void*)&lrcTarget_00492ed0;
    lrcVt_009c97e0[6] = (void*)&race_input::shortcut;
    lrcVt_009c97e0[7] = (void*)&race_input::beginFrame;
    lrcVt_009c97e0[8] = (void*)&lrcTarget_00453994;
    lrcVt_009c97e0[9] = (void*)&drawPhysicalOverlay;
    lrcVt_009c97e0[10] = (void*)&lrcTarget_00493fac;
    lrcVt_009c97e0[11] = (void*)&lrcTarget_004010c4;
    lrcVt_009c97e0[12] = (void*)&actor_callbacks::activeVehicle<false>;
    lrcVt_009c97e0[13] = (void*)&actor_callbacks::activeVehicle<true>;
    lrcVt_009c9818[0] = reinterpret_cast<void*>(lrc::game::GameDeferredActionBaseMethods().destroy);
    lrcVt_009c9818[1] = (void*)&actor_callbacks::loadGameMenu;
    lrcVt_009cb3b0[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb3b0[1] = (void*)&_purecall;
    lrcVt_009cb3b0[2] = (void*)&raceCameraController;
    lrcVt_009cb3b0[3] = (void*)&_purecall;
    lrcVt_009cb3b0[4] = (void*)&enterRaceCamera;
    lrcVt_009cb3b0[5] = (void*)&leaveRaceCamera;
    lrcVt_009cb3b0[6] = (void*)&_purecall;
    lrcVt_009cb3b0[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb3b0[8] = (void*)&race_view::setTransform;
    lrcVt_009cb3b0[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb3b0[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb3b0[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb3b0[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb3b0[13] = (void*)&camera_state::loadCommon;
    lrcVt_009cb414[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb414[1] = (void*)&race_view::attach;
    lrcVt_009cb414[2] = (void*)&raceCameraController;
    lrcVt_009cb414[3] = (void*)&releaseRaceObject;
    lrcVt_009cb414[4] = (void*)&camera_state::resetChase;
    lrcVt_009cb414[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb414[6] = (void*)&camera_state::advanceChase;
    lrcVt_009cb414[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb414[8] = (void*)&race_view::setTransform;
    lrcVt_009cb414[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb414[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb414[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb414[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb414[13] = (void*)&camera_state::loadChase;
    lrcVt_009cb44c[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb44c[1] = (void*)&race_view::attach;
    lrcVt_009cb44c[2] = (void*)&raceCameraController;
    lrcVt_009cb44c[3] = (void*)&releaseRaceObject;
    lrcVt_009cb44c[4] = (void*)&setRaceCameraProjection;
    lrcVt_009cb44c[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb44c[6] = (void*)&UpdateFixedRaceCamera;
    lrcVt_009cb44c[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb44c[8] = (void*)&race_view::setTransform;
    lrcVt_009cb44c[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb44c[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb44c[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb44c[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb44c[13] = (void*)&camera_state::loadPosition<camera_state::Placement::Fixed>;
    lrcVt_009cb484[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb484[1] = (void*)&race_view::attach;
    lrcVt_009cb484[2] = (void*)&raceCameraController;
    lrcVt_009cb484[3] = (void*)&releaseRaceObject;
    lrcVt_009cb484[4] = (void*)&setRaceCameraProjection;
    lrcVt_009cb484[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb484[6] = (void*)&camera_state::mounted;
    lrcVt_009cb484[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb484[8] = (void*)&race_view::setTransform;
    lrcVt_009cb484[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb484[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb484[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb484[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb484[13] = (void*)&camera_state::loadReplayMount;
    lrcVt_009cb4bc[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb4bc[1] = (void*)&camera_state::setStageTarget;
    lrcVt_009cb4bc[2] = (void*)&raceCameraController;
    lrcVt_009cb4bc[3] = (void*)&releaseRaceObject;
    lrcVt_009cb4bc[4] = (void*)&setRaceCameraProjection;
    lrcVt_009cb4bc[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb4bc[6] = (void*)&camera_state::lookAtVehicle;
    lrcVt_009cb4bc[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb4bc[8] = (void*)&race_view::setTransform;
    lrcVt_009cb4bc[9] = (void*)&race_view::moveOffset;
    lrcVt_009cb4bc[10] = (void*)&race_view::setOffset;
    lrcVt_009cb4bc[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb4bc[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb4bc[13] = (void*)&camera_state::loadPosition<camera_state::Placement::Scene>;
    lrcVt_009cb4f4[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb4f4[1] = (void*)&setEffectParameter;
    lrcVt_009cb4f4[2] = (void*)&raceCameraController;
    lrcVt_009cb4f4[3] = (void*)&releaseRaceObject;
    lrcVt_009cb4f4[4] = (void*)&setRaceCameraProjection;
    lrcVt_009cb4f4[5] = (void*)&leaveRaceCamera;
    lrcVt_009cb4f4[6] = (void*)&camera_state::updateFirstPerson;
    lrcVt_009cb4f4[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb4f4[8] = (void*)&race_view::setTransform;
    lrcVt_009cb4f4[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb4f4[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb4f4[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb4f4[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb4f4[13] = (void*)&camera_state::loadFirstPerson;
    lrcVt_009cb52c[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb52c[1] = (void*)&setEffectParameter;
    lrcVt_009cb52c[2] = (void*)&raceCameraController;
    lrcVt_009cb52c[3] = (void*)&releaseRaceObject;
    lrcVt_009cb52c[4] = (void*)&setRaceCameraProjection;
    lrcVt_009cb52c[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb52c[6] = (void*)&camera_state::lookAtVehicle;
    lrcVt_009cb52c[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb52c[8] = (void*)&race_view::setTransform;
    lrcVt_009cb52c[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb52c[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb52c[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb52c[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb52c[13] = (void*)&camera_state::loadPosition<camera_state::Placement::View>;
    lrcVt_009cb564[0] = (void*)&camera_state::deleteFollow;
    lrcVt_009cb564[1] = (void*)&race_view::attach;
    lrcVt_009cb564[2] = (void*)&raceCameraController;
    lrcVt_009cb564[3] = (void*)&releaseRaceObject;
    lrcVt_009cb564[4] = (void*)&camera_state::resetFollow;
    lrcVt_009cb564[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb564[6] = (void*)&camera_state::advanceFollow;
    lrcVt_009cb564[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb564[8] = (void*)&race_view::setTransform;
    lrcVt_009cb564[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb564[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb564[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb564[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb564[13] = (void*)&camera_state::loadFollow;
    lrcVt_009cb59c[0] = (void*)&camera_state::deleteFollow;
    lrcVt_009cb59c[1] = (void*)&race_view::attach;
    lrcVt_009cb59c[2] = (void*)&raceCameraController;
    lrcVt_009cb59c[3] = (void*)&race_view::closeCamera<0x130>;
    lrcVt_009cb59c[4] = (void*)&camera_state::resetAnimated;
    lrcVt_009cb59c[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[6] = (void*)&camera_state::advanceAnimated;
    lrcVt_009cb59c[7] = (void*)&camera_state::liveMatrices;
    lrcVt_009cb59c[8] = (void*)&race_view::setTransform;
    lrcVt_009cb59c[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb59c[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[13] = (void*)&camera_state::loadAnimated<camera_state::Animated>;
    lrcVt_009cb59c[14] = (void*)&camera_state::deleteFollow;
    lrcVt_009cb59c[15] = (void*)&race_view::attach;
    lrcVt_009cb59c[16] = (void*)&raceCameraController;
    lrcVt_009cb59c[17] = (void*)&race_view::closeCamera<0x13c>;
    lrcVt_009cb59c[18] = (void*)&camera_state::resetDirect;
    lrcVt_009cb59c[19] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[20] = (void*)&camera_state::advanceDirect;
    lrcVt_009cb59c[21] = (void*)&camera_state::storedMatrices;
    lrcVt_009cb59c[22] = (void*)&race_view::setTransform;
    lrcVt_009cb59c[23] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[24] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[25] = (void*)&acceptSceneRequest;
    lrcVt_009cb59c[26] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[27] = (void*)&camera_state::loadAnimated<camera_state::Direct>;
    lrcVt_009cb59c[28] = (void*)&destroyRaceCamera;
    lrcVt_009cb59c[29] = (void*)&setEffectParameter;
    lrcVt_009cb59c[30] = (void*)&raceCameraController;
    lrcVt_009cb59c[31] = (void*)&race_view::closeOwnedCamera;
    lrcVt_009cb59c[32] = (void*)&race_view::refreshMode;
    lrcVt_009cb59c[33] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[34] = (void*)&camera_state::animate;
    lrcVt_009cb59c[35] = (void*)&camera_state::matrices<true>;
    lrcVt_009cb59c[36] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[37] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[38] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[39] = (void*)&acceptSceneRequest;
    lrcVt_009cb59c[40] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[41] = (void*)&camera_state::loadDirected;
    lrcVt_009cb59c[42] = (void*)&camera_state::deleteWithBuffers;
    lrcVt_009cb59c[43] = (void*)&race_view::attach;
    lrcVt_009cb59c[44] = (void*)&raceCameraController;
    lrcVt_009cb59c[45] = (void*)&releaseRaceObject;
    lrcVt_009cb59c[46] = (void*)&camera_state::resetSmoothed;
    lrcVt_009cb59c[47] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[48] = (void*)&camera_state::advanceMounted;
    lrcVt_009cb59c[49] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb59c[50] = (void*)&race_view::setTransform;
    lrcVt_009cb59c[51] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[52] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb59c[53] = (void*)&acceptSceneRequest;
    lrcVt_009cb59c[54] = (void*)&lrcTarget_00453994;
    lrcVt_009cb59c[55] = (void*)&camera_state::loadSmoothed;
    lrcVt_009cb5d4[0] = (void*)&camera_state::deleteFollow;
    lrcVt_009cb5d4[1] = (void*)&race_view::attach;
    lrcVt_009cb5d4[2] = (void*)&raceCameraController;
    lrcVt_009cb5d4[3] = (void*)&race_view::closeCamera<0x13c>;
    lrcVt_009cb5d4[4] = (void*)&camera_state::resetDirect;
    lrcVt_009cb5d4[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[6] = (void*)&camera_state::advanceDirect;
    lrcVt_009cb5d4[7] = (void*)&camera_state::storedMatrices;
    lrcVt_009cb5d4[8] = (void*)&race_view::setTransform;
    lrcVt_009cb5d4[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb5d4[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[13] = (void*)&camera_state::loadAnimated<camera_state::Direct>;
    lrcVt_009cb5d4[14] = (void*)&destroyRaceCamera;
    lrcVt_009cb5d4[15] = (void*)&setEffectParameter;
    lrcVt_009cb5d4[16] = (void*)&raceCameraController;
    lrcVt_009cb5d4[17] = (void*)&race_view::closeOwnedCamera;
    lrcVt_009cb5d4[18] = (void*)&race_view::refreshMode;
    lrcVt_009cb5d4[19] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[20] = (void*)&camera_state::animate;
    lrcVt_009cb5d4[21] = (void*)&camera_state::matrices<true>;
    lrcVt_009cb5d4[22] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[23] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[24] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[25] = (void*)&acceptSceneRequest;
    lrcVt_009cb5d4[26] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[27] = (void*)&camera_state::loadDirected;
    lrcVt_009cb5d4[28] = (void*)&camera_state::deleteWithBuffers;
    lrcVt_009cb5d4[29] = (void*)&race_view::attach;
    lrcVt_009cb5d4[30] = (void*)&raceCameraController;
    lrcVt_009cb5d4[31] = (void*)&releaseRaceObject;
    lrcVt_009cb5d4[32] = (void*)&camera_state::resetSmoothed;
    lrcVt_009cb5d4[33] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[34] = (void*)&camera_state::advanceMounted;
    lrcVt_009cb5d4[35] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb5d4[36] = (void*)&race_view::setTransform;
    lrcVt_009cb5d4[37] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[38] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb5d4[39] = (void*)&acceptSceneRequest;
    lrcVt_009cb5d4[40] = (void*)&lrcTarget_00453994;
    lrcVt_009cb5d4[41] = (void*)&camera_state::loadSmoothed;
    lrcVt_009cb60c[0] = (void*)&destroyRaceCamera;
    lrcVt_009cb60c[1] = (void*)&setEffectParameter;
    lrcVt_009cb60c[2] = (void*)&raceCameraController;
    lrcVt_009cb60c[3] = (void*)&race_view::closeOwnedCamera;
    lrcVt_009cb60c[4] = (void*)&race_view::refreshMode;
    lrcVt_009cb60c[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb60c[6] = (void*)&camera_state::animate;
    lrcVt_009cb60c[7] = (void*)&camera_state::matrices<true>;
    lrcVt_009cb60c[8] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb60c[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb60c[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb60c[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb60c[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb60c[13] = (void*)&camera_state::loadDirected;
    lrcVt_009cb60c[14] = (void*)&camera_state::deleteWithBuffers;
    lrcVt_009cb60c[15] = (void*)&race_view::attach;
    lrcVt_009cb60c[16] = (void*)&raceCameraController;
    lrcVt_009cb60c[17] = (void*)&releaseRaceObject;
    lrcVt_009cb60c[18] = (void*)&camera_state::resetSmoothed;
    lrcVt_009cb60c[19] = (void*)&lrcTarget_00453994;
    lrcVt_009cb60c[20] = (void*)&camera_state::advanceMounted;
    lrcVt_009cb60c[21] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb60c[22] = (void*)&race_view::setTransform;
    lrcVt_009cb60c[23] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb60c[24] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb60c[25] = (void*)&acceptSceneRequest;
    lrcVt_009cb60c[26] = (void*)&lrcTarget_00453994;
    lrcVt_009cb60c[27] = (void*)&camera_state::loadSmoothed;
    lrcVt_009cb644[0] = (void*)&camera_state::deleteWithBuffers;
    lrcVt_009cb644[1] = (void*)&race_view::attach;
    lrcVt_009cb644[2] = (void*)&raceCameraController;
    lrcVt_009cb644[3] = (void*)&releaseRaceObject;
    lrcVt_009cb644[4] = (void*)&camera_state::resetSmoothed;
    lrcVt_009cb644[5] = (void*)&lrcTarget_00453994;
    lrcVt_009cb644[6] = (void*)&camera_state::advanceMounted;
    lrcVt_009cb644[7] = (void*)&camera_state::matrices<false>;
    lrcVt_009cb644[8] = (void*)&race_view::setTransform;
    lrcVt_009cb644[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb644[10] = (void*)&lrcTarget_004010c4;
    lrcVt_009cb644[11] = (void*)&acceptSceneRequest;
    lrcVt_009cb644[12] = (void*)&lrcTarget_00453994;
    lrcVt_009cb644[13] = (void*)&camera_state::loadSmoothed;
    lrcVt_009d08a0[0] = (void*)&deleteRacePlayer;
    lrcVt_009d11b0[0] = (void*)&race_view::releasePlayer;
    lrcVt_009d11b0[1] = (void*)&deleteGarageRegistry;
    lrcVt_009d11b4[0] = (void*)&deleteGarageRegistry;
    lrcVt_009d32f8[0] = (void*)&race_finish::release;
    lrcVt_009d32f8[1] = (void*)&nameOfend_race;
    lrcVt_009d32f8[2] = (void*)&race_finish::enter;
    lrcVt_009d32f8[3] = (void*)&race_finish::releaseCamera;
    lrcVt_009d32f8[4] = (void*)&declineSceneRequest;
    lrcVt_009d32f8[5] = (void*)&lrcTarget_00492ed0;
    lrcVt_009d32f8[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009d32f8[7] = (void*)&race_finish::update;
    lrcVt_009d32f8[8] = (void*)&lrcTarget_00453994;
    lrcVt_009d32f8[9] = (void*)&lrcTarget_00453994;
    lrcVt_009d32f8[10] = (void*)&race_finish::getWorld;
    lrcVt_009d32f8[11] = (void*)&lrcTarget_004010c4;
    lrcVt_009d32f8[12] = (void*)&lrcTarget_00525288;
    lrcVt_009d6218[0] = (void*)&widget_route::destroyEvent;
    lrcVt_009d6218[1] = (void*)&pushRaceObject<raceText_Event, 0x10>;
    lrcVt_009d6218[2] = (void*)&widgetEventField;
    lrcVt_009d6218[3] = (void*)&lrcTarget_0048fda8;
    lrcVt_009d6228[0] = (void*)&destroyRaceBase<lrcVt_009d6228>;
    lrcVt_009d6228[1] = (void*)&_purecall;
    lrcVt_009d6228[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009d6228[3] = (void*)&lrcTarget_00521efc;
    lrcVt_009d6228[4] = (void*)&lrcTarget_00521fb8;
    lrcVt_009d6228[5] = (void*)&nameOfEventHandlerNode;
    lrcVt_009d6228[6] = (void*)&pushRaceObject<raceText_EventHandlerNode, 4>;
    lrcVt_009d85e0[0] = (void*)&actor_callbacks::destroyNetworkPlayer;
    lrcVt_009d85e0[1] = (void*)&releaseRaceObject;
    lrcVt_009d85e0[2] = (void*)&lrc::game::aiBaseAdvance;
    lrcVt_009d85e0[3] = (void*)&actor_callbacks::matchesPlayer<0x7074656eu>;
    lrcVt_009d85e0[4] = (void*)&lrcTarget_004010c4;
    lrcVt_009d85e0[5] = (void*)&lrcTarget_004010c0;
    lrcVt_009d85e0[6] = (void*)&startCarPlayer;
    lrcVt_009d85e0[7] = (void*)&deactivateCarPlayer;
    lrcVt_009d85e0[8] = (void*)&startPlayerScore;
    lrcVt_009d85e0[9] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().recordEvent);
    lrcVt_009d85e0[10] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009d85e0[11] = (void*)&finishCarPlayer;
    lrcVt_009d85e0[12] = (void*)&carRoadIndex;
    lrcVt_009d85e0[13] = (void*)&carRoadParameter;
    lrcVt_009d85e0[14] = reinterpret_cast<void*>(lrc::game::BaseCarPlayerMethods().selectRoad);
    lrcVt_009d85e0[15] = (void*)&lrcTarget_004010c4;
    lrcVt_009d85e0[16] = (void*)&lrcTarget_004010c4;
    lrcVt_009d85e0[17] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[18] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[19] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[20] = (void*)&network_race::advance;
    lrcVt_009d85e0[21] = (void*)&nameOfnet_client;
    lrcVt_009d85e0[22] = (void*)&lrcTarget_004010c4;
    lrcVt_009d85e0[23] = (void*)&lrcTarget_004010c4;
    lrcVt_009d85e0[24] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[25] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[26] = (void*)&lrcTarget_00453994;
    lrcVt_009d85e0[27] = (void*)&network_race::exchange;
    lrcVt_009d85e0[28] = (void*)&nameOfclient_last;
    lrcVt_009d861c[0] = (void*)&lrcTarget_004010c4;
    lrcVt_009d861c[1] = (void*)&lrcTarget_004010c4;
    lrcVt_009d861c[2] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[3] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[4] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[5] = (void*)&network_race::advance;
    lrcVt_009d861c[6] = (void*)&nameOfnet_client;
    lrcVt_009d861c[7] = (void*)&lrcTarget_004010c4;
    lrcVt_009d861c[8] = (void*)&lrcTarget_004010c4;
    lrcVt_009d861c[9] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[10] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[11] = (void*)&lrcTarget_00453994;
    lrcVt_009d861c[12] = (void*)&network_race::exchange;
    lrcVt_009d861c[13] = (void*)&nameOfclient_last;
    lrcVt_009d8638[0] = (void*)&lrcTarget_004010c4;
    lrcVt_009d8638[1] = (void*)&lrcTarget_004010c4;
    lrcVt_009d8638[2] = (void*)&lrcTarget_00453994;
    lrcVt_009d8638[3] = (void*)&lrcTarget_00453994;
    lrcVt_009d8638[4] = (void*)&lrcTarget_00453994;
    lrcVt_009d8638[5] = (void*)&network_race::exchange;
    lrcVt_009d8638[6] = (void*)&nameOfclient_last;
    lrcVt_009dc400[0] = (void*)lrc::game::WritePhysicalTransform;
    lrcVt_009dc400[1] = (void*)&lrcTarget_00472060;
    lrcVt_009dc400[2] = (void*)&lrcTarget_00472084;
    lrcVt_009dc400[3] = (void*)lrc::game::SetPhysicalOwner;
    lrcVt_009dc400[4] = (void*)lrc::game::DestroyPhysicalFactoryCar;
    lrcVt_009dc400[5] = (void*)lrc::game::UpdatePhysicalVehicleSounds;
    lrcVt_009dc400[6] = (void*)lrc::game::PredictPhysicalMotion;
    lrcVt_009dc400[7] = (void*)lrc::game::StartPhysicalCarStep;
    lrcVt_009dc400[8] = (void*)lrc::game::FinishPhysicalCarStep;
    lrcVt_009dc400[9] = (void*)lrc::game::PreparePhysicalWheels;
    lrcVt_009dc400[10] = (void*)lrc::game::SolvePhysicalContacts;
    lrcVt_009dc400[11] = (void*)lrc::game::AdvancePhysicalTransmission;
    lrcVt_009dc400[12] = (void*)lrc::game::CarAgainstGround;
    lrcVt_009dc400[13] = (void*)lrc::game::CarAgainstObject;
    lrcVt_009dc400[14] = (void*)lrc::game::ResolvePhysicalWheelContact;
    lrcVt_009dc400[15] = (void*)lrc::game::SolvePhysicalConstraints;
    lrcVt_009dc400[16] = (void*)lrc::game::PhysicalMaterialContact;
    lrcVt_009dc400[17] = (void*)lrc::game::PhysicalCarContact;
    lrcVt_009dc400[18] = (void*)&lrcTarget_00483e0c;
    lrcVt_009dc400[19] = (void*)lrc::game::ApplyPhysicalTransform;
    lrcVt_009dc400[20] = (void*)lrc::game::PositionPhysicalSteeringWheel;
    lrcVt_009dc400[21] = (void*)&lrcTarget_004a73f0;
    lrcVt_009dc400[22] = (void*)lrc::game::UpdatePhysicalWheelPose;
    lrcVt_009dc400[23] = (void*)lrc::game::SubmitPhysicalVehicle;
    lrcVt_009dc400[24] = (void*)lrc::game::SubmitPhysicalCarSecondary;
    lrcVt_009dc400[25] = (void*)lrc::game::UpdatePhysicalProjector;
    lrcVt_009dc400[26] = (void*)lrc::game::ApplyPhysicalDamage;
    lrcVt_009dc400[27] = (void*)lrc::game::DamagePhysicalCarSegment;
    lrcVt_009dc400[28] = (void*)lrc::game::PhysicalResetRequested;
    lrcVt_009dc400[29] = (void*)&lrcTarget_0048fd6c;
    lrcVt_009dc400[30] = (void*)&lrcTarget_0048fd74;
    lrcVt_009dc400[31] = (void*)&lrcTarget_00487390;
    lrcVt_009dc400[32] = (void*)lrc::game::PhysicalCarVisible;
    lrcVt_009dc400[33] = (void*)lrc::game::DetachPhysicalCar;
    lrcVt_009dc400[34] = (void*)&lrcTarget_00487be0;
    lrcVt_009dc400[35] = (void*)&lrcTarget_004720b8;
    lrcVt_009dc400[36] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009dc400[37] = (void*)lrc::game::LoadPhysicalObject;
    lrcVt_009dc400[38] = (void*)lrc::game::AddPhysicalScenePart;
    lrcVt_009dc400[39] = (void*)lrc::game::LoadPhysicalNode;
    lrcVt_009dc400[40] = (void*)lrc::game::LinkPhysicalPoints;
    lrcVt_009dc400[41] = (void*)&lrcTarget_0049627c;
    lrcVt_009dc400[42] = (void*)lrc::game::LoadPhysicalObjectIni;
    lrcVt_009dc400[43] = (void*)lrc::game::FinishPhysicalObject;
    lrcVt_009dc400[44] = (void*)&lrcTarget_004a210c;
    lrcVt_009dc400[45] = (void*)&lrcTarget_0049dc14;
    lrcVt_009dc400[46] = (void*)&lrcTarget_0049feb0;
    lrcVt_009dc400[47] = (void*)lrc::game::IntegrateWheelSpeed;
    lrcVt_009dc400[48] = (void*)lrc::game::EngineSpeedToRpm;
    lrcVt_009dc400[49] = (void*)lrc::game::EngineSpeedToRadians;
    lrcVt_009dc400[50] = (void*)lrc::game::UpdatePhysicalCarAdrenalin;
    lrcVt_009dc4e0[0] = (void*)lrc::game::PhysicalPrimaryFactoryMethods().destroy;
    lrcVt_009dc4e0[1] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeTransform;
    lrcVt_009dc4e0[2] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeVelocity;
    lrcVt_009dc4e0[3] = (void*)lrc::game::PhysicalPrimaryCarMethods().writeAngularVelocity;
    lrcVt_009dc4e0[4] = (void*)lrc::game::PhysicalPrimaryCarMethods().setEnabled;
    lrcVt_009dc4e0[5] = (void*)lrc::game::PhysicalPrimaryCarMethods().vehicle;
    lrcVt_009dc4e0[6] = (void*)lrc::game::PhysicalPrimaryCarMethods().queryValue;
    lrcVt_009dc5c0[0] = (void*)lrc::game::PhysicalSecondaryCarMethods().writeBounds;
    lrcVt_009dc5c0[1] = (void*)lrc::game::PhysicalSecondaryCarMethods().queryState;
    lrcVt_009dc5c0[2] = (void*)lrc::game::PhysicalSecondaryCarMethods().writePresentation;
    lrcVt_009dc5c0[3] = (void*)lrc::game::PhysicalSecondaryCarMethods().submit;
    lrcVt_009dc5c0[4] = (void*)lrc::game::PhysicalSecondaryCarMethods().field04IsSet;
    lrcVt_009dc5c0[5] = (void*)&lrcTarget_00772858;
    lrcVt_009dc6a0[0] = (void*)lrc::game::DestroyFactoryVehicleEffects;
    lrcVt_009dc6a0[1] = (void*)lrc::game::AttachPhysicalEffectNode;
    lrcVt_009dc6a0[2] = (void*)&lrcTarget_004010c4;
    lrcVt_009dc6a0[3] = (void*)lrc::game::LoadPhysicalEffects;
    lrcVt_009dc6a0[4] = (void*)lrc::game::DestroyFactoryVehicleDamage;
    lrcVt_009dc6a0[5] = (void*)lrc::game::PhysicalFactoryDamageMethods().setDeformEnabled;
    lrcVt_009dc6b0[0] = (void*)lrc::game::DestroyFactoryVehicleDamage;
    lrcVt_009dc6b0[1] = (void*)lrc::game::PhysicalFactoryDamageMethods().setDeformEnabled;
    lrcVt_009e2d90[0] = (void*)&deleteSceneNames;
    lrcVt_009e2d90[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e2d90[2] = (void*)&traceReference<true>;
    lrcVt_009e2d90[3] = (void*)&traceReference<false>;
    lrcVt_009e2d90[4] = (void*)&isRaceObject;
    lrcVt_009e2d90[5] = (void*)&nameOfNameMap;
    lrcVt_009e2d90[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e2d90[7] = (void*)&deleteAnimationGraph;
    lrcVt_009e2d90[8] = (void*)&lrcTarget_00453994;
    lrcVt_009e2d90[9] = (void*)&traceReference<true>;
    lrcVt_009e2d90[10] = (void*)&traceReference<false>;
    lrcVt_009e2d90[11] = (void*)&isDialogClass;
    lrcVt_009e2d90[12] = (void*)&nameOfDObject;
    lrcVt_009e2d90[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e2d90[14] = (void*)&nameOfAnimationGraph;
    lrcVt_009e5500[0] = (void*)&widget_control::deleteInput;
    lrcVt_009e5500[1] = (void*)&pushRaceObject<raceText_StdPcInputEvent, 0x29>;
    lrcVt_009e5500[2] = (void*)&widget_control::inputField;
    lrcVt_009e5500[3] = (void*)&widget_control::assignEvent;
    lrcVt_009e7a20[0] = (void*)&widget_route::destroyEvent;
    lrcVt_009e7a20[1] = (void*)&pushRaceObject<raceText_PassUpEvent, 0x14>;
    lrcVt_009e7a20[2] = (void*)&widgetEventField;
    lrcVt_009e7a20[3] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7a40[0] = (void*)&film::destroyProperties;
    lrcVt_009e7a40[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7a40[2] = (void*)&traceReference<true>;
    lrcVt_009e7a40[3] = (void*)&traceReference<false>;
    lrcVt_009e7a40[4] = (void*)&isRaceObject;
    lrcVt_009e7a40[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7a40[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7a40[7] = (void*)&_purecall;
    lrcVt_009e7a40[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7a40[9] = (void*)&_purecall;
    lrcVt_009e7a40[10] = (void*)&_purecall;
    lrcVt_009e7a40[11] = (void*)&_purecall;
    lrcVt_009e7a40[12] = (void*)&findRaceProperty;
    lrcVt_009e7a40[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7a40[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7a40[15] = (void*)&emptyTrackTime;
    lrcVt_009e7a40[16] = (void*)&emptyVector;
    lrcVt_009e7a40[17] = (void*)&defaultGuiColor;
    lrcVt_009e7a40[18] = (void*)&nameOfempty;
    lrcVt_009e7a40[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7a40[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7a40[26] = (void*)&loadRaceProperties;
    lrcVt_009e7a40[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7a40[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7a40[29] = (void*)&readRaceProperty;
    lrcVt_009e7a40[30] = (void*)&writeRaceProperty;
    lrcVt_009e7a40[31] = (void*)&pushRacePropertyObject;
    lrcVt_009e7a40[32] = (void*)&pushRaceObject<raceText_GuiDistance, 0x24>;
    lrcVt_009e7a40[33] = (void*)&destroyVisual;
    lrcVt_009e7a40[34] = (void*)&detachVisual;
    lrcVt_009e7a40[35] = (void*)&attachVisual;
    lrcVt_009e7a40[36] = (void*)&reattachGuiChild<0xc0, 8>;
    lrcVt_009e7a40[37] = (void*)&updateVisual;
    lrcVt_009e7a40[38] = (void*)&drawChildren;
    lrcVt_009e7a40[39] = (void*)&findVisual;
    lrcVt_009e7a40[40] = (void*)&requireVisual;
    lrcVt_009e7a40[41] = (void*)&lrcTarget_004010c4;
    lrcVt_009e7a40[42] = (void*)&guiProperties<0xd4, lrcVt_009e7ce0, 0x1c>;
    lrcVt_009e7a40[43] = (void*)&matchesDialogClass;
    lrcVt_009e7a40[44] = (void*)&copyGuiClass<raceDialogs, 0xa58>;
    lrcVt_009e7a40[45] = (void*)&nameOfGuiVisual;
    lrcVt_009e7a40[46] = (void*)&pushRaceObject<raceText_GuiVisual, 0xd8>;
    lrcVt_009e7ac0[0] = (void*)&pushRaceObject<raceText_GuiDistance, 0x24>;
    lrcVt_009e7ac0[1] = (void*)&destroyVisual;
    lrcVt_009e7ac0[2] = (void*)&detachVisual;
    lrcVt_009e7ac0[3] = (void*)&attachVisual;
    lrcVt_009e7ac0[4] = (void*)&reattachGuiChild<0xc0, 8>;
    lrcVt_009e7ac0[5] = (void*)&updateVisual;
    lrcVt_009e7ac0[6] = (void*)&drawChildren;
    lrcVt_009e7ac0[7] = (void*)&findVisual;
    lrcVt_009e7ac0[8] = (void*)&requireVisual;
    lrcVt_009e7ac0[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009e7ac0[10] = (void*)&guiProperties<0xd4, lrcVt_009e7ce0, 0x1c>;
    lrcVt_009e7ac0[11] = (void*)&matchesDialogClass;
    lrcVt_009e7ac0[12] = (void*)&copyGuiClass<raceDialogs, 0xa58>;
    lrcVt_009e7ac0[13] = (void*)&nameOfGuiVisual;
    lrcVt_009e7ac0[14] = (void*)&pushRaceObject<raceText_GuiVisual, 0xd8>;
    lrcVt_009e7ac4[0] = (void*)&destroyVisual;
    lrcVt_009e7ac4[1] = (void*)&detachVisual;
    lrcVt_009e7ac4[2] = (void*)&attachVisual;
    lrcVt_009e7ac4[3] = (void*)&reattachGuiChild<0xc0, 8>;
    lrcVt_009e7ac4[4] = (void*)&updateVisual;
    lrcVt_009e7ac4[5] = (void*)&drawChildren;
    lrcVt_009e7ac4[6] = (void*)&findVisual;
    lrcVt_009e7ac4[7] = (void*)&requireVisual;
    lrcVt_009e7ac4[8] = (void*)&lrcTarget_004010c4;
    lrcVt_009e7ac4[9] = (void*)&guiProperties<0xd4, lrcVt_009e7ce0, 0x1c>;
    lrcVt_009e7ac4[10] = (void*)&matchesDialogClass;
    lrcVt_009e7ac4[11] = (void*)&copyGuiClass<raceDialogs, 0xa58>;
    lrcVt_009e7ac4[12] = (void*)&nameOfGuiVisual;
    lrcVt_009e7ac4[13] = (void*)&pushRaceObject<raceText_GuiVisual, 0xd8>;
    lrcVt_009e7b00[0] = (void*)&widget_control::deleteNode;
    lrcVt_009e7b00[1] = (void*)&widget_hub::dispatch;
    lrcVt_009e7b00[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7b00[3] = (void*)&widget_control::isClass<0xa4c>;
    lrcVt_009e7b00[4] = (void*)&copyGuiClass<raceDialogs, 0xa4c>;
    lrcVt_009e7b00[5] = (void*)&nameOfGuiNode;
    lrcVt_009e7b00[6] = (void*)&pushRaceObject<raceText_GuiNode, 0x1a0>;
    lrcVt_009e7b00[7] = (void*)&widget_control::fallback;
    lrcVt_009e7b00[8] = (void*)&lrcTarget_00453994;
    lrcVt_009e7b00[9] = (void*)&removeWidgetParent;
    lrcVt_009e7b00[10] = (void*)&attachWidget;
    lrcVt_009e7b00[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_009e7b00[12] = (void*)&propagateWidgetValue;
    lrcVt_009e7b00[13] = (void*)&findWidgetVisual;
    lrcVt_009e7b00[14] = (void*)&requireWidgetVisual;
    lrcVt_009e7b00[15] = (void*)&highlightWidget;
    lrcVt_009e7b00[16] = (void*)&grayWidget;
    lrcVt_009e7b00[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_009e7b00[18] = (void*)&findWidget;
    lrcVt_009e7b00[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_009e7b00[20] = (void*)&requireWidget;
    lrcVt_009e7b00[21] = (void*)&guiProperties<0x19c, lrcVt_009e7c60, 0x1c>;
    lrcVt_009e7b00[22] = (void*)&widget_control::resize;
    lrcVt_009e7b00[23] = (void*)&removeWidgetChild;
    lrcVt_009e7ba0[0] = (void*)&film::destroyProperties;
    lrcVt_009e7ba0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7ba0[2] = (void*)&traceReference<true>;
    lrcVt_009e7ba0[3] = (void*)&traceReference<false>;
    lrcVt_009e7ba0[4] = (void*)&isRaceObject;
    lrcVt_009e7ba0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7ba0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[7] = (void*)&readResourceHandle;
    lrcVt_009e7ba0[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7ba0[9] = (void*)&propertyCountSeven;
    lrcVt_009e7ba0[10] = (void*)&guiFieldType<measureFields>;
    lrcVt_009e7ba0[11] = (void*)&guiFieldName<measureFields>;
    lrcVt_009e7ba0[12] = (void*)&findRaceProperty;
    lrcVt_009e7ba0[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[15] = (void*)&measureValue;
    lrcVt_009e7ba0[16] = (void*)&emptyVector;
    lrcVt_009e7ba0[17] = (void*)&defaultGuiColor;
    lrcVt_009e7ba0[18] = (void*)&nameOfempty;
    lrcVt_009e7ba0[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ba0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ba0[22] = (void*)&setMeasureValue;
    lrcVt_009e7ba0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ba0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ba0[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ba0[26] = (void*)&loadRaceProperties;
    lrcVt_009e7ba0[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7ba0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7ba0[29] = (void*)&readRaceProperty;
    lrcVt_009e7ba0[30] = (void*)&writeRaceProperty;
    lrcVt_009e7ba0[31] = (void*)&pushRacePropertyObject;
    lrcVt_009e7ba0[32] = (void*)&widget_hub::destroy;
    lrcVt_009e7ba0[33] = (void*)&widget_hub::dispatch;
    lrcVt_009e7ba0[34] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[35] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_009e7ba0[36] = (void*)&lrcTarget_005c9dfc;
    lrcVt_009e7ba0[37] = (void*)&nameOfEventHandlerHub;
    lrcVt_009e7ba0[38] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_009e7ba0[39] = (void*)&routeToParent;
    lrcVt_009e7ba0[40] = (void*)&widget_hub::destroy;
    lrcVt_009e7ba0[41] = (void*)&widget_hub::dispatch;
    lrcVt_009e7ba0[42] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[43] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_009e7ba0[44] = (void*)&lrcTarget_005c9dfc;
    lrcVt_009e7ba0[45] = (void*)&nameOfEventHandlerHub;
    lrcVt_009e7ba0[46] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_009e7ba0[47] = (void*)&routeToChildren;
    lrcVt_009e7ba0[48] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7ba0[49] = (void*)&lrcTarget_00453994;
    lrcVt_009e7ba0[50] = (void*)&traceReference<true>;
    lrcVt_009e7ba0[51] = (void*)&traceReference<false>;
    lrcVt_009e7ba0[52] = (void*)&isRaceObject;
    lrcVt_009e7ba0[53] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7ba0[54] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[55] = (void*)&readResourceHandle;
    lrcVt_009e7ba0[56] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7ba0[57] = (void*)&lrcTarget_008076ec;
    lrcVt_009e7ba0[58] = (void*)&guiFieldType<widgetFields>;
    lrcVt_009e7ba0[59] = (void*)&guiFieldName<widgetFields>;
    lrcVt_009e7ba0[60] = (void*)&findRaceProperty;
    lrcVt_009e7ba0[61] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009e7ba0[62] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ba0[63] = (void*)&emptyTrackTime;
    lrcVt_009e7c20[0] = (void*)&widget_hub::destroy;
    lrcVt_009e7c20[1] = (void*)&widget_hub::dispatch;
    lrcVt_009e7c20[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[3] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_009e7c20[4] = (void*)&lrcTarget_005c9dfc;
    lrcVt_009e7c20[5] = (void*)&nameOfEventHandlerHub;
    lrcVt_009e7c20[6] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_009e7c20[7] = (void*)&routeToParent;
    lrcVt_009e7c20[8] = (void*)&widget_hub::destroy;
    lrcVt_009e7c20[9] = (void*)&widget_hub::dispatch;
    lrcVt_009e7c20[10] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[11] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_009e7c20[12] = (void*)&lrcTarget_005c9dfc;
    lrcVt_009e7c20[13] = (void*)&nameOfEventHandlerHub;
    lrcVt_009e7c20[14] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_009e7c20[15] = (void*)&routeToChildren;
    lrcVt_009e7c20[16] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c20[17] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c20[18] = (void*)&traceReference<true>;
    lrcVt_009e7c20[19] = (void*)&traceReference<false>;
    lrcVt_009e7c20[20] = (void*)&isRaceObject;
    lrcVt_009e7c20[21] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c20[22] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[23] = (void*)&readResourceHandle;
    lrcVt_009e7c20[24] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c20[25] = (void*)&lrcTarget_008076ec;
    lrcVt_009e7c20[26] = (void*)&guiFieldType<widgetFields>;
    lrcVt_009e7c20[27] = (void*)&guiFieldName<widgetFields>;
    lrcVt_009e7c20[28] = (void*)&findRaceProperty;
    lrcVt_009e7c20[29] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009e7c20[30] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[31] = (void*)&emptyTrackTime;
    lrcVt_009e7c20[32] = (void*)&emptyVector;
    lrcVt_009e7c20[33] = (void*)&defaultGuiColor;
    lrcVt_009e7c20[34] = (void*)&guiObjectName<0x190>;
    lrcVt_009e7c20[35] = (void*)&widgetPropertyView;
    lrcVt_009e7c20[36] = (void*)&setGuiFlag<0xf8, 7>;
    lrcVt_009e7c20[37] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c20[38] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c20[39] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c20[40] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c20[41] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009e7c20[42] = (void*)&loadRaceProperties;
    lrcVt_009e7c20[43] = (void*)&widget_control::loadChild;
    lrcVt_009e7c20[44] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7c20[45] = (void*)&readRaceProperty;
    lrcVt_009e7c20[46] = (void*)&writeRaceProperty;
    lrcVt_009e7c20[47] = (void*)&pushGuiProperty<0x10, 6>;
    lrcVt_009e7c20[48] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c20[49] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c20[50] = (void*)&traceReference<true>;
    lrcVt_009e7c20[51] = (void*)&traceReference<false>;
    lrcVt_009e7c20[52] = (void*)&isRaceObject;
    lrcVt_009e7c20[53] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c20[54] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[55] = (void*)&readResourceHandle;
    lrcVt_009e7c20[56] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c20[57] = (void*)&keyPropertyCount;
    lrcVt_009e7c20[58] = (void*)&guiFieldType<nodeFields>;
    lrcVt_009e7c20[59] = (void*)&guiFieldName<nodeFields>;
    lrcVt_009e7c20[60] = (void*)&findRaceProperty;
    lrcVt_009e7c20[61] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_009e7c20[62] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c20[63] = (void*)&emptyTrackTime;
    lrcVt_009e7c40[0] = (void*)&widget_hub::destroy;
    lrcVt_009e7c40[1] = (void*)&widget_hub::dispatch;
    lrcVt_009e7c40[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c40[3] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_009e7c40[4] = (void*)&lrcTarget_005c9dfc;
    lrcVt_009e7c40[5] = (void*)&nameOfEventHandlerHub;
    lrcVt_009e7c40[6] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_009e7c40[7] = (void*)&routeToChildren;
    lrcVt_009e7c40[8] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c40[9] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c40[10] = (void*)&traceReference<true>;
    lrcVt_009e7c40[11] = (void*)&traceReference<false>;
    lrcVt_009e7c40[12] = (void*)&isRaceObject;
    lrcVt_009e7c40[13] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c40[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c40[15] = (void*)&readResourceHandle;
    lrcVt_009e7c40[16] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c40[17] = (void*)&lrcTarget_008076ec;
    lrcVt_009e7c40[18] = (void*)&guiFieldType<widgetFields>;
    lrcVt_009e7c40[19] = (void*)&guiFieldName<widgetFields>;
    lrcVt_009e7c40[20] = (void*)&findRaceProperty;
    lrcVt_009e7c40[21] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009e7c40[22] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c40[23] = (void*)&emptyTrackTime;
    lrcVt_009e7c40[24] = (void*)&emptyVector;
    lrcVt_009e7c40[25] = (void*)&defaultGuiColor;
    lrcVt_009e7c40[26] = (void*)&guiObjectName<0x190>;
    lrcVt_009e7c40[27] = (void*)&widgetPropertyView;
    lrcVt_009e7c40[28] = (void*)&setGuiFlag<0xf8, 7>;
    lrcVt_009e7c40[29] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[30] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[31] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[32] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[33] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009e7c40[34] = (void*)&loadRaceProperties;
    lrcVt_009e7c40[35] = (void*)&widget_control::loadChild;
    lrcVt_009e7c40[36] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7c40[37] = (void*)&readRaceProperty;
    lrcVt_009e7c40[38] = (void*)&writeRaceProperty;
    lrcVt_009e7c40[39] = (void*)&pushGuiProperty<0x10, 6>;
    lrcVt_009e7c40[40] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c40[41] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c40[42] = (void*)&traceReference<true>;
    lrcVt_009e7c40[43] = (void*)&traceReference<false>;
    lrcVt_009e7c40[44] = (void*)&isRaceObject;
    lrcVt_009e7c40[45] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c40[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c40[47] = (void*)&readResourceHandle;
    lrcVt_009e7c40[48] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c40[49] = (void*)&keyPropertyCount;
    lrcVt_009e7c40[50] = (void*)&guiFieldType<nodeFields>;
    lrcVt_009e7c40[51] = (void*)&guiFieldName<nodeFields>;
    lrcVt_009e7c40[52] = (void*)&findRaceProperty;
    lrcVt_009e7c40[53] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_009e7c40[54] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c40[55] = (void*)&emptyTrackTime;
    lrcVt_009e7c40[56] = (void*)&emptyVector;
    lrcVt_009e7c40[57] = (void*)&defaultGuiColor;
    lrcVt_009e7c40[58] = (void*)&guiObjectName<0xbc>;
    lrcVt_009e7c40[59] = (void*)&nodePropertyView;
    lrcVt_009e7c40[60] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_009e7c40[61] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[62] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c40[63] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[0] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c60[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c60[2] = (void*)&traceReference<true>;
    lrcVt_009e7c60[3] = (void*)&traceReference<false>;
    lrcVt_009e7c60[4] = (void*)&isRaceObject;
    lrcVt_009e7c60[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c60[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c60[7] = (void*)&readResourceHandle;
    lrcVt_009e7c60[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c60[9] = (void*)&lrcTarget_008076ec;
    lrcVt_009e7c60[10] = (void*)&guiFieldType<widgetFields>;
    lrcVt_009e7c60[11] = (void*)&guiFieldName<widgetFields>;
    lrcVt_009e7c60[12] = (void*)&findRaceProperty;
    lrcVt_009e7c60[13] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009e7c60[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c60[15] = (void*)&emptyTrackTime;
    lrcVt_009e7c60[16] = (void*)&emptyVector;
    lrcVt_009e7c60[17] = (void*)&defaultGuiColor;
    lrcVt_009e7c60[18] = (void*)&guiObjectName<0x190>;
    lrcVt_009e7c60[19] = (void*)&widgetPropertyView;
    lrcVt_009e7c60[20] = (void*)&setGuiFlag<0xf8, 7>;
    lrcVt_009e7c60[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[25] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009e7c60[26] = (void*)&loadRaceProperties;
    lrcVt_009e7c60[27] = (void*)&widget_control::loadChild;
    lrcVt_009e7c60[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7c60[29] = (void*)&readRaceProperty;
    lrcVt_009e7c60[30] = (void*)&writeRaceProperty;
    lrcVt_009e7c60[31] = (void*)&pushGuiProperty<0x10, 6>;
    lrcVt_009e7c60[32] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7c60[33] = (void*)&lrcTarget_00453994;
    lrcVt_009e7c60[34] = (void*)&traceReference<true>;
    lrcVt_009e7c60[35] = (void*)&traceReference<false>;
    lrcVt_009e7c60[36] = (void*)&isRaceObject;
    lrcVt_009e7c60[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7c60[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c60[39] = (void*)&readResourceHandle;
    lrcVt_009e7c60[40] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7c60[41] = (void*)&keyPropertyCount;
    lrcVt_009e7c60[42] = (void*)&guiFieldType<nodeFields>;
    lrcVt_009e7c60[43] = (void*)&guiFieldName<nodeFields>;
    lrcVt_009e7c60[44] = (void*)&findRaceProperty;
    lrcVt_009e7c60[45] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_009e7c60[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7c60[47] = (void*)&emptyTrackTime;
    lrcVt_009e7c60[48] = (void*)&emptyVector;
    lrcVt_009e7c60[49] = (void*)&defaultGuiColor;
    lrcVt_009e7c60[50] = (void*)&guiObjectName<0xbc>;
    lrcVt_009e7c60[51] = (void*)&nodePropertyView;
    lrcVt_009e7c60[52] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_009e7c60[53] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[54] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[55] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[56] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7c60[57] = (void*)&setNodeName;
    lrcVt_009e7c60[58] = (void*)&loadRaceProperties;
    lrcVt_009e7c60[59] = (void*)&loadRacePropertyChild;
    lrcVt_009e7c60[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7c60[61] = (void*)&readRaceProperty;
    lrcVt_009e7c60[62] = (void*)&writeRaceProperty;
    lrcVt_009e7c60[63] = (void*)&pushGuiProperty<0x10, 13>;
    lrcVt_009e7ce0[0] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009e7ce0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7ce0[2] = (void*)&traceReference<true>;
    lrcVt_009e7ce0[3] = (void*)&traceReference<false>;
    lrcVt_009e7ce0[4] = (void*)&isRaceObject;
    lrcVt_009e7ce0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7ce0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ce0[7] = (void*)&readResourceHandle;
    lrcVt_009e7ce0[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7ce0[9] = (void*)&keyPropertyCount;
    lrcVt_009e7ce0[10] = (void*)&guiFieldType<nodeFields>;
    lrcVt_009e7ce0[11] = (void*)&guiFieldName<nodeFields>;
    lrcVt_009e7ce0[12] = (void*)&findRaceProperty;
    lrcVt_009e7ce0[13] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_009e7ce0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ce0[15] = (void*)&emptyTrackTime;
    lrcVt_009e7ce0[16] = (void*)&emptyVector;
    lrcVt_009e7ce0[17] = (void*)&defaultGuiColor;
    lrcVt_009e7ce0[18] = (void*)&guiObjectName<0xbc>;
    lrcVt_009e7ce0[19] = (void*)&nodePropertyView;
    lrcVt_009e7ce0[20] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_009e7ce0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[25] = (void*)&setNodeName;
    lrcVt_009e7ce0[26] = (void*)&loadRaceProperties;
    lrcVt_009e7ce0[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7ce0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7ce0[29] = (void*)&readRaceProperty;
    lrcVt_009e7ce0[30] = (void*)&writeRaceProperty;
    lrcVt_009e7ce0[31] = (void*)&pushGuiProperty<0x10, 13>;
    lrcVt_009e7ce0[32] = (void*)&destroyGuiView<0x20, 0x1c, 0x18, 0x14>;
    lrcVt_009e7ce0[33] = (void*)&lrcTarget_00453994;
    lrcVt_009e7ce0[34] = (void*)&traceReference<true>;
    lrcVt_009e7ce0[35] = (void*)&traceReference<false>;
    lrcVt_009e7ce0[36] = (void*)&isRaceObject;
    lrcVt_009e7ce0[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7ce0[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ce0[39] = (void*)&readResourceHandle;
    lrcVt_009e7ce0[40] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7ce0[41] = (void*)&propertyCountTen;
    lrcVt_009e7ce0[42] = (void*)&guiFieldType<rectFields>;
    lrcVt_009e7ce0[43] = (void*)&guiFieldName<rectFields>;
    lrcVt_009e7ce0[44] = (void*)&findRaceProperty;
    lrcVt_009e7ce0[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ce0[46] = (void*)&rectAlignment;
    lrcVt_009e7ce0[47] = (void*)&rectValue;
    lrcVt_009e7ce0[48] = (void*)&emptyVector;
    lrcVt_009e7ce0[49] = (void*)&defaultGuiColor;
    lrcVt_009e7ce0[50] = (void*)&nameOfempty;
    lrcVt_009e7ce0[51] = (void*)&rectMeasurement;
    lrcVt_009e7ce0[52] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[53] = (void*)&setRectAlignment;
    lrcVt_009e7ce0[54] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[55] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[56] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[57] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ce0[58] = (void*)&loadRaceProperties;
    lrcVt_009e7ce0[59] = (void*)&loadRacePropertyChild;
    lrcVt_009e7ce0[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7ce0[61] = (void*)&readRaceProperty;
    lrcVt_009e7ce0[62] = (void*)&writeRaceProperty;
    lrcVt_009e7ce0[63] = (void*)&pushRacePropertyObject;
    lrcVt_009e7d60[0] = (void*)&destroyGuiView<0x20, 0x1c, 0x18, 0x14>;
    lrcVt_009e7d60[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7d60[2] = (void*)&traceReference<true>;
    lrcVt_009e7d60[3] = (void*)&traceReference<false>;
    lrcVt_009e7d60[4] = (void*)&isRaceObject;
    lrcVt_009e7d60[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7d60[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[7] = (void*)&readResourceHandle;
    lrcVt_009e7d60[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009e7d60[9] = (void*)&propertyCountTen;
    lrcVt_009e7d60[10] = (void*)&guiFieldType<rectFields>;
    lrcVt_009e7d60[11] = (void*)&guiFieldName<rectFields>;
    lrcVt_009e7d60[12] = (void*)&findRaceProperty;
    lrcVt_009e7d60[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[14] = (void*)&rectAlignment;
    lrcVt_009e7d60[15] = (void*)&rectValue;
    lrcVt_009e7d60[16] = (void*)&emptyVector;
    lrcVt_009e7d60[17] = (void*)&defaultGuiColor;
    lrcVt_009e7d60[18] = (void*)&nameOfempty;
    lrcVt_009e7d60[19] = (void*)&rectMeasurement;
    lrcVt_009e7d60[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[21] = (void*)&setRectAlignment;
    lrcVt_009e7d60[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[26] = (void*)&loadRaceProperties;
    lrcVt_009e7d60[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7d60[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7d60[29] = (void*)&readRaceProperty;
    lrcVt_009e7d60[30] = (void*)&writeRaceProperty;
    lrcVt_009e7d60[31] = (void*)&pushRacePropertyObject;
    lrcVt_009e7d60[32] = (void*)&film::destroyProperties;
    lrcVt_009e7d60[33] = (void*)&lrcTarget_00453994;
    lrcVt_009e7d60[34] = (void*)&traceReference<true>;
    lrcVt_009e7d60[35] = (void*)&traceReference<false>;
    lrcVt_009e7d60[36] = (void*)&isRaceObject;
    lrcVt_009e7d60[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7d60[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[39] = (void*)&readResourceHandle;
    lrcVt_009e7d60[40] = (void*)&lrcTarget_00525288;
    lrcVt_009e7d60[41] = (void*)&pointChannelCount;
    lrcVt_009e7d60[42] = (void*)&pointPropertyType;
    lrcVt_009e7d60[43] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[44] = (void*)&findRaceArrayIndex;
    lrcVt_009e7d60[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7d60[47] = (void*)&emptyTrackTime;
    lrcVt_009e7d60[48] = (void*)&emptyVector;
    lrcVt_009e7d60[49] = (void*)&defaultGuiColor;
    lrcVt_009e7d60[50] = (void*)&nameOfempty;
    lrcVt_009e7d60[51] = (void*)&guiChildAt<0x54>;
    lrcVt_009e7d60[52] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[53] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[54] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[55] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[56] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[57] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7d60[58] = (void*)&loadRaceProperties;
    lrcVt_009e7d60[59] = (void*)&loadRacePropertyChild;
    lrcVt_009e7d60[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7d60[61] = (void*)&readRaceArray;
    lrcVt_009e7d60[62] = (void*)&writeRaceArray;
    lrcVt_009e7d60[63] = (void*)&pushRacePropertyObject;
    lrcVt_009e7de0[0] = (void*)&film::destroyProperties;
    lrcVt_009e7de0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7de0[2] = (void*)&traceReference<true>;
    lrcVt_009e7de0[3] = (void*)&traceReference<false>;
    lrcVt_009e7de0[4] = (void*)&isRaceObject;
    lrcVt_009e7de0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7de0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[7] = (void*)&readResourceHandle;
    lrcVt_009e7de0[8] = (void*)&lrcTarget_00525288;
    lrcVt_009e7de0[9] = (void*)&pointChannelCount;
    lrcVt_009e7de0[10] = (void*)&pointPropertyType;
    lrcVt_009e7de0[11] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[12] = (void*)&findRaceArrayIndex;
    lrcVt_009e7de0[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[15] = (void*)&emptyTrackTime;
    lrcVt_009e7de0[16] = (void*)&emptyVector;
    lrcVt_009e7de0[17] = (void*)&defaultGuiColor;
    lrcVt_009e7de0[18] = (void*)&nameOfempty;
    lrcVt_009e7de0[19] = (void*)&guiChildAt<0x54>;
    lrcVt_009e7de0[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[26] = (void*)&loadRaceProperties;
    lrcVt_009e7de0[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7de0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7de0[29] = (void*)&readRaceArray;
    lrcVt_009e7de0[30] = (void*)&writeRaceArray;
    lrcVt_009e7de0[31] = (void*)&pushRacePropertyObject;
    lrcVt_009e7de0[32] = (void*)&film::destroyProperties;
    lrcVt_009e7de0[33] = (void*)&lrcTarget_00453994;
    lrcVt_009e7de0[34] = (void*)&traceReference<true>;
    lrcVt_009e7de0[35] = (void*)&traceReference<false>;
    lrcVt_009e7de0[36] = (void*)&isRaceObject;
    lrcVt_009e7de0[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7de0[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[39] = (void*)&readResourceHandle;
    lrcVt_009e7de0[40] = (void*)&lrcTarget_00525288;
    lrcVt_009e7de0[41] = (void*)&pointChannelCount;
    lrcVt_009e7de0[42] = (void*)&pointPropertyType;
    lrcVt_009e7de0[43] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[44] = (void*)&findRaceArrayIndex;
    lrcVt_009e7de0[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7de0[47] = (void*)&emptyTrackTime;
    lrcVt_009e7de0[48] = (void*)&emptyVector;
    lrcVt_009e7de0[49] = (void*)&defaultGuiColor;
    lrcVt_009e7de0[50] = (void*)&nameOfempty;
    lrcVt_009e7de0[51] = (void*)&guiChildAt<0x24>;
    lrcVt_009e7de0[52] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[53] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[54] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[55] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[56] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[57] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7de0[58] = (void*)&loadRaceProperties;
    lrcVt_009e7de0[59] = (void*)&loadRacePropertyChild;
    lrcVt_009e7de0[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7de0[61] = (void*)&readRaceArray;
    lrcVt_009e7de0[62] = (void*)&writeRaceArray;
    lrcVt_009e7de0[63] = (void*)&pushRacePropertyObject;
    lrcVt_009e7e60[0] = (void*)&film::destroyProperties;
    lrcVt_009e7e60[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7e60[2] = (void*)&traceReference<true>;
    lrcVt_009e7e60[3] = (void*)&traceReference<false>;
    lrcVt_009e7e60[4] = (void*)&isRaceObject;
    lrcVt_009e7e60[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7e60[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[7] = (void*)&readResourceHandle;
    lrcVt_009e7e60[8] = (void*)&lrcTarget_00525288;
    lrcVt_009e7e60[9] = (void*)&pointChannelCount;
    lrcVt_009e7e60[10] = (void*)&pointPropertyType;
    lrcVt_009e7e60[11] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[12] = (void*)&findRaceArrayIndex;
    lrcVt_009e7e60[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[15] = (void*)&emptyTrackTime;
    lrcVt_009e7e60[16] = (void*)&emptyVector;
    lrcVt_009e7e60[17] = (void*)&defaultGuiColor;
    lrcVt_009e7e60[18] = (void*)&nameOfempty;
    lrcVt_009e7e60[19] = (void*)&guiChildAt<0x24>;
    lrcVt_009e7e60[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[26] = (void*)&loadRaceProperties;
    lrcVt_009e7e60[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7e60[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7e60[29] = (void*)&readRaceArray;
    lrcVt_009e7e60[30] = (void*)&writeRaceArray;
    lrcVt_009e7e60[31] = (void*)&pushRacePropertyObject;
    lrcVt_009e7e60[32] = (void*)&film::destroyProperties;
    lrcVt_009e7e60[33] = (void*)&lrcTarget_00453994;
    lrcVt_009e7e60[34] = (void*)&traceReference<true>;
    lrcVt_009e7e60[35] = (void*)&traceReference<false>;
    lrcVt_009e7e60[36] = (void*)&isRaceObject;
    lrcVt_009e7e60[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7e60[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[39] = (void*)&readResourceHandle;
    lrcVt_009e7e60[40] = (void*)&lrcTarget_00525288;
    lrcVt_009e7e60[41] = (void*)&pointChannelCount;
    lrcVt_009e7e60[42] = (void*)&pointPropertyType;
    lrcVt_009e7e60[43] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[44] = (void*)&findRaceArrayIndex;
    lrcVt_009e7e60[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7e60[47] = (void*)&emptyTrackTime;
    lrcVt_009e7e60[48] = (void*)&emptyVector;
    lrcVt_009e7e60[49] = (void*)&defaultGuiColor;
    lrcVt_009e7e60[50] = (void*)&nameOfempty;
    lrcVt_009e7e60[51] = (void*)&guiChildAt<0x24>;
    lrcVt_009e7e60[52] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[53] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[54] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[55] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[56] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[57] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7e60[58] = (void*)&loadRaceProperties;
    lrcVt_009e7e60[59] = (void*)&loadRacePropertyChild;
    lrcVt_009e7e60[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7e60[61] = (void*)&readRaceArray;
    lrcVt_009e7e60[62] = (void*)&writeRaceArray;
    lrcVt_009e7e60[63] = (void*)&pushRacePropertyObject;
    lrcVt_009e7ee0[0] = (void*)&film::destroyProperties;
    lrcVt_009e7ee0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009e7ee0[2] = (void*)&traceReference<true>;
    lrcVt_009e7ee0[3] = (void*)&traceReference<false>;
    lrcVt_009e7ee0[4] = (void*)&isRaceObject;
    lrcVt_009e7ee0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009e7ee0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ee0[7] = (void*)&readResourceHandle;
    lrcVt_009e7ee0[8] = (void*)&lrcTarget_00525288;
    lrcVt_009e7ee0[9] = (void*)&pointChannelCount;
    lrcVt_009e7ee0[10] = (void*)&pointPropertyType;
    lrcVt_009e7ee0[11] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ee0[12] = (void*)&findRaceArrayIndex;
    lrcVt_009e7ee0[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ee0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009e7ee0[15] = (void*)&emptyTrackTime;
    lrcVt_009e7ee0[16] = (void*)&emptyVector;
    lrcVt_009e7ee0[17] = (void*)&defaultGuiColor;
    lrcVt_009e7ee0[18] = (void*)&nameOfempty;
    lrcVt_009e7ee0[19] = (void*)&guiChildAt<0x24>;
    lrcVt_009e7ee0[20] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[25] = (void*)&lrcTarget_0049627c;
    lrcVt_009e7ee0[26] = (void*)&loadRaceProperties;
    lrcVt_009e7ee0[27] = (void*)&loadRacePropertyChild;
    lrcVt_009e7ee0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009e7ee0[29] = (void*)&readRaceArray;
    lrcVt_009e7ee0[30] = (void*)&writeRaceArray;
    lrcVt_009e7ee0[31] = (void*)&pushRacePropertyObject;
    lrcVt_009eb590[0] = (void*)&widget_route::destroyEvent;
    lrcVt_009eb590[1] = (void*)&pushRaceObject<raceText_GuiVisualListEvent, 0x20>;
    lrcVt_009eb590[2] = (void*)&widget_list::readEvent;
    lrcVt_009eb590[3] = (void*)&widget_list::writeEvent;
    lrcVt_009eb590[4] = (void*)&widget_list::cloneEvent;
    lrcVt_009eb5c0[0] = (void*)&widget_rows::destroyList;
    lrcVt_009eb5c0[1] = (void*)&widget_hub::dispatch;
    lrcVt_009eb5c0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009eb5c0[3] = (void*)&widget_control::isClass<0xae8>;
    lrcVt_009eb5c0[4] = (void*)&copyGuiClass<raceDialogs, 0xae8>;
    lrcVt_009eb5c0[5] = (void*)&nameOfGuiVisualList;
    lrcVt_009eb5c0[6] = (void*)&pushRaceObject<raceText_GuiVisualList, 0x1b0>;
    lrcVt_009eb5c0[7] = (void*)&widget_control::fallback;
    lrcVt_009eb5c0[8] = (void*)&widget_hub::registerList;
    lrcVt_009eb5c0[9] = (void*)&removeWidgetParent;
    lrcVt_009eb5c0[10] = (void*)&attachWidget;
    lrcVt_009eb5c0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_009eb5c0[12] = (void*)&propagateWidgetValue;
    lrcVt_009eb5c0[13] = (void*)&widget_list::find;
    lrcVt_009eb5c0[14] = (void*)&requireWidgetVisual;
    lrcVt_009eb5c0[15] = (void*)&highlightWidget;
    lrcVt_009eb5c0[16] = (void*)&grayWidget;
    lrcVt_009eb5c0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_009eb5c0[18] = (void*)&findWidget;
    lrcVt_009eb5c0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_009eb5c0[20] = (void*)&requireWidget;
    lrcVt_009eb5c0[21] = (void*)&guiProperties<0x19c, lrcVt_009eb720, 0x34>;
    lrcVt_009eb5c0[22] = (void*)&widget_control::resize;
    lrcVt_009eb5c0[23] = (void*)&removeWidgetChild;
    lrcVt_009eb5c0[24] = (void*)&widget_list::scrollBy<false>;
    lrcVt_009eb5c0[25] = (void*)&widget_list::scrollBy<true>;
    lrcVt_009eb5c0[26] = (void*)&widget_list::setScroll;
    lrcVt_009eb5c0[27] = (void*)&widget_list::scrollTo<false>;
    lrcVt_009eb5c0[28] = (void*)&widget_list::scrollTo<true>;
    lrcVt_009eb5c0[29] = (void*)&widget_list::clearItems;
    lrcVt_009eb5c0[30] = (void*)&widget_list::insert;
    lrcVt_009eb5c0[31] = (void*)&widget_list::removeItem;
    lrcVt_009eb5c0[32] = (void*)&widget_list::erase;
    lrcVt_009eb5c0[33] = (void*)&copyGuiStyle<0x228>;
    lrcVt_009eb5c0[34] = (void*)&copyGuiStyle<0x278>;
    lrcVt_009eb5c0[35] = (void*)&copyGuiStyle<0x250>;
    lrcVt_009eb5c0[36] = (void*)&widget_list::selectOne;
    lrcVt_009eb5c0[37] = (void*)&widget_list::selectItem;
    lrcVt_009eb5c0[38] = (void*)&widget_list::selectIndex;
    lrcVt_009eb5c0[39] = (void*)&widget_list::selectRange;
    lrcVt_009eb5c0[40] = (void*)&widget_list::unselectItem;
    lrcVt_009eb5c0[41] = (void*)&widget_list::unselectIndex;
    lrcVt_009eb5c0[42] = (void*)&widget_list::unselectAll;
    lrcVt_009eb5c0[43] = (void*)&widget_list::containsSelection;
    lrcVt_009eb5c0[44] = (void*)&widget_list::selected;
    lrcVt_009eb5c0[45] = (void*)&widget_list::indexOf;
    lrcVt_009eb5c0[46] = (void*)&widget_list::itemAt;
    lrcVt_009eb5c0[47] = (void*)&widget_list::setMultiple;
    lrcVt_009eb5c0[48] = (void*)&setSelectionFlag;
    lrcVt_009eb5c0[49] = (void*)&widget_list::layout;
    lrcVt_009eb5c0[50] = (void*)&widget_list::scrollItem;
    lrcVt_009eb720[0] = (void*)&destroyGuiView<0x30, 0x2c, 0x28, 0x24, 0x20, 0x18, 0x14>;
    lrcVt_009eb720[1] = (void*)&lrcTarget_00453994;
    lrcVt_009eb720[2] = (void*)&traceReference<true>;
    lrcVt_009eb720[3] = (void*)&traceReference<false>;
    lrcVt_009eb720[4] = (void*)&isRaceObject;
    lrcVt_009eb720[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009eb720[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009eb720[7] = (void*)&readGuiState;
    lrcVt_009eb720[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009eb720[9] = (void*)&propertyCountTwentySeven;
    lrcVt_009eb720[10] = (void*)&guiFieldType<widgetFields, listFields>;
    lrcVt_009eb720[11] = (void*)&guiFieldName<widgetFields, listFields>;
    lrcVt_009eb720[12] = (void*)&findRaceProperty;
    lrcVt_009eb720[13] = (void*)&listFlag;
    lrcVt_009eb720[14] = (void*)&listSelectedItem;
    lrcVt_009eb720[15] = (void*)&listNumber;
    lrcVt_009eb720[16] = (void*)&emptyVector;
    lrcVt_009eb720[17] = (void*)&defaultGuiColor;
    lrcVt_009eb720[18] = (void*)&guiObjectName<0x190>;
    lrcVt_009eb720[19] = (void*)&listPropertyView;
    lrcVt_009eb720[20] = (void*)&setListFlag;
    lrcVt_009eb720[21] = (void*)&setListSelectedItem;
    lrcVt_009eb720[22] = (void*)&setListNumber;
    lrcVt_009eb720[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009eb720[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009eb720[25] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009eb720[26] = (void*)&loadRaceProperties;
    lrcVt_009eb720[27] = (void*)&widget_control::loadChild;
    lrcVt_009eb720[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009eb720[29] = (void*)&readRaceProperty;
    lrcVt_009eb720[30] = (void*)&writeRaceProperty;
    lrcVt_009eb720[31] = (void*)&pushGuiProperty<0x1c, 6>;
    lrcVt_009ec4a0[0] = (void*)&widget_control::deleteButton;
    lrcVt_009ec4a0[1] = (void*)&widget_hub::dispatch;
    lrcVt_009ec4a0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ec4a0[3] = (void*)&widget_control::isClass<0xa50>;
    lrcVt_009ec4a0[4] = (void*)&copyGuiClass<raceDialogs, 0xa50>;
    lrcVt_009ec4a0[5] = (void*)&nameOfGuiButton;
    lrcVt_009ec4a0[6] = (void*)&pushRaceObject<raceText_GuiButton, 0x1d0>;
    lrcVt_009ec4a0[7] = (void*)&widget_control::fallback;
    lrcVt_009ec4a0[8] = (void*)&widget_hub::registerButton;
    lrcVt_009ec4a0[9] = (void*)&removeWidgetParent;
    lrcVt_009ec4a0[10] = (void*)&attachWidget;
    lrcVt_009ec4a0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_009ec4a0[12] = (void*)&propagateWidgetValue;
    lrcVt_009ec4a0[13] = (void*)&widget_control::findButtonVisual;
    lrcVt_009ec4a0[14] = (void*)&requireWidgetVisual;
    lrcVt_009ec4a0[15] = (void*)&highlightWidget;
    lrcVt_009ec4a0[16] = (void*)&grayWidget;
    lrcVt_009ec4a0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_009ec4a0[18] = (void*)&findWidget;
    lrcVt_009ec4a0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_009ec4a0[20] = (void*)&requireWidget;
    lrcVt_009ec4a0[21] = (void*)&guiProperties<0x19c, lrcVt_009ec560, 0x20>;
    lrcVt_009ec4a0[22] = (void*)&widget_control::resize;
    lrcVt_009ec4a0[23] = (void*)&removeWidgetChild;
    lrcVt_009ec4a0[24] = (void*)&widget_control::press;
    lrcVt_009ec560[0] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_009ec560[1] = (void*)&lrcTarget_00453994;
    lrcVt_009ec560[2] = (void*)&traceReference<true>;
    lrcVt_009ec560[3] = (void*)&traceReference<false>;
    lrcVt_009ec560[4] = (void*)&isRaceObject;
    lrcVt_009ec560[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009ec560[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ec560[7] = (void*)&readGuiState;
    lrcVt_009ec560[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009ec560[9] = (void*)&propertyCountTwelve;
    lrcVt_009ec560[10] = (void*)&guiFieldType<widgetFields, buttonFields>;
    lrcVt_009ec560[11] = (void*)&guiFieldName<widgetFields, buttonFields>;
    lrcVt_009ec560[12] = (void*)&findRaceProperty;
    lrcVt_009ec560[13] = (void*)&buttonFlag;
    lrcVt_009ec560[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ec560[15] = (void*)&emptyTrackTime;
    lrcVt_009ec560[16] = (void*)&emptyVector;
    lrcVt_009ec560[17] = (void*)&defaultGuiColor;
    lrcVt_009ec560[18] = (void*)&buttonEventName;
    lrcVt_009ec560[19] = (void*)&widgetPropertyView;
    lrcVt_009ec560[20] = (void*)&setButtonFlag;
    lrcVt_009ec560[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009ec560[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009ec560[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009ec560[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009ec560[25] = (void*)&setButtonEventName;
    lrcVt_009ec560[26] = (void*)&loadRaceProperties;
    lrcVt_009ec560[27] = (void*)&widget_control::loadChild;
    lrcVt_009ec560[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009ec560[29] = (void*)&readRaceProperty;
    lrcVt_009ec560[30] = (void*)&writeRaceProperty;
    lrcVt_009ec560[31] = (void*)&pushGuiProperty<0x1c, 6>;
    lrcVt_009ed9c0[0] = (void*)&widget_control::deleteNodeList;
    lrcVt_009ed9c0[1] = (void*)&widget_hub::dispatch;
    lrcVt_009ed9c0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ed9c0[3] = (void*)&widget_control::isClass<0xb40>;
    lrcVt_009ed9c0[4] = (void*)&copyGuiClass<raceDialogs, 0xb40>;
    lrcVt_009ed9c0[5] = (void*)&nameOfGuiNodeList;
    lrcVt_009ed9c0[6] = (void*)&pushRaceObject<raceText_GuiNodeList, 0x1ac>;
    lrcVt_009ed9c0[7] = (void*)&widget_control::listFallback;
    lrcVt_009ed9c0[8] = (void*)&widget_hub::registerControls;
    lrcVt_009ed9c0[9] = (void*)&removeWidgetParent;
    lrcVt_009ed9c0[10] = (void*)&attachWidget;
    lrcVt_009ed9c0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_009ed9c0[12] = (void*)&propagateWidgetValue;
    lrcVt_009ed9c0[13] = (void*)&findWidgetVisual;
    lrcVt_009ed9c0[14] = (void*)&requireWidgetVisual;
    lrcVt_009ed9c0[15] = (void*)&highlightWidget;
    lrcVt_009ed9c0[16] = (void*)&grayWidget;
    lrcVt_009ed9c0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_009ed9c0[18] = (void*)&findWidget;
    lrcVt_009ed9c0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_009ed9c0[20] = (void*)&requireWidget;
    lrcVt_009ed9c0[21] = (void*)&guiProperties<0x19c, lrcVt_009eda20, 0x28>;
    lrcVt_009ed9c0[22] = (void*)&widget_control::resize;
    lrcVt_009ed9c0[23] = (void*)&removeWidgetChild;
    lrcVt_009ed9c0[24] = (void*)&destroyGuiView<0x24, 0x20, 0x18, 0x14>;
    lrcVt_009ed9c0[25] = (void*)&lrcTarget_00453994;
    lrcVt_009ed9c0[26] = (void*)&traceReference<true>;
    lrcVt_009ed9c0[27] = (void*)&traceReference<false>;
    lrcVt_009ed9c0[28] = (void*)&isRaceObject;
    lrcVt_009ed9c0[29] = (void*)&nameOfPropertiesAccess;
    lrcVt_009ed9c0[30] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ed9c0[31] = (void*)&readGuiState;
    lrcVt_009ed9c0[32] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009ed9c0[33] = (void*)&propertyCountTen;
    lrcVt_009ed9c0[34] = (void*)&guiFieldType<widgetFields, gridFields>;
    lrcVt_009ed9c0[35] = (void*)&guiFieldName<widgetFields, gridFields>;
    lrcVt_009ed9c0[36] = (void*)&findRaceProperty;
    lrcVt_009ed9c0[37] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009ed9c0[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_009ed9c0[39] = (void*)&emptyTrackTime;
    lrcVt_009ed9c0[40] = (void*)&emptyVector;
    lrcVt_009ed9c0[41] = (void*)&defaultGuiColor;
    lrcVt_009ed9c0[42] = (void*)&guiObjectName<0x190>;
    lrcVt_009ed9c0[43] = (void*)&gridPropertyView;
    lrcVt_009ed9c0[44] = (void*)&setGuiFlag<0xf8, 7>;
    lrcVt_009ed9c0[45] = (void*)&lrcTarget_0049627c;
    lrcVt_009ed9c0[46] = (void*)&lrcTarget_0049627c;
    lrcVt_009ed9c0[47] = (void*)&lrcTarget_0049627c;
    lrcVt_009ed9c0[48] = (void*)&lrcTarget_0049627c;
    lrcVt_009ed9c0[49] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009ed9c0[50] = (void*)&loadRaceProperties;
    lrcVt_009ed9c0[51] = (void*)&widget_control::loadChild;
    lrcVt_009ed9c0[52] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009ed9c0[53] = (void*)&readRaceProperty;
    lrcVt_009ed9c0[54] = (void*)&writeRaceProperty;
    lrcVt_009ed9c0[55] = (void*)&pushGuiProperty<0x1c, 6>;
    lrcVt_009eda20[0] = (void*)&destroyGuiView<0x24, 0x20, 0x18, 0x14>;
    lrcVt_009eda20[1] = (void*)&lrcTarget_00453994;
    lrcVt_009eda20[2] = (void*)&traceReference<true>;
    lrcVt_009eda20[3] = (void*)&traceReference<false>;
    lrcVt_009eda20[4] = (void*)&isRaceObject;
    lrcVt_009eda20[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_009eda20[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009eda20[7] = (void*)&readGuiState;
    lrcVt_009eda20[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009eda20[9] = (void*)&propertyCountTen;
    lrcVt_009eda20[10] = (void*)&guiFieldType<widgetFields, gridFields>;
    lrcVt_009eda20[11] = (void*)&guiFieldName<widgetFields, gridFields>;
    lrcVt_009eda20[12] = (void*)&findRaceProperty;
    lrcVt_009eda20[13] = (void*)&guiFlag<0xf8, 7>;
    lrcVt_009eda20[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_009eda20[15] = (void*)&emptyTrackTime;
    lrcVt_009eda20[16] = (void*)&emptyVector;
    lrcVt_009eda20[17] = (void*)&defaultGuiColor;
    lrcVt_009eda20[18] = (void*)&guiObjectName<0x190>;
    lrcVt_009eda20[19] = (void*)&gridPropertyView;
    lrcVt_009eda20[20] = (void*)&setGuiFlag<0xf8, 7>;
    lrcVt_009eda20[21] = (void*)&lrcTarget_0049627c;
    lrcVt_009eda20[22] = (void*)&lrcTarget_0049627c;
    lrcVt_009eda20[23] = (void*)&lrcTarget_0049627c;
    lrcVt_009eda20[24] = (void*)&lrcTarget_0049627c;
    lrcVt_009eda20[25] = (void*)&setGuiObjectName<0x190>;
    lrcVt_009eda20[26] = (void*)&loadRaceProperties;
    lrcVt_009eda20[27] = (void*)&widget_control::loadChild;
    lrcVt_009eda20[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_009eda20[29] = (void*)&readRaceProperty;
    lrcVt_009eda20[30] = (void*)&writeRaceProperty;
    lrcVt_009eda20[31] = (void*)&pushGuiProperty<0x1c, 6>;
    lrcVt_009f95e8[0] = (void*)&deleteSceneNames;
    lrcVt_009f95e8[1] = (void*)&lrcTarget_00453994;
    lrcVt_009f95e8[2] = (void*)&traceReference<true>;
    lrcVt_009f95e8[3] = (void*)&traceReference<false>;
    lrcVt_009f95e8[4] = (void*)&isRaceObject;
    lrcVt_009f95e8[5] = (void*)&nameOfNameMapCI;
    lrcVt_009f95e8[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009f9620[0] = (void*)&race_models::destroy;
    lrcVt_009f9620[1] = (void*)&lrcTarget_00453994;
    lrcVt_009f9620[2] = (void*)&traceReference<true>;
    lrcVt_009f9620[3] = (void*)&traceReference<false>;
    lrcVt_009f9620[4] = (void*)&isRaceClass<raceScene, 0x24>;
    lrcVt_009f9620[5] = (void*)&nameOfDynamicRenderableSceneResource;
    lrcVt_009f9620[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009f9620[7] = (void*)&race_models::readModel<false>;
    lrcVt_009f9620[8] = (void*)&race_models::readScene;
    lrcVt_009f9620[9] = (void*)&lrcTarget_004010c4;
    lrcVt_009f9620[10] = (void*)&race_models::submitScene<false>;
    lrcVt_009f9620[11] = (void*)&race_models::submitScene<true>;
    lrcVt_009f9620[12] = (void*)&race_models::cloneNodes;
    lrcVt_009f9620[13] = (void*)&race_models::cloneScene;
    lrcVt_009f9620[14] = (void*)&race_models::traceScene;
    lrcVt_009f9620[15] = (void*)&mesh::load<lrcVt_00a21e60>;
    lrcVt_009f9620[16] = (void*)&mesh::load<lrcVt_00a21e8c>;
    lrcVt_009f9620[17] = (void*)&mesh::load<lrcVt_00a21eb8>;
    lrcVt_009fa3b0[0] = (void*)&lrcTarget_00698968;
    lrcVt_009fa3b0[1] = (void*)&lrcTarget_00453994;
    lrcVt_009fa3b0[2] = (void*)&traceReference<true>;
    lrcVt_009fa3b0[3] = (void*)&traceReference<false>;
    lrcVt_009fa3b0[4] = (void*)&isRaceObject;
    lrcVt_009fa3b0[5] = (void*)&nameOfDObject;
    lrcVt_009fa3b0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_009fdc80[0] = (void*)&destroyRaceBase<lrcVt_009c6b9c>;
    lrcVt_009fdc80[1] = (void*)&lrcTarget_007ef7e8;
    lrcVt_009fdc80[2] = (void*)&lrcTarget_00453994;
    lrcVt_009fdc80[3] = (void*)&clipMeshClass;
    lrcVt_009fdc80[4] = (void*)&matchesClipMeshClass;
    lrcVt_009fdc80[5] = (void*)&lrc::game::effect_world::interfaceName;
    lrcVt_009fdc80[6] = (void*)&acceptSceneRequest;
    lrcVt_009fdc80[7] = (void*)&acceptSceneRequest;
    lrcVt_009fdc80[8] = (void*)&lrcTarget_0049627c;
    lrcVt_009fdc80[9] = (void*)&lrc::game::effect_world::add;
    lrcVt_009fdc80[10] = (void*)&lrc::game::effect_world::remove;
    lrcVt_009fdc80[11] = (void*)&lrc::game::effect_world::byTexture;
    lrcVt_009fdc80[12] = (void*)&lrcTarget_00772858;
    lrcVt_009fdc80[13] = (void*)&moduleTime;
    lrcVt_009fdc80[14] = (void*)&moduleFrameTime;
    lrcVt_009fdc80[15] = (void*)&lrc::game::effect_world::createAttached;
    lrcVt_009fdc80[16] = (void*)&lrc::game::effect_world::createPlaced;
    lrcVt_009fdc80[17] = (void*)&lrc::game::effect_world::create;
    lrcVt_00a02dd8[0] = (void*)&widget_route::invoke;
    lrcVt_00a02dd8[1] = (void*)&widget_hub::destroy;
    lrcVt_00a02dd8[2] = (void*)&widget_hub::dispatch;
    lrcVt_00a02dd8[3] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a02dd8[4] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_00a02dd8[5] = (void*)&lrcTarget_005c9dfc;
    lrcVt_00a02dd8[6] = (void*)&nameOfEventHandlerHub;
    lrcVt_00a02dd8[7] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_00a02dd8[8] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a02ddc[0] = (void*)&widget_hub::destroy;
    lrcVt_00a02ddc[1] = (void*)&widget_hub::dispatch;
    lrcVt_00a02ddc[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a02ddc[3] = (void*)&matchesGuiClass<raceProjection, 0x2d8, raceProjection, 0x2d0>;
    lrcVt_00a02ddc[4] = (void*)&lrcTarget_005c9dfc;
    lrcVt_00a02ddc[5] = (void*)&nameOfEventHandlerHub;
    lrcVt_00a02ddc[6] = (void*)&pushRaceObject<raceText_EventHandlerHub, 0x38>;
    lrcVt_00a02ddc[7] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a0fabc[0] = (void*)&deleteRaceInput;
    lrcVt_00a0fabc[1] = (void*)&_purecall;
    lrcVt_00a0fabc[2] = (void*)&_purecall;
    lrcVt_00a0fabc[3] = (void*)&_purecall;
    lrcVt_00a0fabc[4] = (void*)&_purecall;
    lrcVt_00a0fabc[5] = (void*)&_purecall;
    lrcVt_00a0fabc[6] = (void*)&beginRaceBlock;
    lrcVt_00a0fabc[7] = (void*)&beginTaggedRaceBlock;
    lrcVt_00a0fabc[8] = (void*)&endRaceBlock;
    lrcVt_00a0fabc[9] = (void*)&raceBlockLength;
    lrcVt_00a0fabc[10] = (void*)&raceBlockRemaining;
    lrcVt_00a0fabc[11] = (void*)&raceBlockDepth;
    lrcVt_00a0faec[0] = (void*)&deleteRaceMemoryInput;
    lrcVt_00a0faec[1] = (void*)&readRaceMemory;
    lrcVt_00a0faec[2] = (void*)&tryReadRaceMemory;
    lrcVt_00a0faec[3] = (void*)&tellRaceMemory;
    lrcVt_00a0faec[4] = (void*)&seekRaceMemory;
    lrcVt_00a0faec[5] = (void*)&moveRaceMemory;
    lrcVt_00a0faec[6] = (void*)&beginRaceBlock;
    lrcVt_00a0faec[7] = (void*)&beginTaggedRaceBlock;
    lrcVt_00a0faec[8] = (void*)&endRaceBlock;
    lrcVt_00a0faec[9] = (void*)&raceBlockLength;
    lrcVt_00a0faec[10] = (void*)&raceBlockRemaining;
    lrcVt_00a0faec[11] = (void*)&raceBlockDepth;
    lrcVt_00a0fb1c[0] = (void*)&deleteRaceInput;
    lrcVt_00a0fb1c[1] = (void*)&readRaceFile;
    lrcVt_00a0fb1c[2] = (void*)&tryReadRaceFile;
    lrcVt_00a0fb1c[3] = (void*)&tellRaceFile;
    lrcVt_00a0fb1c[4] = (void*)&seekRaceFile<0>;
    lrcVt_00a0fb1c[5] = (void*)&seekRaceFile<1>;
    lrcVt_00a0fb1c[6] = (void*)&beginRaceBlock;
    lrcVt_00a0fb1c[7] = (void*)&beginTaggedRaceBlock;
    lrcVt_00a0fb1c[8] = (void*)&endRaceBlock;
    lrcVt_00a0fb1c[9] = (void*)&raceBlockLength;
    lrcVt_00a0fb1c[10] = (void*)&raceBlockRemaining;
    lrcVt_00a0fb1c[11] = (void*)&raceBlockDepth;
    lrcVt_00a13208[0] = (void*)&film::destroyActorBase;
    lrcVt_00a13208[1] = (void*)&_purecall;
    lrcVt_00a13208[2] = (void*)&_purecall;
    lrcVt_00a13208[3] = (void*)&_purecall;
    lrcVt_00a13208[4] = (void*)&_purecall;
    lrcVt_00a13208[5] = (void*)&_purecall;
    lrcVt_00a13208[6] = (void*)&film::destroyActorBase;
    lrcVt_00a13208[7] = (void*)&_purecall;
    lrcVt_00a13208[8] = (void*)&_purecall;
    lrcVt_00a13208[9] = (void*)&_purecall;
    lrcVt_00a13208[10] = (void*)&_purecall;
    lrcVt_00a13208[11] = (void*)&_purecall;
    lrcVt_00a13208[12] = (void*)&_purecall;
    lrcVt_00a13208[13] = (void*)&_purecall;
    lrcVt_00a13208[14] = (void*)&movingPointActorClass;
    lrcVt_00a13208[15] = (void*)&nameOfCutSceneMovingPointActor;
    lrcVt_00a13208[16] = (void*)&film::isMovingActor;
    lrcVt_00a13208[17] = (void*)&film::actorName;
    lrcVt_00a13208[18] = (void*)&film::renameActor;
    lrcVt_00a13208[19] = (void*)&film::drawTrack;
    lrcVt_00a13208[20] = (void*)&lrcTarget_00525288;
    lrcVt_00a13208[21] = (void*)&film::listedActionClass;
    lrcVt_00a13208[22] = (void*)&film::createMovingAction;
    lrcVt_00a13208[23] = (void*)&film::beginMotion;
    lrcVt_00a13208[24] = (void*)&film::updateMotion;
    lrcVt_00a13208[25] = (void*)&film::finishMotion;
    lrcVt_00a13208[26] = (void*)&film::actorProperties;
    lrcVt_00a13208[27] = (void*)&film::loadActor;
    lrcVt_00a13208[28] = (void*)&film::saveActor;
    lrcVt_00a13208[29] = (void*)&pushRaceObject<raceText_CutSceneActor, 8>;
    lrcVt_00a13208[30] = (void*)&film::actorPosition;
    lrcVt_00a13208[31] = (void*)&film::actorOrientation;
    lrcVt_00a13208[32] = (void*)&readActorTime;
    lrcVt_00a13208[33] = (void*)&film::moveActor;
    lrcVt_00a13208[34] = (void*)&film::rotateActor;
    lrcVt_00a13208[35] = (void*)&setEffectParameter;
    lrcVt_00a13220[0] = (void*)&film::destroyActorBase;
    lrcVt_00a13220[1] = (void*)&_purecall;
    lrcVt_00a13220[2] = (void*)&_purecall;
    lrcVt_00a13220[3] = (void*)&_purecall;
    lrcVt_00a13220[4] = (void*)&_purecall;
    lrcVt_00a13220[5] = (void*)&_purecall;
    lrcVt_00a13220[6] = (void*)&_purecall;
    lrcVt_00a13220[7] = (void*)&_purecall;
    lrcVt_00a13220[8] = (void*)&movingPointActorClass;
    lrcVt_00a13220[9] = (void*)&nameOfCutSceneMovingPointActor;
    lrcVt_00a13220[10] = (void*)&film::isMovingActor;
    lrcVt_00a13220[11] = (void*)&film::actorName;
    lrcVt_00a13220[12] = (void*)&film::renameActor;
    lrcVt_00a13220[13] = (void*)&film::drawTrack;
    lrcVt_00a13220[14] = (void*)&lrcTarget_00525288;
    lrcVt_00a13220[15] = (void*)&film::listedActionClass;
    lrcVt_00a13220[16] = (void*)&film::createMovingAction;
    lrcVt_00a13220[17] = (void*)&film::beginMotion;
    lrcVt_00a13220[18] = (void*)&film::updateMotion;
    lrcVt_00a13220[19] = (void*)&film::finishMotion;
    lrcVt_00a13220[20] = (void*)&film::actorProperties;
    lrcVt_00a13220[21] = (void*)&film::loadActor;
    lrcVt_00a13220[22] = (void*)&film::saveActor;
    lrcVt_00a13220[23] = (void*)&pushRaceObject<raceText_CutSceneActor, 8>;
    lrcVt_00a13220[24] = (void*)&film::actorPosition;
    lrcVt_00a13220[25] = (void*)&film::actorOrientation;
    lrcVt_00a13220[26] = (void*)&readActorTime;
    lrcVt_00a13220[27] = (void*)&film::moveActor;
    lrcVt_00a13220[28] = (void*)&film::rotateActor;
    lrcVt_00a13220[29] = (void*)&setEffectParameter;
    lrcVt_00a132e8[0] = (void*)&film::destroySelection;
    lrcVt_00a132e8[1] = (void*)&film::selectionCount;
    lrcVt_00a132e8[2] = (void*)&matchesPointId;
    lrcVt_00a132e8[3] = (void*)&film::selectPoint;
    lrcVt_00a132e8[4] = (void*)&film::hasSelection;
    lrcVt_00a132e8[5] = (void*)&film::selectedIndex;
    lrcVt_00a132e8[6] = (void*)&film::selectionName;
    lrcVt_00a132e8[7] = (void*)&film::containsName;
    lrcVt_00a13c88[0] = (void*)&film::trackProperties;
    lrcVt_00a13c88[1] = (void*)&film::saveTrack;
    lrcVt_00a13c88[2] = (void*)&film::loadTrack;
    lrcVt_00a13c88[3] = (void*)&pushRaceObject<raceText_CutSceneTrack, 0x30>;
    lrcVt_00a13c88[4] = (void*)&film::destroyAction;
    lrcVt_00a13c88[5] = (void*)&lrcTarget_00772858;
    lrcVt_00a13c88[6] = (void*)&setClientParameter;
    lrcVt_00a13c88[7] = (void*)&_purecall;
    lrcVt_00a13c88[8] = (void*)&_purecall;
    lrcVt_00a13c88[9] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13c88[10] = (void*)&_purecall;
    lrcVt_00a13c88[11] = (void*)&_purecall;
    lrcVt_00a13c88[12] = (void*)&_purecall;
    lrcVt_00a13c88[13] = (void*)&film::actionProperties;
    lrcVt_00a13c88[14] = (void*)&film::saveTiming;
    lrcVt_00a13c88[15] = (void*)&film::loadTiming;
    lrcVt_00a13c88[16] = (void*)&pushRaceObject<raceText_CutSceneAction, 0x10>;
    lrcVt_00a13c98[0] = (void*)&film::destroyAction;
    lrcVt_00a13c98[1] = (void*)&lrcTarget_00772858;
    lrcVt_00a13c98[2] = (void*)&setClientParameter;
    lrcVt_00a13c98[3] = (void*)&_purecall;
    lrcVt_00a13c98[4] = (void*)&_purecall;
    lrcVt_00a13c98[5] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13c98[6] = (void*)&_purecall;
    lrcVt_00a13c98[7] = (void*)&_purecall;
    lrcVt_00a13c98[8] = (void*)&_purecall;
    lrcVt_00a13c98[9] = (void*)&film::actionProperties;
    lrcVt_00a13c98[10] = (void*)&film::saveTiming;
    lrcVt_00a13c98[11] = (void*)&film::loadTiming;
    lrcVt_00a13c98[12] = (void*)&pushRaceObject<raceText_CutSceneAction, 0x10>;
    lrcVt_00a13ce0[0] = (void*)&film::destroyProperties;
    lrcVt_00a13ce0[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a13ce0[2] = (void*)&traceReference<true>;
    lrcVt_00a13ce0[3] = (void*)&traceReference<false>;
    lrcVt_00a13ce0[4] = (void*)&isRaceObject;
    lrcVt_00a13ce0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13ce0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ce0[7] = (void*)&readResourceHandle;
    lrcVt_00a13ce0[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13ce0[9] = (void*)&lrcTarget_00803f64;
    lrcVt_00a13ce0[10] = (void*)&film::actorFieldType;
    lrcVt_00a13ce0[11] = (void*)&film::actorFieldName;
    lrcVt_00a13ce0[12] = (void*)&findRaceProperty;
    lrcVt_00a13ce0[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ce0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ce0[15] = (void*)&emptyTrackTime;
    lrcVt_00a13ce0[16] = (void*)&emptyVector;
    lrcVt_00a13ce0[17] = (void*)&defaultGuiColor;
    lrcVt_00a13ce0[18] = (void*)&film::actorString;
    lrcVt_00a13ce0[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ce0[20] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[22] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[25] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ce0[26] = (void*)&loadRaceProperties;
    lrcVt_00a13ce0[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a13ce0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13ce0[29] = (void*)&readRaceProperty;
    lrcVt_00a13ce0[30] = (void*)&writeRaceProperty;
    lrcVt_00a13ce0[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a13ce0[32] = (void*)&film::destroyPoint;
    lrcVt_00a13ce0[33] = (void*)&film::renamePoint;
    lrcVt_00a13ce0[34] = (void*)&film::movePoint;
    lrcVt_00a13ce0[35] = (void*)&film::orientIncoming;
    lrcVt_00a13ce0[36] = (void*)&film::orientOutgoing;
    lrcVt_00a13ce0[37] = (void*)&film::resizeIncoming;
    lrcVt_00a13ce0[38] = (void*)&film::resizeOutgoing;
    lrcVt_00a13ce0[39] = (void*)&film::splitTangents;
    lrcVt_00a13ce0[40] = (void*)&setSecondFlag;
    lrcVt_00a13ce0[41] = (void*)&film::pointName;
    lrcVt_00a13ce0[42] = (void*)&film::pointPosition;
    lrcVt_00a13ce0[43] = (void*)&film::incomingOrientation;
    lrcVt_00a13ce0[44] = (void*)&film::outgoingOrientation;
    lrcVt_00a13ce0[45] = (void*)&readStartValue;
    lrcVt_00a13ce0[46] = (void*)&readEndValue;
    lrcVt_00a13ce0[47] = (void*)&readFirstFlag;
    lrcVt_00a13ce0[48] = (void*)&readSecondFlag;
    lrcVt_00a13ce0[49] = (void*)&cutScenePointClass;
    lrcVt_00a13ce0[50] = (void*)&nameOfCutScenePoint;
    lrcVt_00a13ce0[51] = (void*)&film::isScenePoint;
    lrcVt_00a13ce0[52] = (void*)&film::pointProperties;
    lrcVt_00a13ce0[53] = (void*)&film::savePoint;
    lrcVt_00a13ce0[54] = (void*)&film::loadPoint;
    lrcVt_00a13ce0[55] = (void*)&pushRaceObject<raceText_CutScenePoint, 8>;
    lrcVt_00a13ce0[56] = (void*)&film::destroyProperties;
    lrcVt_00a13ce0[57] = (void*)&lrcTarget_00453994;
    lrcVt_00a13ce0[58] = (void*)&traceReference<true>;
    lrcVt_00a13ce0[59] = (void*)&traceReference<false>;
    lrcVt_00a13ce0[60] = (void*)&isRaceObject;
    lrcVt_00a13ce0[61] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13ce0[62] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ce0[63] = (void*)&readResourceHandle;
    lrcVt_00a13d60[0] = (void*)&film::destroyPoint;
    lrcVt_00a13d60[1] = (void*)&film::renamePoint;
    lrcVt_00a13d60[2] = (void*)&film::movePoint;
    lrcVt_00a13d60[3] = (void*)&film::orientIncoming;
    lrcVt_00a13d60[4] = (void*)&film::orientOutgoing;
    lrcVt_00a13d60[5] = (void*)&film::resizeIncoming;
    lrcVt_00a13d60[6] = (void*)&film::resizeOutgoing;
    lrcVt_00a13d60[7] = (void*)&film::splitTangents;
    lrcVt_00a13d60[8] = (void*)&setSecondFlag;
    lrcVt_00a13d60[9] = (void*)&film::pointName;
    lrcVt_00a13d60[10] = (void*)&film::pointPosition;
    lrcVt_00a13d60[11] = (void*)&film::incomingOrientation;
    lrcVt_00a13d60[12] = (void*)&film::outgoingOrientation;
    lrcVt_00a13d60[13] = (void*)&readStartValue;
    lrcVt_00a13d60[14] = (void*)&readEndValue;
    lrcVt_00a13d60[15] = (void*)&readFirstFlag;
    lrcVt_00a13d60[16] = (void*)&readSecondFlag;
    lrcVt_00a13d60[17] = (void*)&cutScenePointClass;
    lrcVt_00a13d60[18] = (void*)&nameOfCutScenePoint;
    lrcVt_00a13d60[19] = (void*)&film::isScenePoint;
    lrcVt_00a13d60[20] = (void*)&film::pointProperties;
    lrcVt_00a13d60[21] = (void*)&film::savePoint;
    lrcVt_00a13d60[22] = (void*)&film::loadPoint;
    lrcVt_00a13d60[23] = (void*)&pushRaceObject<raceText_CutScenePoint, 8>;
    lrcVt_00a13d60[24] = (void*)&film::destroyProperties;
    lrcVt_00a13d60[25] = (void*)&lrcTarget_00453994;
    lrcVt_00a13d60[26] = (void*)&traceReference<true>;
    lrcVt_00a13d60[27] = (void*)&traceReference<false>;
    lrcVt_00a13d60[28] = (void*)&isRaceObject;
    lrcVt_00a13d60[29] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13d60[30] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13d60[31] = (void*)&readResourceHandle;
    lrcVt_00a13d60[32] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13d60[33] = (void*)&lrcTarget_008076ec;
    lrcVt_00a13d60[34] = (void*)&film::pointFieldType;
    lrcVt_00a13d60[35] = (void*)&film::pointFieldName;
    lrcVt_00a13d60[36] = (void*)&findRaceProperty;
    lrcVt_00a13d60[37] = (void*)&film::pointFlag;
    lrcVt_00a13d60[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13d60[39] = (void*)&film::pointLength;
    lrcVt_00a13d60[40] = (void*)&film::pointVector;
    lrcVt_00a13d60[41] = (void*)&defaultGuiColor;
    lrcVt_00a13d60[42] = (void*)&film::pointString;
    lrcVt_00a13d60[43] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13d60[44] = (void*)&film::setPointFlag;
    lrcVt_00a13d60[45] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13d60[46] = (void*)&film::setPointLength;
    lrcVt_00a13d60[47] = (void*)&film::setPointVector;
    lrcVt_00a13d60[48] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13d60[49] = (void*)&film::setPointString;
    lrcVt_00a13d60[50] = (void*)&loadRaceProperties;
    lrcVt_00a13d60[51] = (void*)&loadRacePropertyChild;
    lrcVt_00a13d60[52] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13d60[53] = (void*)&readRaceProperty;
    lrcVt_00a13d60[54] = (void*)&writeRaceProperty;
    lrcVt_00a13d60[55] = (void*)&pushRacePropertyObject;
    lrcVt_00a13d60[56] = (void*)&film::destroyProperties;
    lrcVt_00a13d60[57] = (void*)&lrcTarget_00453994;
    lrcVt_00a13d60[58] = (void*)&traceReference<true>;
    lrcVt_00a13d60[59] = (void*)&traceReference<false>;
    lrcVt_00a13d60[60] = (void*)&isRaceObject;
    lrcVt_00a13d60[61] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13d60[62] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13d60[63] = (void*)&readResourceHandle;
    lrcVt_00a13dc0[0] = (void*)&film::destroyProperties;
    lrcVt_00a13dc0[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a13dc0[2] = (void*)&traceReference<true>;
    lrcVt_00a13dc0[3] = (void*)&traceReference<false>;
    lrcVt_00a13dc0[4] = (void*)&isRaceObject;
    lrcVt_00a13dc0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13dc0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[7] = (void*)&readResourceHandle;
    lrcVt_00a13dc0[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13dc0[9] = (void*)&lrcTarget_008076ec;
    lrcVt_00a13dc0[10] = (void*)&film::pointFieldType;
    lrcVt_00a13dc0[11] = (void*)&film::pointFieldName;
    lrcVt_00a13dc0[12] = (void*)&findRaceProperty;
    lrcVt_00a13dc0[13] = (void*)&film::pointFlag;
    lrcVt_00a13dc0[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[15] = (void*)&film::pointLength;
    lrcVt_00a13dc0[16] = (void*)&film::pointVector;
    lrcVt_00a13dc0[17] = (void*)&defaultGuiColor;
    lrcVt_00a13dc0[18] = (void*)&film::pointString;
    lrcVt_00a13dc0[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[20] = (void*)&film::setPointFlag;
    lrcVt_00a13dc0[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[22] = (void*)&film::setPointLength;
    lrcVt_00a13dc0[23] = (void*)&film::setPointVector;
    lrcVt_00a13dc0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[25] = (void*)&film::setPointString;
    lrcVt_00a13dc0[26] = (void*)&loadRaceProperties;
    lrcVt_00a13dc0[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a13dc0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13dc0[29] = (void*)&readRaceProperty;
    lrcVt_00a13dc0[30] = (void*)&writeRaceProperty;
    lrcVt_00a13dc0[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a13dc0[32] = (void*)&film::destroyProperties;
    lrcVt_00a13dc0[33] = (void*)&lrcTarget_00453994;
    lrcVt_00a13dc0[34] = (void*)&traceReference<true>;
    lrcVt_00a13dc0[35] = (void*)&traceReference<false>;
    lrcVt_00a13dc0[36] = (void*)&isRaceObject;
    lrcVt_00a13dc0[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13dc0[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[39] = (void*)&readResourceHandle;
    lrcVt_00a13dc0[40] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13dc0[41] = (void*)&pointPropertyCount;
    lrcVt_00a13dc0[42] = (void*)&film::baseActionType;
    lrcVt_00a13dc0[43] = (void*)&film::baseActionName;
    lrcVt_00a13dc0[44] = (void*)&findRaceProperty;
    lrcVt_00a13dc0[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[47] = (void*)&film::actionTime;
    lrcVt_00a13dc0[48] = (void*)&emptyVector;
    lrcVt_00a13dc0[49] = (void*)&defaultGuiColor;
    lrcVt_00a13dc0[50] = (void*)&film::baseActionString;
    lrcVt_00a13dc0[51] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13dc0[52] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[53] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[54] = (void*)&film::setActionTime;
    lrcVt_00a13dc0[55] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[56] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13dc0[57] = (void*)&film::acceptActionName;
    lrcVt_00a13dc0[58] = (void*)&loadRaceProperties;
    lrcVt_00a13dc0[59] = (void*)&loadRacePropertyChild;
    lrcVt_00a13dc0[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13dc0[61] = (void*)&readRaceProperty;
    lrcVt_00a13dc0[62] = (void*)&writeRaceProperty;
    lrcVt_00a13dc0[63] = (void*)&pushRacePropertyObject;
    lrcVt_00a13e40[0] = (void*)&film::destroyProperties;
    lrcVt_00a13e40[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a13e40[2] = (void*)&traceReference<true>;
    lrcVt_00a13e40[3] = (void*)&traceReference<false>;
    lrcVt_00a13e40[4] = (void*)&isRaceObject;
    lrcVt_00a13e40[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13e40[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[7] = (void*)&readResourceHandle;
    lrcVt_00a13e40[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13e40[9] = (void*)&pointPropertyCount;
    lrcVt_00a13e40[10] = (void*)&film::baseActionType;
    lrcVt_00a13e40[11] = (void*)&film::baseActionName;
    lrcVt_00a13e40[12] = (void*)&findRaceProperty;
    lrcVt_00a13e40[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[15] = (void*)&film::actionTime;
    lrcVt_00a13e40[16] = (void*)&emptyVector;
    lrcVt_00a13e40[17] = (void*)&defaultGuiColor;
    lrcVt_00a13e40[18] = (void*)&film::baseActionString;
    lrcVt_00a13e40[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[20] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[22] = (void*)&film::setActionTime;
    lrcVt_00a13e40[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[25] = (void*)&film::acceptActionName;
    lrcVt_00a13e40[26] = (void*)&loadRaceProperties;
    lrcVt_00a13e40[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a13e40[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13e40[29] = (void*)&readRaceProperty;
    lrcVt_00a13e40[30] = (void*)&writeRaceProperty;
    lrcVt_00a13e40[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a13e40[32] = (void*)&film::destroyProperties;
    lrcVt_00a13e40[33] = (void*)&lrcTarget_00453994;
    lrcVt_00a13e40[34] = (void*)&traceReference<true>;
    lrcVt_00a13e40[35] = (void*)&traceReference<false>;
    lrcVt_00a13e40[36] = (void*)&isRaceObject;
    lrcVt_00a13e40[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13e40[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[39] = (void*)&readResourceHandle;
    lrcVt_00a13e40[40] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13e40[41] = (void*)&keyPropertyCount;
    lrcVt_00a13e40[42] = (void*)&film::actionFieldType;
    lrcVt_00a13e40[43] = (void*)&film::actionFieldName;
    lrcVt_00a13e40[44] = (void*)&findRaceProperty;
    lrcVt_00a13e40[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[46] = (void*)&film::movingType;
    lrcVt_00a13e40[47] = (void*)&film::actionTime;
    lrcVt_00a13e40[48] = (void*)&emptyVector;
    lrcVt_00a13e40[49] = (void*)&defaultGuiColor;
    lrcVt_00a13e40[50] = (void*)&film::actionString;
    lrcVt_00a13e40[51] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13e40[52] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[53] = (void*)&film::setMovingType;
    lrcVt_00a13e40[54] = (void*)&film::setActionTime;
    lrcVt_00a13e40[55] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[56] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13e40[57] = (void*)&film::setActionString;
    lrcVt_00a13e40[58] = (void*)&loadRaceProperties;
    lrcVt_00a13e40[59] = (void*)&loadRacePropertyChild;
    lrcVt_00a13e40[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13e40[61] = (void*)&readRaceProperty;
    lrcVt_00a13e40[62] = (void*)&writeRaceProperty;
    lrcVt_00a13e40[63] = (void*)&pushRacePropertyObject;
    lrcVt_00a13ec0[0] = (void*)&film::destroyProperties;
    lrcVt_00a13ec0[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a13ec0[2] = (void*)&traceReference<true>;
    lrcVt_00a13ec0[3] = (void*)&traceReference<false>;
    lrcVt_00a13ec0[4] = (void*)&isRaceObject;
    lrcVt_00a13ec0[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13ec0[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ec0[7] = (void*)&readResourceHandle;
    lrcVt_00a13ec0[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13ec0[9] = (void*)&keyPropertyCount;
    lrcVt_00a13ec0[10] = (void*)&film::actionFieldType;
    lrcVt_00a13ec0[11] = (void*)&film::actionFieldName;
    lrcVt_00a13ec0[12] = (void*)&findRaceProperty;
    lrcVt_00a13ec0[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ec0[14] = (void*)&film::movingType;
    lrcVt_00a13ec0[15] = (void*)&film::actionTime;
    lrcVt_00a13ec0[16] = (void*)&emptyVector;
    lrcVt_00a13ec0[17] = (void*)&defaultGuiColor;
    lrcVt_00a13ec0[18] = (void*)&film::actionString;
    lrcVt_00a13ec0[19] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ec0[20] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ec0[21] = (void*)&film::setMovingType;
    lrcVt_00a13ec0[22] = (void*)&film::setActionTime;
    lrcVt_00a13ec0[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ec0[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13ec0[25] = (void*)&film::setActionString;
    lrcVt_00a13ec0[26] = (void*)&loadRaceProperties;
    lrcVt_00a13ec0[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a13ec0[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13ec0[29] = (void*)&readRaceProperty;
    lrcVt_00a13ec0[30] = (void*)&writeRaceProperty;
    lrcVt_00a13ec0[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a13ec0[32] = (void*)&film::destroyMovingAction;
    lrcVt_00a13ec0[33] = (void*)&lrcTarget_00772858;
    lrcVt_00a13ec0[34] = (void*)&setClientParameter;
    lrcVt_00a13ec0[35] = (void*)&movingPointActionClass;
    lrcVt_00a13ec0[36] = (void*)&nameOfCutSceneMovingPointAction;
    lrcVt_00a13ec0[37] = (void*)&film::isMovingAction;
    lrcVt_00a13ec0[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ec0[39] = (void*)&lrcTarget_00492ed0;
    lrcVt_00a13ec0[40] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13ec0[41] = (void*)&film::movingProperties;
    lrcVt_00a13ec0[42] = (void*)&film::saveAction;
    lrcVt_00a13ec0[43] = (void*)&film::loadAction;
    lrcVt_00a13ec0[44] = (void*)&pushRaceObject<raceText_CutSceneAction, 0x10>;
    lrcVt_00a13f40[0] = (void*)&film::destroyMovingAction;
    lrcVt_00a13f40[1] = (void*)&lrcTarget_00772858;
    lrcVt_00a13f40[2] = (void*)&setClientParameter;
    lrcVt_00a13f40[3] = (void*)&movingPointActionClass;
    lrcVt_00a13f40[4] = (void*)&nameOfCutSceneMovingPointAction;
    lrcVt_00a13f40[5] = (void*)&film::isMovingAction;
    lrcVt_00a13f40[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f40[7] = (void*)&lrcTarget_00492ed0;
    lrcVt_00a13f40[8] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f40[9] = (void*)&film::movingProperties;
    lrcVt_00a13f40[10] = (void*)&film::saveAction;
    lrcVt_00a13f40[11] = (void*)&film::loadAction;
    lrcVt_00a13f40[12] = (void*)&pushRaceObject<raceText_CutSceneAction, 0x10>;
    lrcVt_00a13f80[0] = (void*)&film::destroyTrackProperties;
    lrcVt_00a13f80[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a13f80[2] = (void*)&traceReference<true>;
    lrcVt_00a13f80[3] = (void*)&traceReference<false>;
    lrcVt_00a13f80[4] = (void*)&isRaceObject;
    lrcVt_00a13f80[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13f80[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[7] = (void*)&readResourceHandle;
    lrcVt_00a13f80[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a13f80[9] = (void*)&pointPropertyCount;
    lrcVt_00a13f80[10] = (void*)&film::trackFieldType;
    lrcVt_00a13f80[11] = (void*)&film::trackFieldName;
    lrcVt_00a13f80[12] = (void*)&findRaceProperty;
    lrcVt_00a13f80[13] = (void*)&film::trackLooping;
    lrcVt_00a13f80[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[15] = (void*)&film::trackDuration;
    lrcVt_00a13f80[16] = (void*)&emptyVector;
    lrcVt_00a13f80[17] = (void*)&defaultGuiColor;
    lrcVt_00a13f80[18] = (void*)&nameOfempty;
    lrcVt_00a13f80[19] = (void*)&film::trackChannels;
    lrcVt_00a13f80[20] = (void*)&film::setTrackLooping;
    lrcVt_00a13f80[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[22] = (void*)&film::setTrackDuration;
    lrcVt_00a13f80[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[25] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[26] = (void*)&loadRaceProperties;
    lrcVt_00a13f80[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a13f80[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13f80[29] = (void*)&readRaceProperty;
    lrcVt_00a13f80[30] = (void*)&writeRaceProperty;
    lrcVt_00a13f80[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a13f80[32] = (void*)&film::destroyProperties;
    lrcVt_00a13f80[33] = (void*)&lrcTarget_00453994;
    lrcVt_00a13f80[34] = (void*)&traceReference<true>;
    lrcVt_00a13f80[35] = (void*)&traceReference<false>;
    lrcVt_00a13f80[36] = (void*)&isRaceObject;
    lrcVt_00a13f80[37] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a13f80[38] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[39] = (void*)&readResourceHandle;
    lrcVt_00a13f80[40] = (void*)&lrcTarget_00525288;
    lrcVt_00a13f80[41] = (void*)&pointChannelCount;
    lrcVt_00a13f80[42] = (void*)&pointPropertyType;
    lrcVt_00a13f80[43] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[44] = (void*)&findRaceArrayIndex;
    lrcVt_00a13f80[45] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[46] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a13f80[47] = (void*)&emptyTrackTime;
    lrcVt_00a13f80[48] = (void*)&emptyVector;
    lrcVt_00a13f80[49] = (void*)&defaultGuiColor;
    lrcVt_00a13f80[50] = (void*)&nameOfempty;
    lrcVt_00a13f80[51] = (void*)&film::channelProperties;
    lrcVt_00a13f80[52] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[53] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[54] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[55] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[56] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[57] = (void*)&lrcTarget_0049627c;
    lrcVt_00a13f80[58] = (void*)&loadRaceProperties;
    lrcVt_00a13f80[59] = (void*)&loadRacePropertyChild;
    lrcVt_00a13f80[60] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a13f80[61] = (void*)&readRaceArray;
    lrcVt_00a13f80[62] = (void*)&writeRaceArray;
    lrcVt_00a13f80[63] = (void*)&pushRacePropertyObject;
    lrcVt_00a14000[0] = (void*)&film::destroyProperties;
    lrcVt_00a14000[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a14000[2] = (void*)&traceReference<true>;
    lrcVt_00a14000[3] = (void*)&traceReference<false>;
    lrcVt_00a14000[4] = (void*)&isRaceObject;
    lrcVt_00a14000[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a14000[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a14000[7] = (void*)&readResourceHandle;
    lrcVt_00a14000[8] = (void*)&lrcTarget_00525288;
    lrcVt_00a14000[9] = (void*)&pointChannelCount;
    lrcVt_00a14000[10] = (void*)&pointPropertyType;
    lrcVt_00a14000[11] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a14000[12] = (void*)&findRaceArrayIndex;
    lrcVt_00a14000[13] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a14000[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a14000[15] = (void*)&emptyTrackTime;
    lrcVt_00a14000[16] = (void*)&emptyVector;
    lrcVt_00a14000[17] = (void*)&defaultGuiColor;
    lrcVt_00a14000[18] = (void*)&nameOfempty;
    lrcVt_00a14000[19] = (void*)&film::channelProperties;
    lrcVt_00a14000[20] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[22] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[25] = (void*)&lrcTarget_0049627c;
    lrcVt_00a14000[26] = (void*)&loadRaceProperties;
    lrcVt_00a14000[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a14000[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a14000[29] = (void*)&readRaceArray;
    lrcVt_00a14000[30] = (void*)&writeRaceArray;
    lrcVt_00a14000[31] = (void*)&pushRacePropertyObject;
    lrcVt_00a1f09c[0] = (void*)&destroyTiler;
    lrcVt_00a1f09c[1] = (void*)&detachVisual;
    lrcVt_00a1f09c[2] = (void*)&attachVisual;
    lrcVt_00a1f09c[3] = (void*)&reattachGuiChild<0xc0, 8>;
    lrcVt_00a1f09c[4] = (void*)&updateTiler;
    lrcVt_00a1f09c[5] = (void*)&tiler::draw;
    lrcVt_00a1f09c[6] = (void*)&findVisual;
    lrcVt_00a1f09c[7] = (void*)&requireVisual;
    lrcVt_00a1f09c[8] = (void*)&lrcTarget_004010c4;
    lrcVt_00a1f09c[9] = (void*)&guiProperties<0xd4, lrcVt_00a1fc80, 0x20>;
    lrcVt_00a1f09c[10] = (void*)&matchesGuiClass<raceEditor, 0x63fc, raceDialogs, 0xa58>;
    lrcVt_00a1f09c[11] = (void*)&copyGuiClass<raceEditor, 0x63fc>;
    lrcVt_00a1f09c[12] = (void*)&nameOfGuiTilerVisual;
    lrcVt_00a1f09c[13] = (void*)&pushRaceObject<raceText_GuiTilerVisual, 0x151>;
    lrcVt_00a1fc80[0] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_00a1fc80[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a1fc80[2] = (void*)&traceReference<true>;
    lrcVt_00a1fc80[3] = (void*)&traceReference<false>;
    lrcVt_00a1fc80[4] = (void*)&isRaceObject;
    lrcVt_00a1fc80[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a1fc80[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a1fc80[7] = (void*)&readGuiState;
    lrcVt_00a1fc80[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a1fc80[9] = (void*)&lrcTarget_008076ec;
    lrcVt_00a1fc80[10] = (void*)&guiFieldType<nodeFields, imageFields>;
    lrcVt_00a1fc80[11] = (void*)&guiFieldName<nodeFields, imageFields>;
    lrcVt_00a1fc80[12] = (void*)&findRaceProperty;
    lrcVt_00a1fc80[13] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_00a1fc80[14] = (void*)&imageAngle;
    lrcVt_00a1fc80[15] = (void*)&emptyTrackTime;
    lrcVt_00a1fc80[16] = (void*)&emptyVector;
    lrcVt_00a1fc80[17] = (void*)&guiColor<7, 0x128>;
    lrcVt_00a1fc80[18] = (void*)&imageText;
    lrcVt_00a1fc80[19] = (void*)&imagePropertyView;
    lrcVt_00a1fc80[20] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_00a1fc80[21] = (void*)&widget_control::setImageAngle;
    lrcVt_00a1fc80[22] = (void*)&lrcTarget_0049627c;
    lrcVt_00a1fc80[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a1fc80[24] = (void*)&widget_control::setTextValue;
    lrcVt_00a1fc80[25] = (void*)&widget_control::setImageName;
    lrcVt_00a1fc80[26] = (void*)&loadRaceProperties;
    lrcVt_00a1fc80[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a1fc80[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a1fc80[29] = (void*)&readRaceProperty;
    lrcVt_00a1fc80[30] = (void*)&writeRaceProperty;
    lrcVt_00a1fc80[31] = (void*)&pushGuiProperty<0x1c, 13>;
    lrcVt_00a20290[0] = (void*)&widget_control::deleteResourceEvent;
    lrcVt_00a20290[1] = (void*)&pushRaceObject<raceText_GuiPropEditEvent, 0x28>;
    lrcVt_00a20290[2] = (void*)&widget_control::resourceEventField;
    lrcVt_00a20290[3] = (void*)&widget_control::assignEvent;
    lrcVt_00a20290[4] = (void*)&widget_control::cloneResourceEvent;
    lrcVt_00a202c0[0] = (void*)&widget_control::deleteExtendedList;
    lrcVt_00a202c0[1] = (void*)&widget_hub::dispatch;
    lrcVt_00a202c0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a202c0[3] = (void*)&widget_control::isClass<0xb40,true>;
    lrcVt_00a202c0[4] = (void*)&copyGuiClass<raceEditor, 0x6408>;
    lrcVt_00a202c0[5] = (void*)&nameOfGuiPropEdit;
    lrcVt_00a202c0[6] = (void*)&pushRaceObject<raceText_GuiPropEdit, 0x224>;
    lrcVt_00a202c0[7] = (void*)&widget_control::listFallback;
    lrcVt_00a202c0[8] = (void*)&widget_hub::registerControls;
    lrcVt_00a202c0[9] = (void*)&removeWidgetParent;
    lrcVt_00a202c0[10] = (void*)&widget_control::appendListChild;
    lrcVt_00a202c0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_00a202c0[12] = (void*)&propagateWidgetValue;
    lrcVt_00a202c0[13] = (void*)&findWidgetVisual;
    lrcVt_00a202c0[14] = (void*)&requireWidgetVisual;
    lrcVt_00a202c0[15] = (void*)&highlightWidget;
    lrcVt_00a202c0[16] = (void*)&grayWidget;
    lrcVt_00a202c0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_00a202c0[18] = (void*)&findWidget;
    lrcVt_00a202c0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_00a202c0[20] = (void*)&requireWidget;
    lrcVt_00a202c0[21] = (void*)&guiProperties<0x19c, lrcVt_009eda20, 0x28>;
    lrcVt_00a202c0[22] = (void*)&widget_control::resize;
    lrcVt_00a202c0[23] = (void*)&widget_control::removeListChild;
    lrcVt_00a20d60[0] = (void*)&destroyGuiView<0x20, 0x18, 0x14>;
    lrcVt_00a20d60[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a20d60[2] = (void*)&traceReference<true>;
    lrcVt_00a20d60[3] = (void*)&traceReference<false>;
    lrcVt_00a20d60[4] = (void*)&isRaceObject;
    lrcVt_00a20d60[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a20d60[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a20d60[7] = (void*)&readGuiState;
    lrcVt_00a20d60[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a20d60[9] = (void*)&morphPropertyCount;
    lrcVt_00a20d60[10] = (void*)&guiFieldType<nodeFields, labelFields>;
    lrcVt_00a20d60[11] = (void*)&guiFieldName<nodeFields, labelFields>;
    lrcVt_00a20d60[12] = (void*)&findRaceProperty;
    lrcVt_00a20d60[13] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_00a20d60[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a20d60[15] = (void*)&labelAlignment;
    lrcVt_00a20d60[16] = (void*)&emptyVector;
    lrcVt_00a20d60[17] = (void*)&guiColor<5, 0xe4>;
    lrcVt_00a20d60[18] = (void*)&labelText;
    lrcVt_00a20d60[19] = (void*)&labelPropertyView;
    lrcVt_00a20d60[20] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_00a20d60[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a20d60[22] = (void*)&setLabelAlignment;
    lrcVt_00a20d60[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a20d60[24] = (void*)&setLabelColor;
    lrcVt_00a20d60[25] = (void*)&widget_control::setLabelText;
    lrcVt_00a20d60[26] = (void*)&loadRaceProperties;
    lrcVt_00a20d60[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a20d60[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a20d60[29] = (void*)&readRaceProperty;
    lrcVt_00a20d60[30] = (void*)&writeRaceProperty;
    lrcVt_00a20d60[31] = (void*)&pushGuiProperty<0x1c, 13>;
    lrcVt_00a21140[0] = (void*)&destroyGuiView<0x18, 0x14>;
    lrcVt_00a21140[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a21140[2] = (void*)&traceReference<true>;
    lrcVt_00a21140[3] = (void*)&traceReference<false>;
    lrcVt_00a21140[4] = (void*)&isRaceObject;
    lrcVt_00a21140[5] = (void*)&nameOfPropertiesAccess;
    lrcVt_00a21140[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a21140[7] = (void*)&readGuiState;
    lrcVt_00a21140[8] = (void*)&lrcTarget_007ef7e8;
    lrcVt_00a21140[9] = (void*)&curvePropertyCount;
    lrcVt_00a21140[10] = (void*)&guiFieldType<nodeFields, activityFields>;
    lrcVt_00a21140[11] = (void*)&guiFieldName<nodeFields, activityFields>;
    lrcVt_00a21140[12] = (void*)&findRaceProperty;
    lrcVt_00a21140[13] = (void*)&guiFlag<0xb8, 4>;
    lrcVt_00a21140[14] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a21140[15] = (void*)&guiActivity;
    lrcVt_00a21140[16] = (void*)&emptyVector;
    lrcVt_00a21140[17] = (void*)&defaultGuiColor;
    lrcVt_00a21140[18] = (void*)&guiObjectName<0xbc>;
    lrcVt_00a21140[19] = (void*)&nodePropertyView;
    lrcVt_00a21140[20] = (void*)&setGuiFlag<0xb8, 4>;
    lrcVt_00a21140[21] = (void*)&lrcTarget_0049627c;
    lrcVt_00a21140[22] = (void*)&setGuiActivity;
    lrcVt_00a21140[23] = (void*)&lrcTarget_0049627c;
    lrcVt_00a21140[24] = (void*)&lrcTarget_0049627c;
    lrcVt_00a21140[25] = (void*)&setNodeName;
    lrcVt_00a21140[26] = (void*)&loadRaceProperties;
    lrcVt_00a21140[27] = (void*)&loadRacePropertyChild;
    lrcVt_00a21140[28] = (void*)&pushRaceObject<raceText_PropertiesAccess, 0xc>;
    lrcVt_00a21140[29] = (void*)&readRaceProperty;
    lrcVt_00a21140[30] = (void*)&writeRaceProperty;
    lrcVt_00a21140[31] = (void*)&pushGuiProperty<0x1c, 13>;
    lrcVt_00a213c0[0] = (void*)&widget_rows::destroyRows;
    lrcVt_00a213c0[1] = (void*)&widget_hub::dispatch;
    lrcVt_00a213c0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a213c0[3] = (void*)&widget_control::isClass<0xae8>;
    lrcVt_00a213c0[4] = (void*)&copyGuiClass<raceDialogs, 0xae8>;
    lrcVt_00a213c0[5] = (void*)&nameOfGuiVisualList;
    lrcVt_00a213c0[6] = (void*)&pushRaceObject<raceText_GuiHierList, 0x380>;
    lrcVt_00a213c0[7] = (void*)&widget_control::fallback;
    lrcVt_00a213c0[8] = (void*)&widget_hub::registerRows;
    lrcVt_00a213c0[9] = (void*)&removeWidgetParent;
    lrcVt_00a213c0[10] = (void*)&attachWidget;
    lrcVt_00a213c0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_00a213c0[12] = (void*)&propagateWidgetValue;
    lrcVt_00a213c0[13] = (void*)&widget_list::find;
    lrcVt_00a213c0[14] = (void*)&requireWidgetVisual;
    lrcVt_00a213c0[15] = (void*)&highlightWidget;
    lrcVt_00a213c0[16] = (void*)&grayWidget;
    lrcVt_00a213c0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_00a213c0[18] = (void*)&findWidget;
    lrcVt_00a213c0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_00a213c0[20] = (void*)&requireWidget;
    lrcVt_00a213c0[21] = (void*)&guiProperties<0x19c, lrcVt_009eb720, 0x34>;
    lrcVt_00a213c0[22] = (void*)&widget_control::resize;
    lrcVt_00a213c0[23] = (void*)&removeWidgetChild;
    lrcVt_00a213c0[24] = (void*)&widget_list::scrollBy<false>;
    lrcVt_00a213c0[25] = (void*)&widget_list::scrollBy<true>;
    lrcVt_00a213c0[26] = (void*)&widget_list::setScroll;
    lrcVt_00a213c0[27] = (void*)&widget_list::scrollTo<false>;
    lrcVt_00a213c0[28] = (void*)&widget_list::scrollTo<true>;
    lrcVt_00a213c0[29] = (void*)&widget_list::releaseRows;
    lrcVt_00a213c0[30] = (void*)&widget_list::insert;
    lrcVt_00a213c0[31] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a213c0[32] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a213c0[33] = (void*)&copyGuiStyle<0x228>;
    lrcVt_00a213c0[34] = (void*)&copyGuiStyle<0x278>;
    lrcVt_00a213c0[35] = (void*)&copyGuiStyle<0x250>;
    lrcVt_00a213c0[36] = (void*)&widget_list::selectOne;
    lrcVt_00a213c0[37] = (void*)&widget_list::selectItem;
    lrcVt_00a213c0[38] = (void*)&widget_list::selectIndex;
    lrcVt_00a213c0[39] = (void*)&widget_list::forceSelection;
    lrcVt_00a213c0[40] = (void*)&widget_list::unselectItem;
    lrcVt_00a213c0[41] = (void*)&widget_list::unselectIndex;
    lrcVt_00a213c0[42] = (void*)&widget_list::unselectAll;
    lrcVt_00a213c0[43] = (void*)&widget_list::containsSelection;
    lrcVt_00a213c0[44] = (void*)&widget_list::selected;
    lrcVt_00a213c0[45] = (void*)&widget_list::indexOf;
    lrcVt_00a213c0[46] = (void*)&widget_list::itemAt;
    lrcVt_00a213c0[47] = (void*)&clearSelectionFlag;
    lrcVt_00a213c0[48] = (void*)&setSelectionFlag;
    lrcVt_00a213c0[49] = (void*)&lrcTarget_00453994;
    lrcVt_00a213c0[50] = (void*)&widget_list::scrollItem;
    lrcVt_00a213c0[51] = (void*)&widget_rows::append;
    lrcVt_00a214a0[0] = (void*)&widget_rows::destroyRows;
    lrcVt_00a214a0[1] = (void*)&widget_hub::dispatch;
    lrcVt_00a214a0[2] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a214a0[3] = (void*)&widget_control::isClass<0xae8>;
    lrcVt_00a214a0[4] = (void*)&copyGuiClass<raceDialogs, 0xae8>;
    lrcVt_00a214a0[5] = (void*)&nameOfGuiVisualList;
    lrcVt_00a214a0[6] = (void*)&pushRaceObject<raceText_GuiFileList, 0x3c4>;
    lrcVt_00a214a0[7] = (void*)&widget_control::fallback;
    lrcVt_00a214a0[8] = (void*)&widget_hub::registerRows;
    lrcVt_00a214a0[9] = (void*)&removeWidgetParent;
    lrcVt_00a214a0[10] = (void*)&attachWidget;
    lrcVt_00a214a0[11] = (void*)&reattachGuiChild<0xfc, 0x28>;
    lrcVt_00a214a0[12] = (void*)&propagateWidgetValue;
    lrcVt_00a214a0[13] = (void*)&widget_list::find;
    lrcVt_00a214a0[14] = (void*)&requireWidgetVisual;
    lrcVt_00a214a0[15] = (void*)&highlightWidget;
    lrcVt_00a214a0[16] = (void*)&grayWidget;
    lrcVt_00a214a0[17] = (void*)&widget_control::findByNameImpl<false>;
    lrcVt_00a214a0[18] = (void*)&findWidget;
    lrcVt_00a214a0[19] = (void*)&widget_control::findByNameImpl<true>;
    lrcVt_00a214a0[20] = (void*)&requireWidget;
    lrcVt_00a214a0[21] = (void*)&guiProperties<0x19c, lrcVt_009eb720, 0x34>;
    lrcVt_00a214a0[22] = (void*)&widget_control::resize;
    lrcVt_00a214a0[23] = (void*)&removeWidgetChild;
    lrcVt_00a214a0[24] = (void*)&widget_list::scrollBy<false>;
    lrcVt_00a214a0[25] = (void*)&widget_list::scrollBy<true>;
    lrcVt_00a214a0[26] = (void*)&widget_list::setScroll;
    lrcVt_00a214a0[27] = (void*)&widget_list::scrollTo<false>;
    lrcVt_00a214a0[28] = (void*)&widget_list::scrollTo<true>;
    lrcVt_00a214a0[29] = (void*)&widget_list::releaseRows;
    lrcVt_00a214a0[30] = (void*)&widget_list::insert;
    lrcVt_00a214a0[31] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a214a0[32] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a214a0[33] = (void*)&copyGuiStyle<0x228>;
    lrcVt_00a214a0[34] = (void*)&copyGuiStyle<0x278>;
    lrcVt_00a214a0[35] = (void*)&copyGuiStyle<0x250>;
    lrcVt_00a214a0[36] = (void*)&widget_list::selectOne;
    lrcVt_00a214a0[37] = (void*)&widget_list::selectItem;
    lrcVt_00a214a0[38] = (void*)&widget_list::selectIndex;
    lrcVt_00a214a0[39] = (void*)&widget_list::forceSelection;
    lrcVt_00a214a0[40] = (void*)&widget_list::unselectItem;
    lrcVt_00a214a0[41] = (void*)&widget_list::unselectIndex;
    lrcVt_00a214a0[42] = (void*)&widget_list::unselectAll;
    lrcVt_00a214a0[43] = (void*)&widget_list::containsSelection;
    lrcVt_00a214a0[44] = (void*)&widget_list::selected;
    lrcVt_00a214a0[45] = (void*)&widget_list::indexOf;
    lrcVt_00a214a0[46] = (void*)&widget_list::itemAt;
    lrcVt_00a214a0[47] = (void*)&clearSelectionFlag;
    lrcVt_00a214a0[48] = (void*)&setSelectionFlag;
    lrcVt_00a214a0[49] = (void*)&lrcTarget_00453994;
    lrcVt_00a214a0[50] = (void*)&widget_list::scrollItem;
    lrcVt_00a214a0[51] = (void*)&widget_rows::append;
    lrcVt_00a214a0[52] = (void*)&widget_list::setRow;
    lrcVt_00a21a18[0] = (void*)&_purecall;
    lrcVt_00a21a18[1] = (void*)&_purecall;
    lrcVt_00a21a20[0] = (void*)&destroyRaceBase<lrcVt_00a21a20>;
    lrcVt_00a21a20[1] = (void*)&_purecall;
    lrcVt_00a21a20[2] = (void*)&_purecall;
    lrcVt_00a21a20[3] = (void*)&_purecall;
    lrcVt_00a21a20[4] = (void*)&_purecall;
    lrcVt_00a21a34[0] = (void*)&widget_rows::destroyPair;
    lrcVt_00a21a34[1] = (void*)&widget_rows::setFolderRoot;
    lrcVt_00a21a34[2] = (void*)&widget_rows::secondLabel;
    lrcVt_00a21a34[3] = (void*)&widget_rows::openFolder;
    lrcVt_00a21a34[4] = (void*)&widget_rows::firstRow;
    lrcVt_00a21a48[0] = (void*)&widget_rows::childCount;
    lrcVt_00a21a48[1] = (void*)&widget_rows::child;
    lrcVt_00a21a48[2] = (void*)&widget_rows::destroyBranch;
    lrcVt_00a21e60[0] = (void*)&mesh::destroyResource<lrcVt_00a21e60>;
    lrcVt_00a21e60[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a21e60[2] = (void*)&traceReference<true>;
    lrcVt_00a21e60[3] = (void*)&traceReference<false>;
    lrcVt_00a21e60[4] = (void*)&isRaceClass<raceEditor, 0x6448>;
    lrcVt_00a21e60[5] = (void*)&nameOfShaderMeshResource;
    lrcVt_00a21e60[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a21e60[7] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_00a21e60[8] = (void*)&mesh::clone<lrcVt_00a21e60>;
    lrcVt_00a21e60[9] = (void*)&mesh::buildStatic;
    lrcVt_00a21e60[10] = (void*)&mesh::loadSource<mesh::StaticInput>;
    lrcVt_00a21e8c[0] = (void*)&mesh::destroyResource<lrcVt_00a21e8c>;
    lrcVt_00a21e8c[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a21e8c[2] = (void*)&traceReference<true>;
    lrcVt_00a21e8c[3] = (void*)&traceReference<false>;
    lrcVt_00a21e8c[4] = (void*)&isRaceClass<raceEditor, 0x644c>;
    lrcVt_00a21e8c[5] = (void*)&nameOfShaderSkinnedMeshResource;
    lrcVt_00a21e8c[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a21e8c[7] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_00a21e8c[8] = (void*)&mesh::clone<lrcVt_00a21e8c>;
    lrcVt_00a21e8c[9] = (void*)&mesh::loadSkinGeometry;
    lrcVt_00a21e8c[10] = (void*)&mesh::readSkinVariant;
    lrcVt_00a21eb8[0] = (void*)&mesh::destroyResource<lrcVt_00a21eb8>;
    lrcVt_00a21eb8[1] = (void*)&lrcTarget_00453994;
    lrcVt_00a21eb8[2] = (void*)&traceReference<true>;
    lrcVt_00a21eb8[3] = (void*)&traceReference<false>;
    lrcVt_00a21eb8[4] = (void*)&isRaceClass<raceEditor, 0x6450>;
    lrcVt_00a21eb8[5] = (void*)&nameOfShaderMorphMeshResource;
    lrcVt_00a21eb8[6] = (void*)&lrcTarget_0048fda8;
    lrcVt_00a21eb8[7] = (void*)lrc::game::physical_native::lrcPhysicalIgnoreTwo;
    lrcVt_00a21eb8[8] = (void*)&mesh::clone<lrcVt_00a21eb8>;
    lrcVt_00a21eb8[9] = (void*)&mesh::buildDynamic;
    lrcVt_00a21eb8[10] = (void*)&mesh::loadSource<mesh::DynamicInput>;
    lrcVt_00a21ee4[0] = (void*)&mesh::destroyFactory;
    lrcVt_00a21ee4[1] = (void*)&_purecall;
    lrcVt_00a21ee4[2] = (void*)&_purecall;
    lrcVt_00a21ee4[3] = (void*)&_purecall;
    lrcVt_00a21ee4[4] = (void*)&_purecall;
    lrcVt_00a21ee4[5] = (void*)&_purecall;
    lrcVt_00a21ee4[6] = (void*)&_purecall;
    lrcVt_00a21ee4[7] = (void*)&_purecall;
    lrcVt_00a21ee4[8] = (void*)&_purecall;
    lrcVt_00a21ee4[9] = (void*)&_purecall;
    lrcVt_00a21ee4[10] = (void*)&_purecall;
    lrcVt_00a21ee4[11] = (void*)&_purecall;
    lrcVt_00a21ee4[12] = (void*)&_purecall;
    lrcVt_00a21ee4[13] = (void*)&_purecall;
    lrcVt_00a21f1c[0] = (void*)&mesh::materialAt<0xffffffffu>;
    lrcVt_00a21f1c[1] = (void*)&mesh::materialAt<0>;
    lrcVt_00a21f1c[2] = (void*)&mesh::verticesAt;
    lrcVt_00a21f20[0] = (void*)&mesh::materialAt<0>;
    lrcVt_00a21f20[1] = (void*)&mesh::verticesAt;
    lrcVt_00a22820[0] = (void*)&destroyRaceBase<lrcVt_00a22820>;
    lrcVt_00a22820[1] = (void*)&_purecall;
    lrcVt_00a22820[2] = (void*)&_purecall;
    lrcVt_00a22820[3] = (void*)&_purecall;
    lrcVt_00a22820[4] = (void*)&_purecall;
    lrcVt_00a22820[5] = (void*)&_purecall;
    lrcVt_00a22820[6] = (void*)&_purecall;
    lrcVt_00a22820[7] = (void*)&_purecall;
    lrcVt_00a22840[0] = (void*)&mesh::destroySkinGeometry;
    lrcVt_00a22840[1] = (void*)&lrc::game::CopySkinGeometry;
    lrcVt_00a22840[2] = (void*)&lrc::game::BuildSkinGeometry;
    lrcVt_00a22840[3] = (void*)&mesh::renderSkin<0>;
    lrcVt_00a22840[4] = (void*)&mesh::renderSkin<1>;
    lrcVt_00a22840[5] = (void*)&lrc::game::PrepareGameSkinnedShaderMesh;
    lrcVt_00a22840[6] = (void*)&lrcExp_006934bc;
    lrcVt_00a22840[7] = (void*)&lrcExp_006934bc;
    lrcVt_00a22bb8[0] = (void*)&mesh::destroySkinSource;
    lrcVt_00a22bb8[1] = (void*)&lrc::game::CopySkinInput;
    lrcVt_00a22bb8[2] = (void*)&mesh::skinning::build;
    lrcVt_00a22bb8[3] = (void*)&mesh::writeSkin;
    lrcVt_00a22bb8[4] = (void*)&mesh::readSkin;
    lrcVt_00a22bb8[5] = (void*)&lrcExp_006934bc;
    lrcVt_00a22bb8[6] = (void*)&resourcePayload;
    lrcVt_00a22bb8[7] = (void*)&mesh::skinFlags;
    lrcVt_00a22bb8[8] = (void*)&lrcExp_006a8f60;
    lrcVt_00a22bb8[9] = (void*)&lrcExp_006a8f60;
    lrcVt_00a22bb8[10] = (void*)&optimizeSkinnedMesh;
    lrcVt_00a22bb8[11] = (void*)&setPrimaryMesh;
    lrcVt_00a22bb8[12] = (void*)&setSecondaryMesh;
    lrcVt_00a22bb8[13] = (void*)&mesh::visitVertices;
    lrcVt_00a23318[0] = (void*)&film::destroyActorBase;
    lrcVt_00a23318[1] = (void*)&mesh::countItems;
    lrcVt_00a23318[2] = (void*)&mesh::isSelected;
    lrcVt_00a23318[3] = (void*)&mesh::selectItem;
    lrcVt_00a23318[4] = (void*)&mesh::hasSelection;
    lrcVt_00a23318[5] = (void*)&readResourceProperty;
    lrcVt_00a23318[6] = (void*)&mesh::queryItem<0x18, 0>;
    lrcVt_00a23318[7] = (void*)&mesh::queryItem<0x1c, 0xffffffffu>;
    lrcVt_00a23318[8] = (void*)&setResourceIndex;
    lrcVt_00a23318[9] = (void*)&pushRaceObject<raceText_VisualListSelectionMap, 0x2c>;
 } } vtInit_race;
}

void ReleaseRaceModelExclusions() {
    race_models::clearExclusions();
    race_models::exclusionGroups().release();
}
