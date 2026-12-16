#pragma once
#include "GameAudioRuntime.h"
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation_datablock.h"

namespace lrc::game {
struct NativeRadioStation {
    NativeScoreString name; //+00
    std::uint8_t ordered, showPopups, untouched12[2];
    ScoreNativeTable<NativeScoreString> tracks; //+14..23
};
struct GameRadioState {
    std::int32_t& favoriteStation; //00930250
    ScoreNativeTable<NativeRadioStation>& stations; //00930254
    std::uint8_t& enabled;         //00930264
    NativeAudioSound*& sound;     //00930278
    NativePreferenceChannel*& channel; //0093027c, shared with UserPrefs
    std::uint8_t& musicEnabled;   //0092a578
    std::uint8_t& initialized;    //00930268
    std::int32_t& currentSong;    //0093026c
    std::uint32_t& word270;       //00930270, initializer writes0
    std::uint32_t& word274;       //00930274, initializer writes1
    std::uint32_t& randomSeed;    //0092d8f4, same Engine random state
    NativeAudioSystem*& audioSystem; //00930b5c
    std::uint32_t& soundCreationMode; //0092a658
};
class GameRadioProfileServices {
public:
    GameRadioProfileServices(GameRadioState state, const GameAudioImports& audio) noexcept
        : state(state), audio(audio) {}
    ~GameRadioProfileServices();
    void Activate();
    void Deactivate() noexcept;
    static GameRadioProfileServices& Required();
    GameRadioState state;
    const GameAudioImports& audio;
};
void LoadSavedRadio(const foundation::DataBlock&); //00411fb0
void SaveSavedRadio(foundation::DataBlock&);       //0041202c
void StopRadioPlayback();                         //004145a4
void StopGameRadio();                             //00412070
void InitializeGameRadio();                       //00412f80, registers004130f0
void __fastcall ReleaseGameRadioStationTable(ScoreNativeTable<NativeRadioStation>&); //00412fc0,ECX
void ReleaseGameRadioStationTableAtExit();          //004130f0
void __fastcall StartGameRadio(std::uint8_t suppress); //00413710
void UpdateGameRadio();                            //00412080
void __fastcall PlayCurrentGameRadioSong(std::uint8_t randomPosition); //00412160
void StartRandomGameRadioSong();                    //00412e7c
void __fastcall GameRadioAction(std::int32_t action); //00412d64
void __fastcall ShowGameRadioSongPopup(NativeAudioSound*, const char* path); //00412534
NativeScoreString* __fastcall ConvertGameRadioTagToAnsi(NativeScoreString*, const char*); //00412c58
}
static_assert(sizeof(lrc::game::NativeRadioStation) == 0x24);
static_assert(offsetof(lrc::game::NativeRadioStation, tracks) == 0x14);
