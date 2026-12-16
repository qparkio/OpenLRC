#pragma once

#include "RecoveredTracks.h"
#include "../recovery/foundation_datablock.h"

namespace lrc::cutscene {

// The original externally installed point-list object is not present in the
// recovered image. These methods are its proven +04/+1C/+20/+28/+2C calls.
class PointList : public PointResolver {
public:
    virtual int count() const = 0;
    virtual int indexOfName(const char*) const = 0;
    virtual const PointKey* at(int) const = 0;
    virtual void clear() = 0;
    virtual void add(std::unique_ptr<PointKey>) = 0;
    const PointKey* findPoint(const std::string& name) override;
};

// Portable owning adapter, not a claim about the unavailable native list's
// allocation, duplicate-name policy or concrete vtable implementation.
class PointStore final : public PointList {
public:
    int count() const override;
    int indexOfName(const char*) const override;
    const PointKey* at(int) const override;
    void clear() override;
    void add(std::unique_ptr<PointKey>) override;
private:
    std::vector<std::unique_ptr<PointKey>> points_;
};

// Native DataBlock file constructor/save-text are distinct from this module's
// serialization. A real file-layer adapter must supply them; no success stub.
class DocumentFiles {
public:
    virtual ~DocumentFiles() = default;
    virtual void read(foundation::DataBlock&, const char* path) = 0; // 00682000
    virtual void write(const foundation::DataBlock&, const char* path) = 0; // 006857A4
};

class SceneDocument {
public:
    SceneDocument(ActorLibrary& library, ActorRegistry& actors,
        const ActorFactories& factories, PointList* points, TrackCollection& tracks)
        : library(library), actors(actors), factories(factories), points(points), tracks(tracks) {}
    void load(const foundation::DataBlock&); // 008095D0
    std::unique_ptr<foundation::DataBlock> serialize() const; // body of 00809490
    void loadFile(const char*, DocumentFiles&); // 00809574
    void saveFile(const char*, DocumentFiles&) const; // 00809490

    ActorLibrary& library;
    ActorRegistry& actors;
    const ActorFactories& factories;
    PointList* points;
    TrackCollection& tracks;
};

} // namespace lrc::cutscene
