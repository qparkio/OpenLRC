#pragma once

#include "game/GameVehicleEffectServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleEffectCurves;
struct NativeVehicleEffectPropertyMethods;

// Exact PBlock entries007755D0. +04 is the nonnegative display factor,
// NOT a field after the value. Native type4 uses all four value words.
struct NativeVehicleEffectProperty {
    std::uint32_t id;
    float factor;
    NativeScoreString name;
    std::uint8_t type;
    std::uint8_t untouched19[3];
    std::uint32_t value[4];
};
struct NativeVehicleEffectPropertyControllerData;
struct NativeVehicleEffectPropertyBlockData {
    union {
        std::uint32_t originalTableToken00A0CC20; //cold DATA identity
        const NativeVehicleEffectPropertyMethods* methods; //explicitly attached genuine30-slot table
    };
    ScoreNativeTable<NativeVehicleEffectProperty> parameters;
    NativeScoreString name;
    std::uint32_t editorState24,editorState28;
    void* observer; //borrowed,006D2870
    NativeVehicleEffectPropertyControllerData* controller;
};
struct NativeVehicleEffectPropertyControllerData {
    std::uint32_t originalTableToken00A0CCA0; //cold DATA, never a callable table
    ScoreNativeTable<void*> controls;
    ScoreNativeTable<std::uint64_t> names;
    std::uint32_t originalFunctionToken00754470;
    ScoreNativeTable<std::uint32_t> links;
    std::uint32_t originalFunctionToken0075EA58;
    char* text;
    NativeVehicleEffectPropertyBlockData* block;
    void* editor;
};

// Real constructor/schema/lifetime data prerequisite for the effect factory.
// This allocation/lifetime owner never publishes an18-slot controller or8-slot
// effect interface. A separate full PBlock owner may explicitly attach its
// genuine30-slot table to these SAME owned allocations. Initialize007767F8 creates GUI property
// controls; Release00773CF4 schedules deferred UI collection. Neither can be
// replaced by a cold-data object or anonymous successful callbacks.
class GameProcessVehicleEffectProperties final {
public:
    explicit GameProcessVehicleEffectProperties(GameProcessFoundation&);
    ~GameProcessVehicleEffectProperties();
    GameProcessVehicleEffectProperties(const GameProcessVehicleEffectProperties&)=delete;
    GameProcessVehicleEffectProperties& operator=(const GameProcessVehicleEffectProperties&)=delete;
    void Activate();
    void Shutdown(); //all DATA blocks/controllers before Foundation
    bool Active() const noexcept;
    static GameProcessVehicleEffectProperties& Required();

    NativeVehicleEffectPropertyBlockData* CreateData(const NativeScoreString&); //00775154/007751E0
    void DestroyData(NativeVehicleEffectPropertyBlockData*,std::uint32_t flags=1); //00773948/00773968
    void BindCurves(GameProcessVehicleEffectCurves&); //same sole Foundation, genuine type10 values
    void AttachCallableMethods(NativeVehicleEffectPropertyBlockData&,
        const NativeVehicleEffectPropertyMethods&);
    void DetachCallableMethods(const NativeVehicleEffectPropertyMethods&); //only after all callable blocks die
    void ValidateOwned(const NativeVehicleEffectPropertyBlockData&) const;
    GameProcessFoundation& Foundation() noexcept;
    void CopyName(const NativeVehicleEffectPropertyBlockData&,NativeScoreString&) const; //007754E4
    void DefineParameter(NativeVehicleEffectPropertyBlockData&,std::uint32_t id,
        std::int32_t type,const NativeScoreString& name,float factor); //007755D0
    const NativeVehicleEffectProperty* FindParameter(
        const NativeVehicleEffectPropertyBlockData&,std::uint32_t id) const;
    //00775B24 writes a type5 EXTERNAL binding at+20, never the owned entity+1C.
    bool BindEntity(NativeVehicleEffectPropertyBlockData&,std::uint32_t id,
        NativeVehicleEffectEntity** external);
    void BindObserver(NativeVehicleEffectPropertyBlockData&,void*); //006D2870

    //007607B0/0077549E constructor DATA only. Shares Foundation's original
    //manager6 record/heap; no duplicate global allocator or GUI collector.
    //It must not be passed to native Initialize or virtual dispatch.
    NativeVehicleEffectPropertyControllerData* PrepareControllerData(
        NativeVehicleEffectPropertyBlockData&);
    void DestroyControllerData(NativeVehicleEffectPropertyBlockData&);
    NativeScoreAllocator* Manager6Allocator(); //current actual global-record adapter
    std::uint32_t LiveBlocks() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeVehicleEffectProperty)==0x2c);
static_assert(offsetof(NativeVehicleEffectProperty,factor)==0x04);
static_assert(offsetof(NativeVehicleEffectProperty,name)==0x08);
static_assert(offsetof(NativeVehicleEffectProperty,type)==0x18);
static_assert(offsetof(NativeVehicleEffectProperty,value)==0x1c);
static_assert(sizeof(NativeVehicleEffectPropertyBlockData)==0x34);
static_assert(offsetof(NativeVehicleEffectPropertyBlockData,parameters)==0x04);
static_assert(offsetof(NativeVehicleEffectPropertyBlockData,name)==0x14);
static_assert(offsetof(NativeVehicleEffectPropertyBlockData,observer)==0x2c);
static_assert(offsetof(NativeVehicleEffectPropertyBlockData,controller)==0x30);
static_assert(sizeof(NativeVehicleEffectPropertyControllerData)==0x48);
static_assert(offsetof(NativeVehicleEffectPropertyControllerData,names)==0x14);
static_assert(offsetof(NativeVehicleEffectPropertyControllerData,links)==0x28);
static_assert(offsetof(NativeVehicleEffectPropertyControllerData,block)==0x40);
static_assert(offsetof(NativeVehicleEffectPropertyControllerData,editor)==0x44);
}
