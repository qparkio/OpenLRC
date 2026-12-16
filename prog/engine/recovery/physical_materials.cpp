#include "physical_materials.h"
#include "foundation_legacy_numeric.h"

#include <algorithm>
#include <stdexcept>

namespace lrc::physics {
namespace {
bool SameName(const char* left, const char* right) noexcept {
    if (!left || !right) return left == right;
    // The original uses the CRT case-insensitive comparison in the C locale.
    while (*left || *right) {
        auto a = static_cast<unsigned char>(*left++);
        auto b = static_cast<unsigned char>(*right++);
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
        if (a != b) return false;
    }
    return true;
}
const foundation::DataBlock& Required(const foundation::DataBlock& parent, const char* name) {
    const auto* block = parent.GetBlockByName(name);
    if (!block) throw std::domain_error(std::string("Missing physical-material block: ") + name);
    return *block;
}
} // namespace

std::int32_t PhysicalMaterials::ClassCount() const noexcept { return static_cast<std::int32_t>(classes_.size()); }
std::int32_t PhysicalMaterials::FindMaterial(const char* name) const noexcept {
    if (name && *name)
        for (std::size_t i = 0; i < materials_.size(); ++i)
            if (SameName(name, materials_[i].name.c_str())) return static_cast<std::int32_t>(i);
    return 0;
}
const PhysicalMaterial& PhysicalMaterials::Material(std::int32_t id) const {
    if (id < 0) throw std::domain_error("Negative physical-material ID");
    if (materials_.empty()) throw std::out_of_range("Physical materials are not initialized");
    return materials_[static_cast<std::size_t>(id) < materials_.size() ? id : 0];
}
std::int32_t PhysicalMaterials::FindClass(const char* name) const noexcept {
    if (name && *name)
        for (std::size_t i = 0; i < classes_.size(); ++i)
            if (SameName(name, classes_[i].c_str())) return static_cast<std::int32_t>(i);
    return -1;
}
const char* PhysicalMaterials::ClassName(std::int32_t id) const noexcept {
    return id >= 0 && static_cast<std::size_t>(id) < classes_.size() ? classes_[id].c_str() : nullptr;
}
std::int32_t PhysicalMaterials::ClassPairId(std::int32_t first, std::int32_t second) const noexcept {
    return std::max(first, second) * ClassCount() + std::min(first, second);
}
std::int32_t PhysicalMaterials::PairId(std::int32_t firstMaterial, std::int32_t secondMaterial) const {
    // Native callers must supply valid material IDs; bounds checks are a host
    // safety boundary, not an alternate native fallback for this entry point.
    return ClassPairId(materials_.at(firstMaterial).classId, materials_.at(secondMaterial).classId);
}
const MaterialInteraction& PhysicalMaterials::Interaction(std::int32_t pairId) const {
    return interactions_.at(pairId);
}
const MaterialInteraction& PhysicalMaterials::Interaction(std::int32_t first, std::int32_t second) const {
    return Interaction(PairId(first, second));
}

void PhysicalMaterials::LoadMaterial(PhysicalMaterial& material, const foundation::DataBlock& block,
                                     const PhysicalMaterial& defaults) {
    const char* className = block.GetStr("bf_class");
    if (!className || !*className) material.classId = defaults.classId;
    else {
        auto id = FindClass(className);
        if (id < 0) { id = ClassCount(); classes_.emplace_back(className); }
        material.classId = id;
    }
    material.iak = block.GetReal("iak", defaults.iak);
    material.iwk = block.GetReal("iwk", defaults.iwk);
    material.rbk = block.GetReal("rbk", defaults.rbk);
    material.makesDamage = block.GetBool("mk_dmg", defaults.makesDamage);
    material.dontTrace = block.GetBool("dont_trace", defaults.dontTrace);
    material.clippable = block.GetBool("clippable", defaults.clippable);
    material.autoReset = block.GetReal("autoReset", defaults.autoReset);
    material.color = block.GetColor("color", defaults.color);
    material.damageScale = block.GetReal("damage_k", defaults.damageScale);
    material.disableControl = block.GetBool("disable_control", defaults.disableControl);
    material.shakeFactor = block.GetReal("shake_factor", defaults.shakeFactor);
    material.invisibleClipping = block.GetBool("invisible_clipping", defaults.invisibleClipping);
    material.physicalObjectsOnly = block.GetBool("phobj_only", defaults.physicalObjectsOnly);
    material.flyThroughClipping = block.GetBool("fly_through_clip", defaults.flyThroughClipping);
    material.stickFactor = block.GetReal("stick_k", defaults.stickFactor);
    material.lifeTime = block.GetReal("life_time", defaults.lifeTime);
    material.cameraCollision = block.GetBool("camera_collision", defaults.cameraCollision);
    material.physicsCollision = block.GetBool("physics_collision", defaults.physicsCollision);
    material.bulletsCollision = block.GetBool("bullets_collision", defaults.bulletsCollision);
    material.charactersCollision = block.GetBool("characters_collision", defaults.charactersCollision);
}

void PhysicalMaterials::LoadInteraction(MaterialInteraction& interaction, const foundation::DataBlock& block) {
    interaction.bounce = block.GetReal("bk", interaction.bounce);
    interaction.friction = block.GetReal("fk", interaction.friction);
    interaction.effects.clear(); // An override without matfx removes inherited effects.
    const auto key = block.FindName("matfx");
    for (auto index = block.FindNextParam(key); index >= 0; index = block.FindNextParam(key, index)) {
        const char* name = block.GetStr(index);
        const auto effect = std::find_if(effects_.begin(), effects_.end(), [name](const CollisionEffect& fx) {
            return name && *name && SameName(name, fx.name.c_str());
        });
        if (effect == effects_.end()) throw std::domain_error(std::string("Cannot find collision effect: ") + (name ? name : "<null>"));
        interaction.effects.push_back(static_cast<std::size_t>(effect - effects_.begin()));
    }
}

void PhysicalMaterials::Initialize(const foundation::DataBlock* document) {
    services_.ResetCollisionSounds();
    materials_.clear(); classes_.clear(); interactions_.clear(); effects_.clear();
    classes_.emplace_back("DefPhysMat");
    PhysicalMaterial defaults;
    if (!document) { materials_.push_back(defaults); return; }

    const auto* options = document->GetBlockByName("PhysMatOptions");
    const auto& materialBlocks = Required(*document, "PhysMats");
    const auto& defaultBlock = Required(materialBlocks, "__DefaultParams");
    LoadMaterial(defaults, defaultBlock, defaults);
    for (std::int32_t i = 0; i < materialBlocks.BlockCount(); ++i) {
        const auto* block = materialBlocks.GetBlock(i);
        if (block == &defaultBlock) continue;
        PhysicalMaterial material;
        material.id = static_cast<std::int32_t>(materials_.size());
        const char* name = block->BlockName();
        if (!name || !*name) throw std::domain_error("Empty physical-material name");
        material.name = name;
        LoadMaterial(material, *block, defaults);
        materials_.push_back(std::move(material));
    }
    if (const auto* effectBlocks = document->GetBlockByName("CollisionFX")) {
        static constexpr const char* typeNames[]{"Tires", "Dust", "Sparks", "Splash", "Trash"};
        for (std::int32_t i = 0; i < effectBlocks->BlockCount(); ++i) {
            const auto& block = *effectBlocks->GetBlock(i);
            std::int32_t type = -1;
            for (std::int32_t j = 0; j < 5; ++j) if (SameName(block.BlockName(), typeNames[j])) { type = j; break; }
            if (type < 0) throw std::domain_error("Unknown collision-effect type");
            const char* name = block.GetStr("name");
            if (!name) throw std::domain_error("Missing collision-effect name");
            CollisionEffect effect;
            effect.type = static_cast<CollisionEffectType>(type);
            effect.name = name;
            effect.parameters.Load(block);
            effects_.push_back(std::move(effect));
        }
    }

    const auto count = ClassCount();
    const auto tableSize = static_cast<std::size_t>(count) * count;
    interactions_.resize(tableSize);
    std::vector<bool> initialized(tableSize, false);
    if (const auto* defaultList = document->GetBlockByName("BfClassDefaultList")) {
        std::vector<MaterialInteraction> classDefaults(count);
        for (std::int32_t i = 0; i < defaultList->BlockCount(); ++i) {
            const auto& block = *defaultList->GetBlock(i);
            const auto classId = FindClass(block.BlockName());
            if (classId < 0) throw std::domain_error("Unknown class in BfClassDefaultList");
            auto& interaction = classDefaults[classId];
            interaction.id = 0;
            LoadInteraction(interaction, block);
        }
        for (std::int32_t first = 0; first < count; ++first) {
            const auto& left = classDefaults[first];
            for (std::int32_t second = 0; second < count; ++second) {
                const auto& right = classDefaults[second];
                auto& interaction = interactions_[first * count + second];
                interaction.id = ClassPairId(first, second);
                interaction.bounce = left.bounce * right.bounce;
                interaction.friction = left.friction * right.friction;
                for (auto effect : left.effects)
                    if (std::find(right.effects.begin(), right.effects.end(), effect) != right.effects.end())
                        interaction.effects.push_back(effect);
                if (left.id >= 0 && right.id >= 0) initialized[interaction.id] = true;
            }
        }
    }
    const auto& overrides = Required(*document, "InteractPropsList");
    std::vector<bool> explicitlySet(tableSize, false);
    for (std::int32_t i = 0; i < overrides.BlockCount(); ++i) {
        const auto& classBlock = *overrides.GetBlock(i);
        const auto first = FindClass(classBlock.BlockName());
        if (first < 0) throw std::domain_error("Unknown first interaction class");
        for (std::int32_t j = 0; j < classBlock.BlockCount(); ++j) {
            const auto& pairBlock = *classBlock.GetBlock(j);
            const auto second = FindClass(pairBlock.BlockName());
            if (second < 0) throw std::domain_error("Unknown second interaction class");
            const auto id = ClassPairId(first, second);
            if (explicitlySet[id]) throw std::domain_error("Interaction pair is defined more than once");
            explicitlySet[id] = initialized[id] = true;
            LoadInteraction(interactions_[id], pairBlock);
            interactions_[id].id = id;
        }
    }

    const auto fatalMode = options ? options->GetInt("fatalWhenNotInit", 0) : 0;
    std::vector<bool> selected(count, false);
    if (fatalMode == 2) {
        if (const auto* checking = options->GetBlockByName("ClassesForChecking")) {
            for (std::int32_t i = 0; i < checking->ParamCount(); ++i) {
                if (!SameName(checking->ParamName(i), "bf_class")) continue;
                const auto classId = FindClass(checking->GetStr(i));
                if (classId >= 0) selected[classId] = true;
            }
        }
    }
    if (fatalMode == 1 || fatalMode == 2)
        for (std::int32_t first = 0; first < count; ++first)
            for (std::int32_t second = first; second < count; ++second)
                if ((fatalMode == 1 || selected[first] || selected[second]) && !initialized[ClassPairId(first, second)])
                    throw std::domain_error("Physical-material interactions are not fully initialized");
    if (options && options->GetBool("dumpResults", false)) (void)BuildDebugDump();
}

std::string PhysicalMaterials::FormatInteraction(std::int32_t firstClass, std::int32_t secondClass,
                                               const MaterialInteraction& interaction) const {
    std::string result = "InteractProps(" + classes_.at(firstClass) + "<->" + classes_.at(secondClass) +
        ") id=" + std::to_string(interaction.id) + " bk=" + foundation::detail::LegacyFixedFour(interaction.bounce) +
        " fk=" + foundation::detail::LegacyFixedFour(interaction.friction);
    for (std::size_t i = 0; i < interaction.effects.size(); ++i)
        result += " fx" + std::to_string(i) + "='" + effects_.at(interaction.effects[i]).name + "'";
    return result;
}
std::vector<std::string> PhysicalMaterials::BuildDebugDump() const {
    std::vector<std::string> lines;
    for (const auto& effect : effects_) lines.push_back(effect.parameters.Dump());
    for (std::int32_t first = 0; first < ClassCount(); ++first)
        for (std::int32_t second = first; second < ClassCount(); ++second)
            lines.push_back(FormatInteraction(first, second, interactions_.at(ClassPairId(first, second))));
    return lines;
}

} // namespace lrc::physics
