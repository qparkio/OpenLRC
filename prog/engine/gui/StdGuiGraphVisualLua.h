#pragma once
#include "GuiVisualLua.h"
#include <vector>

namespace lrc::gui {

// The graph outlives the gearbox test. Store the original samples so changing
// resolution, layout or the vertical range doesn't require a second run.
struct GuiGraph {
    std::vector<float> samples;
    std::vector<int> markers;
    float thickness = 1.0f;
    float topValue = -1.0f;
    std::uint32_t color = 0xffffffffu;
    void normalizedColumns(int width, std::vector<float>& values) const;
};

class StdGuiGraphVisual final : public GuiVisual {
public:
    explicit StdGuiGraphVisual(GuiVisualLuaContext&);
    const char* ClassName() const override;
    void draw(void*) override;
    GuiGraph graph;
};
int registerStdGuiGraphVisualLuaBindings(lua_State*); // 00875CE0
StdGuiGraphVisual* readStdGuiGraphVisualLua(lua_State*, int);

}
