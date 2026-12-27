#include <ultra64.h>
#include "structs.h"

s32 func_1515D480(s32);
s32 func_1515D440(void);

#include <string.h>
typedef struct {
    f32 center;
    u8 firstPhase, secondPhase;
    s8 firstVelocity, secondVelocity;
    f32 firstRadius, secondRadius;
    f32 scale[3];
    f32 phase, rate;
} MotionPayload1515A11C;
f32 func_151423D8(u8);
f32 func_15144B68(f32);
f32 sinf(f32);
extern f32 D_800BE9A4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PayloadVector1515AA84;

typedef struct {
    u32 words[10];
} OwnerState1515AA84;

typedef struct {
    f32 zero;
    PayloadVector1515AA84 position;
    f32 scalar;
    OwnerState1515AA84 ownerState;
} ExtendedRandomPayload1515AA84;

typedef struct {
    s16 minimum;
    s16 rangeMinusOne;
} LifetimeRange1515AA84;
s32 func_150ADA20(void);
u8 *func_15149130(s16, s8, s8, s8, u8, u8, void *, u8, s32);

typedef struct {
    u8 retained00[0x48];
    f32 xPosition;
    f32 yPosition;
    f32 zPosition;
    u8 retained54[0xA4];
    f32 scaleByte;
} TranslationScaleState15158920;
typedef struct {
    f32 values[4][4];
} MatrixOnlyWorkspace15158920;
extern f32 D_800A6070;
extern MatrixOnlyWorkspace15158920 D_8008AE18;

typedef struct {
    u8 retained00[0x48];
    f32 xPosition;
    f32 yPosition;
    f32 zPosition;
    u8 retained54[0xA4];
    f32 xRotation;
    f32 yRotation;
    f32 zRotation;
    f32 uniformScale;
} UniformMatrixState1515858C;
void func_150A8050(f32 matrix[4][4], f32, f32, f32);


extern u16 D_8008B040;

extern s32 D_80082FA0;
extern f32 D_800A63A0;
extern s32 D_800BE9E4;
extern s32 (*D_8008AE00[])(u8 *);
void func_1516972C(u8 *arg0);
void func_100043B4(s32 *, u32);

typedef struct {
    u8 header[0x10];
    s32 active;
    s32 state;
    u8 *owner;
    u8 ownerId;
    u8 classification;
    u8 pad1E[2];
    f32 x;
    f32 y;
    f32 z;
    u8 class0;
    u8 class1;
    u8 class2;
    u8 class3;
    u8 zero;
    u8 enabled;
    u8 pad32[0x1E];
    u8 tail;
    u8 pad51[7];
} OwnerEffectRecord15158BD0;

void *func_15167A68();
s32 func_15159370();
void func_1516979C(void *);


typedef struct {
    u8 pad0[0xE0];
    s32 entries[4];
    s32 trailing;
} ResourceOwner185560;

typedef struct {
    u8 pad0[0x14];
    s16 timer;
    u8 pad16[0x25];
    u8 value;
    u8 pad3C[0xBC];
    s16 limit;
    u8 padFA[2];
    u32 scale;
} Generated185560Record;

typedef struct {
    u8 pad0[0x40];
    s32 current;
    u8 selector;
} Generated185560Selection;

typedef struct {
    s32 first;
    s32 second;
    u8 first_selector;
    u8 second_selector;
} Generated185560SelectionPair;

/* Non-matching placeholders for the text-only asm slice asm/185560.s. */

/* Allocate and initialize a copied effect record with optional entry allocations. */
s32 func_151580B0(data, entryCount, extra, alternate, bytes, mode, parameter) s32 data, entryCount, extra, bytes, parameter; u8 alternate, mode; {
    u8 *record;
    s32 i;
    record = func_15167A68((u8)alternate ? 0x55 : 0x37, parameter, (s32)((u32)bytes + 0xF8u), 1, (u8)mode, 1);
    if (record == NULL) return 0;
    memcpy(record + 0x10, (void *)data, 0x44);
    *(s32 *)(record + 0xD8) = entryCount;
    *(s32 *)(record + 0xF4) = extra;
    record[0xDC] = 0;
    /* Clear the four entry pointers at 0xE0 through 0xEC. */
    i = 0;
    do {
        ++i;
        *(s32 *)(record + 0xDC + i * 4) = 0;
    } while (i < 4);
    *(s32 *)(record + 0xF0) = 0;
    if (entryCount != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            *(s32 *)(record + 0xE0 + i * 4) = func_1515D480(entryCount);
        }
        *(s32 *)(record + 0xF0) = func_1515D440();
    }
    return (s32)record;
}

void func_151581D8(s32 data, u8 alternate, s32 bytes, u8 mode, s32 parameter) {
    u32 alternateFlag = alternate;
    func_151580B0(data, 0, 0, alternateFlag, bytes, mode, parameter);
}

/* Expiry skips dispatch. A zero callback result also releases this record. */
void func_15158224(u8 *arg0) {
    s32 callbackIndex;
    u8 remove = 0;

    if ((arg0[0x10] & 1) != 0) {
        *(s16 *)(arg0 + 0x14) -= D_800BE9E4;
        if (*(s16 *)(arg0 + 0x14) < 0) {
            remove = 1;
        }
    }
    if (!remove) {
        callbackIndex = *(s8 *)(arg0 + 0x12);
        if ((callbackIndex != -1) && (D_8008AE00[callbackIndex](arg0) == 0)) {
            remove = 1;
        }
    }
    if (remove != 0) {
        func_1516972C(arg0);
    }
}

typedef struct {
    f32 x, y, z;
} RecordPosition151582C8;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 header[0x10];
    u8 flags, retained11;
    s8 updateCallback, matrixCallback;
    s16 timer;
    u8 displayList, retained17;
    u32 textureFlags, renderFlags0, renderFlags1, textureIndex;
    u8 retained28[3], material;
    u32 textureFlags0, textureFlags1;
    s8 environmentMode, primitiveMode;
    u8 retained36[2], directColor[4], inputColor[4];
    u8 *lightingActor;
    u8 lightingSlot, lightingMode, retained46[2];
    RecordPosition151582C8 lightingPosition;
    u8 retained54[4];
    Mtx matrices[2];
    u8 lightingDescriptor[0x24];
} RenderRecord151582C8;
extern s32 (*D_8008AE0C[])(Mtx *, void *);
extern Gfx *D_8008AFB8[];
extern u32 D_800A4AC8[][2];
extern u8 D_800BE9C0;
Gfx *func_15142B7C(Gfx *, u32, u32);
void func_151441A4(s16 *, s16 *, s16 *, s16 *,
    u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
void func_151442FC(s16 *, s16 *, s16 *, s16 *,
    u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
Gfx *func_151462C8(Gfx *, void *, u8, u8 *, u8, s16,
    RecordPosition151582C8 *, u8, s32);

/* Apply the record's render state, then load its matrix and display list. */
Gfx *func_151582C8(Gfx *output, RenderRecord151582C8 *record, s16 view) {
    s32 retained; /* Retail's four-byte local gap; no recovered use. */
    s16 environmentR, environmentG, environmentB, environmentA;
    s16 primitiveR, primitiveG, primitiveB, primitiveA;
    u8 sync = 1;

    if (record->matrixCallback != -1 &&
        D_8008AE0C[record->matrixCallback](&record->matrices[D_800BE9C0], record) == 0) {
        return output;
    }
    output = func_15142B7C(output, record->renderFlags0, record->renderFlags1);
    func_151441A4(&environmentR, &environmentG, &environmentB, &environmentA,
        record->inputColor[0], record->inputColor[1], record->inputColor[2], record->inputColor[3],
        record->directColor[0], record->directColor[1], record->directColor[2], record->directColor[3],
        255, record->environmentMode);
    func_151442FC(&primitiveR, &primitiveG, &primitiveB, &primitiveA,
        record->inputColor[0], record->inputColor[1], record->inputColor[2], record->inputColor[3],
        record->directColor[0], record->directColor[1], record->directColor[2], record->directColor[3],
        255, record->primitiveMode);
    output = func_15142C10(output, primitiveR, primitiveG, primitiveB, primitiveA, &sync);
    output = func_15142CF0(output, 0, 0, environmentR, environmentG, environmentB, environmentA, &sync);
    output = func_1513F4E4(output, record->material, &sync);
    /* Each texture index selects a pair of render-mode words. */
    output = func_15142FBC(output,
        record->textureFlags | 0x80000 | 0x400 | 0x2800 | record->textureFlags0 | record->textureFlags1,
        D_800A4AC8[record->textureIndex][0] | D_800A4AC8[record->textureIndex][1], &sync);
    if (record->flags & 2) {
        output = func_151462C8(output, record->lightingDescriptor,
            record->lightingMode, record->lightingActor, record->lightingSlot, view,
            &record->lightingPosition, (record->flags & 4) ? 1 : 0, 0);
    }
    gSPMatrix(output++, &record->matrices[D_800BE9C0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(output++, D_8008AFB8[record->displayList]);
    return output;
}

/* Build and submit the state's translated, uniformly scaled matrix. */
s32 func_1515858C(Mtx *output, UniformMatrixState1515858C *state) {
    f32 *rotation = &state->xRotation;
    f32 matrix[4][4];

    func_150A8050(matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = state->xPosition;
    matrix[3][1] = state->yPosition;
    matrix[3][2] = state->zPosition;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    guMtxF2L(matrix, output);
    return 1;
}

typedef struct {
    f32 x, y, z;
} MotionVector15158684;

typedef struct {
    MotionVector15158684 rotation;
    f32 retained0C;
    MotionVector15158684 velocity;
    MotionVector15158684 rotationRate;
    f32 verticalAcceleration;
    f32 damping;
} MotionPayload15158684;
extern f32 D_800BE9A8;

/* Apply horizontal damping per tick, then integrate position and rotation. */
s32 func_15158684(u8 *record) {
    MotionPayload15158684 *motion = (MotionPayload15158684 *)(record + 0xF8);
    MotionVector15158684 previous = motion->velocity;
    u32 remaining;
    f32 accelerationX;
    f32 accelerationZ;
    f32 halfAccelerationY;

    for (remaining = (u32)D_800BE9E4; remaining != 0; remaining--) {
        motion->velocity.x *= motion->damping;
        motion->velocity.z *= motion->damping;
    }
    motion->velocity.y += motion->verticalAcceleration * D_800BE9A4;
    accelerationX = (motion->velocity.x - previous.x) * D_800BE9A8;
    accelerationZ = (motion->velocity.z - previous.z) * D_800BE9A8;
    halfAccelerationY = 0.5f * motion->verticalAcceleration;
    *(f32 *)(record + 0x48) += (previous.x + (0.5f * accelerationX) * D_800BE9A4) * D_800BE9A4;
    *(f32 *)(record + 0x4C) += (previous.y + halfAccelerationY * D_800BE9A4) * D_800BE9A4;
    *(f32 *)(record + 0x50) += (previous.z + (0.5f * accelerationZ) * D_800BE9A4) * D_800BE9A4;
    motion->rotation.x += motion->rotationRate.x * D_800BE9A4;
    motion->rotation.y += motion->rotationRate.y * D_800BE9A4;
    motion->rotation.z += motion->rotationRate.z * D_800BE9A4;
    return 1;
}

/* Build and submit the state's translated, byte-scaled matrix. */
s32 func_15158920(Mtx *output, TranslationScaleState15158920 *state) {
    f32 scale;
    s32 pad; /* Keep the 64-byte matrix at the retail SP + 0x18. */
    MatrixOnlyWorkspace15158920 workspace = D_8008AE18;

    (void)sizeof(pad);
    scale = state->scaleByte * D_800A6070;
    workspace.values[3][0] = state->xPosition;
    workspace.values[3][1] = state->yPosition;
    workspace.values[3][2] = state->zPosition;

    workspace.values[0][0] *= scale;
    workspace.values[0][1] *= scale;
    workspace.values[0][2] *= scale;
    workspace.values[1][0] *= scale;
    workspace.values[1][1] *= scale;
    workspace.values[1][2] *= scale;
    workspace.values[2][0] *= scale;
    workspace.values[2][1] *= scale;
    workspace.values[2][2] *= scale;
    guMtxF2L(workspace.values, output);
    return 1;
}

void func_15158A20(ResourceOwner185560 *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (arg0->entries[i]) {
            func_100043B4(arg0->entries[i], 4);
        }
    }
    if (arg0->trailing != NULL) {
        func_100043B4(arg0->trailing, 4);
    }
}

s32 func_15158AA4(s32 arg0) {
    func_15158A20(arg0);
    func_15169804(arg0);
}

s32 func_15158AD0(s32 arg0) {
    func_15158A20(arg0);
    func_15169824(arg0);
}

s32 func_15158AFC(u8 *arg0) {
    Generated185560Record *self = (void *) arg0;
    s32 temp_v0 = self->timer;

    if (temp_v0 < self->limit) {
        s32 temp_v1 = temp_v0 * self->scale;

        if (temp_v1 < self->value) {
            self->value = temp_v1;
        }
    }
    return 1;
}

void func_15158B3C(Generated185560Selection *selection,
                   Generated185560SelectionPair *pair, u8 operation) {
    s32 key;

    if (operation == 0x2D) {
        if (selection->current == pair->first) {
            selection->current = pair->second;
            selection->selector = pair->second_selector;
            return;
        }
        if (selection->current != pair->second) {
            goto swapDone;
        }
        selection->current = pair->first;
        selection->selector = pair->first_selector;
    swapDone:
        return;
    }
    if (operation != 0) {
        return;
    }
    key = pair->first;
    if (selection->current != key) {
        if (selection->selector != ((u8 *) pair)[4]) {
            return;
        }
    }
    selection->current = 0;
    selection->selector = 0;
}

/* Allocate and initialize an owner-bound type-0x2E effect record. */
OwnerEffectRecord15158BD0 *func_15158BD0(u8 *owner, u8 enabled, s32 extraBytes) {
    OwnerEffectRecord15158BD0 *record;

    if (owner == NULL) {
        return NULL;
    }
    record = func_15167A68(0x2E, 0, extraBytes + 0x58, 1, 0xFF, 1);
    if (record == NULL) {
        return NULL;
    }
    record->owner = owner;
    record->ownerId = owner[0x3B];
    record->class0 = 2;
    record->class1 = 2;
    record->class2 = 2;
    record->class3 = 3;
    record->zero = 0;
    record->x = *(f32 *)(owner + 0x14);
    record->y = *(f32 *)(owner + 0x18);
    record->z = *(f32 *)(owner + 0x1C);
    /* Any nonzero input sets bit zero and leaves the other bits clear. */
    record->enabled = 0;
    if (enabled != 0) {
        record->enabled |= 1;
    }
    record->active = 1;
    record->state = 0;
    if (func_15159370(owner, &record->classification, record) == 0) {
        func_1516979C(record);
        return NULL;
    }
    record->tail = 0;
    return record;
}

s32 func_15158CD4(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x18));
    func_15169804(arg0);
}

s32 func_15158D00(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x18));
    func_15169824(arg0);
}

s32 func_15159084(u8 *, u8);
s32 func_15159120(u8 *, u8);
s32 func_15159184(u8 *, u8);
s32 func_15159230(u8 *, f32 *, u8);
s32 func_151592B8(u8 *, u8);
extern void (*D_8008AFD0[])(OwnerEffectRecord15158BD0 *);
extern s8 *D_8008B02C[];
extern u32 D_800A6200[][2];

/* Refresh classifications and dispatch rules matching old and new states.
 * Initialized classification codes keep every shift count below 32. */
void func_15158D2C(OwnerEffectRecord15158BD0 *record) {
    u32 activeClasses;
    u16 previous0 = record->class0;
    u8 previous1 = record->class1;
    u8 previous2 = record->class2;
    u8 previous3 = record->class3;
    u8 previous4 = record->zero;
    s32 index;
    u32 currentMask;
    u32 previousMask;
    s32 handler;

    record->class0 = func_15159084(record->owner, record->classification);
    if (record->class0 == 0) {
        record->class1 = func_15159120(record->owner, record->classification);
    } else {
        record->class1 = 2;
    }
    if (record->class0 == 0) {
        if (record->class1 == 0) {
            record->class2 = 1;
        } else {
            record->class2 = func_15159184(record->owner, record->classification);
        }
    } else {
        record->class2 = 0;
    }
    record->class3 = func_15159230(record->owner, &record->x, record->class3);
    record->x = *(f32 *)(record->owner + 0x14);
    record->y = *(f32 *)(record->owner + 0x18);
    record->z = *(f32 *)(record->owner + 0x1C);
    record->zero = func_151592B8(record->owner, record->classification);
    if (record->enabled & 1) {
        currentMask = (1U << record->class0) |
            (1U << (record->class1 + 3)) |
            (1U << (record->class2 + 6)) |
            (1U << (record->class3 + 9)) |
            (1U << (record->zero + 13));
        for (index = 0; index != 28; index++) {
            handler = D_8008B02C[record->classification][index];
            if (handler != -1) {
                previousMask = (1U << previous0) | (1U << (previous1 + 3)) |
                    (1U << (previous2 + 6)) | (1U << (previous3 + 9)) |
                    (1U << (previous4 + 13));
                if ((D_800A6200[index][0] | previousMask) == D_800A6200[index][0]) {
                    activeClasses = currentMask;
                    if ((D_800A6200[index][1] | activeClasses) == D_800A6200[index][1]) {
                        D_8008AFD0[handler](record);
                    }
                }
            }
        }
    }
}

void func_1519F400(u8 *selection);

/* Apply a matching selection event or exchange the two indexed choices. */
void func_15158FA4(u8 *selection, u8 *event, u8 opcode) {
    s32 first;
    s32 current;

    if (opcode == 0) {
        if ((*(s32 *)(selection + 0x18) == *(s32 *)(event + 0)) ||
            (selection[0x1C] == event[4])) {
            func_1516972C(selection);
        }
    } else if (opcode == 0x2D) {
        first = *(s32 *)(event + 0);
        current = *(s32 *)(selection + 0x18);
        if (first == current) {
            *(s32 *)(selection + 0x18) = *(s32 *)(event + 4);
            selection[0x1C] = event[9];
        } else {
            s32 second = *(s32 *)(event + 4);
            if (second != current) {
                return;
            }
            *(s32 *)(selection + 0x18) = first;
            selection[0x1C] = event[8];
        }
    } else if (opcode == 4) {
        if ((*(s32 *)(selection + 0x18) == *(s32 *)(event + 0)) ||
            (selection[0x1C] == event[4])) {
            func_1519F400(selection);
        }
    }
}

/* Classes 2 and 3 skip this test. The reference height passes immediately
 * when neither flag in mask 0x0A is set. */
s32 func_15159084(u8 *owner, u8 classification) {
    struct127 *actor = (struct127 *)owner;
    s32 flags = actor->unk184 & 0x1F;
    s32 result;

    if (classification == 2 || classification == 3) {
        result = 0;
    } else {
        if (actor->unk118 == D_800A63A0 && (flags & 0xA) == 0) {
            result = 1;
        } else if (actor->unk118 < actor->y_position || actor->unk137 != 0) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

/* Classes 2 and 3 bypass the lower height test. */
s32 func_15159120(u8 *owner, u8 classification) {
    s32 result;

    if (classification == 2 || classification == 3) {
        result = 1;
    } else if (*(f32 *)(owner + 0x180) < *(f32 *)(owner + 0x118) - 35.0f) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

extern u8 D_800C35EA;

/* For classes 2 and 3, only apply the position test in mode 1. */
s32 func_15159184(u8 *owner, u8 classification) {
    s32 result;

    if (classification == 2 || classification == 3) {
        if (D_800C35EA != 1) {
            result = 0;
        } else if (*(f32 *)(owner + 0x118) - 75.0f < *(f32 *)(owner + 0x18)) {
            result = 1;
        } else {
            result = 0;
        }
    } else if (*(f32 *)(owner + 0x118) - 75.0f < *(f32 *)(owner + 0x18)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

s32 func_15159230(u8 *owner, f32 *previousPosition, u8 previousClass) {
    s32 result;

    /* The first changed sample enters class 1. Continued motion stays in class 2. */
    if (previousPosition[0] != *(f32 *)(owner + 0x14) ||
        previousPosition[1] != *(f32 *)(owner + 0x18) ||
        previousPosition[2] != *(f32 *)(owner + 0x1C)) {
        if (previousClass == 1 || previousClass == 2) {
            result = 2;
        } else {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Prioritize the two special actor types, then flag and motion states. */
s32 func_151592B8(u8 *actor, u8 mode) {
    s32 actorType;
    s32 matched;
    u16 typeCode;
    u16 keys[1];
    u32 cursor;
    s32 result;

    if (mode == 0) {
        keys[0] = D_8008B040;
        matched = 0;
        typeCode = *(u16 *)(actor + 0x84);
        actorType = typeCode;
        cursor = (u32)((u8 *)keys + 1);
        do {
            result = (actorType == *(u8 *)cursor--);
            if (result) {
                matched = 1;
            }
        } while (!matched && cursor >= (u32)(u8 *)keys);
    } else {
        matched = 0;
    }
    if (matched) {
        result = 3;
    } else if (actor[0xAD] != 0) {
        result = 2;
    } else if (0.0f != *(f32 *)(actor + 0x28)) {
        result = 1;
    } else {
        result = 4;
    }
    return result;
}

extern u8 D_800BE616;

/* Apply each classification rule in order; later matching rules replace the output byte. */
s32 func_15159370(u8 *record, u8 *classification) {
    s32 matched = 0;

    if (D_800BE616 != 0) {
        *classification = 0;
        matched = 1;
    }
    if (record[0x3B] == 1) {
        *classification = 0;
        matched = 1;
    }
    if ((record[5] == 5) || (record[5] == 2)) {
        *classification = 1;
        matched = 1;
    }
    switch (record[4]) {
        case 8:
            *classification = 2;
            matched = 1;
            break;
        case 10:
            *classification = 3;
            matched = 1;
            break;
        case 0x29:
        case 0x2A:
            *classification = 4;
            matched = 1;
            break;
    }
    return matched;
}

s32 func_1514ECE0(void *, s16, void **);
/* SLLV masks the shift count on MIPS. Keep the same rule for portable C. */
#if defined(__sgi) && !defined(__GNUC__)
#define SELECTOR_BIT(index) (1U << (index))
#else
#define SELECTOR_BIT(index) (1U << ((u32)(index) & 31))
#endif

/* Test whether the linked selector record fits five allowed field masks.
 * -1 allows an entire field; variable shifts retain the N64 low-five-bit rule. */
s32 func_1515942C(u8 *actor, s16 first, s16 second, s16 third, s16 fourth, s16 fifth) {
    u8 *data;
    u8 *node;
    u8 matched = 0;
    u32 m0, m1, m2, m3, m4, wanted, actual;
    if (!func_1514ECE0(*(void **)(actor + 0x2F4), 0x13, (void **)&node)) return 0;
    data = *(u8 **)(node + 0x10);
    m3 = fourth == -1 ? 0x1E00 : SELECTOR_BIT(fourth + 9);
    m2 = third == -1 ? 0x1C0 : SELECTOR_BIT(third + 6);
    m1 = second == -1 ? 0x38 : SELECTOR_BIT(second + 3);
    m0 = first == -1 ? 0x07 : SELECTOR_BIT(first);
    m4 = fifth == -1 ? 0x3E000 : SELECTOR_BIT(fifth + 13);
    actual = SELECTOR_BIT(data[0x2D] + 3) | SELECTOR_BIT(data[0x2E] + 6) |
             SELECTOR_BIT(data[0x2F] + 9) | SELECTOR_BIT(data[0x30] + 13) |
             SELECTOR_BIT(data[0x2C]);
    wanted = m4 | m0 | m1 | m2 | m3;
    if ((wanted | actual) == wanted) matched = 1;
    return matched;
}

#undef SELECTOR_BIT


typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
s32 func_1514672C(struct17 *);
s32 func_15046C00(f32 *, u16, f32, HeightResult71820 *);
f32 func_150ADA68(void);
u8 func_151D8E20(void);
void func_151DBCBC(u8, f32, s16, s32, void *, u8, s32);

extern f32 D_800A63A4;
s32 func_151596BC(u8 *, u8 *);

/* Stop on floor contact and submit a secondary effect for surface state 3. */
s32 func_15159594(u8 *record, f32 *position) {
    /* Keep the status byte and point at their retail stack offsets. */
    volatile u8 result = 1;
    u8 selector;
    s32 pad40;
    f32 point[3];
    s32 pad30;

    if (func_151596BC(record, (u8 *)position)) {
        if (*(f32 *)(record + 0x5C) > 0.0f) {
            point[0] = *(f32 *)(record + 0x4C) + *(f32 *)(record + 0x40);
            point[1] = position[1];
            point[2] = *(f32 *)(record + 0x54) + *(f32 *)(record + 0x48);
            if (!func_1514672C((struct17 *)point)) {
                return 0;
            }
            if (func_15046C00(point, 0, *(f32 *)(record + 0x44), (HeightResult71820 *)(record + 0x80))) {
                point[1] = *(f32 *)(record + 0x80);
                if (record[0x9D] == 3) {
                    selector = func_151D8E20();
                    func_151DBCBC(selector, *(f32 *)(record + 0xA8) * D_800A63A4, 255,
                                  (s32)(record + 0x84), point, record[0xC], record[1]);
                }
                result = 0;
                return result;
            }
        }
    } else {
        result = 0;
    }
    return result;
}


typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    f32 center;
    u8 firstPhase, secondPhase;
    s8 firstVelocity, secondVelocity;
    f32 firstRadius, secondRadius;
    f32 maximumHeight, heightScale;
    u8 firstOffsetPhase, secondOffsetPhase;
    u8 firstOffsetVelocity, secondOffsetVelocity;
    f32 firstOffsetRadius, secondOffsetRadius, heightLimit;
} OscillationPayload151596BC;
/* Advance wrapped phases, apply oscillation and test the vertical limit. */
s32 func_151596BC(u8 *owner, u8 *workspace) {
    OscillationPayload151596BC *motion;
    f32 first, second;
    u8 eligible = 1;
    f32 amplitude;

    *(u8 *)(owner + 0xAC) += (u32)*(s8 *)(owner + 0xAE) * (u32)D_800BE9E4;
    *(u8 *)(owner + 0xAD) += (u32)*(s8 *)(owner + 0xAF) * (u32)D_800BE9E4;
    motion = (OscillationPayload151596BC *)(owner + 0xA8);
    first = func_151423D8((u8)(motion->firstPhase - 64));
    second = func_151423D8((u8)(motion->secondPhase - 64));
    *(f32 *)(owner + 0x38) = motion->center + motion->firstRadius * first;
    *(f32 *)(owner + 0x3C) = motion->center + motion->secondRadius * second;
    if (*(f32 *)(owner + 0x5C) > 0.0f) {
        if (motion->maximumHeight < *(f32 *)(owner + 0x5C)) {
            *(f32 *)(owner + 0x5C) = motion->maximumHeight;
        }
        amplitude = *(f32 *)(owner + 0x5C) * motion->heightScale;
        motion->firstOffsetPhase += (u32)motion->firstOffsetVelocity * (u32)D_800BE9E4;
        motion->secondOffsetPhase += (u32)motion->secondOffsetVelocity * (u32)D_800BE9E4;
        first = func_151423D8((u8)(motion->firstOffsetPhase - 64));
        second = func_151423D8((u8)(motion->secondOffsetPhase - 64));
        *(f32 *)(owner + 0x4C) = (motion->firstOffsetRadius * first) * amplitude;
        *(f32 *)(owner + 0x54) = (motion->secondOffsetRadius * second) * amplitude;
    }
    if (*(u32 *)(owner + 0x68) & 0x2000) {
        if (motion->heightLimit < *(f32 *)(owner + 0x44) + *(f32 *)(owner + 0x50)) {
            eligible = 0;
        }
    }
    return eligible;
}

typedef struct {
    f32 x, y, z;
} OscillationVector15159890;

typedef struct {
    u32 flags, zero04;
    u16 kind, randomSize;
    u32 zero0C, zero10;
    u8 channel[8];
    u8 alpha, style;
    s16 duration, count, zero22;
    f32 zero24, scale0, scale1;
    OscillationVector15159890 position, zeroVector, velocity;
    f32 scalar;
    u32 options, untouched5C;
    u8 variant0, variant1, variant2;
    s8 variant3;
    u8 untouched64[12];
} OscillationRequest15159890;

extern f32 D_800A63A8, D_800A63AC, D_800A63B0, D_800A63B4;
extern f32 D_800A63B8, D_800A63BC, D_800A63C0;
f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);

/* Create a randomized paired-oscillation effect and copy its 40-byte payload. */
u8 *func_15159890(OscillationVector15159890 *position,
                    OscillationVector15159890 *velocity,
                    s32 unused2, s32 unused3) {
    /* The allocator copies all 112 bytes, including the untouched request slots. */
    OscillationRequest15159890 request;
    u8 *created;
    OscillationPayload151596BC payload;

    request.style = 0x2F;
    request.kind = 0xC01;
    request.flags = 0x200005;
    request.zero04 = 0;
    request.channel[6] = 0;
    request.channel[5] = 0;
    request.channel[4] = 0;
    request.channel[3] = 0;
    request.channel[2] = 0;
    request.channel[1] = 0;
    request.channel[0] = 0;
    request.zero10 = 0;
    request.zero0C = 0;
    request.alpha = 255;
    request.zero22 = 0;
    request.zero24 = 0.0f;
    request.options = 0x3207;
    request.variant0 = 5;
    request.variant1 = 5;
    request.variant2 = 4;
    request.variant3 = -1;
    request.position = *position;
    request.zeroVector.x = 0.0f;
    request.zeroVector.y = 0.0f;
    request.zeroVector.z = 0.0f;
    payload.firstPhase = 0;
    payload.secondPhase = 0;
    payload.firstOffsetPhase = 0;
    payload.secondOffsetPhase = 0;
    payload.heightLimit = 1000.0f;
    payload.maximumHeight = 4.0f;
    payload.heightScale = 0.25f;
    request.velocity = *velocity;
    if (func_150ADA20() & 1) request.options |= 0x40;
    if (func_150ADA20() & 1) request.options |= 0x80;
    request.randomSize = (u32)func_150ADA20() % 25U + 30;
    request.duration = 30;
    request.count = 8;
    request.channel[7] = (u32)func_150ADA20() % 101U + 100;
    payload.center = request.scale0 = request.scale1 = func_150ADA68() * 20.0f + 49.0f;
    payload.firstVelocity = (u32)func_150ADA20() % 5U + 4;
    payload.secondVelocity = (u32)func_150ADA20() % 5U + 4;
    payload.firstRadius = (func_150ADA68() * 0.25f + D_800A63A8) * payload.center;
    payload.secondRadius = (func_150ADA68() * 0.25f + D_800A63AC) * payload.center;
    payload.firstOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
    payload.secondOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
    payload.firstOffsetRadius = (func_150ADA68() * D_800A63B0 + D_800A63B4) * payload.center;
    payload.secondOffsetRadius = (func_150ADA68() * D_800A63B8 + D_800A63BC) * payload.center;
    request.scalar = (func_150ADA68() * 254.0f + 108.0f) * D_800A63C0;
    created = func_151303BC(&request, 2, sizeof(payload));
    if (created != 0) {
        memcpy(created + 0xA8, &payload, sizeof(payload));
    }
    return created;
}

u8 *func_15159BB0(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *arg6) {
    OscillationVector15159890 position;
    OscillationVector15159890 velocity;

    position.x = arg0;
    position.y = arg1;
    position.z = arg2;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    return func_15159890(&position, &velocity, arg6[0xC], arg6[1]);
}


typedef struct {
    struct17 position;
    struct17 direction;
    f32 lifetime, radius;
    f32 angleX, angleY;
    f32 accumulator, baseRate, randomRate;
} RadialEmitter15159C08;

typedef struct {
    u32 flags, zero04;
    u16 kind, randomSize;
    u32 zero0C, zero10;
    u8 channel[8];
    u8 alpha, style;
    s16 duration, count, zero22;
    f32 zero24, scale0, scale1;
    struct17 position, zeroVector, velocity;
    f32 scalar;
    u32 options, untouched5C;
    u8 variant0, variant1, variant2;
    s8 variant3;
    u8 untouched64[12];
} RadialRequest15159C08;

extern u8 D_800BE9EB;
s32 func_151454BC(u8, f32, struct17 *);
f32 cosf(f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Emit randomized oscillating records while the accumulated rate exceeds one. */
void func_15159C08(struct260 *record) {
    u8 *created;
    /* Retain the request word5C and tail64..6F; the factory copies all112 bytes. */
    RadialRequest15159C08 request;
    MotionPayload1515A11C payload;
    f32 angle, radius, x, z, speed, reciprocalSpeed;
    f32 matrix[4][4];
    RadialEmitter15159C08 *emitter = (RadialEmitter15159C08 *)((u8 *)record + 0x28);
    f32 circle, lifetime, duration;

    if (!func_151454BC(D_800BE9EB, 3000.0f, &emitter->position)) return;
    emitter->accumulator += (emitter->baseRate + func_150ADA68() * emitter->randomRate) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        request.style = 0x2F;
        request.kind = 0xC01;
        request.flags = 0x200005;
        request.zero04 = 0;
        request.channel[6] = 0;
        request.channel[5] = 0;
        request.channel[4] = 0;
        request.channel[3] = 0;
        request.channel[2] = 0;
        request.channel[1] = 0;
        request.channel[0] = 0;
        request.zero10 = 0;
        request.zero0C = 0;
        request.alpha = 255;
        request.zero22 = 0;
        request.zero24 = 0.0f;
        request.options = 0x1205;
        request.variant0 = 5;
        request.variant1 = 5;
        request.variant2 = 12;
        request.variant3 = -1;
        request.position = emitter->position;
        request.zeroVector.unk0 = 0.0f;
        request.zeroVector.unk4 = 0.0f;
        request.zeroVector.unk8 = 0.0f;
        payload.firstPhase = 0;
        payload.secondPhase = 0;
        request.scalar = 0.0f;
        /* Snapshot the full-circle constant once for this emission drain. */
        circle = 6.283185482f;
        do {
            angle = func_150ADA68() * circle;
            radius = func_150ADA68() * emitter->radius;
            x = sinf(angle) * radius;
            z = cosf(angle) * radius;
            func_150A8050(matrix, emitter->angleX, emitter->angleY, 0.0f);
            func_150A7960(matrix, x, 0.0f, z, &payload.scale[0], &payload.scale[1], &payload.scale[2]);
            payload.phase = func_150ADA68() * circle;
            payload.rate = (func_150ADA68() * 320.0f + -160.0f) * 0.001000000047f;
            speed = (func_150ADA68() * 161.0f + 446.0f) * 0.009999999776f;
            reciprocalSpeed = 1.0f / speed;
            lifetime = emitter->lifetime * reciprocalSpeed;
            duration = ((func_150ADA68() * 6596.0f + 2402.0f) * 0.1000000015f) * reciprocalSpeed;
            request.velocity.unk0 = emitter->direction.unk0 * speed;
            request.velocity.unk4 = emitter->direction.unk4 * speed;
            request.velocity.unk8 = emitter->direction.unk8 * speed;
            if (lifetime > 500.0f) request.randomSize = 500;
            else request.randomSize = (s16)(duration * 0.5f + lifetime);
            request.duration = (s16)duration;
            request.count = 255 / request.duration;
            request.options &= ~0xC0U;
            if (func_150ADA20() & 1) request.options |= 0x40;
            if (func_150ADA20() & 1) request.options |= 0x80;
            request.channel[7] = (u32)func_150ADA20() % 51U + 124;
            payload.center = request.scale0 = request.scale1 = func_150ADA68() * 100.0f + 240.0f;
            payload.firstVelocity = (u32)func_150ADA20() % 5U + 4;
            payload.secondVelocity = (u32)func_150ADA20() % 5U + 4;
            payload.firstRadius = (func_150ADA68() * 0.25f + 0.150000006f) * payload.center;
            payload.secondRadius = (func_150ADA68() * 0.25f + 0.150000006f) * payload.center;
            created = func_151303BC(&request, 2, sizeof(payload));
            if (created != 0) memcpy(created + 0xA8, &payload, sizeof(payload));
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}

/* Advance two byte oscillators and the shared floating scale phase. */
s32 func_1515A11C(u8 *owner, u8 *workspace) {
    MotionPayload1515A11C *motion;
    f32 first;
    f32 second;

    owner[0xAC] += (u32)(s32)*(s8 *)(owner + 0xAE) * (u32)D_800BE9E4;
    owner[0xAD] += (u32)(s32)*(s8 *)(owner + 0xAF) * (u32)D_800BE9E4;
    motion = (MotionPayload1515A11C *)(owner + 0xA8);
    first = func_151423D8((u8)(motion->firstPhase - 64));
    second = func_151423D8((u8)(motion->secondPhase - 64));
    *(f32 *)(owner + 0x38) = motion->center + motion->firstRadius * first;
    *(f32 *)(owner + 0x3C) = motion->center + motion->secondRadius * second;
    {
        f32 scale;
        motion->phase += motion->rate * D_800BE9A4;
        motion->phase = func_15144B68(motion->phase);
        scale = sinf(motion->phase);
        *(f32 *)(owner + 0x4C) = motion->scale[0] * scale;
        *(f32 *)(owner + 0x50) = motion->scale[1] * scale;
        *(f32 *)(owner + 0x54) = motion->scale[2] * scale;
        return 1;
    }
}

typedef struct {
    u32 flags, secondaryFlags;
    u16 kind, randomSize;
    u32 zero0C, zero10;
    u8 channel[8];
    u8 alpha, style;
    s16 duration, count, control22;
    f32 intensity, scale0, scale1;
    OscillationVector15159890 position, zeroVector, velocity;
    f32 scalar;
    u32 options, retained5C;
    u8 variant0, variant1, variant2;
    s8 variant3, variant4;
    u8 variant5, retained66[10];
} PairedEmitterRequest1515AB88;

typedef struct {
    f32 center;
    u8 firstPhase, secondPhase;
    s8 firstVelocity, secondVelocity;
    f32 firstRadius, secondRadius;
    u8 xPhase, zPhase, xVelocity, zVelocity;
    f32 xRadius, zRadius, decay, rate;
} PhaseMotion1515A60C;

void *func_15130280(void *, u8, void *, s32, u8, s32);
extern f32 D_800A63E4, D_800A63E8, D_800A63EC, D_800A63F0;
extern f32 D_800A63F4, D_800A63F8, D_800A63FC, D_800A6400, D_800A6404;

/* Initialize a phase-driven particle. Only vertical motion needs a floor query. */
u8 *func_1515A238(OscillationVector15159890 *position, OscillationVector15159890 *velocity,
                  f32 gravity, f32 decay, HeightResult71820 *surface, f32 size,
                  s16 lifetime, u8 intensity, u8 checkContact, u8 slot, s32 context) {
    u8 *created;
    /* The allocator copies the full request, including the untouched slots. */
    PairedEmitterRequest1515AB88 request;
    PhaseMotion1515A60C motion;
    HeightResult71820 floor;
    u32 secondOption, firstOption;

    request.style = 0x2F;
    request.kind = 0x2203;
    request.flags = 0x200005;
    request.secondaryFlags = 0;
    request.channel[6] = 0;
    request.channel[5] = 0;
    request.channel[4] = 0;
    request.channel[3] = 0;
    request.channel[2] = 0;
    request.channel[1] = 0;
    request.channel[0] = 0;
    request.zero10 = 0;
    request.zero0C = 0;
    request.alpha = 255;
    request.control22 = 0;
    request.intensity = 0.0f;
    /* Keep each random draw in the original order. */
    firstOption = (func_150ADA20() & 1) ? 0x40 : 0;
    secondOption = (func_150ADA20() & 1) ? 0x80 : 0;
    request.options = secondOption | 0x1007 | firstOption | 0x4000 | 0x8000;
    request.variant0 = 6;
    request.variant1 = 8;
    if (checkContact) {
        request.variant2 = 21;
    } else {
        request.variant2 = 20;
    }
    request.variant3 = -1;
    request.variant4 = -1;
    request.position = *position;
    request.zeroVector.x = 0.0f;
    request.zeroVector.y = 0.0f;
    request.zeroVector.z = 0.0f;
    request.duration = 1;
    request.count = 255;
    motion.center = size;
    request.scale0 = size;
    request.scale1 = size;
    motion.firstPhase = (u32)func_150ADA20() % 256U;
    motion.secondPhase = (u32)func_150ADA20() % 256U;
    motion.firstVelocity = (u32)func_150ADA20() % 5U + 4;
    motion.secondVelocity = (u32)func_150ADA20() % 5U + 4;
    motion.firstRadius = (func_150ADA68() * 0.25f + D_800A63E4) * motion.center;
    motion.secondRadius = (func_150ADA68() * 0.25f + D_800A63E8) * motion.center;
    motion.xPhase = 0;
    motion.zPhase = 0;
    motion.xVelocity = (u32)func_150ADA20() % 5U + 4;
    motion.zVelocity = (u32)func_150ADA20() % 5U + 4;
    motion.xRadius = (func_150ADA68() * D_800A63EC + D_800A63F0) * motion.center;
    motion.zRadius = (func_150ADA68() * D_800A63F4 + D_800A63F8) * motion.center;
    request.velocity = *velocity;
    request.randomSize = lifetime;
    request.channel[7] = intensity;
    request.scalar = gravity;
    motion.decay = decay;
    request.variant5 = 0;
    if (velocity->x || velocity->z) {
        motion.rate = D_800A63FC;
    } else {
        if (surface != NULL) {
            floor = *surface;
        } else {
            floor.flags = 0;
        }
        if (func_1514672C((struct17 *)position)) {
            if (func_15046C00((f32 *)position, 0, 19500.0f, &floor)) {
                motion.rate = floor.height;
                surface = &floor;
            } else {
                motion.rate = D_800A6400;
            }
        } else {
            motion.rate = D_800A6404;
        }
    }
    created = func_15130280(&request, 2, surface, sizeof(motion), slot, context);
    if (created != NULL) {
        memcpy(created + 0xA8, &motion, sizeof(motion));
    }
    return created;
}

/* Sample all four phases before advancing them and decaying velocity per tick. */
s32 func_1515A60C(u8 *record, f32 *position) {
    PhaseMotion1515A60C *motion = (PhaseMotion1515A60C *)(record + 0xA8);
    s32 ticks;

    *(f32 *)(record + 0x38) = func_151423D8((u8)(motion->firstPhase - 64)) * motion->firstRadius + motion->center;
    *(f32 *)(record + 0x3C) = func_151423D8((u8)(motion->secondPhase - 64)) * motion->secondRadius + motion->center;
    *(f32 *)(record + 0x4C) = func_151423D8((u8)(motion->xPhase - 64)) * motion->xRadius;
    *(f32 *)(record + 0x54) = func_151423D8((u8)(motion->zPhase - 64)) * motion->zRadius;
    motion->firstPhase += (u32)motion->firstVelocity * (u32)D_800BE9E4;
    motion->secondPhase += (u32)motion->secondVelocity * (u32)D_800BE9E4;
    motion->xPhase += (u32)motion->xVelocity * (u32)D_800BE9E4;
    motion->zPhase += (u32)motion->zVelocity * (u32)D_800BE9E4;
    for (ticks = D_800BE9E4; ticks > 0; ticks--) {
        *(f32 *)(record + 0x58) *= motion->decay;
        *(f32 *)(record + 0x5C) *= motion->decay;
        *(f32 *)(record + 0x60) *= motion->decay;
    }
    return 1;
}

extern f32 D_800A6408, D_800A640C, D_800A6410;

/* Query the effect's floor and optionally submit its contact effect. */
s32 func_1515A78C(u8 *record, f32 *position) {
    u8 result = 1;
    f32 point[3];
    PhaseMotion1515A60C *motion;
    u8 selector;
    f32 rate;

    func_1515A60C(record, position);
    if (*(f32 *)(record + 0x5C) < 0.0f) return 1;
    point[0] = *(f32 *)(record + 0x4C) + *(f32 *)(record + 0x40);
    point[1] = position[1];
    point[2] = *(f32 *)(record + 0x54) + *(f32 *)(record + 0x48);
    motion = (PhaseMotion1515A60C *)(record + 0xA8);
    rate = motion->rate;
    if (rate == D_800A6408) {
        if (!func_1514672C((struct17 *)point)) return 0;
        if (func_15046C00(point, 0, *(f32 *)(record + 0x44),
                (HeightResult71820 *)(record + 0x80))) {
            point[1] = *(f32 *)(record + 0x80);
            result = 0;
        }
    } else if (rate <= *(f32 *)(record + 0x44)) {
        point[1] = rate;
        result = 0;
    }
    if (result == 0 && func_150ADA68() < D_800A640C && record[0x9D] == 3) {
        selector = func_151D8E20();
        func_151DBCBC(selector, motion->center * D_800A6410, record[0x2B],
            (s32)(record + 0x84), point, record[0xC], record[1]);
    }
    return result;
}


/* Leave the caller's output untouched when the selector record is absent. */
s32 func_1515A920(u8 *actor, u8 **output) {
    void *node;
    u8 *data;

    if (!func_1514ECE0(*(void **)(actor + 0x2F4), 0x13, &node)) {
        return 0;
    }
    data = *(u8 **)((u8 *)node + 0x10);
    *output = data + 0x34;
    return 1;
}

typedef struct {u8 bytes[4];} TableSpawnHeader1515A974;
typedef struct {f32 values[10];} TableSpawnValues1515A974;
typedef struct {
    TableSpawnHeader1515A974 header;
    TableSpawnValues1515A974 values;
} TableSpawnPayload1515A974;
typedef struct {
    f32 primary, secondary;
    TableSpawnPayload1515A974 payload;
} TableSpawnEntry1515A974;
typedef struct {
    u8 kind;
    u8 reserved01[3];
    u8 *owner;
    f32 primary, secondary;
    f32 zero[5];
    u8 enabled;
    s8 mode;
    u8 flags;
} TableSpawnRequest1515A974;
extern TableSpawnEntry1515A974 D_800A636C[];
u8 *func_151A8B20(TableSpawnRequest1515A974 *, s16, s32, u8, s32);
/* Create the selected table effect and attach its retained payload. */
void func_1515A974(u8 * volatile owner, s32 unused) {
    TableSpawnRequest1515A974 request;
    u8 *created;
    TableSpawnEntry1515A974 *entry;
    TableSpawnPayload1515A974 payload;
    u8 index = owner[0x1F];

    if ((s32)index <= 0) {
        request.kind = 0x0F;
        request.owner = owner;
        entry = &D_800A636C[index];
        request.primary = entry->primary;
        request.secondary = entry->secondary;
        request.enabled = 0;
        request.mode = -1;
        request.flags = 2;
        request.zero[0] = 0.0f;
        request.zero[1] = 0.0f;
        request.zero[2] = 0.0f;
        request.zero[3] = 0.0f;
        request.zero[4] = 0.0f;
        payload.header = entry->payload.header;
        payload.values = entry->payload.values;
        created = func_151A8B20(&request, -1, 0x2C, 0xFF, 0);
        if (created != NULL) {
            memcpy(created + 0x80, &payload, sizeof(payload));
        }
    }
}

/* Submit the position and retained owner state with a randomized lifetime. */
void func_1515AA84(u8 * volatile owner,
        PayloadVector1515AA84 *position, f32 scalar, s32 unused3) {
    ExtendedRandomPayload1515AA84 payload;
    u8 *ownerAfter;
    LifetimeRange1515AA84 *range;
    u32 random;
    u8 * record;
    u16 lifetime;

    payload.zero = 0.0f;
    payload.position = *position;
    payload.scalar = scalar;
    payload.ownerState = *(OwnerState1515AA84 *)(owner + 0x84);
    random = func_150ADA20();
    ownerAfter = owner;
    range = (LifetimeRange1515AA84 *)(ownerAfter + 0x80);
    lifetime = random % (range->rangeMinusOne + 1U) + range->minimum;
    record = (u8 *)func_15149130((s16)lifetime,
        -1, 0x3F, -1, 1, 0, (void *)0x3C,
        ownerAfter[0xC], ownerAfter[1]);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &payload, sizeof(payload));
    }
}

typedef struct {
    f32 accumulator;
    OscillationVector15159890 position;
    f32 heightLimit, baseRate, randomRate;
    f32 centerBase, centerRange, scalarBase, scalarRange;
    f32 maximumHeight, heightScale;
    u8 minimumChannel, channelRange, color[3];
} PairedEmitter1515AB88;

extern f32 D_800A6414, D_800A6418, D_800A641C;

/* Drain the accumulated rate into randomized paired oscillation records. */
void func_1515AB88(struct260 *record) {
    PairedEmitter1515AB88 *emitter = (PairedEmitter1515AB88 *)((u8 *)record + 0x28);

    emitter->accumulator += (emitter->baseRate + func_150ADA68() * emitter->randomRate) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        struct {
            OscillationPayload151596BC payload;
            PairedEmitterRequest1515AB88 request;
        } workspace;
        u8 *created;
        u32 firstOption, secondOption;

        workspace.payload.firstPhase = 0;
        workspace.payload.secondPhase = 0;
        workspace.payload.firstOffsetPhase = 0;
        workspace.payload.secondOffsetPhase = 0;
        workspace.payload.maximumHeight = emitter->maximumHeight;
        workspace.payload.heightScale = emitter->heightScale;
        workspace.payload.heightLimit = emitter->heightLimit;
        workspace.request.style = 0x2F;
        workspace.request.kind = 0x4403;
        workspace.request.flags = 0x200005;
        workspace.request.secondaryFlags = 0x9F0600;
        workspace.request.randomSize = 300;
        workspace.request.zero0C = 0;
        workspace.request.zero10 = 0;
        workspace.request.channel[4] = 255;
        workspace.request.channel[5] = 255;
        workspace.request.channel[6] = 255;
        workspace.request.channel[3] = 255;
        workspace.request.channel[0] = emitter->color[0];
        workspace.request.channel[1] = emitter->color[1];
        workspace.request.channel[2] = emitter->color[2];
        workspace.request.alpha = 255;
        workspace.request.position = emitter->position;
        workspace.request.velocity.x = 0.0f;
        workspace.request.velocity.y = 0.0f;
        workspace.request.velocity.z = 0.0f;
        workspace.request.duration = 1;
        workspace.request.count = 255;
        workspace.request.control22 = 1;
        workspace.request.intensity = 1.0f;
        workspace.request.variant0 = 6;
        workspace.request.variant1 = 9;
        workspace.request.variant2 = 4;
        workspace.request.variant3 = -1;
        workspace.request.variant4 = -1;
        workspace.request.variant5 = 0;
        workspace.request.zeroVector.x = 0.0f;
        workspace.request.zeroVector.y = 0.0f;
        workspace.request.zeroVector.z = 0.0f;
        do {
            workspace.payload.firstVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.secondVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.center = workspace.request.scale0 = workspace.request.scale1 = func_150ADA68() * emitter->centerRange + emitter->centerBase;
            workspace.payload.firstRadius = (func_150ADA68() * 0.25f + 0.150000006f) * workspace.payload.center;
            workspace.payload.secondRadius = (func_150ADA68() * 0.25f + 0.150000006f) * workspace.payload.center;
            workspace.payload.firstOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.secondOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.firstOffsetRadius = (func_150ADA68() * 0.1000000015f + 0.07999999821f) * workspace.payload.center;
            workspace.payload.secondOffsetRadius = (func_150ADA68() * 0.1000000015f + 0.07999999821f) * workspace.payload.center;
            workspace.request.scalar = func_150ADA68() * emitter->scalarRange + emitter->scalarBase;
            workspace.request.channel[7] = (u32)func_150ADA20() % (emitter->channelRange + 1U) + emitter->minimumChannel;
            firstOption = (func_150ADA20() & 1) ? 0x40 : 0;
            secondOption = (func_150ADA20() & 1) ? 0x80 : 0;
            /* Keep the fixed option bits separate from the two random choices. */
            workspace.request.options = secondOption | 6 | firstOption | 0x1000 | 0x2000 | 0x4000 | 0x8000;
            created = func_15130280(&workspace.request, 2, 0, sizeof(workspace.payload), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (created != 0) memcpy(created + 0xA8, &workspace.payload, sizeof(workspace.payload));
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}
