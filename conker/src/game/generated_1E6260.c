#include <ultra64.h>
#include "structs.h"
#include "libc/string.h"
typedef struct {
    u8 retained00[0x18];
    f32 horizontalScale;
    f32 verticalScale;
    u8 retained20[0x18];
    f32 xPosition;
    f32 yPosition;
    f32 zPosition;
    u8 retained44[0x12C];
    f32 zRotation;
} AnisotropicMatrixState151B9310;
typedef struct {
    u32 retained;
    f32 values[4][4];
} MatrixWorkspace151B9310;
void func_150A8050(f32 matrix[4][4], f32, f32, f32);

typedef struct {
    f32 oscillation;
    f32 amplitude;
    f32 phase;
    f32 phaseRate;
    f32 targetAmplitude;
    f32 targetPhaseRate;
    f32 transitionTime;
    f32 amplitudeVelocity;
    f32 phaseRateVelocity;
} TimedOscillationTransition151B9214;
extern f32 D_800BE9A4;
extern f32 D_800AA564;
f32 func_15144B68(f32);
f32 sinf(f32);

extern f32 D_800AA570;
extern f32 D_800AA56C;


typedef struct {
    f32 scale[2], size[2];
    vertex rotation, unit, position, velocity, reference;
    f32 zero4C;
    u32 flags;
    s16 lifetime, resource;
    u8 mode, pad59[3];
    u8 *leaf;
    u8 alpha, style, zero62, zero63, zero64, zero65, zero66, zero67, value68, pad69, value6A, pad6B;
    void *owner;
    u8 identity, pad71;
    u16 value72, value74, pad76;
    u32 pad78;
} OscillatorDescriptor151B8DB0;
typedef struct { void *effect; u8 *child; f32 inverseScale; } OscillatorLink151B8DB0;
typedef struct {
    f32 width[2], height[2], weights[5];
    s32 colors[2][4], zero44;
    f32 scale;
    s16 offsets[4];
    s8 controls[6]; u8 reserved[6];
} OscillatorSettings151B8DB0;
typedef struct {
    u8 kind, mode;
    u16 parameter, lifetime, pad06;
    s32 zero08, zero0C;
    u8 color[4];
    f32 scale[2];
    vertex start, end, unit;
    u32 flags;
    u8 alpha, value45, zero46, style;
    u8 *leaf;
    u8 value4C, pad[11];
} OscillatorSegment151B8DB0;

extern vertex D_800AA4E0[];
extern f32 D_800AA528[];
f32 func_150ADA68(void);
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
struct225 *func_1516037C(Header *, struct226 *, s32, u8, s32);
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);

/* Create the oscillator at one of six positions, then attach its segment. */
void func_151B8DB0(struct226 *owner, u8 index, u8 slot, s32 context) {
    u8 *effect;
    OscillatorDescriptor151B8DB0 desc;
    TimedOscillationTransition151B9214 state;
    Header header;
    OscillatorLink151B8DB0 link;
    struct225 *record;
    OscillatorSettings151B8DB0 settings;
    OscillatorSegment151B8DB0 segment;

    state.oscillation = 0.0f;
    state.amplitude = 17.316f;
    state.targetAmplitude = 17.316f;
    state.phase = func_150ADA68() * 6.2831855f;
    state.phaseRate = 0.088f;
    state.targetPhaseRate = 0.088f;
    state.transitionTime = 0.0f;
    state.amplitudeVelocity = 0.0f;
    state.phaseRateVelocity = 0.0f;
    desc.scale[0] = 1.0f;
    desc.scale[1] = 1.0f;
    desc.size[1] = D_800AA528[index];
    desc.size[0] = desc.size[1];
    desc.rotation.x = 0.0f;
    desc.rotation.y = 0.0f;
    desc.rotation.z = 0.0f;
    desc.unit.x = 1.0f;
    desc.unit.y = 1.0f;
    desc.unit.z = 1.0f;
    desc.position = D_800AA4E0[index];
    desc.velocity.x = 0.0f;
    desc.velocity.y = 0.0f;
    desc.velocity.z = 0.0f;
    desc.reference.x = 0.0f;
    desc.reference.y = 0.0f;
    desc.reference.z = 0.0f;
    desc.zero4C = 0.0f;
    desc.lifetime = 300;
    desc.resource = 34;
    func_1510F800(0);
    desc.leaf = func_1510FD20(desc.position.x, desc.position.z);
    desc.flags = 0x800 | (desc.leaf ? 0x400 : 0) | 0x100;
    desc.mode = 0;
    desc.alpha = 255;
    desc.style = 9;
    desc.zero62 = 0;
    desc.zero63 = 0;
    desc.zero64 = 0;
    desc.zero65 = 0;
    desc.zero66 = 0;
    desc.zero67 = 0;
    desc.value68 = 4;
    desc.value6A = 2;
    desc.owner = NULL;
    desc.identity = 0;
    desc.value72 = 1;
    desc.value74 = 255;
    effect = func_15132A4C(&desc, 3, 255, sizeof(state), slot, context);
    if (effect == NULL) return;
    memcpy(effect + 0x170, &state, sizeof(state));
    /* The link payload follows the record header and owns the child handle. */
    link.effect = effect;
    link.child = NULL;
    link.inverseScale = 1.0f / D_800AA528[index];
    header.unk0 = 0;
    header.unk1 = 7;
    header.unk2 = 300;
    header.unk4 = 18;
    record = func_1516037C(&header, owner, sizeof(link), slot, context);
    if (record == NULL) return;
    memcpy((u8 *)record + 0x18, &link, sizeof(link));
    settings.width[0] = D_800AA528[index] * 43.3f;
    settings.height[0] = D_800AA528[index] * 30.2f;
    settings.weights[0] = 0.2f;
    settings.weights[1] = 0.25f;
    settings.weights[2] = 0.8f;
    settings.weights[3] = 0.6f;
    settings.weights[4] = 0.000001f;
    settings.colors[0][0] = -1;
    settings.colors[1][0] = -1;
    settings.colors[0][1] = -1;
    settings.colors[1][1] = -1;
    settings.colors[0][2] = -1;
    settings.colors[1][2] = -1;
    settings.colors[0][3] = -1;
    settings.colors[1][3] = -1;
    settings.zero44 = 0;
    settings.scale = 1.0f;
    settings.offsets[0] = 0;
    settings.offsets[1] = 0;
    settings.offsets[2] = 0;
    settings.offsets[3] = 0;
    settings.controls[0] = 0;
    settings.controls[1] = 0;
    settings.controls[2] = 0;
    settings.controls[3] = 0;
    settings.controls[4] = 0;
    settings.controls[5] = -1;
    segment.kind = 105;
    segment.mode = 3;
    segment.parameter = 0x3403;
    segment.lifetime = 300;
    segment.zero08 = 0;
    segment.zero0C = 0;
    segment.color[0] = 255;
    segment.color[1] = 255;
    segment.color[2] = 255;
    segment.color[3] = 255;
    segment.scale[0] = 100.0f;
    segment.scale[1] = 100.0f;
    segment.start = desc.position;
    segment.end.x = desc.position.x;
    segment.end.y = desc.position.y - 500.0f;
    segment.end.z = desc.position.z;
    segment.unit.x = 1.0f;
    segment.unit.y = 1.0f;
    segment.unit.z = 1.0f;
    segment.flags = 0x1CD2006;
    segment.alpha = 255;
    segment.value45 = 255;
    segment.zero46 = 0;
    segment.style = 6;
    segment.leaf = desc.leaf;
    segment.value4C = 255;
    settings.height[1] = D_800AA528[index] * 30.2f;
    settings.width[1] = D_800AA528[index] * 43.3f;
    ((OscillatorLink151B8DB0 *)((u8 *)record + 0x18))->child =
        func_151407D0(&settings, sizeof(settings), (u8 *)&segment,
                      0, 0, 0, 0, -1, slot, context);
}

/* Advance the oscillation and transition its amplitude and phase rate. */
s32 func_151B9214(u8 *owner) {
    TimedOscillationTransition151B9214 *state =
        (TimedOscillationTransition151B9214 *)(owner + 0x170);
    f32 transitionScale;

    state->phase += state->phaseRate * D_800BE9A4;
    state->phase = func_15144B68(state->phase);
    state->oscillation = sinf(state->phase) * state->amplitude;
    if (0.0f < state->transitionTime) {
        state->transitionTime -= D_800BE9A4;
        state->phaseRate += state->phaseRateVelocity * D_800BE9A4;
        state->amplitude += state->amplitudeVelocity * D_800BE9A4;
    } else {
        transitionScale = D_800AA564;
        state->phaseRate +=
            (state->targetPhaseRate - state->phaseRate) * transitionScale;
        state->amplitude +=
            (state->targetAmplitude - state->amplitude) * transitionScale;
    }
    return 1;
}

/* Build and submit the state's translated, anisotropically scaled matrix. */
s32 func_151B9310(Mtx *output, AnisotropicMatrixState151B9310 *state) {
    MatrixWorkspace151B9310 workspace;

    func_150A8050(workspace.values, 0.0f, 0.0f, state->zRotation);
    workspace.values[3][0] = state->xPosition;
    workspace.values[3][1] = state->yPosition;
    workspace.values[3][2] = state->zPosition;
    workspace.values[0][0] *= state->horizontalScale;
    workspace.values[0][1] *= state->horizontalScale;
    workspace.values[0][2] *= state->horizontalScale;
    workspace.values[1][0] *= state->verticalScale;
    workspace.values[1][1] *= state->verticalScale;
    workspace.values[1][2] *= state->verticalScale;
    workspace.values[2][0] *= state->horizontalScale;
    workspace.values[2][1] *= state->horizontalScale;
    workspace.values[2][2] *= state->horizontalScale;
    guMtxF2L(workspace.values, output);
    return 1;
}

typedef struct {
    u8 retained00[0x34];
    f32 startX, startY, startZ;
    f32 endX, endY, endZ;
} ScaledSegmentEndpoints151B9408;

typedef struct {
    AnisotropicMatrixState151B9310 *state;
    ScaledSegmentEndpoints151B9408 *segment;
    f32 directionScale;
} ScaledPointLinks151B9408;

typedef struct {
    u8 retained00[0x14];
    struct226 *renderRecord;
    ScaledPointLinks151B9408 links;
} ScaledPointOwner151B9408;

extern f32 D_800AA568;
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Transform the scaled point, publish its short position and update endpoints. */
s32 func_151B9408(struct225 *base) {
    ScaledPointOwner151B9408 *owner = (ScaledPointOwner151B9408 *)base;
    AnisotropicMatrixState151B9310 *state = owner->links.state;
    f32 point[3];
    MatrixWorkspace151B9310 workspace;
    f32 extent;
    f32 directionScale;
    f32 dx, dy, dz;
    ScaledPointLinks151B9408 *links;
    ScaledSegmentEndpoints151B9408 *segment;

    func_150A8050(workspace.values, 0.0f, 0.0f, state->zRotation);
    workspace.values[3][0] = state->xPosition;
    workspace.values[3][1] = state->yPosition;
    workspace.values[3][2] = state->zPosition;
    workspace.values[0][0] *= state->horizontalScale;
    workspace.values[0][1] *= state->horizontalScale;
    workspace.values[0][2] *= state->horizontalScale;
    workspace.values[1][0] *= state->verticalScale;
    workspace.values[1][1] *= state->verticalScale;
    workspace.values[1][2] *= state->verticalScale;
    workspace.values[2][0] *= state->horizontalScale;
    workspace.values[2][1] *= state->horizontalScale;
    workspace.values[2][2] *= state->horizontalScale;
    func_150A7960(workspace.values, 0.0f, -150.0f, 0.0f, &point[0], &point[1], &point[2]);
    links = &owner->links;
    owner->renderRecord->unkE = (s32)point[0];
    owner->renderRecord->unk10 = (s32)point[1];
    owner->renderRecord->unk12 = (s32)point[2];
    segment = links->segment;
    if (segment != NULL) {
        extent = state->verticalScale * 65.0f;
        directionScale = links->directionScale * D_800AA568;
        dx = -(point[0] - state->xPosition) * directionScale;
        dy = -(point[1] - state->yPosition) * directionScale;
        dz = -(point[2] - state->zPosition) * directionScale;
        segment->startX = state->xPosition + dx * extent;
        links->segment->startY = state->yPosition + dy * extent;
        links->segment->startZ = state->zPosition + dz * extent;
        links->segment->endX = links->segment->startX + dx * 500.0f;
        links->segment->endY = links->segment->startY + dy * 500.0f;
        links->segment->endZ = links->segment->startZ + dz * 500.0f;
    }
    return 1;
}

void func_151B9660(u8 *arg0) {
    *(f32 *) (arg0 + 0x188) = 5.0f;
    *(f32 *) (arg0 + 0x18C) = D_800AA56C;
    *(f32 *) (arg0 + 0x190) = D_800AA570;
}
