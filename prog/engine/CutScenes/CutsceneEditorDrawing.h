#pragma once

#include "RecoveredCutscene.h"
#include <cstdint>

namespace lrc::cutscene {

// Point virtuals +28/+2C/+30/+34/+38/+3C. Each result is obtained at the
// corresponding native call site; implementations may change between calls.
class EditorPointSource {
public:
    virtual ~EditorPointSource() = default;
    virtual Vec3 position() = 0;
    virtual Quaternion incomingOrientation() = 0;
    virtual Quaternion outgoingOrientation() = 0;
    virtual float incomingLength() = 0;
    virtual float outgoingLength() = 0;
    virtual bool independentTangents() = 0;
};

class PointKeyEditorSource final : public EditorPointSource {
public:
    explicit PointKeyEditorSource(const PointKey& key) : key_(key) {}
    Vec3 position() override { return key_.position; }
    Quaternion incomingOrientation() override { return key_.incomingOrientation; }
    Quaternion outgoingOrientation() override { return key_.outgoingOrientation; }
    float incomingLength() override { return key_.incomingTangentLength; }
    float outgoingLength() override { return key_.outgoingTangentLength; }
    bool independentTangents() override { return key_.independentTangents; }
private:
    const PointKey& key_;
};

// Original 0067F8E8 submits seven stack words and consumes 28 bytes. Renderer
// lifetime and submission are the host boundary, not part of these algorithms.
class EditorLineSink {
public:
    virtual ~EditorLineSink() = default;
    virtual void line(Vec3 first, Vec3 last, std::uint32_t color) = 0;
};

void DrawPointConnection(EditorPointSource& first, EditorPointSource& second,
    std::uint32_t color, EditorLineSink&); // 00807DB8, nine lines
void DrawPointCross(const Vec3& center, float radius, std::uint32_t color,
    EditorLineSink&); // 00808540, center reread after each submission

} // namespace lrc::cutscene
