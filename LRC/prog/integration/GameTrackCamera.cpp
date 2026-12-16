#include "GameTrackCamera.h"
#include "GameApplicationSceneLoading.h"
#include "GameActorEngine.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "core/CameraPoseController.h"
#include <cstring>
#include <new>

namespace lrc::game {
namespace {
void __fastcall resetPose(NativePreviewCameraController* value,void*) { //006e8db4
    static_cast<NativeTrackCameraPoseController*>(value)->resetValue=0;
}
std::int32_t __fastcall poseIdentifier(NativePreviewCameraController* value,void*) { //00622f18
    return static_cast<NativeTrackCameraPoseController*>(value)->identifier;
}
std::int32_t __fastcall posePriority(NativePreviewCameraController* value,void*) { //006e7408
    return static_cast<NativeTrackCameraPoseController*>(value)->priority;
}
std::uint8_t __fastcall poseAvailable(NativePreviewCameraController*,void*) { //00525288,MOV EAX,1;RET
    return 1;
}
void __fastcall evaluatePose(NativePreviewCameraController* base,void*,float,
    const NativeScoreVector* target,NativeScoreVector* position,float* orientation,float* lens) {
    //006e8dbc is supplied by the existing typed Engine CPU owner. The
    //semantic storage below borrows the actual String/captured allocator;
    //no native String is cast onto Engine RawStorage or an STL container.
    auto& value=*static_cast<NativeTrackCameraPoseController*>(base);
    auto& services=GameApplicationSceneLoadingServices::Required();
    auto& text=services.state.cameraDiagnostic;
    foundation::RawStorage diagnostic{text.capacity,text.count,
        reinterpret_cast<unsigned char*>(text.characters)};
    auto diagnosticAllocator=BorrowGameNativeAllocator(text.allocator);
    auto scoreAllocator=BorrowGameNativeAllocator(lrc_score_host::defaultAllocator);
    std::array<float,3> borrowedTarget,borrowedPosition;
    std::array<float,4> borrowedOrientation;
    std::memcpy(borrowedTarget.data(),target,12);
    std::memcpy(borrowedPosition.data(),position,12);
    std::memcpy(borrowedOrientation.data(),orientation,16);
    struct PublishBorrowedStorage {
        NativeScoreString& text;
        foundation::RawStorage& diagnostic;
        NativeScoreVector* position;
        float* orientation;
        const std::array<float,3>& positionValue;
        const std::array<float,4>& orientationValue;
        ~PublishBorrowedStorage() {
            text.capacity=diagnostic.capacity;
            text.count=diagnostic.count;
            text.characters=reinterpret_cast<char*>(diagnostic.data);
            std::memcpy(position,positionValue.data(),12);
            std::memcpy(orientation,orientationValue.data(),16);
        }
    } publish{text,diagnostic,position,orientation,borrowedPosition,borrowedOrientation};
    core::CameraPoseControllerEnvironment environment{diagnostic,diagnosticAllocator,
        scoreAllocator,services.startup.foundation.FormatWorkspace(),0}; //009bc520 points to a NUL byte
    core::EvaluateCameraPoseController({value.keys,value.count,value.flags,value.nearestSegment},
        borrowedTarget,{borrowedPosition,borrowedOrientation,*lens},environment);
}
NativePreviewCameraControllerMethods poseMethods={
    reinterpret_cast<decltype(poseMethods.reset)>(&resetPose),
    reinterpret_cast<decltype(poseMethods.evaluate)>(&evaluatePose),
    reinterpret_cast<std::uintptr_t>(&poseIdentifier),
    reinterpret_cast<decltype(poseMethods.priority)>(&posePriority),
    reinterpret_cast<decltype(poseMethods.available)>(&poseAvailable)
};
void releasePlacement(NativePreviewCameraRecord& record) {
    struct NameUnwind {
        NativeScoreString& value;
        bool pending=true;
        ~NameUnwind() { if (pending) track_storage::Release(value); }
    } unwind{record.name};
    if (record.controllers.entries)
        record.controllers.allocator->methods->release(record.controllers.allocator,record.controllers.entries);
    unwind.pending=false;
    track_storage::Release(record.name);
}
void releasePlacementTable(NativeTrackCameraCatalog& value) {
    for (std::int32_t index=0;index<value.count;++index) releasePlacement(value.entries[index]);
    if (value.entries) value.allocator->methods->release(value.allocator,value.entries);
}
template<class T> void releaseTableBlock(const ScoreNativeTable<T>& table) {
    if (table.entries) table.allocator->methods->release(table.allocator,table.entries);
}
void destroyCatalogMembers(NativeTrackCameraCatalog& value) { //006edbf0
    struct CatalogUnwind {
        NativeTrackCameraCatalog& value;
        std::int32_t state=3;
        ~CatalogUnwind() {
            if (state>=3) releaseTableBlock(value.pools);
            if (state>=2) releaseTableBlock(value.poses);
            if (state>=1) releaseTableBlock(value.files);
            if (state>=0) releasePlacementTable(value);
        }
    } unwind{value};
    ClearGameTrackCameraCatalog(value);
    unwind.state=2;
    releaseTableBlock(value.pools);
    unwind.state=1;
    releaseTableBlock(value.poses);
    unwind.state=0;
    releaseTableBlock(value.files);
    unwind.state=-1;
    releasePlacementTable(value);
}
NativeTrackCameraCatalog* allocateCatalog() {
    auto& foundation=GameNewGamePreviewServices::Required().foundation;
    auto* allocator=foundation.ScoreAllocator(); //direct009b6a30,the caller does not use the required getter
    auto* value=static_cast<NativeTrackCameraCatalog*>(allocator->methods->allocate(allocator,0x48));
    if (value) {
        ::new(value) NativeTrackCameraCatalog;
        InitializeGameTrackCameraCatalog(*value);
    }
    return value;
}
}
NativePreviewCameraControllerMethods& GameTrackCameraPoseMethods() { return poseMethods; }
void InitializeGameTrackCameraPose(NativeTrackCameraPoseController& value) { //006f04a4
    value.methods=&GameTrackCameraPoseMethods();
    value.name=nullptr;
    value.keys=nullptr;
    value.count=value.flags=0;
    value.auxiliary.initialize(lrc_score_host::scoreAllocator); //direct009b6a30 capture
    value.field30=value.nearestSegment=value.borrowedBuffers=0;
    //resetValue,identifier,priority and untouched bytes retain allocation contents.
}
void __fastcall DestroyGameTrackCameraPose(NativeTrackCameraPoseController* value,void*) { //006e71b8
    value->methods=&GameTrackCameraPoseMethods();
    auto& foundation=GameNewGamePreviewServices::Required().foundation;
    if (!value->borrowedBuffers) {
        foundation.ReleaseAnyMemory(value->name); //the original calls007a792c even forNULL
        if (value->keys) foundation.ReleaseAnyMemory(value->keys);
    }
    releaseTableBlock(value->auxiliary);
}
void __fastcall DestroyGameTrackCameraFile(NativeTrackCameraFile* value,void*,std::uint32_t flags) {
    //006e715c: cookie-counted controller elements unwind in reverse through
    //the same source-owned007be388 used by the physical owners.
    auto& foundation=GameNewGamePreviewServices::Required().foundation;
    if (value->controllers) {
        auto* cookie=reinterpret_cast<std::int32_t*>(value->controllers)-1;
        DestroyPhysicalArray(value->controllers,0x3c,*cookie,
            reinterpret_cast<NativePhysicalElementDestructor>(&DestroyGameTrackCameraPose));
        foundation.ReleaseAnyMemory(cookie);
        value->controllers=nullptr;
    }
    if (value->names) {
        foundation.ReleaseAnyMemory(value->names);
        value->names=nullptr;
    }
    if (value->keys) {
        foundation.ReleaseAnyMemory(value->keys);
        value->keys=nullptr;
    }
    value->count=0;
    if (flags&1u) foundation.ReleaseAnyMemory(value); //006e713c
}
void __fastcall DestroyGameTrackCameraPool(NativeTrackCameraPoolController* value,void*,std::uint32_t flags) {
    track_storage::Release(value->name); //006e7318 does not reset any member or its method table
    if (flags&1u) GameNewGamePreviewServices::Required().foundation.ReleaseAnyMemory(value);
}
void InitializeGameTrackCameraCatalog(NativeTrackCameraCatalog& value) { //006eb6a4
    auto& foundation=GameNewGamePreviewServices::Required().foundation;
    value.initialize(foundation.RequiredScoreAllocator());
    value.files.initialize(foundation.RequiredScoreAllocator());
    value.poses.initialize(foundation.RequiredScoreAllocator());
    value.pools.initialize(foundation.RequiredScoreAllocator());
    value.word40=value.word44=0;
}
void ClearGameTrackCameraCatalog(NativeTrackCameraCatalog& value) { //006eda7c
    auto& foundation=GameNewGamePreviewServices::Required().foundation;
    auto limit=value.files.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* file=value.files.entries[index];
        if (file) {
            DestroyGameTrackCameraFile(file,nullptr,1);
            limit=value.files.count;
        }
    }
    value.files.count=0;
    limit=value.pools.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* pool=value.pools.entries[index];
        if (pool) {
            DestroyGameTrackCameraPool(pool,nullptr,1);
            limit=value.pools.count;
        }
    }
    value.pools.count=0;
    limit=value.poses.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* pose=value.poses.entries[index];
        if (pose) {
            DestroyGameTrackCameraPose(pose,nullptr);
            foundation.ReleaseAnyMemory(pose);
            limit=value.poses.count;
        }
    }
    value.poses.count=0;
    for (std::int32_t index=0;index<value.count;++index) releasePlacement(value.entries[index]);
    value.count=0;
}
void __fastcall DestroyGameTrackCameraCatalog(NativeNewGamePreviewObject* object,void*,std::uint32_t flags) {
    destroyCatalogMembers(*static_cast<NativeTrackCameraCatalog*>(object)); //004aebf8→006edbf0
    if (flags&1u) GameNewGamePreviewServices::Required().foundation.ReleaseAnyMemory(object);
}
void __fastcall DestroyGameTrackCameraRecord(NativePreviewCameraRecord* value,void*) {
    releasePlacement(*value);
}
void __fastcall LoadTrackCamera004c4f40(const char* filename) {
    auto& object=GameNewGamePreviewServices::Required().state.worldObject;
    if (!object) object=allocateCatalog();
    bool failed;
    {
        foundation::DataBlock block; //semantic owner, never the native stack0x30 layout
        LoadActorDataBlock(block,filename); //00682000 constructor dispatch reaches00682160
        failed=LoadGameTrackCameraDescription(*static_cast<NativeTrackCameraCatalog*>(object),block)==0;
    } //DataBlock destruction precedes the failed-load catalog delete.
    if (failed&&object) {
        DestroyGameTrackCameraCatalog(object,nullptr,1);
        object=nullptr;
    }
}
std::uint32_t __fastcall LoadTrackCameraBlock004c4eb8(foundation::ByteInput& input) {
    auto& object=GameNewGamePreviewServices::Required().state.worldObject;
    if (object) {
        DestroyGameTrackCameraCatalog(object,nullptr,1);
        object=nullptr;
    }
    object=allocateCatalog();
    const auto loaded=LoadGameTrackCameraBinary(*static_cast<NativeTrackCameraCatalog*>(object),input);
    if (!loaded&&object) {
        DestroyGameTrackCameraCatalog(object,nullptr,1);
        object=nullptr;
    }
    return object!=nullptr;
}
}
