// Win32 virtual methods and their private callees. The hex suffixes keep
// the native call sites traceable. MSVC resolves all code and data symbols.
extern "C" {
void lrcExp_004492a0();
void lrcExp_006934bc();
void lrcExp_006a8f60();
void* lrcVt_009c4640[8] = {};
void* lrcVt_009c4660[8] = {};
void* lrcVt_009c4680[8] = {};
void* lrcVt_009c46a0[8] = {};
void* lrcVt_009c46c0[8] = {};
void* lrcVt_009c46e0[8] = {};
void* lrcVt_009c4700[8] = {};
void* lrcVt_009c4720[8] = {};
void* lrcVt_009c4870[8] = {};
void* lrcVt_009c4890[8] = {};
void* lrcVt_009c4b28[8] = {};
void* lrcVt_009c4f00[8] = {};
void* lrcVt_009c4f40[8] = {};
void* lrcVt_009c4f60[8] = {};
void* lrcVt_009c4f80[8] = {};
void* lrcVt_009c4fa0[8] = {};
void* lrcVt_009c4fc0[8] = {};
void* lrcVt_009c4fe0[8] = {};
void* lrcVt_009c5b00[15] = {};
void* lrcVt_009c5b3c[3] = {};
void* lrcVt_009c5b48[3] = {};
void* lrcVt_009c5b54[8] = {};
void* lrcVt_009e7ee0[32] = {};
void* lrcVt_009ec560[32] = {};
void* lrcVt_00a21e60[11] = {};
void* lrcVt_00a21e8c[11] = {};
void* lrcVt_00a21eb8[11] = {};
void* lrcVt_00a21ee4[14] = {};
void* lrcVt_00a22820[8] = {};
void* lrcVt_00a22840[8] = {};
void* lrcVt_00a22bb8[14] = {};
}
#include "RaceStateCallbacks.h"
#include "RaceTiler.h"
#include "RaceMeshResources.h"
#include "RaceSceneModels.h"
#include "RaceMeshStreams.h"
#include "RaceMeshChannels.h"
#include "RaceCameraMotion.h"
#include "RaceWidgetEvents.h"
#include "RaceActorCallbacks.h"
#include "RaceNetworkSession.h"
#include "RaceTextureLifetime.h"
#include "RaceRoadLoading.h"
#include "RaceEventHub.h"
#include "RaceFolderSelector.h"
#include "RaceWidgetProperties.h"
#include "RaceCameraState.h"
#include "RaceFinish.h"
#include "RaceResourceCleanup.h"
#include "RaceModelReader.h"
#include "RaceModelSceneInput.h"
#include "RaceSkinBuilder.h"
#include "RaceModelSubmission.h"
#include "RaceModelRay.h"
#include "RaceCameraSettings.h"
#include "RaceCameraAim.h"
#include "RaceCarConfiguration.h"
#include "RaceTrafficFactory.h"
#include "RaceTrafficController.h"
#include "RaceStartingGrid.h"
#include "RaceDirect.h"
#include "RaceShortcuts.h"
#include "RaceRoadDebug.h"
#include "RaceTilerDrawing.h"
using lrc::game::ai_strategy::strategyReleaseSharedFlag;
using lrc::game::ai_strategy::strategySharedFlagFree;
