#include "RecoveredKeyboardDevice.h"

namespace lrc::input {
const KeyboardNames& OriginalKeyboardNames() {
    static const KeyboardNames names{{
#include "KeyboardNames.inc"
    }};
    return names;
}
void InitializeKeyboardModifierTable(std::array<std::uint8_t, 256>& table) {
    table.fill(32);
    table[42] = 0; table[54] = 1; table[29] = 2;
    table[157] = 3; table[56] = 4; table[184] = 5;
}
KeyboardDeviceRecord& ConstructKeyboardDevice(KeyboardDeviceRecord& record) {
    record.virtualTable = 0x00a1281c;
    record.client = nullptr;
    record.state = {};
    return record;
}
void DestroyKeyboardDevice(KeyboardDeviceRecord& record) {
    auto* client = record.client;
    record.virtualTable = 0x00a1281c;
    if (client) {
        client->Detached(record);
        record.client = nullptr;
    }
}
namespace {
unsigned ScanIndex(std::int32_t scan) {
    if (static_cast<std::uint32_t>(scan) >= 256)
        throw foundation::StreamError("native keyboard scan indexes outside the 256-key state");
    return static_cast<unsigned>(scan);
}
}
void KeyboardKeyDown(KeyboardDeviceRecord& record, SharedKeyboardState& shared, std::int32_t scan) {
    const auto key = ScanIndex(scan);
    const auto bit = std::uint32_t{1} << (key & 31);
    // The original SHL masks its count to five bits, including the table's
    // default value 32. Ordinary keys therefore also modify flag bit zero.
    const auto modifier = std::uint32_t{1} << (shared.modifierBits[key] & 31);
    const bool repeated = (record.state.keys[key >> 5] & bit) != 0;
    record.state.keys[key >> 5] |= bit;
    record.state.flags |= modifier;
    shared.state.keys[key >> 5] |= bit;
    shared.state.flags |= modifier;
    if (record.client) record.client->Pressed(record, scan, repeated ? 1 : 0);
}
void KeyboardKeyUp(KeyboardDeviceRecord& record, SharedKeyboardState& shared, std::int32_t scan) {
    const auto key = ScanIndex(scan);
    const auto bit = std::uint32_t{1} << (key & 31);
    const auto modifier = std::uint32_t{1} << (shared.modifierBits[key] & 31);
    if (!(record.state.keys[key >> 5] & bit)) return;
    record.state.keys[key >> 5] &= ~bit;
    record.state.flags &= ~modifier;
    shared.state.keys[key >> 5] &= ~bit;
    shared.state.flags &= ~modifier;
    if (record.client) record.client->Released(record, scan);
}
void SetKeyboardDeviceClient(KeyboardDeviceRecord& record, KeyboardDeviceClient* client) {
    auto* previous = record.client;
    if (previous == client) return;
    if (previous) previous->Detached(record);
    record.client = client;
    if (client) client->Attached(record);
}
std::int32_t KeyboardButtonCount() {return 238;}
const char* KeyboardButtonName(const KeyboardNames& names, std::int32_t scan) {
    return names[static_cast<std::uint8_t>(scan)];
}
const GuiKeyboardState& KeyboardDeviceState(const KeyboardDeviceRecord& record) {return record.state;}
} // namespace lrc::input
