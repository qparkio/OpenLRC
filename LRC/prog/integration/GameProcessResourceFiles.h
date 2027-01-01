#pragma once
#include "recovery/game_resources.h"
#include "recovery/foundation_vfs.h"
#include <memory>

namespace lrc::game {
// Actual VFS/IGenLoad bridge for the already recovered GRP0 catalog and payload
// loader. It owns file/search lifetimes, and never substitutes missing bytes.
class GameProcessResourceFiles final : public resources::GameResourceHost,
    public resources::ResourceDirectoryHost {
public:
    explicit GameProcessResourceFiles(foundation::FileSystemRegistry&);
    ~GameProcessResourceFiles();
    std::unique_ptr<resources::ResourcePackInput> OpenPack(const char*) override;
    std::unique_ptr<resources::ResourcePackInput> OpenSizedPack(const char* name, std::int32_t& size);
    bool FindFirst(const char*, std::uint32_t, resources::ResourceSearchHandle&,
        resources::ResourceDirectoryEntry&) override;
    bool FindNext(resources::ResourceSearchHandle, resources::ResourceDirectoryEntry&) override;
    void CloseSearch(resources::ResourceSearchHandle) override;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
