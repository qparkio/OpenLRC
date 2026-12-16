#pragma once
#include "ScoreNativeStorage.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeSavedProfileRecord {
    NativeScoreProfileBlock* block; //+00, owning opaque semantic bridge handle
    NativeScoreString filename;    //+04
    NativeScoreString name;        //+14
    std::uint8_t isNew;            //+24
    std::uint8_t loaded;           //+25
    std::uint8_t unknown26[2];
    void Initialize(const char*);  //00500bc0
    void Destroy(std::uint32_t);   //00500d94/00501608
    bool Load();                  //00500e48
    bool Save();                  //00500fe4
    void Reset();                 //005010b4, clears loaded block only
    bool LoadPlayer();            //0050114c
    bool SavePlayer();            //0050139c
    void SetName(const char*);     //005014e4
    std::uint8_t IsNew() const noexcept;  //005015a0, returns raw AL
    void SetNew(std::uint8_t) noexcept; //005015a8
};
struct NativeSavedProfiles {
    ScoreNativeTable<NativeSavedProfileRecord*> records; //+00
    NativeSavedProfileRecord* selected; //+10
    NativeScoreString directory;        //+14
    std::uint8_t enabled;               //+24
    std::uint8_t unknown25[3];
    void Initialize();                  //00501750
    void Clear();                       //005016c8
    void Destroy();                     //00501634
    bool Reload(const char*);           //00501860
    void LoadExtension(const char*);    //00501b54
    std::int32_t FindFilename(const char*) const; //00502224, normalized filename comparison
    std::int32_t Find(const char*) const; //0050228c
    NativeSavedProfileRecord* Current() const noexcept; //005022f4
    NativeSavedProfileRecord* At(std::int32_t) const noexcept; //005026ec
    NativeSavedProfileRecord* Create(const char*, std::uint8_t select); //005022f8
    bool Select(std::int32_t);           //00502718
    bool Save(std::uint8_t networkOnly); //00502910
    bool Remove(std::int32_t);           //00502b58
    void SetEnabled(std::uint8_t) noexcept; //00502d48
    std::int32_t SelectedIndex() const noexcept; //00502d68
};
//00437ed4 initializes both fields of the separate process session owner.
struct NativeSavedProfileSession {
    NativeScoreString last; //00930bb8
    std::uint8_t logConnect; //00930bc8
    std::uint8_t unknown11[3];
};

// Required typed consumers of saved data. Their bodies belong to the career,
// radio, joystick and network owners, never to the profile file manager.
void LoadSavedCareer(const foundation::DataBlock&); //004e367c,00931ee4
void SaveSavedCareer(foundation::DataBlock&);       //004e3468
void LoadSavedRadio(const foundation::DataBlock&); //00411fb0
void SaveSavedRadio(foundation::DataBlock&);       //0041202c
void LoadSavedJoystick(const foundation::DataBlock&); //0040947c
void SaveSavedJoystick(foundation::DataBlock&);       //00409af8
bool SavedProfileNetworkActive();                 //0053ea18
void SaveNetworkProfilePlayer(NativeScorePlayer*); //0053ea2c
void SaveMultiplayerGarageCars();                 //00502d94

class GameSavedProfileServices {
public:
    GameSavedProfileServices(GameFoundationBridge&, NativeSavedProfiles&,
        std::uint32_t& ownerGuard, NativeSavedProfileSession&, std::uint32_t& sessionGuard,
        std::int32_t& argumentCount, const char**& arguments,
        foundation::LifecycleExitRegistration) noexcept;
    ~GameSavedProfileServices();
    void Activate();
    void Deactivate() noexcept;
    static GameSavedProfileServices& Required();
    NativeSavedProfiles& Get(); //00501720
    NativeSavedProfileSession& Session(); //00437ea4
    GameFoundationBridge& foundation;
    std::int32_t& argumentCount; //009a11fc
    const char**& arguments;    //009a1200
private:
    NativeSavedProfiles& owner_;
    std::uint32_t& ownerGuard_;
    NativeSavedProfileSession& session_;
    std::uint32_t& sessionGuard_;
    foundation::LifecycleExitRegistration exits_;
};
NativeSavedProfiles& NativeSavedProfileOwner(); //00501720
NativeSavedProfileSession& NativeSavedSession(); //00437ea4
}

static_assert(sizeof(lrc::game::NativeSavedProfileRecord) == 0x28);
static_assert(offsetof(lrc::game::NativeSavedProfileRecord, name) == 0x14);
static_assert(offsetof(lrc::game::NativeSavedProfileRecord, loaded) == 0x25);
static_assert(sizeof(lrc::game::NativeSavedProfiles) == 0x28);
static_assert(offsetof(lrc::game::NativeSavedProfiles, selected) == 0x10);
static_assert(offsetof(lrc::game::NativeSavedProfiles, enabled) == 0x24);
static_assert(sizeof(lrc::game::NativeSavedProfileSession) == 0x14);
