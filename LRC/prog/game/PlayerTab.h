#pragma once
#include "ScoreGameplayNative.h"

namespace lrc::game {
struct NativePilotDefinition {
    NativeScoreString shop;   // +00
    NativeScoreString car;    // +10
    NativeScoreString suffix; // +20
    std::int32_t experience[3]; // +30, XP sport/aggressive/extreme
    float stylePreference[3];  // +3c
    std::uint32_t guiColor;     // +48
};

extern ScoreNativeTable<NativePilotDefinition> pilotDefinitions; // 00931cd0
extern std::uint32_t defaultPilotGuiColor; // 00931d30
// Real placement globals. Startup/level loading writes them; these accessors
// copy their raw words, with no invented origin or identity defaults.
extern NativeScoreVector playerPlacement;       // 00931d34
extern NativeScoreVector playerTracksPlacement; //00931d40
extern NativeScoreVector playerAdsPlacement;    //00931d4c
extern NativeScoreVector playerPlacementAngles; // 00931d58
extern NativeScoreVector playerTracksAngles;    //00931d64
extern NativeScoreVector playerAdsAngles;       //00931d70
extern NativeScoreVector garagePlacement;       // 00931d7c
extern NativeScoreVector garagePlacementAngles; // 00931d88

void LoadPilotDefinitions(); // 004dd900
void __fastcall ConfigurePlayerShopPlacements(foundation::IniReader&); //004dd5e8
std::int32_t PilotDefinitionCount() noexcept; // 004dae10
const char* __fastcall PilotSuffix(std::int32_t); //004dd1e8, unchecked native index
std::int32_t __fastcall PilotExperience(std::int32_t, std::int32_t); //004dd210
const char* __fastcall PilotResourceName(std::int32_t, std::uint8_t shop); // 004dd27c
std::uint32_t* __fastcall PilotGuiColor(std::uint32_t*, std::int32_t); // 004dd240
void __fastcall PlayerPlacement(NativeScoreVector*, NativeScoreVector*); // 004dd2b8
void __fastcall GaragePlacement(NativeScoreVector*, NativeScoreVector*); // 004dd2e8
}

namespace lrc_score_players {
extern std::int32_t selectedPlayerIndex; // 0092aa04
extern std::uint8_t playersPrepared;     // 00931ce0

std::int32_t PlayerCount() noexcept; // 004dad24
NativeScorePlayer* __fastcall PlayerAt(std::int32_t) noexcept; // 004dad2c
void __fastcall SelectPlayer(std::int32_t); //004dad38, selects the player object/active slot
std::int32_t SelectedCharacter() noexcept; // 004dad80
void __fastcall ChangeSelectedCharacter(std::int32_t); // 004dad90
void __fastcall BindLiveCar(NativeScorePlayer*, NativeScoreModifierOwner*); // 004dae18
bool __fastcall CreatePlayer(std::int32_t, const char* config); // 004dae3c
bool __fastcall RemovePlayer(std::int32_t); // 004db038
void ClearPlayers(); // 004db090
void PreparePlayers(); // 004de710
bool __fastcall SavePlayerTableProfile(lrc::foundation::DataBlock*); //004db11c
bool __fastcall LoadPlayerTableProfile(const lrc::foundation::DataBlock*); //004db148

// Startup composition helper for the existing native Tab constructors. This
// does not destroy or replace the current registry.
void BindPlayerTableAllocators(NativeScoreAllocator* players, NativeScoreAllocator* pilots) noexcept;
}

static_assert(sizeof(lrc::game::NativePilotDefinition) == 0x4c);
static_assert(offsetof(lrc::game::NativePilotDefinition, stylePreference) == 0x3c);
