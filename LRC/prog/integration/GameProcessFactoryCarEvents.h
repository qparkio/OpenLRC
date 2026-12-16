#pragma once
#include "GameProcessFactoryCarAttachedHelpers.h"
#include "game/GameVehicleFactoryEvents.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessFactoryCarEvents;

//Original0x60 DObject event owner and the constructor's raw flare-helper
//suffix. The same Car, mesh, Attached and Core owners outlive this lease.
//Clear Geometry/Visual/BodyLinks first, then Events, Attached, Core, Car.
class FactoryCarEventStorage final {
public:
    ~FactoryCarEventStorage();
    FactoryCarEventStorage(const FactoryCarEventStorage&)=delete;
    FactoryCarEventStorage& operator=(const FactoryCarEventStorage&)=delete;
    bool Prepared()const noexcept;
    NativePhysicalFactoryEventSink* Sink()const noexcept;
    const NativePhysicalFactoryCar* CarStorage()const noexcept;
    std::int32_t AddedHelperCount()const noexcept;
    //Emit uses the actual nine-slot native event table. Drawing/updating
    //flares requires the later complete flare-render composition.
    void Emit(std::int32_t event,std::int32_t value);
    void Clear();
private:
    friend class GameProcessFactoryCarEvents;
    FactoryCarEventStorage(GameProcessFoundation&,NativePhysicalFactoryCar&);
    void Prepare(const foundation::DataBlock&);
    GameProcessFoundation& foundation_;
    NativePhysicalFactoryCar* car_;
    NativePhysicalFactoryEventSink* sink_=nullptr;
    std::int32_t first_,end_;
    bool constructed_=false,published_=false;
};

class GameProcessFactoryCarEvents final {
public:
    GameProcessFactoryCarEvents(GameProcessFoundation&,GameVehicleFactory&)noexcept;
    std::unique_ptr<FactoryCarEventStorage> PrepareEvents(FactoryCarAttachedHelperStorage&);
private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
};
}
