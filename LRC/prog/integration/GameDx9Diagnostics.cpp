#include "GameDx9Diagnostics.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
struct NativeDx9Message {const char* source;std::int32_t line;const char* text;bool hresult;};
#include "GameDx9DiagnosticMessages.inc"

template<class Kind,std::size_t Count>
void report(GameDx9Diagnostics& owner,Kind kind,dx::Result detail,
    const NativeDx9Message (&messages)[Count],std::uint32_t line=0) {
    const auto index=static_cast<std::uint32_t>(kind);
    if(index>=Count) throw std::logic_error("DX9 diagnostic kind is outside its recovered table");
    const auto& message=messages[index];
    if(!message.text) {
        //The remaining two enum values describe original assertions, not a
        //successful driver return. Preserve the fatal path, never ignore it.
        owner.foundation.Diagnostics().FatalWithShutdown("assert");
        return;
    }
    dx::SetDriverDiagnosticSource(owner.driver,message.source,line?static_cast<std::int32_t>(line):message.line);
    const auto& format=dx::CrtDriverDiagnosticFormatters();
    if(message.hresult) dx::FormatDriverResult(owner.driver,format,detail,"%s",message.text);
    else if(std::strchr(message.text,'%')) dx::FormatDriverDiagnostic(owner.driver,format,message.text,detail);
    else dx::FormatDriverDiagnostic(owner.driver,format,"%s",message.text);
}
void pixelError(void* p,dx::PixelTokenErrorKind kind,std::int32_t consumed,std::uint32_t token) {
    auto& owner=*static_cast<GameDx9Diagnostics*>(p);
    auto& runtime=owner.shader;
    runtime.strings=&owner.foundation.Bridge().CapturedAllocator(owner.foundation.Bridge().RequiredStringAllocator());
    using Kind=dx::PixelTokenErrorKind;
    switch(kind) {
    case Kind::OutOfInput:
        dx::SetDriverDiagnosticSource(owner.driver,runtime.pixelSource,693);
        dx::FormatDriverDiagnostic(owner.driver,dx::CrtDriverDiagnosticFormatters(),"Invalid shader: out of shader buffer");return;
    case Kind::VersionExpected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"no version");return;
    case Kind::UnknownVersion:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown version %d",token);return;
    case Kind::UnknownInstruction:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown instruction %d (%s)",token,dx::PixelTokenName(token));return;
    case Kind::UnknownDestination:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown destination register %d",token);return;
    case Kind::UnknownSource:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown source parameter %d",token);return;
    case Kind::ComplementConflict:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"FSH_COMP can't be combined with other modifiers in DX8.1");return;
    case Kind::ScaleRequires14:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"scale x2 requires pixel shaders 1.4");return;
    case Kind::UnknownTextureSource:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown source register %d",token);return;
    case Kind::SignedScaleRequired:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"only signed scale is allowed");return;
    case Kind::UnknownConstant:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown constant register %d",token);return;
    case Kind::BothDepthDivisors:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"both dz and dw specified");return;
    case Kind::DepthDivisorWithXYW:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"dz used with .xyw");return;
    case Kind::UnknownModernDestination:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"unknown destination register %d (%s)",token,dx::PixelTokenName(token));return;
    case Kind::RegisterExpected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"expected FSH_REG");return;
    case Kind::SamplerExpected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"expected FSH_SMP");return;
    case Kind::ConditionalR0AlphaExpected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"expected r0.a for CND instruction");return;
    case Kind::ConstantExpected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"expected constant register");return;
    case Kind::R5Expected:dx::ThrowPixelShaderDiagnostic(runtime,consumed,"expected r5");return;
    }
    throw std::logic_error("Unknown pixel-program diagnostic kind");
}
void vertexError(void* p,dx::VertexTokenErrorKind kind,std::int32_t consumed,std::int32_t instruction) {
    auto& owner=*static_cast<GameDx9Diagnostics*>(p);
    auto& runtime=owner.shader;
    runtime.strings=&owner.foundation.Bridge().CapturedAllocator(owner.foundation.Bridge().RequiredStringAllocator());
    using Kind=dx::VertexTokenErrorKind;
    if(kind==Kind::OutOfInput) {
        dx::SetDriverDiagnosticSource(owner.driver,runtime.vertexSource,259);
        dx::FormatDriverDiagnostic(owner.driver,dx::CrtDriverDiagnosticFormatters(),"Invalid vprog: out of token buffer");return;
    }
    static const char* const texts[]={nullptr,"version expected","version 1.1 expected","unknown instruction",
        "source register expected","component name expected","0, 1 or 4 component names expected",
        "unknown output register","expected input reg","expected const reg"};
    const auto index=static_cast<std::uint32_t>(kind);
    if(index>=sizeof(texts)/sizeof(*texts)) throw std::logic_error("Unknown vertex-program diagnostic kind");
    dx::ThrowVertexShaderDiagnostic(runtime,consumed,instruction,"%s",texts[index]);
}
}
GameDx9Diagnostics::GameDx9Diagnostics(GameProcessFoundation& foundation,dx::DriverDiagnosticState& driver) noexcept
    :foundation(foundation),driver(driver) {
    shader.driver=&driver;
    shader.formatters=&dx::CrtDriverDiagnosticFormatters();
    shader.strings=&foundation.StringBackend();
    shader.workspace=&foundation.Bridge().FormatWorkspace();
}
GameDx9Diagnostics::~GameDx9Diagnostics()=default;
void GameDx9Diagnostics::Connect(dx::DriverDispatchRuntime& dispatch,dx::VertexTokenTranslator& vertices,
    dx::PixelTokenTranslator& pixels) {
    runtime=&dispatch;
    auto& lifetime=*dispatch.lifetime;
    auto& init=*lifetime.initialization;
    auto& resources=dispatch.Resources();
    auto& states=*resources.blocks->state;
    lifetime.hostContext=this;
    lifetime.deleteStorage=[](void* p,void* block) {static_cast<GameDx9Diagnostics*>(p)->foundation.Bridge().ReleaseAnyMemory(block);};
    lifetime.report=[](void* p,dx::DriverCreationNotice kind,std::uint32_t line) {
        auto& owner=*static_cast<GameDx9Diagnostics*>(p);
        dx::SetDriverDiagnosticSource(owner.driver,"../..\\prog/engine/drv/drvdx9\\dllmain.cpp",line);
        const char* text;
        switch(kind) {
        case dx::DriverCreationNotice::Created:text="n/a";break;
        case dx::DriverCreationNotice::AlreadyCreated:text="Driver is already created";break;
        case dx::DriverCreationNotice::OutOfMemory:text="Not enough memory";break;
        default:throw std::logic_error("Unknown DX9 creation notice");
        }
        dx::FormatDriverDiagnostic(owner.driver,dx::CrtDriverDiagnosticFormatters(),"%s",text);
    };
    init.diagnosticContext=this;
    init.report=[](void* p,dx::DriverInitializationFailure kind,std::uint32_t error,std::uint32_t line) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,static_cast<dx::Result>(error),messagesDriverInitializationFailure,line);};
    init.adapter.host.context=this;
    init.adapter.host.report=[](void* p,dx::AdapterFailure kind,dx::Result value,std::uint32_t line) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesAdapterFailure,line);};
    init.creation->diagnostics={this,[](void* p,dx::DeviceCreationFailure kind,dx::Result value,std::uint32_t line) {
        auto& owner=*static_cast<GameDx9Diagnostics*>(p);
        if(kind==dx::DeviceCreationFailure::NoDisplayMode) {
            auto& creation=*owner.runtime->lifetime->initialization->creation;
            auto& target=*creation.resources->targets;
            dx::SetDriverDiagnosticSource(owner.driver,"../..\\prog/engine/drv/drvdx9\\detect.cpp",line);
            dx::FormatDriverDiagnostic(owner.driver,dx::CrtDriverDiagnosticFormatters(),
                "No suitable mode found (%dx%dx%d requested)",target.backbufferWidth,target.backbufferHeight,creation.colorBits);
        } else report(owner,kind,value,messagesDeviceCreationFailure,line);
    }};
    dispatch.reset->diagnosticContext=this;
    dispatch.reset->report=[](void* p,dx::DeviceResetFailure kind,dx::Result value,std::uint32_t line) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesDeviceResetFailure,line);};
    resources.buffers->errors={[](void* p,dx::BufferFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesBufferFailure);},this};
    states.render->diagnostics={this,[](void* p,dx::RenderFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesRenderFailure);},
        [](void* p,dx::RenderFailure kind) {
            auto& owner=*static_cast<GameDx9Diagnostics*>(p);
            const auto& message=messagesRenderFailure[static_cast<std::uint32_t>(kind)];
            owner.foundation.Diagnostics().SetContext(message.source,message.line);
            owner.foundation.Diagnostics().FatalWithShutdown("assert");
        }};
    resources.vertex->diagnosticContext=this;
    resources.vertex->report=[](void* p,dx::VertexFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesVertexFailure);};
    resources.pixel->diagnosticContext=this;
    resources.pixel->report=[](void* p,dx::PixelFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesPixelFailure);};
    resources.targets->diagnostics={this,[](void* p,dx::RenderTargetFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesRenderTargetFailure);}};
    lifetime.transforms->diagnostics={this,[](void* p,dx::TransformFailure kind,dx::Result value,std::uint32_t line) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesTransformFailure,line);}};
    resources.readback->diagnostics={this,[](void* p,dx::ReadbackFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesReadbackFailure);}};
    resources.textures->diagnostics={this,[](void* p,dx::TextureObjectFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesTextureObjectFailure);}};
    dispatch.cube->diagnostics={this,[](void* p,dx::CubeTextureFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesCubeTextureFailure);}};
    dispatch.volume->diagnostics={this,[](void* p,dx::VolumeTextureFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesVolumeTextureFailure);}};
    dispatch.textureDispatch->dimensionDiagnostics={this,[](void* p,dx::DimensionTextureFailure kind,dx::Result value) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,value,messagesDimensionTextureFailure);}};
    dispatch.commands->pixels->diagnostics={this,[](void* p,dx::TexturePixelFailure kind,std::uint32_t detail) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,static_cast<dx::Result>(detail),messagesTexturePixelFailure);}};
    dispatch.textureDispatch->channels->diagnostics={this,[](void* p,dx::TextureChannelFailure kind,std::uint32_t detail) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,static_cast<dx::Result>(detail),messagesTextureChannelFailure);}};
    dispatch.textureDispatch->access->diagnostics={this,[](void* p,dx::TextureAccessFailure kind,std::uint32_t detail) {
        report(*static_cast<GameDx9Diagnostics*>(p),kind,static_cast<dx::Result>(detail),messagesTextureAccessFailure);}};
    vertices.diagnosticContext=this;vertices.report=&vertexError;
    pixels.diagnosticContext=this;pixels.report=&pixelError;
}
}
