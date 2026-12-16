#include "game_resources.h"
#include <algorithm>
#include <array>

namespace lrc::resources {
namespace {
std::uint32_t ReadWord(ResourcePackInput& input) {
    std::uint32_t value;
    input.Read(&value, sizeof value);
    return value;
}
std::string ReadName(ResourcePackInput& input) {
    std::uint8_t length;
    input.Read(&length, 1);
    std::array<char, 256> text{};
    input.Read(text.data(), length);
    // Names are length-prefixed on disk but passed as C strings to NameMap.
    return text.data();
}
void ReadMagic(ResourcePackInput& input) {
    if (ReadWord(input) != 0x30505247)
        throw foundation::StreamError("GRP0 signature");
}
}

std::int32_t GameResources::FindType(std::uint32_t classId, std::int32_t canonicalId) const {
    for (std::size_t i = 0; i < types_.size(); ++i)
        if (types_[i].classId == classId && types_[i].canonicalResourceId == canonicalId)
            return static_cast<std::int32_t>(i);
    return -1;
}

void GameResources::ScanPack(const char* filename) {
    if (!host_) throw std::logic_error("GameResources requires a file host");
    auto input = host_->OpenPack(filename);
    if (!input) return;
    ReadMagic(*input);

    const auto packIndex = static_cast<std::int32_t>(packs_.size());
    packs_.push_back({filename ? filename : ""});
    auto& pack = packs_.back();
    pack.classEntryCount = static_cast<std::int32_t>(ReadWord(*input));
    for (std::int32_t i = 0; i < pack.classEntryCount; ++i) {
        const auto classId = ReadWord(*input);
        const auto canonicalName = ReadName(*input);
        const auto canonicalId = ResourceId(canonicalName.c_str());
        (void)ReadWord(*input); // Payload offset is needed only when loading.
        const auto typeIndex = FindType(classId, canonicalId);
        if (typeIndex < 0) {
            types_.push_back({classId, canonicalId, packIndex});
        } else {
            auto& type = types_[typeIndex];
            if (type.classPackIndex < 0 ||
                pack.classEntryCount < packs_.at(type.classPackIndex).classEntryCount)
                type.classPackIndex = packIndex;
        }
    }

    const auto resourceCount = static_cast<std::int32_t>(ReadWord(*input));
    for (std::int32_t i = 0; i < resourceCount; ++i) {
        const auto resourceName = ReadName(*input);
        const auto id = ResourceId(resourceName.c_str());
        const auto classId = ReadWord(*input);
        const auto canonicalName = ReadName(*input);
        const auto canonicalId = ResourceId(canonicalName.c_str());
        input->BeginBlock();
        input->EndBlock(); // Scanning does not intern dependency names.
        RegisterResource(id, classId, canonicalId, packIndex);
    }
}

void GameResources::RegisterResource(std::int32_t id, std::uint32_t classId,
    std::int32_t canonicalId, std::int32_t packIndex) {
    for (auto& record : records_) {
        if (record.id != id) continue;
        const auto& type = types_[record.typeIndex];
        if (type.classId != classId || type.canonicalResourceId != canonicalId) {
            // Formatting the native diagnostic also calls the class-name
            // virtual methods, even though no factory dispatch will follow.
            const auto oldClassName = ClassName(type.classId);
            const auto newClassName = ClassName(classId);
            throw ResourceError("Conflicting GRP resource " + ResourceName(id) +
                " (" + oldClassName + ", " + newClassName + ")");
        }
        if (packs_.at(packIndex).classEntryCount < packs_.at(record.dataPackIndex).classEntryCount)
            record.dataPackIndex = packIndex;
        return;
    }
    auto typeIndex = FindType(classId, canonicalId);
    if (typeIndex < 0) {
        typeIndex = static_cast<std::int32_t>(types_.size());
        types_.push_back({classId, canonicalId, -1});
    }
    records_.push_back({id, typeIndex, packIndex});
}

bool GameResources::ProcessPackResources(std::int32_t packIndex) {
    auto& pack = packs_.at(packIndex);
    if (pack.pendingResources.empty() ||
        pack.cursor >= static_cast<std::int32_t>(pack.pendingResources.size()))
        return false;

    while (pack.cursor < static_cast<std::int32_t>(pack.pendingResources.size())) {
        const auto id = pack.pendingResources.at(pack.cursor++);
        const auto referenceCount = pack.pendingResources.at(pack.cursor++);
        const auto* references = pack.pendingResources.data() + pack.cursor;
        pack.cursor += referenceCount;
        const auto* record = FindRecord(id);
        if (!record) continue;
        const auto type = types_[record->typeIndex];
        if (auto* factory = FindFactory(type.classId)) {
            // Advance before the callback. A nested EnsureLoaded may process
            // more entries from this same pack and change its live cursor.
            factory->CreateResource(id, type.canonicalResourceId, references, referenceCount);
        } else {
            const auto name = ClassName(type.classId); // Native does a second lookup.
            if (fatalOnMissingFactory_)
                throw ResourceError("No factory for resource " + ResourceName(id) + " (" + name + ")");
        }
    }
    return true;
}

void GameResources::ReadPack(std::int32_t packIndex) {
    auto& pack = packs_.at(packIndex);
    if (pack.filename.empty()) return;
    if (!host_) throw std::logic_error("GameResources requires a file host");
    auto input = host_->OpenPack(pack.filename.c_str());
    if (!input) return;
    ReadMagic(*input);

    struct ClassEntry {
        std::uint32_t classId;
        std::int32_t canonicalId, payloadOffset;
    };
    std::vector<ClassEntry> entries;
    const auto entryCount = static_cast<std::int32_t>(ReadWord(*input));
    for (std::int32_t i = 0; i < entryCount; ++i) {
        const auto classId = ReadWord(*input);
        const auto name = ReadName(*input);
        const auto canonicalId = ResourceId(name.c_str());
        entries.push_back({classId, canonicalId, static_cast<std::int32_t>(ReadWord(*input))});
    }
    const auto descriptorsOffset = input->Tell();
    for (const auto& entry : entries) {
        if (!entry.payloadOffset) continue;
        input->SeekTo(entry.payloadOffset);
        if (auto* factory = FindFactory(entry.classId)) {
            factory->ReadResourceData(entry.canonicalId, *input);
        } else {
            const auto name = ClassName(entry.classId);
            if (fatalOnMissingFactory_)
                throw ResourceError("No factory for resource data " + ResourceName(entry.canonicalId) + " (" + name + ")");
        }
    }

    input->SeekTo(descriptorsOffset);
    const auto resourceCount = static_cast<std::int32_t>(ReadWord(*input));
    for (std::int32_t i = 0; i < resourceCount; ++i) {
        const auto name = ReadName(*input);
        const auto id = ResourceId(name.c_str());
        (void)ReadWord(*input); // Catalog determines the class and canonical ID.
        const auto canonicalName = ReadName(*input);
        (void)ResourceId(canonicalName.c_str());
        input->BeginBlock();
        const auto referenceCount = static_cast<std::int32_t>(ReadWord(*input));
        pack.pendingResources.push_back(id);
        pack.pendingResources.push_back(referenceCount);
        const auto referencesStart = pack.pendingResources.size();
        if (referenceCount > 0)
            pack.pendingResources.resize(referencesStart + referenceCount, -1);
        for (std::int32_t j = 0; j < referenceCount; ++j) {
            const auto reference = ReadName(*input);
            pack.pendingResources[referencesStart + j] = ResourceId(reference.c_str());
        }
        input->EndBlock();
    }
    pack.cursor = 0;
    ProcessPackResources(packIndex);
}

void GameResources::LoadQueuedPack(std::int32_t packIndex) {
    if (packIndex < 0 || ProcessPackResources(packIndex)) return;
    if (std::find(loadingQueue_.begin(), loadingQueue_.end(), packIndex) != loadingQueue_.end())
        return;
    loadingQueue_.push_back(packIndex);
    ReadPack(packIndex);
}

void GameResources::EnsureLoaded(std::int32_t id) {
    const auto* record = FindRecord(id);
    if (!record) return;
    // Capture both indices before invoking any factory, as the original does.
    const auto dataPack = record->dataPackIndex;
    const auto classPack = types_[record->typeIndex].classPackIndex;
    const bool outermost = !loading_;
    loading_ = true;
    LoadQueuedPack(classPack);
    LoadQueuedPack(dataPack);
    if (!outermost) return;
    loading_ = false;
    for (const auto index : loadingQueue_) {
        auto& pack = packs_.at(index);
        std::vector<std::int32_t>().swap(pack.pendingResources);
        pack.cursor = 0;
    }
    std::vector<std::int32_t>().swap(loadingQueue_);
}
void GameResources::EnsureLoaded(const char* name) {
    EnsureLoaded(ResourceId(name));
}
}
