#pragma once
#include "GameApplicationSceneLoading.h"

namespace lrc::game {
// Static scene files used by sectors, track cameras and placement scripts.
// The returned root owns its children, strings and mesh arrays.
NativeGameSectorNode* ReadStaticScene(foundation::ByteInput&, std::int32_t size);
void ReleaseStaticScene(NativeGameSectorNode*) noexcept;
}
