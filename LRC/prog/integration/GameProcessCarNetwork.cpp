#include "GameProcessCarNetwork.h"
#include "GameProcessFoundation.h"
#include "GameState.h"
#include "GameNativeConsoleProcessors.h"
#include "GameGarageTextureCapture.h"
#include "../lifted/Lifted_race.h"
#include "LrcLog.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace lrc::game {
struct GameProcessCarNetwork::State {
    struct ExitTicket { State* owner; void (*callback)(void*); void* context; };
    GameProcessFoundation& foundation;
    NativeGameCarPlayerClass& local=raceFactories.get<NativeGameCarPlayerClass, 0x104>();
    NativeGameCarPlayerClass& ai=raceFactories.get<NativeGameCarPlayerClass, 0x1fc>();
    ScoreNativeTable<NativeGameCarPlayerClass*>& classes=
        raceFactories.get<ScoreNativeTable<NativeGameCarPlayerClass*>, 0x168>();
    NativeGameCarNetwork network{};
    NativeGameCarNetworkMetadata metadata{};
    NativeGameRenderModule& aiModule=raceFactories.get<NativeGameRenderModule, 0x200>();
    NativeGameConsoleProcessor& aiConsole=raceFactories.get<NativeGameConsoleProcessor, 0x218>();
    std::vector<ExitTicket*> tickets;
    GameCarPlayerClassServices classServices;
    bool active=false,retired=false,bound=false;
    explicit State(GameProcessFoundation& process):foundation(process),
        classServices({local,ai,classes},process.Bridge(),{this,&RegisterExit}) {}
    static void RegisterExit(void* context,void (*callback)(void*),void* value) {
        auto& self=*static_cast<State*>(context);
        auto ticket=std::make_unique<ExitTicket>();
        *ticket={&self,callback,value};
        self.tickets.push_back(ticket.get());
        try {
            const auto exits=self.foundation.Exits();
            exits.add(exits.context,&Exit,ticket.get());
        }catch(...){self.tickets.pop_back();throw;}
        ticket.release();
    }
    static void Exit(void* context) {
        std::unique_ptr<ExitTicket> ticket(static_cast<ExitTicket*>(context));
        if(!ticket->owner)return;
        auto& self=*ticket->owner;
        auto found=std::find(self.tickets.begin(),self.tickets.end(),ticket.get());
        if(found!=self.tickets.end())self.tickets.erase(found);
        ticket->callback(ticket->context); //actual callback/context,not recreated
        if(self.tickets.empty())self.Retire();
    }
    static void ReleaseClasses(void* context) {
        auto& self=*static_cast<State*>(context);
        //0046ecc8 releases only raw entries through captured00931154. It does
        //not iterate prototypes or reset the native Tab header afterward.
        if(self.classes.entries)
            self.classes.allocator->methods->release(self.classes.allocator,self.classes.entries);
    }
    static void ReleaseAIConsole(void* context) {
        auto& self=*static_cast<State*>(context);
        RemoveGameRenderModule(raceRenderModules.get<NativeGameRenderModules, 0x8>(),&self.aiModule);
        RemoveAndNotifyGameNativeConsoleProcessor(&self.aiConsole);
        DestroyGameNativeConsoleProcessorBase(&self.aiConsole); //0046ecec/0067b220
    }
    void InitializeAIRecords() {
        //0046ec75..0046ecb1, after the AI class prototype. The module and
        //console are static native records, consumed by0046edbc each scene.
        aiModule.methods=reinterpret_cast<const NativeGameRenderModuleMethods*>(lrcVt_009c7714);
        const std::int32_t priority=300;
        std::memcpy(aiModule.unknown04,&priority,sizeof(priority));
        aiModule.mask=3;
        raceFactories.get<std::uint32_t, 0x210>()=3;
        raceFactories.get<std::int32_t, 0x214>()=-1;
        ConstructGameNativeConsoleProcessor(&aiConsole,nullptr,1000);
        aiConsole.virtualTable=reinterpret_cast<std::uint32_t>(lrcVt_009c7730);
        RegisterExit(this,&ReleaseAIConsole,this);
    }
    void Retire() {
        if(bound){UnbindGameCarNetworkStorage(network);bound=false;}
        classServices.Deactivate();active=false;retired=true;
    }
    void Destroy() {
        if(retired)return;
        //Run the exact registered callbacks in reverse registration order:
        //the network, local/AI class identities and registry. Registered host tickets
        //remain valid until the later process exit and skip the retired owner.
        while(!tickets.empty()) {
            auto* ticket=tickets.back();tickets.pop_back();
            ticket->owner=nullptr;
            ticket->callback(ticket->context);
        }
        Retire();
    }
    void Check() const {
        if(!active||retired)throw std::logic_error("Canonical CRT CarNetwork storage is not active");
    }
    ~State(){Destroy();}
};
GameProcessCarNetwork::GameProcessCarNetwork(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)) {}
GameProcessCarNetwork::~GameProcessCarNetwork()=default;
void GameProcessCarNetwork::Activate() {
    auto& self=*state_;
    if(self.retired)throw std::logic_error("CRT CarNetwork storage was already retired");
    if(self.active)return;
    auto* score=self.foundation.Bridge().RequiredScoreAllocator();
    self.classes.initialize(score); //actual0046ec36..0046ec4f Tab constructor
    self.classServices.Activate();
    try {
        State::RegisterExit(&self,&State::ReleaseClasses,&self); //0046ec54/59
        InitializeLocalCarPlayerClass(); //00469f4c,actual table and registered exit
        InitializeAIRacePlayerClassIdentity(); //prototype phase; append to Tab happens in SceneLoading
        self.InitializeAIRecords();
        BindGameCarNetworkStorage(self.network,self.metadata);self.bound=true;
        InitializeGameCarNetworkCRT(); //actual0046ac84/0046acec/registered0046ad80
        self.active=true;
    }catch(...){self.Destroy();throw;}
    LrcLog("[CAR_NETWORK] Native CRT0x34, metadata and local CarPlayer class storage bound; World/simulation=0\n");
}
void GameProcessCarNetwork::Shutdown(){state_->Destroy();}
bool GameProcessCarNetwork::Active() const noexcept{return state_->active&&!state_->retired;}
NativeGameCarNetwork& GameProcessCarNetwork::Network(){state_->Check();return state_->network;}
NativeGameCarNetworkMetadata& GameProcessCarNetwork::Metadata(){state_->Check();return state_->metadata;}
GameCarPlayerClassServices& GameProcessCarNetwork::Classes(){state_->Check();return state_->classServices;}
}
