#include "GameProcessTunerResources.h"
#include "GameProcessFoundation.h"
#include "GameProcessCarModelVisual.h"
#include "GameActorEngine.h"
#include "game/GameTrackStorage.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace {
constexpr std::uint32_t tunerClassId = 0x13bc4dbeu; //0055b4a4

void requireAllocator(NativeScoreAllocator& memory) {
    if (!memory.methods || !memory.methods->allocate || !memory.methods->reallocate ||
        !memory.methods->blockSize || !memory.methods->release)
        throw std::logic_error("PaintModelTuner requires live native allocator methods");
}
void initializeString(NativeScoreString& text, NativeScoreAllocator& strings) noexcept {
    text = {0, 0, nullptr, &strings};
}
void assignString(NativeScoreString& text, const char* value) {
    value = value ? value : "";
    const auto bytes = std::strlen(value) + 1;
    if (bytes > std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw resources::ResourceError("PaintModelTuner string exceeds native storage");
    if (text.capacity < std::int32_t(bytes)) {
        auto* next = static_cast<char*>(text.allocator->methods->reallocate(
            text.allocator, text.characters, std::uint32_t(bytes)));
        if (!next) throw std::bad_alloc();
        text.characters = next;
        text.capacity = text.allocator->methods->blockSize(text.allocator, next);
        if (text.capacity < std::int32_t(bytes))
            throw resources::ResourceError("PaintModelTuner string allocation is undersized");
    }
    std::memcpy(text.characters, value, bytes);
    text.count = std::int32_t(bytes);
}
template<class T> void reserve(ScoreNativeTable<T>& table, std::int32_t count) {
    if (count < 0 || std::uint64_t(std::uint32_t(count)) * sizeof(T) > UINT32_MAX)
        throw resources::ResourceError("PaintModelTuner table size exceeds native storage");
    if (count <= table.capacity) return;
    auto* next = static_cast<T*>(table.allocator->methods->reallocate(
        table.allocator, table.entries, std::uint32_t(count) * sizeof(T)));
    if (!next) throw std::bad_alloc();
    table.entries = next;
    table.capacity = table.allocator->methods->blockSize(table.allocator, next) / sizeof(T);
    if (table.capacity < count)
        throw resources::ResourceError("PaintModelTuner table allocation is undersized");
}
template<class T> T& appendEmpty(ScoreNativeTable<T>& table) {
    const auto next = std::uint64_t(std::uint32_t(table.count)) + 1;
    if (next > std::uint64_t(std::numeric_limits<std::int32_t>::max()))
        throw resources::ResourceError("PaintModelTuner table count overflows");
    // The native append uses growth 8; a fresh slot has no retained owners.
    if (next > std::uint32_t(table.capacity)) {
        const auto capacity = std::max(next, std::uint64_t(std::uint32_t(table.capacity)) + 8);
        if (capacity > std::uint64_t(std::numeric_limits<std::int32_t>::max())) throw std::bad_alloc();
        reserve(table, std::int32_t(capacity));
    }
    auto& value = table.entries[table.count++];
    std::memset(&value, 0, sizeof value);
    return value;
}

// Preserve typed values, duplicate parameters and child order through the
// already recovered binary DataBlock reader/writer, without native overlays.
struct BlockBytes final : foundation::ByteOutput, foundation::ByteInput {
    std::vector<unsigned char> data;
    std::size_t cursor = 0;
    void Write(const void* source, std::int32_t bytes) override {
        if (bytes < 0) throw resources::ResourceError("Invalid tuner DataBlock copy write");
        const auto* start = static_cast<const unsigned char*>(source);
        data.insert(data.end(), start, start + bytes);
    }
    void Read(void* output, std::int32_t bytes) override {
        if (bytes < 0 || std::size_t(bytes) > data.size() - cursor)
            throw resources::ResourceError("Invalid tuner DataBlock copy read");
        if (bytes) std::memcpy(output, data.data() + cursor, bytes);
        cursor += bytes;
    }
};
foundation::DataBlock* copyProperties(const foundation::DataBlock* source) {
    auto result = std::make_unique<foundation::DataBlock>();
    if (source) {
        BlockBytes bytes;
        source->SaveBinary(bytes);
        result->LoadBinary(bytes);
    }
    return result.release();
}
void destroyParameters(NativeTunerProperty& property) {
    for (std::int32_t i = 0; i < property.parameters.count; ++i)
        track_storage::Release(property.parameters.entries[i].name);
    property.parameters.release();
}
void readParameters(NativeTunerProperty& property, const foundation::DataBlock& source,
    NativeScoreAllocator& strings) { //00552ab8, reused by00553130/00553b40
    for (std::int32_t i = 0; i < source.ParamCount(); ++i) {
        if (source.GetParamType(i) != foundation::ParamType::Point2) continue;
        const auto value = source.GetPoint2(i);
        if (value.x == 1.0f && value.y == 0.0f) continue;
        auto& parameter = appendEmpty(property.parameters);
        initializeString(parameter.name, strings);
        parameter.multiplier = value.x;
        parameter.addend = value.y;
        parameter.parameterIndex = -1; //deferred until the real model bind stage
        assignString(parameter.name, source.ParamName(i));
    }
}
//00552FD0/00553020: FCOM against zero, JE includes unordered.
bool zeroOrUnordered(float value) {
    return !(value > 0 || value < 0);
}
void applyDelta(NativeVehicleDamageParameter& target, float multiplier, float addend) {
    // Add the modifier relative to the original rating, not the current one.
    const double original = target.original;
    const double adjusted = double(addend) + *target.destination;
    *target.destination = float(multiplier * original + adjusted - original);
}
std::uint32_t __fastcall applyBaseProperty(NativeTunerProperty* property, void*,
    ScoreNativeTable<NativeVehicleDamageParameter>* targets) { //00552F68
    if(!property||!targets)throw resources::ResourceError("Missing original tuner physical parameter table");
    for(std::int32_t i=0;i<property->parameters.count;++i) {
        auto& modifier=property->parameters.entries[i];
        if(modifier.parameterIndex==-1) {
            for(std::int32_t at=0;at<targets->count;++at)
                if(!std::strcmp(track_storage::Text(modifier.name),targets->entries[at].name)) {
                    modifier.parameterIndex=at;break;
                }
        }
        if(modifier.parameterIndex==-1)continue; //unknown name stays deferred
        if(modifier.parameterIndex<0||modifier.parameterIndex>=targets->count)
            throw resources::ResourceError("Original tuner physical parameter cache no longer matches its table");
        auto& target=targets->entries[modifier.parameterIndex];
        if(target.assigned)return 0; //native stops without rolling back prior deltas
        if(!target.destination)throw resources::ResourceError("Original tuner physical parameter has no destination");
        if(zeroOrUnordered(modifier.multiplier)) {
            target.assigned=1;
            std::memcpy(target.destination,&modifier.addend,4);
        }else applyDelta(target,modifier.multiplier,modifier.addend);
    }
    return 1;
}
void __fastcall readBaseProperty(NativeTunerProperty* property, void*, const foundation::DataBlock* source) {
    if (!source) throw resources::ResourceError("Missing PaintModelTuner property DataBlock");
    // Public load methods may be used later by the model owner. Its captured
    // string allocator is supplied by existing names or the active foundation.
    readParameters(*property, *source, *GameFoundationBridge::Required().RequiredStringAllocator());
}
const NativeTunerPropertyMethods basePropertyMethods{
    reinterpret_cast<decltype(NativeTunerPropertyMethods::read)>(&readBaseProperty),
    reinterpret_cast<decltype(NativeTunerPropertyMethods::apply)>(&applyBaseProperty)};
void readNode(NativeTunerNodeProperty& node, const foundation::DataBlock& source,
    NativeScoreAllocator& strings) { //00553130
    readParameters(node.property, source, strings);
    node.value = source.GetReal("value", 0.0f);
    // Native compares parameter names, then performs strict GetStr(index).
    // Repeated 'name' entries and wrong-type empty values remain observable.
    for (std::int32_t i = 0; i < source.ParamCount(); ++i) {
        const auto* name = source.ParamName(i);
        if (!name || std::strcmp(name, "name")) continue;
        auto& item = appendEmpty(node.names);
        initializeString(item.name, strings);
        item.nodeIndex = -1;
        assignString(item.name, source.GetStr(i));
    }
    node.flareOn = source.GetBool("flareOn", 0);
}
void __fastcall readNodeProperty(NativeTunerProperty* property, void*, const foundation::DataBlock* source) {
    if (!source) throw resources::ResourceError("Missing PaintModelTuner node DataBlock");
    readNode(*reinterpret_cast<NativeTunerNodeProperty*>(property), *source,
        *GameFoundationBridge::Required().RequiredStringAllocator());
}
const NativeTunerPropertyMethods nodePropertyMethods{
    reinterpret_cast<decltype(NativeTunerPropertyMethods::read)>(&readNodeProperty),
    reinterpret_cast<decltype(NativeTunerPropertyMethods::apply)>(&applyBaseProperty)};
void initializeUpgrade(NativeTunerUpgrade& upgrade, NativeScoreAllocator& tables,
    NativeScoreAllocator& strings) noexcept {
    upgrade = {};
    upgrade.property.methods = nullptr; //set to the real reader before publication
    upgrade.property.parameters.initialize(&tables);
    upgrade.nodes.initialize(&tables);
    initializeString(upgrade.name, strings);
}
void destroyNode(NativeTunerNodeProperty& node) {
    for (std::int32_t i = 0; i < node.names.count; ++i)
        track_storage::Release(node.names.entries[i].name);
    node.names.release();
    destroyParameters(node.property);
}
void destroyUpgrade(NativeTunerUpgrade& upgrade) {
    track_storage::Release(upgrade.name);
    for (std::int32_t i = 0; i < upgrade.nodes.count; ++i) destroyNode(upgrade.nodes.entries[i]);
    upgrade.nodes.release();
    destroyParameters(upgrade.property);
}
void readUpgrade(NativeTunerUpgrade& upgrade, const foundation::DataBlock& source,
    NativeScoreAllocator& tables, NativeScoreAllocator& strings) { //00553b40
    readParameters(upgrade.property, source, strings);
    upgrade.cost = source.GetInt("cost", 0);
    upgrade.level = source.GetInt("level", 0);
    assignString(upgrade.name, source.GetStr("name", ""));
    reserve(upgrade.nodes, source.BlockCount());
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) {
        auto& node = appendEmpty(upgrade.nodes);
        node.property.methods = &nodePropertyMethods;
        node.property.parameters.initialize(&tables);
        node.names.initialize(&tables);
        node.value = 2.0f; //original constructor, then overwritten by strict read
        const auto* block = source.GetBlock(i);
        if (!block) throw resources::ResourceError("Missing PaintModelTuner upgrade child");
        readNode(node, *block, strings);
    }
}
void __fastcall readUpgradeProperty(NativeTunerProperty* property, void*, const foundation::DataBlock* source) {
    if (!source) throw resources::ResourceError("Missing PaintModelTuner upgrade DataBlock");
    auto& upgrade = *reinterpret_cast<NativeTunerUpgrade*>(property);
    readUpgrade(upgrade, *source, *upgrade.nodes.allocator,
        *GameFoundationBridge::Required().RequiredStringAllocator());
}
std::uint32_t __fastcall applyUpgradeProperty(NativeTunerProperty* property, void*,
    ScoreNativeTable<NativeVehicleDamageParameter>* targets) { //00554624
    if(!(applyBaseProperty(property,nullptr,targets)&0xffu))return 0;
    auto& upgrade=*reinterpret_cast<NativeTunerUpgrade*>(property);
    return !upgrade.selectedNode || (upgrade.selectedNode->property.methods->apply(
        &upgrade.selectedNode->property,targets)&0xffu) ? 1u : 0u;
}
const NativeTunerPropertyMethods upgradePropertyMethods{
    reinterpret_cast<decltype(NativeTunerPropertyMethods::read)>(&readUpgradeProperty),
    reinterpret_cast<decltype(NativeTunerPropertyMethods::apply)>(&applyUpgradeProperty)};
void initializePart(NativeTunerPart& part, NativeScoreAllocator& tables,
    NativeScoreAllocator& strings) noexcept {
    part = {};
    part.internalShow = part.externalShow = part.marketShow = part.field05 = 1;
    part.field38 = -1;
    initializeString(part.name, strings);
    initializeString(part.paintAs, strings);
    part.upgrades.initialize(&tables);
}
void destroyPart(NativeTunerPart& part) {
    delete part.properties;
    part.properties = nullptr;
    for (std::int32_t i = 0; i < part.upgrades.count; ++i) destroyUpgrade(part.upgrades.entries[i]);
    part.upgrades.release();
    track_storage::Release(part.paintAs);
    track_storage::Release(part.name);
}
void readPart(NativeTunerPart& part, const foundation::DataBlock& source,
    NativeScoreAllocator& tables, NativeScoreAllocator& strings) { //00559a1c
    assignString(part.name, source.GetStr("name", ""));
    part.fragility = source.GetReal("fragility", 0);
    part.isWindow = source.GetBool("isWindow", 0);
    assignString(part.paintAs, source.GetStr("paintAs", "<no paint>"));
    part.internalShow = source.GetBool("internalShow", 0);
    part.externalShow = source.GetBool("externalShow", 0);
    part.marketShow = source.GetBool("marketShow", 0);
    std::int32_t count = 0;
    // Native sizing examines every child; only the second pass selects upgrade.
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) {
        const auto* child = source.GetBlock(i);
        const auto level = child->GetInt("level", 0);
        if (level < 0 || level == std::numeric_limits<std::int32_t>::max())
            throw resources::ResourceError("Invalid PaintModelTuner upgrade level");
        if (count <= level) count = level + 1;
    }
    reserve(part.upgrades, count);
    while (part.upgrades.count < count) {
        auto& upgrade = part.upgrades.entries[part.upgrades.count++];
        initializeUpgrade(upgrade, tables, strings);
        upgrade.property.methods = &upgradePropertyMethods;
    }
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) {
        const auto& child = *source.GetBlock(i);
        if (!child.BlockName() || std::strcmp(child.BlockName(), "upgrade")) continue;
        const auto level = child.GetInt("level", 0);
        auto& upgrade = part.upgrades.entries[level];
        if (*track_storage::Text(upgrade.name))
            throw resources::ResourceError(std::string("part[") + track_storage::Text(part.name) +
                "] has two upgrades on level " + std::to_string(level));
        readUpgrade(upgrade, child, tables, strings);
    }
    //0055a72e..0055aa98 removes unnamed records in place, preserving stored
    //level and insertion-by-level order rather than renumbering them.
    for (std::int32_t i = 0; i < part.upgrades.count;) {
        if (*track_storage::Text(part.upgrades.entries[i].name)) { ++i; continue; }
        destroyUpgrade(part.upgrades.entries[i]);
        part.upgrades.erase(i);
    }
    part.type = source.GetInt("type", 0);
    part.properties = copyProperties(source.GetBlockByName("Property"));
}

struct TunerAllocation {
    NativePaintModelTuner native; //original 0x1c prefix
    NativeScoreAllocator* objects;
    const std::uint32_t* objectClass;
};
std::unordered_map<NativeGarageUpgradeResource*,TunerAllocation*> liveTunerAllocations;
TunerAllocation& allocation(NativeGarageUpgradeResource* resource) {
    const auto at=liveTunerAllocations.find(resource);
    if(at==liveTunerAllocations.end())throw resources::ResourceError("PaintModelTuner pointer has no live typed allocation");
    return *at->second;
}
NativeTunerPart& selectedPart(NativeGarageUpgradeResource* resource, std::int32_t part) {
    auto& table = allocation(resource).native.parts;
    if (part < 0 || part >= table.count)
        throw resources::ResourceError("PaintModelTuner part index is out of range");
    return table.entries[part];
}
NativeTunerUpgrade& selectedUpgrade(NativeGarageUpgradeResource* resource,
    std::int32_t part, std::int32_t upgrade) {
    auto& table = selectedPart(resource, part).upgrades;
    if (upgrade < 0 || upgrade >= table.count)
        throw resources::ResourceError("PaintModelTuner upgrade index is out of range");
    return table.entries[upgrade];
}
void excludeNode(NativeTunerNodeProperty& node,bool excluded) {
    if(!node.modelIndex)return;
    for(std::int32_t name=0;name<node.names.count;++name)
        if(node.names.entries[name].nodeIndex!=-1)
            SetCarModelNodeExcluded(*node.modelIndex,node.names.entries[name].nodeIndex,excluded);
}
void clearSelectedNodes(NativeTunerUpgrade& upgrade) {
    for(std::int32_t node=0;node<upgrade.nodes.count;++node)
        excludeNode(upgrade.nodes.entries[node],true);
    upgrade.selectedNode=nullptr;
}
void selectDefaultNode(NativeTunerUpgrade& upgrade,bool flare) {
    for(std::int32_t node=0;node<upgrade.nodes.count;++node){
        auto& item=upgrade.nodes.entries[node];
        //00555757 (nonflare) uses ordered JAE;00555AB0 (flare) uses
        //zero<=value JBE, including unordered. Preserve that x87 predicate.
        const bool candidate=flare?(item.flareOn&&!(item.value<0.0f)):
            (!item.flareOn&&item.value>=0.0f);
        if(candidate){upgrade.selectedNode=&item;break;}
    }
    if(upgrade.selectedNode)excludeNode(*upgrade.selectedNode,false);
}
void selectLastNodeIfNeeded(NativeTunerUpgrade& upgrade) {
    if(!upgrade.selectedNode&&upgrade.nodes.count){
        upgrade.selectedNode=&upgrade.nodes.entries[upgrade.nodes.count-1];
        excludeNode(*upgrade.selectedNode,false);
    }
}
void __fastcall resetTunerUpgrades(NativeGarageUpgradeResource* resource, void*) {
    auto& parts = allocation(resource).native.parts;
    for (int i = 0; i < parts.count; ++i) {
        auto& part = parts.entries[i];
        if (!part.upgrades.count) continue;
        part.field40 = 0;
        if (part.field38 > 0) clearSelectedNodes(selectedUpgrade(resource, i, part.field38));
        part.field38 = 0;
        auto& base = part.upgrades.entries[0];
        clearSelectedNodes(base);
        if (part.field04) selectDefaultNode(base, true);
        if (!base.selectedNode) selectDefaultNode(base, false);
        selectLastNodeIfNeeded(base);
        if (base.selectedNode) excludeNode(*base.selectedNode, !part.field05);
    }
}

bool usesFlareNodes(const NativeTunerPart& part) {
    for (int u = 0; u < part.upgrades.count; ++u) {
        const auto& nodes = part.upgrades.entries[u].nodes;
        for (int n = 0; n < nodes.count; ++n)
            if (nodes.entries[n].flareOn) return true;
    }
    return false;
}

void __fastcall collectUnusedTunerNodes(NativeGarageUpgradeResource* resource, void*,
        ScoreNativeTable<NativeScoreString>* output, std::uint8_t externalOnly) {
    const auto& parts = allocation(resource).native.parts;
    for (int i = 0; i < parts.count; ++i) {
        const auto& part = parts.entries[i];
        if ((externalOnly && !part.externalShow) || usesFlareNodes(part)) continue;

        // A node used by the selected upgrade must stay visible even when
        // another upgrade (or an earlier part) has already listed its name.
        for (int u = 0; u < part.upgrades.count; ++u) {
            if (u == part.field38) continue;
            const auto& nodes = part.upgrades.entries[u].nodes;
            for (int n = 0; n < nodes.count; ++n) {
                const auto& names = nodes.entries[n].names;
                for (int k = 0; k < names.count; ++k)
                    track_storage::AppendCopy(*output, names.entries[k].name);
            }
        }
        if (part.field38 < 0 || part.field38 >= part.upgrades.count) continue;
        const auto& selected = part.upgrades.entries[part.field38].nodes;
        for (int n = 0; n < selected.count; ++n) {
            const auto& names = selected.entries[n].names;
            for (int k = 0; k < names.count; ++k) {
                const char* name = track_storage::Text(names.entries[k].name);
                // Advance after removal as in the original forward scan.
                for (int j = 0; j < output->count; ++j) {
                    if (std::strcmp(track_storage::Text(output->entries[j]), name)) continue;
                    track_storage::Release(output->entries[j]);
                    output->erase(j);
                }
            }
        }
    }
}

void __fastcall bindTunerModel(NativeGarageUpgradeResource* resource,void*,NativeGarageVisualResource* model) {
    auto& parts=allocation(resource).native.parts;
    //The typed model endpoint rejects semantic/freed visuals before any
    //borrowed links are written. This binder never reads Property+44 as an
    //embedded native DataBlock and never applies physical modifiers.
    if(model)(void)FindCarModelMeshNameId(*model,nullptr);
    for(std::int32_t p=0;p<parts.count;++p){
        const auto& part=parts.entries[p];
        if(model&&part.upgrades.count&&part.field38>=part.upgrades.count)
            throw resources::ResourceError("PaintModelTuner selected upgrade is outside the original native table");
    }
    //00555498..00555FC6, vtable009DBFE0+1c. Some genuine branches live
    //after its main RET4; clearing/selecting is intentionally repeated.
    for(std::int32_t p=0;p<parts.count;++p){
        auto& part=parts.entries[p];
        for(std::int32_t u=0;u<part.upgrades.count;++u){
            auto& upgrade=part.upgrades.entries[u];
            for(std::int32_t n=0;n<upgrade.nodes.count;++n){
                auto& node=upgrade.nodes.entries[n];node.modelIndex=model;
                for(std::int32_t name=0;name<node.names.count;++name){
                    auto& item=node.names.entries[name];
                    const auto* text=item.name.count>0&&item.name.characters?item.name.characters:"";
                    item.nodeIndex=model?FindCarModelMeshNameId(*model,text):-1;
                }
            }
            clearSelectedNodes(upgrade);
            if(static_cast<std::uint8_t>(upgrade.reserved2c)){
                clearSelectedNodes(upgrade);
                selectDefaultNode(upgrade,false);
                selectLastNodeIfNeeded(upgrade);
            }
            clearSelectedNodes(upgrade);
        }
        if(!model||!part.upgrades.count)continue;
        part.field40=0;
        if(part.field38!=0){
            if(part.field38>0)clearSelectedNodes(part.upgrades.entries[part.field38]);
            part.field38=0;
        }
        auto& selected=part.upgrades.entries[part.field38];
        clearSelectedNodes(selected);
        if(part.field04)selectDefaultNode(selected,true);
        if(!selected.selectedNode)selectDefaultNode(selected,false);
        selectLastNodeIfNeeded(selected);
        if(selected.selectedNode)excludeNode(*selected.selectedNode,!part.field05);
    }
}
float limitedDamageValue(float value) {
    //005560DA..F0 /00556B22..38: original FCOM/JB chooses1 for
    //values greater than1 or unordered, and preserves negative values.
    return value<=1.0f ? value : 1.0f;
}
void selectDamageNode(NativeTunerPart& part,float value) {
    if(part.field38<0)return;
    if(part.field38>=part.upgrades.count)
        throw resources::ResourceError("Original tuner selected upgrade is outside its native table");
    auto& upgrade=part.upgrades.entries[part.field38];
    clearSelectedNodes(upgrade);
    auto select=[&](bool flare) {
        for(std::int32_t n=0;n<upgrade.nodes.count;++n) {
            auto& node=upgrade.nodes.entries[n];
            //FCOM value,node.value followed by JBE includes unordered.
            if(bool(node.flareOn)==flare && !(value>node.value)) {
                upgrade.selectedNode=&node;excludeNode(node,false);return;
            }
        }
    };
    if(part.field04)select(true);
    if(!upgrade.selectedNode)select(false);
    selectLastNodeIfNeeded(upgrade);
    if(upgrade.selectedNode)excludeNode(*upgrade.selectedNode,!part.field05);
}
void __fastcall selectTunerUpgrade(NativeGarageUpgradeResource* resource,void*,
    std::int32_t partIndex,std::int32_t upgradeIndex,float value) { //005560C8 RET0c
    auto& part=selectedPart(resource,partIndex);
    //Original invalid upgrade requests return before storing the threshold.
    if(upgradeIndex<0||upgradeIndex>=part.upgrades.count)return;
    value=limitedDamageValue(value);part.field40=value;
    if(part.field38!=upgradeIndex) {
        if(part.field38>=part.upgrades.count)
            throw resources::ResourceError("Original tuner previous upgrade is outside its native table");
        if(part.field38>=0)clearSelectedNodes(part.upgrades.entries[part.field38]);
        part.field38=upgradeIndex;
    }
    selectDamageNode(part,value);
}
void __fastcall setTunerNodeDamage(NativeGarageUpgradeResource* resource,void*,
    std::int32_t partIndex,float value) { //00556B14 RET8
    auto& part=selectedPart(resource,partIndex);
    value=limitedDamageValue(value);part.field40=value;selectDamageNode(part,value);
}
void __fastcall setTunerPartEvent(NativeGarageUpgradeResource* resource,void*,
    std::int32_t partIndex,std::uint8_t enabled) { //0055668C RET8, vtable+30
    auto& part=selectedPart(resource,partIndex);
    //The original dereferences its selected upgrade before testing the flag.
    //Reject a missing/out-of-range borrowed upgrade before the first store;
    //a genuinely bound tuner always supplies this same native selection.
    if(part.field38<0||part.field38>=part.upgrades.count)
        throw resources::ResourceError("Original tuner event part has no selected native upgrade");
    part.field04=enabled; //the original stores DL, not a normalized bool
    //005566FE first excludes every node, then clears selectedNode. Flare
    //selection uses FCOM field40,node.value /JBE (including unordered),
    //followed by the nonflare search, last-node fallback and field05 mask.
    //This is the same recovered sequence used by00556B14, without clamping
    //or rewriting the previously stored threshold.
    selectDamageNode(part,part.field40);
}
std::uint8_t __fastcall tunerPartHasEvent(NativeGarageUpgradeResource* resource,void*,
    std::int32_t partIndex) { //00556FEC RET4, vtable+34
    if(partIndex==-1)return 0;
    auto& part=selectedPart(resource,partIndex);
    //Every upgrade contributes, independently of the current selection or
    //the model pointer. The original tests the complete flareOn byte.
    for(std::int32_t u=0;u<part.upgrades.count;++u) {
        auto& nodes=part.upgrades.entries[u].nodes;
        for(std::int32_t n=0;n<nodes.count;++n)
            if(nodes.entries[n].flareOn)return 1;
    }
    return 0;
}
std::uint8_t __fastcall tunerPartEventEnabled(NativeGarageUpgradeResource* resource,void*,
    std::int32_t partIndex) { //005570A0 RET4, vtable+38
    auto& part=selectedPart(resource,partIndex);
    if(part.field38<0)return 0;
    auto& upgrade=selectedUpgrade(resource,partIndex,part.field38);
    return upgrade.selectedNode?upgrade.selectedNode->flareOn:0;
}
std::uint32_t __fastcall applyTunerParameters(NativeGarageUpgradeResource* resource,void*,
    ScoreNativeTable<NativeVehicleDamageParameter>* targets) { //00558034 RET4
    auto& parts=allocation(resource).native.parts;
    for(std::int32_t p=0;p<parts.count;++p) {
        auto& part=parts.entries[p];
        if(part.field38<0||part.field38>=part.upgrades.count)continue;
        auto& upgrade=part.upgrades.entries[part.field38];
        if(!(upgrade.property.methods->apply(&upgrade.property,targets)&0xffu))return 0;
    }
    return 1;
}
void setTunerVisibility(NativeGarageUpgradeResource* resource,std::int32_t mode) {
    auto& parts=allocation(resource).native.parts;
    for(std::int32_t p=0;p<parts.count;++p) {
        auto& part=parts.entries[p];
        part.field05=mode==1?part.internalShow:mode==2?part.externalShow:part.marketShow;
        if(part.field38<0)continue;
        if(part.field38>=part.upgrades.count)
            throw resources::ResourceError("Original tuner visibility upgrade is outside its native table");
        auto* node=part.upgrades.entries[part.field38].selectedNode;
        if(node)excludeNode(*node,!part.field05);
    }
}
void __fastcall internalTunerVisibility(NativeGarageUpgradeResource* resource,void*) {
    setTunerVisibility(resource,1); //005580B4 +40
}
void __fastcall externalTunerVisibility(NativeGarageUpgradeResource* resource,void*) {
    setTunerVisibility(resource,2); //0055818C +44
}
void __fastcall marketTunerVisibility(NativeGarageUpgradeResource* resource,void*) {
    setTunerVisibility(resource,3); //00558264 +48
}
std::int32_t __fastcall findTunerPart(NativeGarageUpgradeResource* resource,void*,
    const NativeScoreString* name) { //00555FCC RET4
    if(!name)throw resources::ResourceError("Original tuner part search has no String");
    const auto& parts=allocation(resource).native.parts;
    for(std::int32_t p=0;p<parts.count;++p)
        if(!std::strcmp(track_storage::Text(parts.entries[p].name),track_storage::Text(*name)))return p;
    return -1;
}
std::uint32_t __fastcall tunerPartIsWindow(NativeGarageUpgradeResource* resource,void*,
    std::int32_t part) { return selectedPart(resource,part).isWindow?1u:0u; } //005570F4 RET4
float __fastcall tunerPartFragility(NativeGarageUpgradeResource* resource,void*,
    std::int32_t part) { return selectedPart(resource,part).fragility; } //00557120 ST0,RET4
void __fastcall collectTunerPartNames(NativeGarageUpgradeResource* resource,void*,
    const NativeScoreString* paintAs,ScoreNativeTable<NativeScoreString>* output) { //00557140 RET8
    if(!paintAs||!output)throw resources::ResourceError("Original tuner paint-name collection has no typed table");
    const auto& parts=allocation(resource).native.parts;
    for(std::int32_t p=0;p<parts.count;++p) {
        const auto& part=parts.entries[p];
        if(std::strcmp(track_storage::Text(part.paintAs),track_storage::Text(*paintAs)))continue;
        for(std::int32_t u=0;u<part.upgrades.count;++u) {
            const auto& nodes=part.upgrades.entries[u].nodes;
            for(std::int32_t n=0;n<nodes.count;++n)
                for(std::int32_t k=0;k<nodes.entries[n].names.count;++k)
                    track_storage::AppendCopy(*output,nodes.entries[n].names.entries[k].name);
        }
    }
}
foundation::DataBlock* __fastcall tunerPartProperties(NativeGarageUpgradeResource* resource,void*,
    std::int32_t part) { //00556FCC RET4, separately owned typed DataBlock boundary
    auto* block=selectedPart(resource,part).properties;
    if(!block)throw resources::ResourceError("Original tuner part has no typed Property owner");
    return block;
}
void __fastcall destroyTuner(NativeGarageUpgradeResource* resource, void*, std::uint32_t flags) {
    auto& storage = allocation(resource);
    auto& parts = storage.native.parts;
    for (std::int32_t i = 0; i < parts.count; ++i) destroyPart(parts.entries[i]);
    parts.release();
    liveTunerAllocations.erase(resource);
    if (flags & 1) storage.objects->methods->release(storage.objects, &storage);
}
void __fastcall nativeUnused(NativeGarageUpgradeResource*, void*) {} //00453994: RET
const char* __fastcall nativeClassName(NativeGarageUpgradeResource*, void*) { return "DObject"; } //00688220
void __fastcall nativeTrace(NativeGarageUpgradeResource* resource, void*) {
    auto& native = allocation(resource).native;
    if (!(native.flags & 1)) (void)nativeClassName(resource, nullptr);
    native.flags |= 1;
}
void __fastcall nativeUntrace(NativeGarageUpgradeResource* resource, void*) {
    auto& native = allocation(resource).native;
    if (native.flags & 1) (void)nativeClassName(resource, nullptr);
    native.flags &= ~1u;
}
std::uint8_t __fastcall nativeIsClass(NativeGarageUpgradeResource* resource, void*, std::uint32_t id) {
    const auto* cell = allocation(resource).objectClass;
    // This is the native009a10fc class cell, never the semantic GUI registry.
    // Required() diagnoses its missing owner only if this slot is called.
    return id == (cell ? *cell : GameActorEngineServices::Required().state.objectClass); //006881fc
}
[[noreturn]] void __fastcall unsupportedTuner(NativeGarageUpgradeResource*, void*) {
    throw resources::ResourceError("Requested original PaintModelTuner method is not recovered");
}
std::int32_t __fastcall partCount(NativeGarageUpgradeResource* resource, void*) {
    return allocation(resource).native.parts.count; //005022f4
}
NativeScoreString* __fastcall partName(NativeGarageUpgradeResource* resource, void*, std::int32_t part) {
    return &selectedPart(resource, part).name; //00556088
}
std::int32_t __fastcall upgradeCount(NativeGarageUpgradeResource* resource, void*, std::int32_t part) {
    return selectedPart(resource, part).upgrades.count; //005560a8
}
std::int32_t __fastcall upgradeCost(NativeGarageUpgradeResource* resource, void*, std::int32_t part,
    std::int32_t upgrade) { return selectedUpgrade(resource, part, upgrade).cost; } //00557ff8
std::int32_t __fastcall partType(NativeGarageUpgradeResource* resource, void*, std::int32_t part) {
    return selectedPart(resource, part).type; //005589a8
}
std::int32_t __fastcall upgradeLevel(NativeGarageUpgradeResource* resource, void*, std::int32_t part,
    std::int32_t upgrade) { return selectedUpgrade(resource, part, upgrade).level; } //005589c8
NativeScoreString* __fastcall writeUpgradeName(NativeGarageUpgradeResource* resource, void*,
    NativeScoreString* output, std::int32_t part, std::int32_t upgrade) {
    if (!output) throw resources::ResourceError("Null PaintModelTuner returned String");
    track_storage::CopyConstruct(*output, selectedUpgrade(resource, part, upgrade).name); //00558a04
    return output;
}
struct TunerMethods {
    NativeGarageUpgradeResourceMethods queries;
    foundation::DataBlock* (__thiscall* properties7c)(NativeGarageUpgradeResource*,std::int32_t);
};
NativeGarageUpgradeResource* __fastcall cloneTuner(NativeGarageUpgradeResource*,void*);
TunerMethods makeMethods() {
    TunerMethods table{};
    for (auto& slot : table.queries.unknown00) slot = reinterpret_cast<std::uintptr_t>(&unsupportedTuner);
    table.queries.unknown00[0] = reinterpret_cast<std::uintptr_t>(&destroyTuner);
    table.queries.unknown00[1] = reinterpret_cast<std::uintptr_t>(&nativeUnused);
    table.queries.unknown00[2] = reinterpret_cast<std::uintptr_t>(&nativeTrace);
    table.queries.unknown00[3] = reinterpret_cast<std::uintptr_t>(&nativeUntrace);
    table.queries.unknown00[4] = reinterpret_cast<std::uintptr_t>(&nativeIsClass);
    table.queries.unknown00[5] = reinterpret_cast<std::uintptr_t>(&nativeClassName);
    table.queries.unknown00[7] = reinterpret_cast<std::uintptr_t>(&bindTunerModel); //00555498 RET4
    table.queries.unknown00[8] = reinterpret_cast<std::uintptr_t>(&selectTunerUpgrade); //005560C8 RET0c
    table.queries.unknown00[9] = reinterpret_cast<std::uintptr_t>(&setTunerNodeDamage); //00556B14 RET8
    table.queries.unknown00[10] = reinterpret_cast<std::uintptr_t>(&applyTunerParameters); //00558034 RET4
    table.queries.unknown00[11] = reinterpret_cast<std::uintptr_t>(&resetTunerUpgrades);
    table.queries.unknown00[12] = reinterpret_cast<std::uintptr_t>(&setTunerPartEvent); //0055668C RET8
    table.queries.unknown00[13] = reinterpret_cast<std::uintptr_t>(&tunerPartHasEvent); //00556FEC RET4
    table.queries.unknown00[14] = reinterpret_cast<std::uintptr_t>(&tunerPartEventEnabled); //005570A0 RET4
    table.queries.unknown00[15] = reinterpret_cast<std::uintptr_t>(&cloneTuner); //00554818 RET
    table.queries.unknown00[16] = reinterpret_cast<std::uintptr_t>(&internalTunerVisibility);
    table.queries.unknown00[17] = reinterpret_cast<std::uintptr_t>(&externalTunerVisibility);
    table.queries.unknown00[18] = reinterpret_cast<std::uintptr_t>(&marketTunerVisibility);
    table.queries.upgradeCount = reinterpret_cast<decltype(table.queries.upgradeCount)>(&partCount);
    table.queries.unknown50 = reinterpret_cast<std::uintptr_t>(&findTunerPart);
    table.queries.upgradeName = reinterpret_cast<decltype(table.queries.upgradeName)>(&partName);
    table.queries.upgradeLevelCount = reinterpret_cast<decltype(table.queries.upgradeLevelCount)>(&upgradeCount);
    for (auto& slot : table.queries.unknown5c) slot = reinterpret_cast<std::uintptr_t>(&unsupportedTuner);
    table.queries.unknown5c[0] = reinterpret_cast<std::uintptr_t>(&tunerPartIsWindow);
    table.queries.unknown5c[1] = reinterpret_cast<std::uintptr_t>(&tunerPartFragility);
    table.queries.upgradePrice = reinterpret_cast<decltype(table.queries.upgradePrice)>(&upgradeCost);
    for (auto& slot : table.queries.unknown68) slot = reinterpret_cast<std::uintptr_t>(&unsupportedTuner);
    table.queries.unknown68[0] = reinterpret_cast<std::uintptr_t>(&collectTunerPartNames);
    table.queries.unknown68[1] = reinterpret_cast<std::uintptr_t>(&collectUnusedTunerNodes);
    table.queries.upgradeType = reinterpret_cast<decltype(table.queries.upgradeType)>(&partType);
    table.queries.upgradeLevel = reinterpret_cast<decltype(table.queries.upgradeLevel)>(&upgradeLevel);
    table.queries.writeUpgradeName = reinterpret_cast<decltype(table.queries.writeUpgradeName)>(&writeUpgradeName);
    table.properties7c = reinterpret_cast<decltype(table.properties7c)>(&tunerPartProperties);
    return table;
}
const TunerMethods tunerMethods = makeMethods(); //009dbfe0: complete table extent, explicit unsupported slots
static_assert(sizeof(TunerMethods) == 0x80);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeCount) == 0x4c);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, writeUpgradeName) == 0x78);
void copyTunerString(NativeScoreString& result,const NativeScoreString& source) {
    initializeString(result,*source.allocator);
    track_storage::CopyConstruct(result,source);
    if(result.count!=source.count)throw std::bad_alloc();
}
void copyTunerParameters(NativeTunerProperty& result,const NativeTunerProperty& source) {
    result.methods=source.methods;result.parameters.initialize(source.parameters.allocator);
    reserve(result.parameters,source.parameters.count);
    for(std::int32_t at=0;at<source.parameters.count;++at) {
        const auto& from=source.parameters.entries[at];auto& to=appendEmpty(result.parameters);
        copyTunerString(to.name,from.name);
        std::memcpy(&to.parameterIndex,&from.parameterIndex,12); //original three MOV words
    }
}
void copyTunerNode(NativeTunerNodeProperty& result,const NativeTunerNodeProperty& source) {
    //00554D9C..DB9 constructs the base property; it deliberately does not
    //copy the source's modifier array. No semantic DataBlock is overlaid.
    result.property.methods=source.property.methods;
    result.property.parameters.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    result.names.initialize(source.names.allocator);reserve(result.names,source.names.count);
    for(std::int32_t at=0;at<source.names.count;++at) {
        auto& to=appendEmpty(result.names);const auto& from=source.names.entries[at];
        copyTunerString(to.name,from.name);to.nodeIndex=from.nodeIndex;
    }
    result.value=source.value;result.flareOn=source.flareOn;result.modelIndex=nullptr; //00554EF1..F04
}
void copyTunerUpgrade(NativeTunerUpgrade& result,const NativeTunerUpgrade& source) {
    copyTunerParameters(result.property,source.property);
    result.selectedNode=source.selectedNode; //00554CDF; borrowed until original binder clears it
    result.nodes.initialize(source.nodes.allocator);reserve(result.nodes,source.nodes.count);
    for(std::int32_t at=0;at<source.nodes.count;++at)copyTunerNode(appendEmpty(result.nodes),source.nodes.entries[at]);
    result.cost=source.cost;result.reserved2c=static_cast<std::uint8_t>(source.reserved2c); //native copies only this byte
    copyTunerString(result.name,source.name);result.level=source.level;
}
void copyTunerPart(NativeTunerPart& result,const NativeTunerPart& source) {
    result.isWindow=source.isWindow;result.internalShow=source.internalShow;
    result.externalShow=source.externalShow;result.marketShow=source.marketShow;
    result.field04=source.field04;result.field05=source.field05;
    copyTunerString(result.name,source.name);copyTunerString(result.paintAs,source.paintAs);
    result.upgrades.initialize(source.upgrades.allocator);reserve(result.upgrades,source.upgrades.count);
    for(std::int32_t at=0;at<source.upgrades.count;++at)copyTunerUpgrade(appendEmpty(result.upgrades),source.upgrades.entries[at]);
    std::memcpy(&result.field38,&source.field38,12); //selected index,fragility,threshold raw words
    //00555002 calls the real native DataBlock copy constructor. Our existing
    //typed sidecar copies equivalent ordered/typed values through its binary
    //reader/writer, preserving its separate ownership instead of memcpy.
    result.properties=copyProperties(source.properties);result.type=source.type;
}
NativeGarageUpgradeResource* __fastcall cloneTuner(NativeGarageUpgradeResource* resource,void*) {
    if(!resource||resource->methods!=&tunerMethods.queries)
        throw resources::ResourceError("Original tuner copy requires its genuine PaintModelTuner methods");
    const auto& source=allocation(resource);
    auto* objects=GameFoundationBridge::Required().RequiredDefaultAllocator(); //009B6A38
    auto* result=static_cast<TunerAllocation*>(objects->methods->allocate(objects,sizeof(TunerAllocation)));
    if(!result)throw std::bad_alloc();
    *result={};result->objects=objects;result->objectClass=source.objectClass;
    result->native.resource.methods=&tunerMethods.queries;result->native.flags=source.native.flags;
    //The original00554818 copy does not call ConstructActorReference and
    //starts refs0; factory acquisition counts do not apply to this copy.
    result->native.parts.initialize(source.native.parts.allocator);
    try {
        liveTunerAllocations.emplace(&result->native.resource,result);
        reserve(result->native.parts,source.native.parts.count);
        for(std::int32_t at=0;at<source.native.parts.count;++at)
            copyTunerPart(appendEmpty(result->native.parts),source.native.parts.entries[at]);
        return &result->native.resource;
    }catch(...){
        if(liveTunerAllocations.find(&result->native.resource)!=liveTunerAllocations.end())destroyTuner(&result->native.resource,nullptr,1);
        else objects->methods->release(objects,result);
        throw;
    }
}
void retainTuner(NativeGarageUpgradeResource* resource) { //006880ec
    auto& native = allocation(resource).native;
    if (native.flags & 1) (void)nativeClassName(resource, nullptr);
    ++native.references;
}
void releaseTuner(NativeGarageUpgradeResource* resource) { //00688104 valid-owner path
    auto& native = allocation(resource).native;
    if (native.references == 0) throw resources::ResourceError("PaintModelTuner DObject reference underflow");
    if (native.flags & 1) (void)nativeClassName(resource, nullptr);
    if (--native.references <= 0) destroyTuner(resource, nullptr, 1);
}
NativeGarageUpgradeResource* createTuner(const foundation::DataBlock& source,
    NativeScoreAllocator& tables, NativeScoreAllocator& objects, NativeScoreAllocator& strings,
    const std::uint32_t* objectClass) {
    auto* storage = static_cast<TunerAllocation*>(objects.methods->allocate(&objects, sizeof(TunerAllocation)));
    if (!storage) throw std::bad_alloc();
    *storage = {};
    storage->objects = &objects;
    storage->objectClass = objectClass;
    storage->native.resource.methods = &tunerMethods.queries;
    storage->native.parts.initialize(&tables);
    auto* result = &storage->native.resource;
    try {
        liveTunerAllocations.emplace(result,storage);
        const auto* parts = source.GetBlockByName("parts");
        if (parts) {
            reserve(storage->native.parts, parts->BlockCount());
            for (std::int32_t i = 0; i < parts->BlockCount(); ++i) {
                auto& part = storage->native.parts.entries[storage->native.parts.count++];
                initializePart(part, tables, strings);
                readPart(part, *parts->GetBlock(i), tables, strings);
            }
        }
        retainTuner(result); //real instance Ptr, not the factory acquisition count
        return result;
    } catch (...) {
        if(liveTunerAllocations.find(result)!=liveTunerAllocations.end())destroyTuner(result,nullptr,1);
        else objects.methods->release(&objects,storage);
        throw;
    }
}
struct TunerData {
    std::int32_t canonicalId;
    std::uint32_t instances = 0;
    foundation::DataBlock block;
    explicit TunerData(std::int32_t id) : canonicalId(id) {}
};
struct TunerInstance {
    std::int32_t resourceId;
    TunerData* data;
    std::uint32_t references = 0; //factory instance +10, separate from DObject+04
    NativeGarageUpgradeResource* tuner = nullptr;
    TunerInstance(std::int32_t id, TunerData& source) : resourceId(id), data(&source) {}
    ~TunerInstance() { if (tuner) releaseTuner(tuner); }
    resources::ResourceHandle Handle() const noexcept { return reinterpret_cast<resources::ResourceHandle>(tuner); }
};
}

NativePaintModelTuner* VehicleTuner(void* source) noexcept {
    const auto at = liveTunerAllocations.find(static_cast<NativeGarageUpgradeResource*>(source));
    return at == liveTunerAllocations.end() ? nullptr : &at->second->native;
}
void ResetVehicleTuner(NativePaintModelTuner& tuner) {
    resetTunerUpgrades(&tuner.resource, nullptr);
}
void SetVehicleTunerView(NativePaintModelTuner& tuner, bool internal) {
    setTunerVisibility(&tuner.resource, internal ? 1 : 2);
}
void SelectVehicleUpgrade(NativePaintModelTuner& tuner, int part, int upgrade, float damage) {
    selectTunerUpgrade(&tuner.resource, nullptr, part, upgrade, damage);
}

struct GameProcessTunerResources::State final : resources::GameResourceFactory {
    resources::GameResources& resources;
    NativeScoreAllocator &tables, &objects, &strings;
    const std::uint32_t* objectClass = nullptr;
    std::vector<std::unique_ptr<TunerData>> data;
    std::vector<std::unique_ptr<TunerInstance>> instances;
    State(resources::GameResources& r, NativeScoreAllocator& t, NativeScoreAllocator& o, NativeScoreAllocator& s)
        : resources(r), tables(t), objects(o), strings(s) { requireAllocator(t); requireAllocator(o); requireAllocator(s); }
    std::uint32_t ClassId() override { return tunerClassId; }
    const char* ClassName() override { return "PaintModelTuner"; } //0055b4ac
    TunerData* FindData(std::int32_t id) {
        for (const auto& entry : data) if (entry->canonicalId == id) return entry.get();
        return nullptr;
    }
    TunerInstance* FindId(std::int32_t id) const {
        for (const auto& entry : instances) if (entry->resourceId == id) return entry.get();
        return nullptr;
    }
    TunerInstance* FindHandle(resources::ResourceHandle handle) const {
        for (const auto& entry : instances) if (entry->Handle() == handle) return entry.get();
        return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id) override {
        if (!FindId(id)) resources.EnsureLoaded(id);
        auto* instance = FindId(id);
        if (!instance) return 0;
        ++instance->references;
        return instance->Handle();
    }
    void AddReference(resources::ResourceHandle handle) override {
        if (auto* instance = FindHandle(handle)) ++instance->references;
    }
    void Drop(TunerInstance* instance) {
        if (!instance) return;
        if (instance->references) --instance->references;
        else (void)resources.ResourceName(instance->resourceId); //native diagnostic, no wrap below zero
    }
    void Release(resources::ResourceHandle handle) override { Drop(FindHandle(handle)); }
    void ReleaseId(std::int32_t id) override { Drop(FindId(id)); }
    void FreeUnused() override {
        for (auto left = instances.size(); left; --left) {
            const auto index = left - 1;
            auto& instance = *instances[index];
            if (instance.references) continue;
            auto* source = instance.data;
            if (--source->instances == 0) {
                const auto at = std::find_if(data.begin(), data.end(),
                    [source](const auto& entry) { return entry.get() == source; });
                if (at != data.end()) data.erase(at);
            }
            instances.erase(instances.begin() + index);
        }
    }
    void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override {
        if (FindData(id)) return;
        auto source = std::make_unique<TunerData>(id);
        source->block.LoadBinary(input); //actual shipped BLK1.1 and consumed declared size
        std::uint32_t footer;
        input.Read(&footer, sizeof footer);
        if (footer != tunerClassId)
            throw resources::ResourceError("Invalid PaintModelTuner resource " + resources.ResourceName(id) + " class footer");
        data.push_back(std::move(source));
    }
    void CreateResource(std::int32_t id, std::int32_t canonicalId, const std::int32_t*, std::int32_t) override {
        if (FindId(id)) return;
        auto* source = FindData(canonicalId);
        if (!source) { (void)resources.ResourceName(canonicalId); return; }
        //00558aac ignores the actual reference array; all shipped descriptors
        //are empty. Separate graphics/model-reference construction is not used.
        auto instance = std::make_unique<TunerInstance>(id, *source);
        instance->tuner = createTuner(source->block, tables, objects, strings, objectClass);
        instances.push_back(std::move(instance));
        ++source->instances;
    }
    void Shutdown() noexcept { instances.clear(); data.clear(); }
};
GameProcessTunerResources::GameProcessTunerResources(GameProcessFoundation& foundation,
    resources::GameResources& resources) : GameProcessTunerResources(resources,
        *foundation.Bridge().RequiredScoreAllocator(), *foundation.Bridge().TemporaryAllocator(),
        *foundation.Bridge().RequiredStringAllocator()) {}
GameProcessTunerResources::GameProcessTunerResources(resources::GameResources& resources,
    NativeScoreAllocator& tables, NativeScoreAllocator& objects, NativeScoreAllocator& strings)
    : state_(std::make_unique<State>(resources, tables, objects, strings)) {}
GameProcessTunerResources::~GameProcessTunerResources() { Shutdown(); }
void GameProcessTunerResources::Register() { state_->resources.RegisterFactory(state_.get()); }
resources::GameResourceFactory& GameProcessTunerResources::Factory() noexcept { return *state_; }
void GameProcessTunerResources::BindObjectClass(const std::uint32_t& cell) {
    state_->objectClass = &cell;
    for (const auto& instance : state_->instances) allocation(instance->tuner).objectClass = &cell;
}
void GameProcessTunerResources::FreeUnused() { state_->FreeUnused(); }
void GameProcessTunerResources::Shutdown() noexcept { if (state_) state_->Shutdown(); }
const NativePaintModelTuner& GameProcessTunerResources::View(resources::ResourceHandle handle) const {
    const auto* instance = state_->FindHandle(handle);
    if (!instance) throw resources::ResourceError("PaintModelTuner handle is not owned by this factory");
    return allocation(instance->tuner).native;
}
void GameProcessTunerResources::BindModel(resources::ResourceHandle handle,NativeGarageVisualResource* model) {
    (void)View(handle); //actual factory identity, not an arbitrary userdata pointer
    bindTunerModel(reinterpret_cast<NativeGarageUpgradeResource*>(handle),nullptr,model);
}
NativePaintModelTuner* GameProcessTunerResources::Clone(resources::ResourceHandle handle) {
    (void)View(handle);
    return reinterpret_cast<NativePaintModelTuner*>(cloneTuner(reinterpret_cast<NativeGarageUpgradeResource*>(handle),nullptr));
}
void GameProcessTunerResources::ValidateBorrowedTuner(const NativePaintModelTuner* object) const {
    if(!object)throw resources::ResourceError("Borrowed PaintModelTuner is null");
    const auto& live=allocation(const_cast<NativeGarageUpgradeResource*>(&object->resource));
    if(live.native.resource.methods!=&tunerMethods.queries)
        throw resources::ResourceError("Borrowed PaintModelTuner has a different native method table");
    if(!state_->objectClass||!live.objectClass||live.objectClass!=state_->objectClass)
        throw resources::ResourceError("Borrowed PaintModelTuner has a different canonical object class cell");
}
const foundation::DataBlock& GameProcessTunerResources::PartProperties(
    const NativePaintModelTuner& tuner,std::int32_t part) const {
    ValidateBorrowedTuner(&tuner);
    return *tunerPartProperties(const_cast<NativeGarageUpgradeResource*>(&tuner.resource),nullptr,part);
}
}
