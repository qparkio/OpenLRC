#pragma once

namespace dagor_native::shaders {struct ShaderTextureResolver;}
namespace lrc::game {
struct NativeCityShaderSceneMemberData;

//Host-side lifetime validation, NEVER a native ShaderScene/resolver overlay.
//Both Warmup and native Render/Additional borrow the SAME complete ONE-slot
//shader resolver. A provider supplies this from its sole identity map; its
//scope survives real queued Flush/End and rejects changed/cleared sources.
class NativeCitySceneResolverLease {
public:
    virtual ~NativeCitySceneResolverLease()=default;
    virtual void Validate(const NativeCityShaderSceneMemberData&) const=0;
    virtual dagor_native::shaders::ShaderTextureResolver& Resolver() const=0;
};
}
