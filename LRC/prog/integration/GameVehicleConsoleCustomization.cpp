#include "GameVehicleConsoleCustomization.h"
#include "GameApplicationStartup.h"
#include "GameProcessTunerResources.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/ScoreNativeString.h"
#include "car/VehicleScoreDamage.h"
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace lrc::game {
namespace {
template<class... Args>
void print(const char* format, Args... args) {
    auto& host = GameApplicationStartupServices::Required();
    console::PrintConsole(host.console, host.consoleFormatting, format, args...);
}
bool equal(const char* a, const char* b) { return !_stricmp(a, b); }

bool number(const char* text, int& result) {
    const auto* end = text + std::strlen(text);
    const auto parsed = std::from_chars(text, end, result);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}
bool real(const char* text, float& result) {
    char* end = nullptr;
    result = std::strtof(text, &end);
    return end != text && !*end && std::isfinite(result);
}

struct Target {
    NativePhysicalCarStorage& car;
    NativeGarageVisualResource* body;
    NativeGarageVisualResource* wheels;

    NativePaintModelTuner* tuner(const char* group) const {
        if (equal(group, "body")) return VehicleTuner(body->controller);
        if (equal(group, "wheel")) return VehicleTuner(wheels->controller);
        return VehicleTuner(car.parameterSource);
    }
    bool commit() const {
        return car::ApplyVehicleDamageProperties(reinterpret_cast<NativeScoreVehicle*>(&car)) != 0;
    }
    void reset() const {
        track_storage::ClearStrings(car.overrideNames);
        car.overrideValues.release();
        for (auto* name : {"body", "wheel", "engine"})
            if (auto* resource = tuner(name)) ResetVehicleTuner(*resource);
        if (!commit()) print("\nCannot apply the default car properties\n");
    }
};

void changePart(Target target, char* const* args, int count) {
    auto* tuner = target.tuner(args[1]);
    if (!tuner) {
        print("\nNo %s tuner for this car\n", args[1]);
        return;
    }
    bool found = false;
    for (int i = 0; i < tuner->parts.count; ++i) {
        const auto& part = tuner->parts.entries[i];
        const auto* name = track_storage::Text(part.name);
        if (count > 2 && !equal(name, args[2])) continue;
        found = true;
        if (count == 2) {
            print("\n  %s (%d upgrades)", name, part.upgrades.count);
        } else if (count == 3) {
            for (int k = 0; k < part.upgrades.count; ++k)
                print("\n  %c %d %s", part.field38 == k ? '*' : ' ', k,
                      track_storage::Text(part.upgrades.entries[k].name));
        } else {
            int index;
            float damage = 0;
            if (!number(args[3], index) || index < 0 || index >= part.upgrades.count ||
                (count > 4 && !real(args[4], damage)) || damage < 0 || damage > 100) {
                print("\nInvalid upgrade or damage percentage for %s\n", name);
                return;
            }
            const auto previous = part.field38;
            const auto threshold = part.field40;
            SelectVehicleUpgrade(*tuner, i, index, damage * .01f);
            if (!target.commit()) {
                if (previous >= 0) {
                    SelectVehicleUpgrade(*tuner, i, previous, threshold);
                    target.commit();
                } else target.reset();
                print("\nCannot apply %s upgrade %d\n", name, index);
            } else print("\n%s upgrade %d, damage %.1f%%\n", name, index, damage);
            return;
        }
    }
    if (!found) print("\nUnknown part: %s\n", args[2]);
}

void changeParameter(Target target, char* const* args, int count) {
    auto& car = target.car;
    const bool list = equal(args[1], "params");
    bool found = false;
    for (int i = 0; i < car.parameters.count; ++i) {
        auto& param = car.parameters.entries[i];
        if (!param.destination) continue;
        if (list) {
            if (count > 2 && !std::strstr(param.name, args[2])) continue;
            print("\n  %s = [%.6g] -> [%.6g]", param.name, param.original, *param.destination);
            found = true;
            continue;
        }
        if (!equal(param.name, args[1])) continue;
        NativeVehicleDamageOverride replacement{1, 0};
        if (count < 3 || !real(args[2], replacement.multiplier) || (count > 3 && !real(args[3], replacement.value))) {
            print("\ntune %s multiplier [addend]\n", param.name);
            return;
        }
        auto& names = car.overrideNames;
        auto& values = car.overrideValues;
        int at = 0;
        while (at < names.count && !equal(track_storage::Text(names.entries[at]), param.name)) ++at;
        const bool insert = at == names.count;
        NativeVehicleDamageOverride previous{};
        if (insert) {
            ScoreLocalString name;
            name.assign(param.name);
            if (names.append(name.value) < 0) throw std::bad_alloc();
            name.value.characters = nullptr; // Ownership moved to the per-car override list.
            if (values.append(replacement) < 0) {
                track_storage::Release(names.entries[--names.count]);
                throw std::bad_alloc();
            }
        } else {
            previous = values.entries[at];
            values.entries[at] = replacement;
        }
        if (!target.commit() || !std::isfinite(*param.destination)) {
            if (insert) {
                track_storage::Release(names.entries[--names.count]);
                --values.count;
            } else values.entries[at] = previous;
            target.commit();
            print("\nCannot apply %s, restored previous parameters\n", param.name);
        } else print("\n%s = %.6g\n", param.name, *param.destination);
        return;
    }
    if (!found) print("\nNo matching car parameter\n");
}

void paint(Target target, char* const* args, int count) {
    auto& service = GameGarageVisualServices::Required();
    auto* palette = service.state.palette;
    if (!palette) {
        print("\nCar palette is not loaded\n");
        return;
    }
    if (count < 4) print("\npaint part palette index\n");
    for (int i = 0; i < palette->groups.count; ++i) {
        auto* group = palette->groups.entries[i];
        if (!group || !group->colors || !group->colors->count) continue;
        auto* name = track_storage::Text(group->name);
        if (count < 4) {
            print("\n  %s [0..%d]", name, group->colors->count - 1);
            continue;
        }
        if (!equal(args[2], name)) continue;
        int color;
        if (!number(args[3], color) || color < 0 || color >= group->colors->count) {
            print("\nExpected a color from 0 to %d\n", group->colors->count - 1);
            return;
        }
        const auto preset = group->colors->entries[color];
        bool painted = false;
        for (auto* model : {target.body, target.wheels}) {
            auto* texture = model->paint;
            if (!texture || !texture->working || !texture->texture || !model->controller || !model->names) continue;
            for (int part = 0; part < texture->partCount; ++part) {
                auto* mask = texture->parts[part];
                if (!mask || !mask->mask || !equal(track_storage::Text(mask->name), args[1]) ||
                    mask->width != texture->working->width || mask->height != texture->working->height) continue;
                service.PaintResource(*model, mask->name, preset);
                painted = true;
                break;
            }
        }
        if (painted) print("\nPainted %s with %s %d\n", args[1], name, color);
        else print("\nNo paint mask for '%s'\n", args[1]);
        return;
    }
    if (count >= 4) print("\nUnknown paint resource '%s'\n", args[2]);
}

void material(Target target, char* const* args, int count) {
    if ((count != 3 && count != 6 && count != 7) || !equal(args[1], "mat")) {
        print("\ndpr mat shader_variable [red green blue [alpha]]\n");
        return;
    }
    float rgba[4]{};
    if (count == 3) {
        auto& seed = GameVehicleFactory::Required().state.indicatorRandom;
        for (auto& channel : rgba) {
            seed = 0x41c64e6du * seed + 12345u;
            channel = ((seed >> 16) & 32767) / 32768.f;
        }
    } else for (int i = 3; i < count; ++i) {
        auto& channel = rgba[i - 3];
        if (!real(args[i], channel) || channel < 0 || channel > 255) {
            print("\nExpected color channels between 0 and 255\n");
            return;
        }
        channel /= 255;
    }
    const NativeGarageColor4 color{rgba[0], rgba[1], rgba[2], rgba[3]};
    auto& service = GameGarageVisualServices::Required();
    if (service.SetResourceColor(*target.body, args[2], color))
        print("\nSet '%s' to {%.3f,%.3f,%.3f,%.3f}\n", args[2], color.x, color.y, color.z, color.w);
    else print("\nUnknown material parameter '%s'\n", args[2]);
}
} // namespace

void CustomizePhysicalVehicle(NativePhysicalCarStorage& car, char* const* args, int count) {
    auto* setup = static_cast<NativeGarageVisualSetup*>(car.base.base.setup);
    if (!setup || !setup->resource || !car.additionalResource) {
        print("\nCar model unavailable\n");
        return;
    }
    Target target{car, setup->resource, car.additionalResource};
    if (equal(args[0], "paint")) return paint(target, args, count);
    if (equal(args[0], "dpr")) return material(target, args, count);
    if (count < 2) {
        print("\ntune {body|wheel|engine} [part [upgrade [damage_percent]]]"
              "\ntune params [filter] | tune parameter multiplier [addend]"
              "\ntune {internal|external|reset}\n");
    } else if (equal(args[1], "reset")) target.reset();
    else if (equal(args[1], "body") || equal(args[1], "wheel") || equal(args[1], "engine"))
        changePart(target, args, count);
    else if (equal(args[1], "internal") || equal(args[1], "external")) {
        if (auto* tuner = target.tuner("body")) {
            SetVehicleTunerView(*tuner, equal(args[1], "internal"));
            print("\nSet %s view\n", args[1]);
        } else print("\nCar has no body tuner\n");
    } else changeParameter(target, args, count);
}
}
