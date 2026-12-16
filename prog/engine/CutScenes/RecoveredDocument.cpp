#include "RecoveredDocument.h"
#include <cstring>
#include <stdexcept>
#include <utility>

namespace lrc::cutscene {
Track& TrackCollection::append() {
    tracks_.push_back(std::make_unique<Track>());
    return *tracks_.back();
}
void TrackCollection::swap(int first, int second) noexcept {
    if (first != second && at(first) && at(second))
        std::swap(tracks_[first], tracks_[second]);
}
const PointKey* PointList::findPoint(const std::string& name) { return at(indexOfName(name.c_str())); }
int PointStore::count() const { return static_cast<int>(points_.size()); }
int PointStore::indexOfName(const char* name) const {
    if (!name) return -1;
    for (int i = 0; i < count(); ++i) if (points_[i]->name == name) return i;
    return -1;
}
const PointKey* PointStore::at(int index) const {
    return index >= 0 && index < count() ? points_[index].get() : nullptr;
}
void PointStore::clear() { points_.clear(); }
void PointStore::add(std::unique_ptr<PointKey> point) {
    if (!point) throw std::invalid_argument("cutscene point adapter requires a point");
    points_.push_back(std::move(point));
}

void SceneDocument::load(const foundation::DataBlock& block) {
    library.load(block, actors, factories);
    const auto* container = block.GetBlockByName("Points");
    if (!points) throw std::logic_error("native document load requires the external point list");
    points->clear(); // Happens even when the document has no Points container.
    if (container) {
        for (int i = 0; i < container->BlockCount(); ++i) {
            const auto& child = *container->GetBlock(i);
            if (!child.BlockName() || std::strcmp(child.BlockName(), "Point")) continue;
            auto point = std::make_unique<PointKey>();
            DataBlockParameters parameters(child);
            point->load(parameters);
            points->add(std::move(point));
        }
    }
    tracks.load(block, actors);
}
std::unique_ptr<foundation::DataBlock> SceneDocument::serialize() const {
    auto result = std::make_unique<foundation::DataBlock>();
    library.save(*result);
    auto& container = result->GetOrAddBlock("Points");
    if (points) {
        container.RemoveBlocks("Point");
        // Count is deliberately read again after each virtual callback.
        for (int i = 0; i < points->count(); ++i) {
            auto& child = container.AddBlock("Point");
            const auto* point = points->at(i);
            if (!point) throw std::logic_error("native point-list item must exist");
            DataBlockParameters parameters(child);
            point->save(parameters);
        }
    }
    tracks.save(*result);
    return result;
}
void SceneDocument::loadFile(const char* path, DocumentFiles& files) {
    foundation::DataBlock block;
    files.read(block, path);
    load(block);
}
void SceneDocument::saveFile(const char* path, DocumentFiles& files) const {
    const auto block = serialize();
    files.write(*block, path);
}
} // namespace lrc::cutscene
