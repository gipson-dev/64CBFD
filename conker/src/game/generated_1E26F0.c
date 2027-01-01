#include <ultra64.h>

/* Resource-pair effects from asm/1E26F0.s. */

typedef struct {u8 *resource;u8 id;u8 pad5[3];} ResourcePairEntry;
typedef struct {
    /* Opaque retail storage retains its N64 eight-byte alignment. */
    u64 retained[0xB0];
    ResourcePairEntry entries[2];
    f32 height, zero, extent, inverseExtent, factor;
    u8 tail[4];
} ResourcePairPayload;
typedef struct {
    u8 pad0[0x580];
    s32 key0;
    u8 tag0;
    u8 pad585[3];
    s32 key1;
    u8 tag1;
} DualIdentityState151B5A9C;
typedef struct {
    u8 pad0[0x28];
    DualIdentityState151B5A9C identity;
} DualIdentityOwner151B5A9C;
typedef struct {
    s32 key0;
    s32 key1;
    u8 tag0;
    u8 tag1;
} DualIdentityEvent151B5A9C;
void func_1516972C(DualIdentityOwner151B5A9C *);

u8 *func_15083E90(u8);
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
extern f32 D_800AA418;
/* Initialize the resource-pair fields and copy the original payload on success. */
void *func_151B5240(s16 effect, u8 variant, s32 flags) {
    void *record;
    ResourcePairPayload payload;
    payload.entries[0].id = 23;
    payload.entries[1].id = 22;
    payload.entries[0].resource = func_15083E90(23);
    payload.entries[1].resource = func_15083E90(payload.entries[1].id);
    payload.extent = 250.0f;
    payload.height = 18.0f;
    payload.zero = 0.0f;
    payload.factor = D_800AA418;
    payload.inverseExtent = 1.0f / payload.extent;
    record = func_15149130(effect, -1, -1, 1, 1, 21, 0x5A8, variant, flags);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &payload, 0x5A8);
    }
    return record;
}

typedef struct { f32 x, y, z; } RibbonPoint;
typedef struct { u8 prefix[0x2F8]; RibbonPoint eye; u8 rest[0x69C]; } RibbonView;
extern RibbonView *D_800DBFF0;
extern RibbonPoint D_800AA400, D_800AA40C;
extern u8 D_8008FB80, D_8008FB84, D_800BE9C0, D_80090F68[];
extern u32 D_800D2C9C;
extern struct { u32 flags[12]; } D_800A4AC8;
extern f32 D_800AA41C, D_800AA420, D_800AA424, D_800AA428;
extern f32 sqrtf(f32), sinf(f32);
void func_15143134(RibbonPoint *, RibbonPoint *, u8 *);
f32 func_15143E64(RibbonPoint *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, void *, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Join the two resource attachment points with ten camera-facing quads. */
Gfx *func_151B5328(Gfx *out, u8 *owner, s16 view) {
    s32 i;
    u8 stale = 0;
    u8 sync;
    ResourcePairPayload *pair = (ResourcePairPayload *)(owner + 0x28);
    RibbonPoint *eye;
    Vtx *v;
    f32 x, y;
    RibbonPoint side;
    f32 z;
    RibbonPoint start, end, delta;
    f32 dx, dy, dz;
    RibbonPoint center;
    f32 phase, progress, length, amplitude;
    f32 nextPhase, cx, square, t, nextT, width, cy, cz;

    if (*(s32 *)pair->entries[0].resource == 0 ||
        pair->entries[0].id != pair->entries[0].resource[0x3B]) {
        stale = 1;
    }
    if (*(s32 *)pair->entries[1].resource == 0 ||
        pair->entries[1].id != pair->entries[1].resource[0x3B]) {
        stale = 1;
    }
    if (!stale && *(u8 **)(pair->entries[0].resource + 0x1D4) &&
        *(u8 **)(pair->entries[1].resource + 0x1D4)) {
        func_15143134(&D_800AA400, &start, *(u8 **)(pair->entries[0].resource + 0x1D4) + D_8008FB80 * 64);
        func_15143134(&D_800AA40C, &end, *(u8 **)(pair->entries[1].resource + 0x1D4) + D_8008FB84 * 64);
        eye = &D_800DBFF0[view].eye;
        v = (Vtx *)pair + D_800BE9C0 * 44;
        sync = 1;
        out = func_15142B7C(out, 0x200005, 0x60600);
        out = func_15142E24(out, D_80090F68, 0, 0, 0, 0, 86, 0, NULL, &sync, 3);
        out = func_15142C10(out, 255, 255, 255, 255, &sync);
        out = func_15142CF0(out, 0, 0, 255, 255, 255, 255, &sync);
        out = func_1513F4E4(out, 46, &sync);
        out = func_15142FBC(out, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8.flags[10] | D_800A4AC8.flags[11], &sync);

        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
        delta.z = end.z - start.z;
        length = func_15143E64(&delta);
#if defined(__sgi) && !defined(__GNUC__)
        /* Finish the segment length before forming the eye-to-midpoint vector. */
computeRibbonMidpoint: ;
#endif
        x = delta.x * 0.5f + start.x - eye->x;
        y = delta.y * 0.5f + start.y - eye->y;
        z = delta.z * 0.5f + start.z - eye->z;
        cx = delta.y * z - y * delta.z;
        cy = delta.z * x - z * delta.x;
        cz = delta.x * y - x * delta.y;
        square = cx * cx + cy * cy + cz * cz;
        if (square == 0.0f) {
            side.z = side.y = side.x = 0.0f;
        } else {
            width = pair->height / sqrtf(square);
            side.x = cx * width;
            side.y = cy * width;
            side.z = cz * width;
        }
        dx = delta.x * D_800AA41C;
        dy = delta.y * D_800AA41C;
        dz = delta.z * D_800AA41C;
        if (length < pair->zero) {
            amplitude = 0.0f;
        } else if (length < pair->extent) {
            amplitude = (length - pair->zero) * pair->inverseExtent * pair->factor;
        } else {
            amplitude = pair->factor;
        }
        /* Each bank reserves 44 vertices. The strip touches only the first 40. */
        center = start;
        phase = t = progress = 0.0f;
        for (i = 0; i < 10; i++) {
            width = 1.0f - sinf(phase) * amplitude;
            v[0].v.ob[0] = side.x * width + center.x;
            v[0].v.ob[1] = side.y * width + center.y;
            v[0].v.ob[2] = side.z * width + center.z;
            v[0].v.cn[0] = 255;
            v[0].v.cn[1] = 0;
            v[0].v.cn[2] = 0;
            v[0].v.cn[3] = 255;
            v[0].v.tc[0] = 0;
            v[0].v.tc[1] = t;
            v[1].v.ob[0] = center.x - side.x * width;
            v[1].v.ob[1] = center.y - side.y * width;
            v[1].v.ob[2] = center.z - side.z * width;
            v[1].v.cn[0] = 255;
            v[1].v.cn[1] = 0;
            v[1].v.cn[2] = 0;
            v[1].v.cn[3] = 255;
            v[1].v.tc[0] = 1984;
            v[1].v.tc[1] = t;
            v += 2;
            nextPhase = phase + D_800AA420;
            width = 1.0f - sinf(nextPhase) * amplitude;
            v[0].v.ob[0] = center.x + dx - side.x * width;
            v[0].v.ob[1] = center.y + dy - side.y * width;
            v[0].v.ob[2] = center.z + dz - side.z * width;
            v[0].v.cn[0] = 255;
            v[0].v.cn[1] = 0;
            v[0].v.cn[2] = 0;
            v[0].v.cn[3] = 255;
            v[0].v.tc[0] = 1984;
            nextT = t + D_800AA424;
            v[0].v.tc[1] = nextT;
            v[1].v.ob[0] = center.x + dx + side.x * width;
            v[1].v.ob[1] = center.y + dy + side.y * width;
            v[1].v.ob[2] = center.z + dz + side.z * width;
            v[1].v.cn[0] = 255;
            v[1].v.cn[1] = 0;
            v[1].v.cn[2] = 0;
            v[1].v.cn[3] = 255;
            v[1].v.tc[0] = 0;
            v[1].v.tc[1] = nextT;
            gSPVertex(out++, v - 2, 4, 0);
            gSP1Triangle(out++, 0, 1, 2, 0);
            gSP1Triangle(out++, 0, 2, 3, 0);
            v += 2;
            center.x += dx;
            center.y += dy;
            center.z += dz;
            phase = nextPhase;
            t = nextT;
            progress += D_800AA428;
        }
    }
    if (stale) {
        *(s16 *)(owner + 14) = -1;
    }
    return out;
}

/* Replace matching identity pairs or release an owner on command zero. */
void func_151B5A9C(DualIdentityOwner151B5A9C *owner,
                       DualIdentityEvent151B5A9C *event, u8 command) {
    DualIdentityState151B5A9C *state = &owner->identity;
    s32 key;

    if (command == 0x2D) {
        if (state->key0 == event->key0) {
            state->key0 = event->key1;
            state->tag0 = event->tag1;
        } else if (state->key0 == event->key1) {
            state->key0 = event->key0;
            state->tag0 = event->tag0;
        }
        /* Share the swap exit so IDO restores ra after the final tag store. */
        if (state->key1 == event->key0) {
            state->key1 = event->key1;
            state->tag1 = event->tag1;
            goto swapDone;
        }
        if (state->key1 != event->key1) {
            goto swapDone;
        }
        state->key1 = event->key0;
        state->tag1 = event->tag0;
    swapDone:
        return;
    } else if (command == 0) {
        key = event->key0;
        if (state->key0 == key || state->key1 == key ||
            ((u8 *)event)[4] == state->tag0 ||
            ((u8 *)event)[4] == state->tag1) {
            func_1516972C(owner);
        }
    }
}
