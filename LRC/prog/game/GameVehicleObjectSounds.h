#pragma once
#include "ScoreGameplayNative.h"
#include "integration/GameAudioRuntime.h"

struct NativeVehicleObjectSound;
struct NativePhysicalMaterialSelector;
struct NativePhysicalMaterialControl;
namespace lrc::foundation { class IniReader; }
struct NativeVehicleObjectSoundMethods {
    void (__thiscall* destroy)(NativeVehicleObjectSound*, std::uint32_t); //00690cd0
};
struct NativeVehicleObjectSound {
    const NativeVehicleObjectSoundMethods* methods; //009f9d40, one slot
    NativePreferenceChannel* channel; //+04, owned playback channel
    std::uint8_t field08;
    std::uint8_t unknown09[3];
    float field0c;
    std::uint8_t looping;
    std::uint8_t unknown11[3];
    lrc::game::NativeAudioSound* sound; //+14, borrowed from the cache
};
struct NativeVehicleObjectSoundDefinition {
    NativeScoreString name;
    NativeScoreString path;
    std::uint8_t looping; //+20
    std::uint8_t pitch; //+21,00691f97
    std::uint8_t unknown22[2];
    lrc::game::NativeAudioSound* sound; //+24, cache owns it
    float field28;
    float minimumDistance, maximumDistance;
};
using NativeVehicleObjectSoundDefinitions = ScoreNativeTable<NativeVehicleObjectSoundDefinition>;

namespace lrc::game {
struct NativeVehicleObjectSoundState {
    NativeAudioSystem*& system; //00930b5c, same canonical audio system
    NativeVehicleObjectSoundDefinitions& definitions; //009a1358..009a1364
};
class GameVehicleObjectSounds {
public:
    GameVehicleObjectSounds(NativeVehicleObjectSoundState state, const GameAudioImports& imports)
        : state(state), imports(imports) {}
    ~GameVehicleObjectSounds();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleObjectSounds& Required();
    void LoadDefinitions(const char*); //00691a08, actual file/DataBlock owner
    void ClearDefinitions(); //006918ec/006924b8, releases cached FMOD Sounds
    NativeVehicleObjectSound* Load(const char*, std::uint8_t looping); //006921b0
    NativeVehicleObjectSoundState state;
    const GameAudioImports& imports;
};
NativeVehicleObjectSound* ConstructVehicleObjectSound(NativeVehicleObjectSound*,
    NativeVehicleObjectSoundDefinition*); //00691614
void DestroyVehicleObjectSound(NativeVehicleObjectSound*, std::uint32_t); //00690cd0/00690cf0
//Native playback bodies are owned by the physical runtime. Each entry keeps
//ECX as this and the observed stack convention, including the original
//isPlaying error-suppression and callback channel-identity behavior.
void __fastcall PlayVehicleObjectSound(NativeVehicleObjectSound*, void*, std::uint8_t paused); //00690d04 RET4
void __fastcall PlayVehicleObjectSound3D(NativeVehicleObjectSound*, void*, float volume,
    const NativeScoreVector* position, const NativeScoreVector* velocity); //00690e20 RET0c
void __fastcall SetVehicleObjectSoundPosition(NativeVehicleObjectSound*, void*, const NativeScoreVector*); //00690f90 RET4
void __fastcall SetVehicleObjectSoundVelocity(NativeVehicleObjectSound*, void*, const NativeScoreVector*); //00690fd4 RET4
void __fastcall SetVehicleObjectSoundVolume(NativeVehicleObjectSound*, void*, float); //00691018 RET4
std::uint8_t __fastcall IsVehicleObjectSoundPlaying(NativeVehicleObjectSound*); //006918a0
void __fastcall StopVehicleObjectSound(NativeVehicleObjectSound*); //00692698
void __fastcall SetVehicleAlarm(NativeScoreVehicle*, void*, std::uint8_t enabled); //00499bb8
bool VehicleAlarmPlaying(NativeScoreVehicle*);
NativeVehicleObjectSound* __fastcall SelectPhysicalMaterialSound(NativePhysicalMaterialSelector*,
    void*, std::int32_t classIndex, float volume, const NativeScoreVector* position,
    const NativeScoreVector* velocity, std::uint8_t exclusive); //00691640 RET14
void __fastcall StopPhysicalMaterialSounds(NativePhysicalMaterialSelector*); //006925d4
void ConfigurePhysicalMaterialSoundSelector(NativePhysicalMaterialSelector*,
    foundation::IniReader&, const char* section); //0069125c
void ConfigurePhysicalMaterialControlSounds(NativePhysicalMaterialControl*,
    std::uint8_t enabled); //004a22c0
}
static_assert(sizeof(NativeVehicleObjectSound) == 0x18);
static_assert(offsetof(NativeVehicleObjectSound, channel) == 0x04);
static_assert(offsetof(NativeVehicleObjectSound, sound) == 0x14);
static_assert(sizeof(NativeVehicleObjectSoundDefinition) == 0x34);
static_assert(offsetof(NativeVehicleObjectSoundDefinition, looping) == 0x20);
static_assert(offsetof(NativeVehicleObjectSoundDefinition, pitch) == 0x21);
static_assert(offsetof(NativeVehicleObjectSoundDefinition, sound) == 0x24);
