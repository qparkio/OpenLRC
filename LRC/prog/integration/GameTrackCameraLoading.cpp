#include "GameTrackCamera.h"
#include "GameApplicationSceneLoading.h"
#include "gui/GameCarViewer.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleNativeException.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "recovery/foundation_file_streams.h"
#include <cstring>
#include <new>

extern "C" {
void __cdecl lrcTrackCameraHandler006edd6c();
void __cdecl lrcTrackCameraHandler006e79cc();
void __cdecl lrcTrackCameraHandler006e84d8();
void __cdecl lrcTrackCameraHandler006f05d0();
}

namespace lrc::game {
namespace {
using lrc_score_host::defaultAllocator;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
const char cameraEmptyText[]=""; //009bc520
const char cameraAnywhereText[]="anywhere"; //00a01850
const char cameraAnywhereCapitalText[]="Anywhere"; //00a01894

// This token adapts precisely the two stream slots used by the camera
// kernels. The semantic ByteInput is borrowed, never overlaid as an old
// native input object or duplicated into another stream.
struct SemanticCameraInput : NativeCameraInput {
    foundation::ByteInput* source;
};
void __fastcall readInput(NativeCameraInput* input,void*,void* target,std::int32_t bytes) {
    static_cast<SemanticCameraInput*>(input)->source->Read(target,bytes);
}
void __fastcall seekInput(NativeCameraInput* input,void*,std::int32_t delta) {
    GameApplicationWorldServices::Required().engine.SeekInputRelative(
        *static_cast<SemanticCameraInput*>(input)->source,delta);
}
const NativeCameraInputMethods inputMethods={0,
    reinterpret_cast<decltype(inputMethods.read)>(&readInput),{0,0,0},
    reinterpret_cast<decltype(inputMethods.seekRelative)>(&seekInput)};
static_assert(offsetof(NativeCameraInputMethods,read)==0x04);
static_assert(offsetof(NativeCameraInputMethods,seekRelative)==0x14);

struct NativeCameraPoseCollection {
    ScoreNativeTable<std::int32_t> records;
    NativeTrackCameraPoseController* controller;
    std::uint8_t field14;
    std::uint8_t untouched15[3];
};
static_assert(sizeof(NativeCameraPoseCollection)==0x18);

void __cdecl cameraDeleteAny(void* storage) { //00401000
    GameFoundationBridge::Required().ReleaseAnyMemory(storage);
}
void __fastcall cameraFreeAny(void* storage) { //007a792c
    GameFoundationBridge::Required().ReleaseAnyMemory(storage);
}
void __fastcall cameraDestroyString(NativeScoreString* text) { //00402470
    track_storage::Release(*text);
}
void __fastcall cameraDestroyTab(const ScoreNativeTable<std::uint8_t>* table) { //0044301c
    if (table->entries) table->allocator->methods->release(table->allocator,table->entries);
}
NativeScoreString* __fastcall cameraAssignSourceString(NativeScoreString* target,void*,
    const NativeScoreString* source) { //005a131c,RET04
    lrc_score_host::assignString(target,track_storage::Text(*source));
    return target;
}
void* __cdecl cameraAllocate(std::uint32_t bytes,NativeScoreAllocator* memory) { //0065f48c
    return memory->methods->allocate(memory,bytes);
}
std::uint32_t __fastcall cameraReadWord(NativeCameraInput* input) { //006f0460
    std::uint32_t result;
    input->methods->read(input,&result,4);
    return result;
}
double __fastcall cameraReadFloat(NativeCameraInput* input) { //006f0474,FLD32/ST0
    float result;
    input->methods->read(input,&result,4);
    return result;
}
} //private stream adapters
NativeScoreString* __fastcall ReadGameCameraString(NativeCameraInput* input,void*,
    NativeScoreString* result) { //006a03f4,RET04
    track_storage::Initialize(*result,true);
    try {
        const auto length=cameraReadWord(input);
        const auto required=static_cast<std::int32_t>(length+1u);
        if (required<=result->capacity) {
            result->count=required;
        } else {
            auto* memory=result->allocator;
            auto* replacement=static_cast<char*>(memory->methods->reallocate(
                memory,result->characters,required));
            const auto capacity=memory->methods->blockSize(memory,replacement);
            if (replacement) {
                result->count=required;
                result->capacity=capacity;
                result->characters=replacement;
            }
        }
        input->methods->read(input,result->characters,static_cast<std::int32_t>(length));
        if (length&3u) input->methods->seekRelative(input,4-static_cast<std::int32_t>(length&3u));
        result->characters[length]=0;
        return result;
    } catch (...) { track_storage::Release(*result); throw; }
}
namespace {
ScoreNativeTable<std::uint8_t>* __fastcall cameraInitializeTab(
    ScoreNativeTable<std::uint8_t>* table,void*,NativeScoreAllocator* memory) { //006b0594
    table->initialize(memory);
    return table;
}
NativeCameraPoseCollection* __fastcall cameraConstructCollection(NativeCameraPoseCollection* value) {
    value->records.initialize(defaultAllocator); //006f0488,direct009b6a28
    value->controller=nullptr;
    value->field14=0;
    return value;
}
void __fastcall cameraDestroyCollection(NativeCameraPoseCollection* value,void*,std::uint32_t flags) {
    if (value->records.entries) value->records.allocator->methods->release(
        value->records.allocator,value->records.entries); //006e72a8
    if (flags&1u) cameraFreeAny(value);
}
NativeTrackCameraPoseController* __fastcall cameraConstructPose(NativeTrackCameraPoseController* value) {
    InitializeGameTrackCameraPose(*value); //006f04a4
    return value;
}
void* __cdecl cameraAllocateKeys(std::uint32_t bytes) { //006f04d8,direct009b6a38
    auto* memory=GameFoundationBridge::Required().TemporaryAllocator();
    return memory->methods->allocate(memory,bytes);
}
void __fastcall cameraLoadPoseKeys(NativeTrackCameraPoseController* value,void*,NativeCameraInput* input) {
    //006f04e8 publishes the new pointer before either following read; the
    //temporary allocation frame is already disarmed when Read can throw.
    input->methods->read(input,&value->count,4);
    const auto requested=value->count*52u;
    value->keys=static_cast<core::CameraPoseKey*>(cameraAllocateKeys(requested));
    const auto readBytes=value->count*52u; //reloaded after the allocator callback
    input->methods->read(input,value->keys,static_cast<std::int32_t>(readBytes));
    input->methods->read(input,&value->flags,4);
    value->borrowedBuffers=0;
}
void __fastcall cameraClearCatalog(NativeTrackCameraCatalog* value) {
    ClearGameTrackCameraCatalog(*value);
}
std::int32_t __fastcall cameraInsertArray(void** entries,std::int32_t* capacity,
    std::int32_t* count,NativeScoreAllocator* memory,std::int32_t at,std::int32_t added,
    std::int32_t stride,const void* source,std::int32_t growth) {
    return lrc_score_host::insertArray(entries,capacity,count,memory,at,added,stride,source,growth);
}
NativeScoreAllocator* __cdecl cameraRequiredStrings() {
    return GameFoundationBridge::Required().RequiredStringAllocator();
}
char* __fastcall cameraDuplicateString(const char* text,NativeScoreAllocator* memory) {
    if (!text) return nullptr; //007a7e74
    const auto bytes=static_cast<std::uint32_t>(std::strlen(text)+1);
    auto* copy=static_cast<char*>(memory->methods->allocate(memory,bytes));
    if (copy) std::memcpy(copy,text,bytes);
    return copy;
}
double __cdecl cameraTanDouble(double value) {
    return math::TanDouble(GameCarViewerServices::Required().math,value);
}
float __cdecl cameraTanFloat(float value) {
    return math::TanFloat(GameCarViewerServices::Required().math,value);
}
void* __cdecl cameraCopyMemory(void* target,const void* source,std::uint32_t bytes) {
    return std::memcpy(target,source,bytes);
}
std::int32_t __cdecl cameraCompareStrings(const char* left,const char* right) {
    return ::_stricmp(left,right);
}
void __fastcall resetPool(NativePreviewCameraController* value,void*) { //006e7424
    auto* animation=static_cast<NativeTrackCameraPoolController*>(value)->selected;
    animation->methods->reset(animation);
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
NativeTrackCameraPoolController* __fastcall cameraConstructPool(
    NativeTrackCameraPoolController* value,void*,const char* name) { //006ed81c
    value->methods=&GameTrackCameraPoolMethods();
    track_storage::Initialize(value->name,true);
    try {
        value->object=nullptr;
        value->selected=nullptr;
        lrc_score_host::assignString(&value->name,name);
        value->identifier=-1;
        value->priority=0;
        return value; //lens is assigned by each actual loader, not by this constructor
    } catch (...) { track_storage::Release(value->name); throw; }
}

// Complete stream, geometry, pool evaluation and x87 parameter bodies. The
// corresponding original ownership maps execute source funclets in these
// frames; all calls and literals refer to the same compiled owners.
void cameraNative006edd6c();
void cameraNative006e7430();
void cameraNative006e79cc();
void cameraNative006e84d8();
void cameraNative006f05d0();
void cameraNative006e7f68();
void cameraNative006e84b0();
void cameraNative006e8a74();
void cameraNative006ed6f4();
void cameraNative006ed754();
void cameraNative006ed7b4();
#include "GameTrackCameraBodies.inc"
#include "GameTrackCameraUnwindActions.inc"
#include "GameTrackCameraUnwindInfo.inc"

NativePreviewCameraControllerMethods poolMethods={
    reinterpret_cast<decltype(poolMethods.reset)>(&resetPool),
    reinterpret_cast<decltype(poolMethods.evaluate)>(&cameraNative006e7430),
    reinterpret_cast<std::uintptr_t>(&poolIdentifier),
    reinterpret_cast<decltype(poolMethods.priority)>(&poolPriority),
    reinterpret_cast<decltype(poolMethods.available)>(&poolAvailable)};

struct CameraStringLifetime {
    NativeScoreString& value;
    bool pending=true;
    ~CameraStringLifetime() { if (pending) track_storage::Release(value); }
    void Release() { pending=false; track_storage::Release(value); }
};
void constructText(NativeScoreString& value,const char* text,bool required) {
    track_storage::Initialize(value,required);
    try { lrc_score_host::assignString(&value,text); }
    catch (...) { track_storage::Release(value); throw; }
}

struct NativeCameraAreaDescriptor;
struct NativeCameraAreaMethods {
    std::int32_t (__thiscall* visit)(NativeCameraAreaDescriptor*,NativeGameSectorNode*);
};
struct NativeCameraAreaDescriptor {
    const NativeCameraAreaMethods* methods;
    NativeTrackCameraCatalog* catalog;
    NativeScoreString sourceName;
    NativeScoreString destinationName;
};
static_assert(sizeof(NativeCameraAreaDescriptor)==0x28);
const NativeCameraAreaMethods boxMethods={reinterpret_cast<decltype(boxMethods.visit)>(&cameraNative006e79cc)};
const NativeCameraAreaMethods sphereMethods={reinterpret_cast<decltype(sphereMethods.visit)>(&cameraNative006e84d8)};
void constructArea(NativeCameraAreaDescriptor& value,const NativeCameraAreaMethods& methods,
    NativeTrackCameraCatalog& catalog,const char* source,const char* destination) {
    value.methods=&methods;
    value.catalog=&catalog;
    track_storage::Initialize(value.sourceName,false); //006ed030/006ed270,direct strings
    try {
        if (source) lrc_score_host::assignString(&value.sourceName,source);
        track_storage::Initialize(value.destinationName,false);
        try { if (destination) lrc_score_host::assignString(&value.destinationName,destination); }
        catch (...) { track_storage::Release(value.destinationName); throw; }
    } catch (...) { track_storage::Release(value.sourceName); throw; }
}
void destroyArea(NativeCameraAreaDescriptor& value) { //006ed1d4/006ed414
    CameraStringLifetime source{value.sourceName};
    track_storage::Release(value.destinationName);
    source.Release();
}
struct AreaLifetime {
    NativeCameraAreaDescriptor& value;
    ~AreaLifetime() { destroyArea(value); }
};
std::uint8_t visitSectorNodes(NativeGameSectorNode* node,NativeCameraAreaDescriptor& descriptor,
    NativeGameSectorNode** result) { //006d7240,RET08
    const auto disposition=descriptor.methods->visit(&descriptor,node);
    if (result) *result=nullptr;
    if (disposition==-1) {
        if (result) *result=node;
        return 1;
    }
    if (disposition==1&&result) *result=node;
    auto limit=node->children.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* child=node->children.entries[index];
        if (child) {
            NativeGameSectorNode* matched;
            if (visitSectorNodes(child,descriptor,&matched)) {
                if (result) *result=matched;
                return 1;
            }
            limit=node->children.count;
        }
    }
    return 0;
}

void copyPlacement(NativePreviewCameraRecord& target,const NativePreviewCameraRecord& source) {
    track_storage::CopyConstruct(target.name,source.name);
    try {
        std::memcpy(target.untouched10,source.untouched10,sizeof(target.untouched10));
        target.type=source.type;
        target.controllers.initialize(source.controllers.allocator);
        if (source.controllers.count) {
            auto* memory=source.controllers.allocator;
            auto* values=static_cast<NativePreviewCameraController**>(memory->methods->allocate(
                memory,static_cast<std::uint32_t>(source.controllers.count)*4u));
            const auto bytes=memory->methods->blockSize(memory,values);
            target.controllers.entries=values;
            if (!values) return;
            target.controllers.capacity=bytes>>2;
        }
        target.controllers.count=source.controllers.count;
        if (source.controllers.count) std::memcpy(target.controllers.entries,source.controllers.entries,
            static_cast<std::uint32_t>(source.controllers.count)*4u);
    } catch (...) { track_storage::Release(target.name); throw; }
}
void appendPlacement(NativeTrackCameraCatalog& table,const NativePreviewCameraRecord& source) {
    auto at=table.count;
    const auto required=at+1;
    if (table.capacity>=required) {
        table.count=required;
    } else {
        const auto requested=required>table.capacity+8?required:table.capacity+8;
        auto* previous=table.entries;
        const auto fits=table.allocator->methods->hasCapacity(table.allocator,previous,
            static_cast<std::uint32_t>(requested)*0x60u);
        const auto bytes=table.allocator->methods->blockSize(table.allocator,previous);
        if (fits) {
            at=table.count;
            table.capacity=bytes/0x60u;
            table.entries=reinterpret_cast<NativePreviewCameraRecord*>(static_cast<std::uintptr_t>(fits));
            ++table.count;
        } else {
            at=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
                &table.count,table.allocator,table.count,1,0x60,&source,8);
            if (at<0) return;
        }
    }
    auto* entry=table.entries+at;
    if (entry) copyPlacement(*entry,source);
}
void appendNamedPlacement(NativeTrackCameraCatalog& catalog,const foundation::DataBlock& block,
    const NativeScoreString& prefix,std::int32_t type) {
    NativePreviewCameraRecord placement;
    track_storage::Initialize(placement.name,true);
    placement.controllers.initialize(scoreAllocator);
    struct RecordLifetime {
        NativePreviewCameraRecord& value;
        ~RecordLifetime() { DestroyGameTrackCameraRecord(&value,nullptr); }
    } placementLifetime{placement};
    const std::uint32_t sentinel=0xbf800000u;
    std::memcpy(placement.untouched10+0x0c,&sentinel,4); //+1c
    std::memcpy(placement.untouched10+0x10,&sentinel,4); //+20
    {
        NativeScoreString name;
        constructText(name,block.GetStr("name",""),true);
        CameraStringLifetime nameLifetime{name};
        NativeScoreString combined;
        track_storage::ConcatConstruct(combined,prefix,name);
        CameraStringLifetime combinedLifetime{combined};
        cameraAssignSourceString(&placement.name,nullptr,&combined);
    }
    placement.type=type;
    appendPlacement(catalog,placement);
}

NativeTrackCameraFile* constructCameraFile(NativeTrackCameraFile* value,const char* filename) {
    auto& foundation=GameFoundationBridge::Required();
    auto* handle=foundation.Files().Open(filename,0x11); //006ed4b0
    foundation::FileInput input(handle);
    struct CloseBeforeInput {
        foundation::FileSystemRegistry& files;
        foundation::FileHandle*& handle;
        ~CloseBeforeInput() { if (handle) { files.Close(handle); handle=nullptr; } }
    } closer{foundation.Files(),handle};
    if (!handle) {
        value->names=nullptr;
        value->keys=nullptr;
        value->controllers=nullptr;
        value->count=0;
        return value;
    }
    struct Header { std::uint32_t magic,version,bytes,controllers,names,keys; } header;
    input.Read(&header,0x18);
    if (header.magic!=0x4d414361u||header.version!=0x100u||header.bytes!=0x18u) {
        value->names=nullptr;
        value->keys=nullptr;
        value->controllers=nullptr;
        value->count=0;
        return value;
    }
    value->count=header.controllers;
    auto* cookie=static_cast<std::uint32_t*>(scoreAllocator->methods->allocate(scoreAllocator,
        header.controllers*0x3cu+4u));
    NativeTrackCameraPoseController* controllers=nullptr;
    if (cookie) {
        *cookie=header.controllers;
        controllers=reinterpret_cast<NativeTrackCameraPoseController*>(cookie+1);
        std::uint32_t constructed=0;
        try {
            for (;constructed<header.controllers;++constructed) {
                ::new(controllers+constructed) NativeTrackCameraPoseController;
                InitializeGameTrackCameraPose(controllers[constructed]);
            }
        } catch (...) {
            DestroyPhysicalArray(controllers,0x3c,constructed,
                reinterpret_cast<NativePhysicalElementDestructor>(&DestroyGameTrackCameraPose));
            throw; //the original constructor iterator does not free this array cookie
        }
    }
    value->controllers=controllers;
    value->names=static_cast<char*>(scoreAllocator->methods->allocate(scoreAllocator,header.names));
    value->keys=static_cast<core::CameraPoseKey*>(scoreAllocator->methods->allocate(scoreAllocator,header.keys*52u));
    input.Read(value->names,static_cast<std::int32_t>(header.names));
    input.Read(value->keys,static_cast<std::int32_t>(header.keys*52u));
    for (std::uint32_t index=0;index<header.controllers;++index) {
        struct Entry { std::uint32_t name,count,keys,flags; } entry;
        auto* controller=value->controllers+index; //captured before this read, as006ed605
        input.Read(&entry,0x10);
        controller->name=value->names+entry.name;
        controller->keys=value->keys+entry.keys;
        controller->count=entry.count;
        controller->flags=entry.flags;
        controller->borrowedBuffers=1;
    }
    return value;
}

void linkController(NativeTrackCameraCatalog& catalog,const foundation::DataBlock& block,
    std::int32_t areaId,NativePreviewCameraController* controller) {
    for (std::int32_t parameter=0;parameter<block.ParamCount();++parameter) {
        if (block.FindName(block.ParamName(parameter))!=areaId||
            block.GetParamType(parameter)!=foundation::ParamType::String) continue;
        const auto* area=block.GetStr(parameter);
        for (auto index=catalog.count-1;index>=0;--index) {
            auto& placement=catalog.entries[index];
            if (!::_stricmp(track_storage::Text(placement.name),area)) placement.controllers.append(controller);
        }
    }
}
void setFollowScale(NativeTrackCameraPoseController* value,float scale) {
    reinterpret_cast<void (__thiscall*)(NativeTrackCameraPoseController*,float)>(
        &cameraNative006ed6f4)(value,scale);
}
void setFollow(NativeTrackCameraPoseController* value,float follow) {
    reinterpret_cast<void (__thiscall*)(NativeTrackCameraPoseController*,float)>(
        &cameraNative006ed754)(value,follow);
}
void setFov(NativeTrackCameraPoseController* value,float fov) {
    reinterpret_cast<void (__thiscall*)(NativeTrackCameraPoseController*,float)>(
        &cameraNative006ed7b4)(value,fov);
}
float poolLens(float fov) {
    const std::uint32_t pi=0x40490fdbu;
    const double degrees=180.0,half=0.5,one=1.0;
    double argument;
    __asm {
        fld fov
        fmul dword ptr [pi]
        fdiv qword ptr [degrees]
        fmul qword ptr [half]
        fstp qword ptr [argument]
    }
    const auto tangent=cameraTanDouble(argument);
    float result;
    __asm {
        fld qword ptr [tangent]
        fdivr qword ptr [one]
        fstp dword ptr [result]
    }
    return result;
}
}

NativePreviewCameraControllerMethods& GameTrackCameraPoolMethods() { return poolMethods; }
std::uint8_t LoadGameTrackCameraBinary(NativeTrackCameraCatalog& catalog,foundation::ByteInput& input) {
    SemanticCameraInput token{{&inputMethods},&input};
    return reinterpret_cast<std::uint8_t (__thiscall*)(NativeTrackCameraCatalog*,NativeCameraInput*)>(
        &cameraNative006edd6c)(&catalog,&token);
}

std::uint8_t LoadGameTrackCameraDescription(NativeTrackCameraCatalog& catalog,
    const foundation::DataBlock& definitions) { //006eb838
    ClearGameTrackCameraCatalog(catalog);
    NativeScoreString prefix;
    track_storage::Initialize(prefix,true);
    CameraStringLifetime prefixLifetime{prefix};
    auto& engine=GameApplicationSceneLoadingServices::Required().engine;
    auto& foundation=GameFoundationBridge::Required();
    for (std::int32_t areaIndex=0;areaIndex<definitions.BlockCount();++areaIndex) {
        const auto& area=*definitions.GetBlock(areaIndex);
        if (::_stricmp(area.BlockName(),"area")) continue;
        lrc_score_host::assignString(&prefix,area.GetStr("prefix",""));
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
            if (!::_stricmp(name,"box")||!::_stricmp(name,"sphere")) {
                const auto* source=block.GetStr("src_name","");
                NativeCameraAreaDescriptor descriptor;
                {
                    NativeScoreString target;
                    constructText(target,block.GetStr("name",""),true);
                    CameraStringLifetime targetLifetime{target};
                    NativeScoreString combined;
                    track_storage::ConcatConstruct(combined,prefix,target);
                    CameraStringLifetime combinedLifetime{combined};
                    constructArea(descriptor,!::_stricmp(name,"box")?boxMethods:sphereMethods,
                        catalog,source,track_storage::Text(combined));
                }
                AreaLifetime descriptorLifetime{descriptor};
                visitSectorNodes(tree.root,descriptor,nullptr);
            } else if (!::_stricmp(name,"anywhere")) {
                appendNamedPlacement(catalog,block,prefix,2);
            } else if (!::_stricmp(name,"event")) {
                appendNamedPlacement(catalog,block,prefix,3);
            }
        }
    }

    for (std::int32_t cameraIndex=0;cameraIndex<definitions.BlockCount();++cameraIndex) {
        const auto& block=*definitions.GetBlock(cameraIndex);
        if (::_stricmp(block.BlockName(),"camera")) continue;
        const auto* path=block.GetStr("cam",nullptr);
        if (!path) { block.BlockName(); continue; }
        auto* file=static_cast<NativeTrackCameraFile*>(scoreAllocator->methods->allocate(scoreAllocator,0x10));
        if (file) {
            ::new(file) NativeTrackCameraFile;
            constructCameraFile(file,path);
        }
        if (file->count==0) {
            if (file) DestroyGameTrackCameraFile(file,nullptr,1);
            continue;
        }
        catalog.files.append(file);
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
            auto* pool=static_cast<NativeTrackCameraPoolController*>(scoreAllocator->methods->allocate(scoreAllocator,0x28));
            if (pool) {
                ::new(pool) NativeTrackCameraPoolController;
                cameraConstructPool(pool,nullptr,description.BlockName());
            }
            const auto fov=description.GetReal("fov",-1.0f);
            if (fov<=0.0f) std::memcpy(&pool->lens,&GameCarViewerServices::Required().state.perspectiveScale,4);
            else pool->lens=poolLens(fov);
            pool->priority=description.GetInt("priority",0);
            linkController(catalog,description,areaId,pool);
            catalog.pools.append(pool);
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
    return 1;
}
__declspec(naked) NativeGameSectorGeometry* __fastcall GameSectorNodeGeometry(NativeGameSectorNode*) {
    __asm { jmp cameraNative006e84b0 }
}
}
#include "GameTrackCameraLoading.lifted_thunks.inc"
