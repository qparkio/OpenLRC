#include "../../include/native_dx9_device_creation.h"
#include "../../include/native_dx9_texture_pixels.h"
#include <cstring>
#include <string>

namespace dagor_native::dx9 {
namespace {
DeviceCreationApi* Api(DeviceCreationRuntime& r){return reinterpret_cast<DeviceCreationApi*>(r.resources->support->api);}
CreatingDevice9* Device(DeviceCreationRuntime& r){return reinterpret_cast<CreatingDevice9*>(r.resources->blocks->state->render->device);}
std::int32_t Signed(std::uint32_t value){std::int32_t result;std::memcpy(&result,&value,4);return result;}
std::int32_t ModeDistance(const DisplayMode9& mode,std::int32_t width,std::int32_t height) {
    const auto x=mode.width-static_cast<std::uint32_t>(width),y=mode.height-static_cast<std::uint32_t>(height);
    return Signed(x*x+y*y); //native IMUL/ADD wrap32 before signed comparison
}
bool Failure(DeviceCreationRuntime& r,DeviceCreationFailure failure,Result value,std::uint32_t line){
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,value,line);return false;
}
void BoundedText(char* output,std::size_t capacity,const std::string& text){
    //The original _snprintf does not append NUL when the buffer is full and
    //leaves the old bytes after a shorter NUL untouched. Return is ignored.
    const auto n=text.size()<capacity?text.size():capacity;
    std::memcpy(output,text.data(),n);if(n<capacity)output[n]=0;
}
}

void PublishDeviceCreationSize(DeviceCreationRuntime& r,std::int32_t width,std::int32_t height){
    r.resources->targets->backbufferWidth=width;r.resources->targets->backbufferHeight=height;
    r.resources->readback->backbufferWidth=width;r.resources->readback->backbufferHeight=height;
}
void PublishVertexProcessingMode(DeviceCreationRuntime& r,std::uint8_t mode){
    r.resources->vertex->vertexProcessingMode=mode;r.resources->buffers->hardwareVertexProcessing=mode!=0;
}
void PublishDeviceCreationCapabilities(DeviceCreationRuntime& r){
    const auto& c=r.capabilities;auto& state=*r.resources->blocks->state;
    state.caps7560=c.flags;state.caps7564=c.flags2;state.caps75dc=c.flags3;state.caps75e4=c.maxPointSizeBits;
    r.resources->vertex->capabilityFlags=c.flags3;r.resources->pixel->pixelShaderCapability=c.pixelShaderLevels;
    auto& texture=*r.resources->textures;
    texture.limits={Signed(c.minTextureWidth),Signed(c.minTextureHeight),Signed(c.maxTextureWidth),Signed(c.maxTextureHeight),Signed(c.maxTextureAspectRatio),Signed(c.minCubeSize),Signed(c.maxCubeSize)};
    texture.shared->minimumVolumeSize=Signed(c.minVolumeSize);texture.shared->maximumVolumeSize=Signed(c.maxVolumeSize);
}
void SetSoftwareVertexFallbacks(DeviceCreationRuntime& r,std::uint8_t value){
    r.softwareVertexFallback=value;r.resources->vertex->pointSizeFallback=value;
}

//007E2600. No artificial cleanup is inserted into failure paths: the original
//retains each partial global result for its outer driver's release path.
bool CreateDevice(DeviceCreationRuntime& r,DeviceCreationPolicy* policy) {
    auto& resources=*r.resources;auto& support=*resources.support;auto& target=*resources.targets;
    auto& screen=*resources.readback;auto& render=*resources.blocks->state->render;
    auto& p=r.presentation;r.policy=policy;p={};
    if(!screen.windowed) {
        const auto enumerationFormat=r.colorBits>16?22u:r.colorBits==16?23u:25u;
        auto* api=Api(r);const auto count=api->methods->GetAdapterModeCount(api,support.adapter,enumerationFormat);
        bool found=false;DisplayMode9 best{};std::int32_t bestBits=0,bestDistance=0;
        for(std::uint32_t index=0;index<count;++index) {
            DisplayMode9 mode;api=Api(r);
            if(api->methods->EnumAdapterModes(api,support.adapter,enumerationFormat,index,&mode)!=0)continue;
            const auto bits=Signed(DisplayColorBits(mode.format));
            if((found && bits<bestBits) || bits>r.colorBits)continue;
            const auto distance=ModeDistance(mode,target.backbufferWidth,target.backbufferHeight);
            if(found && bits==bestBits && distance>=bestDistance)continue;
            found=true;best=mode;bestBits=bits;bestDistance=distance;
        }
        if(!found)return Failure(r,DeviceCreationFailure::NoDisplayMode,0,0x142);
        PublishDeviceCreationSize(r,Signed(best.width),Signed(best.height));r.colorBits=bestBits;
        screen.screenWidth=Signed(best.width);screen.screenHeight=Signed(best.height);
        p.width=best.width;p.height=best.height;p.format=best.format;p.refreshRate=0;p.windowed=0;
    } else {
        DisplayMode9 mode;auto* api=Api(r);
        if(api->methods->GetAdapterDisplayMode(api,support.adapter,&mode)!=0)return Failure(r,DeviceCreationFailure::DisplayMode,0,0x14d);
        screen.screenWidth=Signed(mode.width);screen.screenHeight=Signed(mode.height);
        const auto width=Signed(mode.width)<target.backbufferWidth?Signed(mode.width):target.backbufferWidth;
        const auto height=Signed(mode.height)<target.backbufferHeight?Signed(mode.height):target.backbufferHeight;
        PublishDeviceCreationSize(r,width,height);p.width=width;p.height=height;p.format=mode.format;
        r.colorBits=Signed(DisplayColorBits(p.format));p.refreshRate=0;p.windowed=1;
    }
    support.adapterFormat=p.format;
    PreferAlphaBackbuffer(support.api,support.adapter,support.deviceType,screen.windowed,p.format);
    target.backbufferFormat=p.format;r.colorBits=Signed(DisplayColorBits(p.format));
    p.flags=r.lockableBackbuffer?1:0;p.presentationInterval=r.immediatePresentation?0x80000000u:1;
    p.backbufferCount=1;p.swapEffect=1;p.deviceWindow=r.deviceWindow;p.enableAutoDepthStencil=0;
    auto multisample=r.requestedMultisample;
    for(;;) {
        auto* api=Api(r);
        if(api->methods->CheckDeviceMultiSampleType(api,support.adapter,support.deviceType,target.backbufferFormat,screen.windowed,multisample,nullptr)==0 || !multisample)break;
        --multisample;if(Signed(multisample)<2)multisample=0;
    }
    p.multisampleType=multisample;resources.blocks->state->multisampleType=multisample;
    support.deviceType=1;
    for(std::uint32_t index=0;;++index) {
        auto* api=Api(r);if(index>=api->methods->GetAdapterCount(api))break;
        AdapterIdentifier9 identifier;api=Api(r);
        if(api->methods->GetAdapterIdentifier(api,index,0,&identifier)>=0 && std::strcmp(identifier.description,"NVIDIA NVPerfHUD")==0) {
            support.adapter=index;support.deviceType=2;break;
        }
    }
    if(support.deviceType!=2) {
        AdapterCaps9 caps;auto* api=Api(r);
        if(api->methods->GetDeviceCaps(api,support.adapter,1,&caps)>=0) {
            if(caps.deviceCaps&0x10000)PublishVertexProcessingMode(r,caps.vertexShaderVersion>=0xfffe0101u?2:0);
            else {
                AdapterIdentifier9 identifier;api=Api(r);
                if(api->methods->GetAdapterIdentifier(api,support.adapter,0,&identifier)>=0 && identifier.vendorId==0x8086) {
                    switch(identifier.deviceId) {
                    case 0x2582:case 0x2782:case 0x2572:case 0x3582:case 0x2562:case 0x3577:PublishVertexProcessingMode(r,0);break;
                    }
                }
            }
        }
    }
    PublishDevicePointer(resources,nullptr);
    const auto create=[&]() {
        auto* api=Api(r);const auto result=api->methods->CreateDevice(api,support.adapter,support.deviceType,screen.window,
            VertexProcessingBehavior(resources.vertex->vertexProcessingMode),&p,&render.device);
        PublishDevicePointer(resources,render.device);return result;
    };
    Result result=create();
    if(result!=0)result=create();if(result!=0)result=create();
    while(result!=0 && resources.vertex->vertexProcessingMode) {
        PublishVertexProcessingMode(r,static_cast<std::uint8_t>(resources.vertex->vertexProcessingMode-1));result=create();
    }
    if(result!=0 || !render.device)return Failure(r,DeviceCreationFailure::CreateDevice,result,0x1b7);
    PublishBackbufferPointer(resources,nullptr);
    auto* device=Device(r);result=device->methods->GetRenderTarget(device,0,&target.backbuffer);
    PublishBackbufferPointer(resources,target.backbuffer);
    if(result!=0 || !target.backbuffer)return Failure(r,DeviceCreationFailure::Backbuffer,result,0x1ba);
    resources.textures->renderTarget=nullptr;target.width=target.backbufferWidth;target.height=target.backbufferHeight;target.format=target.backbufferFormat;
    resources.textures->shared->backbufferFormat=target.format;
    SetSoftwareVertexFallbacks(r,resources.vertex->vertexProcessingMode==0);
    std::int32_t bestDepth=0,bestStencil=1000;bool foundDepth=false;
    if(r.policy)r.policy->methods->BeginDepthSelection(r.policy);
    r.backbufferStorageBits=TextureUploadBitsPerPixel(target.backbufferFormat);
    for(auto& candidate:r.data->depths) {
        if(r.formats->matchDepthBitCount && candidate.storageBits!=r.backbufferStorageBits)continue;
        auto* api=support.api;
        if(api->methods->CheckDeviceFormat(api,support.adapter,support.deviceType,support.adapterFormat,2,1,candidate.format)!=0)continue;
        api=support.api;
        if(api->methods->CheckDepthStencilMatch(api,support.adapter,support.deviceType,support.adapterFormat,target.backbufferFormat,candidate.format)!=0)continue;
        if(r.policy) {
            if(!r.policy->methods->AcceptDepthFormat(r.policy,candidate.depthBits,candidate.stencilBits))continue;
        } else {
            if(Signed(candidate.depthBits)<bestDepth || (Signed(candidate.depthBits)==bestDepth && Signed(candidate.stencilBits)>=bestStencil))continue;
            bestDepth=Signed(candidate.depthBits);
        }
        r.formats->depthFormat=candidate.format;r.formats->depthBits=candidate.storageBits;
        bestStencil=Signed(candidate.stencilBits);foundDepth=true;
    }
    if(!foundDepth)return Failure(r,DeviceCreationFailure::NoDepthFormat,0,0x1fa);
    r.stencilBits=bestStencil;render.clearMask=3|(bestStencil>0?4:0);
    target.depthStencil=nullptr;render.depthStencilAvailable=false;
    auto& texture=*resources.textures;
    if(target.backbufferWidth>texture.backbufferWidth)texture.backbufferWidth=target.backbufferWidth;
    if(target.backbufferHeight>texture.backbufferHeight)texture.backbufferHeight=target.backbufferHeight;
    const auto depth=r.formats->depthFormat;device=Device(r);
    result=device->methods->CreateDepthStencilSurface(device,texture.backbufferWidth,texture.backbufferHeight,depth,p.multisampleType,0,depth!=70 && depth!=82,&target.depthStencil,nullptr);
    render.depthStencilAvailable=target.depthStencil!=nullptr;
    if(result!=0)return Failure(r,DeviceCreationFailure::CreateDepthSurface,result,0x1f5);
    device=Device(r);result=device->methods->SetDepthStencilSurface(device,target.depthStencil);
    if(result!=0)return Failure(r,DeviceCreationFailure::SetDepthSurface,result,0x1f8);
    AdapterCaps9 caps;device=Device(r);result=device->methods->GetDeviceCaps(device,&caps);
    if(result!=0)return Failure(r,DeviceCreationFailure::DeviceCapabilities,result,0x200);
    ConvertAdapterCapabilities(r.capabilities,caps,r.stencilBits);PublishDeviceCreationCapabilities(r);
    AdapterIdentifier9 identifier;auto* api=Api(r);
    if(api->methods->GetAdapterIdentifier(api,support.adapter,0,&identifier)!=0) {
        std::strcpy(identifier.description,"Unknown device!");identifier.driverVersionHigh=identifier.driverVersionLow=0;
    }
    const auto version=std::to_string(identifier.driverVersionHigh>>16)+'.'+std::to_string(identifier.driverVersionHigh&65535)+'.'+
        std::to_string(identifier.driverVersionLow>>16)+'.'+std::to_string(identifier.driverVersionLow&65535);
    BoundedText(r.driverVersion,sizeof(r.driverVersion),version);
    BoundedText(r.adapterName,sizeof(r.adapterName),std::string(identifier.description)+' '+r.driverVersion+" ("+r.data->vertexProcessingNames[resources.vertex->vertexProcessingMode]+')');
    if(!InitializeTextureFormats(*r.formats))return false;
    r.capabilities.flags&=~2u;PublishDeviceCreationCapabilities(r);
    if(r.capabilities.flags3&1) {
        auto* current=render.device;
        if(current->methods->SetRenderState(current,7,2)!=0){r.capabilities.flags3&=~1u;PublishDeviceCreationCapabilities(r);}
    }
    if(!r.enableWBuffer){r.capabilities.flags3&=~1u;PublishDeviceCreationCapabilities(r);}
    if(r.colorBits<24){auto* current=render.device;current->methods->SetRenderState(current,26,1);}
    InitializeStateCapabilities(*resources.blocks->state);
    RestoreDeviceState(*resources.blocks,reinterpret_cast<DeviceStateDriver*>(resources.activeDriver));
    auto* current=render.device;current->methods->GetAvailableTextureMem(current);
    return true;
}
} //namespace dagor_native::dx9
