#include "GamePhysicalMaterialViews.h"
#include "recovery/physical_materials.h"
#include <cstring>
#include <vector>

namespace lrc::game {
namespace {
template<class T> void copyBits(T& to,const T& from) noexcept {
    std::memcpy(&to,&from,sizeof(T));
}
// This is a borrowed read header: capacity/count describe accessible bytes,
// including NUL; no native allocator owns the semantic std::string storage.
NativeScoreString stringView(const std::string& value) noexcept {
    const auto size=static_cast<std::int32_t>(value.size()+1);
    return {size,size,const_cast<char*>(value.c_str()),nullptr};
}
struct EffectProjection {
    NativePhysicalCollisionEffect native;
    std::vector<NativePhysicalSimpleParam> parameters;
};
struct InteractionProjection {
    NativePhysicalMaterialInteraction native;
    std::vector<const NativePhysicalCollisionEffect*> effects;
};
template<class T> T& slot(std::vector<std::unique_ptr<T>>& records,std::size_t index) {
    if(records.size()<=index)records.resize(index+1);
    if(!records[index])records[index]=std::unique_ptr<T>(new T);
    return *records[index];
}
}

struct GamePhysicalMaterialViews::State {
    explicit State(physics::PhysicalMaterials& value):owner(value) {}
    physics::PhysicalMaterials& owner;
    std::vector<std::unique_ptr<NativePhysicalMaterial>> materials;
    std::vector<std::unique_ptr<EffectProjection>> effects;
    std::vector<std::unique_ptr<InteractionProjection>> interactions;

    const NativePhysicalCollisionEffect* Effect(std::size_t index) {
        const auto& source=owner.Effects().at(index);
        auto& view=slot(effects,index);
        view.native.name=stringView(source.name);
        view.native.type=static_cast<std::int32_t>(source.type);
        const auto& parameters=source.parameters.Entries();
        view.parameters.resize(parameters.size());
        for(std::size_t at=0;at<parameters.size();++at) {
            const auto& entry=parameters[at];
            auto& target=view.parameters[at];
            target.key=entry.key;
            target.type=static_cast<std::int32_t>(entry.type);
            std::memcpy(target.value,entry.value.data(),12);
            if(entry.type==foundation::ParamType::String) {
                // Preserve native string-pointer-as-number reads. The Engine
                // semantic GetReal rejects them; the ABI reader below reads
                // these actual borrowed address bits without checking the tag.
                const char* text=entry.text?entry.text->c_str():nullptr;
                static_assert(sizeof(text)==4);
                std::memcpy(target.value,&text,4);
            }
        }
        view.native.parameters={static_cast<std::int32_t>(view.parameters.capacity()),
            static_cast<std::int32_t>(view.parameters.size()),view.parameters.data(),nullptr};
        return &view.native;
    }
};

GamePhysicalMaterialViews::GamePhysicalMaterialViews(physics::PhysicalMaterials& owner)
    :state_(new State(owner)) {}
GamePhysicalMaterialViews::~GamePhysicalMaterialViews()=default;
void GamePhysicalMaterialViews::Invalidate() noexcept {
    state_->interactions.clear();state_->effects.clear();state_->materials.clear();
}
physics::PhysicalMaterials& GamePhysicalMaterialViews::Owner() const noexcept {return state_->owner;}
std::int32_t GamePhysicalMaterialViews::MaterialCount() const noexcept {
    return static_cast<std::int32_t>(state_->owner.Materials().size());
}
std::int32_t GamePhysicalMaterialViews::ClassCount() const noexcept {return state_->owner.ClassCount();}
std::int32_t GamePhysicalMaterialViews::FindMaterial(const char* name) const noexcept {
    return state_->owner.FindMaterial(name);
}
std::int32_t GamePhysicalMaterialViews::PairId(std::int32_t first,std::int32_t second) const {
    return state_->owner.PairId(first,second);
}
const NativePhysicalMaterial* GamePhysicalMaterialViews::Material(std::int32_t index) {
    // Original nonnegative out-of-range ID returns the first record. An empty
    // original table has a null entries pointer; do not manufacture a default.
    if(MaterialCount()==0)return nullptr;
    const auto& source=state_->owner.Material(index); // validates negative IDs
    const auto at=static_cast<std::size_t>(index>=0 && index<MaterialCount()?index:0);
    auto& view=slot(state_->materials,at);
    view.id=source.id;view.classId=source.classId;view.name=stringView(source.name);
    copyBits(view.iak,source.iak);copyBits(view.iwk,source.iwk);
    copyBits(view.rbk,source.rbk);copyBits(view.shakeFactor,source.shakeFactor);
    view.makesDamage=source.makesDamage;view.dontTrace=source.dontTrace;view.clippable=source.clippable;
    copyBits(view.autoReset,source.autoReset);
    view.disableControl=source.disableControl;view.invisibleClipping=source.invisibleClipping;
    view.physicalObjectsOnly=source.physicalObjectsOnly;copyBits(view.color,source.color);
    copyBits(view.damageScale,source.damageScale);view.flyThroughClipping=source.flyThroughClipping;
    copyBits(view.stickFactor,source.stickFactor);copyBits(view.lifeTime,source.lifeTime);
    view.cameraCollision=source.cameraCollision;view.physicsCollision=source.physicsCollision;
    view.bulletsCollision=source.bulletsCollision;view.charactersCollision=source.charactersCollision;
    // Native constructors/copies do not initialize these padding bytes. This
    // projection does not assign guessed values to unknown2b/33/3d either.
    return &view;
}
const NativePhysicalMaterialInteraction* GamePhysicalMaterialViews::Interaction(std::int32_t index) {
    const auto& source=state_->owner.Interaction(index);
    auto& view=slot(state_->interactions,static_cast<std::size_t>(index));
    view.native.id=source.id;
    copyBits(view.native.bounce,source.bounce);copyBits(view.native.friction,source.friction);
    view.effects.resize(source.effects.size());
    for(std::size_t at=0;at<source.effects.size();++at)
        view.effects[at]=state_->Effect(source.effects[at]);
    view.native.effects={static_cast<std::int32_t>(view.effects.capacity()),
        static_cast<std::int32_t>(view.effects.size()),view.effects.data(),nullptr};
    return &view.native;
}
const NativePhysicalMaterialInteraction* GamePhysicalMaterialViews::Interaction(
    std::int32_t first,std::int32_t second) {
    return Interaction(PairId(first,second));
}
}

namespace lrc::game {
namespace {
// Values are stored as bytes. Copy the first matching four-byte payload
// without alignment assumptions or conversion through the type tag.
template<class T> T lookup(const NativePhysicalSimpleParams& params, std::uint32_t key, T fallback) {
    static_assert(sizeof(T) == 4);
    for (std::int32_t i = 0; i < params.count; ++i) {
        if (params.entries[i].key == key) {
            T result;
            std::memcpy(&result, params.entries[i].value, sizeof(result));
            return result;
        }
    }
    return fallback;
}
}

float __fastcall ReadPhysicalSimpleParamReal(const NativePhysicalSimpleParams* params, void*,
    std::uint32_t key, float fallback) {
    return lookup(*params, key, fallback);
}
std::int32_t __fastcall ReadPhysicalSimpleParamInt(const NativePhysicalSimpleParams* params, void*,
    std::uint32_t key, std::int32_t fallback) {
    return lookup(*params, key, fallback);
}
foundation::Color32* __fastcall ReadPhysicalSimpleParamColor(const NativePhysicalSimpleParams* params, void*,
    foundation::Color32* output, std::uint32_t key, foundation::Color32 fallback) {
    *output = lookup(*params, key, fallback);
    return output;
}
}
