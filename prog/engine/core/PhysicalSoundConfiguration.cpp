#include "PhysicalSoundConfiguration.h"
#include "recovery/foundation_ini.h"
#include "recovery/physical_materials.h"

namespace lrc::physics {
void IniPhysicalSoundConfiguration::SelectSection(const char* section) {
    reader_.SelectSection(section);
}
const char* IniPhysicalSoundConfiguration::GetString(const char* key, const char* fallback) {
    return reader_.GetString(key, fallback);
}
const char* IniPhysicalSoundConfiguration::MaterialClassName(int index) {
    return materials_.ClassName(index);
}
}
