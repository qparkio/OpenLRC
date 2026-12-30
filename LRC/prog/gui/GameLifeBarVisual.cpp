#include "GameLifeBarVisual.h"
#include "integration/GameHudState.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::game {
namespace {
GameLifeBarServices* activeLifeBar = nullptr;
constexpr float radiansPerDegree = 0.01745329238474369f;
constexpr float segmentAngle = 0.5235987901687622f; // 30 degrees

// The durability arc advances in 30-degree increments. A partial interval
// longer than one degree adds a triangle, capped by the configured end angle.
bool buildLifeBar(const gui::WidgetGeometryRectangle& rect, float durability,
    float origin, float range, gui::GuiPicturePoint center, gui::GuiPicturePoint radius,
    std::vector<gui::GuiTextVertex>& vertices, std::vector<std::int32_t>& indices) {
    if (!std::isfinite(durability) || !std::isfinite(origin) || !std::isfinite(range)) return false;
    const float fraction = (std::max)(durability * 0.01f, 0.0f);
    const float offset = (std::min)(fraction - 1.0f, 0.0f);
    const double arc = std::abs((1.0 + offset) * range);
    const double fullSegments = arc / segmentAngle;
    if (fullSegments >= double(vertices.max_size() - 3) ||
        fullSegments >= double(indices.max_size() / 3 - 1)) return false;
    int count = int(fullSegments);
    if (arc - double(count) * segmentAngle > radiansPerDegree) ++count;

    vertices.resize(count + 2);
    if (indices.size() != std::size_t(count) * 3) {
        indices.resize(count * 3);
        for (int i = 0; i < count; ++i) {
            indices[i*3] = 0;
            indices[i*3+1] = i + 1;
            indices[i*3+2] = i + 2;
        }
    }

    constexpr std::uint32_t white = 0xffffffffu;
    const double rx = rect.width * 0.5;
    const double ry = rect.height * 0.5;
    const double cx = rect.x + rx;
    const double cy = rect.y + ry;
    vertices[0] = {float(cx), float(cy), white, center.x, center.y};
    const auto point = [&](double angle, double y) {
        const double c = std::cos(angle), s = std::sin(angle);
        return gui::GuiTextVertex{float(cx + rx * c), float(y + ry * s), white,
            float(center.x + radius.x * c), float(center.y + radius.y * s)};
    };
    vertices[1] = point(origin, cy);
    const double step = range < 0 ? -segmentAngle : segmentAngle;
    double angle = step;
    for (int i = 0; i < count; ++i) {
        angle = range < 0 ? (std::max)(angle, double(range)) : (std::min)(angle, double(range));
        vertices[i + 2] = point(origin + angle, float(cy));
        angle += step;
    }
    return true;
}

GameLifeBarVisual* self(lua_State* state) {
    auto* value = dynamic_cast<GameLifeBarVisual*>(gui::readGuiVisualLua(state, 1));
    if (!value) { luaL_typerror(state, 1, "LifeBarVisual"); throw std::logic_error("Lua type error returned"); }
    lua_remove(state, 1);
    return value;
}
int setParameters(lua_State* state) { //0051bd70 invokes descriptor0092acf8
    return self(state)->SetParameters(state);
}
int construct(lua_State* state) { //0051c6f8
    lua_remove(state, 1);
    auto& services = GameLifeBarServices::Required();
    auto visual = std::make_unique<GameLifeBarVisual>(services);
    gui::pushOwnedGuiVisualLua(state, visual.get());
    visual.release();
    return 1;
}
}
GameLifeBarServices::GameLifeBarServices(gui::GuiVisualLuaContext& visuals, gui::GuiPictureResources& pictures,
    gui::GuiQuadPrimitiveState quads, const gui::GuiTextDrawingBindings& drawing,
    const gui::GuiTextureSelectionBindings& textures)
    : visuals(visuals), pictures(pictures), quads(quads),
      drawing(drawing), textures(textures) {
    if (!drawing.submit || !textures.acquire || !textures.release)
        throw std::invalid_argument("LifeBar requires actual GUI renderer and texture services");
}
GameLifeBarServices::~GameLifeBarServices() { Deactivate(); }
void GameLifeBarServices::Activate() {
    if (activeLifeBar && activeLifeBar != this) throw std::logic_error("LifeBar already composed");
    activeLifeBar = this;
}
void GameLifeBarServices::Deactivate() noexcept { if (activeLifeBar == this) activeLifeBar = nullptr; }
GameLifeBarServices& GameLifeBarServices::Required() {
    if (!activeLifeBar) throw std::logic_error("LifeBar services are not composed");
    return *activeLifeBar;
}
GameLifeBarVisual::GameLifeBarVisual(GameLifeBarServices& services)
    : GuiVisual(services.visuals), services_(services) {
    layout_.properties.virtualTable = 0x9d3b98;
}
GameLifeBarVisual::~GameLifeBarVisual() noexcept(false) {
    services_.pictures.release(picture_.id);
}
const char* GameLifeBarVisual::ClassName() const { return "LifeBarVisual"; }

void GameLifeBarVisual::draw(void* context) {
    const auto& properties = layout_.properties;
    if ((properties.flags & 1) || picture_.id == -1) return;
    const auto* car = SelectedGameHudVehicle();
    if (!car || !car->gameOwner) return;
    if (buildLifeBar(properties.geometry.rectangle, car->gameOwner->durability,
                     firstAngle_, angleRange_, center_, radius_, vertices_, indices_)) {
        auto& quads = services_.quads;
        gui::SelectGuiRendererTexture(quads.draw, services_.textures, picture_.texture);
        gui::SetGuiDrawColor(quads.draw, 0xffffffffu);
        gui::TransformAndSubmitGuiVertices(quads, services_.drawing, vertices_.data(),
            int(vertices_.size()), indices_.data(), int(indices_.size() / 3));
    }
    gui::GuiVisual::draw(context);
}

std::int32_t GameLifeBarVisual::SetParameters(lua_State* state) {
    const auto* name = lua_tostring(state, 1);
    if (!name) return 0;
    auto& pictures = services_.pictures;
    const auto next = pictures.acquire(name);
    pictures.release(picture_.id);
    picture_ = next;
    gui::GuiPicturePoint pixels{}, extent{};
    center_ = radius_ = {};
    if (pictures.dimensions(picture_.id, pixels, extent) && pixels.x > 0 && pixels.y > 0) {
        const double x = lua_tonumber(state, 2), y = lua_tonumber(state, 3);
        const double radius = lua_tonumber(state, 4);
        center_ = {float((1.0 / pixels.x) * x + picture_.uv[0].x),
                   float((1.0 / pixels.y) * y + picture_.uv[0].y)};
        radius_ = {float(radius / pixels.x), float(radius / pixels.y)};
    }
    firstAngle_ = float(lua_tonumber(state, 5) * radiansPerDegree);
    angleRange_ = float(lua_tonumber(state, 6) * radiansPerDegree);
    return 0;
}
void RegisterLifeBarVisualLua(lua_State* state) { //LifeBar class portion of0052017c
    auto& services = GameLifeBarServices::Required();
    gui::bindGuiVisualLuaContext(state, services.visuals);
    gui::registerGuiVisualLuaClass(state, "LifeBarVisual", "GuiVisual", &construct);
    lua_getglobal(state, "LifeBarVisual");
    lua_pushliteral(state, "setParams"); lua_pushcfunction(state, &setParameters); lua_settable(state, -3);
    lua_pop(state, 1);
}
}
