#pragma once
#include "streaming.h"
#include "foundation_datablock.h"
#include <memory>

namespace lrc::streaming {

// The +24 provider callback receives an opaque resource-context argument.
// Its implementation belongs to the resource backend, not the selector.
class ConfigurationProvider:public ResourceProvider {
public:
    virtual void BindResourceContext(const void* context)=0;
};

// Owning host representation of constructor 006A40D8 and selector setup
// 006A53EC. The observable configuration order is native; STL allocation and
// host callback ownership do not pretend to be the old compiler's ABI.
class ConfiguredController {
public:
    ConfiguredController(ConfigurationProvider&,const void* resourceContext,
        const foundation::DataBlock& configuration,const char* sceneDirectory);
    ~ConfiguredController(); // 006A56C4: detach provider before freeing listeners
    ConfiguredController(const ConfiguredController&)=delete;
    ConfiguredController& operator=(const ConfiguredController&)=delete;

    Controller state;
    std::vector<std::unique_ptr<LodSelector>> selectors;

private:
    ConfigurationProvider& provider_;
    std::vector<std::unique_ptr<ObserverListener>> listenerStorage_;
    std::int32_t AddResourceName(const char* directory,const char* stream);
    void AddSphere(const foundation::DataBlock&,const char* directory,
        float loadMargin,float unloadMargin,std::uint32_t selector);
};

} // namespace lrc::streaming
