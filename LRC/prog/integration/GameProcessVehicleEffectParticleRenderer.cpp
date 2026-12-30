#include "GameProcessVehicleEffectParticleRenderer.h"
#include "GameProcessVehicleEffectParticles.h"
#include "GameProcessVehicleEffectRuntime.h"
#include "GameProcessVehicleEffectClasses.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "GameVehicleEffectGeometry.h"
#include "GameProcessVehicleEffectParticleMaterial.h"
#include "game/ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <string>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
using Renderer=NativeVehicleEffectParticleRenderer;
using Block=NativeVehicleEffectPropertyBlockData;
GameProcessVehicleEffectParticleRenderer* activeRenderer=nullptr;
constexpr NativeVehicleEffectClassId ownClass{0x259a28a2,0x3a53190e};
template<unsigned Offset,class Result=void,class... Args> Result Prop(Block& b,Args... args){
    return reinterpret_cast<Result(__thiscall*)(Block*,Args...)>(b.methods->slots[Offset/4])(&b,args...);
}
void Assign(NativeScoreString& out,const char* text){lrc_score_host::assignString(&out,text);if(!out.characters||out.count!=static_cast<std::int32_t>(std::strlen(text)+1))throw std::bad_alloc();}
void __fastcall DrawParticles(Renderer* renderer, void*, std::uint32_t flags, NativeVehicleEffectEntity* material,
                              std::uint32_t sorted, int width, int height) {
    GameProcessVehicleEffectParticleRenderer::Required().Draw(*renderer, flags, material, sorted, width, height);
}
void __fastcall Destroy(Renderer* r,void*,std::uint32_t flags){GameProcessVehicleEffectParticleRenderer::Required().Destroy(r,flags);}
Renderer* __fastcall Clone(Renderer* r,void*){return GameProcessVehicleEffectParticleRenderer::Required().Create(r);}
void __fastcall Release(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().Destroy(r,1);}
NativeVehicleEffectClassId* __fastcall ClassId(void*,void*,NativeVehicleEffectClassId* out){*out=ownClass;return out;}
std::uint32_t __fastcall IsClass(void*,void*,std::uint32_t first,std::uint32_t second){
    return (first==ownClass.first&&second==ownClass.second)||(first==0x33f10325&&second==0x08ae48d5)||(first==0&&(second==1||second==2));
}
NativeScoreString* __fastcall Name(void*,void*,NativeScoreString* out){Assign(*out,"SimpleParticleRenderer");return out;}
std::uint32_t __fastcall Zero8(void*,void*,std::uint32_t,std::uint32_t){return 0;} //0049627C
void __fastcall Nothing8(void*,void*,std::uint32_t,void*){} //0070310C
void __fastcall EnsureEditor(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().EnsureEditor(*r);}
std::int32_t __fastcall Write(Renderer* r,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleRenderer::Required().Write(*r,*reinterpret_cast<foundation::FileHandle*>(f));}
std::int32_t __fastcall Read(Renderer* r,void*,NativeScoreFile* f){return GameProcessVehicleEffectParticleRenderer::Required().Read(*r,*reinterpret_cast<foundation::FileHandle*>(f));}
void __fastcall BindData(Renderer* r,void*,void* data,std::int32_t count,std::int32_t stride,std::uint32_t mask){
    GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);
    r->data=data;r->count=count;r->stride=stride;r->mask=mask; //0073A4B8, data is borrowed
}
void __fastcall SetLife(Renderer* r,void*,float first,float last){GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);r->lifeEnd=last;r->lifeStart=first;} //0073A4DC
void __fastcall ResetLife(Renderer* r,void*){GameProcessVehicleEffectParticleRenderer::Required().Validate(*r);r->lifeEnd=r->defaultLifeEnd;r->lifeStart=r->defaultLifeStart;} //0073A4F0
void __fastcall Changed(void* secondary,void*,Block* b){
    auto* r=reinterpret_cast<Renderer*>(static_cast<unsigned char*>(secondary)-4);
    if(r->parameters==b)Prop<0x1c,std::int32_t>(*b,0u,&r->defaultSize); //0073A008 intentionally reads only defsize
}
const NativeVehicleEffectParticleObserverMethods observerMethods{
    reinterpret_cast<decltype(observerMethods.changed)>(&Changed),reinterpret_cast<decltype(observerMethods.command)>(&Nothing8)};
const NativeVehicleEffectParticleRendererMethods rendererMethods{{
    (std::uintptr_t)&Destroy,(std::uintptr_t)&Clone,(std::uintptr_t)&Release,
    (std::uintptr_t)&ClassId,(std::uintptr_t)&IsClass,(std::uintptr_t)&Name,
    (std::uintptr_t)&Write,(std::uintptr_t)&Read,(std::uintptr_t)&Zero8,(std::uintptr_t)&EnsureEditor,
    },
    reinterpret_cast<decltype(rendererMethods.bind)>(&BindData),
    reinterpret_cast<decltype(rendererMethods.draw)>(&DrawParticles),
    reinterpret_cast<decltype(rendererMethods.setLife)>(&SetLife),
    reinterpret_cast<decltype(rendererMethods.resetLife)>(&ResetLife)
};
void __fastcall PrototypeDestroy(NativeVehicleEffectPrototype* p,void*,std::uint32_t flags){
    p->methods=reinterpret_cast<const NativeVehicleEffectPrototypeMethods*>(0x009ddfc8);if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
NativeVehicleEffectEntity* __fastcall PrototypeCreate(NativeVehicleEffectPrototype*,void*){return reinterpret_cast<NativeVehicleEffectEntity*>(GameProcessVehicleEffectParticleRenderer::Required().Create());}
const NativeVehicleEffectPrototypeMethods prototypeMethods{
    (std::uintptr_t)&PrototypeDestroy,reinterpret_cast<decltype(prototypeMethods.name)>(&Name),(std::uintptr_t)&ClassId,
    reinterpret_cast<decltype(prototypeMethods.isClass)>(&IsClass),reinterpret_cast<decltype(prototypeMethods.create)>(&PrototypeCreate)};
} // namespace

namespace particle_renderer {
using Group = NativeVehicleEffectParticleBufferGroup;
using Material = NativeVehicleEffectParticleMaterial;

struct Device {
    Driver* driver;
    Word pipeline;
    bool rangeFog;
    bool swapRedBlue;

    const dx9::DriverMethods& api() const { return dx9::Methods(*driver); }

    [[noreturn]] void error(const char* operation) const {
        const auto* detail = api().GetDriverDiagnostic(driver);
        throw std::runtime_error(std::string(operation) + (detail ? std::string(": ") + detail : ""));
    }
};

struct Batches {
    ScoreNativeTable<Visible> visible{};
    ScoreNativeTable<int> order{};
    ScoreNativeTable<Group> groups{};
    dx9::IndexBufferRecord* indices = nullptr;
    dx9::VertexBufferRecord* boundVertices = nullptr;
    Material* currentMaterial = nullptr;
    Word vertexFlags = 0;
    int indexCapacity = 0, batchCount = 0;
    bool savedRangeFog = false, rangeFog = false;

    void initialize(NativeScoreAllocator* scratch, NativeScoreAllocator* permanent) {
        visible.initialize(scratch);
        order.initialize(scratch);
        groups.initialize(permanent);
    }

    void release(bool driverAvailable) {
        if (driverAvailable) {
            if (indices) dx9::ReleaseBufferResource(indices);
            for (int i = 0; i < groups.count; ++i) {
                auto& group = groups.entries[i];
                if (group.vertices) dx9::ReleaseBufferResource(group.vertices);
            }
        }
        groups.release();
        order.release();
        visible.release();
        indices = nullptr;
        boundVertices = nullptr;
        currentMaterial = nullptr;
        indexCapacity = batchCount = 0;
        vertexFlags = 0;
    }

    void begin(Device device) {
        if (!indices) return;
        device.api().SetIndices(device.driver, indices, 0);
        currentMaterial = nullptr;
        vertexFlags = 0;
        boundVertices = nullptr;
        savedRangeFog = rangeFog = device.rangeFog;
        device.api().EnableLighting(device.driver, 0);
    }

    void setMaterial(Material* next) {
        if (currentMaterial == next) return;
        if (currentMaterial) currentMaterial->methods->end(currentMaterial);
        currentMaterial = nullptr;
        if (next) next->methods->begin(next);
        currentMaterial = next;
    }

    void setFormat(Device device, Word flags) {
        if (flags == vertexFlags) return;
        const bool world = !(flags & 4);
        const auto& api = device.api();
        api.EnableClipping(device.driver, world);
        if (device.pipeline) api.SetFogPipeline(device.driver, world ? device.pipeline : 0);
        if (savedRangeFog) {
            rangeFog = world;
            api.EnableRangeFog(device.driver, rangeFog);
        }
        api.SetFixedVertexFormat(device.driver, flags);
        vertexFlags = flags;
        boundVertices = nullptr;
    }

    void ensureIndices(Device device, int capacity) {
        if (capacity <= indexCapacity) return;
        auto* next = device.api().CreateIndexBuffer(device.driver, 12 * capacity, 0);
        if (!next) device.error("Cannot create particle index buffer");
        const auto* methods = static_cast<const dx9::IndexBufferMethods*>(next->vtableIdentity);
        void* mapped = nullptr;
        if (!methods->Lock16(next, 0, 0, &mapped, 4) || !mapped) {
            dx9::ReleaseBufferResource(next);
            device.error("Cannot map particle indices");
        }
        auto* out = static_cast<std::uint16_t*>(mapped);
        for (int i = 0; i < capacity; ++i)
            for (int offset : {0, 1, 2, 2, 1, 3}) *out++ = std::uint16_t(i * 4 + offset);
        if (!methods->Unlock(next)) {
            dx9::ReleaseBufferResource(next);
            device.error("Cannot upload particle indices");
        }
        if (indices) dx9::ReleaseBufferResource(indices);
        indices = next;
        indexCapacity = capacity;
    }

    void reserve(Device device, Group& group, int requested) {
        // Capacities are in quads. A buffer owns four vertices per quad.
        const int capacity = ((std::min)(requested, 3072) / 64 + 1) * 64;
        ensureIndices(device, capacity);
        if (capacity > group.quadCapacity) {
            auto* next = device.api().CreateVertexBuffer(device.driver, group.vertexFlags,
                                                          capacity * 4 * group.stride, 0x60);
            if (!next) device.error("Cannot create particle vertex buffer");
            if (group.vertices) dx9::ReleaseBufferResource(group.vertices);
            group.vertices = next;
            group.quadCapacity = capacity;
        }
        device.api().SetIndices(device.driver, indices, 0);
        boundVertices = nullptr;
    }

    void submit(Device device, Group& group) {
        if (!group.locked) return;
        const auto* methods = static_cast<const dx9::VertexBufferMethods*>(group.vertices->vtableIdentity);
        methods->Unlock(group.vertices);
        group.locked = false;
        group.mappedVertices = nullptr;
        const int count = group.queued;
        group.queued = 0;
        setMaterial(group.material);
        setFormat(device, group.vertexFlags);
        if (boundVertices != group.vertices) {
            device.api().SetVertexSource(device.driver, 0, group.vertices, group.stride);
            boundVertices = group.vertices;
        }
        device.api().DrawIndexed(device.driver, 4, 0, count * 4, 0, count * 2);
        methods->Swap(group.vertices);
    }

    void flush(Device device) {
        if (!groups.count) return;
        const bool forward = groups.entries[groups.count - 1].sequence > groups.entries[0].sequence;
        for (int i = 0; i < groups.count; ++i) {
            auto& group = groups.entries[forward ? i : groups.count - 1 - i];
            submit(device, group);
            if (group.peak > group.quadCapacity) reserve(device, group, group.peak);
        }
        batchCount = 0;
    }

    void restore(Device device) {
        setMaterial(nullptr);
        boundVertices = nullptr;
        const auto& api = device.api();
        if (savedRangeFog != rangeFog) api.EnableRangeFog(device.driver, device.rangeFog);
        api.EnableLighting(device.driver, 1);
        api.EnableClipping(device.driver, 1);
        if ((vertexFlags & 4) && device.pipeline) api.SetFogPipeline(device.driver, device.pipeline);
        vertexFlags = 0;
    }

    void end(Device device) {
        try {
            flush(device);
        } catch (...) {
            restore(device);
            throw;
        }
        restore(device);
    }

    Group& select(Device device, Material* material, const Layout& layout, int count) {
        Group* fallback = nullptr;
        for (int i = 0; i < groups.count; ++i) {
            auto& group = groups.entries[i];
            if (group.vertexFlags != layout.format) continue;
            if (!group.locked || (group.material && material &&
                    group.material->methods->equivalent(group.material, material))) {
                group.material = material;
                return group;
            }
            if (!fallback || !group.material) fallback = &group;
        }
        if (fallback) {
            submit(device, *fallback);
            if (count > fallback->quadCapacity) reserve(device, *fallback, count);
            fallback->material = material;
            return *fallback;
        }
        Group fresh{};
        fresh.material = material;
        fresh.vertexFlags = layout.format;
        fresh.stride = layout.vertexBytes;
        const auto index = groups.append(fresh);
        try {
            reserve(device, groups.entries[index], (std::max)(count, 1536));
        } catch (...) {
            auto* vertices = groups.entries[index].vertices;
            if (vertices) dx9::ReleaseBufferResource(vertices);
            --groups.count;
            throw;
        }
        return groups.entries[index];
    }

    Byte* map(Device device, Group& group, int remaining, int& count) {
        if (group.queued == group.quadCapacity) submit(device, group);
        count = (std::min)(remaining, group.quadCapacity - group.queued);
        if (!group.locked) {
            const auto* methods = static_cast<const dx9::VertexBufferMethods*>(group.vertices->vtableIdentity);
            const auto bytes = group.material ? 0 : count * 4 * group.stride;
            if (!methods->Lock(group.vertices, 0, bytes, &group.mappedVertices, 0x14) || !group.mappedVertices)
                device.error("Cannot map particle vertices");
            group.sequence = batchCount++;
            group.locked = true;
        }
        group.peak = (std::max)(group.peak, remaining);
        Byte* out = static_cast<Byte*>(group.mappedVertices) + group.queued * 4 * group.stride;
        group.queued += count;
        return out;
    }

    void draw(Device device, const Renderer& r, Word flags, Material* material, bool sorted, int width, int height) {
        if (!r.data || r.count <= 0) return;
        if (material) {
            if (!material->methods->frames(material, &width, &height)) width = height = 1;
            sorted = material->methods->sorted(material) != 0;
        } else {
            setMaterial(nullptr);
        }
        const Layout layout(r, flags, width, height);
        const Projection projection(device.driver, layout.world());
        // Reserve once for the frame. Only visible records enter the sort.
        if (std::size_t(r.count) > (std::numeric_limits<std::size_t>::max)() / sizeof(Visible) - 8 ||
            std::size_t(r.count) > (std::numeric_limits<std::size_t>::max)() / std::size_t(r.stride))
            throw std::bad_array_new_length();
        visible.count = 0;
        visible.appendUninitialized(r.count);
        visible.count = 0;
        const auto* record = static_cast<const Byte*>(r.data);
        for (int i = 0; i < r.count; ++i, record += r.stride) {
            if (!layout.enabled(r, record)) continue;
            Visible item{record};
            if (projection.project(item, layout, r.defaultSize)) visible.append(item);
        }
        if (!visible.count) return;
        if (sorted) {
            order.count = 0;
            order.appendUninitialized(visible.count);
            for (int i = 0; i < visible.count; ++i) order.entries[i] = i;
            sortBackToFront(order.entries, visible.count, visible.entries);
        }
        auto& group = select(device, material, layout, visible.count);
        int start = 0;
        while (start < visible.count) {
            int count;
            auto* out = map(device, group, visible.count - start, count);
            for (int i = start; i < start + count; ++i) {
                const auto& item = visible.entries[sorted ? order.entries[i] : i];
                writeQuad(out, layout, projection, item, r.defaultSize, device.swapRedBlue);
                out += layout.vertexBytes * 4;
            }
            start += count;
        }
        if (!material) submit(device, group);
    }
};
} // namespace particle_renderer

struct GameProcessVehicleEffectParticleRenderer::State {
    struct Entry{Renderer* value;bool live;};
    struct ExitTicket{State* owner=nullptr;};
    GameProcessFoundation& foundation;GameProcessVehicleEffectPBlocks& blocks;
    GameProcessVehicleEffectClasses& classes;GameProcessVehicleEffectPrototypes& prototypes;
    GameProcessVideo& video;std::uint32_t& appliedFog;
    NativeVehicleEffectRuntimeInterface* interfaceValue=nullptr;
    particle_renderer::Batches batches;
    NativeVehicleEffectPrototype prototype{&prototypeMethods};
    std::vector<Entry> entries;bool active=false,exitInstalled=false,retired=false;
    ExitTicket* ticket=nullptr;
    State(GameProcessFoundation& f,GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectClasses& c,
        GameProcessVehicleEffectPrototypes& p,GameProcessVideo& v,std::uint32_t& fog):foundation(f),blocks(b),classes(c),prototypes(p),video(v),appliedFog(fog){}
    ~State(){if(ticket)ticket->owner=nullptr;}
    void Require()const{
        if(!active||!activeRenderer||&GameFoundationBridge::Required()!=&foundation.Bridge()
            ||&GameProcessVideo::Required()!=&video||&GameProcessVehicleEffectPBlocks::Required()!=&blocks
            ||&GameProcessVehicleEffectClasses::Required()!=&classes||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes)
            throw std::logic_error("Original particle renderer owners are absent or replaced");
    }
    particle_renderer::Device device() const {
        Require();
        auto* driver = video.Driver().current;
        if (!driver || !driver->methods) throw std::logic_error("Particle renderer requires an active driver");
        const auto& globals = video.VideoModule().globals;
        return {driver, appliedFog, globals.capability02000000 != 0, globals.capabilityFlags2Bit3 != 0};
    }
    void ReleaseBuffers() { batches.release(video.Driver().current != nullptr); }
    static void Exit(void* context){std::unique_ptr<ExitTicket> done(static_cast<ExitTicket*>(context));if(done->owner){auto& s=*done->owner;s.ticket=nullptr;if(!s.retired)s.ReleaseBuffers();PrototypeDestroy(&s.prototype,nullptr,0);}}
};
GameProcessVehicleEffectParticleRenderer::GameProcessVehicleEffectParticleRenderer(GameProcessFoundation& f,
    GameProcessVehicleEffectPBlocks& b,GameProcessVehicleEffectClasses& c,GameProcessVehicleEffectPrototypes& p,
    GameProcessVideo& v,std::uint32_t& fog):state_(new State(f,b,c,p,v,fog)){}
GameProcessVehicleEffectParticleRenderer::~GameProcessVehicleEffectParticleRenderer(){Shutdown();}
void GameProcessVehicleEffectParticleRenderer::Activate(){
    auto& s=*state_;if(s.retired)throw std::logic_error("Original particle renderer CRT storage was retired");
    if(activeRenderer&&activeRenderer!=this)throw std::logic_error("Canonical particle renderer already exists");if(s.active)return;
    s.active=true;activeRenderer=this;
    try{s.Require();auto* m2=s.foundation.Bridge().RequiredManager2Allocator();
        s.batches.initialize(m2, s.foundation.Bridge().RequiredScoreAllocator());
        s.prototype.methods=&prototypeMethods;
        if(!s.exitInstalled){auto exits=s.foundation.Exits();if(!exits.add)throw std::logic_error("Particle renderer CRT exit bridge is absent");
            auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=&s;exits.add(exits.context,&State::Exit,ticket.get());s.ticket=ticket.release();s.exitInstalled=true;}
        s.classes.RegisterBorrowed(&s.prototype,1); //0073E885 sole009A1A10, not direct prototype registration
    }catch(...){s.active=false;activeRenderer=nullptr;throw;}
}
void GameProcessVehicleEffectParticleRenderer::Shutdown(){auto& s=*state_;if(!s.active)return;while(!s.entries.empty())Destroy(s.entries.back().value,1);s.ReleaseBuffers();s.interfaceValue=nullptr;s.retired=true;s.active=false;if(activeRenderer==this)activeRenderer=nullptr;}
bool GameProcessVehicleEffectParticleRenderer::Active()const noexcept{return state_->active&&!state_->retired;}
GameProcessVehicleEffectParticleRenderer& GameProcessVehicleEffectParticleRenderer::Required(){if(!activeRenderer)throw std::logic_error("Original particle renderer is not composed");return *activeRenderer;}
void GameProcessVehicleEffectParticleRenderer::BindRuntimeInterface(NativeVehicleEffectRuntimeInterface* v){state_->Require();state_->interfaceValue=v;}
NativeVehicleEffectPrototype& GameProcessVehicleEffectParticleRenderer::Prototype()noexcept{return state_->prototype;}
const NativeVehicleEffectParticleRendererMethods& GameProcessVehicleEffectParticleRenderer::Methods()const noexcept{return rendererMethods;}
void GameProcessVehicleEffectParticleRenderer::Validate(const Renderer& r)const{state_->Require();for(const auto& e:state_->entries)if(e.value==&r&&e.live&&r.methods==&rendererMethods)return;throw std::logic_error("Particle renderer is not live canonical storage");}
std::uint32_t GameProcessVehicleEffectParticleRenderer::LiveRenderers()const noexcept{std::uint32_t n=0;for(const auto& e:state_->entries)n+=e.live?1u:0u;return n;}
Renderer* GameProcessVehicleEffectParticleRenderer::Create(const Renderer* source){
    auto& s=*state_;s.Require();if(source)Validate(*source);s.entries.reserve(s.entries.size()+1);
    auto* a=lrc_score_host::scoreAllocator;if(!a)throw std::logic_error("Original particle renderer current Score allocator is absent");
    auto* r=static_cast<Renderer*>(a->methods->allocate(a,0x30));if(!r)return nullptr; //0073D810/73A044 native allocation-null return
    r->methods=&rendererMethods;r->observerMethods=&observerMethods;r->parameters=nullptr;r->data=nullptr;r->count=0;
    r->defaultSize=source?source->defaultSize:1.f;r->defaultLifeStart=source?source->defaultLifeStart:0.f;
    r->defaultLifeEnd=source?source->defaultLifeEnd:std::numeric_limits<float>::max();r->lifeStart=r->defaultLifeStart;r->lifeEnd=r->defaultLifeEnd;
    //Native stride/mask remain untouched until +28 BindData.
    s.entries.push_back({r,true});
    try{ScoreLocalString name;name.assign("SimpleRenderer");r->parameters=s.blocks.Create(name.value);
        if(!r->parameters)throw std::bad_alloc();Prop<0x68>(*r->parameters,static_cast<void*>(&r->observerMethods));
        name.assign("defsize");Prop<0x0c>(*r->parameters,0u,1,&name.value,0.f);Prop<0x48>(*r->parameters,0u,r->defaultSize);
        name.assign("life_int");Prop<0x0c>(*r->parameters,1u,2,&name.value,0.f);
        const float life[]={r->defaultLifeStart,r->defaultLifeEnd};Prop<0x4c>(*r->parameters,1u,life);return r;
    }catch(...){Destroy(r,1);throw;}
}
void GameProcessVehicleEffectParticleRenderer::Destroy(Renderer* r,std::uint32_t flags){
    auto& s=*state_;s.Require();if(!r)return;for(auto i=s.entries.begin();i!=s.entries.end();++i)if(i->value==r){
        if(i->live){r->methods=&rendererMethods;r->observerMethods=&observerMethods;r->data=nullptr;
            if(r->parameters){s.blocks.Destroy(r->parameters,1);r->parameters=nullptr;}r->methods=reinterpret_cast<const NativeVehicleEffectParticleRendererMethods*>(0x009c6b9c);i->live=false;}
        if(flags&1u){s.foundation.Bridge().ReleaseAnyMemory(r);s.entries.erase(i);}return;}
    throw std::logic_error("Particle renderer destroy requires its owned reservation");
}
std::int32_t GameProcessVehicleEffectParticleRenderer::Read(Renderer& r,foundation::FileHandle& f){Validate(r);return state_->blocks.Read(*r.parameters,f);}
std::int32_t GameProcessVehicleEffectParticleRenderer::Write(const Renderer& r,foundation::FileHandle& f){Validate(r);return state_->blocks.Write(*r.parameters,f);}
void GameProcessVehicleEffectParticleRenderer::EnsureEditor(Renderer& r){Validate(r);auto* i=state_->interfaceValue;if(!i||!i->methods||!i->methods->ensureEditor)throw std::logic_error("Original particle renderer editor singleton is absent");i->methods->ensureEditor(i,r.parameters);}
void GameProcessVehicleEffectParticleRenderer::Begin() {
    state_->batches.begin(state_->device());
}

void GameProcessVehicleEffectParticleRenderer::Flush() {
    state_->batches.flush(state_->device());
}

void GameProcessVehicleEffectParticleRenderer::End() {
    state_->batches.end(state_->device());
}

void GameProcessVehicleEffectParticleRenderer::Draw(Renderer& r, std::uint32_t flags,
        NativeVehicleEffectEntity* material, std::uint32_t sorted, std::int32_t width, std::int32_t height) {
    Validate(r);
    state_->batches.draw(state_->device(), r, flags, reinterpret_cast<NativeVehicleEffectParticleMaterial*>(material),
                         std::uint8_t(sorted) != 0, width, height);
}
} // namespace lrc::game
