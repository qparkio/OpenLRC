#pragma once

#include "GameIniFiles.h"
#include <cstdint>

namespace lrc::game {

// Native 004e1b38 stores these values at mode-owner +08. This is the startup
// selection, not the owner's current state (+04 starts at -1).
enum class StartupMode : std::int32_t {
    MainMenu = 0,
    Game = 1,
    NewGame = 2,
    Continue = 3,
};

// Each native consumer constructs its own reader at its own point in time.
// 00797bd8 constructs/loads it; LoadFileAndSelect is 00797d20. A false result
// does not abort those callers: their Get* operations still supply defaults.
bool LoadSettingsSection(foundation::IniReader& reader, GameIniFiles& files,
                         const char* section);

// These readers require the indicated section already selected. They retain
// Foundation INI parsing and do not create a process-wide settings snapshot.

// [sound], FmodRestartProc::startup 004352b4. Read hardware mode only after
// successful EventSystem_Create, as in 00435359..00435378. The result is the
// sound-creation mode at 0092a658, not EventSystem::init flags or channel count.
bool ReadSoundEnabled(const foundation::IniReader& reader);
std::uint32_t ReadSoundHardwareMode(const foundation::IniReader& reader);

// [general], scene restart 00435740 and initial scene load 00437450. Borrowed
// strings remain valid only while the reader is unchanged. Missing scene is
// nullptr: startup copies an empty string, whereas restart forwards nullptr.
const char* ReadSceneName(const foundation::IniReader& reader);

// [general], singleton-mode creation 004e1b38. Missing key supplies MainMenu;
// a present empty/unknown value selects Game. The caller owns native String
// copying: DecodeStartupMode(nullptr) also models its failed/empty storage.
const char* ReadStartupModeName(const foundation::IniReader& reader);
StartupMode DecodeStartupMode(const char* ownedName) noexcept;

// [graphics], car resource loader 004035d8. Only exactly zero sets 00932a60
// during its resource call; the owner resets that flag afterwards.
std::int32_t ReadCarDetail(const foundation::IniReader& reader);

// [graphics], PaintableTexture 0041ef1c. Invoke only when the live-instance
// counter changes 0->1; query cartexquality only for an eligible car texture.
// Missing car_dxt preserves the owner's current 0092a600, including on a later
// first instance. Copy construction/re-upload do not reread these settings.
bool ReadLowCarTexture(const foundation::IniReader& reader);
bool ReadCarDxt(const foundation::IniReader& reader, bool current);

} // namespace lrc::game
