#pragma once
#include "RaceTiler.h"
#include "gui/GameMenuScene.h"
#include "integration/GameGuiDrawPrimitives.h"
#include <cmath>
#include <limits>
#include <new>
#include <vector>

namespace {
namespace tiler {
using Point = lrc::gui::GuiTextPoint;
using Vertex = lrc::gui::GuiTextVertex;

template<class T>
void reserve(ScoreNativeTable<T>& table, int needed) {
    if (needed <= table.capacity) return;
    auto* heap = table.allocator;
    auto* buffer = heap->methods->reallocate(heap, table.entries, needed * sizeof(T));
    if (!buffer) throw std::bad_alloc();
    table.entries = static_cast<T*>(buffer);
    table.capacity = heap->methods->blockSize(heap, buffer) / sizeof(T);
}

void rebuild(RaceTiler& tile) {
    tile.vertices.count = tile.indices.count = 0;
    tile.dirty = 0;
    const auto& rect = tile.layout.properties.geometry.rectangle;
    if (tile.material == -1 || !(tile.tileWidth > 0) || !(tile.tileHeight > 0)) return;

    const double across = double(rect.width) / tile.tileWidth;
    const double down = double(rect.height) / tile.tileHeight;
    // The final column and row are emitted even at an exact multiple.
    // In that case the last strip has zero area.
    constexpr int maxTiles = (std::numeric_limits<int>::max)() / (4 * sizeof(Vertex));
    if (!(across >= 0 && across < maxTiles && down >= 0 && down < maxTiles)) return;
    const int columns = int(across) + 1, rows = int(down) + 1;
    if (columns > maxTiles / rows) return;
    const int count = columns * rows;
    reserve(tile.vertices, count * 4);
    reserve(tile.indices, count * 6);

    const float fractionX = float(across - std::floor(across));
    const float fractionY = float(down - std::floor(down));
    const bool rotated = tile.state != 0;
    const Point origin = tile.uv[0], end = tile.uv[2];
    const float u = float(origin.x + (double(end.x) - origin.x) * (rotated ? fractionY : fractionX));
    const float v = float(origin.y + (double(end.y) - origin.y) * (rotated ? fractionX : fractionY));
    for (int col = 0; col < columns; ++col) {
        const bool lastX = col == columns - 1;
        const double left = rect.x + double(col) * tile.tileWidth;
        const double right = left + double(lastX ? fractionX : 1.f) * tile.tileWidth;
        for (int row = 0; row < rows; ++row) {
            const bool lastY = row == rows - 1;
            const double top = rect.y + double(row) * tile.tileHeight;
            const double bottom = top + double(lastY ? fractionY : 1.f) * tile.tileHeight;
            const int base = tile.vertices.count;
            for (int corner = 0; corner < 4; ++corner) {
                const bool onRight = corner >= 2;
                const bool onBottom = corner == 1 || corner == 2;
                auto uv = tile.uv[corner];
                if (rotated ? lastY : lastX) uv.x = (rotated ? onBottom : onRight) ? u : origin.x;
                if (rotated ? lastX : lastY) uv.y = (rotated ? onRight : onBottom) ? v : origin.y;
                tile.vertices.entries[tile.vertices.count++] = {float(onRight ? right : left),
                    float(onBottom ? bottom : top), tile.color, uv.x, uv.y};
            }
            for (int offset : {1, 0, 2, 3, 2, 0})
                tile.indices.entries[tile.indices.count++] = base + offset;
        }
    }
}

void __fastcall draw(RaceTiler* tile, void*, void* context) {
    if (tile->layout.properties.flags & 1) return;
    if (tile->dirty) rebuild(*tile);
    auto& gui = lrc::game::GameGuiDrawPrimitivesServices::Required();
    const auto& textures = lrc::game::GameMenuSceneServices::Required().textures;
    lrc::gui::SetGuiDrawColor(gui.state.draw, tile->color);
    lrc::gui::SelectGuiRendererTexture(gui.state.draw, textures, tile->texture);
    if (tile->vertices.count > 0) {
        // Projection edits vertices in place. Keep the cached coordinates in pixels.
        auto* begin = tile->vertices.entries;
        std::vector<Vertex> vertices(begin, begin + tile->vertices.count);
        lrc::gui::TransformAndSubmitGuiVertices(gui.state, gui.drawing, vertices.data(),
            tile->vertices.count, tile->indices.entries, tile->indices.count / 3);
    }
    drawChildren(reinterpret_cast<widget_control::CompositeVisual*>(tile), nullptr, context);
}
} // namespace tiler
} // namespace
