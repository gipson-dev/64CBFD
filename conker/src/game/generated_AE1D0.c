#include <ultra64.h>
#include "structs.h"
extern u8 D_800CC2D0[], D_800D121C[], D_8009BD30[];
s32 func_1508108C(u8 *);


/* Joint-local contact spheres use a ten-byte stride. */
typedef struct {
    u8 joint, priority;
    u16 radius;
    s16 x, y, z;
} ContactSphere;
extern u8 *D_800D1C90[];
extern ContactSphere *D_80086C60[];
extern u8 D_8009CBCC[];
extern f32 D_8009CBD8, D_8009CBDC;
f32 sinf(f32);
f32 cosf(f32);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Reject distant targets before transforming each sphere. A hit returns
 * the one-based joint number even when the target suppresses the effect. */
s32 func_15080D20(u8 *origin, u8 *target, s32 part, f32 forwardOffset, f32 radius, s32 queryMode) {
    f32 angle, sine, cosine;
    f32 oldX;
    s32 id;
    s32 i, count;
    ContactSphere *sphere, *base;
    f32 center[3];
    f32 limit;
    f32 dx, dy, dz;
    f32 local[3], world[3];
    f32 bound, height;
    u8 *matrices;

    forwardOffset *= *(f32 *)(origin + 0x14C);
    radius *= *(f32 *)(origin + 0x14C);
    angle = *(f32 *)(origin + 0xB8) * D_8009CBD8;
    sine = sinf(angle);
    cosine = cosf(angle);
    center[0] = 0.0f;
    center[1] = -forwardOffset * sine;
    center[2] = forwardOffset * cosine;
    angle = *(f32 *)(origin + 0x40) * D_8009CBDC;
    sine = sinf(angle);
    cosine = cosf(angle);
    oldX = center[0];
    center[0] = center[2] * sine + oldX * cosine;
    center[2] = center[2] * cosine + -oldX * sine;
    center[0] += *(f32 *)(origin + 0x14);
    center[1] += *(f32 *)(origin + 0x18);
    center[2] += *(f32 *)(origin + 0x1C);
    id = target[4];
    bound = (f32)(u32)*(u16 *)(D_800D1C90[id] + 0xE) * *(f32 *)(target + 0x14C);
    height = *(s16 *)(D_800D1C90[id] + 0x10);
    height *= *(f32 *)(target + 0x150);
    dy = center[1] - (*(f32 *)(target + 0x18) + height);
    dx = center[0] - *(f32 *)(target + 0x14);
    dz = center[2] - *(f32 *)(target + 0x1C);
    if (dy*dy + dx*dx + dz*dz > bound*bound) return 0;

    base = D_80086C60[part];
    count = D_8009CBCC[part];
    matrices = *(u8 **)(target + 0x1D4);
    i = 0;
    if (count > 0) {
        sphere = base;
        do {
            local[0] = sphere->x;
            local[1] = sphere->y;
            local[2] = sphere->z;
            func_15143134(local, world, matrices + sphere->joint * 64);
            dx = center[0] - world[0];
            dy = center[1] - world[1];
            dz = center[2] - world[2];
            limit = (f32)(u32)sphere->radius;
            limit = limit * *(f32 *)(target + 0x14C) + radius;
            if (!(dy*dy + dx*dx + dz*dz > limit*limit)) {
                if (!target[0x125]) {
                    func_1505D1C4(*(f32 *)(target + 0x14), *(f32 *)(target + 0x18),
                                  *(f32 *)(target + 0x1C), queryMode, (origin - D_800CC2D0) / 0x32C, 0, 0, 0);
                }
                return sphere->joint + 1;
            }
            sphere++;
        } while (++i != count);
    }
    return 0;
}

/* Return the first contact table index for this actor type. */
s32 func_1508108C(u8 *actor) {
    s32 i;
    for (i = 0; i < 23; i++) {
        if (actor[4] == *(u16 *)(D_8009BD30 + i * 4)) {
            return i;
        }
    }
    return -1;
}

extern u8 D_8009BD32[];
s32 func_151452C4(struct17 *, struct17 *, struct17 *, f32, struct17 *, struct17 *, f32 *, f32 *);

/* Reject rays outside the actor bound before testing individual joint spheres. */
s32 func_1508114C(u8 *actor, struct17 *origin, struct17 *direction,
    struct17 *entry, struct17 *exitPoint, struct17 *hitCenter, f32 *distance,
    s32 *index, s32 *joint, s32 *priority, s16 *offset) {
    s32 part;
    ContactSphere *base;
    s32 count;
    s32 i;
    s32 selected;
    f32 first, second;
    f32 radius;
    struct17 center, savedCenter, nearPoint, farPoint, local, savedNear, savedFar;
    ContactSphere *sphere;
    s32 bestPriority;
    s32 group;
    u8 *matrices;

    if (!*(u8 **)(actor + 0x1D4)) return -1;
    part = func_1508108C(actor);
    if (part == -1) return -1;
    group = D_8009BD32[part * 4];
    base = D_80086C60[group];
    count = D_8009CBCC[group];
    *distance = -1.0f;
    center.unk0 = *(f32 *)(actor + 0x14);
    center.unk4 = *(s16 *)(D_800D1C90[actor[4]] + 0x10) * *(f32 *)(actor + 0x150) + *(f32 *)(actor + 0x18);
    center.unk8 = *(f32 *)(actor + 0x1C);
    radius = *(f32 *)(actor + 0x150) * (f32)(u32)*(u16 *)(D_800D1C90[actor[4]] + 0xE);
    if (!func_151452C4(origin, direction, &center, radius, &nearPoint, &farPoint, &first, &second)) return 0;

    /* A closer intersection can replace a hit only at equal or higher priority. */
    bestPriority = -1;
    for (i = 0, sphere = base; i < count; i++, sphere++) {
        if (*(u32 *)(actor + 0x9C) & (1U << sphere->joint)) continue;
        matrices = *(u8 **)(actor + 0x1D4);
        local.unk0 = sphere->x;
        local.unk4 = sphere->y;
        local.unk8 = sphere->z;
        func_15143134((f32 *)&local, (f32 *)&center, matrices + sphere->joint * 64);
        if (func_151452C4(origin, direction, &center,
                *(f32 *)(actor + 0x14C) * (f32)(u32)sphere->radius, &nearPoint, &farPoint, &first, &second)) {
            if (*distance == -1.0f || (first < *distance && sphere->priority >= bestPriority)) {
                *distance = first;
                savedNear = nearPoint;
                savedFar = farPoint;
                savedCenter = center;
                selected = i;
                bestPriority = sphere->priority;
            }
        }
    }
    if (*distance == -1.0f) return 0;
    /* Retail reports the last test distance alongside the selected sphere's points. */
    *distance = first;
    *index = selected;
    sphere = base + selected;
    *priority = sphere->priority;
    *joint = sphere->joint;
    offset[0] = sphere->x;
    offset[1] = sphere->y;
    offset[2] = sphere->z;
    *entry = savedNear;
    /* IDO folds this jump between the entry and exit stores. */
    goto storeExitPoint;
storeExitPoint:
    *exitPoint = savedFar;
    if (hitCenter == NULL) goto done;
    *hitCenter = savedCenter;
done:
    return 1;
}

/* Find the first loaded actor of this type that passes the spatial query. */
s32 func_15081574(struct127 *origin, f32 forwardOffset, f32 radius,
    s32 *foundActorAddress, s32 queryMode, s32 actorType) {
    u8 *actor;
    s32 slot = 0;
    s32 part;
    s32 value;

    *foundActorAddress = 0;
    /* Scan the 25 actor slots up to the end marker. */
    do {
        actor = D_800CC2D0 + slot * 0x32C;
        if (*(s32 *)actor != 0 && *(void **)(actor + 0x1D4) != NULL &&
            actor[4] == actorType) {
            part = func_1508108C(actor);
            if (part != -1) {
                value = func_15080D20((u8 *)origin, actor, D_8009BD30[part * 4 + 2],
                    forwardOffset, radius, queryMode);
                if (value != 0) {
                    *foundActorAddress = (s32)actor;
                    return value;
                }
            }
        }
        slot++;
    } while (D_800D121C != D_800CC2D0 + slot * 0x32C);
    return 0;
}
