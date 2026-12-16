#pragma once

#include "recovery/foundation_ini.h"
#include "recovery/foundation_ini_writer.h"
#include "recovery/foundation_vfs.h"

namespace lrc::game {

// The existing INI parser reads through the same VFS as game resources.
class GameIniFiles final : public foundation::IniFileReader, public foundation::IniWriterFiles {
public:
    explicit GameIniFiles(foundation::FileSystemRegistry& files) : files_(files) {}
    bool Read(const char* name, std::string& bytes) override;
    Handle Open(const char* name,std::uint32_t flags) override;
    std::uint32_t Length(Handle) override;
    std::uint32_t Read(Handle,void*,std::uint32_t) override;
    std::uint32_t Write(Handle,const void*,std::uint32_t) override;
    void Close(Handle) override;
private:
    foundation::FileSystemRegistry& files_;
};

// INI GetReal returns a double in ST0 before game callers store a float.
// The engine's public GetReal already stores float; scaled game parameters
// need its existing linked-CRT double conversion before that store.
double ScoreIniReal(const foundation::IniReader& reader, const char* key, float fallback);

}
