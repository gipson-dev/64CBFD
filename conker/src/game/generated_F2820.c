#include <ultra64.h>
#include <string.h>
#include "structs.h"
extern s32 (*D_80088760[])(u8 *);
void func_1516972C(struct102 *);


s32 func_1514D3B0(u8 *, s16, s32, s32);
void func_15143134(f32 *, f32 *, u8 *);

extern void (*D_800887C0[])();
extern void (*D_800887B8[])();

/* Non-matching placeholders for the text-only asm slice asm/F2820.s. */

extern void (*D_800887C8[])(u8 *, s32, u8);

typedef struct {
    f32 first[3];
    f32 second[3];
    u8 attributes[12];
} Type46DistancePayload;

typedef struct {
    u8 header[0x10];
    s32 active;
    s32 state;
    Type46DistancePayload payload;
    u8 pad3C[0x84];
    f32 distance;
    u32 tail;
} Type46DistanceRecord;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
f32 func_15143E64(f32 *);

/* Create a type-0x46 record and cache the distance between its first two points. */
Type46DistanceRecord *func_150C5370(const Type46DistancePayload *payload, u32 extraBytes) {
    Type46DistanceRecord *record;

    record = func_15167A68(0x46, 0, (s32)(extraBytes + 0xC8u), 1, 0xFF, 1);
    if (record == NULL) {
        return NULL;
    }
    memcpy(&record->payload, payload, 0x24);
    {
        f32 delta[3];
        delta[0] = record->payload.first[0] - record->payload.second[0];
        delta[1] = record->payload.first[1] - record->payload.second[1];
        delta[2] = record->payload.first[2] - record->payload.second[2];
        record->distance = func_15143E64(delta);
    }
    record->active = 1;
    record->state = 0;
    return record;
}

void func_150C5430() {
    func_15169804();
}

void func_150C5450(u8 *arg0) {
    func_15169824(arg0);
}

void func_150C5470(u8 *arg0) {
    s32 idx = *(arg0 + 0x38);

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 2) {
        idx = 0;
    }
    D_800887B8[idx]();
}

void func_150C54C0(u8 *arg0) {
    s32 idx = *(arg0 + 0x38);

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 2) {
        idx = 0;
    }
    D_800887C0[idx]();
}

s32 func_150C5510(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0xC8));
    func_150C5430(arg0);
}

s32 func_150C553C(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0xC8));
    func_150C5450(arg0);
}

/* Refresh a changed point-pair distance, or release a rejected record. */
void func_150C5568(u8 *owner) {
    Type46DistanceRecord *record = (Type46DistanceRecord *)owner;
    u8 remove = 0;
    f32 oldZ;
    f32 oldY;
    f32 oldX;
    /* Compare named axes and pass the same three floats to the length helper. */
    union {
        struct { f32 x, y, z; } axis;
        f32 values[3];
    } delta;
    s32 selector;

    if (record->active & 1) {
        selector = (s8)record->payload.attributes[0];
        oldX = record->payload.first[0] - record->payload.second[0];
        oldY = record->payload.first[1] - record->payload.second[1];
        oldZ = record->payload.first[2] - record->payload.second[2];
        if (selector != -1) {
            if (D_80088760[selector]((u8 *)record) == 0) {
                remove = 1;
            }
        }
        if (!remove) {
            delta.axis.x = record->payload.first[0] - record->payload.second[0];
            delta.axis.y = record->payload.first[1] - record->payload.second[1];
            delta.axis.z = record->payload.first[2] - record->payload.second[2];
            if (delta.axis.x != oldX || delta.axis.y != oldY || delta.axis.z != oldZ) {
                record->distance = func_15143E64(delta.values);
            }
        }
        if (remove) {
            func_1516972C((struct102 *)record);
        }
    }
}

extern u8 D_800BE9C0;
extern u8 *D_800DBFF0;
extern u8 D_80090DE8[];
extern u8 D_800D9B78[][3], D_800D9B68[][3];
extern u32 D_800D2C9C, D_800A4AC8[];
extern f32 D_800A0400;
f32 sqrtf(f32);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

#define STRIP_RECORD(p) ((Type46DistanceRecord *)(p))

/* Draw a type-0x46 strip perpendicular to the segment and view direction. */
Gfx *func_150C56A4(Gfx *gfx, void *node, s16 view) {
    Vtx *vertices;
    u8 dirty;
    f32 width;
    f32 *eye;
    struct { f32 x, y, z; } segment, sight;
    f32 x, y, z;
    f32 squared;
    f32 scale;
    s32 length;

    if (STRIP_RECORD(node)->active & 1) {
        dirty = 1;
        vertices = (Vtx *)((u8 *)node + (D_800BE9C0 << 6) + 0x40);
        eye = (f32 *)(D_800DBFF0 + view * 0x9A0 + 0x2F8);
        gfx = func_15142B7C(gfx, 1, 0x600);
        gfx = func_15142E24(gfx, D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &dirty, 3);
        if (*(u32 *)(D_800DBFF0 + view * 0x9A0 + 0x5F0) & 1) {
            gfx = func_15142C10(gfx, D_800D9B78[view][0], D_800D9B78[view][1], D_800D9B78[view][2], 255, &dirty);
            gfx = func_15142CF0(gfx, 0xF2, 0, D_800D9B68[view][0], D_800D9B68[view][1], D_800D9B68[view][2], 255, &dirty);
            gfx = func_1513F4E4(gfx, 0x1E, &dirty);
        } else {
            gfx = func_15142C10(gfx, 0, 0, 0, 0, &dirty);
            gfx = func_15142CF0(gfx, 0, 0, 0, 0, 0, 0, &dirty);
            gfx = func_1513F4E4(gfx, 0x13, &dirty);
        }
        gfx = func_15142FBC(gfx, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8[2] | D_800A4AC8[3], &dirty);

        /* The cross product vanishes for a collapsed or end-on segment. */
        segment.x = STRIP_RECORD(node)->payload.second[0] - STRIP_RECORD(node)->payload.first[0];
        segment.y = STRIP_RECORD(node)->payload.second[1] - STRIP_RECORD(node)->payload.first[1];
        segment.z = STRIP_RECORD(node)->payload.second[2] - STRIP_RECORD(node)->payload.first[2];
        sight.y = STRIP_RECORD(node)->payload.second[1] - eye[1];
        sight.z = STRIP_RECORD(node)->payload.second[2] - eye[2];
        sight.x = STRIP_RECORD(node)->payload.second[0] - eye[0];
        x = segment.y * sight.z - sight.y * segment.z;
        y = segment.z * sight.x - sight.z * segment.x;
        z = segment.x * sight.y - sight.x * segment.y;
        squared = x * x + y * y + z * z;
        if (squared == 0.0f) {
            z = y = x = 0.0f;
        } else {
            width = D_800A0400;
            scale = width / sqrtf(squared);
            x *= scale;
            y *= scale;
            z *= scale;
        }

        /* Texture coordinates use 1/32 texel units. Leave flags and colors intact. */
        length = STRIP_RECORD(node)->distance * *(f32 *)&STRIP_RECORD(node)->payload.attributes[4] * 64.0f;
        vertices->v.ob[0] = STRIP_RECORD(node)->payload.second[0] + x;
        vertices->v.ob[1] = STRIP_RECORD(node)->payload.second[1] + y;
        vertices->v.ob[2] = STRIP_RECORD(node)->payload.second[2] + z;
        vertices->v.tc[0] = 0;
        vertices->v.tc[1] = 0;
        vertices++;
        vertices->v.ob[0] = STRIP_RECORD(node)->payload.second[0] - x;
        vertices->v.ob[1] = STRIP_RECORD(node)->payload.second[1] - y;
        vertices->v.ob[2] = STRIP_RECORD(node)->payload.second[2] - z;
        vertices->v.tc[0] = 960;
        vertices->v.tc[1] = 0;
        vertices++;
        vertices->v.ob[0] = STRIP_RECORD(node)->payload.first[0] - x;
        vertices->v.ob[1] = STRIP_RECORD(node)->payload.first[1] - y;
        vertices->v.ob[2] = STRIP_RECORD(node)->payload.first[2] - z;
        vertices->v.tc[0] = 960;
        vertices->v.tc[1] = length;
        vertices++;
        vertices->v.ob[0] = STRIP_RECORD(node)->payload.first[0] + x;
        vertices->v.ob[1] = STRIP_RECORD(node)->payload.first[1] + y;
        vertices->v.ob[2] = STRIP_RECORD(node)->payload.first[2] + z;
        vertices->v.tc[0] = 0;
        vertices->v.tc[1] = length;
        vertices++;

        gSPVertex(gfx++, vertices - 4, 4, 0);
        gSP1Triangle(gfx++, 0, 1, 2, 0);
        gSP1Triangle(gfx++, 0, 2, 3, 0);
    }
    return gfx;
}
#undef STRIP_RECORD

s32 func_150C5B88(u8 *arg0) {
    u8 *temp_v1 = arg0 + 0xC8;

    if (**(u32 **) (arg0 + 0xC8) == 0) {
        return 0;
    }
    *(f32 *) (arg0 + 0x24) = *(f32 *) (*(u32 *) temp_v1 + 0x14);
    *(f32 *) (arg0 + 0x28) = *(f32 *) (*(u32 *) temp_v1 + 0x18);
    *(f32 *) (arg0 + 0x2C) = *(f32 *) (*(u32 *) temp_v1 + 0x1C);
    return 1;
}

typedef u8 MatrixBytes[];

/* Refresh a live attachment's position only while its saved identity matches. */
s32 func_150C5BD4(u8 *effect) {
    u8 *attachment = effect + 0xC8;
    struct255 *matrices;

    if ((*(struct127 **)attachment)->interaction_state == 0) {
        return 0;
    }
    if (attachment[4] != (*(struct127 **)attachment)->unique_id) {
        return 0;
    }
    matrices = (*(struct127 **)attachment)->unk1D4;
    if (matrices == NULL) {
        *(f32 *)(effect + 0x24) = (*(struct127 **)attachment)->x_position;
        *(f32 *)(effect + 0x28) = (*(struct127 **)attachment)->y_position;
        *(f32 *)(effect + 0x2C) = (*(struct127 **)attachment)->z_position;
    } else {
        func_15143134((f32 *)(attachment + 8), (f32 *)(effect + 0x24),
            &(*(MatrixBytes *)matrices)[attachment[5] << 6]);
    }
    return 1;
}

s32 func_150C5C74(s32 arg0) {
    func_1514D3B0((u8 *)arg0, 0x15, 1, 0);
}

s32 func_150C5C9C(s32 arg0) {
    func_1514D3B0((u8 *)arg0, 0x15, 2, 0);
}

void func_150C5CC4(u8 *arg0, s32 arg1, u8 arg2) {
    void (*callback)(u8 *, s32, u8) = D_800887C8[arg0[0x38]];

    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
}

void func_1516972C(struct102 *);

/* Only the attachment's identity word and saved key are exposed here. */
typedef struct {
    s32 value;
    u8 key;
} AttachmentIdentityF2820;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    s32 first, second;
    u8 firstKey, secondKey;
} IdentitySwap;

/* Release a matching attachment or retarget its saved identity and key. */
void func_150C5D0C(u8 *owner, s32 eventAddress, u8 command) {
    AttachmentIdentityF2820 *state = (AttachmentIdentityF2820 *)(owner + 0xC8);
    u8 *event = (u8 *)eventAddress;
    s32 code = command;

    if (command == 0) {
        if (state->value == *(s32 *)event || state->key == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (code == 0x2D) {
        const IdentitySwap *swap = (const IdentitySwap *)event;
        s32 first;

        if (state->value == (first = swap->first)) {
            state->value = swap->second;
            state->key = swap->secondKey;
        } else if (state->value == swap->second) {
            state->value = first;
            state->key = swap->firstKey;
        }
    }
}
