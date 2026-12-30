#include "GameVehiclePhysicalLoader.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleGroundClone.h"
#include "GamePhysicalCapsuleMath.h"
#include "GamePhysicalIniBindings.h"
#include "ScoreAffineTransform.h"
#include "integration/GameApplicationSceneLoading.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameTrackCamera.h"
#include "Shaders/ShaderMeshInputTopology.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

namespace lrc::game {
namespace {
using Object = NativePhysicalObjectStorage;
using Node = NativeGameSectorNode;
using vehicle_math::Vector;
constexpr auto* source = "../..\\LRC/prog/car\\physobj.cpp";

void verifyIndex(int index, int line, const char* function, const char* condition) {
    if (index >= 0) return;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(source, line);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", source, line, function, condition);
    throw std::bad_alloc();
}

void applyBodyMasses(Object& object, void* ini) {
    if (!ini || !SelectPhysicalIniSection(ini, nullptr, "mass")) return;
    for (int n = 1; n <= 100; ++n) {
        char key[5];
        std::snprintf(key, sizeof(key), "%d", n);
        const auto* entry = PhysicalIniString(ini, nullptr, key, nullptr);
        const auto* comma = entry ? std::strchr(entry, ',') : nullptr;
        if (!comma) continue;
        const auto length = std::size_t(comma - entry);
        if (length > sizeof(NativeReplayBody::name)) continue;
        const double mass = std::strtod(comma + 1, nullptr);
        for (int i = 0; i < object.bodies.count; ++i) {
            auto& point = object.bodies.entries[i];
            if (std::strncmp(point.name, entry, length) != 0) continue;
            point.weight = float(mass);
            point.inverseWeight = mass == 0 ? 0 : float(1.0 / mass);
        }
    }
}

int nearestPoint(const Object& object, Vector position) {
    int index = -1;
    double best = FLT_MAX;
    for (int i = 0; i < object.bodies.count; ++i) {
        const double distance = (Vector(object.bodies.entries[i].position) - position).squared();
        if (distance < best) {
            best = distance;
            index = i;
        }
    }
    return index;
}

void attachPoint(NativeReplaySegment& segment, int index) {
    for (int i = 0; i < segment.bodyIndexCount; ++i)
        if (segment.bodyIndices[i] == index) return;
    AppendPhysicalPointIndex(segment, index);
}
} // namespace

void AppendPhysicalPointIndex(NativeReplaySegment& segment, int index) {
    ScoreNativeTable<int> indices{segment.bodyIndexCapacity, segment.bodyIndexCount,
                                  segment.bodyIndices, segment.bodyIndexAllocator};
    const int at = indices.append(index);
    segment.bodyIndexCapacity = indices.capacity;
    segment.bodyIndexCount = indices.count;
    segment.bodyIndices = indices.entries;
    verifyIndex(at, 0x7c8, "BasePhysObj::proc_pthelpers", "p.pt.push (id) >= 0");
}

namespace {
int partForNode(Object& object, const Node* node) {
    using AddPart = int (__thiscall*)(Object*, const Node*);
    return reinterpret_cast<AddPart>(object.methods->unknown94[1])(&object, node);
}

void linkMassPoint(Object& object, const Node& node) {
    const int part = partForNode(object, node.parent);
    if (part < 0 || part >= object.segments.count) return;
    const int index = nearestPoint(object, vehicle_math::axis(node.world, 3));
    if (index < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(source, 0x7b0);
        diagnostics.FatalWithShutdown("no mass-point for linking \"%s\" to \"%s\"",
            node.name, node.parent && node.parent->name ? node.parent->name : "!!!");
        return;
    }
    auto& point = object.bodies.entries[index];
    std::snprintf(point.name, sizeof(point.name), "%s", node.name);
    foundation::IniReader script;
    if (script.LoadTextAndSelect(node.script, "phys")) {
        point.weight = float(ScoreIniReal(script, "mass", 1));
        point.inverseWeight = point.weight == 0 ? 0 : 1.f / point.weight;
        if (point.weight == 0 && object.fixedPoints.append({index, point.position}) < 0)
            throw std::bad_alloc();
    }
    attachPoint(object.segments.entries[part], index);
}
} // namespace

void __fastcall LinkPhysicalPoints(NativePhysicalObjectStorage* object, void*, NativeGameSectorNode* node, int mode) {
    if (!node) return;
    using Visit = void (__thiscall*)(Object*, Node*, int);
    if (node->name) {
        if (!node->object && std::strncmp(node->name, "linkpt", 6) == 0)
            linkMassPoint(*object, *node);
        else
            reinterpret_cast<Visit>(object->methods->unknown94[4])(object, node, mode);
    }
    for (int i = 0; i < node->children.count; ++i)
        reinterpret_cast<Visit>(object->methods->unknown94[3])(object, node->children.entries[i], mode);
}

void __fastcall LoadPhysicalObject(NativePhysicalObjectStorage* self, void*, NativeGameSectorNode* root,
        NativeActorSceneResource* resource, void* ini, const char* section) {
    auto& object = *self;
    object.field18 = 1;
    object.ground = CreatePhysicalGroundCache();
    auto select = [=] {
        if (ini) SelectPhysicalIniSection(ini, nullptr, section ? section : "car");
    };
    using Configure = void (__thiscall*)(Object*, void*);
    using Visit = void (__thiscall*)(Object*, Node*, int);
    select();
    reinterpret_cast<Configure>(object.methods->unknown94[5])(self, ini);
    select();
    object.remainingLife = object.initialLife;
    object.initialTransform = root->world;
    reinterpret_cast<Visit>(object.methods->unknown94[2])(self, root, 0);
    reinterpret_cast<Visit>(object.methods->unknown94[3])(self, root, 0);
    applyBodyMasses(object, ini);

    auto* scene = CreateActorSceneInstance(resource);
    if (!scene) throw std::bad_alloc();
    scene->renderOwner = VehicleProjectorRenderer();
    object.setup = scene;
    double mass = 0;
    for (int i = 0; i < object.bodies.count; ++i) mass += object.bodies.entries[i].weight;
    object.mass = float(mass);
    object.inverseTotalWeight = mass == 0 ? 0 : float(1.0 / mass);

    auto& parts = object.segments;
    if (!VehicleSelectedSegment(reinterpret_cast<NativeScoreVehicle*>(self)) && parts.count > 0) {
        object.replayParameter = 0;
        parts.entries[0].remainingLife = object.remainingLife;
    }
    for (int i = 0; i < parts.count; ++i)
        InitializePhysicalSegment(&parts.entries[i], nullptr, object.bodies.entries);
    CalculatePhysicalConstraintLengths(object);
    select();
    reinterpret_cast<Configure>(object.methods->unknown94[6])(self, ini);
}

namespace {
void loadPointMesh(Object& object, const Node& node, const NativeGameSectorGeometry& mesh) {
    const auto& vertices = mesh.positions;
    const int base = object.bodies.appendUninitialized(vertices.count);
    verifyIndex(base, 0x72f, "BasePhysObj::loadnode", "pt.append (m.vert.count ()) >= 0");
    const auto origin = vehicle_math::axis(node.world, 3);
    for (int i = 0; i < vertices.count; ++i) {
        auto& point = object.bodies.entries[base + i];
        point.name[0] = 0;
        point.previous = point.position = (vehicle_math::rotate(node.world, vertices.entries[i]) + origin).store();
        point.weight = point.inverseWeight = 1;
    }
    for (int i = 0; i < mesh.faces.count; ++i) {
        const auto& triangle = mesh.faces.entries[i].vertices;
        for (int edge = 0; edge < 3; ++edge) {
            const auto a = triangle[edge], b = triangle[(edge + 1) % 3];
            if (a >= unsigned(vertices.count) || b >= unsigned(vertices.count)) continue;
            NativePhysicalBodyConstraint link{};
            SortPhysicalBodyConstraint(&link, nullptr, base + int(a), base + int(b));
            if (InsertPhysicalBodyConstraint(&object.constraints, nullptr, &link) < 0)
                throw std::bad_alloc();
        }
    }
}

NativeScoreVector capsuleEndpoint(const NativeScoreTransform& matrix, Vector v) {
    // The local mesh path rounds the input after the first row.
    const auto* m = matrix.columns;
    const auto p = v.store();
    return {float(v.x * m[0] + m[9] + v.y * m[3] + v.z * m[6]),
            float(double(p.x) * m[1] + m[10] + double(p.y) * m[4] + double(p.z) * m[7]),
            float(double(p.x) * m[2] + m[11] + double(p.y) * m[5] + double(p.z) * m[8])};
}

NativePhysicalSegmentElement meshCapsule(const NativeScoreTransform& local,
        const ScoreNativeTable<NativeScoreVector>& vertices) {
    auto lo = vertices.entries[0], hi = lo;
    for (int i = 1; i < vertices.count; ++i) {
        const auto& p = vertices.entries[i];
        lo.x = (std::min)(lo.x, p.x);
        lo.y = (std::min)(lo.y, p.y);
        lo.z = (std::min)(lo.z, p.z);
        hi.x = (std::max)(hi.x, p.x);
        hi.y = (std::max)(hi.y, p.y);
        hi.z = (std::max)(hi.z, p.z);
    }
    const Vector extent = Vector(hi) - lo;
    const float side[] = {float(extent.x), float(extent.y), float(extent.z)};
    int axis = extent.y > extent.x ? 1 : 0;
    if (side[2] > side[axis]) axis = 2;
    const int across = axis == 0 ? 1 : 0;
    const double halfWidth = side[across] * .5;
    float offset[3]{};
    offset[axis] = float(side[axis] * .5 - halfWidth);
    const Vector center = (Vector(lo) + hi) * .5;
    const Vector halfAxis{offset[0], offset[1], offset[2]};
    return vehicle_math::makeCapsule(capsuleEndpoint(local, center - halfAxis),
        capsuleEndpoint(local, center + halfAxis), halfWidth * vehicle_math::axis(local, across).length());
}

std::uint8_t capsuleFlags(const char* name) {
    const char* text = std::strchr(name, '@');
    if (!text) return 1;
    std::uint8_t flags = 0;
    for (int bit = 1; bit <= 4; bit <<= 1) {
        ++text;
        if (*text == '1') flags |= bit;
        else if (*text != '0') break;
    }
    return flags;
}

void loadCapsule(Object& object, const Node& node, const NativeGameSectorGeometry& mesh) {
    const int index = partForNode(object, node.parent);
    if (index < 0 || index >= object.segments.count || mesh.positions.count <= 0) return;
    auto& part = object.segments.entries[index];
    NativePhysicalSegmentMaterial record{};
    record.material = -1;
    if (node.script) {
        foundation::IniReader ini;
        if (ini.LoadTextAndSelect(node.script, "phmat")) {
            if (const char* name = ini.GetString("phmat"))
                record.material = car::VehicleScoreDamageServices::Required().materials.FindMaterial(name);
        }
    }
    const auto capsule = meshCapsule(node.local, mesh.positions);
    using AssignPart = std::int32_t* (__thiscall*)(Object*, const char*, std::int32_t*, std::uint32_t*);
    reinterpret_cast<AssignPart>(object.methods->unknown24[9])(&object, node.name, &record.material, &record.contactNode);
    AssignPhysicalCapsule(object, part, capsule, node.name, record);
}
} // namespace

void AssignPhysicalCapsule(NativePhysicalObjectStorage& object, NativeReplaySegment& part,
        const NativePhysicalSegmentElement& capsule, const char* name, NativePhysicalSegmentMaterial record) {
    record.flags = capsuleFlags(name);
    if (!record.flags) {
        if (part.capsule.radius == 0) part.capsule = capsule;
        return;
    }

    ScoreNativeTable<NativePhysicalSegmentElement> shapes{
        part.elementCapacity, part.elementCount, part.elements, part.elementAllocator};
    const int shape = shapes.append(capsule);
    part.elementCapacity = shapes.capacity;
    part.elementCount = shapes.count;
    part.elements = shapes.entries;
    verifyIndex(shape, 0x797, "BasePhysObj::loadnode", "p.clipcap.append (1, &cap) >= 0");

    ScoreNativeTable<NativePhysicalSegmentMaterial> materials{
        part.storageCapacity, part.storageCount, part.storage, part.storageAllocator};
    // Geometry and contact metadata use the same subscript throughout the
    // solver. Roll back the published count if the second append fails.
    int material;
    try {
        material = materials.append(record);
        verifyIndex(material, 0x798, "BasePhysObj::loadnode", "p.PAL.append (1, &pad) >= 0");
    } catch (...) {
        --part.elementCount;
        throw;
    }
    part.storageCapacity = materials.capacity;
    part.storageCount = materials.count;
    part.storage = materials.entries;
    object.availableCollisionMasks |= record.flags;
}

void __fastcall LoadPhysicalNode(NativePhysicalObjectStorage* object, void*, NativeGameSectorNode* node,
        std::uint8_t consume) {
    if (!node) return;
    if (auto* mesh = node->name ? GameSectorNodeGeometry(node) : nullptr) {
        if (std::strncmp(node->name, "phys", 4) == 0) loadPointMesh(*object, *node, *mesh);
        else if (std::strncmp(node->name, "capsule", 7) == 0) loadCapsule(*object, *node, *mesh);
        else mesh = nullptr;
        if (mesh && consume && node->object) {
            if (auto destroy = node->object->methods->destroy) destroy(node->object, 1);
            node->object = nullptr;
        }
    }
    using Visit = void (__thiscall*)(Object*, Node*, std::uint8_t);
    for (int i = 0; i < node->children.count; ++i)
        reinterpret_cast<Visit>(object->methods->unknown94[2])(object, node->children.entries[i], consume);
}
} // namespace lrc::game
