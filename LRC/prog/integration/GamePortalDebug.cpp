#include "GamePortalRuntime.h"
#include "GameDebugDrawing.h"
#include "game/GameCubemap.h"
#include "game/GameTrackStorage.h"
#include <cstdarg>
#include <cstring>

namespace lrc::game {
namespace portal {
namespace {
namespace dx = dagor_native::dx9;
using Color = std::uint32_t;
using Processor = NativeGameConsoleProcessor;
using Module = NativeGameRenderModule;

Color dim(Color color) {
    Color result = color & 0xff000000;
    for (int shift = 0; shift < 24; shift += 8) {
        const auto channel = (color >> shift) & 255;
        if (channel > 100) result |= (channel - 100) << shift;
    }
    return result;
}

void prepareDebug(bool wire, bool blend) {
    auto*& driver = services().state.driver;
    const auto& m = dx::Methods(*driver);
    m.SetFixedVertexFormat(driver, 2);
    if (wire) {
        m.SetCullMode(driver, 1);
        m.SetWireframe(driver, 1);
    }
    m.SetTextureColorOperation(driver, 0, 3);
    m.SetTextureColorArgument2(driver, 0, 3);
    m.SetTextureAlphaOperation(driver, 0, 3);
    m.SetTextureAlphaArgument2(driver, 0, 3);
    m.SetTextureColorOperation(driver, 1, 1);
    if (blend) m.SetAlphaBlend(driver, 5, 6);
}

void drawGeometry(const Complex& complex, const Sector& sector, Color color) {
    auto*& driver = services().state.driver;
    dx::Methods(*driver).SetTextureFactor(driver, color);
    if (!sector.triangleCount) return;
    dx::Methods(*driver).DrawIndexedUP(driver, 4, 0, complex.points.count, sector.triangleCount,
        complex.triangles.entries + sector.firstTriangle, complex.points.entries, sizeof(Point));
}

bool bothVisible(const Portal& aperture) {
    for (auto* sector : aperture.sectors)
        if (!(sector ? sector->visible : registry().outsideVisibility)) return false;
    return true;
}

void outline(const Portal& aperture, Color color) {
    const auto& points = aperture.points;
    if (points.count <= 0) return;
    EngineDrawDebugPolyline0067f820(points.entries, points.count, color);
    const auto& a = points.entries[points.count-1];
    const auto& b = points.entries[0];
    EngineDrawDebugLine0067f8e8(a.x, a.y, a.z, b.x, b.y, b.z, color);
}

void __fastcall drawSectors(Query* query, void*, Table<Color>* colors, int excluded) {
    if (!colors->count) {
        constexpr Color palette[] = {0x96ff6464, 0x96ffaf64, 0x96ffff64, 0x96afff64,
                                     0x9664ff64, 0x9664ffaf, 0x9664ffff};
        for (auto color : palette) append(*colors, color);
    }
    prepareDebug(false, true);
    auto& complex = owner(query);
    for (int i = 0; i < complex.sectors.count; ++i) {
        if (i == excluded) continue;
        auto& sector = *complex.sectors.entries[i];
        const Color color = colors->entries[i % colors->count];
        drawGeometry(complex, sector, sector.visible ? color : dim(color));
    }
}

Sector* selectSector(Query* query, int index) {
    const auto& sectors = owner(query).sectors;
    return index >= 0 && index < sectors.count ? sectors.entries[index] : nullptr;
}

Portal* selectPortal(int index) {
    const auto& portals = registry().portals;
    return index >= 0 && index < portals.count ? portals.entries[index] : nullptr;
}

void __fastcall drawPortals(Query* query, void*, const Color* color, int excluded) {
    prepareDebug(false, false);
    auto*& driver = services().state.driver;
    dx::Methods(*driver).SetPointSize(driver, 3);
    auto* skip = selectSector(query, excluded);
    const auto& portals = registry().portals;
    for (int i = 0; i < portals.count; ++i) {
        auto* p = portals.entries[i];
        if (!p || (skip && (p->sectors[0] == skip || p->sectors[1] == skip))) continue;
        outline(*p, p->enabled ? 0xffffff00 : bothVisible(*p) ? *color : dim(*color));
    }
}

void __fastcall drawSector(Query* query, void*, int index) {
    prepareDebug(false, true);
    if (auto* sector = selectSector(query, index)) drawGeometry(owner(query), *sector, 0x64c8c8c8);
}

void __fastcall drawSectorPortals(Query* query, void*, int index) {
    prepareDebug(true, false);
    auto* sector = selectSector(query, index);
    if (!sector) return;
    const auto& portals = registry().portals;
    for (int i = 0; i < portals.count; ++i) {
        auto* p = portals.entries[i];
        if (p && (p->sectors[0] == sector || p->sectors[1] == sector)) outline(*p, 0xffffffff);
    }
    auto*& driver = services().state.driver;
    dx::Methods(*driver).SetWireframe(driver, 0);
}

void __fastcall drawPortal(Query*, void*, int index) {
    prepareDebug(true, false);
    auto* aperture = selectPortal(index);
    if (!aperture) return;
    outline(*aperture, 0xffffffff);
    auto*& driver = services().state.driver;
    dx::Methods(*driver).SetWireframe(driver, 0);
}

void __fastcall getPortal(Query*, void*, Table<Point>* points, Point* normal, int index) {
    if (auto* p = selectPortal(index)) {
        for (int i = 0; i < p->points.count; ++i) append(*points, p->points.entries[i]);
        *normal = p->normal;
    }
}
int __fastcall portalCount(Query*) { return registry().portals.count; }

void __fastcall drawDebug(Module*) {
    const auto& r = registry();
    if (!r.drawDebug) return;
    auto*& driver = services().state.driver;
    const auto& m = dx::Methods(*driver);
    m.EnableLighting(driver, 0);
    m.EnableDepth(driver, 0);
    m.EnableAlphaBlend(driver, 0);
    m.EnableAlphaTest(driver, 0);
    for (int i = 0; i < r.complexes.count; ++i) {
        const auto& complex = *r.complexes.entries[i];
        prepareDebug(true, true);
        for (int j = 0; j < complex.sectors.count; ++j) {
            const auto& sector = *complex.sectors.entries[j];
            drawGeometry(complex, sector, sector.visible ? 0xff64ff64 : 0xff006400);
        }
        m.SetWireframe(driver, 0);
    }
    for (int i = 0; i < r.portals.count; ++i) {
        if (auto* p = r.portals.entries[i])
            outline(*p, p->enabled ? 0xffffff00 : bothVisible(*p) ? 0xffff6464 : 0xff640000);
    }
    const auto& p = services().state.camera.position;
    EngineDrawDebugLine0067f8e8(p.x, p.y-1, p.z, p.x, p.y-1, p.z+10, 0xffffffff);
    m.EnableDepth(driver, 1);
    m.EnableDepth(driver, 1);
}

void print(const char* pattern, ...) {
    auto& host = services();
    va_list args;
    va_start(args, pattern);
    try {
        console::VPrintConsole(host.console, host.consoleFormatting, pattern,
                               {reinterpret_cast<const unsigned char*>(args)});
    } catch (...) {
        va_end(args);
        throw;
    }
    va_end(args);
}

const char* __fastcall name(void*) { return "portalvis"; }
void __fastcall listCommands(Processor*, void*, Table<NativeScoreString>* commands) {
    NativeScoreString text;
    track_storage::Initialize(text, true);
    try {
        lrc_score_host::assignString(&text, name(nullptr));
        track_storage::AppendCopy(*commands, text);
    } catch (...) {
        track_storage::Release(text);
        throw;
    }
    track_storage::Release(text);
}

std::uint32_t __fastcall command(Processor*, void*, char* const* args, int count) {
    if (count < 1 || (::_stricmp(args[0], "portalvis") && ::_stricmp(args[0], "pv"))) return 0;
    auto& r = registry();
    if (count == 1 || !args[1]) {
        r.drawDebug = !r.drawDebug;
        print("\ndraw_pvdebug=%s", r.drawDebug ? "on" : "off");
    } else if (!::_stricmp(args[1], "sec")) {
        const auto p = services().state.camera.position;
        print("\ntesting point (%.2f %.2f %.2f)", p.x, p.y, p.z);
        for (int i = 0; i < r.complexes.count; ++i) {
            const auto& sectors = r.complexes.entries[i]->sectors;
            for (int j = 0; j < sectors.count; ++j)
                if (contains(*sectors.entries[j], p)) print("\n  in sec %d", j);
        }
    }
    return 1;
}

// No frame setup, tick or console completion is needed for this overlay.
void __fastcall skipFrame(Module*, void*, int) {}
void __fastcall skipEvent(void*) {}
std::uint32_t __fastcall noCompletion(Processor*, void*, void*, void*) { return 0; }

const NativeGameRenderModuleLifecycleMethods renderMethods{
    reinterpret_cast<decltype(renderMethods.beforeFrame)>(&skipFrame),
    reinterpret_cast<decltype(renderMethods.beginFrame)>(&skipFrame),
    reinterpret_cast<decltype(renderMethods.beforeDraw)>(&skipEvent),
    reinterpret_cast<decltype(renderMethods.draw)>(&drawDebug),
    reinterpret_cast<decltype(renderMethods.beginTick)>(&skipEvent),
    reinterpret_cast<decltype(renderMethods.act)>(&skipEvent),
    reinterpret_cast<decltype(renderMethods.name)>(&name)};
const NativeGameConsoleProcessorMethods consoleMethods{
    reinterpret_cast<decltype(consoleMethods.destroy)>(&DeleteGameNativeConsoleProcessor),
    reinterpret_cast<decltype(consoleMethods.removed)>(&skipEvent),
    {reinterpret_cast<std::uintptr_t>(&listCommands), reinterpret_cast<std::uintptr_t>(&noCompletion)},
    reinterpret_cast<decltype(consoleMethods.command)>(&command)};

void __fastcall initializeModule(NativeGameModule*) {
    auto& r = registry();
    r.previousOutsideVisibility = r.outsideVisibility = 0;
    if (!r.renderModule) {
        auto* m = allocate<Module>(lrc_score_host::manager2Allocator);
        const int priority = 1000;
        std::memcpy(m->unknown04, &priority, sizeof priority);
        m->mask = m->flags = 3;
        m->methods = reinterpret_cast<const NativeGameRenderModuleMethods*>(&renderMethods);
        r.renderModule = m;
    }
    if (!r.consoleProcessor) {
        auto* processor = allocate<Processor>(lrc_score_host::manager2Allocator);
        ConstructGameNativeConsoleProcessor(processor, nullptr, 1000);
        processor->virtualTable = reinterpret_cast<std::uintptr_t>(&consoleMethods);
        r.consoleProcessor = processor;
    }
    RegisterGameRenderModule(services().state.renderModules, r.renderModule);
    RegisterGameNativeConsoleProcessor(r.consoleProcessor);
}

void __fastcall shutdownModule(NativeGameModule*) {
    auto& r = registry();
    RemoveAndNotifyGameNativeConsoleProcessor(r.consoleProcessor);
    RemoveGameRenderModule(services().state.renderModules, r.renderModule);
    ClearGamePortalVisibility();
}

const NativeGameModuleMethods moduleMethods{
    reinterpret_cast<decltype(moduleMethods.destroy)>(&DeleteGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.forceShutdown)>(&ForceShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.initializeMasked)>(&InitializeGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.shutdownMasked)>(&ShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.name)>(&name),
    reinterpret_cast<decltype(moduleMethods.initialize)>(&initializeModule),
    reinterpret_cast<decltype(moduleMethods.shutdown)>(&shutdownModule)};
} // namespace

const NativeGamePortalQueryMethods& debugMethods() {
    static const NativeGamePortalQueryMethods methods{
        reinterpret_cast<decltype(methods.drawSectors)>(&drawSectors),
        reinterpret_cast<decltype(methods.drawPortals)>(&drawPortals),
        reinterpret_cast<decltype(methods.drawSector)>(&drawSector),
        reinterpret_cast<decltype(methods.drawSectorPortals)>(&drawSectorPortals),
        reinterpret_cast<decltype(methods.drawPortal)>(&drawPortal),
        reinterpret_cast<decltype(methods.getPortal)>(&getPortal),
        reinterpret_cast<decltype(methods.portalCount)>(&portalCount)};
    return methods;
}
} // namespace portal

void RegisterGamePortalVisibilityModule() {
    auto*& module = portal::registry().module;
    if (!module) {
        auto* created = portal::allocate<NativeGameModule>(lrc_score_host::manager2Allocator);
        ConstructGameNativeMaskedModule(created, nullptr, 0x21, 100);
        created->virtualTable = GameNativeModuleTableWord(&portal::moduleMethods);
        module = created;
    }
    RegisterGameNativeModule(module);
}
} // namespace lrc::game
