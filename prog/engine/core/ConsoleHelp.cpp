#include "ConsoleHelp.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::console {
namespace {
// Kept distinct from CommandDispatcher's array until both native call paths
// have their independent evidence. Both own pointer storage, not token text.
class HelpArguments {
public:
    explicit HelpArguments(foundation::ContainerAllocator& a):allocator_(a){}
    ~HelpArguments(){if(storage_.data)allocator_.release(allocator_.context,storage_.data);}
    void Append(char* token){
        if(storage_.count+1>storage_.capacity){
            const auto bytes=static_cast<std::uint32_t>((storage_.count+8)/8*8)*4;
            auto* next=static_cast<unsigned char*>(allocator_.reallocate(allocator_.context,storage_.data,bytes));
            const auto size=allocator_.getSize(allocator_.context,next);
            if(!next){
                foundation::InsertRecords(storage_,allocator_,storage_.count,1,4,&token,8);
                return;
            }
            storage_.capacity=static_cast<std::int32_t>(size>>2);
            storage_.data=next;
        }
        reinterpret_cast<char**>(storage_.data)[storage_.count++]=token;
    }
    char* const* Data()const{return reinterpret_cast<char**>(storage_.data);}
    std::int32_t Count()const{return storage_.count;}
private:
    foundation::RawStorage storage_;
    foundation::ContainerAllocator& allocator_;
};
void* AllocateCopy(void* context,std::size_t bytes){
    auto& a=*static_cast<foundation::ContainerAllocator*>(context);
    return a.allocate(a.context,static_cast<std::uint32_t>(bytes));
}
}
std::uint32_t QueryConsoleHelp(ConsoleHelpContext& c,const char* command){
    static_assert(sizeof(char*)==4,"Native console argument records require Win32");
    if(!command || !*command)return 0;
    char* copy=foundation::DuplicateString(command,{c.temporaryAllocator,AllocateCopy});
    HelpArguments arguments(*c.temporaryAllocator);
    for(char* token=std::strtok(copy," \t\r\n");token;token=std::strtok(nullptr," \t\r\n"))arguments.Append(token);
    arguments.Append(nullptr);
    // Unlike 0067D8C8, zero tokens still reach the processors and release copy.
    std::uint32_t result=0;
    for(std::int32_t index=0;index<c.processors.Count();++index){
        auto* processor=c.processors.At(index);
        result=c.help(c.callbackContext,*processor,arguments.Data(),arguments.Count()-1);
        if(static_cast<std::uint8_t>(result))break;
    }
    c.temporaryAllocator->release(c.temporaryAllocator->context,copy);
    if(!static_cast<std::uint8_t>(result))PrintConsole(c.display,c.formatter,"\nNo help for command '%s'",command);
    return result;
}
}
