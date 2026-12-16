#pragma once
#include "game/GamePlayer.h"

namespace lrc::game {
void BindLiftedInputNames(foundation::GlobalNameMap&);
void UnbindLiftedInputNames(foundation::GlobalNameMap&) noexcept;
void BindLiftedGlobalNames(foundation::GlobalNameMap& gameClasses,
    foundation::GlobalNameMap& devices);
void UnbindLiftedGlobalNames(foundation::GlobalNameMap& gameClasses,
    foundation::GlobalNameMap& devices) noexcept;
}
