#pragma once

namespace {

void __fastcall deletePlayerTables(NativeGameCarPlayer* self, void*, unsigned flags) {
    auto* bytes = reinterpret_cast<Byte*>(self);
    for (int offset : {0x144, 0x134})
        reinterpret_cast<ScoreNativeTable<Byte>*>(bytes + offset)->release();
    clearCarPlayer(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}

// Unlike the borrowed stream initialized by initRaceFileInput, the
// 009c1068 subclass owns the open file as well as the block stack.
void __fastcall deleteOwnedRaceInput(RaceFileInput* reader, void*, unsigned flags) {
    reader->input.methods = reinterpret_cast<const RaceInputMethods*>(lrcVt_009c1068);
    if (reader->file) closeResourceFile(reinterpret_cast<void**>(reader->file));
    reader->file = nullptr;
    deleteRaceInput(&reader->input, nullptr, flags);
}

void __fastcall deletePhysicalScene(lrc::game::NativePhysicalSceneStorage* scene, void*, unsigned flags) {
    scene->releaseOwnedData([](int id) { releaseEventName(&id); });
    scene->originalTableToken = reinterpret_cast<std::uint32_t>(lrcVt_009c93d8);
    if (flags & 1) lrc_score_host::releaseAnyMemory(scene);
}

// Standalone exit callback for the table at raceEditor+18. Its element
// layout isn't needed for releasing the allocator's contiguous storage.
void __cdecl releaseEditorTable() {
    raceEditor.get<ScoreNativeTable<unsigned char>, 0x18>().release();
}

void __fastcall deleteRaceFileOutput(RaceFileOutput* output, void*, unsigned flags) {
    output->methods = lrcVt_009d28c8;
    if (output->file) closeResourceFile(reinterpret_cast<void**>(output->file));
    output->file = nullptr;
    output->methods = lrcVt_00a0fb4c;
    output->blocks.release();
    if (flags & 1) lrc_score_host::releaseAnyMemory(output);
}
NativeGarageVinylRegistry* __cdecl raceVinylRegistry() {
    auto& current = raceVinyls.get<NativeGarageVinylRegistry*, 0x84>();
    if (!current) current = lrc::game::GameGarageVisualServices::Required().VinylRegistry();
    return current;
}
} // namespace
