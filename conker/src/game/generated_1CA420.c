#include <ultra64.h>

#include "effect_point_1519d030.h"

typedef struct {
    struct struct127 *owner;
    u8 ownerIdentity;
    u8 matrixIndex;
    u8 flags;
    u8 particlePhase;
    OwnerEffectPoint1519D030 point;
} MatrixPointBinding;

typedef struct {
    f32 firstScale, secondScale;
    u8 field08, reserved09[3];
    s32 count;
    u8 matrixIndex, reserved11[3];
    OwnerEffectPoint1519D030 point;
    s16 field20, field22, field24;
    u8 reserved26[2];
    f32 field28, field2C, field30, field34;
    s16 field38, field3A;
    u8 fadeInCount, fadeInStep, fadeOutCount, fadeOutStep;
} OwnerEffectPreset1519D030;

typedef struct {
    MatrixPointBinding binding;
    OwnerEffectPoint1519D030 position;
    f32 field20, firstScale, secondScale, field2C;
    f32 field30, field34, field38, field3C;
    u8 field40, reserved41;
    s16 field42, field44, field46, field48, field4A;
    u8 presetIndex, reserved4D[3];
    OwnerEffectPoint1519D030 ownerPosition;
    u8 fadeInCount, fadeInStep, fadeOutCount, fadeOutStep;
} OwnerEffectPayload1519D030;

typedef struct {
    OwnerEffectPoint1519D030 point;
    s16 duration;
    u16 flags;
    s32 kind;
    u8 reserved14, count, reserved16[2];
    s32 reserved18;
} OwnerEffectRequest1519D030;

extern OwnerEffectPreset1519D030 D_800A8B80[];
s32 func_1519E304(MatrixPointBinding *, f32 *, f32, f32, f32, f32);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);

typedef struct {
    u8 *owner;
    u8 identity;
    u8 reserved5[3];
    s32 preset;
} OwnerEffectPayload1519E464;

typedef struct {
    u8 reserved00;
    u8 context;
    u8 reserved02[10];
    u8 slot;
    u8 flags;
    s16 duration;
    u8 reserved10[24];
    OwnerEffectPayload1519E464 payload;
} OwnerEffectRecord1519E464;
struct GameListNode;
s32 func_1514ED3C(struct GameListNode *, s32, struct GameListNode **);
s32 func_1514EC1C(s32 object, s32 ownerAddress, s16 key);

#include "structs.h"
void func_1516972C(struct102 *);

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } PayloadOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } PayloadOwnerLinkEvent;
#include "structs.h"
void func_1519E688(void);

/* Non-matching placeholders for the text-only asm slice asm/1CA420.s. */

extern u8 *D_800E0920;
extern s32 D_800BE9E4;
struct260 *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, size_t);
/* Retail copies the three untouched alignment bytes after code. */
typedef struct {
    u8 *object;
    u8 code;
    s32 reserved;
} Packet1CA420;
s32 func_1514933C();

void func_1519CF70(u8 arg0) {
    u8 value[1];

    value[0] = arg0;
    func_15147D64(value, 6);
}

void func_1519CFA0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    *(u16 *) (arg0 + 0x1E) &= 0xFFFD;
    *(arg0 + 0x30) = 0;
    *(temp_v0 + 6) |= 1;
    *(temp_v0 + 6) |= 4;
}

void func_1519CFD0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    func_1514EDF0(arg0, *(s32 *) temp_v0);
    func_151478F4(arg0);
}

void func_1519D000(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    func_1514EDF0(arg0, *(s32 *) temp_v0);
    func_15147928(arg0);
}

/* Build a preset effect at its transformed owner attachment point. */
u8 *func_1519D030(u8 *owner, s32 presetIndex, s16 duration,
                  u8 persistent, u8 channel, s32 context) {
    OwnerEffectRequest1519D030 request;
    OwnerEffectPayload1519D030 payload;
    u8 *created;
    OwnerEffectPreset1519D030 *preset;
    struct127 *actor;
    u16 flags;

    if (owner == NULL) {
        return NULL;
    }
    actor = (struct127 *)owner;
    preset = &D_800A8B80[presetIndex];
    payload.field20 = 0.0f;
    payload.ownerPosition.v[0] = actor->x_position;
    payload.ownerPosition.v[1] = actor->y_position;
    payload.ownerPosition.v[2] = actor->z_position;
    payload.binding.owner = actor;
    payload.binding.ownerIdentity = actor->unique_id;
    payload.binding.flags = 2;
    payload.binding.particlePhase = 0;
    payload.presetIndex = presetIndex;
    request.duration = duration;
    payload.field2C = 0.0f;
    flags = persistent != 0 ? 1 : 0;
    request.flags = flags | 2;
    payload.firstScale = preset->firstScale;
    payload.secondScale = preset->secondScale;
    payload.field40 = preset->field08;
    request.count = preset->count;
    payload.binding.matrixIndex = preset->matrixIndex;
    payload.binding.point = preset->point;
    payload.field42 = preset->field20;
    payload.field44 = preset->field22;
    payload.field46 = preset->field24;
    payload.field38 = preset->field28;
    payload.field34 = preset->field2C;
    payload.field30 = preset->field30;
    payload.field3C = preset->field34;
    payload.field48 = preset->field38;
    payload.field4A = preset->field3A;
    payload.fadeInCount = preset->fadeInCount;
    payload.fadeInStep = preset->fadeInStep;
    payload.fadeOutCount = preset->fadeOutCount;
    payload.fadeOutStep = preset->fadeOutStep;
    if (func_1519E304(&payload.binding, request.point.v,
                      0.0f, 0.0f, 0.0f, 1.0f) != 0) {
        payload.position = request.point;
        request.flags |= 4;
    }
    request.kind = 4;
    created = func_15147A80(&request, 0x60, 0x24, 3, 3, 3,
        0, 0, NULL, channel, context);
    if (created != NULL) {
        memcpy(*(void **)(created + 0x98), &payload, sizeof(payload));
    }
    return created;
}

typedef struct {
    OwnerEffectPoint1519D030 position;
    OwnerEffectPoint1519D030 velocity;
    f32 scale;
    s16 remaining, delay;
    u8 opacity, phase, reserved22[2];
} AttachmentParticle1519D240;
extern f32 D_800BE9A4;

/* Integrate the active ring and retire its expired prefix. */
s32 func_1519D240(u8 *effect) {
    OwnerEffectPayload1519D030 *payload = *(OwnerEffectPayload1519D030 **)(effect + 0x98);
    AttachmentParticle1519D240 *entries = *(AttachmentParticle1519D240 **)(effect + 0x94);
    s32 count = *(s8 *)(effect + 0x2C);
    s32 cursor;
    s32 front;
    AttachmentParticle1519D240 *particle;
    s32 delay;

    if (count < 2 && (payload->binding.flags & 1)) {
        return 0;
    }
    cursor = *(s8 *)(effect + 0x2E);
    front = *(s8 *)(effect + 0x2D);
    if (cursor != front) {
        do {
            cursor--;
            if (cursor < 0) {
                cursor = effect[0x25] - 1;
            }
            particle = &entries[cursor];
            particle->opacity = 255;
            particle->velocity.v[0] *= payload->field30;
            particle->velocity.v[1] += payload->firstScale * D_800BE9A4;
            particle->velocity.v[2] *= payload->field30;
            particle->position.v[0] += entries[cursor].velocity.v[0] * D_800BE9A4;
            particle->position.v[1] += entries[cursor].velocity.v[1] * D_800BE9A4;
            particle->position.v[2] += entries[cursor].velocity.v[2] * D_800BE9A4;
            delay = particle->delay;
            if (delay > 0) {
                particle->delay = (u32)delay - (u32)D_800BE9E4;
            } else {
                particle->remaining -= (u32)D_800BE9E4 * (s32)payload->field46;
            }
            particle->scale += D_800BE9A4 * payload->field34;
            if (particle->remaining < 0) {
                payload->binding.flags &= ~2;
                front = *(s8 *)(effect + 0x2D);
                while (cursor != front) {
                    *(s8 *)(effect + 0x2D) = front + 1;
                    front = *(s8 *)(effect + 0x2D);
                    if (effect[0x25] == *(s8 *)(effect + 0x2D)) {
                        *(s8 *)(effect + 0x2D) = 0;
                        front = *(s8 *)(effect + 0x2D);
                    }
                    (*(s8 *)(effect + 0x2C))--;
                }
                entries[front].remaining = 0;
            }
            front = *(s8 *)(effect + 0x2D);
        } while (cursor != front);
        count = *(s8 *)(effect + 0x2C);
    }
    if (count > 0) {
        *(OwnerEffectPoint1519D030 *)(effect + 0x54) = entries[front].position;
    } else {
        *(f32 *)(effect + 0x54) = 0.0f;
        *(f32 *)(effect + 0x58) = 0.0f;
        *(f32 *)(effect + 0x5C) = 0.0f;
    }
    return 1;
}

extern f32 D_800BE9A8;
s32 func_150ADA20(void);

/* Emit interpolated attachment particles and carry the ring with its owner. */
s32 func_1519D454(u8 *effect) {
    OwnerEffectPayload1519D030 *payload;
    AttachmentParticle1519D240 *entries;
    AttachmentParticle1519D240 *active;
    f32 oldX, oldZ;
    Packet1CA420 packet;
    struct260 *created;
    s32 initialized;
    f32 elapsed, interval;
    f32 deltaZ, deltaY, deltaX;
    f32 scaleDelta;
    OwnerEffectPoint1519D030 pos;
    f32 scale, fraction;
    s32 cursor;
    AttachmentParticle1519D240 *particle;
    f32 dx;
    OwnerEffectPoint1519D030 velocity;
    f32 dy, dz;

    {
        f32 stepX, stepY, stepZ, scaleStep;

        payload = *(OwnerEffectPayload1519D030 **)(effect + 0x98);
        entries = *(AttachmentParticle1519D240 **)(effect + 0x94);
        if (!*(s32 *)payload->binding.owner) return 0;
        if (payload->binding.ownerIdentity != ((u8 *)payload->binding.owner)[0x3B]) return 0;

        initialized = 0;
        if (!(*(u16 *)(effect + 0x1E) & 4)) {
            if (func_1519E304(&payload->binding, (f32 *)(effect + 0x10), 0, 0, 0, 1.0f)) {
                initialized = 1;
                payload->position = *(OwnerEffectPoint1519D030 *)(effect + 0x10);
                *(u16 *)(effect + 0x1E) |= 4;
            } else return 1;
        }
        oldX = *(f32 *)(effect + 0x10);
        oldZ = *(f32 *)(effect + 0x18);
        if (!initialized && !func_1519E304(&payload->binding, (f32 *)(effect + 0x10), *(f32 *)(effect + 0x10), *(f32 *)(effect + 0x14), *(f32 *)(effect + 0x18), payload->field3C)) {
            /* Requeue the preset when an established binding is lost. */
            func_1519CFA0(effect);
            packet.object = (u8 *)payload->binding.owner;
            packet.code = ((u8 *)payload->binding.owner)[0x3B];
            packet.reserved = payload->presetIndex;
            created = func_151491F4(*(s16 *)(effect + 0x1C), -1, 8, (*(u16 *)(effect + 0x1E) & 1) ? 1 : 0, 2, 12, 255, 0);
            if (created) {
                memcpy((u8 *)created + 0x28, &packet, 12);
                if (func_1514ED3C(*(struct GameListNode **)((u8 *)payload->binding.owner + 0x2F4), (s32)effect, NULL))
                    func_1514EC1C((s32)created, (s32)payload->binding.owner, 17);
            }
            return 1;
        }

        /* Keep the fractional emission credit for the next tick. */
        payload->field2C += payload->secondScale * D_800BE9A4;
        if (payload->field2C > 1.0f) {
            fraction = 1.0f / payload->field2C;
            elapsed = payload->field20 + D_800BE9A4;
            pos = payload->position;
            interval = elapsed * fraction;
            scale = payload->field38 + payload->field34 * elapsed;
            deltaX = *(f32 *)(effect + 0x10) - payload->position.v[0];
            deltaY = *(f32 *)(effect + 0x14) - payload->position.v[1];
            deltaZ = *(f32 *)(effect + 0x18) - payload->position.v[2];
            scaleDelta = payload->field38 - scale;
            stepX = deltaX * fraction;
            stepY = deltaY * fraction;
            stepZ = deltaZ * fraction;
            scaleStep = scaleDelta * fraction;
            velocity.v[0] = (*(f32 *)(effect + 0x10) - oldX) * D_800BE9A8;
            velocity.v[1] = 0;
            velocity.v[2] = (*(f32 *)(effect + 0x18) - oldZ) * D_800BE9A8;
            do {
                particle = &entries[*(s8 *)(effect + 0x2E)];
                particle->position.v[0] = pos.v[0];
                particle->position.v[1] = pos.v[1];
                particle->position.v[2] = pos.v[2];
                particle->velocity = velocity;
                particle->phase = payload->binding.particlePhase;
                particle->scale = scale;
                particle->remaining = payload->field42;
                particle->delay = payload->field44;
                payload->binding.particlePhase += payload->field48 + (u32)func_150ADA20() % (payload->field4A + 1);
                particle->opacity = 255;
                particle->velocity.v[1] += payload->firstScale * elapsed;
                particle->position.v[0] += particle->velocity.v[0] * elapsed;
                particle->position.v[1] += particle->velocity.v[1] * elapsed;
                particle->position.v[2] += particle->velocity.v[2] * elapsed;
                elapsed -= interval;

                /* Discard the oldest particle if the write cursor catches it. */
                if (effect[0x25] == ++*(s8 *)(effect + 0x2E)) effect[0x2E] = 0;
                ++*(s8 *)(effect + 0x2C);
                if (*(s8 *)(effect + 0x2D) == *(s8 *)(effect + 0x2E)) {
                    if (effect[0x25] == ++*(s8 *)(effect + 0x2D)) effect[0x2D] = 0;
                    --*(s8 *)(effect + 0x2C);
                }
                pos.v[0] += stepX;
                pos.v[1] += stepY;
                pos.v[2] += stepZ;
                scale += scaleStep;
                payload->field2C -= 1.0f;
            } while (payload->field2C > 1.0f);
            payload->position = pos;
            payload->field20 = elapsed;
        }
    }

    /* Carry every live particle by the owner displacement. */
    dx = *(f32 *)((u8 *)payload->binding.owner + 0x14) - payload->ownerPosition.v[0];
    dy = *(f32 *)((u8 *)payload->binding.owner + 0x18) - payload->ownerPosition.v[1];
    dz = *(f32 *)((u8 *)payload->binding.owner + 0x1C) - payload->ownerPosition.v[2];
    cursor = *(s8 *)(effect + 0x2E);
    while (cursor != *(s8 *)(effect + 0x2D)) {
        if (--cursor < 0) cursor = effect[0x25] - 1;
        active = &entries[cursor];
        active->position.v[0] += dx;
        active->position.v[1] += dy;
        active->position.v[2] += dz;
    }
    payload->ownerPosition.v[0] = *(f32 *)((u8 *)payload->binding.owner + 0x14);
    payload->ownerPosition.v[1] = *(f32 *)((u8 *)payload->binding.owner + 0x18);
    payload->ownerPosition.v[2] = *(f32 *)((u8 *)payload->binding.owner + 0x1C);
    return 1;
}

extern u8 D_80090CD4[];
extern u32 D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

extern f32 D_800DD1E8[], D_800DD1D8[];

/* Draw the attachment history as a strip with a horizontal, view-dependent width. */
Gfx *func_1519D9F4(u8 *owner, Gfx *output, s16 view) {
    Vtx *cursor;
    OwnerEffectPayload1519D030 *profile;
    AttachmentParticle1519D240 *entries;
    OwnerEffectPoint1519D030 position, previousPosition;
    s32 index, previous;
    u8 phase, previousPhase;
    s16 alpha, previousAlpha;
    u8 sync, factor;
    f32 widthZ, widthX, previousWidthZ, previousWidthX;
    Gfx *packet;
    s16 remaining;

    if (*(s8 *)(owner + 0x2C) >= 2) {
        func_151D5D60(owner + 0x84, view, owner[0x25] * 32 + 0xA0, &cursor, NULL);
        if (cursor != NULL) {
            AttachmentParticle1519D240 *entry;

            profile = *(OwnerEffectPayload1519D030 **)(owner + 0x98);
            entries = *(AttachmentParticle1519D240 **)(owner + 0x94);
            sync = 1;
            /* The four preset bytes are forward count/step and backward count/step.
             * Apply the backward fade to the opacity already written by the forward pass. */
            if (profile->binding.flags & 2) {
                s32 forwardIndex;
                factor = 0;
                remaining = profile->fadeInCount;
                forwardIndex = *(s8 *)(owner + 0x2D);
                /* Retail enters once even when the fade count initially equals zero. */
                do {
                    entries[forwardIndex].opacity = factor;
                    factor += profile->fadeInStep;
                    forwardIndex++;
                    if (forwardIndex == owner[0x25]) forwardIndex = 0;
                    remaining = (s16)(remaining - 1);
                } while (remaining != 0 && forwardIndex != *(s8 *)(owner + 0x2E));
            }
            if (profile->binding.flags & 4) {
                previous = *(s8 *)(owner + 0x2E) - 1;
                factor = 0;
                remaining = profile->fadeOutCount;
                if (previous < 0) previous = owner[0x25] - 1;
                do {
                    entries[previous].opacity = (entries[previous].opacity * factor) >> 8;
                    factor += profile->fadeOutStep;
                    previous--;
                    if (previous < 0) previous = owner[0x25] - 1;
                    remaining = (s16)(remaining - 1);
                } while (remaining != 0 && previous != *(s8 *)(owner + 0x2E));
            }
            output = func_15142E24(output, D_80090CD4, 0, 0, 0, 0, 31, 0, NULL, &sync, 3);
            output = func_15142C10(output, profile->field40, profile->field40, profile->field40, 255, &sync);
            output = func_1513F4E4(output, 6, &sync);
            output = func_15142B7C(output, 1, 0x160600);
            output = func_15142FBC(output, D_800D2C9C | 0x80000 | 0x2CA0, 0x5049D8, &sync);
            if (*(u16 *)(owner + 0x1E) & 2) {
                index = *(s8 *)(owner + 0x2E) - 1;
                if (index < 0) index = owner[0x25] - 1;
                previousPosition = *(OwnerEffectPoint1519D030 *)(owner + 0x10);
                entry = entries + index;
                previousPhase = entry->phase;
                previousWidthX = D_800DD1E8[view] * entry->scale;
                previousWidthZ = D_800DD1D8[view] * entry->scale;
                previousAlpha = (entry->opacity * entry->remaining) >> 8;
            } else {
                previous = *(s8 *)(owner + 0x2E) - 1;
                if (previous < 0) previous = owner[0x25] - 1;
                index = previous - 1;
                if (index < 0) index = owner[0x25] - 1;
                entry = entries + previous;
                previousPosition = entry->position;
                previousPhase = entry->phase;
                previousWidthX = D_800DD1E8[view] * entry->scale;
                previousWidthZ = D_800DD1D8[view] * entry->scale;
                previousAlpha = (entry->opacity * entry->remaining) >> 8;
            }
#if defined(__sgi) && !defined(__GNUC__)
            /* Join both endpoint paths before IDO schedules the current sample. */
loadStripSample:
#endif
            entry = entries + index;
            position = entry->position;
            alpha = (entry->opacity * entry->remaining) >> 8;
            phase = entry->phase;
            widthX = D_800DD1E8[view] * entry->scale;
            widthZ = D_800DD1D8[view] * entry->scale;
            cursor->v.ob[0] = (s32)(previousPosition.v[0] + previousWidthX);
            cursor->v.ob[1] = (s32)(previousPosition.v[1]);
            cursor->v.ob[2] = (s32)(previousPosition.v[2] - previousWidthZ);
            cursor->v.tc[0] = previousPhase << 6;
            cursor->v.tc[1] = 0x7C0;
#if defined(__sgi) && !defined(__GNUC__)
            /* Finish the texture coordinates before loading the vertex color. */
setStripColor:
#endif
            cursor->v.cn[0] = 255;
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = previousAlpha;
            cursor->v.flag = 0;
            cursor++;
            /* Interleave the second vertex coordinates with its independent color and UV stores for IDO. */
            cursor->v.ob[1] = (s32)(previousPosition.v[1]);
            cursor->v.tc[0] = previousPhase << 6;
            cursor->v.tc[1] = 0;
            cursor->v.cn[0] = 255;
            cursor->v.ob[2] = (s32)(previousPosition.v[2] + previousWidthZ);
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = previousAlpha;
            cursor->v.ob[0] = (s32)(previousPosition.v[0] - previousWidthX);
            cursor->v.flag = 0;
            cursor++;
            do {
                cursor->v.ob[0] = (s32)(position.v[0] + widthX);
                cursor->v.ob[1] = (s32)(position.v[1]);
                cursor->v.ob[2] = (s32)(position.v[2] - widthZ);
                cursor->v.tc[0] = phase << 6;
                cursor->v.tc[1] = 0x7C0;
                cursor->v.cn[0] = 255;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = alpha;
                cursor->v.flag = 0;
                cursor++;
                cursor->v.ob[0] = (s32)(position.v[0] - widthX);
                cursor->v.ob[1] = (s32)(position.v[1]);
                cursor->v.ob[2] = (s32)(position.v[2] + widthZ);
                cursor->v.tc[0] = phase << 6;
                cursor->v.tc[1] = 0;
                cursor->v.cn[0] = 255;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = alpha;
                cursor->v.flag = 0;
                cursor++;
                packet = output;
                gSPVertex(packet, cursor - 4, 4, 0);
                output++;
                packet = output++;
                gSP1Triangle(packet, 0, 1, 2, 0);
                packet = output++;
                gSP1Triangle(packet, 1, 3, 2, 0);
                if (previousPhase < phase) {
                    /* Preserve the unshifted pair for the next segment. */
                    memcpy(cursor, cursor - 2, sizeof(Vtx) * 2);
                    cursor[-2].v.tc[0] -= 0x4000;
                    cursor++;
                    cursor[-2].v.tc[0] -= 0x4000;
                    cursor++;
                }
                previous = index--;
                if (index < 0) index = owner[0x25] - 1;
                if (previous != *(s8 *)(owner + 0x2D)) {
                    /* Retail also reloads the outgoing position before the next pair. */
                    previousPosition = entries[previous].position;
                    entry = entries + index;
                    position = entry->position;
                    widthX = D_800DD1E8[view] * entry->scale;
                    widthZ = D_800DD1D8[view] * entry->scale;
                    previousPhase = phase;
                    phase = entry->phase;
                    alpha = (entry->opacity * entry->remaining) >> 8;
                }
            } while (previous != *(s8 *)(owner + 0x2D));
        }
    }
    return output;
}

/* Route matching owner-link events or retarget the bound link. */
void func_1519E1F4(u8 *record, s32 eventAddress, u8 command) {
    u8 *link;
    u8 *event;

    link = *(u8 **)(record + 0x98);
    event = (u8 *)eventAddress;
    if (command == 0) {
        if (*(s32 *)link == *(s32 *)event || link[4] == event[4]) {
            func_1519CFA0(record);
        }
    } else if (command == 6) {
        if (event[0] == link[0x4C]) {
            func_1519CFA0(record);
        }
    } else if (command == 7) {
        if (*(s32 *)link == *(s32 *)event || link[4] == event[4]) {
            func_1519CFA0(record);
        }
    } else if (command == 0x2D) {
        if (*(u8 **)event == *(u8 **)link) {
            *(u8 **)link = *(u8 **)(event + 4);
            link[4] = event[9];
        } else if (*(u8 **)(event + 4) == *(u8 **)link) {
            *(u8 **)link = *(u8 **)event;
            link[4] = event[8];
        }
    }
}

void func_15143134(f32 *, f32 *, u8 *);

/* Transform the bound point, then interpolate each coordinate from the origin. */
s32 func_1519E304(MatrixPointBinding *binding, f32 *output,
                 f32 x, f32 y, f32 z, f32 amount) {
    f32 transformed[3];
    struct255 *matrices = binding->owner->unk1D4;

    if (matrices == NULL) {
        return 0;
    }
    func_15143134(binding->point.v, transformed,
                  (u8 *)matrices + (u32)binding->matrixIndex * 64);
    output[0] = (transformed[0] - x) * amount + x;
    output[1] = (transformed[1] - y) * amount + y;
    output[2] = (transformed[2] - z) * amount + z;
    return 1;
}

/* Reset the effect group and start both presets with their controller. */
void func_1519E3BC(u8 *actor, s16 duration, u8 slot, s32 context) {
    func_1519E688();
    func_1519D030(actor, 3, 300, 0, slot, context);
    func_1519D030(actor, 4, 300, 0, slot, context);
    func_151491F4(duration, 6, -1, 1, 3, 0, slot, context);
}

/* Submit one owner-bound effect, then retire this callback record. */
void func_1519E464(OwnerEffectRecord1519E464 *record) {
    OwnerEffectPayload1519E464 *payload;
    u8 retire;
    u8 maskedFlags;
    u8 *effect;

    retire = 0;
    payload = &record->payload;
    if (((struct127 *)record->payload.owner)->interaction_state == 0) {
        retire = 1;
    }
    if (((struct127 *)payload->owner)->unique_id != payload->identity) {
        retire = 1;
    }
    if (retire == 0 && ((struct127 *)payload->owner)->unk1D4 != NULL) {
        maskedFlags = record->flags & 1;
        retire = 1;
        effect = func_1519D030(payload->owner, payload->preset,
            record->duration, maskedFlags, record->slot, record->context);
        if (effect != NULL) {
            if (func_1514ED3C(*(struct GameListNode **)(payload->owner + 0x2F4),
                    (s32)record, NULL) != 0) {
                func_1514EC1C((s32)effect, (s32)payload->owner, 0x10);
            }
        }
    }
    if (retire != 0) {
        record->duration = -1;
        record->flags |= 1;
    }
}

/* Retarget the payload owner link or release its matching actor. */
void func_1519E570(struct260 *owner, s32 eventAddress, u8 command) {
    PayloadOwnerLink *link = (PayloadOwnerLink *)((u8 *)owner + 0x28);
    PayloadOwnerLinkEvent *event = (PayloadOwnerLinkEvent *)eventAddress;

    if (command == 0) {
        if (event->before == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        if (link->owner == event->before) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = event->before;
            link->identity = event->before_identity;
        }
    }
}

void func_1519E61C(u8 *arg0, s32 arg1, u8 arg2) {
    if ((arg2 == 0) || (arg2 == 9)) {
        func_1516972C((struct102 *)arg0);
    }
}

void func_1519E65C(u8 arg0) {
    func_1519CF70(3);
    func_1519CF70(4);
}

void func_1519E688(void) {
    func_1519CF70(3);
    func_1519CF70(4);
    func_15147D64(0, 9);
}

void func_1519E6BC(u8 *arg0) {
    Packet1CA420 packet;

    func_1519E688();
    if (D_800E0920 == NULL) {
        packet.reserved = 0;
        packet.object = arg0;
        packet.code = arg0[0x3B];
        D_800E0920 = (u8 *)func_151491F4(0x12C, -1, 9, 0, 4, 12, 0xFF, 0);
        if (D_800E0920 != NULL) {
            memcpy(D_800E0920 + 0x28, &packet, sizeof(packet));
        }
    }
}

/* Retire an invalid owner link or transition it after the timed state ends. */
typedef struct {
    u8 *owner;
    u8 identity;
    u8 reserved5[3];
    s32 elapsed;
} OwnerTimeoutPayload1CA420;

void func_1519E754(u8 *record) {
    OwnerTimeoutPayload1CA420 *payload = (OwnerTimeoutPayload1CA420 *)(record + 0x28);
    u8 retire = 0;

    if (*(s32 *)payload->owner == 0) {
        retire = 1;
    }
    if (payload->identity != payload->owner[0x3B]) {
        retire = 1;
    }
    if (retire == 0) {
        payload->elapsed = (s32)((u32)payload->elapsed + (u32)D_800BE9E4);
        if (*(u16 *)(payload->owner + 0x84) != 0x7C) {
            retire = 1;
            if (payload->elapsed > 200) {
                func_1519E3BC(payload->owner, 300, record[0xC], record[1]);
            }
        }
    }
    if (retire != 0) {
        D_800E0920 = NULL;
        *(s16 *)(record + 0xE) = -1;
        record[0xD] |= 1;
    }
}

/* Retarget the payload link, or release this record and clear the global. */
void func_1519E818(struct260 *owner, s32 eventAddress, u8 command) {
    PayloadOwnerLink *link = (PayloadOwnerLink *)((u8 *)owner + 0x28);
    PayloadOwnerLinkEvent *event = (PayloadOwnerLinkEvent *)eventAddress;
    s32 code = command;

    if (command == 0) {
        s32 sameOwner = event->before == link->owner;

        if (sameOwner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
            D_800E0920 = NULL;
        }
    } else if (code == 0x2D) {
        u8 *first;

        if (link->owner == (first = event->before)) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = first;
            link->identity = event->before_identity;
        }
    }
}

s32 func_1519E8CC(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x28));
    func_1514933C(arg0);
}

s32 func_1519E8F8(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x28));
    func_15149368(arg0);
}

void func_1519E924(u8 *arg0) {
    D_800E0920 = 0;
    func_1514933C(arg0);
}

void func_1519E948(u8 *arg0) {
    D_800E0920 = 0;
    func_15149368(arg0);
}
