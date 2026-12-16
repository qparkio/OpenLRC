#include "GameVehicleParameterBindings.h"
#include <cstring>

namespace {

enum class ParameterDestination { Vehicle, FirstWheel };
struct NativeVehicleParameterDescriptor {
    const char* name;
    ParameterDestination owner;
    std::uint32_t offset;
};
#include "GameVehicleParameterBindings.inc"

struct CapturedParameterName {
    NativeScoreString value;
    explicit CapturedParameterName(const char* name) {
        lrc::game::ConstructCapturedGameString(&value,nullptr,name);
    }
    ~CapturedParameterName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
};

void appendParameter(ScoreNativeTable<NativeVehicleDamageParameter>& table,
    const NativeVehicleDamageParameter& value) {
    if (table.capacity < table.count +1) {
        const auto requested = ((table.count +8) /8) *8;
        auto* allocator = table.allocator;
        auto* entries = static_cast<NativeVehicleDamageParameter*>(allocator->methods->reallocate(
            allocator, table.entries, requested *0x8c));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (!entries) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 0x8c, &value, 8);
            return;
        }
        table.capacity = bytes /0x8c;
        table.entries = entries;
    }
    //005666c4 reloads the current count after allocation, and copies all0x8c
    // bytes. The unused suffix of each native name buffer remains unwritten.
    std::memcpy(table.entries +table.count, &value, 0x8c);
    ++table.count;
}

}

namespace lrc::game {

NativeScoreString* __fastcall ConstructCapturedGameString(NativeScoreString* value,void*,const char* name) {
    //00569344 publishes the captured allocator before the guarded String body.
    //A failed reallocation still calls blockSize(nullptr), and leaves the
    //three initialized storage words intact. The original scope action frees
    //only a pointer that has already been published in this same String.
    auto* allocator=lrc_score_host::stringAllocator;
    value->characters=nullptr;
    value->count=0;
    value->capacity=0;
    value->allocator=allocator;
    try {
        if (!name) return value;
        const auto count=static_cast<std::int32_t>(std::strlen(name))+1;
        auto* characters=static_cast<char*>(allocator->methods->reallocate(allocator,nullptr,count));
        const auto bytes=allocator->methods->blockSize(allocator,characters);
        if (!characters) return value;
        value->count=count;
        value->capacity=static_cast<std::int32_t>(bytes);
        value->characters=characters;
        std::memmove(characters,name,count);
        return value;
    } catch (...) {
        if (value->characters) value->allocator->methods->release(value->allocator,value->characters);
        throw;
    }
}

NativeVehicleDamageParameter* ConstructVehicleParameter(NativeVehicleDamageParameter* self,
    const NativeScoreString* name, float* destination) {
    std::memcpy(&self->original, destination, 4);
    self->destination = destination;
    self->assigned = 0;
    const auto* characters = name->characters && name->count >0 ? name->characters : "";
    std::strcpy(self->name, characters); //native copies through NUL without a bound
    return self;
}

void BindPhysicalVehicleParameters(NativeScoreVehicle* self) {
    auto* vehicle = reinterpret_cast<NativePhysicalCarStorage*>(self);
    auto* methods = reinterpret_cast<const NativeVehicleDamagePropertiesMethods*>(self->methods);
    methods->prepare(self);
    for (const auto& descriptor : vehicleParameterDescriptors) {
        CapturedParameterName name(descriptor.name);
        auto* owner = descriptor.owner ==ParameterDestination::Vehicle
            ? reinterpret_cast<std::uint8_t*>(self)
            : reinterpret_cast<std::uint8_t*>(vehicle->base.wheels.entries);
        auto* destination = reinterpret_cast<float*>(owner +descriptor.offset);
        NativeVehicleDamageParameter parameter;
        ConstructVehicleParameter(&parameter, &name.value, destination);
        appendParameter(vehicle->parameters, parameter);
    }
    //Each temporary String is released before the next binding, including the
    //final one before the native commit slot+C4.
    methods->commit(self);
}

}
