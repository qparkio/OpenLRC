#pragma once

namespace lrc::game {
//The race dialog has its own Lua state and native widget record. These are
//released before the canonical GUI container and its semantic owners die.
void ReleaseGameRaceGuiDialog();
}
