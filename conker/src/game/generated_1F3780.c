#include <ultra64.h>

/* Recovered effects and remaining assembly from asm/1F3780.s. */

void func_151C69CC(u8 *, f32 *, u8);

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1F3780/func_151C62D0.s")

void func_151C6974(s32 arg0, u8 arg1, s32 arg2) {
    func_151C69CC((u8 *)arg0, (f32 *)arg2, 0);
}

void func_151C69A0(s32 arg0, u8 arg1, s32 arg2) {
    func_151C69CC((u8 *)arg0, (f32 *)arg2, 1);
}


extern s32 D_800AAB00[];
typedef struct { f32 x, y, z; } TrailVector151C6A28;
extern TrailVector151C6A28 D_800AAB08[];
void func_15143134(f32 *, f32 *, u8 *);

/* Transform the selected local point by its corresponding actor matrix. */
void func_151C69CC(u8 *actor, f32 *output, u8 index) {
    u8 *matrix = *(u8 **)(actor + 0x1D4) + D_800AAB00[index];

    func_15143134(&D_800AAB08[index].x, output, matrix);
}


typedef struct { u32 header[2]; TrailVector151C6A28 start; u8 pad[24]; TrailVector151C6A28 end; u8 rest[33]; u8 count; u8 tail[10]; } TrailRecord151C6A28;
extern f32 D_800AAC08, D_800AAC0C;
extern TrailVector151C6A28 D_800AAB38[], D_800AAB50[];
s32 func_15142A5C(s32 *);
void func_151D5148(u8 *);
void func_15145EA4(TrailVector151C6A28 **, TrailVector151C6A28 **, void *, s32);
void func_151D3F14(TrailVector151C6A28 *, u8, s32);
void func_151D4408(TrailVector151C6A28 *, TrailVector151C6A28 *, void *, u8 *, f32, u8, s32);
void func_151C6D70(u8 *, u8, TrailVector151C6A28 *, s16, u8, s32);
s32 func_1514ECE0(void *, s32, u8 **);
void func_150F7470(TrailVector151C6A28 *, s32, s32, s32, s32, TrailRecord151C6A28 *, f32, f32, f32, u8 *,
                   s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* Transform the attachment on the selected side, then emit a private
 * trail copy so extending its endpoint cannot alter the saved samples. */
void func_151C6A28(u8 *actor, u8 side, volatile u8 slot, s32 context) {
    TrailVector151C6A28 origin, base, dir;
    u8 *matrix;
    TrailVector151C6A28 *in[3], *out[3];
    u8 *state;
    TrailVector151C6A28 end;
    u8 *record;

    TrailRecord151C6A28 *trail;
    f32 x, y, z;
    TrailRecord151C6A28 copy;
    if (!actor) goto done;
    if (side >= 2) goto done;
    if (func_15142A5C((s32 *)actor)) goto done;
    func_151D5148(actor);
    matrix = *(u8 **)(actor + 0x1D4);
    if (!matrix) goto done;
    matrix = D_800AAB00[side] + matrix;
    in[0] = &D_800AAB08[side];
    in[1] = &D_800AAB38[side];
    in[2] = &D_800AAB50[side];
    out[0] = &origin;
    out[1] = &base;
    out[2] = &dir;
    func_15145EA4(in, out, matrix, 3);
    dir.x -= base.x;
    dir.y -= base.y;
    dir.z -= base.z;
    func_151D3F14(&origin, slot, context);
    func_151D4408(&base, &dir, matrix, actor, 1.0f, slot, context);
    /* Reload the original side byte for the attachment callback. */
    func_151C6D70(actor, *(u8 *)&side, &origin, -1, slot, context);
    if (!func_1514ECE0(*(void **)(actor+0x2F4), 27, &record)) goto done;
    state = *(u8 **)(record+16);
    /* Reuse the matrix cursor for the effect payload after the last transform. */
    matrix = state + 0x28;
    if (!(state[0x9C]&1)) goto done;
    trail = (TrailRecord151C6A28 *)(matrix+16);
    if (!matrix[0x69]) goto done;
    /* A single sample uses the start point without extrapolation. */
    if (trail->count >= 2) {
        f32 scale;
        x = trail->start.x-origin.x;
        y = trail->start.y-origin.y;
        scale = 1.1f;
        z = trail->start.z-origin.z;
        end.x = x*scale+origin.x;
        end.y = y*scale+origin.y;
        end.z = z*scale+origin.z;
    } else {
        end = trail->start;
    }
    copy = *trail;
    copy.end = end;
    func_150F7470(&origin, 0, 0, 0, 0, &copy, D_800AAC08, D_800AAC0C, 500.0f,
                  actor, 0, trail->count >= 2 ? 0 : 1, 1, 0, 26, -1, 0, 1, slot, context);
done:
    return;
}

extern f32 D_800AAC10, D_800AAC14, D_800AAC18, D_800AAC1C, D_800AAC20;
extern TrailVector151C6A28 D_800AAB20[];
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_15102B38(u8 *, u8, TrailVector151C6A28 *, TrailVector151C6A28 *, f32 *,
                   s16, u8, f32, TrailVector151C6A28 *, u8, s32, s16, u8, s32);

/* Select both endpoints by side and preserve the second integer draw. */
void func_151C6D70(u8 *owner, u8 side, TrailVector151C6A28 *origin, s16 variant, u8 slot, s32 context) {
    f32 scale[2];
    f32 angle;
    s32 random[2];

    scale[1] = func_150ADA68() * D_800AAC10 + D_800AAC14;
    scale[0] = func_150ADA68() * D_800AAC18 + D_800AAC1C;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    angle = func_150ADA68() * 270.0f;
    func_15102B38(owner, (u32)D_800AAB00[side] >> 6, &D_800AAB08[side], &D_800AAB20[side],
                  scale, (random[0] & 3) + 6, 255, angle + D_800AAC20,
                  origin, 255, 0, variant, slot, context);
}

#include "libc/string.h"

/* Only the observed source prefix is described here. */
typedef struct {
    u8 retained00[0x3B];
    u8 identity;
} OwnerEffectSource151C6EA0;
typedef struct { f32 x, y, z; } OwnerEffectVector151C6EA0;
typedef struct {
    f32 scale[2];
    f32 extent[2];
    OwnerEffectVector151C6EA0 direction;
    f32 unitScale[3];
    OwnerEffectVector151C6EA0 position;
    OwnerEffectVector151C6EA0 velocity;
    OwnerEffectVector151C6EA0 reference;
    f32 zero4C;
    u32 flags;
    s16 lifetime;
    u16 resourceId;
    u8 zero58, padding59[3];
    u32 zero5C;
    u8 value60, value61, zero62, zero63, zero64, zero65, zero66, zero67, value68;
    s8 sentinel69;
    u8 value6A, padding6B;
    OwnerEffectSource151C6EA0 *owner;
    u8 sourceIdentity, padding71;
    u16 value72, value74;
    u8 padding76[2];
    u32 zero78;
} OwnerEffectDescriptor151C6EA0;
/* Natural alignment keeps the payload byte separate from its descriptor. */
typedef struct {
    u8 initialPayload;
    OwnerEffectDescriptor151C6EA0 descriptor;
} OwnerEffectWorkspace151C6EA0;

typedef struct ExtendedState15F680 ExtendedState15F680;
extern OwnerEffectVector151C6EA0 D_800A5480;
void *func_1513264C(u8 *, s32, s32, ExtendedState15F680 *, s32, u8, s32);

/* Submit the owner-linked descriptor and clear its single payload byte.
 * Preserve the unwritten descriptor padding and the separate byte's lifetime. */
void func_151C6EA0(OwnerEffectSource151C6EA0 *source, u8 slot, s32 context) {
    OwnerEffectWorkspace151C6EA0 workspace;
    u8 *result;

    workspace.initialPayload = 0;
    workspace.descriptor.scale[0] = 1.0f;
    workspace.descriptor.scale[1] = 1.0f;
    workspace.descriptor.extent[1] = 1.0f;
    workspace.descriptor.extent[0] = 1.0f;
    workspace.descriptor.direction = D_800A5480;
    workspace.descriptor.unitScale[0] = 1.0f;
    workspace.descriptor.unitScale[1] = 1.0f;
    workspace.descriptor.unitScale[2] = 1.0f;
    workspace.descriptor.position = D_800A5480;
    workspace.descriptor.velocity = D_800A5480;
    workspace.descriptor.reference = D_800A5480;
    workspace.descriptor.zero4C = 0.0f;
    workspace.descriptor.flags = 0x11900;
    workspace.descriptor.lifetime = 300;
    workspace.descriptor.resourceId = 15;
    workspace.descriptor.zero58 = 0;
    workspace.descriptor.zero5C = 0;
    workspace.descriptor.value60 = 100;
    workspace.descriptor.value61 = 23;
    workspace.descriptor.zero62 = 0;
    workspace.descriptor.zero63 = 0;
    workspace.descriptor.zero64 = 0;
    workspace.descriptor.zero65 = 0;
    workspace.descriptor.zero66 = 0;
    workspace.descriptor.zero67 = 0;
    workspace.descriptor.value68 = 5;
    workspace.descriptor.sentinel69 = -1;
    workspace.descriptor.value6A = 1;
    workspace.descriptor.owner = source;
    workspace.descriptor.sourceIdentity = source->identity;
    workspace.descriptor.value72 = 1;
    workspace.descriptor.value74 = 255;
    workspace.descriptor.zero78 = 0;
    result = func_1513264C((u8 *)&workspace.descriptor, 3, 255, NULL, 1, slot, context);
    if (result != NULL) {
        memcpy(result + 0x170, &workspace.initialPayload, 1);
    }
}


typedef struct {
    u8 pad00[0x4C];
    f32 scale;
    u8 pad50[0x34];
    u16 kind;
} Effect151C7038;
typedef struct {
    u8 pad00[0x60];
    u32 flags;
    u8 pad64[0x0C];
    u8 intensity;
    u8 pad71[0x0B];
    Effect151C7038 *effect;
} Owner151C7038;
s32 func_15142A5C(s32 *effect);

/* Update effect status and scaled intensity for effect type 0xE9. */
s32 func_151C7038(Owner151C7038 *owner) {
    Effect151C7038 *effect = owner->effect;
    f32 intensity;

    if (effect->kind != 0xE9) {
        return 0;
    }
    if (func_15142A5C((s32 *)effect) != 0) {
        owner->flags |= 0x20000;
    } else {
        owner->flags &= ~0x20000;
    }
    intensity = effect->scale * 35.0f;
    if (intensity > 255.0f) {
        intensity = 255.0f;
    } else if (intensity < 0.0f) {
        intensity = 0.0f;
    }
    owner->intensity = (u32)intensity;
    return 1;
}
