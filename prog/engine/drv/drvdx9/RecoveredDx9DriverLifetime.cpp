#include "../../include/native_dx9_driver_lifetime.h"
#include <cstring>
#include <string>

namespace dagor_native::dx9 {
namespace {
DeviceLifecycleRuntime& Resources(DriverLifetimeRuntime& r){return *r.initialization->creation->resources;}
void Notice(DriverLifetimeRuntime& r,DriverCreationNotice kind,std::uint32_t line){if(r.report)r.report(r.hostContext,kind,line);}
}

InitializingDriver* ConstructDriver(DriverLifetimeRuntime& r,InitializingDriver* driver){
    driver->methods=r.methods;driver->field8=0;driver->textureDebugEnabled=0;driver->field4=0;
    auto& t=*r.transforms;t.perspectiveValid=0;t.projectionValid=0;t.worldViewValid=0;
    auto& resources=Resources(r);resources.textures->renderTarget=nullptr;
    resources.blocks->state->flipCull=0;resources.blocks->recording=0;
    resources.blocks->debugTexturesEnabled=0;resources.blocks->debugSource=nullptr;
    ResetRenderStateCache(*resources.blocks->state,*resources.blocks->caches);
    return driver;
}

InitializingDriver* CreateDriver(DriverLifetimeRuntime& r){
    auto& resources=Resources(r);
    if(resources.activeDriver){Notice(r,DriverCreationNotice::AlreadyCreated,0x267);return nullptr;}
    auto& allocator=r.objectAllocator;
    auto* driver=static_cast<InitializingDriver*>(allocator.allocate(allocator.context,16));
    if(driver)ConstructDriver(r,driver);
    PublishActiveDriver(resources,reinterpret_cast<ReadbackDriver*>(driver));
    if(driver)Notice(r,DriverCreationNotice::Created,0x26c); //native message "n/a"
    else Notice(r,DriverCreationNotice::OutOfMemory,0x26a);
    //Diagnostics are external code, so the original reload of009B7D90 matters.
    return reinterpret_cast<InitializingDriver*>(resources.activeDriver);
}

void DestroyDriver(DriverLifetimeRuntime& r,InitializingDriver* driver){
    driver->methods=r.methods;auto& resources=Resources(r);
    ReleaseDeviceResources(resources);
    auto& initialization=*r.initialization;
    if(initialization.ownsWindow && resources.readback->window)r.DestroyWindow(resources.readback->window);
    resources.readback->window=nullptr;initialization.creation->deviceWindow=nullptr;
    PublishActiveDriver(resources,nullptr);
}
void DeleteDriver(DriverLifetimeRuntime& r,InitializingDriver* driver,std::uint32_t flags){
    DestroyDriver(r,driver);if(flags&1)r.deleteStorage(r.hostContext,driver);
}

const char* GetDriverName(const DriverModuleStrings& data){return data.name;}
const char* GetDriverBuildDescription(const DriverModuleStrings& data){return data.buildDescription;}
DriverCapabilities* GetDriverCapabilities(DeviceCreationRuntime& r){return &r.capabilities;}
Device9* GetDriverDevice(DeviceLifecycleRuntime& r){return r.blocks->state->render->device;}
const char* GetDriverAdapterName(const DeviceCreationRuntime& r){return r.adapterName;}
const char* GetDriverVersion(const DeviceCreationRuntime& r){return r.driverVersion;}
void SetDriverDiagnosticSource(DriverDiagnosticState& r,const char* file,std::int32_t line){r.sourceFile=file;r.sourceLine=line;}
const char* GetDriverDiagnostic(DriverDiagnosticState& r){
    const auto suffix=std::string(" in ")+(r.sourceFile?r.sourceFile:"(null)")+","+std::to_string(r.sourceLine);
    std::memcpy(r.text+std::strlen(r.text),suffix.c_str(),suffix.size()+1);return r.text;
}
} //namespace dagor_native::dx9
