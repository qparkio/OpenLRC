#include "GameConsoleBuiltins.h"
#include "GameConsoleCommandNames.h"
#include "GameGuiConsole.h"
#include "GameState.h"
#include "GameProcessPhysicalConsole.h"
#include "core/ConsoleValues.h"
#include "recovery/foundation_ini.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
GameConsoleBuiltins* activeBuiltins=nullptr;
const char* const names[]={"cls","conspeed","con","help","savecon","cmdlist"};
const char* const helpNames[]={"con","help","savecon","cls","conspeed","cmdlist"};
const char* const helpText[]={
    "\ncon {full|half|min|<percent>}","\nhelp <command>","\nsavecon <filename>",
    "\ncls - clear console","\nconspeed - define console show/hide speed (pixels/sec)",
    "\ncmdlist [<part_of_the_command>]"};
constexpr std::uint32_t applicationProcessorTable = 0x009fe9e0u;
// Original collector 006CC524 passes these existing string cells to 00569344.
// Keep discovery independent of which command handlers currently bind.
constexpr const char* applicationCommandNames[] = {
    "texinfo", "quit", "fatality", "gpfault", "stkoverflow",
    "intdbz", "floatdbz", "reloadui", "screenshot", "screenshotfmt",
    "screenmovie", "cubeshot", "logwarn", "logerr", "startlog",
    "closelog", "restart", "drawfps", "markmem", "unmarkmem",
    "memspoil", "memleaks", "meminfo", "logmeminfo", "d3dinfo",
    "sndinfo", "logcharmap", "resettex", "gamma", "shadows",
    "debugtex",
};
bool Equal(const char* a,const char* b){return ::_stricmp(a,b)==0;}
const char* TextOf(const console::ConsoleStoredString& s){return s.bytes.data&&s.bytes.count>0?reinterpret_cast<const char*>(s.bytes.data):"";}
struct Strings {
    console::ConsoleStringArray value;
    explicit Strings(foundation::ContainerAllocator& allocator):value{{},&allocator}{}
    ~Strings(){console::ReleaseConsoleStrings(value);}
};
//This is the native Tab<String> ABI used by Editor/AI/Portal+08. In particular
//its allocator words are IMemAlloc pointers, not semantic ContainerAllocator*.
struct NativeStrings {
    NativeConsoleCommandNameArray value;
    explicit NativeStrings(NativeScoreAllocator* allocator) : value{0, 0, nullptr, allocator} {}
    ~NativeStrings() {
        for (std::int32_t i = 0; i < value.count; ++i) {
            auto& string = value.entries[i];
            if (string.characters) string.allocator->methods->release(string.allocator, string.characters);
        }
        if (value.entries) value.allocator->methods->release(value.allocator, value.entries);
    }
};
template<class MakeRecord>
void AppendNameRecord(foundation::RawStorage& table, foundation::ContainerAllocator& tableAllocator,
    foundation::ContainerAllocator& strings, const char* text, MakeRecord makeRecord) {
    const auto bytes = static_cast<std::uint32_t>(std::strlen(text) + 1);
    auto* data = static_cast<unsigned char*>(strings.allocate(strings.context, bytes));
    if (!data) throw std::bad_alloc();
    try {
        const auto capacity = strings.getSize(strings.context, data);
        if (capacity < bytes) throw std::bad_alloc();
        std::memcpy(data, text, bytes);
        const auto record = makeRecord(foundation::RawStorage{
            static_cast<std::int32_t>(capacity), static_cast<std::int32_t>(bytes), data});
        if (foundation::InsertRecords(table, tableAllocator, table.count, 1, sizeof(record), &record, 8) < 0) {
            throw std::bad_alloc();
        }
    } catch (...) {
        strings.release(strings.context, data);
        throw;
    }
}
void CollectNative(GameProcessFoundation& process,console::Processor& p,console::ConsoleStringArray& out){
    auto& record=p.record;
    if(record.virtualTable==reinterpret_cast<std::uint32_t>(&PhysicalConsoleProcessorMethods())){
        GameProcessPhysicalConsole::Required().CollectCommands(out);return;
    }
    if (record.virtualTable == applicationProcessorTable) {
        // This semantic registry record carries the original table identity.
        for (auto name : applicationCommandNames) {
            AppendConsoleCommandName(out, process.StringBackend(), name);
        }
        return;
    }
    NativeStrings native(process.Bridge().RequiredDefaultAllocator());
    using Collect=void(__thiscall*)(NativeGameConsoleProcessor*,NativeConsoleCommandNameArray*);
    auto endpoint=reinterpret_cast<Collect>(GameNativeConsoleProcessorMethodsOf(record).abstract08[0]);
    endpoint(&record,&native.value);
    for(std::int32_t i=0;i<native.value.count;++i){auto& s=native.value.entries[i];
        AppendConsoleCommandName(out,process.Bridge().CapturedAllocator(s.allocator),s.characters&&s.count>0?s.characters:"");}
}
bool Percent(const char* text,float& result){
#if defined(_MSC_VER) && defined(_M_IX86)
    const double parsed=console::ParseReal(text);const float hundred=100.f,one=1.f;std::uint32_t accepted=0;
    float* destination=&result;
    //0067c26b..a5 compares the extended quotient before storing its float.
    //Unordered input takes the original upper-clamp branch and becomes1.
    __asm {
        fld parsed
        fdiv hundred
        fldz
        fcom st(1)
        fnstsw ax
        sahf
        jbe positiveOrUnordered
        fstp st(0)
        fstp st(0)
        jmp finished
    positiveOrUnordered:
        fstp st(0)
        fld one
        fcom st(1)
        fnstsw ax
        sahf
        jnc clamped
        fst st(1)
    clamped:
        fstp st(0)
        fldz
        fcomp st(1)
        fnstsw ax
        sahf
        jz rejectedZero
        mov eax,destination
        fstp dword ptr [eax]
        mov accepted,1
        jmp finished
    rejectedZero:
        fstp st(0)
    finished:
    }
    return accepted!=0;
#else
    auto value=static_cast<long double>(console::ParseReal(text))/100.0L;
    if(value<=0)return false;
    if(!(value<=1))value=1; //the original unordered upper comparison also clamps
    result=static_cast<float>(value);return true;
#endif
}
GameConsoleBuiltins& Owner(NativeGameConsoleProcessor* record){auto& s=GameConsoleBuiltins::Required();
    if(record!=&s.Processor())throw std::invalid_argument("Foreign native builtin console processor");return s;}
void __fastcall Destroy(NativeGameConsoleProcessor* record,void*,std::uint32_t flags){
    if(flags&1)throw std::logic_error("Builtin console processor is borrowed process storage");Owner(record).Shutdown();}
void __fastcall Removed(NativeGameConsoleProcessor*){} //00453994
void __fastcall Collect(NativeGameConsoleProcessor* record, void*, NativeConsoleCommandNameArray* out) {
    Owner(record);
    auto& process = GameNativeConsoleProcessorBindings::Required().process;
    auto& bridge = process.Bridge();
    for (auto* name : names) {
        AppendConsoleCommandName(*out, bridge, bridge.StringAllocator(), name);
    }
}
std::uint32_t __fastcall Help(NativeGameConsoleProcessor* record,void*,char* const* args,std::int32_t count){return Owner(record).Help(args,count);}
std::uint32_t __fastcall Command(NativeGameConsoleProcessor* record,void*,char* const* args,std::int32_t count){return Owner(record).Dispatch(args,count);}
const NativeGameConsoleProcessorMethods methods{
    reinterpret_cast<decltype(methods.destroy)>(Destroy),reinterpret_cast<decltype(methods.removed)>(Removed),
    {reinterpret_cast<std::uintptr_t>(Collect),reinterpret_cast<std::uintptr_t>(Help)},
    reinterpret_cast<decltype(methods.command)>(Command)};
}
void AppendConsoleCommandName(console::ConsoleStringArray& output,
    foundation::ContainerAllocator& strings, const char* text) {
    AppendNameRecord(output.strings, *output.allocator, strings, text,
        [&](foundation::RawStorage bytes) { return console::ConsoleStoredString{bytes, &strings}; });
}
void AppendConsoleCommandName(NativeConsoleCommandNameArray& output,
    GameFoundationBridge& bridge, NativeScoreAllocator* strings, const char* text) {
    foundation::RawStorage table{output.capacity, output.count, reinterpret_cast<unsigned char*>(output.entries)};
    AppendNameRecord(table, bridge.CapturedAllocator(output.allocator), bridge.CapturedAllocator(strings), text,
        [&](foundation::RawStorage bytes) {
            return NativeScoreString{bytes.capacity, bytes.count, reinterpret_cast<char*>(bytes.data), strings};
        });
    output.capacity = table.capacity;
    output.count = table.count;
    output.entries = reinterpret_cast<NativeScoreString*>(table.data);
}
GameConsoleBuiltins::GameConsoleBuiltins(GameProcessFoundation& process,GameNativeConsoleProcessorBindings& bindings,
    console::ConsoleControlsContext& controls,console::ConsoleFormatApi format,foundation::ContainerAllocator*& temporary)
    :foundation_(process),bindings_(bindings),controls_(controls),formatter_(format),
     record_(raceConsole.get<NativeGameConsoleProcessor, 0x1c>()),
     help_{bindings.registry,temporary,this,QueryHelp,controls.display,format}{
    if(&bindings.process!=&process)throw std::invalid_argument("Builtins require the canonical process console registry");
    if(activeBuiltins&&activeBuiltins!=this)throw std::logic_error("Builtin console processor already composed");
    activeBuiltins=this;ConstructGameNativeConsoleProcessor(&record_,nullptr,1000);
    record_.virtualTable=reinterpret_cast<std::uint32_t>(&methods);
    process.Exits().add(process.Exits().context,Exit,this);
}
GameConsoleBuiltins::~GameConsoleBuiltins(){Shutdown();if(activeBuiltins==this)activeBuiltins=nullptr;}
GameConsoleBuiltins& GameConsoleBuiltins::Required(){if(!activeBuiltins)throw std::logic_error("Builtin console owner is not composed");return *activeBuiltins;}
NativeGameConsoleProcessor& GameConsoleBuiltins::Processor()noexcept{return record_;}
void GameConsoleBuiltins::Exit(void* p){auto& s=*static_cast<GameConsoleBuiltins*>(p);s.Shutdown();DestroyGameNativeConsoleProcessorBase(&s.record_);}
void GameConsoleBuiltins::Initialize(){
    RegisterGameNativeConsoleProcessor(&record_);registered_=true;
    auto& history=controls_.history;console::ReleaseConsoleStrings(history.commands);history.commands.strings={};history.cursor=-1;
    foundation::IniReader file;file.LoadFileAndSelect("console_UI.cfg","last_commands",foundation_.IniFiles());
    for(int i=1;i<=32;++i){char key[16];std::snprintf(key,sizeof(key),"%d",i);
        if(const auto* text=file.GetString(key,nullptr))AppendConsoleCommandName(history.commands,*history.currentStrings,text);}
}
void GameConsoleBuiltins::Shutdown(){if(registered_){RemoveAndNotifyGameNativeConsoleProcessor(&record_);registered_=false;}}
void GameConsoleBuiltins::Text(const char* text){console::WriteConsoleText(controls_.display,text);}
void GameConsoleBuiltins::Clear(){
    auto& owner=GameGuiConsoleServices::Required();auto* view=owner.RuntimeDisplay(controls_.display.active);
    if(!view)throw std::logic_error("cls requires the actual native console display");
    console::ConsoleStringArray empty{{},&foundation_.ScoreBackend()};view->methods->importLines(view,&empty);
}
void GameConsoleBuiltins::Height(float value){
    auto& bits=raceConsoleOpacityBits;std::memcpy(&bits,&value,4);
    if(!controls_.display.active)return;
    auto* view=GameGuiConsoleServices::Required().RuntimeDisplay(controls_.display.active);view->methods->setHeight(view,value);
}
void GameConsoleBuiltins::Save(const char* file){
    auto* view=GameGuiConsoleServices::Required().RuntimeDisplay(controls_.display.active);
    if(!view)throw std::logic_error("savecon requires the actual native console display");
    //Original GUI ConsoleRenderer slot+24 is004010c4 RET4. Preserve the call,
    //including its filename argument; do not invent a successful file export.
    view->methods->unused24(view,reinterpret_cast<std::uint32_t>(file));
}
void GameConsoleBuiltins::CollectCommands(console::ConsoleStringArray& out){
    for(auto* name:names)AppendConsoleCommandName(out,foundation_.StringBackend(),name);
}
std::uint32_t GameConsoleBuiltins::QueryHelp(void* p,console::Processor& processor,char* const* args,std::int32_t count){
    auto& s=*static_cast<GameConsoleBuiltins*>(p);if(&processor.record==&s.record_)return s.Help(args,count);
    if(processor.record.virtualTable==applicationProcessorTable)return 0; //main+0c=0049627c XOR EAX,EAX;RET08
    using Query=std::uint32_t(__thiscall*)(NativeGameConsoleProcessor*,char* const*,std::int32_t);
    auto endpoint=reinterpret_cast<Query>(GameNativeConsoleProcessorMethodsOf(processor.record).abstract08[1]);
    return endpoint(&processor.record,args,count);
}
std::uint32_t GameConsoleBuiltins::Help(char* const* args,std::int32_t count){
    if(count<1)return 0;for(unsigned i=0;i<6;++i)if(Equal(args[0],helpNames[i])){Text(helpText[i]);return 1;}return 0;
}
void GameConsoleBuiltins::List(const char* prefix){
    Strings output(foundation_.DefaultBackend());
    try {
        for(std::int32_t i=0;i<bindings_.registry.Count();++i){auto* p=bindings_.registry.At(i);
            if(&p->record==&record_)CollectCommands(output.value);else CollectNative(foundation_,*p,output.value);}
    } catch (const std::bad_alloc&) {
        Text("\ncmdlist: unable to allocate command names\n");
        return;
    }
    Text("\ncmdlist:");
    auto* strings=reinterpret_cast<console::ConsoleStoredString*>(output.value.strings.data);
    if(output.value.strings.count>1)std::sort(strings,strings+output.value.strings.count,
        [](const auto& a,const auto& b){return std::strcmp(TextOf(a),TextOf(b))<0;}); //0067c104
    const auto length=prefix?std::strlen(prefix):0;std::int32_t matches=0;
    for(std::int32_t i=0;i<output.value.strings.count;++i){auto* text=TextOf(strings[i]);
        if(!length||!::_strnicmp(prefix,text,length)){console::PrintConsole(controls_.display,formatter_,"\n  %s",text);++matches;}}
    console::PrintConsole(controls_.display,formatter_,"\ntotal %d command(s)\n",matches);
}
std::uint32_t GameConsoleBuiltins::Dispatch(char* const* args,std::int32_t count){
    if(count<1)return 0;
    if(Equal(args[0],"con")){
        if(count<2)return 1;float value=0;
        if(Equal(args[1],"full")||Equal(args[1],"f"))value=1.f;
        else if(Equal(args[1],"half")||Equal(args[1],"h"))value=.5f;
        else if(Equal(args[1],"min")||Equal(args[1],"m"))value=.1f;
        else if(!Percent(args[1],value))return 1;
        Height(value);return 1;
    }
    if(Equal(args[0],"help")){
        std::string command=count<2?"help":"";
        for(std::int32_t i=1;i<count;++i){if(i>1)command+=' ';command+=args[i];}
        console::QueryConsoleHelp(help_,command.c_str());return 1;
    }
    if(Equal(args[0],"savecon")){if(count<2)Text("\nno filename specified");else Save(args[1]);return 1;}
    if(Equal(args[0],"cls")){Clear();return 1;}
    if(Equal(args[0],"conspeed")){
        if(count<2)console::PrintConsole(controls_.display,formatter_,"\nconspeed = %.4f pixels/sec",double(controls_.slideSpeed));
        else controls_.slideSpeed=static_cast<float>(console::ParseReal(args[1]));return 1;
    }
    if(Equal(args[0],"cmdlist")){List(count<2?nullptr:args[1]);return 1;}
    return 0;
}
}
