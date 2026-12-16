#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "GameProcessShaderLibrary.h"
#include "recovery/foundation_file_streams.h"
#include "native_dx9_initialization.h"
#include "LrcLog.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <vector>

namespace lrc::game {
namespace {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
using foundation::ContainerAllocator;
using foundation::RawStorage;

std::int32_t integer(foundation::ByteInput& input) {
    std::int32_t value; input.Read(&value,4); return value;
}
std::int32_t count(foundation::ByteInput& input, std::uint32_t stride) {
    const auto value=integer(input);
    if(value<0 || static_cast<std::uint32_t>(value)>0x7fffffffu/stride)
        throw foundation::StreamError("Invalid original shader-cache array size");
    return value;
}
template<class T> void allocate(sh::ShaderValueTable<T>& table,std::int32_t n) {
    if(!n) {table.storage.count=0;return;}
    auto& a=*table.allocator;
    const auto bytes=static_cast<std::uint32_t>(n)*sizeof(T);
    auto* next=static_cast<unsigned char*>(a.reallocate(a.context,table.storage.data,bytes));
    if(!next) throw std::bad_alloc();
    table.storage.data=next;
    table.storage.capacity=static_cast<std::int32_t>(a.getSize(a.context,next)/sizeof(T));
    table.storage.count=n;
}
template<class T> void release(sh::ShaderValueTable<T>& table) {
    if(table.storage.data) table.allocator->release(table.allocator->context,table.storage.data);
    table.storage={};
}
template<class T> void values(sh::ShaderValueTable<T>& table,foundation::ByteInput& input) {
    allocate(table,count(input,sizeof(T)));
    if(table.storage.count) input.Read(table.storage.data,table.storage.count*sizeof(T));
}
template<class T> T loadView(const void* words) {T view;std::memcpy(&view,words,sizeof(view));return view;}
template<class T> void storeView(void* words,const T& view) {std::memcpy(words,&view,sizeof(view));}
void releaseText(sh::ShaderGlobalText& text) {
    if(text.storage.data) text.allocator->release(text.allocator->context,text.storage.data);
    text.storage={};
}
const char* text(const sh::ShaderGlobalText& value) {
    return value.storage.data && value.storage.count?reinterpret_cast<const char*>(value.storage.data):"";
}
dx::BufferAllocator buffer(ContainerAllocator& a) {
    return {a.context,a.allocate,a.getSize,a.reallocate,a.release};
}
struct ProgramSourceAllocator:sh::SourceAllocator {
    ContainerAllocator* captured;
    explicit ProgramSourceAllocator(ContainerAllocator& a):captured(&a) {methods=&Methods();}
    static void __thiscall Release(sh::SourceAllocator* base,void* pointer) {
        auto& a=*static_cast<ProgramSourceAllocator*>(base)->captured;
        a.release(a.context,pointer);
    }
    static const sh::SourceAllocatorMethods& Methods() {
        static const sh::SourceAllocatorMethods result{{},Release};return result;
    }
};
class CacheInput final:public foundation::ByteInput {
public:
    CacheInput(foundation::FileSystemRegistry& files,const char* filename)
        :files_(files),handle_(files.Open(filename,0x11)),input_(handle_) {
        if(!handle_) throw foundation::StreamError("Original shader cache is unavailable through VFS");
        size_=files.GetSize(*handle_);
    }
    ~CacheInput() override {files_.Close(handle_);}
    void Read(void* destination,std::int32_t bytes) override {
        if(bytes<0 || bytes>size_-input_.Tell())
            throw foundation::StreamError("Original shader cache is truncated");
        input_.Read(destination,bytes);
    }
    std::int32_t Position() const {return input_.Tell();}
    std::int32_t Size() const {return size_;}
private:
    foundation::FileSystemRegistry& files_;
    foundation::FileHandle* handle_;
    mutable foundation::FileInput input_;
    std::int32_t size_=0;
};
class SerializedNames final:public sh::ShaderSerializedNames {
public:
    explicit SerializedNames(ContainerAllocator& records,ContainerAllocator& strings)
        :strings_(strings) {entries_.allocator=&records;}
    ~SerializedNames() override {
        for(std::int32_t i=0;i<entries_.storage.count;++i) releaseText(entries_[i]);
        release(entries_);
    }
    void Read(foundation::ByteInput& input) { //00679188, String includes trailing NUL
        allocate(entries_,count(input,16));
        for(std::int32_t i=0;i<entries_.storage.count;++i) entries_[i]={{},&strings_};
        for(std::int32_t i=0;i<entries_.storage.count;++i) {
            const auto length=count(input,1);
            if(length==0x7fffffff) throw foundation::StreamError("Shader-cache string length overflow");
            auto& entry=entries_[i];
            entry.storage.data=static_cast<unsigned char*>(strings_.allocate(strings_.context,length+1));
            if(!entry.storage.data) throw std::bad_alloc();
            entry.storage.capacity=strings_.getSize(strings_.context,entry.storage.data);
            entry.storage.count=length+1;
            input.Read(entry.storage.data,length);
            unsigned char padding[3];if(length&3) input.Read(padding,4-(length&3));
            entry.storage.data[length]=0;
        }
    }
    const char* Lookup(std::int32_t index,std::int32_t) override {
        if(index<0 || index>=entries_.storage.count)
            throw foundation::StreamError("Original shader-cache name index is invalid");
        return text(entries_[index]);
    }
    std::int32_t Size() const {return entries_.storage.count;}
private:
    ContainerAllocator& strings_;
    sh::ShaderValueTable<sh::ShaderGlobalText> entries_{};
};
struct MaterialChannelWords {std::uint32_t words[6];}; //0066F0B4: serialized stride24
struct OwnedElementCode {
    sh::MaterialElementCode code;
    std::uint32_t serializedA0;
};
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(OwnedElementCode)==0xa4);
static_assert(sizeof(MaterialChannelWords)==24);
#endif
std::vector<unsigned char> holes(foundation::ByteInput& input,std::int32_t size) {
    std::vector<unsigned char> result(static_cast<std::size_t>(size),0);
    for(auto index=integer(input);index!=-1;index=integer(input)) {
        if(index<0 || index>=size) throw foundation::StreamError("Invalid shader-cache hole index");
        result[index]=1;
    }
    return result;
}
}
struct GameProcessShaderLibrary::State {
    GameProcessFoundation& process;
    sh::ShaderStateRuntime& shaderState;
    ContainerAllocator* arrays;
    sh::ShaderNameRegistry names{};
    sh::ShaderGlobalRuntime globals{};
    sh::ShaderVariantTable globalIntervals{};
    sh::ShaderVariantRuntime variants{};
    sh::RecoveredGlobalShaderVariants globalVariants;
    sh::ShaderGlobalLoadRuntime globalLoader;
    sh::ShaderVariantProgramRuntime programs;
    sh::ShaderVariantValueRuntime variantValues;
    sh::ShaderPointerTable<sh::MaterialShaderClass> classes{};
    sh::MaterialEngineDiagnostics diagnostics;
    sh::MaterialClassRegistry classRegistry;
    const char* loadingName=nullptr;
    sh::MaterialLoadRuntime materialLoader;
    ProgramSourceAllocator sourceAllocator;
    GameShaderLibraryCounts counts{};
    bool loaded=false;
    std::int32_t vertexConstants=96;
    foundation::StringBuffer queuedFilename;
    dx::InitializingDriver** driverCell=nullptr;
    foundation::ModuleRecord moduleRecord{};
    foundation::InitializationModule module{moduleRecord,this,
        [](foundation::InitializationModule&) {return "shaders";},
        [](foundation::InitializationModule& m) {static_cast<State*>(m.context)->InitializeConfigured();},
        [](foundation::InitializationModule& m) {static_cast<State*>(m.context)->Clear();}};

    State(GameProcessFoundation& f,resources::ManagedTextureManager& textures,sh::ShaderStateRuntime& state)
        :process(f),shaderState(state),arrays(&f.ScoreBackend()),globalVariants(variants,globalIntervals),
         globalLoader{globals,names},programs{variants,arrays,&globalIntervals},
         variantValues{programs,f.Bridge().FormatWorkspace()},diagnostics(f.Diagnostics()),
         classRegistry{classes,globalLoader.groupName,diagnostics},
         materialLoader{classRegistry,arrays,f.StringBackendCell(),&f,
            [](void* p) {return &static_cast<GameProcessFoundation*>(p)->StringBackend();},loadingName},
         sourceAllocator(*arrays),queuedFilename(f.StringBackend()) {
        names.records=arrays;names.strings=&f.StringBackend();
        names.hasCapacity=[](void*,void* p,std::uint32_t bytes) {return memory::AllocationHasCapacity(p,bytes);};
        globals.variables.allocator=buffer(*arrays);
        sh::ConnectShaderGlobalTextures(globals,textures);
        variants.strings=&f.StringBackend();variants.rangeArrays=arrays;
        variants.temporary=&f.DefaultBackend();variants.objects=&f.TemporaryBackend();
        variants.deleteContext=&f;
        variants.deleteObject=[](void* p,void* object) {static_cast<GameProcessFoundation*>(p)->Bridge().ReleaseAnyMemory(object);};
        variants.fallbackContext=&f;variants.fallbackStrings=materialLoader.fallbackStrings;
        variants.serializedInteger=&globalLoader.serializedInteger;
        globalIntervals.allocator=arrays;
        globalLoader.strings=arrays;globalLoader.fallbackContext=&f;
        globalLoader.fallbackStrings=materialLoader.fallbackStrings;globalLoader.variants=&globalVariants;
        globalLoader.groupName={{},arrays};
        sh::ConnectShaderVariantDiagnostics(programs,f.Diagnostics());
        sh::ConnectShaderVariantValueDiagnostics(variantValues,f.Diagnostics());
        classes.allocator=arrays;
        shaderState.pixelPrograms.allocator=buffer(*arrays);
        shaderState.vertexPrograms.allocator=buffer(*arrays);
        foundation::ConstructMaskedModule(moduleRecord,0x21,100);
    }
    void InitializeConfigured() { //006643A0/006646DC, original startup options0/FF/0
        if(!driverCell || !*driverCell) throw std::logic_error("Original shader module requires the initialized DX9 driver");
        const auto* caps=(*driverCell)->methods->GetCapabilities(*driverCell);
        if(!caps) throw std::logic_error("Original shader module requires actual adapter capabilities");
        foundation::IniReader configuration;
        configuration.LoadFileAndSelect("settings.ini","video",process.IniFiles());
        const auto* preference=configuration.GetString("shaders_ps","");
        std::int32_t profile=0xff;
        if(!_stricmp(preference,"v1.1")) profile=1;
        else if(!_stricmp(preference,"v1.3")) profile=2;
        else if(!_stricmp(preference,"v1.4")) profile=3;
        else if(!_stricmp(preference,"v2.0")) profile=4;
        if(profile==0xff) { //00664626, strongest actual native capability bit
            const auto levels=caps->pixelShaderLevels;
            profile=(levels&8)?4:(levels&4)?3:(levels&2)?2:(levels&1)?1:0;
        }
        static const char* suffix[]={"ffp","fsh11","fsh13","fsh14","fsh20"};
        foundation::StringBuffer path(process.StringBackend());
        path.Assign(queuedFilename.CStr());path.Append(".nogi.");path.Append(suffix[profile]);path.Append(".cached");
        Clear();shaderState.pixelShaderProfile=profile;vertexConstants=caps->maxVertexShaderConstants;
        loadingName=path.CStr();CacheInput input(process.Files(),path.CStr());
        try {Read(input);} catch(...) {Clear();throw;}
        loadingName=nullptr;
        LrcLog("[SHADER_LIBRARY] Original cache %s: classes=%d globals=%d pixel=%d vertex=%d elements=%d bytes=%d\n",
            path.CStr(),counts.classes,counts.globals,counts.pixelPrograms,counts.vertexPrograms,counts.elementCodes,counts.bytes);
    }
    template<class T> T* object(ContainerAllocator& a) {
        auto* value=static_cast<T*>(a.allocate(a.context,sizeof(T)));
        if(!value) throw std::bad_alloc();
        std::memset(value,0,sizeof(T));return value;
    }
    void ReadPrograms(dx::StateRegistry<sh::ShaderProgramRecord>& table,foundation::ByteInput& input) { //006719C8
        const auto n=count(input,20);if(n) {
            table.entries=static_cast<sh::ShaderProgramRecord*>(arrays->allocate(arrays->context,n*20u));
            if(!table.entries) throw std::bad_alloc();
            table.capacity=arrays->getSize(arrays->context,table.entries)/20;
        }
        for(std::int32_t i=0;i<n;++i) {
            table.entries[i]={0,0,nullptr,&sourceAllocator,-1};++table.count;
        }
        for(std::int32_t i=0;i<n;++i) {
            auto& entry=table.entries[i];const auto words=count(input,4);
            if(words) {
                entry.data=arrays->allocate(arrays->context,words*4u);if(!entry.data) throw std::bad_alloc();
                entry.capacity=arrays->getSize(arrays->context,entry.data)/4;
            }
            entry.count=words;input.Read(entry.data,words*4);
        }
    }
    void DeriveOverrides(sh::MaterialPassGroup& group) { //006703E8
        auto words=loadView<sh::ShaderValueTable<std::int32_t>>(group.unattributed10);
        std::int32_t offset=0;
        for(std::int32_t i=0;i<words.storage.count;) {
            const auto opcode=words[i++];
            if(i==words.storage.count) throw foundation::StreamError("Incomplete shader override instruction");
            const auto operand=words[i++];
            switch(opcode) {
            case 0x0d:case 0x0e:case 0x17:case 0x0f:offset+=4;break;
            case 0x10:case 0x18:offset+=16;break;
            case 0x11:case 0x12:case 0x13:case 0x14:case 0x42: {
                const sh::ShaderOverrideEntry entry{opcode==0x42?-512:operand,offset};
                foundation::InsertRecords(group.overrides.storage,*group.overrides.allocator,
                    group.overrides.storage.count,1,8,&entry,8);
                if(opcode==0x42) offset+=(std::min(vertexConstants,256)-operand)*16+4;
                else offset+=opcode==0x14?16:4;
                break;
            }
            default:throw foundation::StreamError("Unknown original shader override opcode");
            }
        }
    }
    void ReadPassGroup(sh::MaterialPassGroup& group,foundation::ByteInput& input) { //0066F694/0066F568
        allocate(group.passes,count(input,44));
        for(std::int32_t i=0;i<group.passes.storage.count;++i) {
            auto& pass=group.passes[i];pass={};pass.state.pixelProgram=pass.state.vertexProgram=-1;
            sh::ShaderValueTable<std::uint32_t> stateWords{{},arrays};storeView(pass.state.unrecovered,stateWords);
            pass.words.allocator=arrays;pass.unattributed28=0xffffffffu;
        }
        for(std::int32_t i=0;i<group.passes.storage.count;++i) {
            auto& pass=group.passes[i];pass.state.pixelProgram=integer(input);pass.state.vertexProgram=integer(input);
            auto stateWords=loadView<sh::ShaderValueTable<std::uint32_t>>(pass.state.unrecovered);
            try {values(stateWords,input);} catch(...) {storeView(pass.state.unrecovered,stateWords);throw;}
            storeView(pass.state.unrecovered,stateWords);
            values(pass.words,input);input.Read(&pass.unattributed28,4);
        }
        auto initial=loadView<sh::ShaderValueTable<std::int32_t>>(group.unattributed10);
        try {values(initial,input);} catch(...) {storeView(group.unattributed10,initial);throw;}
        storeView(group.unattributed10,initial);DeriveOverrides(group);
        ++counts.passGroups;counts.passes+=group.passes.storage.count;
    }
    void ReadCode(OwnedElementCode& owner,foundation::ByteInput& input,SerializedNames& serialized) { //0066F0B4
        auto& code=owner.code;
        auto prefix=loadView<sh::ShaderVariantCode>(code.unattributedPrefix);
        try {sh::LoadShaderVariantCode(prefix,input);} catch(...) {storeView(code.unattributedPrefix,prefix);throw;}
        storeView(code.unattributedPrefix,prefix);
        sh::LoadShaderVariantProgram(programs,code.variants,input,serialized);
        auto channels=loadView<sh::ShaderValueTable<MaterialChannelWords>>(code.unattributed4c);
        try {values(channels,input);} catch(...) {storeView(code.unattributed4c,channels);throw;}
        storeView(code.unattributed4c,channels);
        input.Read(&code.staticByteCount,4);input.Read(&code.dynamicByteCount,4);input.Read(&code.flagsByteOffset,4);
        values(code.initializerWords,input);values(code.variables,input);input.Read(&code.unattributed88,4);
        const auto n=count(input,4);sh::ShaderValueTable<sh::MaterialPassGroup*> table{code.passGroups.storage,arrays};
        allocate(table,n);if(n)std::memset(table.storage.data,0,n*4u);code.passGroups.storage=table.storage;
        const auto missing=holes(input,n);
        for(std::int32_t i=0;i<n;++i) if(!missing[i]) {
            auto* group=object<sh::MaterialPassGroup>(process.TemporaryBackend());code.passGroups[i]=group;
            group->passes.allocator=arrays;group->overrides.allocator=arrays;
            sh::ShaderValueTable<std::int32_t> initial{{},arrays};storeView(group->unattributed10,initial);
            ReadPassGroup(*group,input);
        }
        input.Read(&owner.serializedA0,4);input.Read(&code.unattributed8c,4);++counts.elementCodes;
    }
    void ReadClass(sh::MaterialShaderClass& shader,foundation::ByteInput& input,SerializedNames& serialized) { //0066FA80/00670294
        foundation::AssignStringStorage(shader.name.storage,*shader.name.allocator,serialized.Lookup(integer(input),1));
        sh::LoadShaderVariantProgram(programs,shader.variants,input,serialized);
        const auto n=count(input,4);sh::ShaderValueTable<sh::MaterialElementCode*> table{shader.elementCodes.storage,arrays};
        allocate(table,n);if(n)std::memset(table.storage.data,0,n*4u);shader.elementCodes.storage=table.storage;
        const auto missing=holes(input,n);
        for(std::int32_t i=0;i<n;++i) if(!missing[i]) {
            auto* owned=object<OwnedElementCode>(process.TemporaryBackend());shader.elementCodes[i]=&owned->code;
            auto& code=owned->code;
            sh::ShaderVariantCode prefix{-1,{},arrays};storeView(code.unattributedPrefix,prefix);
            sh::ConstructShaderVariantProgram(programs,code.variants);
            sh::ShaderValueTable<MaterialChannelWords> channels{{},arrays};storeView(code.unattributed4c,channels);
            code.initializerWords.allocator=arrays;code.variables.allocator=arrays;code.passGroups.allocator=arrays;
            code.unattributed88=0xffffffffu;
            ReadCode(*owned,input,serialized);
        }
        allocate(shader.staticVariables,count(input,44));
        for(std::int32_t i=0;i<shader.staticVariables.storage.count;++i) {
            shader.staticVariables[i]={};sh::ShaderGlobalText name{{},arrays};
            storeView(shader.staticVariables[i].unattributedPrefix,name);
        }
        for(std::int32_t i=0;i<shader.staticVariables.storage.count;++i) {
            auto& variable=shader.staticVariables[i];
            auto name=loadView<sh::ShaderGlobalText>(variable.unattributedPrefix);
            foundation::AssignStringStorage(name.storage,*name.allocator,serialized.Lookup(integer(input),1));
            storeView(variable.unattributedPrefix,name);variable.nameId=sh::InternShaderName(names,text(name));
            input.Read(&variable.type,4);input.Read(variable.unattributedValue,16);input.Read(&variable.dynamic,1);
        }
        ++counts.classes;counts.staticVariables+=shader.staticVariables.storage.count;
    }
    void DeletePassGroup(sh::MaterialPassGroup& group) { //0066EC9C
        for(std::int32_t i=0;i<group.passes.storage.count;++i) {
            auto stateWords=loadView<sh::ShaderValueTable<std::uint32_t>>(group.passes[i].state.unrecovered);
            release(stateWords);release(group.passes[i].words);
        }
        release(group.passes);
        auto initial=loadView<sh::ShaderValueTable<std::int32_t>>(group.unattributed10);release(initial);
        release(group.overrides);process.Bridge().ReleaseAnyMemory(&group);
    }
    void DeleteCode(sh::MaterialElementCode& code) { //0066EECC
        for(std::int32_t i=0;i<code.passGroups.storage.count;++i) if(code.passGroups[i])DeletePassGroup(*code.passGroups[i]);
        sh::ShaderValueTable<sh::MaterialPassGroup*> groups{code.passGroups.storage,code.passGroups.allocator};release(groups);
        release(code.variables);release(code.initializerWords);
        auto channels=loadView<sh::ShaderValueTable<MaterialChannelWords>>(code.unattributed4c);release(channels);
        sh::DestroyShaderVariantProgram(programs,code.variants);
        auto prefix=loadView<sh::ShaderVariantCode>(code.unattributedPrefix);
        if(prefix.bytes.data)prefix.allocator->release(prefix.allocator->context,prefix.bytes.data);
        process.Bridge().ReleaseAnyMemory(&code);
    }
    void DeleteClass(sh::MaterialShaderClass& shader) { //00670844
        for(std::int32_t i=0;i<shader.elementCodes.storage.count;++i) if(shader.elementCodes[i])DeleteCode(*shader.elementCodes[i]);
        sh::ShaderValueTable<sh::MaterialElementCode*> codes{shader.elementCodes.storage,shader.elementCodes.allocator};release(codes);
        for(std::int32_t i=0;i<shader.staticVariables.storage.count;++i) {
            auto name=loadView<sh::ShaderGlobalText>(shader.staticVariables[i].unattributedPrefix);releaseText(name);
        }
        release(shader.staticVariables);releaseText(shader.name);
        sh::DestroyShaderVariantProgram(programs,shader.variants);process.Bridge().ReleaseAnyMemory(&shader);
    }
    void Clear() {
        for(std::int32_t i=0;i<classes.storage.count;++i) if(classes[i])DeleteClass(*classes[i]);
        sh::ShaderValueTable<sh::MaterialShaderClass*> table{classes.storage,classes.allocator};release(table);classes.storage={};
        sh::ClearShaderGlobals(globalLoader);releaseText(globalLoader.groupName);
        sh::ClearShaderNames(names);
        sh::ClearPixelProgramRegistry(shaderState);sh::ClearVertexProgramRegistry(shaderState);
        counts={};loaded=false;loadingName=nullptr;
    }
    void Read(CacheInput& input) { //00670BAC, flag0 startup bypasses source timestamp tests
        if(integer(input)!=0x20687370 || integer(input)!=0x31312e31)
            throw foundation::StreamError("Original shader-cache header/version mismatch");
        SerializedNames sources(*arrays,process.StringBackend());sources.Read(input);counts.sourceFiles=sources.Size();
        SerializedNames serialized(*arrays,process.StringBackend());serialized.Read(input);counts.serializedNames=serialized.Size();
        ReadPrograms(shaderState.pixelPrograms,input);ReadPrograms(shaderState.vertexPrograms,input);
        sh::LoadShaderGlobals(globalLoader,input,serialized);
        const auto n=count(input,4);sh::ShaderValueTable<sh::MaterialShaderClass*> table{classes.storage,arrays};
        allocate(table,n);if(n)std::memset(table.storage.data,0,n*4u);classes.storage=table.storage;
        const auto missing=holes(input,n);
        for(std::int32_t i=0;i<n;++i) if(!missing[i]) {
            auto* shader=object<sh::MaterialShaderClass>(*arrays);classes[i]=shader;
            sh::ConstructShaderVariantProgram(programs,shader->variants);
            shader->elementCodes.allocator=arrays;shader->staticVariables.allocator=arrays;
            shader->name={{},arrays};ReadClass(*shader,input,serialized);
        }
        if(integer(input)!=0x666f657c || input.Position()!=input.Size())
            throw foundation::StreamError("Original shader-cache EOF marker/length mismatch");
        counts.names=names.storage.count;counts.globals=globals.variables.count;
        counts.pixelPrograms=shaderState.pixelPrograms.count;counts.vertexPrograms=shaderState.vertexPrograms.count;
        counts.bytes=input.Position();loaded=true;
    }
};
GameProcessShaderLibrary::GameProcessShaderLibrary(GameProcessFoundation& f,
    resources::ManagedTextureManager& textures,sh::ShaderStateRuntime& runtime)
    :state_(std::make_unique<State>(f,textures,runtime)) {}
GameProcessShaderLibrary::~GameProcessShaderLibrary() {state_->Clear();}
void GameProcessShaderLibrary::Configure(const char* name,std::uint8_t gi,
    std::uint32_t maximumProfile,std::uint32_t flags,dx::InitializingDriver*& driver) {
    if(gi || maximumProfile!=0xff || flags)
        throw std::logic_error("Shader cache owner currently composes the original startup options0/FF/0 only");
    state_->queuedFilename.Assign(name?name:"");state_->driverCell=&driver;
    state_->process.Modules().Register(&state_->module);
}
void GameProcessShaderLibrary::LoadCache(const char* filename,std::int32_t vertexConstants) {
    state_->Clear();state_->vertexConstants=vertexConstants;state_->loadingName=filename;
    CacheInput input(state_->process.Files(),filename);
    try {state_->Read(input);} catch(...) {state_->Clear();throw;}
    state_->loadingName=nullptr;
}
void GameProcessShaderLibrary::Shutdown() {state_->Clear();}
bool GameProcessShaderLibrary::Loaded() const noexcept {return state_->loaded;}
const GameShaderLibraryCounts& GameProcessShaderLibrary::Counts() const noexcept {return state_->counts;}
sh::MaterialLoadRuntime& GameProcessShaderLibrary::MaterialReader() noexcept {return state_->materialLoader;}
sh::MaterialClassRegistry& GameProcessShaderLibrary::Classes() noexcept {return state_->classRegistry;}
sh::ShaderNameRegistry& GameProcessShaderLibrary::Names() noexcept {return state_->names;}
sh::ShaderGlobalRuntime& GameProcessShaderLibrary::Globals() noexcept {return state_->globals;}
sh::ShaderVariantValueRuntime& GameProcessShaderLibrary::VariantValues() noexcept {return state_->variantValues;}
sh::ShaderVariantProgramRuntime& GameProcessShaderLibrary::Programs() noexcept {return state_->programs;}
}
