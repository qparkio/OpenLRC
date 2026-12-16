#pragma once
#include "NativeModule.h"
#include "../recovery/foundation_vfs.h"

namespace dagor::script {
// Composition of the recovered FileSystemRegistry/FileInput. This adapter is
// not another claimed native entry. A successful open is owned until teardown;
// failure remains an actual null handle, including the loader's odd dependency
// branch that asks such a failed handle for its size.
class NativeModuleFileInput final:public NativeModuleInput {
public:
    NativeModuleFileInput(lrc::foundation::FileSystemRegistry& files,const char* path)
        :files_(files),handle_(files.Open(path,0x11)),input_(handle_) {}
    NativeModuleFileInput(const NativeModuleFileInput&)=delete;
    NativeModuleFileInput& operator=(const NativeModuleFileInput&)=delete;
    ~NativeModuleFileInput() override {if(handle_)files_.Close(handle_);}
    void Read(void* destination,std::int32_t bytes) override {input_.Read(destination,bytes);}
    std::int32_t tell() const override {return input_.Tell();}
    void seekTo(std::int32_t position) override {input_.SeekTo(position);}
    std::int32_t length() const override {
        if(!handle_)throw NativeModuleError("Native PDL GetSize received a null file handle");
        return files_.GetSize(*handle_);
    }
    bool opened() const override {return handle_!=nullptr;}
private:
    lrc::foundation::FileSystemRegistry& files_;
    lrc::foundation::FileHandle* handle_;
    mutable lrc::foundation::FileInput input_;
};
} // namespace dagor::script
