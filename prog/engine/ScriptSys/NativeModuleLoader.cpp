#include "NativeModuleLoader.h"

namespace dagor::script {
void NativeModuleLoader::formatName(lrc::foundation::StringBuffer& name,const char* path) {
    // The original constructor first attempts an empty String. If that initial
    // allocation fails, it skips printf and the caller still uses empty text.
    name.Assign(nullptr);
    if(name.Storage().count!=0)
        (void)lrc::foundation::StringPrintf(name,formatting_,260,"%s.pdl",path);
}
int NativeModuleLoader::load(const char* path) {
    if(!currentStrings_)throw NativeModuleError("Native PDL String allocator is null");
    lrc::foundation::StringBuffer name(*currentStrings_);
    formatName(name,path);
    NativeModuleFileInput input(files_,name.CStr());
    if(!input.opened())return -1;
    const auto length=input.length();
    // Pass the original path pointer again: file-open callbacks can change it
    // or the current String allocator before the second formatting operation.
    return load(path,input,length);
}
int NativeModuleLoader::load(const char* path,NativeModuleInput& input,std::int32_t length) {
    if(!interface_.ensure)throw NativeModuleError("PDL loader requires an engine interface initializer");
    interface_.ensure(interface_.context);
    if(!currentStrings_)throw NativeModuleError("Native PDL String allocator is null");
    lrc::foundation::StringBuffer name(*currentStrings_);
    formatName(name,path);
    return modules_.activate(name.CStr(),input,length);
}
} // namespace dagor::script
