#include <ultra64.h>
#include "structs.h"

void func_15149514(s32 owner, u8 event, s32 target, s32 identity, s32 object);
void func_1516972C(struct102 *object);

typedef struct {
    f32 x, y, z;
} RingPosition151D792C;

extern f32 D_800BE9A4;
void func_151D8718(f32 *, f32 *, f32);

s32 func_151D792C(u8 *owner);

typedef struct {
    f32 x, y, z;
} SamplingPosition151D7A38;

typedef struct {
    u8 *actor;
    SamplingPosition151D7A38 position;
    f32 time;
    f32 progress;
} SamplingPayload151D7A38;


s32 func_151D7A38(u8 *owner);

typedef struct {
    f32 x, y, z;
} AttachmentPosition151D7830;

typedef struct {
    AttachmentPosition151D7830 position;
    u16 duration;
    u16 flags;
    s32 kind;
    u8 mode;
    u8 count;
    s32 value;
} AttachmentRequest151D7830;

typedef struct {
    u8 *owner;
    AttachmentPosition151D7830 position;
    AttachmentPosition151D7830 velocity;
} AttachmentPayload151D7830;

u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);

void func_151D7830(u8 *owner);

extern f32 D_800AB2DC, D_800AB2E0, D_800AB2E4, D_800AB2E8;
f32 func_15143E64(f32 *vector);
f32 func_15144528(f32 value, f32 upper, f32 lower);

typedef struct { f32 x, y, z; } RibbonPosition151D80C4;
typedef struct {
    RibbonPosition151D80C4 position;
    f32 velocity, length;
    u8 alpha, padding[3];
    f32 phase;
} RibbonRecord151D80C4;
extern u8 D_80090CD4[];
extern u32 D_800D2C9C, D_800A4AC8[];
extern f32 D_800DD1E8[], D_800DD1D8[];
void func_151D5D60(void *slots, s16 view, s32 size, Vtx **cursor, u8 *fresh);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

typedef struct { f32 x, y, z; } CallbackPosition151D7264;
typedef struct {
    u8 *attached;
    u8 selector, flags, padding[2];
    CallbackPosition151D7264 position;
    f32 threshold;
} CallbackRecord151D7264;
typedef struct { u8 padding[0x28]; CallbackRecord151D7264 record; } CallbackOwner151D7264;
extern s32 (*D_8008FCA0[])(u8 *);

extern f32 D_800AB280[][3];
extern u8 D_800AB2D4[];
extern s32 (*D_8008FCA8[])(u8 *);
void func_15143134(f32 *, f32 *, u8 *);

void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);

/* Non-matching placeholders for the text-only asm slice asm/204660.s. */

void func_151D77C8(u8 *owner);
void *memcpy(void *dst, const void *src, unsigned int len);

extern void (*D_8008FCA4[])(u8 *, s32, u8);
extern f32 D_800AB2EC;
extern f32 D_800AB2F0;

u8 *func_151D71B0(s16 duration, u8 active, u8 selector, f32 threshold,
    s32 extraBytes, u8 slot, s32 context) {
    u8 *created;
    CallbackRecord151D7264 record;

    record.attached = NULL;
    record.selector = selector;
    record.flags = 0;
    record.position.x = 0.0f;
    record.position.y = 0.0f;
    record.position.z = 0.0f;
    record.threshold = threshold;
    created = func_15149130(duration, -1, 0x42, -1, active, 0x36,
        extraBytes + sizeof(record), slot, context);
    if (created != NULL) {
        memcpy(created + 0x28, &record, sizeof(record));
    }
    return created;
}

void func_151D7264(u8 *owner) {
    CallbackRecord151D7264 *record = &((CallbackOwner151D7264 *)owner)->record;
    CallbackPosition151D7264 previous;
    u8 priorFlag;
    CallbackPosition151D7264 delta;

    /* The callback can replace the position and change the validity bit. */
    previous = record->position;
    priorFlag = record->flags & 1;
    if (!D_8008FCA0[record->selector](owner)) {
        *(s16 *)(owner + 0xE) = -1;
        owner[0xD] |= 1;
    } else if (record->flags & 1) {
        if (priorFlag) {
            delta.x = record->position.x - previous.x;
            delta.y = record->position.y - previous.y;
            delta.z = record->position.z - previous.z;
            if (func_15143E64((f32 *)&delta) < record->threshold) {
                if (record->attached == NULL) {
                    func_151D7830(owner);
                }
            } else {
                func_151D77C8(owner);
            }
        } else {
            func_151D77C8(owner);
        }
    } else {
        func_151D77C8(owner);
    }
}

void func_151D73A8(u8 *arg0, s32 arg1, u8 arg2) {
    void (* volatile *table)(u8 *, s32, u8) = D_8008FCA4;

    if (table[*(volatile u8 *)(arg0 + 0x2C)] != 0) {
        table[*(volatile u8 *)(arg0 + 0x2C)](arg0, arg1, arg2);
    }
}

void func_151D7404(u8 *arg0) {
    func_151D77C8(arg0);
}

s32 func_151D7424(s32 arg0) {
    func_151D7404(arg0);
    func_1514933C(arg0);
}

s32 func_151D7450(s32 arg0) {
    func_151D7404(arg0);
    func_15149368(arg0);
}

s32 func_151D747C(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151494E0(&temp, 0x3D);
}

void func_151D74B0(u8 *arg0, u8 arg1, s8 arg2, u8 arg3, s32 arg4) {
    struct { u8 *word0; u8 byte0; u8 byte1; s8 byte2; } rec;
    u8 *temp_v0;

    rec.word0 = arg0;
    rec.byte0 = arg0[0x3B];
    rec.byte1 = arg1;
    rec.byte2 = arg2;
    temp_v0 = func_151D71B0(0x12C, 0, 0, 12.0f, 8, arg3, arg4);
    if (temp_v0 != 0) {
        memcpy((u8 *)(temp_v0 + 0x40), &rec, 8);
    }
}

void func_151D7538(u8 *object, s32 owner, volatile u8 event) {
    u8 *target = object + 0x40;

    if (event == 0x3D) {
        /* Index the argument slot to reload the packet address. A word match skips the ID read. */
        if (*(s32 *)target == *(s32 *)owner || target[4] == ((u8 *)(&owner)[0])[4]) {
            func_1516972C((struct102 *)object);
        }
    } else {
        func_15149514(owner, event, (s32)target, (s32)(target + 4), (s32)object);
    }
}

s32 func_151D75C4(u8 *owner) {
    typedef struct {
        u8 *actor;
        u8 identity;
        u8 joint;
        s8 callback;
    } JointBinding;
    typedef struct {
        u8 reserved[5];
        u8 flags;
        u8 padding[2];
        f32 position[3];
    } JointRecord;
    u8 *actor;
    JointBinding *binding;
    JointRecord *record = (JointRecord *)(owner + 0x28);

    binding = (JointBinding *)(owner + 0x40);
    actor = binding->actor;
    if (!*(s32 *)actor || binding->identity != actor[0x3B]) {
        return 0;
    }
    if (*(u8 **)(actor + 0x1D4) == NULL) {
        record->flags &= ~1;
        return 1;
    }
    if (*(u8 **)(actor + 0x31C) != NULL &&
        (*(u8 **)(actor + 0x31C))[0x197] && *(u8 **)(actor + 0x318) != NULL) {
        record->flags &= ~1;
        return 1;
    }
    if (actor[7] != 0xFF) {
        record->flags &= ~1;
        return 1;
    }

    func_15143134(D_800AB280[binding->joint], record->position,
                  *(u8 **)(actor + 0x1D4) + D_800AB2D4[binding->joint] * 0x40);
    /* The transform may change both the flags and the signed callback selector. */
    record->flags |= 1;
    if (binding->callback != -1) {
        return D_8008FCA8[binding->callback](owner);
    }
    return 1;
}

s32 func_151D7724(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x40);
    u8 *temp_v1 = arg0 + 0x28;

    if ((*(s32 *)(temp_v0 + 0x94) & 2) != 0 || *(u16 *)(temp_v0 + 0x84) == 4 ||
        *(u16 *)(temp_v0 + 0x84) == 0xA || *(u16 *)(temp_v0 + 0x84) == 0xC) {
        temp_v1[5] &= 0xFFFE;
    }
    return 1;
}

s32 func_151D7770(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x40);
    u8 *temp_v1 = arg0 + 0x28;

    if (*(u16 *) (temp_v0 + 0x84) == 0) {
        temp_v1[5] &= 0xFFFE;
    }
    return 1;
}

s32 func_151D779C(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x40);
    u8 *temp_v1 = arg0 + 0x28;

    if (temp_v0[0xAD] != 0) {
        temp_v1[5] &= 0xFFFE;
    }
    return 1;
}

void func_151D77C8(u8 *owner) {
    u8 **slot = (u8 **)(owner + 0x28);
    s32 *nested;

    if (*slot != NULL) {
        nested = *(s32 **)(*slot + 0x98);
        (*slot)[0x30] = 0;
        *(u16 *)(*slot + 0x1E) &= 0xFFFD;
        *(u16 *)(*slot + 0x1E) |= 8;
        *(u16 *)(*slot + 0x1E) |= 1;
        *(u16 *)(*slot + 0x1C) = 20;
        *nested = 0;
        *slot = NULL;
    }
}

void func_151D7830(u8 *owner) {
    u8 *record;
    AttachmentPayload151D7830 payload;
    AttachmentRequest151D7830 request;
    AttachmentPosition151D7830 *position;

    position = (AttachmentPosition151D7830 *)(owner + 0x30);
    payload.owner = owner;
    payload.position = *position;
    payload.velocity.x = 0.0f;
    payload.velocity.y = 0.0f;
    payload.velocity.z = 0.0f;
    request.count = 25;
    request.position = *position;
    request.duration = 300;
    request.flags = 0x76;
    request.kind = 0x12;
    request.mode = 4;
    request.value = 0;
    record = func_15147A80(&request, 0x20, sizeof(payload), 0xD, 0x10, 0x10, 0, 0, NULL, owner[0xC], owner[1]);
    if (record != NULL) {
        memcpy(*(void **)(record + 0x98), &payload, sizeof(payload));
        *(u8 **)(owner + 0x28) = record;
    }
}

s32 func_151D792C(u8 *owner) {
    typedef struct {
        RingPosition151D792C position;
        f32 velocity;
        u8 remaining[12];
    } RingRecord151D792C;
    s32 state;
    RingRecord151D792C *records;

    state = *(s8 *)(owner + 0x2C);
    records = *(RingRecord151D792C **)(owner + 0x94);
    if (state < 2 && (*(u16 *)(owner + 0x1E) & 8)) {
        return 0;
    }

    /* Walk backward from the next free slot, checking the live tail after each update. */
    {
        s32 cursor = *(s8 *)(owner + 0x2E);
        while (cursor != *(s8 *)(owner + 0x2D)) {
            cursor--;
            if (cursor < 0) {
                cursor = owner[0x25] - 1;
            }
            func_151D8718((f32 *)&records[cursor].position,
                          &records[cursor].velocity, D_800BE9A4);
        }
    }
    if (*(s8 *)(owner + 0x2C) > 0) {
        *(RingPosition151D792C *)(owner + 0x54) = records[*(s8 *)(owner + 0x2D)].position;
    } else {
        *(f32 *)(owner + 0x54) = 0.0f;
        *(f32 *)(owner + 0x58) = 0.0f;
        *(f32 *)(owner + 0x5C) = 0.0f;
    }
    return 1;
}

s32 func_151D7A38(u8 *owner) {
    SamplingPayload151D7A38 *payload;
    u8 *records;
    SamplingPosition151D7A38 current;
    f32 xDelta;
    f32 yDelta;
    f32 zDelta;
    f32 fraction;
    f32 time;
    f32 timeStep;
    f32 xStep;
    f32 yStep;
    SamplingPosition151D7A38 point;
    f32 zStep;
    u8 *actor;
    SamplingPosition151D7A38 *previous;

    payload = *(SamplingPayload151D7A38 **)(owner + 0x98);
    records = *(u8 **)(owner + 0x94);
    actor = payload->actor;
    if ((actor[0x2D] & 1) == 0) {
        return 0;
    }
    current = *(SamplingPosition151D7A38 *)(actor + 0x30);
    *(SamplingPosition151D7A38 *)(owner + 0x10) = current;
    payload->progress += 0.25f * D_800BE9A4;
    if (payload->progress > 1.0f) {
        fraction = 1.0f / payload->progress;
        previous = &payload->position;
        time = payload->time + D_800BE9A4;
        point = *previous;
        xDelta = current.x - previous->x;
        yDelta = current.y - previous->y;
        zDelta = current.z - previous->z;
        timeStep = time * fraction;
        xStep = xDelta * fraction;
        yStep = yDelta * fraction;
        zStep = zDelta * fraction;
        do {
            /* The update helper may move the tail before the next sample. */
            u8 *record = records + *(s8 *)(owner + 0x2E) * 0x1C;
            *(SamplingPosition151D7A38 *)record = point;
            *(f32 *)(record + 0xC) = 0.0f;
            *(f32 *)(record + 0x10) = 0.0f;
            record[0x14] = 0;
            *(f32 *)(record + 0x18) = 0.0f;
            func_151D8718((f32 *)record, (f32 *)(record + 0xC), time);
            owner[0x2E] = *(s8 *)(owner + 0x2E) + 1;
            time -= timeStep;
            if (owner[0x25] == *(s8 *)(owner + 0x2E)) {
                owner[0x2E] = 0;
            }
            owner[0x2C] = *(s8 *)(owner + 0x2C) + 1;
            if (*(s8 *)(owner + 0x2D) == *(s8 *)(owner + 0x2E)) {
                owner[0x2D] = *(s8 *)(owner + 0x2D) + 1;
                if (*(s8 *)(owner + 0x2D) == owner[0x25]) {
                    owner[0x2D] = 0;
                }
                owner[0x2C] = *(s8 *)(owner + 0x2C) - 1;
            }
            point.x += xStep;
            point.y += yStep;
            point.z += zStep;
            payload->progress -= 1.0f;
        } while (payload->progress > 1.0f);
        *previous = point;
        payload->time = time;
    }
    return 1;
}

/* Trim the actor trail to 80 units, update its phase and fade the tail. */
s32 func_151D7CD0(u8 *owner) {
    f32 *payload;
    u8 *records;
    f32 total;
    f32 *previous;
    f32 remainingFraction;
    f32 vector[3];
    f32 alpha;
    f32 zTrim;
    f32 excess;
    f32 reciprocal;
    f32 length;
    f32 fraction;
    f32 start;
    f32 width;
    f32 inverse;

    payload = *(f32 **)(owner + 0x98);
    records = *(u8 **)(owner + 0x94);
    if (*(s8 *)(owner + 0x2C) >= 2) {
        s32 index;
        f32 *record;

        total = 0.0f;
        index = *(s8 *)(owner + 0x2E);
        if (*(u16 *)(owner + 0x1E) & 2) {
            previous = (f32 *)(owner + 0x10);
        } else {
            index--;
            if (index < 0) {
                index = owner[0x25] - 1;
            }
            previous = (f32 *)(records + index * 0x1C);
        }
        do {
            index--;
            if (index < 0) {
                index = owner[0x25] - 1;
            }
            record = (f32 *)(records + index * 0x1C);
            vector[0] = record[0] - previous[0];
            vector[1] = record[1] - previous[1];
            vector[2] = record[2] - previous[2];
            fraction = func_15143E64(vector);
            total += fraction;
            record[4] = fraction;
            if (total > 80.0f) {
                length = record[4];
                if (length) {
                    reciprocal = 1.0f / length;
                    excess = total - 80.0f;
                    fraction = excess * reciprocal;
                    record[0] -= vector[0] * fraction;
                    record[1] -= vector[1] * fraction;
                    zTrim = vector[2] * fraction;
                    record[2] -= zTrim;
                    remainingFraction = 1.0f - fraction;
                    record[4] = length * remainingFraction;
                }
                total = 80.0f;
                while (index != *(s8 *)(owner + 0x2D)) {
                    owner[0x2D] = *(s8 *)(owner + 0x2D) + 1;
                    if (*(s8 *)(owner + 0x2D) == owner[0x25]) {
                        owner[0x2D] = 0;
                    }
                    owner[0x2C] = *(s8 *)(owner + 0x2C) - 1;
                }
            }
            previous = record;
        } while (index != *(s8 *)(owner + 0x2D));
    }
    if (*(s8 *)(owner + 0x2C) >= 2) {
        s32 index;
        f32 *record;
        f32 distance;

        payload[6] += -41.0f * D_800BE9A4;
        payload[6] = func_15144528(payload[6], D_800AB2DC, -16384.0f);
        distance = 0.0f;
        index = *(s8 *)(owner + 0x2E);
        do {
            index--;
            if (index < 0) {
                index = owner[0x25] - 1;
            }
            record = (f32 *)(records + index * 0x1C);
            distance += record[4];
            record[6] = func_15144528(payload[6] + distance * D_800AB2E0,
                D_800AB2E4, -16384.0f);
        } while (index != *(s8 *)(owner + 0x2D));
    }
    if (*(s8 *)(owner + 0x2C) >= 2) {
        s32 index;
        f32 *record;
        f32 distance;

        start = total * D_800AB2E8;
        width = total - start;
        inverse = 1.0f / width;
        distance = 0.0f;
        index = *(s8 *)(owner + 0x2E);
        do {
            index--;
            if (index < 0) {
                index = owner[0x25] - 1;
            }
            record = (f32 *)(records + index * 0x1C);
            if (start < distance) {
                fraction = distance - start;
                if (width < fraction) {
                    fraction = width;
                }
                alpha = (width - fraction) * inverse;
                ((u8 *)record)[0x14] = (u32)(alpha * 60.0f);
                distance += record[4];
            } else {
                ((u8 *)record)[0x14] = 60;
                distance += record[4];
            }
        } while (index != *(s8 *)(owner + 0x2D));
    }
    return 1;
}

Gfx *func_151D80C4(u8 *owner, Gfx *output, s16 view) {
    s32 index;
    RibbonPosition151D80C4 currentPosition;
    RibbonPosition151D80C4 previousPosition;
    RibbonRecord151D80C4 *payload;
    u8 *point;
    u8 *records;
    u8 sync;
    f32 previousPhase;
    f32 currentPhase;
    f32 xOffset;
    f32 zOffset;
    s32 previousIndex;
    Vtx *cursor;
    s32 previousAlpha;
    u8 currentAlpha;
    u8 factor;

    if (*(s8 *)(owner + 0x2C) < 2) {
        return output;
    }
    records = *(u8 **)(owner + 0x94);
    payload = *(RibbonRecord151D80C4 **)(owner + 0x98);
    func_151D5D60(owner + 0x84, view, owner[0x25] * 32 + 160, &cursor, NULL);
    if (cursor == NULL) {
        return output;
    }
    sync = 1;
    output = func_15142E24(output, D_80090CD4, 0, 0, 0, 0, 31, 0, NULL, &sync, 62);
    output = func_15142B7C(output, 0x200005, 0x1F0600);
    output = func_1513F4E4(output, 0x4C, &sync);
    output = func_15142FBC(output, D_800D2C9C | 0x80000 | 0x2CA0,
        D_800A4AC8[2] | D_800A4AC8[3], &sync);
    if (*(u16 *)(owner + 0x1E) & 2) {
        index = *(s8 *)(owner + 0x2E) - 1;
        if (index < 0) {
            index = owner[0x25] - 1;
        }
        previousPosition = *(RibbonPosition151D80C4 *)(owner + 0x10);
        previousAlpha = 0;
        previousPhase = payload->phase;
    } else {
        previousIndex = *(s8 *)(owner + 0x2E) - 1;
        if (previousIndex < 0) {
            previousIndex = owner[0x25] - 1;
        }
        index = previousIndex - 1;
        if (index < 0) {
            index = owner[0x25] - 1;
        }
        previousPosition = *(RibbonPosition151D80C4 *)(records + (previousIndex * 8 - previousIndex) * 4);
        previousAlpha = records[(previousIndex * 8 - previousIndex) * 4 + 0x14];
        previousPhase = *(f32 *)(records + (previousIndex * 8 - previousIndex) * 4 + 0x18);
    }
    point = records + (index * 8 - index) * 4;
    currentPosition = *(RibbonPosition151D80C4 *)point;
    xOffset = D_800DD1E8[view] * 5.5f;
    zOffset = D_800DD1D8[view] * 5.5f;
    currentAlpha = point[0x14];
    currentPhase = *(f32 *)(point + 0x18);
    if (!(*(u16 *)(owner + 0x1E) & 8)) {
        factor = 255;
    } else {
        factor = (*(s16 *)(owner + 0x1C) * 3) * 4;
    }
    previousAlpha = (previousAlpha * factor) >> 8;
    previousIndex = (s32)previousPhase;
    cursor->v.ob[0] = (s32)(previousPosition.x + xOffset);
    cursor->v.ob[1] = (s32)previousPosition.y;
    cursor->v.ob[2] = (s32)(previousPosition.z - zOffset);
    cursor->v.tc[0] = previousIndex;
    cursor->v.tc[1] = 0x800;
    cursor->v.cn[0] = 255;
    cursor->v.cn[1] = 255;
    cursor->v.cn[2] = 255;
    cursor->v.cn[3] = previousAlpha;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = (s32)(previousPosition.x - xOffset);
    cursor->v.ob[1] = (s32)previousPosition.y;
    cursor->v.ob[2] = (s32)(previousPosition.z + zOffset);
    cursor->v.tc[0] = previousIndex;
    cursor->v.tc[1] = 0;
    cursor->v.cn[0] = 255;
    cursor->v.cn[1] = 255;
    cursor->v.cn[2] = 255;
    cursor->v.cn[3] = previousAlpha;
    cursor->v.flag = 0;
    cursor++;
    do {
        currentAlpha = (currentAlpha * factor) >> 8;
        previousIndex = (s32)currentPhase;
        cursor->v.ob[0] = (s32)(currentPosition.x + xOffset);
        cursor->v.ob[1] = (s32)currentPosition.y;
        cursor->v.ob[2] = (s32)(currentPosition.z - zOffset);
        cursor->v.tc[0] = previousIndex;
        cursor->v.tc[1] = 0x800;
        cursor->v.cn[0] = 255;
        cursor->v.cn[1] = 255;
        cursor->v.cn[2] = 255;
        cursor->v.cn[3] = currentAlpha;
        cursor->v.flag = 0;
        cursor++;
        cursor->v.ob[0] = (s32)(currentPosition.x - xOffset);
        cursor->v.ob[1] = (s32)currentPosition.y;
        cursor->v.ob[2] = (s32)(currentPosition.z + zOffset);
        cursor->v.tc[0] = previousIndex;
        cursor->v.tc[1] = 0;
        cursor->v.cn[0] = 255;
        cursor->v.cn[1] = 255;
        cursor->v.cn[2] = 255;
        cursor->v.cn[3] = currentAlpha;
        cursor->v.flag = 0;
        cursor++;
        gSPVertex(output++, cursor - 4, 4, 0);
        gSP1Triangle(output++, 0, 1, 2, 0);
        gSP1Triangle(output++, 1, 3, 2, 0);
        if (currentPhase < previousPhase) {
            memcpy(cursor, cursor - 2, 32);
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
        }
        previousIndex = index;
        index--;
        point -= 28;
        if ((index < 0) != 0) {
            /* The initial alpha is dead. Carry the wrapped slot into the next iteration. */
            previousAlpha = owner[0x25] - 1;
            point = records + (previousAlpha * 8 - previousAlpha) * 4;
            index = previousAlpha;
        }
        currentPosition = *(RibbonPosition151D80C4 *)point;
        currentAlpha = point[0x14];
        previousPhase = *(f32 *)(records + (previousIndex * 8 - previousIndex) * 4 + 0x18);
        currentPhase = *(f32 *)(point + 0x18);
    } while (previousIndex != *(s8 *)(owner + 0x2D));
    return output;
}

void func_151D8718(f32 *position, f32 *velocity, f32 delta) {
    f32 oldVelocity = *velocity;

    *velocity += D_800AB2EC * delta;
    position[1] += oldVelocity * delta + D_800AB2F0 * (delta * delta);
}

void func_151D8764(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x98);
    u8 *temp_v1 = *(u8 **)temp_v0;

    if (temp_v1 != NULL) {
        *(s32 *)(temp_v1 + 0x28) = 0;
    }
}

s32 func_151D8780(s32 arg0) {
    func_151D8764(arg0);
    func_151478F4(arg0);
}

s32 func_151D87AC(s32 arg0) {
    func_151D8764(arg0);
    func_15147928(arg0);
}
