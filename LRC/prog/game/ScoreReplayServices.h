#pragma once

#include "ScoreGameplayContext.h"
#include "GamePhysicalCapsule.h"
#include "ScoreVehicleResetServices.h"
#include "memory/Dlmalloc.h"
#include "recovery/foundation_diagnostics.h"

namespace lrc::foundation { class DataBlock; class FileInput; class ByteInput; }

namespace lrc::game {

struct NativeReplayWriter;

// IGenSave / bounded MemGeneralSaveCB, native vtable 00a0fb94.
struct NativeReplayWriterMethods {
    void (__thiscall* destroy)(NativeReplayWriter*, std::uint32_t); // +00
    void (__thiscall* write)(NativeReplayWriter*, const void*, std::int32_t); // +04
    std::int32_t (__thiscall* tell)(NativeReplayWriter*);             // +08
    void (__thiscall* seekTo)(NativeReplayWriter*, std::int32_t);     // +0c
    void (__thiscall* seekFromEnd)(NativeReplayWriter*, std::int32_t);// +10
    void (__thiscall* beginBlock)(NativeReplayWriter*);              // +14
    void (__thiscall* beginTaggedBlock)(NativeReplayWriter*, std::uint32_t); // +18
    void (__thiscall* endBlock)(NativeReplayWriter*);                // +1c
    std::int32_t (__thiscall* blockDepth)(NativeReplayWriter*);       // +20
};

struct NativeReplayReservation {
    void* base;                       // +00
    std::uint32_t reserved;            // +04, requested size
    std::uint32_t committed;           // +08, last successful commit
};

const NativeReplayWriterMethods& BoundedReplayWriterMethods();

struct NativeReplayWriter {
    const NativeReplayWriterMethods* methods;
    ScoreNativeTable<std::int32_t> blocks; // +04; allocator 009b6a28
    NativeReplayReservation reservation; // +14
    std::uint8_t* data;                // +20, 007382ec
    std::int32_t length;               // +24, 0077c2bc
    std::uint32_t capacity;            // +28
    std::uint32_t growth;              // +2c
    std::uint32_t maximum;             // +30
    std::int32_t position;             // +34
};

struct NativeReplayIndex {
    float time;
    float byteOffset; // signed writer Tell() is converted by FILD/FSTP
};

struct NativeReplayKey {
    NativeScoreVehicle* vehicle; // borrowed
    std::uint32_t parameter;
};

struct NativeReplayBody {
    char name[32]; // NUL-terminated physical point name
    NativeScoreVector position;       // +20, 00482614 / 00470df0
    NativeScoreVector previous;       // +2c, 00482614
    float weight;                    // +38
    float inverseWeight;             // +3c, 00487ac4
};

struct NativeReplayBasisIndices { std::int32_t first, second, third; };
struct NativeReplaySegmentTransformOwner {
    std::uint8_t unknown00[0x1c];
    NativeScoreTransform transform; // +1c, 0045f99c: parent segment placement
};

struct NativeReplaySegment {
    NativeScoreString name; //0046eeec captures the string allocator without allocating text
    NativeScoreTransform localTransform; // +10, 0045f99c
    NativeScoreTransform referenceTransform; // +40, 0050a57c
    NativeReplaySegmentTransformOwner* transformOwner; // +70, borrowed
    std::uint8_t independentTransform; // +74, skip parent composition when set
    std::uint8_t unknown75[3];
    std::int32_t bodyIndexCapacity, bodyIndexCount; //+78/+7c,one int per body
    union {
        NativeReplayBasisIndices* basisIndices; //+80,00470df0 reads the first three indices
        std::int32_t* bodyIndices;
    };
    NativeScoreAllocator* bodyIndexAllocator; //+84
    std::int32_t elementCapacity, elementCount; //+88/+8c,004710bc uses stride0x98
    NativePhysicalSegmentElement* elements; //+90,stride0x98,physical geometry owner
    NativeScoreAllocator* elementAllocator; //+94
    std::int32_t storageCapacity, storageCount; //+98/+9c
    NativePhysicalSegmentMaterial* storage; //+a0,stride0x0c,one record per element
    NativeScoreAllocator* storageAllocator; //+a4
    NativeScoreTransform captureTransform; // +a8, 0050b07c
    std::uint8_t unknownd8[4];
    float weight;                    // +dc, 00487ac4
    float inverseWeight;             // +e0, 00487ac4
    std::int32_t wheelIndex;          // +e4, 0050b07c
    NativeScoreVector minimum, maximum; //+e8/+f4,FLT_MAX/-FLT_MAX
    NativePhysicalSegmentElement capsule; //+100, segment-wide bound in the same format as elements
    std::uint32_t* collisionMask; //00563fb1 stores the physical owner+108 address
    float remainingLife; //ctor1;00560175 copies the physical owner+110 word
    std::uint8_t skipContacts;
    std::uint8_t unknown1a1[3];
    std::int32_t visualNode;          // +1a4, 0045f99c
};

struct NativeReplayTransferNode {
    std::int32_t index, reserved;
    std::int32_t left;                // +08
    std::int32_t right;               // +0c
    std::uint8_t kind;
    std::uint8_t leftKind;            // +11: 1 wheel, 2 nested node
    std::uint8_t rightKind;           // +12: 0 left only, 1 wheel, 2 nested
    std::uint8_t unknown13;
};

// CaptureFrame 0050b07c writes one fixed-size record for each key. The selected
// quaternion and replayValue can carry over from a previous key natively.
struct NativeReplaySample {
    NativeScoreVector position;
    float quaternion[4];             // +0c, x/y/z/w
    float replayValue;               // +1c
    NativeScoreVector velocity;      // +20
    std::uint8_t flags;                // +2c, 00509834
    std::uint8_t unknown2d[3];
};

struct NativeReplayInitialPose {
    NativeScoreVector position;
    float matrix[9]; // +0c, 0050a57c writes nine matrix coefficients
};

struct NativeReplayHistory {
    float* values;
    std::int32_t capacity;
    std::int32_t first;
    float accumulatedDelta;           // +0c, rolling sum in 0050bba4
};

// Actual owner prefix allocated at 00509ed3. Arrays own their storage; vehicle
// pointers/keys are borrowed. Unknown bytes are not initialized by the ctor.
struct NativeReplayStorage {
    std::int32_t frameCount;           // +00
    std::int32_t vehicleSampleCount;   // +04
    std::int32_t playerCount;          // +08
    std::int32_t eventCount;           // +0c
    std::uint8_t writerBlocked;        // +10
    std::uint8_t flag11;               // +11
    std::uint8_t unknown12[2];
    NativeReplayWriter* vehicleWriter; // +14
    NativeReplayWriter* playerWriter;  // +18
    NativeReplayWriter* eventWriter;   // +1c
    ScoreNativeTable<NativeReplayIndex> frameIndex; // +20
    ScoreNativeTable<NativeReplayIndex> eventIndex; // +30
    NativeReplayHistory* history;      // +40, array with count cookie at -04
    ScoreNativeTable<NativeReplayKey> keys; // +44
    ScoreNativeTable<float> playerValues54; // +54
    ScoreNativeTable<NativeScoreVehicle*> registeredVehicles; // +64
    ScoreNativeTable<std::int32_t> playerFlags74; // +74
    NativeScoreVehicle* negativeVehicle; // +84, borrowed negative-index view
    ScoreNativeTable<NativeReplayInitialPose> initialPoses; // +88

    void initialize(NativeScoreAllocator*); // ctor slice at 00509ee6
    void clear();                         // 00504fa8
    void destroy(std::uint32_t flags);     // 00504e60
};

struct NativeReplayTagStatistic {
    std::uint32_t tag;
    std::int32_t bytes;
};

// These are references to the actual, discontiguous game globals. In
// particular the vehicle registry must be the game owner's 0093130c table.
// The replay lifecycle supplies frames/indices; no synthetic frame is added.
struct NativeReplaySceneActivation;
struct NativeReplayState {
    std::uint8_t& recording;           // 0092ab68
    std::uint8_t& playback;            // 0092ab69
    NativeReplaySceneActivation*& wrappedScene; // 009320e4, optional fly camera
    std::int32_t& currentFrame;        // 009320e8
    std::int32_t& eventCursor;         // 009320ec
    float& interpolation;             // 009320f4
    NativeReplayStorage*& storage;    // 00932134
    float& recordingTime;             // 00932164
    ScoreNativeTable<NativeReplayTagStatistic>& tagStatistics; // 00932168
    ScoreNativeTable<NativeScoreVehicle*>& vehicles;           // 0093130c
    std::int32_t& historyCapacity;     // 0092ab20, PE default 30
    NativeReplaySample& fallbackSample; // 0092ab6c, PE zeroes except flags=2
    std::int32_t& captureCounter;      // 009320a8, frame every tenth call
    std::uint8_t& commandReplayInitialized; //009320a0,005098f4 caches the command-line query
    std::uint8_t& commandReplayEnabled; //009320a4, presence of replay option's next argument
    std::int32_t& argumentCount;       //009a11fc, same process argument owner as saved profiles
    const char**& arguments;           //009a1200
};

struct NativeReplaySceneActivationMethods {
    std::uintptr_t unknown00[2];
    void (__thiscall* activate)(NativeReplaySceneActivation*);   // +08
    void (__thiscall* deactivate)(NativeReplaySceneActivation*); // +0c
};
struct NativeReplaySceneActivation { const NativeReplaySceneActivationMethods* methods; };

struct NativeReplaySceneStage;
struct NativeReplayCameraController;
struct NativeReplaySceneStageMethods {
    std::uintptr_t unknown00;
    void (__thiscall* forward04)(NativeReplaySceneStage*, std::uint32_t);
    NativeReplayCameraController* (__thiscall* queryController)(NativeReplaySceneStage*); //+08,006dfd80
    void (__thiscall* release)(NativeReplaySceneStage*); //+0c,006dfd78 tail dispatch
    void (__thiscall* start)(NativeReplaySceneStage*); // +10 in 0050a4a5
    void (__thiscall* stop)(NativeReplaySceneStage*); //+14,006e053c/006e0628
    void (__thiscall* forward18)(NativeReplaySceneStage*, std::uint32_t);
    void (__thiscall* forward1C)(NativeReplaySceneStage*, NativeScoreTransform* inverse, NativeScoreTransform* world);
    void (__thiscall* forward20)(NativeReplaySceneStage*, std::uint32_t);
    std::uintptr_t unknown24[2];
    std::uint8_t (__thiscall* showsController)(NativeReplaySceneStage*, NativeScoreVehicleController*); //+2c
    void (__thiscall* forward30)(NativeReplaySceneStage*);
};
struct NativeReplaySceneStage {
    const NativeReplaySceneStageMethods* methods;
    std::uint32_t flags; //+04,006e0628/006e074c select the requested mask
    std::uint8_t unknown08[0x10];
    NativeScoreString name; //+18,006dfdb8; only this observed prefix is declared
};

struct NativeReplaySceneGroup : ScoreNativeTable<NativeReplaySceneStage*> {
    std::int32_t selected;             // +10
};
struct NativeReplaySceneGate {
    std::uint8_t unknown00[0x2c];
    std::int32_t groupCount; //+2c,0052d18c; same canonical00931420 owner
    NativeReplaySceneGroup** groups;   // +30, 006e0bc4
    std::uint8_t unknown34[4];
    std::int32_t selected;             // +38
    NativeReplaySceneStage* current;   // +3c
};
struct NativeReplaySceneState {
    NativeReplaySceneActivation*& currentActivation; // 009a1a68
    NativeReplaySceneActivation& replayActivation;   // 009320c0
    NativeReplaySceneGate& gate;                     // 00931420, 0049d194
    std::uint8_t& localReplayFlag;                   // 0092ab64
};

// Semantic boundary to the owning GamePlayer/world implementations. These
// bodies are separate recovery work, with complete exports in
// output/replay_player_file_dependencies. No default/no-op implementation is
// supplied, and these methods are not claimed as a native C++ vtable layout.
struct ScoreReplayWorldServices {
    virtual ~ScoreReplayWorldServices() = default;
    virtual void ClearGame() = 0;                                // 004db090
    virtual void LoadPilotDefinitions() = 0;                    // 004dd900
    virtual void PreparePlayers() = 0;                          // 004de710
    virtual bool CreatePlayer(std::int32_t, const char* config) = 0; // 004dae3c
    virtual NativeScoreEquipment* ModelIndex(const char* name) = 0; // 004fa61c, model pointer
    virtual void AddCar(NativeScorePlayer*, NativeScoreEquipment*, bool select) = 0; // 004f5d18
    virtual void LoadCarConfiguration(NativeScoreCar*, const foundation::DataBlock&, bool) = 0; // 004fa304
    virtual void SetCharacter(NativeScorePlayer*, std::int32_t) = 0; // 004f4fb8
    virtual void SelectPlayer(std::int32_t) = 0;                  // 004dad38
    virtual void RebuildWorld(bool mode) = 0;                     // 004db3d4
    virtual void SpawnVehicle(NativeScorePlayer*, bool) = 0;      // 004f5710
    virtual void InitializeScene() = 0;                          // 0049d328
};

class ScoreReplayServices final : public ScoreTelemetryServices {
public:
    ScoreReplayServices(NativeReplayState, NativeVehicleResetState,
                        const LegacyHeapPlatform&,
                        NativeScoreAllocator& writerBlockAllocator,
                        foundation::EngineDiagnostics&) noexcept;
    ~ScoreReplayServices();
    ScoreReplayServices(const ScoreReplayServices&) = delete;
    ScoreReplayServices& operator=(const ScoreReplayServices&) = delete;

    // Native writers use the process-wide game memory/diagnostic owner.
    // Keep this binding active until every writer has been destroyed.
    void Activate();
    void Deactivate() noexcept;
    //Inspect the actual published owner without invoking Required's legacy
    //fallback or creating any replay/world state during composition checks.
    static ScoreReplayServices* Bound() noexcept;
    static ScoreReplayServices& Required();

    std::int32_t VehicleIndex(NativeScoreVehicle*) const override; // 0050c9c8
    bool RecordingEnabled() const override;                     // 0050c9a0
    void Emit(std::uint32_t, const void*, std::int32_t) override; // 0050c9f4
    NativeScoreVector* VehiclePosition(NativeScoreVehicle*, NativeScoreVector*) override; // 0048297c
    NativeScoreVector RecordedPosition(NativeScoreVehicle*) const;
    bool PlaybackEnabled() const noexcept;                      // 0050c980
    bool PlaybackSceneActive() const noexcept;                  // 005098f4, cached command-line mode
    NativeReplaySample* Sample(std::int32_t frame, NativeScoreVehicle*,
                               std::uint32_t parameter) const; // 00509860
    NativeReplaySample* SampleFromStorage(NativeReplayStorage*, std::int32_t frame,
        NativeScoreVehicle*, std::uint32_t parameter) const; //same native explicit this owner
    std::int32_t ResetTransition(NativeScoreVehicle*) const;    // 0050d7cc
    void ResetHistory(NativeReplayStorage&, std::int32_t player); // 00505104
    void AppendEventIndex(NativeReplayStorage&, float time);    // 0050cb10

    // Exact allocation/constructor slices. BeginRecording populates keys,
    // player registry and initial physics state before recording/playback.
    NativeReplayStorage* CreateStorage();                       // ctor slice 00509ecb
    NativeReplayWriter* CreateBoundedWriter(std::uint32_t initial,
        std::uint32_t growth, std::uint32_t maximum, bool fatalOnFailure); // 007a22b4
    void BeginRecording(NativeReplayStorage&);                  // 0050a57c
    void CaptureFrame(float dt);                                // 0050b07c
    void AppendFrameIndex(NativeReplayStorage&, float time);     // 0050bc84
    // Existing Engine DataBlock/FileInput APIs, with the dispatch decisions of
    // 00682960. In particular the BLK branch does not validate the size word.
    bool LoadDescription(foundation::DataBlock&, foundation::FileInput&,
                         const char* sourceName = nullptr);     // 00682960 adapter
    void LoadPayload(NativeReplayStorage&, foundation::ByteInput&); // 0050a295..467
    void LoadFile(NativeReplayStorage&, const char* path,
                  ScoreReplayWorldServices&, NativeReplaySceneState); // 00509fec
    void FinalizeLoadedScene(NativeReplaySceneState);             // 0050a467..a8

    const LegacyHeapPlatform& MemoryPlatform() const noexcept { return memory_; }
    foundation::EngineDiagnostics& Diagnostics() const noexcept { return diagnostics_; }
    const NativeReplayState& NativeState() const noexcept { return state_; }

private:
    bool LoadDescription(foundation::DataBlock&, foundation::FileInput&, std::int32_t fileSize,
                         const char* sourceName);
    void InitializeRecordingWriters(NativeReplayStorage&);      // 0050a57c first slice
    NativeReplayState state_;
    NativeVehicleResetState network_;
    const LegacyHeapPlatform& memory_;
    NativeScoreAllocator& writerBlockAllocator_;
    foundation::EngineDiagnostics& diagnostics_;
};

bool PlaybackSceneActive(); //005098f4, delegates to the native replay state owner
// These source thunks preserve native thiscall registers and live x87 ST0.
// The unused second register keeps transferNode on the native stack slot.
NativeReplaySegment* __fastcall VehicleSelectedSegment(NativeScoreVehicle*); //0048acb8
double __fastcall VehicleTransferValue(NativeScoreVehicle*, void*, std::int32_t); //004a7784
void __fastcall VehicleBodyTransform(NativeReplaySegment*, void*, NativeScoreTransform*,
    const NativeReplayBody*); //00470df0, exact live x87 composition
void __fastcall VehicleWeightedState(NativeScoreVehicle*, void*, NativeScoreVector*,
    NativeScoreVector*, float* inertiaNine, NativeScoreVector*); //00482614,RET10

static_assert(sizeof(NativeReplayWriterMethods) == 0x24);
static_assert(offsetof(NativeReplayWriterMethods, write) == 0x04);
static_assert(offsetof(NativeReplayWriterMethods, tell) == 0x08);
static_assert(offsetof(NativeReplayWriterMethods, blockDepth) == 0x20);
static_assert(sizeof(NativeReplayReservation) == 0x0c);
static_assert(sizeof(NativeReplayWriter) == 0x38);
static_assert(offsetof(NativeReplayWriter, blocks) == 0x04);
static_assert(offsetof(NativeReplayWriter, reservation) == 0x14);
static_assert(offsetof(NativeReplayWriter, data) == 0x20);
static_assert(offsetof(NativeReplayWriter, length) == 0x24);
static_assert(offsetof(NativeReplayWriter, position) == 0x34);
static_assert(sizeof(NativeReplayIndex) == 8);
static_assert(sizeof(NativeReplayKey) == 8);
static_assert(sizeof(NativeReplayBody) == 0x40);
static_assert(offsetof(NativeReplayBody, position) == 0x20);
static_assert(offsetof(NativeReplayBody, previous) == 0x2c);
static_assert(offsetof(NativeReplayBody, weight) == 0x38);
static_assert(offsetof(NativeReplayBody, inverseWeight) == 0x3c);
static_assert(sizeof(NativeReplayBasisIndices) == 0x0c);
static_assert(sizeof(NativeReplaySegment) == 0x1a8);
static_assert(offsetof(NativeReplaySegment, referenceTransform) == 0x40);
static_assert(offsetof(NativeReplaySegment, basisIndices) == 0x80);
static_assert(offsetof(NativeReplaySegment, bodyIndexCount) == 0x7c);
static_assert(offsetof(NativeReplaySegment, elementCount) == 0x8c);
static_assert(offsetof(NativeReplaySegment, captureTransform) == 0xa8);
static_assert(offsetof(NativeReplaySegment, minimum) == 0xe8);
static_assert(offsetof(NativeReplaySegment, capsule) == 0x100);
static_assert(offsetof(NativeReplaySegment, remainingLife) == 0x19c);
static_assert(offsetof(NativeReplaySegment, captureTransform) == 0xa8);
static_assert(offsetof(NativeReplaySegment, weight) == 0xdc);
static_assert(offsetof(NativeReplaySegment, inverseWeight) == 0xe0);
static_assert(offsetof(NativeReplaySegment, wheelIndex) == 0xe4);
static_assert(sizeof(NativeReplayTransferNode) == 0x14);
static_assert(offsetof(NativeReplayTransferNode, leftKind) == 0x11);
static_assert(offsetof(NativeReplayTransferNode, rightKind) == 0x12);
static_assert(sizeof(NativeReplaySample) == 0x30);
static_assert(offsetof(NativeReplaySample, quaternion) == 0x0c);
static_assert(offsetof(NativeReplaySample, replayValue) == 0x1c);
static_assert(offsetof(NativeReplaySample, velocity) == 0x20);
static_assert(offsetof(NativeReplaySample, flags) == 0x2c);
static_assert(sizeof(NativeReplayInitialPose) == 0x30);
static_assert(sizeof(NativeReplayHistory) == 0x10);
static_assert(offsetof(NativeReplayHistory, accumulatedDelta) == 0x0c);
static_assert(sizeof(NativeReplayStorage) == 0x98);
static_assert(offsetof(NativeReplayStorage, writerBlocked) == 0x10);
static_assert(offsetof(NativeReplayStorage, vehicleWriter) == 0x14);
static_assert(offsetof(NativeReplayStorage, eventWriter) == 0x1c);
static_assert(offsetof(NativeReplayStorage, frameIndex) == 0x20);
static_assert(offsetof(NativeReplayStorage, eventIndex) == 0x30);
static_assert(offsetof(NativeReplayStorage, history) == 0x40);
static_assert(offsetof(NativeReplayStorage, keys) == 0x44);
static_assert(offsetof(NativeReplayStorage, registeredVehicles) == 0x64);
static_assert(offsetof(NativeReplayStorage, negativeVehicle) == 0x84);
static_assert(offsetof(NativeReplayStorage, initialPoses) == 0x88);
static_assert(sizeof(NativeReplayTagStatistic) == 8);
static_assert(offsetof(NativeReplaySceneActivationMethods, activate) == 0x08);
static_assert(offsetof(NativeReplaySceneActivationMethods, deactivate) == 0x0c);
static_assert(sizeof(NativeReplaySceneStageMethods) == 0x34);
static_assert(offsetof(NativeReplaySceneStageMethods, showsController) == 0x2c);
static_assert(sizeof(NativeReplaySceneGroup) == 0x14);
static_assert(offsetof(NativeReplaySceneStageMethods, start) == 0x10);
static_assert(offsetof(NativeReplaySceneGroup, selected) == 0x10);
static_assert(offsetof(NativeReplaySceneGate, groups) == 0x30);
static_assert(offsetof(NativeReplaySceneGate, groupCount) == 0x2c);
static_assert(offsetof(NativeReplaySceneStage, flags) == 0x04);
static_assert(offsetof(NativeReplaySceneStageMethods, queryController) == 0x08);
static_assert(offsetof(NativeReplaySceneStageMethods, stop) == 0x14);
static_assert(offsetof(NativeReplaySceneStageMethods, release) == 0x0c);
static_assert(offsetof(NativeReplaySceneStage, name) == 0x18);
static_assert(offsetof(NativeReplaySceneGroup, allocator) == 0x0c);
static_assert(offsetof(NativeReplaySceneGate, selected) == 0x38);
static_assert(offsetof(NativeReplaySceneGate, current) == 0x3c);

}
