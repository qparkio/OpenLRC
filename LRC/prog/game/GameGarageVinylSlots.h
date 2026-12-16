#pragma once
#include "GamePlayerCar.h"

namespace lrc::game {
using NativeGarageVinylSlots = ScoreNativeTable<NativeGarageVinyl*>;
NativeGarageVinylSlots* __fastcall GarageVinylSlots(NativeGarageVinylHolder*, void*, std::int32_t); //0045e7a4 RET04
void __fastcall GetGarageVinylSlot(NativeGarageVinylSlots*, void*, std::int32_t,
    NativeScoreString*, std::uint32_t*); //0045f7b8 RET0c
void __fastcall SetGarageVinylSlot(NativeGarageVinylSlots*, void*, std::int32_t,
    const NativeScoreString*, std::uint32_t); //0045dd18 RET0c
bool __fastcall MoveGarageVinylSlot(NativeGarageVinylSlots*, void*, std::int32_t,
    std::uint8_t upwards); //0045e01c RET08
void __fastcall ExchangeGarageVinylSlots(NativeGarageVinylSlots*, void*,
    std::int32_t, std::int32_t); //0045e494 RET08
}
