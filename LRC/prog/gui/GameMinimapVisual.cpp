#include "GameMinimapVisual.h"
#include "integration/GameGuiDrawPrimitives.h"
#include "integration/GameHudState.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GamePhysicalVector.h"
#include "game/PlayerTab.h"
#include "game/LadaGameMode.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "include/native_dx9_texture_dispatch.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
double MinimapScale::radius(float speed) const {
    // The configuration gives the full span. Preserve the float stores at
    // both ends of the speed ramp, including reversed speed ranges.
    const float fraction = maximumSpeed == minimumSpeed ? float(speed > minimumSpeed)
        : float((double(speed) - minimumSpeed) / (double(maximumSpeed) - minimumSpeed));
    const float offset = (std::min)(0.0f, (std::max)(0.0f, fraction) - 1.0f);
    return ((1.0 + offset) * (double(maximumScale) - minimumScale) + minimumScale) * 0.5;
}
void MinimapPicture::replace(gui::GuiPictureResources& pictures, const char* name) {
    if (!name) return;
    const auto next = pictures.acquire(name);
    pictures.release(resource.id);
    resource = next;
    size = {};
}
gui::GuiPicturePoint MinimapPicture::dimensions(gui::GuiPictureResources& pictures) {
    if (!size.x && !size.y && resource.id != -1) {
        gui::GuiPicturePoint pixels{}, extent{};
        if (pictures.dimensions(resource.id, pixels, extent))
            size = {pixels.x * extent.x, pixels.y * extent.y};
    }
    return size;
}

namespace {
using Point = gui::GuiTextPoint;
using vehicle_math::Vector;
constexpr std::uint32_t white = 0xffffffffu;
GameMinimapServices* activeMinimap = nullptr;

void texture(GameMinimapServices& services, int id) {
    auto& draw = GameGuiDrawPrimitivesServices::Required().state.draw;
    gui::SelectGuiRendererTexture(draw, services.textures, id);
}
void color(std::uint32_t value) {
    gui::SetGuiDrawColor(GameGuiDrawPrimitivesServices::Required().state.draw, value);
}
void submit(gui::GuiTextVertex* vertices, int count, int* indices, int triangles) {
    auto& renderer = GameGuiDrawPrimitivesServices::Required();
    gui::TransformAndSubmitGuiVertices(renderer.state, renderer.drawing,
        vertices, count, indices, triangles);
}
void clampTexture(const gui::GuiTextureSelectionBindings& bindings, int id) {
    if (id == -1) return;
    auto* texture = bindings.acquire(bindings.context, id, __FILE__, __LINE__, 0);
    if (!texture) return;
    struct Release {
        const gui::GuiTextureSelectionBindings& bindings;
        int id;
        ~Release() { bindings.release(bindings.context, id, __FILE__, __LINE__, 0); }
    } release{bindings, id};
    auto* methods = static_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods);
    methods->SetAddress(texture, 3); // clamp at the edge of the city image
}

Point textureDirection(float angle, math::MathBackend backend) {
    std::uint32_t input;
    std::memcpy(&input, &angle, sizeof(input));
    const bool simd = backend == math::MathBackend::Simd;
    const auto x = simd ? math::CosFloatSimd(input) : math::CosFloatBaseline(input);
    const auto y = simd ? math::SinFloatSimd(input) : math::SinFloatBaseline(input);
    Point result;
    std::memcpy(&result.x, &x, sizeof(x));
    std::memcpy(&result.y, &y, sizeof(y));
    return result;
}

double length(double x, double y) { return std::sqrt(x*x + y*y); }
double heading(double x, double z) {
    const double size = length(x, z);
    return size > 0 ? std::atan2(x / size, z / size) : 0.0;
}
Point uv(const MinimapPicture& icon, int i) {
    const auto& p = icon.resource.uv[i];
    return {p.x, p.y};
}

// Clockwise quad in texture order, with the screen Y axis pointing down.
void drawIcon(const MinimapPicture& icon, double x, double y,
              double cosine, double sine, double scale = 1) {
    const double w = icon.size.x * 0.5 * scale;
    const double h = icon.size.y * 0.5 * scale;
    const auto corner = [&](double cx, double dx, double dy) {
        return Point{float((cx + dx*cosine) + dy*sine),
                     float((y - dx*sine) + dy*cosine)};
    };
    const Point a = corner(x, -w, -h);
    const Point b = corner(float(x), -w, h);
    const Point c = corner(float(x), w, h);
    const Point d = corner(float(x), w, -h);
    const Point u0 = uv(icon, 0), u1 = uv(icon, 1), u2 = uv(icon, 2), u3 = uv(icon, 3);
    DrawGameGuiQuad(&a, &b, &c, &d, &u0, &u1, &u2, &u3);
}

struct MinimapFrame {
    GameMinimapServices& services;
    MinimapView& view;
    NativeScoreVehicle* car;
    Vector vehiclePosition;
    double radius = 0;
    float angle = 0, cosine = 1, sine = 0;
    Point center{}, half{}, uvCenter{}, uvExtent{};

    void measure(const gui::WidgetGeometryRectangle& rect);
    Point project(Vector point) const;
    Point screen(Point p) const;
    Point previewPoint(Vector point, bool roundDistance) const;
    void background();
    void roadSegment(Vector first, Vector second, std::uint32_t tint, int width) const;
    void roads(NativeCarPlayerPathRegistry&) const;
    void checkpoints(NativeCarPlayerPathRegistry&) const;
    void vehicle(const NativeScoreTransform&, std::uint32_t tint) const;
    void players() const;
    void draw(const gui::WidgetGeometryRectangle& rect);
};

void MinimapFrame::measure(const gui::WidgetGeometryRectangle& rect) {
    const auto& state = services.state;
    NativeScoreTransform pose;
    car->methods->writeTransform(car, &pose);
    vehiclePosition = vehicle_math::axis(pose, 3);
    const auto forward = vehicle_math::axis(pose, 2);
    const double rotation = heading(forward.x, forward.z) - 3.141592741012573242f;
    angle = float(rotation);
    cosine = float(std::cos(rotation));
    sine = float(std::sin(rotation));
    center = {float(rect.width * .5 + rect.x), float(rect.height * .5 + rect.y)};
    half = {rect.width * .5f, rect.height * .5f};
    const auto u = float((vehiclePosition.x - state.mapOriginX) / state.mapWidth);
    const auto v = float((state.mapOriginZ - vehiclePosition.z) / state.mapHeight);
    uvCenter = {u, 1.f + v};
    radius = view.scale.radius(car->methods->speed(car));
    uvExtent = {float((radius + radius) / state.mapWidth), float((radius + radius) / state.mapHeight)};
}

Point MinimapFrame::project(Vector point) const {
    if (radius == 0) return {};
    const double dx = vehiclePosition.x - point.x;
    const double dz = point.z - vehiclePosition.z;
    const float x = float(dx * cosine + dz * sine);
    const float y = float(-dx * sine + dz * cosine);
    return {float(x / radius), float(y / radius)};
}
Point MinimapFrame::screen(Point p) const {
    return {float(double(p.x) * half.x + center.x), float(double(p.y) * half.y + center.y)};
}
Point MinimapFrame::previewPoint(Vector point, bool roundDistance) const {
    const double phase = std::atan2(point.z, point.x) + view.angle;
    const double distance = roundDistance ? length(float(point.x), float(point.z)) : length(point.x, point.z);
    return {float(std::cos(phase) * distance * view.scaleX + view.offsetX),
            float(std::sin(phase) * distance * view.scaleY + view.offsetY)};
}

constexpr int sectors = 31;
constexpr auto fanIndices() {
    std::array<int, 3 * sectors> indices{};
    for (int i = 0; i < sectors; ++i) {
        indices[3*i+1] = i+1;
        indices[3*i+2] = (i+1) % sectors + 1;
    }
    return indices;
}
void MinimapFrame::background() {
    std::array<gui::GuiTextVertex, sectors + 1> vertices;
    vertices[0] = {center.x, center.y, white, uvCenter.x, uvCenter.y};
    auto& cpu = services.mathCpu;
    if (math::SelectMathBackend(cpu) == math::MathBackend::Initialize) math::InitializeMathCpu(cpu);
    const auto backend = math::SelectMathBackend(cpu);
    float phase = -1.5707963705062866f;
    for (int i = 1; i <= sectors; ++i) {
        const auto direction = textureDirection(phase + angle, backend);
        vertices[i] = {float(std::cos(double(phase)) * half.x + center.x),
            float(std::sin(double(phase)) * half.y + center.y), white,
            float(-direction.x * .5 * uvExtent.x + uvCenter.x),
            float(-direction.y * .5 * uvExtent.y + uvCenter.y)};
        phase += 0.20268340408802032f;
    }
    auto indices = fanIndices();
    texture(services, view.icons[MinimapView::Map].resource.texture);
    color(white);
    submit(vertices.data(), int(vertices.size()), indices.data(), sectors);
}

// Intersect the line with the circular radar. A line through the disk can
// have both endpoints outside, so test their sides of the closest point.
bool clipRoad(Point& a, Point& b, Point center, float radius) {
    const double dx = double(a.x) - b.x, dy = double(a.y) - b.y;
    const double distance2 = dx*dx + dy*dy;
    if (!(distance2 > 2.0)) return false;
    const double distance = std::sqrt(distance2);
    const double ux = dx / distance, uy = dy / distance;
    const double ax = double(a.x) - center.x, ay = double(a.y) - center.y;
    const double along = ux * ax + uy * ay;
    const double px = (a.x - ux * along) - center.x;
    const double py = (a.y - uy * along) - center.y;
    const double line2 = px*px + py*py;
    if (!(line2 < double(radius) * radius)) return false;

    const double closestX = center.x + px, closestY = center.y + py;
    const auto side = [&](Point p) {
        return (p.x - closestX) * ux + (p.y - closestY) * uy > 0 ? 1 : -1;
    };
    const double bx = double(b.x) - center.x, by = double(b.y) - center.y;
    const float r2 = radius * radius;
    const float a2 = float(double(float(ax)) * float(ax) + double(float(ay)) * float(ay));
    const double b2 = bx*bx + by*by;
    const int first = side(a), second = side(b);
    if (a2 >= r2 && b2 >= r2 && first == second) return false;
    if (a2 > r2 || float(b2) > r2) {
        const double halfChord = std::sqrt(double(r2) - float(line2));
        const auto boundary = [&](int sign, double y) {
            return Point{float(closestX + sign * (ux * halfChord)),
                         float(y + sign * (uy * halfChord))};
        };
        if (a2 > r2) a = boundary(first, closestY);
        // Clipping the first endpoint stores the perpendicular Y component
        // before it is reused for the second endpoint.
        if (float(b2) > r2) b = boundary(second, a2 > r2 ? double(float(py)) + center.y : closestY);
    }
    return true;
}

void MinimapFrame::roadSegment(Vector first, Vector second, std::uint32_t tint, int width) const {
    Point a, b;
    if (view.preview) {
        a = previewPoint(first, false);
        b = previewPoint(second, false);
    } else {
        a = screen(project(first));
        b = screen(project(second));
        if (!clipRoad(a, b, center, half.x)) return;
    }
    color(tint);
    DrawGameGuiThickLine(a.x, a.y, b.x, b.y, float(width));
}

struct RoadGate {
    NativeScoreVector position, tangent, first, second;
};
RoadGate gateAt(NativeScorePath& path, int segment, float distance) {
    NativeScoreVector position, direction;
    NativeCarPathWidth width;
    WriteGameCarPathPosition(&path, nullptr, &position, segment, distance);
    WriteGameCarPathTangent(&path, nullptr, &direction, segment, distance);
    WriteGameCarPathWidth(&path, nullptr, &width, segment, distance);
    const auto tangent = Vector(direction).unit().store();
    const Vector lateral = Vector(tangent).cross({0, 1, 0}).unit().store();
    const auto edge = [&](float offset) {
        return (Vector(position) + lateral * offset * 2).store();
    };
    return {position, tangent, edge(width.first), edge(width.second)};
}

void MinimapFrame::roads(NativeCarPlayerPathRegistry& registry) const {
    if (registry.checkpoints.count) return;
    texture(services, -1);
    for (int i = 0; i < registry.paths.count; ++i) {
        const auto* path = registry.paths.entries[i];
        if (!path) continue;
        const auto first = path->positionAt(0);
        const auto last = path->positionAt(path->length());
        roadSegment(first, last, 0xf00a10a0u, 2);
    }
    auto* path = car && car->gameOwner ? car->gameOwner->path : nullptr;
    if (!path || path->segments.count <= 0) return;
    const auto start = gateAt(*path, 0, 0);
    const auto finish = gateAt(*path, path->segments.count - 1, path->length);
    constexpr std::uint32_t startColor = 0xff142878u, finishColor = 0xffc80000u;
    if ((Vector(start.position) - finish.position).squared() < 100.0 &&
        Vector(start.tangent).dot(finish.tangent) > 0.0) {
        // Closed course with coincident start and finish.
        roadSegment(((Vector(start.first) + finish.first) * .5).store(),
                    ((Vector(start.second) + finish.second) * .5).store(), startColor, 4);
    } else {
        roadSegment(start.first, start.second, startColor, 4);
        roadSegment(finish.first, finish.second, finishColor, 4);
    }
}

void MinimapFrame::checkpoints(NativeCarPlayerPathRegistry& registry) const {
    auto& pin = view.icons[MinimapView::Checkpoint];
    if (pin.resource.texture == -1) return;
    const auto* owner = car ? GameCarPlayerStorage(car->gameOwner) : nullptr;
    const auto& gates = registry.checkpoints;
    if (!view.preview && (!owner || gates.count != owner->visitedCheckpoints.count)) return;
    for (int i = gates.count - 1; i >= 0; --i) {
        const auto& gate = gates.entries[i];
        if (view.preview) {
            const Vector midpoint = (Vector(gate.firstCopy) + gate.secondCopy) * .5;
            const Point p = previewPoint(midpoint, true);
            pin.dimensions(services.pictures);
            texture(services, pin.resource.texture);
            color(white);
            drawIcon(pin, p.x, p.y, 1, 0);
            continue;
        }
        if (registry.orderedCheckpoints ? i != owner->rankingCounter
              : (!owner->visitedCheckpoints.entries || owner->visitedCheckpoints.entries[i])) continue;
        NativeScoreVector point;
        WriteGameCarCheckpointCenter(&registry, nullptr, &point, i);
        const Point p = project(point);
        const double distance = length(p.x, p.y);
        if (!(distance > 1)) {
            const Point pixel = screen(p);
            pin.dimensions(services.pictures);
            texture(services, pin.resource.texture);
            color(white);
            drawIcon(pin, pixel.x, pixel.y, 1, 0);
            continue;
        }

        // A distant checkpoint gets an arrow on the perimeter. The arrow
        // shrinks linearly between 100 and 1000 world units.
        auto& arrow = view.icons[MinimapView::Arrow];
        if (arrow.resource.texture == -1) continue;
        const double range = (Vector(car->position) - point).length();
        const float scale = range > 1000 ? .5f : range > 100 ?
            float(.5 + (1000.0 - range) / 900.0 * .5) : 1.f;
        const double x = p.x / distance * (double(half.x) * view.factorRadius);
        const double y = p.y / distance * (double(half.y) * view.factorRadius);
        const double size = length(x, y);
        if (!(size > 0)) continue;
        texture(services, arrow.resource.texture);
        color(white);
        arrow.dimensions(services.pictures);
        drawIcon(arrow, center.x + x, center.y + y, -y / size, -x / size, scale);
    }
}

void MinimapFrame::vehicle(const NativeScoreTransform& pose, std::uint32_t tint) const {
    auto& icon = view.icons[MinimapView::Opponent];
    if (icon.resource.texture == -1) return;
    const auto p = project(vehicle_math::axis(pose, 3));
    if (length(p.x, p.y) > 1) return;
    const auto forward = vehicle_math::axis(pose, 2);
    const float rotation = float(heading(forward.x, -forward.z) + angle);
    const float x = float(double(p.x) * half.x);
    const float y = float(double(p.y) * half.y);
    const Point pixel{x + center.x, y + center.y};
    icon.dimensions(services.pictures);
    texture(services, icon.resource.texture);
    color(tint);
    drawIcon(icon, pixel.x, pixel.y, std::cos(double(rotation)), std::sin(double(rotation)));
}

void MinimapFrame::players() const {
    if (view.icons[MinimapView::Opponent].resource.texture != -1) {
        const auto count = lrc_score_players::getActivePlayerCount();
        for (int i = 0; i < count; ++i) {
            const auto* player = lrc_score_players::getActivePlayer(i);
            auto* other = player ? PhysicalPlayerVehicle(player) : nullptr;
            if (!other || other == car) continue;
            NativeScoreTransform pose;
            other->methods->writeTransform(other, &pose);
            vehicle(pose, white);
        }
        services.traffic.WriteVehicleTransforms(view.traffic);
        for (const auto& marker : view.traffic) vehicle(marker.transform, marker.color);
    }
    auto& icon = view.icons[MinimapView::Player];
    if (icon.resource.texture == -1) return;
    texture(services, icon.resource.texture);
    color(white);
    const auto size = icon.dimensions(services.pictures);
    const Point a = uv(icon, 0), b = uv(icon, 2);
    DrawGameGuiTexturedRectangle(&a, &b, float(center.x - size.x * .5),
        float(center.y - size.y * .5), float(center.x + size.x * .5), float(center.y + size.y * .5));
}

void MinimapFrame::draw(const gui::WidgetGeometryRectangle& rect) {
    if (!view.preview) {
        if (!car || !services.state.mapWidth || !services.state.mapHeight) return;
        measure(rect);
        background();
    }
    if (view.preview || !GameModeServices::Required().state.quickRace) {
        if (auto* registry = CurrentGameCarPlayerPaths()) {
            roads(*registry);
            checkpoints(*registry);
        }
    }
    if (!view.preview) players();
}

GameMinimapVisual* self(lua_State* state) {
    auto* value = dynamic_cast<GameMinimapVisual*>(gui::readGuiVisualLua(state, 1));
    if (!value) { luaL_typerror(state, 1, "MinimapVisual"); throw std::logic_error("Lua type error returned"); }
    lua_remove(state, 1);
    return value;
}
int setScale(lua_State* state) { return self(state)->SetScaleParameters(state); }
int setTextures(lua_State* state) { return self(state)->SetTextureParameters(state); }
int setFactor(lua_State* state) { return self(state)->SetFactorRadius(state); }
int setPreview(lua_State* state) { return self(state)->SetPreviewModeParameters(state); }
int construct(lua_State* state) {
    lua_remove(state, 1);
    auto visual = std::make_unique<GameMinimapVisual>(GameMinimapServices::Required());
    gui::pushOwnedGuiVisualLua(state, visual.get());
    visual.release();
    return 1;
}
} // namespace

void LoadGameMinimapSettings(foundation::IniReader& ini) {
    auto& state = GameMinimapServices::Required().state;
    ini.SelectSection("minimap");
    state.mapName = ini.GetString("filename", state.mapName.c_str());
    const auto minimum = ini.GetPoint2("min", {state.mapOriginX, state.mapOriginZ});
    // On reload a missing maximum uses the old width and height as coordinates.
    const auto maximum = ini.GetPoint2("max", {state.mapWidth, state.mapHeight});
    state.mapOriginX = minimum.x;
    state.mapOriginZ = minimum.y;
    state.mapWidth = maximum.x - minimum.x;
    state.mapHeight = maximum.y - minimum.y;
    state.defaults.minimumScale = ini.GetReal("minScale", 250.f);
    state.defaults.maximumScale = ini.GetReal("maxScale", 400.f);
}

GameMinimapServices::GameMinimapServices(gui::GuiVisualLuaContext& visuals,
    gui::GuiPictureResources& pictures, const gui::GuiTextureSelectionBindings& textures,
    GameMinimapTraffic& traffic, std::uint32_t& mathCpu)
    : visuals(visuals), pictures(pictures), textures(textures), traffic(traffic), mathCpu(mathCpu) {
    if (!textures.acquire || !textures.release) throw std::invalid_argument("Minimap requires texture bindings");
}
GameMinimapServices::~GameMinimapServices() { Deactivate(); }
void GameMinimapServices::Activate() {
    if (activeMinimap && activeMinimap != this) throw std::logic_error("Minimap already composed");
    activeMinimap = this;
}
void GameMinimapServices::Deactivate() noexcept { if (activeMinimap == this) activeMinimap = nullptr; }
GameMinimapServices& GameMinimapServices::Required() {
    if (!activeMinimap) throw std::logic_error("Minimap services are not composed");
    return *activeMinimap;
}

GameMinimapVisual::GameMinimapVisual(GameMinimapServices& services)
    : GuiVisual(services.visuals), services_(services) {
    layout_.properties.virtualTable = 0x9d7b38;
    Configure();
    services.state.current = &view_.scale;
}
GameMinimapVisual::~GameMinimapVisual() noexcept(false) {
    if (services_.state.current == &view_.scale) services_.state.current = nullptr;
    for (auto& icon : view_.icons) services_.pictures.release(icon.resource.id);
}
const char* GameMinimapVisual::ClassName() const { return "MinimapVisual"; }
void GameMinimapVisual::draw(void* context) {
    MinimapFrame frame{services_, view_, SelectedGameHudVehicle()};
    frame.draw(layout_.properties.geometry.rectangle);
    gui::GuiVisual::draw(context);
}

void GameMinimapVisual::Configure() {
    auto& pictures = services_.pictures;
    const auto map = pictures.acquire(services_.state.mapName.c_str());
    try {
        clampTexture(services_.textures, map.texture);
    } catch (...) {
        pictures.release(map.id);
        throw;
    }
    auto& current = view_.icons[MinimapView::Map];
    pictures.release(current.resource.id);
    current = {map, {}};
    view_.scale = services_.state.defaults;
    view_.preview = false;
}
std::int32_t GameMinimapVisual::SetScaleParameters(lua_State* state) {
    auto& scale = view_.scale;
    const double minimum = lua_tonumber(state, -4), maximum = lua_tonumber(state, -3);
    if (minimum > 0) scale.minimumScale = float(minimum);
    if (maximum > 0) scale.maximumScale = float(maximum);
    scale.minimumSpeed = float(lua_tonumber(state, -2));
    scale.maximumSpeed = float(lua_tonumber(state, -1));
    return 0;
}
std::int32_t GameMinimapVisual::SetTextureParameters(lua_State* state) {
    for (int i = MinimapView::Player; i < MinimapView::Count; ++i)
        view_.icons[i].replace(services_.pictures, lua_tostring(state, i - MinimapView::Count));
    return 0;
}
std::int32_t GameMinimapVisual::SetFactorRadius(lua_State* state) {
    view_.factorRadius = float(lua_tonumber(state, -1));
    return 0;
}
std::int32_t GameMinimapVisual::SetPreviewModeParameters(lua_State* state) {
    view_.preview = true;
    view_.scaleX = float(lua_tonumber(state, 1));
    view_.scaleY = float(lua_tonumber(state, 2));
    view_.offsetX = float(lua_tonumber(state, 3));
    view_.offsetY = float(lua_tonumber(state, 4));
    view_.angle = float(lua_tonumber(state, 5));
    return 0;
}

float GameMinimapPositionScale(NativeScoreVector* output) {
    const auto& state = GameMinimapServices::Required().state;
    auto* car = SelectedGameHudVehicle();
    if (output) *output = car && state.current ? car->position : NativeScoreVector{};
    if (!car || !state.current || (!state.mapWidth && !state.mapHeight)) return 0;
    return float(state.current->radius(car->methods->speed(car)));
}
void RegisterMinimapVisualLua(lua_State* state) { //00520fc4
    RegisterMinimapVisualLua(state, GameMinimapServices::Required().visuals);
}
void RegisterMinimapVisualLua(lua_State* state, gui::GuiVisualLuaContext& visuals) {
    // Registering the actual class needs the GUI context. A city/traffic owner
    // is required by its constructor when a script creates a minimap.
    gui::bindGuiVisualLuaContext(state, visuals);
    gui::registerGuiVisualLuaClass(state, "MinimapVisual", "GuiVisual", &construct);
    lua_getglobal(state, "MinimapVisual");
    lua_pushliteral(state, "setScaleParams"); lua_pushcfunction(state, &setScale); lua_settable(state, -3);
    lua_pushliteral(state, "setTextureParams"); lua_pushcfunction(state, &setTextures); lua_settable(state, -3);
    lua_pushliteral(state, "setFactorRadius"); lua_pushcfunction(state, &setFactor); lua_settable(state, -3);
    lua_pushliteral(state, "setPreviewModeParams"); lua_pushcfunction(state, &setPreview); lua_settable(state, -3);
    lua_pop(state, 1);
}
}
