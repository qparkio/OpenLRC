#include "GameTrackCamera.h"
#include "GameApplicationSceneLoading.h"
#include "gui/GameCarViewer.h"
#include "game/GameTrackStorage.h"
#include "game/GamePhysicalVector.h"
#include "game/GameReplayOrientation.h"
#include "game/ScoreAffineTransform.h"
#include "recovery/foundation_file_streams.h"
#include <algorithm>
#include <climits>
#include <cstring>
#include <new>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
using lrc_score_host::scoreAllocator;

template<class T> T* allocateCameraStorage(NativeScoreAllocator* allocator, unsigned count) {
    if (!count) return nullptr;
    if (count > INT_MAX / sizeof(T)) throw foundation::StreamError("Invalid camera array size");
    auto* p = allocator->methods->allocate(allocator, count * sizeof(T));
    if (!p) throw std::bad_alloc();
    return static_cast<T*>(p);
}

template<class T> T& nextEntry(ScoreNativeTable<T>& table) {
    if (table.count < 0 || table.count >= INT_MAX / int(sizeof(T)) - 8)
        throw foundation::StreamError("Invalid camera catalog size");
    const auto at = table.appendUninitialized(1);
    if (at < 0) throw std::bad_alloc();
    return *::new(table.entries + at) T{};
}

// Register the zeroed object with the catalog before following a stream or
// allocating its children. The catalog then owns every partial read as well.
template<class T> T* addController(ScoreNativeTable<T*>& list, NativeScoreAllocator* allocator) {
    auto& slot = nextEntry(list);
    slot = ::new(allocateCameraStorage<T>(allocator, 1)) T{};
    return slot;
}
struct CameraLoad {
    NativeTrackCameraCatalog& catalog;
    bool complete = false;
    explicit CameraLoad(NativeTrackCameraCatalog& target) : catalog(target) {
        ClearGameTrackCameraCatalog(catalog);
    }
    ~CameraLoad() { if (!complete) ClearGameTrackCameraCatalog(catalog); }
};

double cameraTanDouble(double angle) {
    return math::TanDouble(GameCarViewerServices::Required().math, angle);
}
float cameraTanFloat(float angle) {
    return math::TanFloat(GameCarViewerServices::Required().math, angle);
}

void __fastcall evaluatePool(NativePreviewCameraController* base, void*, float time,
        const NativeScoreVector*, NativeScoreVector* eye, float* orientation, float* lens) {
    auto& pool = *static_cast<NativeTrackCameraPoolController*>(base);
    auto* animation = pool.selected;
    animation->methods->advance(animation, time);
    // Advancing the animation can select a different track.
    animation = pool.selected;
    NativeScoreTransform inverse{}, pose{};
    animation->methods->transform(animation, &inverse, &pose);
    NativeReplaySample sample{};
    EncodeReplayPose(sample, pose, OrientationSource::Pool);
    *eye = sample.position;
    std::copy_n(sample.quaternion, 4, orientation);
    *lens = pool.lens;
}

float poolLens(float degrees) {
    return float(1.0 / cameraTanDouble(CarViewerRadians(degrees) * .5));
}
void setFollowScale(NativeTrackCameraPoseController* pose, float scale) {
    for (unsigned i = 0; i < pose->count; ++i) {
        auto& follow = pose->keys[i].lens30;
        const double scaled = double(follow) * scale;
        follow = !(scaled >= 0) ? 0.f : scaled > 1 ? 1.f : float(scaled);
    }
}
void setFollow(NativeTrackCameraPoseController* pose, float follow) {
    const float value = follow < 0 ? 0.f : follow < 1 ? follow : 1.f;
    for (unsigned i = 0; i < pose->count; ++i) pose->keys[i].lens30 = value;
}
void setFov(NativeTrackCameraPoseController* pose, float fov) {
    const float lens = poolLens(fov);
    for (unsigned i = 0; i < pose->count; ++i) pose->keys[i].lens2C = lens;
}

struct CameraBounds {
    using Vector = vehicle_math::Vector;
    Vector low{FLT_MAX, FLT_MAX, FLT_MAX};
    Vector high{-FLT_MAX, -FLT_MAX, -FLT_MAX};
    void include(Vector point) {
        low.x = std::min(low.x, point.x);
        low.y = std::min(low.y, point.y);
        low.z = std::min(low.z, point.z);
        high.x = std::max(high.x, point.x);
        high.y = std::max(high.y, point.y);
        high.z = std::max(high.z, point.z);
    }
    NativeScoreVector center() const { return ((high + low) * .5).store(); }
    Vector halfExtent() const { return (high - low) * .5; }
};

NativeCameraBox cameraBox(const NativeScoreTransform& world, const ScoreNativeTable<NativeScoreVector>& points) {
    CameraBounds bounds;
    for (int i = 0; i < points.count; ++i) bounds.include(points.entries[i]);
    const auto radius = bounds.halfExtent().store();
    const auto center = TransformLocalPoint(world, bounds.center());
    auto pose = world;
    pose.columns[9] = center.x;
    pose.columns[10] = center.y;
    pose.columns[11] = center.z;
    return {InverseCameraTransform(pose), {radius.x, radius.y, radius.z}};
}

NativeCameraSphere cameraSphere(const NativeScoreTransform& world, const ScoreNativeTable<NativeScoreVector>& points) {
    using namespace vehicle_math;
    CameraBounds bounds;
    const auto translation = axis(world, 3);
    for (int i = 0; i < points.count; ++i)
        bounds.include((rotate(world, points.entries[i]) + translation).store());
    if (bounds.low.x > bounds.high.x || bounds.low.y > bounds.high.y || bounds.low.z > bounds.high.z) {
        const double radius = (axis(world, 0) + translation).length();
        return {translation.store(), float(radius), float(radius * radius)};
    }
    const double radius = bounds.halfExtent().length() * .57735026f;
    return {bounds.center(), float(radius), float(radius * radius)};
}

core::CameraPoseKey staticCameraKey(NativeScoreTransform pose, float radians, float follow) {
    NativeReplaySample sample{};
    EncodeReplayPose(sample, pose, OrientationSource::TrackKey);
    core::CameraPoseKey key{};
    std::copy_n(sample.quaternion, 4, key.orientation.begin());
    key.position = key.distancePosition = {sample.position.x, sample.position.y, sample.position.z};
    key.unspecified28 = 0x3f800000u;
    key.lens2C = float(1.0 / cameraTanFloat(radians * .5f));
    key.lens30 = follow;
    return key;
}

void __fastcall resetPool(NativePreviewCameraController* value,void*) { //006e7424
    auto* animation=static_cast<NativeTrackCameraPoolController*>(value)->selected;
    if (animation) animation->methods->reset(animation);
}
std::int32_t __fastcall poolIdentifier(NativePreviewCameraController* value,void*) { //004dfdb4
    return static_cast<NativeTrackCameraPoolController*>(value)->identifier;
}
std::int32_t __fastcall poolPriority(NativePreviewCameraController* value,void*) { //00401db0
    return static_cast<NativeTrackCameraPoolController*>(value)->priority;
}
std::uint8_t __fastcall poolAvailable(NativePreviewCameraController* value,void*) { //006e740c
    auto* pool=static_cast<NativeTrackCameraPoolController*>(value);
    return pool->object&&pool->selected;
}

NativePreviewCameraControllerMethods poolMethods = {
    reinterpret_cast<decltype(poolMethods.reset)>(&resetPool),
    reinterpret_cast<decltype(poolMethods.evaluate)>(&evaluatePool),
    reinterpret_cast<std::uintptr_t>(&poolIdentifier),
    reinterpret_cast<decltype(poolMethods.priority)>(&poolPriority),
    reinterpret_cast<decltype(poolMethods.available)>(&poolAvailable)
};

NativeTrackCameraPoolController* addPool(NativeTrackCameraCatalog& catalog, const char* name) {
    auto* pool = addController(catalog.pools, scoreAllocator);
    pool->methods = &poolMethods;
    track_storage::Initialize(pool->name, true);
    lrc_score_host::assignString(&pool->name, name);
    pool->identifier = -1;
    return pool;
}

NativePreviewCameraRecord& addPlacement(NativeTrackCameraCatalog& catalog, const char* name, int type) {
    auto& record = nextEntry<NativePreviewCameraRecord>(catalog);
    record.controllers.initialize(scoreAllocator);
    record.type = type;
    record.sphere = {{}, -1, -1};
    track_storage::Initialize(record.name, true);
    lrc_score_host::assignString(&record.name, name);
    return record;
}

void visitSectorNodes(NativeGameSectorNode* node, NativeTrackCameraCatalog& catalog,
                      const char* source, const char* target, int type) {
    if (!node) return;
    if (node->name && !::_stricmp(node->name, source)) {
        if (const auto* mesh = GameSectorNodeGeometry(node)) {
            auto& record = addPlacement(catalog, target, type);
            if (type == 0) record.box = cameraBox(node->world, mesh->positions);
            else record.sphere = cameraSphere(node->world, mesh->positions);
        }
    }
    for (int i = 0; i < node->children.count; ++i)
        visitSectorNodes(node->children.entries[i], catalog, source, target, type);
}

void linkByName(NativeTrackCameraCatalog& catalog, const char* area,
                NativePreviewCameraController* controller) {
    for (int i = catalog.count - 1; i >= 0; --i) {
        auto& placement = catalog.entries[i];
        if (!::_stricmp(track_storage::Text(placement.name), area))
            nextEntry(placement.controllers) = controller;
    }
}


bool loadCameraFile(NativeTrackCameraFile& file, const char* filename) {
    auto& files = GameFoundationBridge::Required().Files();
    auto* handle = files.Open(filename, 0x11);
    if (!handle) return false;
    foundation::FileInput input(handle);
    struct CloseFile {
        foundation::FileSystemRegistry& files;
        foundation::FileHandle* handle;
        ~CloseFile() { files.Close(handle); }
    } closer{files, handle};
    struct Header { std::uint32_t magic, version, bytes, controllers, names, keys; } header;
    input.Read(&header, sizeof(header));
    if (header.magic != 0x4d414361u || header.version != 0x100u || header.bytes != sizeof(header)
            || !header.controllers || !header.names) return false;

    using Controller = NativeTrackCameraPoseController;
    if (header.controllers > (INT_MAX - sizeof(unsigned)) / sizeof(Controller))
        throw foundation::StreamError("Invalid camera controller count");
    // The catalog destructor reads this count just before the array. Update
    // it after each successful initialization for exception-safe cleanup.
    auto* cookie = allocateCameraStorage<unsigned>(scoreAllocator,
        1 + header.controllers * (sizeof(Controller) / sizeof(unsigned)));
    *cookie = 0;
    file.controllers = reinterpret_cast<Controller*>(cookie + 1);
    for (; *cookie < header.controllers; ++*cookie) {
        auto* controller = ::new(file.controllers + *cookie) Controller{};
        InitializeGameTrackCameraPose(*controller);
        controller->borrowedBuffers = 1;
    }
    file.names = allocateCameraStorage<char>(scoreAllocator, header.names);
    file.keys = allocateCameraStorage<core::CameraPoseKey>(scoreAllocator, header.keys);
    input.Read(file.names, header.names);
    if (header.keys) input.Read(file.keys, header.keys * sizeof(*file.keys));
    for (unsigned i = 0; i < header.controllers; ++i) {
        struct Entry { unsigned name, count, keys, flags; } entry;
        input.Read(&entry, sizeof(entry));
        if (entry.name >= header.names || !std::memchr(file.names + entry.name, 0, header.names - entry.name)
                || entry.keys > header.keys || entry.count > header.keys - entry.keys)
            throw foundation::StreamError("Invalid camera file entry");
        auto& controller = file.controllers[i];
        controller.name = file.names + entry.name;
        controller.keys = file.keys ? file.keys + entry.keys : nullptr;
        controller.count = entry.count;
        controller.flags = entry.flags;
    }
    file.count = header.controllers;
    return true;
}

void linkController(NativeTrackCameraCatalog& catalog, const foundation::DataBlock& block,
                    int areaId, NativePreviewCameraController* controller) {
    for (int i = 0; i < block.ParamCount(); ++i)
        if (block.FindName(block.ParamName(i)) == areaId &&
            block.GetParamType(i) == foundation::ParamType::String)
            linkByName(catalog, block.GetStr(i), controller);
}
} // namespace

NativePreviewCameraControllerMethods& GameTrackCameraPoolMethods() { return poolMethods; }


// The scene flare reader also uses the padded string prefix.
NativeScoreString* __fastcall ReadGameCameraString(NativeCameraInput* input, void*, NativeScoreString* result) {
    track_storage::Initialize(*result, true);
    try {
        std::uint32_t length;
        input->methods->read(input, &length, 4);
        if (length >= INT_MAX) throw foundation::StreamError("Invalid camera string length");
        const auto size = length + 1;
        auto* heap = result->allocator;
        result->characters = allocateCameraStorage<char>(heap, size);
        result->capacity = heap->methods->blockSize(heap, result->characters);
        result->count = size;
        if (length) input->methods->read(input, result->characters, length);
        if (length & 3) input->methods->seekRelative(input, 4 - (length & 3));
        result->characters[length] = 0;
        return result;
    } catch (...) {
        track_storage::Release(*result);
        throw;
    }
}

namespace {
template<class T> T readValue(foundation::ByteInput& input) {
    T value;
    input.Read(&value, sizeof(value));
    return value;
}
std::string readName(foundation::ByteInput& input, bool padded) {
    auto length = readValue<unsigned>(input);
    if (length >= INT_MAX) throw foundation::StreamError("Invalid camera name length");
    std::string name;
    char buffer[512];
    const int padding = padded ? (4 - (length & 3)) & 3 : 0;
    while (length) {
        const auto n = std::min<unsigned>(length, sizeof(buffer));
        input.Read(buffer, n);
        name.append(buffer, n);
        length -= n;
    }
    if (padding) input.Read(buffer, padding);
    return name;
}

struct CameraLink {
    NativeTrackCameraPoseController* pose;
    int area;
};

bool loadBinaryCameras(NativeTrackCameraCatalog& catalog, foundation::ByteInput& input) {
    if (readValue<unsigned>(input) != 0x20050523u) return false;
    const auto count = readValue<int>(input);
    if (count < 0 || count > INT_MAX / int(sizeof(int))) return false;
    // IDs in the file include camera records. Only area IDs may be referenced.
    // Postpone the numeric links so cameras can precede their areas.
    std::vector<int> areas;
    std::vector<CameraLink> links;
    int anywhere = -1;
    int identifier = 0;
    for (int i = 0; i < count; ++i) {
        const int type = readValue<int>(input);
        areas.push_back(-1);
        if (type == 4) {
            auto* pool = addPool(catalog, readName(input, true).c_str());
            pool->identifier = identifier++;
            pool->lens = poolLens(readValue<float>(input));
            pool->priority = readValue<int>(input);
            const int areaCount = readValue<int>(input);
            if (areaCount < 0) return false;
            for (int j = 0; j < areaCount; ++j) {
                const auto area = readName(input, true);
                if (anywhere < 0 && !::_stricmp(area.c_str(), "anywhere")) {
                    anywhere = catalog.count;
                    addPlacement(catalog, "anywhere", 2);
                }
                linkByName(catalog, area.c_str(), pool);
            }
            continue;
        }
        // Other record kinds are marker words with no payload.
        if (type < 0 || type > 2) continue;
        if (readValue<unsigned>(input) != 0x05051514u) return false;
        const auto name = readName(input, false);
        const auto world = readValue<NativeScoreTransform>(input);
        const auto extent = readValue<NativeScoreVector>(input);
        if (type == 0) {
            areas.back() = catalog.count;
            auto& box = addPlacement(catalog, name.c_str(), 0);
            box.box = {InverseCameraTransform(world), {extent.x, extent.y, extent.z}};
        } else if (type == 2) {
            areas.back() = catalog.count;
            auto& sphere = addPlacement(catalog, name.c_str(), 1);
            sphere.sphere = {{world.columns[9], world.columns[10], world.columns[11]},
                             extent.x, extent.x * extent.x};
        } else {
            auto* heap = GameFoundationBridge::Required().TemporaryAllocator();
            auto* pose = addController(catalog.poses, heap);
            InitializeGameTrackCameraPose(*pose);
            pose->identifier = identifier++;
            pose->name = allocateCameraStorage<char>(lrc_score_host::stringAllocator, name.size() + 1);
            std::memcpy(pose->name, name.c_str(), name.size() + 1);

            const int areaCount = readValue<int>(input);
            if (areaCount < 0 || areaCount > INT_MAX / int(sizeof(CameraLink))) return false;
            for (int j = 0; j < areaCount; ++j) {
                const int area = readValue<int>(input);
                if (area < 0 || area >= count) return false;
                links.push_back({pose, area});
            }
            const auto radians = readValue<float>(input);
            const auto follow = readValue<float>(input);
            pose->priority = readValue<int>(input);
            pose->nearestSegment = readValue<std::uint8_t>(input);
            const int mode = readValue<int>(input);
            readValue<std::uint8_t>(input);
            if (readValue<std::uint8_t>(input)) links.push_back({pose, -1});
            if (readValue<int>(input)) {
                pose->count = readValue<unsigned>(input);
                if (pose->count > INT_MAX / sizeof(core::CameraPoseKey)) return false;
                pose->keys = allocateCameraStorage<core::CameraPoseKey>(heap, pose->count);
                if (pose->count) input.Read(pose->keys, pose->count * sizeof(*pose->keys));
                pose->flags = readValue<unsigned>(input);
            } else {
                pose->count = 1;
                pose->keys = allocateCameraStorage<core::CameraPoseKey>(heap, 1);
                *pose->keys = staticCameraKey(world, radians, mode == 2 ? follow : 0.f);
            }
            if (pose->count == 1) pose->nearestSegment = 0;
        }
    }

    for (const auto& link : links) {
        if (link.area < 0 && anywhere < 0) {
            anywhere = catalog.count;
            addPlacement(catalog, "anywhere", 2);
        }
        const int index = link.area < 0 ? anywhere : areas[link.area];
        if (index < 0) return false;
        nextEntry(catalog.entries[index].controllers) = link.pose;
    }
    return true;
}
} // namespace

std::uint8_t LoadGameTrackCameraBinary(NativeTrackCameraCatalog& catalog, foundation::ByteInput& input) {
    CameraLoad load(catalog);
    load.complete = loadBinaryCameras(catalog, input);
    return load.complete;
}

std::uint8_t LoadGameTrackCameraDescription(NativeTrackCameraCatalog& catalog,
    const foundation::DataBlock& definitions) { //006eb838
    CameraLoad load(catalog);
    auto& engine=GameApplicationSceneLoadingServices::Required().engine;
    auto& foundation=GameFoundationBridge::Required();
    for (std::int32_t areaIndex=0;areaIndex<definitions.BlockCount();++areaIndex) {
        const auto& area=*definitions.GetBlock(areaIndex);
        if (::_stricmp(area.BlockName(),"area")) continue;
        const std::string prefix = area.GetStr("prefix", "");
        const auto* filename=area.GetStr("dag",nullptr);
        NativeGameSectorTree tree;
        engine.InitializeSectorTree(tree);
        struct TreeLifetime {
            GameApplicationSceneLoadingEngine& engine;
            NativeGameSectorTree& tree;
            ~TreeLifetime() { engine.DestroySectorTree(tree); }
        } treeLifetime{engine,tree};
        if (filename) {
            if (!engine.LoadSectorTree(filename,tree,2,1)) {
                foundation.Diagnostics().SetContext("../..\\prog/engine/core\\advcamera.cpp",0x24e);
                foundation.Diagnostics().FatalWithShutdown("cannot open scene <%s>",filename);
            }
            engine.UpdateSectorTree(tree.root);
        }
        for (std::int32_t index=0;index<area.BlockCount();++index) {
            const auto& block=*area.GetBlock(index);
            const auto* name=block.BlockName();
            const std::string target = prefix + block.GetStr("name", "");
            if (!::_stricmp(name, "box") || !::_stricmp(name, "sphere")) {
                visitSectorNodes(tree.root, catalog, block.GetStr("src_name", ""), target.c_str(),
                                 !::_stricmp(name, "box") ? 0 : 1);
            } else if (!::_stricmp(name, "anywhere")) {
                addPlacement(catalog, target.c_str(), 2);
            } else if (!::_stricmp(name, "event")) {
                addPlacement(catalog, target.c_str(), 3);
            }
        }
    }

    for (std::int32_t cameraIndex=0;cameraIndex<definitions.BlockCount();++cameraIndex) {
        const auto& block=*definitions.GetBlock(cameraIndex);
        if (::_stricmp(block.BlockName(),"camera")) continue;
        const auto* path=block.GetStr("cam",nullptr);
        if (!path) { block.BlockName(); continue; }
        auto* file = addController(catalog.files, scoreAllocator);
        if (!loadCameraFile(*file, path)) {
            --catalog.files.count;
            DestroyGameTrackCameraFile(file, nullptr, 1);
            continue;
        }
        for (std::int32_t index=0;index<block.BlockCount();++index) {
            const auto& description=*block.GetBlock(index);
            const auto* name=description.BlockName();
            NativeTrackCameraPoseController* pose=nullptr;
            for (std::uint32_t candidate=0;candidate<file->count;++candidate)
                if (!::_stricmp(name,file->controllers[candidate].name)) {
                    pose=file->controllers+candidate;
                    break;
                }
            if (!pose) { description.BlockName(); continue; }
            if (description.GetReal("follow",-1.0f)<0.0f) {
                if (description.GetReal("follow_scale",-1.0f)>=0.0f)
                    setFollowScale(pose,description.GetReal("follow_scale",0.0f));
            } else setFollow(pose,description.GetReal("follow",0.0f));
            if (description.GetReal("fov",-1.0f)>0.0f) setFov(pose,description.GetReal("fov",0.0f));
            pose->priority=description.GetInt("priority",0);
            pose->nearestSegment=description.GetBool("linear",0);
            const auto areaId=description.FindName("area");
            if (areaId>=0) linkController(catalog,description,areaId,pose);
        }
    }

    for (std::int32_t blockIndex=0;blockIndex<definitions.BlockCount();++blockIndex) {
        const auto& block=*definitions.GetBlock(blockIndex);
        if (::_stricmp(block.BlockName(),"poolCamera")) continue;
        for (std::int32_t index=0;index<block.BlockCount();++index) {
            const auto& description=*block.GetBlock(index);
            const auto areaId=description.FindName("area");
            if (areaId<0) continue;
            auto* pool = addPool(catalog, description.BlockName());
            const auto fov=description.GetReal("fov",-1.0f);
            if (fov<=0.0f) std::memcpy(&pool->lens,&GameCarViewerServices::Required().state.perspectiveScale,4);
            else pool->lens=poolLens(fov);
            pool->priority=description.GetInt("priority",0);
            linkController(catalog,description,areaId,pool);
        }
    }
    std::int32_t identifier=0;
    auto limit=catalog.files.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* file=catalog.files.entries[index];
        if (file->count) {
            for (std::uint32_t pose=0;pose<file->count;++pose)
                file->controllers[pose].identifier=identifier++;
            limit=catalog.files.count;
        }
    }
    for (std::int32_t index=0;index<catalog.pools.count;++index)
        catalog.pools.entries[index]->identifier=identifier++;
    load.complete = true;
    return 1;
}

NativeGameSectorGeometry* __fastcall GameSectorNodeGeometry(NativeGameSectorNode* node) {
    if (!node || !node->object || !node->object->methods->isClass(node->object, 2)) return nullptr;
    return node->object->geometry;
}
}
