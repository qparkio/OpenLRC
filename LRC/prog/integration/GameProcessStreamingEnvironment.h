#pragma once
#include "GameProcessStreamingEnvironmentData.h"
#include <memory>

namespace lrc::game {
//The complete original listener interface: no deleting destructor slot.
//The enclosing Environment frees these two-slot records directly.
struct NativeStreamingEnvironmentListenerMethods {
    void (__thiscall* observerChanged)(NativeStreamingEnvironmentListenerData*); //006A39CC/006A3DC0
    void (__thiscall* preloadRequested)(NativeStreamingEnvironmentListenerData*,float); //006A3D10/006A40CC
};

//Live native operations over the SAME0x5C storage, native NameMap, regions,
//listener/LOD allocations and complete0x34 controller. It never overlays a
//semantic ConfiguredController and never makes a cold backend Ready.
class GameProcessStreamingEnvironment final {
public:
    GameProcessStreamingEnvironment(GameProcessFoundation&,GameProcessStreamingEnvironmentData&,
        GameProcessSceneController&);
    ~GameProcessStreamingEnvironment();
    GameProcessStreamingEnvironment(const GameProcessStreamingEnvironment&)=delete;
    GameProcessStreamingEnvironment& operator=(const GameProcessStreamingEnvironment&)=delete;
    void ActivatePreparedConfiguration(); //remaining006A40D8 context/startup/listener stages
    bool Active()const noexcept;
    NativeStreamingEnvironmentData& Native();
    void MoveObserver(const streaming::Position&); //006A5880,copyXYZ/forceY0,callbacks in forward order
    void PreloadAt(const streaming::Position&,float margin); //006A5824
    static GameProcessStreamingEnvironment* ActiveOwner() noexcept; //the one live Environment (cell 009309d0 owner), or null
    void PrimeResources(); //006A5A6C,clear then sync/release each region in forward order
    bool Value(const char*)const; //006A59C8,same nativeDATA query
    float Scalar(std::int32_t)const; //006A61F0,same nativeDATA query
    void Detach(); //006A570F provider+24 receives ADDRESS of two zero words
    void ClearConfiguration(); //detach then free this track's graph; same runtime remains reusable
    void Shutdown(); //detach BEFORE DATA cleanup; mandatory before controller/Foundation
private:
    friend void __fastcall MoveNativeStreamingObserver(NativeStreamingEnvironmentData*,void*,const streaming::Position*);
    friend void __fastcall PreloadNativeStreamingObserver(NativeStreamingEnvironmentData*,void*,const streaming::Position*,float);
    friend void __fastcall PrimeNativeStreamingResources(NativeStreamingEnvironmentData*,void*);
    struct State;
    std::unique_ptr<State> state_;
};

void __fastcall MoveNativeStreamingObserver(NativeStreamingEnvironmentData*,void*,const streaming::Position*);
void __fastcall PreloadNativeStreamingObserver(NativeStreamingEnvironmentData*,void*,const streaming::Position*,float);
void __fastcall PrimeNativeStreamingResources(NativeStreamingEnvironmentData*,void*);
static_assert(sizeof(NativeStreamingEnvironmentListenerMethods)==8);
static_assert(offsetof(NativeStreamingEnvironmentListenerMethods,preloadRequested)==4);
}
