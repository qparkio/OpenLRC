#include "GameShopLua.h"
#include "game/GameCareer.h"
#include "game/GameCarPlayerPaths.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game::GameShopLua {
int shop_setShopUpdateMinimap(lua_State* state) { //005297b8
    const bool enabled = lua_toboolean(state, 1) != 0;
    if (CurrentGameCarPlayerPaths()) ClearGameCarPlayerPaths();
    if (!enabled) return 0;
    //00931ee4+1c is the current career race. The path name is its layout
    //String at+0c, not a path member of the track catalog.
    if (!NativeCareerOwner()->currentRace) return 0;
    auto* race = NativeTrackCatalog().getCurrentRace();
    const auto mode = race ? NativeTrackCatalog().getCurrentRace()->mode : 0;
    const auto requested = mode == 7 ? lrc_score_players::PlayerCount() : 1;
    const auto& layout = NativeCareerOwner()->currentRace->layout;
    const char* filename = layout.characters && layout.count > 0 ? layout.characters : "";
    LoadGameCarPlayerPaths(filename, requested, mode);
    return 0;
}
}
