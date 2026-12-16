#pragma once
#include "PhysicalSounds.h"

namespace lrc::foundation { class IniReader; }
namespace lrc::physics {
class PhysicalMaterials;

// Connects the recovered services used by PhysicalSoundGroup::Load. The reader
// and material table must outlive this non-owning adapter and each Load call.
class IniPhysicalSoundConfiguration final : public PhysicalSoundConfiguration {
public:
    IniPhysicalSoundConfiguration(foundation::IniReader& reader, const PhysicalMaterials& materials)
        : reader_(reader), materials_(materials) {}
    void SelectSection(const char*) override;
    const char* GetString(const char* key, const char* fallback) override;
    const char* MaterialClassName(int index) override;
private:
    foundation::IniReader& reader_;
    const PhysicalMaterials& materials_;
};
}
