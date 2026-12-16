#pragma once
#include "ScriptSys/NativeModuleLoader.h"
#include <memory>

namespace lrc::game {
class GameActorModuleHost final:public dagor::script::NativeModuleHost {
public:
    explicit GameActorModuleHost(foundation::FileSystemRegistry&);
    ~GameActorModuleHost();
    dagor::script::NativeModuleMemory allocateImage(std::uint32_t)override;
    void freeImage(dagor::script::NativeModuleMemory)override;
    std::uint32_t call(std::uint32_t,const std::uint32_t*,std::size_t)override;
    std::unique_ptr<dagor::script::NativeModuleInput> openDependency(const char*)override;
    dagor::script::NativeModuleCore Core()const noexcept;
    dagor::script::NativeModuleInterfaceInitializer Initializer()noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
