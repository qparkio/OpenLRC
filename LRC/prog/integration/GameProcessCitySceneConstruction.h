#pragma once
#include "GameProcessCityShaderScene.h"
#include "GameProcessCityDecals.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderLibrary;

//The COMPLETE native interface at009f4d0c is ONE lightmap getter. Its next
//word belongs to the DIFFERENT loading-progress table009f4d10. Neither table
//has a virtual ShaderScene destructor or an invented renderer/Ready slot.
struct NativeCityShaderSceneMethods {
    dagor_native::dx9::TextureResourceRecord* (__thiscall* lightmap)(
        const NativeCityShaderSceneMemberData*,std::int32_t index); //0065d044,RET4
};
struct NativeCitySceneLoadingProgress;
struct NativeCitySceneLoadingProgressMethods {
    std::int32_t (__thiscall* source)(NativeCitySceneLoadingProgress*,
        const char* filename,std::int32_t line); //0042e3b0,RET8,EAX1
    void (__thiscall* wait)(NativeCitySceneLoadingProgress*,
        std::int32_t milliseconds); //00715efc,RET4,positive alertable SleepEx
};
struct NativeCitySceneLoadingProgress {
    const NativeCitySceneLoadingProgressMethods* methods; //sole934f54 prefix
};

//Original0065d044's entire signed range-checking body. The result is borrowed:
//it does not AddRef, acquire a managed alias or create a texture. A native
//interface call must follow the enclosing owner's borrowed-lifetime contract.
dagor_native::dx9::TextureResourceRecord* __fastcall GetNativeCitySceneLightmap(
    const NativeCityShaderSceneMemberData*,void*,std::int32_t index);
//Exact0065d02c helper, with934f54 relocated. Requires live canonical progress
//storage initialized by the owner. null keeps EAX0, incoming EDX and TEST
//flags; nonnull keeps the supplied pointer. Same native thiscall RET4.
void __fastcall SetNativeCitySceneProgress(NativeCityShaderSceneMemberData*,
    void*,NativeGameMaterialElementProgress*);

//Finite0065c884 constructor composition. All material/element/managed-name
//ownership stays in the EXISTING sole Decals component; this cold0xdc record
//borrows its true7c..a8 fields. Its own member Tabs use the captured original
//score/default allocators. No camera/driver/material/texture runtime is added.
class GameProcessCitySceneConstruction final {
public:
    GameProcessCitySceneConstruction(GameProcessFoundation&,GameProcessShaderLibrary&,
        GameProcessCityDecals&,const std::uint32_t& nativeRendererFlags, //same0092b7b0 cell
        resources::ResourceLoadingRuntime&);
    ~GameProcessCitySceneConstruction();
    GameProcessCitySceneConstruction(const GameProcessCitySceneConstruction&)=delete;
    GameProcessCitySceneConstruction& operator=(const GameProcessCitySceneConstruction&)=delete;

    void InitializeProgressStorage(); //00663df9 CRT prefix,one canonical4-byte object
    //Named CPU prefix. Actual captured nineTabs, scalar defaults, Find00646b18
    //and default progress; it does NOT publish the interface before Decals.
    void PrepareConstructorMemberData();
    //Actual bit1 branch invokes genuine Decals.Initialize if not already held
    //by its canonical owner. No flag is changed. Commits the complete ONE-slot
    //interface only after that mandatory native component succeeds.
    void ConstructColdScene();
    bool MembersPrepared() const noexcept;
    bool ColdConstructed() const noexcept;
    const NativeCityShaderSceneMemberData& ConstructorMembers() const;
    const NativeCityShaderSceneMemberData& ColdScene() const;

    //0065d02c: nonnull pointer is preserved; null selects sole934f54. This is
    //not startup009b55ec's void(*)() callback and never advances startup phases.
    void SetProgress(NativeGameMaterialElementProgress*);
    NativeCitySceneLoadingProgress& DefaultProgress();
    NativeGameMaterialElementProgress* MaterialDefaultProgress(); //explicit native ABI view
    std::int32_t& GlobalTransparencyName() noexcept; //sole0092b780,initial-1
    const NativeCityShaderSceneMethods& Methods() const noexcept;

    //Optional read-only native views of the frozen, genuinely owned member
    //graph. No const_cast or interface is installed into CityMembers itself.
    //Detach BEFORE CityMembers.Clear/Prepare or Decals.Clear; afterward the
    //view's raw record pointer must not be retained. Accessors verify current
    //source/table/decal lifetime before exposing or calling this native view.
    void AttachPreparedMemberViews(GameProcessCityShaderScene&);
    void ValidateBorrowedLifetimes() const;
    void DetachMemberViews() noexcept;
    bool MemberViewsAttached() const noexcept;
    dagor_native::dx9::TextureResourceRecord* Lightmap(std::int32_t index) const;

    //Named host member cleanup, NOT full0065cc0c. Detaches borrowed views FIRST,
    //zeros borrowed decal/progress pointers, frees only this cold reservation.
    //The actual Decals/CityMembers owners clear their own captured refs later.
    //Call before those owners/Foundation/process exits. It does not impersonate
    //missing shadow cleanup/globalRSCN00675600 or publish World.
    void ClearColdMembers() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeCityShaderSceneMethods)==4);
static_assert(sizeof(NativeCitySceneLoadingProgressMethods)==8);
static_assert(sizeof(NativeCitySceneLoadingProgress)==4);
static_assert(offsetof(NativeCitySceneLoadingProgressMethods,wait)==4);
}
