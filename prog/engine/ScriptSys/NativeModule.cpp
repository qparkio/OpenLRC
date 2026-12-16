#include "NativeModule.h"
#include <algorithm>
#include <cstring>
#include <limits>

namespace dagor::script {
namespace {
std::uint16_t word(const unsigned char* p) {return std::uint16_t(p[0]|(std::uint16_t(p[1])<<8));}
std::uint32_t dword(const unsigned char* p) {
    return std::uint32_t(p[0])|(std::uint32_t(p[1])<<8)|(std::uint32_t(p[2])<<16)|(std::uint32_t(p[3])<<24);
}
std::int32_t signedWord(std::uint32_t value) {std::int32_t result;std::memcpy(&result,&value,4);return result;}
bool sameName(const char* a,const char* b) {
    // Installed module/import paths are ASCII. The engine's CRT locale table
    // for non-ASCII names is a remaining boundary, not the current C locale.
    for(;;++a,++b) {
        auto left=static_cast<unsigned char>(*a),right=static_cast<unsigned char>(*b);
        if(left>='A'&&left<='Z')left=static_cast<unsigned char>(left+'a'-'A');
        if(right>='A'&&right<='Z')right=static_cast<unsigned char>(right+'a'-'A');
        if(left!=right)return false;
        if(!left)return true;
    }
}
std::uint32_t readDword(NativeModuleInput& input) {unsigned char b[4];input.Read(b,4);return dword(b);}
}
std::uint32_t NativeModuleCore::find(const char* name) const {
    static constexpr const char* names[]={"@dlfree@4","@dlfree_anywhere@4","@dlmalloc@4",
        "@dlmsize@4","@dlrealloc@8","cdebug","engine"};
    const std::uint32_t values[]={free,freeAnywhere,allocate,size,reallocate,debug,engine};
    for(std::size_t i=0;i<7;++i) {
        const int result=std::strcmp(names[i],name);
        if(result==0)return values[i];
        if(result>0)break;
    }
    return 0;
}
NativeModuleImage::NativeModuleImage(NativeModuleHost& host,NativeModuleMemory memory,
    std::uint32_t firstRva,std::uint32_t size,std::uint32_t exports,std::uint32_t imports,std::uint32_t entryRva)
    :host_(host),memory_(memory),alignment_(((memory.address+0xfffu)&~0xfffu)-memory.address),
     firstSectionAddress_(memory.address+alignment_),firstSectionRva_(firstRva),mappedSize_(size),
     exportsRva_(exports),importsRva_(imports),entryPoint_(addressOf(entryRva)) {
    if(!memory.storage||alignment_>memory.size||size>memory.size-alignment_)
        throw NativeModuleError("Image allocator returned an invalid address span");
}
NativeModuleImage::~NativeModuleImage() {host_.freeImage(memory_);}
std::uint32_t NativeModuleImage::addressOf(std::uint32_t rva) const noexcept {
    return firstSectionAddress_-firstSectionRva_+rva;
}
std::int32_t NativeModuleImage::references() const noexcept {return signedWord(references_);}
const unsigned char* NativeModuleImage::at(std::uint32_t rva,std::size_t count) const {
    const auto offset=rva-firstSectionRva_;
    if(offset>mappedSize_||count>mappedSize_-offset)
        throw NativeModuleError("PE field points outside its mapped sections");
    return bytes()+offset;
}
unsigned char* NativeModuleImage::at(std::uint32_t rva,std::size_t count) {
    return const_cast<unsigned char*>(static_cast<const NativeModuleImage&>(*this).at(rva,count));
}
std::uint32_t NativeModuleImage::read32(std::uint32_t rva) const {return dword(at(rva,4));}
std::uint16_t NativeModuleImage::read16(std::uint32_t rva) const {return word(at(rva,2));}
void NativeModuleImage::write32(std::uint32_t rva,std::uint32_t value) {
    auto* p=at(rva,4);for(unsigned i=0;i<4;++i)p[i]=static_cast<unsigned char>(value>>(i*8));
}
const char* NativeModuleImage::string(std::uint32_t rva) const {
    const auto* result=at(rva,1);
    if(!std::memchr(result,0,mappedSize_-(rva-firstSectionRva_)))
        throw NativeModuleError("Unterminated PE name");
    return reinterpret_cast<const char*>(result);
}
std::uint32_t NativeModuleImage::findExport(const char* name) const {
    if(!exportsRva_)return 0;
    const auto functions=read32(exportsRva_+28),names=read32(exportsRva_+32);
    const auto ordinals=read32(exportsRva_+36),count=read32(exportsRva_+24);
    for(std::uint32_t i=0;i<count;++i)
        if(std::strcmp(string(read32(names+i*4)),name)==0)
            return addressOf(read32(functions+std::uint32_t(read16(ordinals+i*2))*4));
    return 0;
}
std::uint32_t NativeModuleImage::findOrdinal(std::uint32_t ordinal) const {
    if(!exportsRva_)return 0;
    const auto index=ordinal-read32(exportsRva_+16);
    if(signedWord(index)<0||index>=read32(exportsRva_+20))return 0;
    return addressOf(read32(read32(exportsRva_+28)+index*4));
}
const NativeModuleImage* NativeModuleRegistry::image(int index) const {return checkedImage(index);}
NativeModuleImage* NativeModuleRegistry::checkedImage(int index) const {
    if(index<0||static_cast<std::size_t>(index)>=modules_.size())
        throw NativeModuleError("Native module table index is out of range");
    return modules_[static_cast<std::size_t>(index)].get();
}
int NativeModuleRegistry::find(const char* name) const {
    for(std::size_t i=0;i<modules_.size();++i)
        if(modules_[i]&&sameName(modules_[i]->name_.c_str(),name))return static_cast<int>(i);
    return -1;
}
std::unique_ptr<NativeModuleImage> NativeModuleRegistry::readImage(NativeModuleInput& input,std::uint32_t length) {
    const auto beginning=static_cast<std::uint32_t>(input.tell());
    unsigned char magic[2];input.Read(magic,2);
    if(word(magic)!=0x5a4d)return {};
    input.seekTo(signedWord(beginning+0x3c));
    const auto peOffset=readDword(input);
    if(peOffset==0||peOffset>=length)return {};
    input.seekTo(signedWord(beginning+peOffset));
    std::array<unsigned char,0xc8> header{};input.Read(header.data(),static_cast<int>(header.size()));
    const auto sections=word(header.data()+6);
    if(!sections)return {};
    input.seekTo(signedWord(beginning+peOffset+24+word(header.data()+20)));
    std::vector<unsigned char> sectionTable(std::size_t(sections)*40);
    input.Read(sectionTable.data(),static_cast<int>(sectionTable.size()));
    std::uint32_t firstRva=0xffffffffu,lastRva=0;
    for(unsigned i=0;i<sections;++i) {
        const auto* section=sectionTable.data()+std::size_t(i)*40;
        const auto rva=dword(section+12),size=std::max(dword(section+8),dword(section+16));
        firstRva=std::min(firstRva,rva);lastRva=std::max(lastRva,rva+size);
    }
    const auto imageSize=lastRva-firstRva;
    if(imageSize>std::numeric_limits<std::uint32_t>::max()-0x1000u)
        throw NativeModuleError("PE image allocation size wraps");
    auto memory=host_.allocateImage(imageSize+0x1000u); // 00585B90: one extra 4K page, then align
    if(!memory.storage)return {};
    auto result=std::unique_ptr<NativeModuleImage>(new NativeModuleImage(host_,memory,firstRva,imageSize,
        dword(header.data()+120),dword(header.data()+128),dword(header.data()+40)));
    for(unsigned i=0;i<sections;++i) {
        const auto* section=sectionTable.data()+std::size_t(i)*40;
        const auto rva=dword(section+12),rawSize=dword(section+16),virtualSize=dword(section+8);
        input.seekTo(signedWord(beginning+dword(section+20)));
        input.Read(result->at(rva,rawSize),signedWord(rawSize));
        const auto tail=signedWord(virtualSize-rawSize);
        if(tail>0)std::memset(result->at(rva+rawSize,static_cast<std::size_t>(tail)),0,static_cast<std::size_t>(tail));
    }
    if(!bindImports(*result))return {};
    const auto displacement=result->addressOf(0)-dword(header.data()+52);
    const auto relocationRva=dword(header.data()+160),relocationBytes=dword(header.data()+164);
    std::uint32_t consumed=0;
    while(consumed<relocationBytes) {
        const auto block=relocationRva+consumed,blockSize=result->read32(block+4);
        if(blockSize<8)throw NativeModuleError("PE relocation block cannot advance");
        const auto count=(blockSize-8)/2;
        for(std::uint32_t i=0;i<count;++i) {
            const auto entry=result->read16(block+8+i*2);
            if((entry>>12)==3) {
                const auto target=result->read32(block)+(entry&0xfffu);
                result->write32(target,result->read32(target)+displacement);
            }
        }
        consumed+=blockSize;
    }
    return result;
}
bool NativeModuleRegistry::bindImportTable(NativeModuleImage& module,std::uint32_t lookup,
    std::uint32_t addresses,const NativeModuleImage* dependency,bool core) {
    for(std::uint32_t i=0;;++i) {
        const auto entry=module.read32(lookup+i*4),value=entry&0x7fffffffu;
        if(!value)return true; // the native terminator check masks the ordinal bit
        std::uint32_t address=0;
        if(entry&0x80000000u) {
            if(core)return false;
            address=dependency->findOrdinal(value);
        } else {
            const auto* name=module.string(value+2);
            address=core?core_.find(name):dependency->findExport(name);
        }
        if(!address)return false;
        module.write32(addresses+i*4,address);
    }
}
bool NativeModuleRegistry::bindImports(NativeModuleImage& module) {
    if(!module.importsRva_)return true;
    for(auto descriptor=module.importsRva_;module.read32(descriptor)!=0;descriptor+=20) {
        const auto* name=module.string(module.read32(descriptor+12));
        const bool core=sameName(name,"DagorEngine.CORE");
        NativeModuleImage* dependency=nullptr;
        if(!core) {
            int index=find(name);
            if(index>=0) {
                dependency=checkedImage(index);++dependency->references_;
            } else {
                auto input=host_.openDependency(name);
                // 00585A53..00585ADA really closes a NON-null file handle and
                // rejects it. The null-handle branch instead requests length
                // and attempts a load. Preserve this decision; do not replace
                // it with an ordinary successful recursive file load.
                if(!input)throw NativeModuleError("Missing dependency has no file-stream adapter");
                if(!input->opened())index=load(name,*input,input->length());
                if(index>=0)dependency=checkedImage(index);
            }
            if(!dependency)return false;
        }
        if(!bindImportTable(module,module.read32(descriptor),module.read32(descriptor+16),dependency,core))
            return false; // prior dependency references are not rolled back by native
    }
    return true;
}
void NativeModuleRegistry::notify(NativeModuleImage& module,int index,std::uint32_t reason) {
    if(module.entryPoint_) {
        const std::uint32_t arguments[]={static_cast<std::uint32_t>(index),reason,0};
        (void)host_.call(module.entryPoint_,arguments,3);
    }
}
int NativeModuleRegistry::load(const char* name,NativeModuleInput& input,std::int32_t length) {
    const char* moduleName=name?name:"";
    const int existing=find(moduleName);
    if(existing>=0) {++checkedImage(existing)->references_;return existing;}
    if(length==-1)length=signedWord(readDword(input));
    auto module=readImage(input,static_cast<std::uint32_t>(length));
    if(!module)return -1;
    const int index=static_cast<int>(modules_.size());
    auto* pointer=module.get();modules_.push_back(std::move(module));
    notify(*pointer,index,1);
    pointer->name_=moduleName;pointer->references_=1;
    notify(*pointer,index,2);
    return index;
}
int NativeModuleRegistry::activate(const char* name,NativeModuleInput& input,std::int32_t length) {
    const int index=load(name,input,length);
    if(index==-1)return -1;
    const auto entry=findExport(index,"entry");
    if(!entry||!(host_.call(entry,nullptr,0)&255u)) {unload(index);return -1;}
    return index;
}
std::uint32_t NativeModuleRegistry::findExport(int index,const char* name) const {
    const auto* module=checkedImage(index);return module?module->findExport(name):0;
}
bool NativeModuleRegistry::unloadIfPresent(int index) {
    if(index==-1)return false;
    (void)unload(index);return true;
}
bool NativeModuleRegistry::unload(int index) {
    auto* module=checkedImage(index);if(!module)return false;
    --module->references_;
    notify(*module,index,3);
    if(module->references()>0)return false;
    auto dying=std::move(modules_[static_cast<std::size_t>(index)]);
    if(dying->importsRva_)
        for(auto descriptor=dying->importsRva_;dying->read32(descriptor)!=0;descriptor+=20) {
            const auto* name=dying->string(dying->read32(descriptor+12));
            if(!sameName(name,"DagorEngine.CORE")) {
                const int dependency=find(name);
                if(dependency!=-1)(void)unload(dependency);
            }
        }
    notify(*dying,index,6);
    return true;
}
} // namespace dagor::script
