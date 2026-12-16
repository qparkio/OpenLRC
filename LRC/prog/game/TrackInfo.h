#pragma once
#include "ScoreGameplayNative.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLocalizationBridge.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
const char* NativeRaceModeName(std::int32_t) noexcept; //004fd020, eleven names
std::int32_t DecodeNativeRaceMode(const char*) noexcept; //004ff5f8

// Full native TrackInfo0x90 and RaceMode0xb8 storage lives in the shared score
// types. These functions consume the same records as the scoring context.
NativeScoreRaceGroup* InitializeNativeTrack(NativeScoreRaceGroup&,
    NativeScoreRaceRegistry*, const foundation::DataBlock& definition,
    const foundation::DataBlock* defaults,
    const ScoreNativeTable<const foundation::DataBlock*>& modeDefinitions,
    std::int32_t gamePart); //004fd0f0
void DestroyNativeTrack(NativeScoreRaceGroup&, std::uint32_t flags); //004ff254/004ff64c
bool AllNativeTrackRacesOpened(const NativeScoreRaceGroup&) noexcept; //004ff42c

NativeScoreRace* InitializeNativeRace(NativeScoreRace&, NativeScoreRaceGroup*,
    const foundation::DataBlock&); //004fe4a4
void LoadNativeRaceSettings(NativeScoreRace&, const foundation::DataBlock&); //004fe9a4
void SaveNativeRaceSettings(const NativeScoreRace&, foundation::DataBlock&); //004fd040
void DestroyNativeRace(NativeScoreRace&, std::uint32_t flags); //004fce48/004fce28

void LoadNativeTrackModes(NativeScoreRaceGroup&, const foundation::DataBlock&,
    ScoreNativeTable<NativeScoreString>& usedReferences,
    const ScoreNativeTable<const foundation::DataBlock*>& modeDefinitions); //004fde88
void AppendNativeTrack(NativeScoreRaceRegistry&, const foundation::DataBlock*,
    std::int32_t gamePart, const NativeScoreString& name,
    const ScoreNativeTable<const foundation::DataBlock*>& modeDefinitions); //004ffe68
void LoadNativeTrackCatalog(NativeScoreRaceRegistry&, const foundation::DataBlock&); //004ffb3c
void ReplaceNativeTrackCatalog(NativeScoreRaceRegistry&, const foundation::DataBlock&,
    std::int32_t selectedTrack, std::int32_t selectedRace); //004ff7a8
std::uint32_t ReloadNativeTrackCatalog(NativeScoreRaceRegistry&); //0050057c/00500bb4
void DestroyNativeTrackCatalog(NativeScoreRaceRegistry&); //004ff678
std::int32_t NativeTrackIndex(const NativeScoreRaceRegistry&, const NativeScoreRaceGroup*) noexcept; //005001bc
void SelectNativeTrackByConfig(NativeScoreRaceRegistry&, const NativeScoreString&); //005001ec
void SelectNativeTrackByName(NativeScoreRaceRegistry&, const char*); //005002d0
NativeScoreRaceGroup* LastOpenedNativeTrack(const NativeScoreRaceRegistry&) noexcept; //00500364
bool FindNativeDrivingTest(NativeScoreRaceGroup*&, NativeScoreRace*&); //005003a4
void SelectNativePreviewTrack(NativeScoreRaceRegistry&, NativeScoreRaceGroup*) noexcept; //00500b5c

// The process-owner supplies the same registry and initialization word used by
// scoring/startup, and keeps them alive through the registered CRT destructor.
class GameTrackCatalogServices {
public:
    GameTrackCatalogServices(GameFoundationBridge&, GameLocalizationBridge&,
        NativeScoreRaceRegistry&, std::uint32_t& initializationWord00931f84,
        foundation::LifecycleExitRegistration);
    ~GameTrackCatalogServices();
    void Activate();
    void Deactivate() noexcept;
    static GameTrackCatalogServices& Required();
    NativeScoreRaceRegistry& Get(); //00500504, one-time ctor +004ff66c exit
    GameFoundationBridge& foundation;
    GameLocalizationBridge& localization;
private:
    NativeScoreRaceRegistry& registry_;
    std::uint32_t& initializationWord_;
    foundation::LifecycleExitRegistration exits_;
};
NativeScoreRaceRegistry& NativeTrackCatalog(); //00500504
}
