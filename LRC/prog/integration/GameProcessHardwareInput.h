#pragma once
#include "GameHardwareInput.h"

namespace lrc::game {
//Sole joystick/module family. It borrows the existing DirectInput8, native
//module adapter, event queue, GUI source array and Foundation allocators.
//Activate binds cold services; RegisterModule preserves005450CC(mask5/prio100).
class GameProcessHardwareInput final {
public:
    GameProcessHardwareInput(GameProcessFoundation&,GameProcessInput&,GameNativeModuleBindings&);
    ~GameProcessHardwareInput();
    GameProcessHardwareInput(const GameProcessHardwareInput&)=delete;
    GameProcessHardwareInput& operator=(const GameProcessHardwareInput&)=delete;
    void Activate();
    void RegisterModule();
    void Initialize(); //00545058,real enumeration and worker
    void Shutdown();   //join producers before GUI/queue/DirectInput teardown
    void PumpAcquisitions(bool active);
    GameHardwareInputServices& Services() noexcept;
    GameHardwareInputState State() noexcept;
    NativeJoystickDeviceRegistry*& RegistryCell() noexcept; //same009329A4
    NativeGameModule* Module() noexcept;
    std::int32_t DeviceCount()const;
private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
