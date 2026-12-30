#include <ultra64.h>
#include "structs.h"
extern u16 D_800BE598[];
extern u8 D_800BE590;
extern u8 D_800CC2D0[];
extern u8 D_800BE616;
extern s32 D_800BE9F0;
extern u8 D_800D2100;
extern u8 D_800D2101;
extern s32 func_1507DF10();
extern s32 func_150ADA20();
void func_150843AC(u8 *, s32);

typedef struct {
    struct127 *target;
    f32 distance;
    struct17 entry, center, exitPoint, origin, direction;
    u8 surface[0x12];
    s16 joint;
    u8 priority, kind, sphere, pad5B;
    u8 *object;
    s32 detail;
} RayTrace;

extern f32 D_8009CBE0;
extern u8 *D_800DBEF4;
extern s32 (*D_80086C90[])(u8 *, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, u8 **, void *,
    f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, f32);
s32 func_1508114C(u8 *, struct17 *, struct17 *, struct17 *, struct17 *,
    struct17 *, f32 *, s32 *, s32 *, s32 *, s16 *);
s32 func_15081C20(struct17 *, struct17 *, struct127 *, struct17 *, struct17 *, f32 *, f32 *);

/* Keep the closest world or actor intersection strictly inside the trace limit. */
void func_15081690(struct127 *owner, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz,
    RayTrace *hit, f32 limit, s32 skipWorld, s32 skipActors, s32 boundsOnly,
    s8 filter, s32 context, s32 excluded) {
    u8 *surface;
    f32 worldX, worldY, worldZ, distance, farDistance;
    s32 priority, joint;
    s16 offset[3];
    s32 i;
    struct127 *actor;
    s32 selected;
    s32 ignore;
    s32 result;
    u8 linked[25];
    struct17 entry, exitPoint, center, origin, direction;
    s32 sphere, object;

    selected = -1;
    origin.unk0 = x;
    origin.unk4 = y;
    origin.unk8 = z;
    direction.unk0 = dx;
    direction.unk4 = dy;
    direction.unk8 = dz;
    hit->distance = -1.0f;
    hit->target = NULL;
    hit->kind = 0;
    hit->origin = origin;
    hit->direction = direction;
    hit->object = NULL;
    hit->detail = 0;
    if (limit == 0.0f) limit = D_8009CBE0;
    if (owner) ignore = owner->unk124 - 1;
    else ignore = -1;

    /* Map each one-based link back to the actor that owns it. */
    bzero(linked, sizeof(linked));
    for (i = 0; i < 25; i++) {
        actor = &((struct127 *)D_800CC2D0)[i];
        if (!actor->interaction_state) continue;
        if (actor->unk65) linked[actor->unk65 - 1] = i + 1;
    }
    if (!skipWorld) {
        if (func_150AC9C0(x, y, z, dx, dy, dz, &surface, hit->surface,
                &worldX, &worldY, &worldZ, &distance, &object, &hit->detail, 0.0f) && distance < limit) {
            hit->distance = distance;
            hit->kind = 1;
            hit->entry.unk0 = worldX;
            hit->entry.unk4 = worldY;
            hit->entry.unk8 = worldZ;
            hit->exitPoint = hit->entry;
            if (object != -1) hit->object = D_800DBEF4 + object * 160;
            else hit->object = NULL;
        }
    }
    if (!skipActors) {
        for (i = 0; i != 25; i++) {
            if ((1U << i) & excluded) continue;
            if (ignore == i) continue;
            actor = &((struct127 *)D_800CC2D0)[i];
            if (!actor->interaction_state) continue;
            if (actor->unk5 == 3) continue;
            if (actor == owner) continue;
            if (!(actor->unkF8 & 0x40)) continue;
            if (filter != -1 && !D_80086C90[filter]((u8 *)actor, (s32)owner, context)) continue;
            if (!boundsOnly) {
                result = func_1508114C((u8 *)actor, &origin, &direction, &entry, &exitPoint,
                    &center, &distance, &sphere, &joint, &priority, offset);
                if (result > 0 && distance < limit &&
                    (hit->distance == -1.0f || distance < hit->distance) && selected != linked[i]) {
                    hit->distance = distance;
                    hit->target = actor;
                    hit->priority = priority;
                    hit->joint = joint;
                    hit->entry = entry;
                    hit->center = center;
                    hit->sphere = sphere;
                    hit->exitPoint = exitPoint;
                    hit->kind = 3;
                    selected = i + 1;
                }
                /* Only an unavailable joint query falls back to the actor bound. */
                if (result != -1) continue;
            }
            if (func_15081C20(&origin, &direction, actor, &entry, &exitPoint, &distance, &farDistance)
                && distance < limit && (hit->distance == -1.0f || distance < hit->distance)
                && selected != linked[i]) {
                hit->distance = distance;
                hit->target = actor;
                hit->entry = entry;
                hit->exitPoint = exitPoint;
                hit->kind = 2;
                selected = i + 1;
            }
        }
    }
}

s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
s32 func_151452C4(struct17 *, struct17 *, struct17 *, f32, struct17 *, struct17 *, f32 *, f32 *);
f32 func_15143E64(f32 *);

/* Intersect in scaled space, then measure both hits from the original origin. */
s32 func_15081C20(struct17 *origin, struct17 *direction, struct127 *actor,
                  struct17 *first, struct17 *second, f32 *firstDistance, f32 *secondDistance) {
    struct17 center;

    center.unk0 = actor->x_position;
    center.unk4 = actor->y_position + actor->unkD6;
    center.unk8 = actor->z_position;

    {
        struct17 scaledOrigin;
        struct17 scaledDirection;
        struct17 scaledCenter;
        f32 scale;
        f32 inverse;

        scale = actor->unkDC;
        inverse = actor->unkE0;
        scaledOrigin.unk0 = origin->unk0;
        scaledOrigin.unk4 = origin->unk4 * scale;
        scaledOrigin.unk8 = origin->unk8;
        scaledDirection.unk0 = direction->unk0;
        scaledDirection.unk4 = direction->unk4 * scale;
        scaledDirection.unk8 = direction->unk8;
        if (!func_15145128(&scaledDirection, &scaledDirection, NULL, NULL)) {
            return 0;
        }

        scaledCenter.unk0 = center.unk0;
        scaledCenter.unk4 = center.unk4 * scale;
        scaledCenter.unk8 = center.unk8;
        if (!func_151452C4(&scaledOrigin, &scaledDirection, &scaledCenter, actor->unkD2,
                           first, second, firstDistance, secondDistance)) {
            return 0;
        }

        first->unk4 *= inverse;
        second->unk4 *= inverse;
    }

    {
        f32 delta[3];

        delta[0] = first->unk0 - origin->unk0;
        delta[1] = first->unk4 - origin->unk4;
        delta[2] = first->unk8 - origin->unk8;
        *firstDistance = func_15143E64(delta);
        delta[0] = second->unk0 - origin->unk0;
        delta[1] = second->unk4 - origin->unk4;
        delta[2] = second->unk8 - origin->unk8;
        *secondDistance = func_15143E64(delta);
    }
    return 1;
}

s32 func_15081E0C(u8 *arg0, u16 arg1, u8 arg2) {
    if (D_800BE616 != 0) {
        return;
    }
    if (arg0[0x1CA] != 0) {
        arg0[0x1CA] = 7;
    }
    if ((arg2 == 0) || (arg1 != 0xA)) {
        func_1507DF10(arg0, arg1);
    }
}

typedef struct {
    u8 pad, flags, state, reserved[3];
    s16 x, y, z;
    u8 padding[28];
    u8 identity;
    u8 tail[7];
} IndexRecord15083E0C;
extern IndexRecord15083E0C *D_800D20FC;
extern u8 *D_800D210C;
extern u16 *D_800D2110;
extern u8 D_800BE9A0;
extern s8 D_8008FD8C;
extern u8 D_800D2138[];
extern s32 D_80082FA0;
extern u8 *D_800BE628;
extern f32 D_800D9C10[][4][4];
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);
s32 func_15082A44(u8 *, s32, s32, s32, s32);

/* Defer a spawn while its timer runs or a view still covers the record.
 * The first five slots bypass the actor proximity test. */
s32 func_150825C0(s32 index, u8 *unused) {
    s32 j;
    s32 i;
    u16 flags;
    u8 blocked;

    typedef struct {u8 bytes[0x32C];} ActorSlot;
    ActorSlot *actor;
    f32 distance, dx, dz;
    if (D_800D210C[index]) return 0;
    if (D_800D20FC[index].state == 1) return 0;
    if (D_800D20FC[index].x == 0x7FFF) return 0;
    if (D_800D2110[index]) {
        if (D_800D2110[index] <= D_800BE9A0) D_800D2110[index] = 0;
        else D_800D2110[index] -= D_800BE9A0;
        return 0;
    }
    flags = D_800D20FC[index].flags;
    if (index >= 5 && (D_800D20FC[index].flags & 6)) {
        if ((flags & 6) == 2) distance = 422500.0f;
        else if ((flags & 6) == 4) distance = 1690000.0f;
        else distance = 7562500.0f;
        blocked = 1;

        for (j = 0; j < D_8008FD8C; j++) {
            actor = &((ActorSlot *)D_800CC2D0)[j];
            if (!*(s32 *)actor) continue;
            if (actor->bytes[0x127] == 255) continue;
            if (*(u16 *)(D_800D2138 + 0x208) & (1U << (actor->bytes[0x127]))) {
                dx = *(f32 *)(actor->bytes + 0x14) - D_800D20FC[index].x;
                dz = *(f32 *)(actor->bytes + 0x1C) - D_800D20FC[index].z;
                dx *= dx;
                dz *= dz;
                if (dx + dz <= distance) {
                    blocked = 0;
                    break;
                }
            }
        }
        if (blocked) return 0;
    }
    if (flags & 8) {
        blocked = 1;
        for (i = 0; i <= D_80082FA0; i++) {
            if (func_150A6360(D_800BE628 + i * 0x180, D_800D9C10[i],
                              D_800D20FC[index].x, D_800D20FC[index].y + 150,
                              D_800D20FC[index].z, 150.0f, 150.0f, 20000.0f)) blocked = 0;
        }
        if (!blocked) return 0;
    }
    return func_15082A44((u8 *)&D_800D20FC[index], index, 0, 0, 0);
}

s32 func_1508295C(s32 arg0, u8 *arg1, s32 arg2) {
    s32 start;
    s32 i;
    s32 end;

    if (arg2 != 0) {
        start = 0;
        end = D_800D2101;
    } else {
        start = D_800D2101;
        end = D_800D2100;
    }

    if (start < end) {
        i = start;
        do {
            func_150825C0(i, arg1);
            i++;
        } while (i != end);
    }
}

void func_150829D8(u8 *arg0) {
    u8 *temp_v0;

    *(u32 *)(arg0 + 0xF8) &= 0xF7FFFFFD;
    *(u32 *)(arg0 + 0xF8) |= 4;
    temp_v0 = *(u8 **)(arg0 + 0x31C);
    if ((temp_v0 != NULL) && (temp_v0[0x56] == 0)) {
        switch (D_800BE9F0) {
            case 0:
            case 10:
            case 14:
            case 18:
            case 19:
            case 25:
            case 27:
            case 44:
            case 60:
            case 61:
            case 66:
            case 67:
            case 68:
                break;
            default:
                *(u32 *)(arg0 + 0xF8) |= 2;
                break;
        }
    }
}

extern u8 D_80099AC4[];
extern f32 D_8009CC28;
void func_150D728C(void *, struct17 *, struct17 *, u8, s32);
s32 func_150EB484(f32 *, f32 *, f32 *);
void func_15104608(f32, f32, f32, s32);
void func_1506AC8C(struct127 *, s32, void *);
void func_151D3480(f32 *, f32 *, void *, u8, u8, s32);
void func_15145974(struct17 *, f32 *, f32 *);
void func_150B5C38(struct17 *, u8, s32);
void func_150B6754(u8, s32);
void func_1507DE4C(struct127 *);
void func_15060A9C(s32, struct127 *);
void func_15138C80(u8 *, u8, s32);
void func_15060A30(s32, struct127 *);
u8 *func_150335C8(u8 *, u8 *, s32, s32, s32, s32);
void func_15137610(u8 *, f32 *, f32 *, f32 *, u8, s32);
void func_150D7120(struct17 *, u8, s32);
s32 func_1505D024(struct127 *, s32, u16, s32);

/* Resolve a trace as a miss (0), world impact (1), or actor impact (2). */
s32 func_15081E78(struct127 *owner, RayTrace *hit, s32 weapon) {
    s32 damage;
    f32 yaw, pitch;
    u8 emit;
    struct127 *target;
    s32 effect;
    s32 dead;
    s32 distant;
    s32 material;
    struct17 result, start, end;
    struct127 attachment;

    emit = 1;
    if (owner->unk31C) owner->unk31C->unk1AA++;
    if (hit->kind == 0) return 0;
    if (hit->kind == 1) {
        switch (weapon) {
            case 18: material = 4; break;
            case 6: material = 0; break;
            case 2: material = 1; break;
            case 7: material = 5; break;
            case 11: material = 3; break;
            case 12: material = 2; break;
            case 13:
                material = -1;
                func_150D728C(hit->surface, &hit->entry, &hit->direction, 255, 1);
                break;
            case 5:
                if (D_800BE9F0 == 14) {
                    start.unk0 = hit->entry.unk0 + hit->direction.unk0 * 5.0f;
                    start.unk4 = hit->entry.unk4 + hit->direction.unk4 * 5.0f;
                    start.unk8 = hit->entry.unk8 + hit->direction.unk8 * 5.0f;
                    end.unk0 = hit->entry.unk0 - hit->direction.unk0 * 5.0f;
                    end.unk4 = hit->entry.unk4 - hit->direction.unk4 * 5.0f;
                    end.unk8 = hit->entry.unk8 - hit->direction.unk8 * 5.0f;
                    func_150EB484((f32 *)&start, (f32 *)&end, (f32 *)&result);
                }
                /* fall through */
            case 9:
            case 10:
                material = -1;
                func_15104608(hit->entry.unk0, hit->entry.unk4, hit->entry.unk8, owner->unk124);
                func_1506AC8C(owner, 2, NULL);
                break;
            default: material = 5; break;
        }
        if (material != -1) func_151D3480((f32 *)&hit->entry, (f32 *)&hit->direction, hit->surface, material, 255, 1);
        return 1;
    }
    target = hit->target;
    if (weapon == 5 || weapon == 9 || weapon == 10) func_1506AC8C(owner, 3, NULL);
    if (!target->health) dead = 1;
    else dead = 0;
    if ((target->immune || target->stunned) && !dead) return 2;
    distant = 0;
    damage = D_80099AC4[weapon];
    if (weapon == 7 && D_800BE9F0 == 43) damage = 39;
    func_15145974(&hit->direction, &yaw, &pitch);
    if (hit->kind == 2U) {
        if (target->id == 148) {
            emit = 0;
            func_150B5C38(&hit->entry, 255, 1);
            func_150B6754(255, 1);
        }
    } else if (hit->kind == 3U) {
        if (!D_800BE616 && (target->id == 159 || target->id == 160) && hit->distance > 1000.0f) distant = 1;
        /* A priority-10 joint only triggers the special reaction once per actor state. */
        if (hit->priority == 10 && (!target->unk31C || !*((u8 *)target->unk31C + 0x1AD)) && !distant) {
            if (weapon != 2 && weapon != 18 && weapon != 11 && weapon != 12) {
                func_1507DE4C(target);
                if (target->unk31C) *((u8 *)target->unk31C + 0x1AD) = 1;
                if (target->id == 128 && hit->sphere == 0 && hit->center.unk4 < hit->entry.unk4 - 5.5f) {
                    func_15060A9C((func_150ADA20() & 7) + 739, target);
                }
                func_15138C80((u8 *)target, 255, 1);
                damage = 32;
                if ((target->id == 159 || target->id == 160) && target->unk2EC) damage = 61;
                func_15060A30(170, target);
            } else {
                func_15060A30(263, target);
            }
            if (weapon != 11 && weapon != 12 && target->health) target->health = 1;
        } else if (target->id == 159 || target->id == 160) {
            func_15081E0C((u8 *)target, hit->priority, distant);
        }
        switch (weapon) {
            case 2: effect = 42; break;
            case 18: effect = 34; break;
            case 12: effect = 107; break;
            case 11: effect = 109; break;
            default: effect = 0; break;
        }
        if (effect && target->health < 2) {
            attachment.x_position = hit->entry.unk0;
            attachment.y_position = hit->entry.unk4;
            attachment.z_position = hit->entry.unk8;
            attachment.unk40 = yaw + 180.0f;
            attachment.unkB8 = pitch;
            attachment.unkC4 = 0.0f;
            attachment.xz_scale = target->xz_scale;
            attachment.y_scale = target->y_scale;
            func_150335C8((u8 *)&attachment, (u8 *)target, effect, (u16)hit->joint, 1, 0);
            if (hit->priority == 10) damage = 32;
        }
    }
    if (emit) func_15137610((u8 *)hit->target, (f32 *)&hit->entry, (f32 *)&hit->exitPoint, (f32 *)&hit->direction, 255, 1);
    if (weapon == 13) func_150D7120(&hit->entry, 255, 1);
    /* Dead targets still receive impact effects. Only living targets take damage. */
    if (!dead) {
#if defined(__sgi) && !defined(__GNUC__)
        func_1505D024(target, damage | 0x80000, (u16)((yaw - 90.0f) * D_8009CC28), owner - (struct127 *)D_800CC2D0);
#else
        /* IDO returns all ones when the truncated angle is outside unsigned range. */
        f32 angle = (yaw - 90.0f) * D_8009CC28;
        u32 packed = angle > -1.0f && angle < 4294967296.0f ? (u32)angle : (u32)-1;
        func_1505D024(target, damage | 0x80000, (u16)packed, owner - (struct127 *)D_800CC2D0);
#endif
    }
    return 2;
}

extern s16 D_800D2132;
extern s8 D_8008FE44[], D_800D2130;
extern u8 D_800C67F0, D_80038080, D_800D2040[], D_800A7230[], D_800A7240[];
void func_1505F188(struct127 *);
u8 *func_1505ED34(void);
void func_15084488(u8 *, s32, s32);
void *allocate_memory(s32, s32, s32, s32);
void func_1506160C(struct127 *, u8, u8, u8, u8);
s32 func_151E5F64(s32);
void func_150839B8(u8 *, s32, u8 *);
void func_150837D4(s32, s32, s32);
s32 func_150838EC(u8 *, s32, s32, f32);
s32 func_1503DA9C(u8 *, s32, s32, s32);
u8 *func_15083568(u8 *, s32, f32, s32);
s32 func_150859AC(s16, s16);
void func_15083384(struct127 *, s32);
void func_150832AC(u8 *);
s32 func_15084CB0(s32);
s32 func_1514D15C(u8 *);
s32 func_150849A0(u8 *);
void func_15084C30(struct127 *);
/* Claim an actor slot and initialize it from a 0x30-byte spawn record.
 * The return value is one-based. Zero indicates a busy record or a full pool. */
s32 func_15082A44(u8 *record, s32 index, s32 variant, s32 context, s32 requestedSlot) {
    s32 identity;
    s32 slot;
    s32 result;
    s32 selector;
    s32 needsExtension;
    s32 player;
    u8 value;
    u8 resourceCount;
    u8 *buffer;
    u8 *actor;

    if (D_800D210C[index] & ~0x80) {
        return 0;
    }
    identity = (s32) record[0x4];

    /* Explicit slots are one-based. Player records otherwise own fixed slots. */
    if (requestedSlot != 0) {
        buffer = (requestedSlot * 0x32C) - 0x32C + D_800CC2D0;
        actor = buffer;
        func_1505F188((struct127 *)buffer);
    } else if ((index != -1) && (index < D_8008FD8C)) {
        buffer = (index * 0x32C) + D_800CC2D0;
        actor = buffer;
        func_1505F188((struct127 *)buffer);
    } else {
        actor = func_1505ED34();
    }
    slot = (s32) (actor - D_800CC2D0) / 812;
    if (slot == 0x19) {
        return 0;
    }

    /* Record the slot and preserve the high bit for deferred cleanup. */
    if (index != -1) {
        if ((*(u16 *)(record + 0x0)) & 0x21) {
            D_800D210C[index] = slot + 1;
        } else {
            D_800D210C[index] = slot + 0x81;
        }
        actor[0x13F] = index;
        if (index < D_8008FD8C) {
            actor[0x127] = index;
        } else {
            actor[0x127] = -1;
        }
    }

    (*(u8 **)(actor + 0x144)) = record;
    result = slot + 1;
    func_15084488(record, actor[0x13F], context);

    if ((slot < D_8008FD8C) || (identity == 0x98) || (identity == 0x28)) {
        buffer = allocate_memory(0x1C0, 1, 0, 0);
        (*(u8 **)(actor + 0x31C)) = buffer;
        bzero(buffer, 0x1C0);
        (*(f32 *)((*(u8 **)(actor + 0x31C)) + 0x1B8)) = 5.0f;
    }

    /* Seed scale, position and movement history before dispatching commands. */
    actor[0x3B] = record[0x28];
    actor[0x1D0] = 2;
    (*(f32 *)(actor + 0x14C)) = (f32) (*(f32 *)(record + 0x20));
    (*(f32 *)(actor + 0x150)) = (f32) (*(f32 *)(record + 0x24));
    (*(f32 *)(actor + 0x154)) = (f32) (*(f32 *)(record + 0x20));
    (*(f32 *)(actor + 0x158)) = (f32) (*(f32 *)(record + 0x24));
    (*(s32 *)(actor + 0x0)) = (s32) record[0x3];
    (*(f32 *)(actor + 0x14)) = (f32) (*(s16 *)(record + 0x6));
    (*(f32 *)(actor + 0x18)) = (f32) (*(s16 *)(record + 0x8));
    (*(f32 *)(actor + 0x1C)) = (f32) (*(s16 *)(record + 0xA));
    (*(f32 *)(actor + 0x2C)) = (f32) (*(f32 *)(actor + 0x14));
    (*(f32 *)(actor + 0x30)) = (*(f32 *)(actor + 0x18));
    (*(f32 *)(actor + 0x1CC)) = (*(f32 *)(actor + 0x18));
    (*(f32 *)(actor + 0x34)) = (f32) (*(f32 *)(actor + 0x1C));
    actor[0x212] = 0xFF;
    actor[0x20F] = 0xFF;
    actor[0x210] = 0xFF;
    actor[0x211] = 0xFF;
    actor[0x128] = -1;
    if (((*(u16 *)record) & 6) || ((*(u16 *)record) & 4) || ((*(u16 *)record) & 2)) {
        func_1506160C((struct127 *)actor, 4, 0, 0, 0);
    }
    actor[0x232] = record[0xD];
    if ((index < D_8008FD8C) && (D_8008FE44[index] == -2)) {
        (*(u8 *)((*(u8 **)(actor + 0x31C)) + 0x84)) = 1;
        actor[0x232] = 1U;
    }
    if (actor[0x127] != 0xFF) {
        actor[0x128] = func_151E5F64(actor[0x127]);
        (*(u8 *)((*(u8 **)(actor + 0x31C)) + 0x19A)) = (s8) D_800D2130;
        (*(u8 *)((*(u8 **)(actor + 0x31C)) + 0x1AF)) = 0x40;
        (*(s8 *)((*(u8 **)(actor + 0x31C)) + 0x1B0)) = -1;
    }
    actor[0x1CA] = (s8) (record[0xE] & 0xF);
    value = record[0xF];
    (*(s8 *)(actor + 0x221)) = 1;
    actor[0x1E5] = value;
    actor[0x1E6] = value;
    actor[0x23C] = record[0x1C];
    actor[0x23D] = record[0x1D];

    /* The heading byte is the high byte of an unsigned turn. */
    (*(u16 *)(actor + 0x78)) = (*(u16 *)(actor + 0x7A)) = (*(u16 *)(actor + 0x76)) = record[0xC] << 8;
    (*(f32 *)(actor + 0x40)) = (f32) ((f32) ((*(u16 *)(actor + 0x7A)) + 0x4000) * 0.0054931640625f);
    actor[0x140] = (s8) variant;
    (*(f32 *)(actor + 0x24)) = 6.0f;
    (*(s32 *)(actor + 0xF8)) = (*(s32 *)(record + 0x18));
    if ((*(s32 *)(actor + 0xF8)) & 0x200000) {
        (*(s16 *)(actor + 0x224)) = (s16) (s32) (*(f32 *)(actor + 0x18));
    }
    if ((*(s32 *)(actor + 0xF8)) & 0x10000000) {
        (*(s16 *)(actor + 0x38)) = (s16) (s32) ((*(f32 *)(actor + 0x18)) - 500.0f);
    }
    if ((*(s32 *)(actor + 0xF8)) & 0x800000) {
        D_800C67F0 = 1;
    }
    actor[0x1E4] = record[0x11];
    actor[0x66] = record[0x10];
    actor[0x1DD] = 0x78;
    actor[0x1DE] = 0x78;
    actor[0x1DF] = 0x78;
    actor[0x1E0] = 0xFF;
    actor[0x1E1] = 0xFF;
    actor[0x1E2] = 0xFF;
    actor[0x23E] = 4;
    actor[0x246] = 1;
    actor[0x247] = 0x64;
    actor[0x248] = 0x64;
    actor[0x1FC] = (u8) (actor[0x1FC] | 2);
    func_150839B8(actor, identity, record);
    (*(s16 *)(actor + 0x92)) = (s16) (((record[0x13] & 0x80) << 8) | (record[0x13] & 0x7F));
    (*(s16 *)(actor + 0x90)) = (s16) (*(s16 *)(record + 0x14));
    func_150837D4(slot, identity, 1);
    if (identity != 0xFF) {
        func_150838EC(actor, 0, 0, 1.0f);
    } else {
        actor[0x5] = 3;
    }
    if ((*(s32 *)(actor + 0xF8)) & 0x4000) {
        func_1503DA9C(actor, actor[0x4], 0, 0);
    }
    value = record[0x29];
    if (value != 0) {
        func_15083568(actor, record[0x29], 1.0f, 0);
    }
    if (actor[0x127] != 0xFF) {
        actor[0x1CA] = func_150859AC((s16) actor[0x127], 4);
        (*(s16 *)(actor + 0xB2)) = (s16) D_800D2132;
        func_150829D8(actor);
        func_15083384((struct127 *)actor, func_150859AC((s16)slot, 1));
    }
    selector = actor[0x66] & 0xC;
    if ((selector == 8) || (selector == 0xC)) {
        func_150832AC(actor);
    } else {
        (*(u8 **)(actor + 0x314)) = 0;
    }
    actor[0x288] = func_15084CB0(identity);
    if (D_800BE616 != 0) {
        player = func_151E5F64(actor[0x127]);
        if (player >= 4) {
            player = 3;
        }
        if (identity == 0x3B) {
            actor[0x68] = (s8) (player + 1);
        } else if (identity == 0x77) {
            actor[0x68] = (s8) (player + 0x10);
        }
    }

    /* A zero list count still reserves the first resource ID. */
    if ((D_80038080 == 0) && (D_800BE9F0 != 0x1D) && (record[0x2E] == 0xFF)) {
        resourceCount = actor[0x2C9];
        if (resourceCount == 0) {
            resourceCount = 1;
        }
        for (selector = 0; selector < resourceCount; selector++) {
            D_800D2040[(*(u8 **)(actor + 0x2C4))[selector]] = 255;
        }
    }
    if (D_800BE9F0 == 0x1D) {
        actor[0x66] = (u8) (actor[0x66] & 0xFFDF);
    }
    func_1514D15C(actor);
    selector = func_150849A0(actor);

    /* Each eight-byte extension record begins with its selector. */
    needsExtension = 0;
    buffer = D_800A7230;
checkExtension:
    buffer += 8;
    if (selector == buffer[-8]) {
        needsExtension = 1;
    } else if (buffer != D_800A7240) {
        goto checkExtension;
    }

    if (needsExtension != 0) {
        buffer = allocate_memory(0xC, 1, 0, 2);
        (*(u8 **)(actor + 0x260)) = buffer;
        if (buffer != NULL) {
            buffer[0x8] = 0;
            buffer[0x9] = 0xFF;
            (*(f32 *)(buffer + 0x0)) = 0.0f;
            (*(f32 *)(buffer + 0x4)) = 1.0f;
        }
    }
    func_15084C30((struct127 *)actor);
    return result;
}

extern s32 D_80082FA0;
u8 *func_1515D480(s32);
u8 *func_1515D440(void);

/* Allocate each active view's resources and retain the shared trailing resource. */
void func_150832AC(u8 *actor) {
    u8 *descriptor = *(u8 **)(actor + 0x144);
    u8 *cursor;
    s32 index;
    s32 resourceCount;
    s32 rawCount;

    if (descriptor != NULL) {
        rawCount = descriptor[0x2F];
        cursor = actor;
        resourceCount = rawCount;
        if (rawCount == 0) {
            resourceCount = actor[0x127] == 0 ? 5 : 3;
        }
        index = 0;
        while (index <= D_80082FA0) {
            *(u8 **)(cursor + 0x304) = func_1515D480(resourceCount);
            index++;
            cursor += 4;
        }
        if (*(u32 *)(actor + index * 4 + 0x300) != 0) {
            actor[0x301] = resourceCount;
        }
        *(u8 **)(actor + 0x314) = func_1515D440();
    }
}

u8 *func_15083568(u8 *, s32, f32, s32);
/* Apply setup-mode flags and request the corresponding animation.
 * The linked object is accessed as an opaque writable byte view at0x1B2.
 */
void func_15083384(struct127 *object, s32 setupId) {
    s32 animation = -1;
    s32 difference, group;

    switch (setupId) {
        case 37:
        case 38:
            if (object->unk31C != 0) {
                ((u8 *)object->unk31C)[0x1B2] = 1;
            }
            break;
        case 9:
            object->unk94 |= 2;
            break;
        case 13:
            animation = 0x76;
            break;
        case 14:
            animation = 0x78;
            break;
        case 15:
            animation = 0x77;
            object->unk94 |= 2;
            break;
        case 29: case 30: case 31: case 32:
            difference = setupId - 29;
            object->unk94 = 0x1E;
            if (difference < 2) {
                object->unk94 &= ~0x14;
            } else {
                object->unk94 &= ~8;
            }
            if ((difference >> 1) != 0) {
                object->unk94 &= ~2;
                /* Keep the flag store ahead of the common animation path. */
                goto flagsStored;
flagsStored:
                ;
            }
            break;
        case 17: case 18: case 19: case 20:
        case 21: case 22: case 23: case 24:
        case 25: case 26: case 27: case 28:
            group = (setupId - 17) >> 2;
            object->unk94 = 0x3E;
            switch (group) {
                case 0: object->unk94 &= ~4; break;
                case 1: object->unk94 &= ~8; break;
                case 2: object->unk94 &= ~0x10; break;
            }
            switch (setupId - (group << 2) - 17) {
                case 1: object->unk94 &= ~2; break;
                case 2: object->unk94 &= ~0x20; break;
                case 3: object->unk94 &= ~0x22; break;
            }
            break;
    }
    if (animation != -1) {
        func_15083568((u8 *)object, animation, 0.0f, 0);
    }
}

typedef struct {
    u8 *records;
    u8 count;
    u8 padding[3];
} AnimationDescriptor15083568;
extern AnimationDescriptor15083568 D_80086CC4[];
u8 *func_15083AC8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32);
u8 *func_15030AF4(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);

u8 *func_15083568(u8 *actor, s32 animation, f32 scale, s32 mode) {
    AnimationDescriptor15083568 *descriptor;
    u8 *record;
    u8 *records;
    u8 *created = 0;
    s32 i;

    animation--;
    descriptor = &D_80086CC4[(u32)animation];
    records = descriptor->records;
    i = 0;
    if (descriptor->count > 0) {
        record = records;
        do {
            if (record[3] == 0) {
                created = func_15083AC8(actor, record[1], record[0], 0,
                    record[2], record[4], record[5], record[6], scale);
            } else {
                s32 animationId = animation + 1;
                u8 *payload = record + 8;
                created = func_15030AF4(actor, record[0], record[1], record[7],
                    record[4], record[5], mode, animationId, record[2],
                    payload, record[3] == 2 ? record[6] : -1, record[14], record[15]);
            }
            /* Keep the original record cursor but recheck the count after each callback. */
            i++;
            record += 16;
        } while (i < descriptor->count);
    }
    return created;
}

void func_150302F0(u8 *, s32);
u8 *func_1505F0AC(u8);
void func_15060F28(u8 *, s32);

void func_150836CC(u8 *actor, s32 animation) {
    AnimationDescriptor15083568 *descriptor;
    u8 *record;
    u8 *records;
    u8 *child;
    s32 i;

    func_150302F0(actor, animation);
    animation--;
    descriptor = &D_80086CC4[(u32)animation];
    records = descriptor->records;
    i = 0;
    if (descriptor->count > 0) {
        record = records;
        do {
            if (record[3] == 0) {
                child = func_1505F0AC(record[0]);
                if (child != NULL) {
                    if ((s32)((u32)actor - (u32)D_800CC2D0) / 0x32C + 1 == child[0x65]) {
                        func_15060F28(child, 0);
                    }
                }
            }
            i++;
            record += 16;
        } while (i < descriptor->count);
    }
}

extern u8 *D_800D1C90[];
extern u16 D_800C5A90[];
void func_15062BDC(u8 *, f32, f32);
s32 func_15084D00(u8 *);
u32 func_1502B020(u32 *, u32, ...);

void func_150837D4(s32 slot, s32 identity, s32 unused) {
    u8 *actor;
    u8 *definition;

    actor = D_800CC2D0 + (u32)slot * 0x32C;
    actor[4] = identity;
    if (identity == 255) {
        *(s16 *)(actor + 0xE4) = 0;
        *(s16 *)(actor + 0xE6) = 0;
        *(s16 *)(actor + 0xE8) = 0;
        *(s16 *)(actor + 0xD2) = 70;
        *(s16 *)(actor + 0xD4) = 70;
        *(s16 *)(actor + 0xD6) = 0;
        *(s16 *)(actor + 0x160) = 0;
        *(f32 *)(actor + 0xC8) = 0.0f;
    } else {
        *(f32 *)(actor + 0xC8) = (f32)*(s16 *)(D_800D1C90[identity] + 6);
        func_15062BDC(actor, *(f32 *)(actor + 0x14C), *(f32 *)(actor + 0x150));
        /* Reload the definition after setup, as the original routine does. */
        definition = D_800D1C90[identity];
        actor[5] = definition[0x12];
    }

    actor[6] = func_15084D00(actor);
    if (D_800C5A90[actor[6]] != 0) {
        *(u32 *)(actor + 0x58) = func_1502B020(NULL, 2, 2, actor[6]);
    }
}

extern u32 D_800D1588[];
void *allocate_memory(s32, s32, s32, s32);
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

s32 func_150838EC(u8 *actor, s32 state, s32 mode, f32 scale) {
    s32 identity;
    u8 *allocated;
    u8 *destination;

    identity = actor[4];
    if (D_800D1588[identity] == 0) {
        return 0;
    }
    if (D_800C5A90[identity] == 0) {
        return 0;
    }
    allocated = allocate_memory(0x3E0, 1, 2, 0);
    destination = actor;
    *(u8 **)(destination + 0x2D0) = allocated;
    if (allocated == NULL) {
        return 1;
    }
    bzero(*(u8 **)(destination + 0x2D0), 0x40);
    func_1505E650(actor, (u16)state, scale, 0.0f, 0.0f, 0.0f, mode);
    return 0;
}

extern u32 D_80086CAC[];
void func_15036C70(u8 *);

void func_150839B8(u8 *actor, s32 identity, u8 *configuration) {
    u8 *resource;
    u16 value;

    if (identity != 255) {
        resource = D_800D1C90[identity];
        if (configuration != NULL) {
            value = *(u16 *)(configuration + 0x2C);
            if (value == 0) {
                *(u16 *)(actor + 0x10) = *(u16 *)(resource + 0x2A);
            } else if (value == 1) {
                *(u16 *)(actor + 0x10) = 0;
            } else {
                *(u16 *)(actor + 0x10) = value;
            }
            if (D_800BE9F0 == 0x1D) {
                *(u16 *)(actor + 0x10) = 1000;
            }
        } else {
            *(u16 *)(actor + 0x10) = 0;
        }
        actor[0x13B] = resource[0x39];
        actor[0x2CB] = *(s8 *)(resource + 0x33);
        *(u32 *)(actor + 0x2CC) = *(u32 *)(resource + 0x34);
        actor[5] = resource[0x12];
        actor[0x68] = resource[0x3B];
        actor[0x69] = resource[0x3C];
        *(s16 *)(actor + 0x160) = *(s16 *)(resource + 2);
        if (resource[4] != 0) {
            *(u32 *)(actor + 0x2C4) = D_80086CAC[resource[5]];
            actor[0x2C8] = resource[4];
        }
        actor[0x2C9] = resource[0x38] + actor[0x2C8];
        if (resource[0x29] != 0) {
            func_15036C70(actor);
        }
    }
}

extern u8 D_800CC2D0[];
extern u8 *D_800D1C90[];
extern u8 D_800C35EA, D_800C3638;
s32 func_1503D774(s32, s32);
s32 func_1503D660(s32, s32);
u8 *func_1505ED34(void);
void func_150615DC(u8 *);
void func_150837D4(s32, s32, s32);

u8 *func_15083AC8(u8 *actor, s32 attachment, s32 identity, s32 kind,
    s32 value, s32 flags, s32 inheritScale, s32 state, f32 scale) {
    u8 *created;
    u8 *cursor;
    s32 i;
    s32 mode;
    s32 active;
    u32 bits;
    u32 maskedBits;
    u32 magnitude;
    s32 parentSlot;

    func_1503D774(identity, 0);
    func_1503D660(identity, 0);
    created = func_1505ED34();
    created[0x3B] = 255 - (s32)((u32)created - (u32)D_800CC2D0) / 0x32C;
    created[0xAB] = kind;
    *(s32 *)(created + 0) = value;
    func_150615DC(created);
    parentSlot = (s32)((u32)actor - (u32)D_800CC2D0) / 0x32C + 1;
    created[0x232] = 1;
    created[0x1CA] = 1;
    created[0x125] = 255;
    /* Preserve retail's ordered status stores, including the repeated flag writes. */
    *(volatile u8 *)(created + 0x65) = parentSlot;
    *(volatile s32 *)(created + 0x5C) = attachment;
    *(volatile u8 *)(created + 0x123) = 1;
    *(volatile u8 *)(created + 4) = identity;
    bits = actor[0x66];
    *(volatile u8 *)(created + 0x66) = bits;
    maskedBits = bits & ~0x10;
    *(volatile u8 *)(created + 0x66) = maskedBits;
    *(volatile u8 *)(created + 0x66) = maskedBits;
    created[0x1DD] = actor[0x1DD];
    created[0x1DE] = actor[0x1DE];
    created[0x1DF] = actor[0x1DE];
    created[0x1E0] = actor[0x1E0];
    created[0x1E1] = actor[0x1E1];
    created[0x1E2] = actor[0x1E2];
    if (inheritScale == 0) {
        *(f32 *)(created + 0x14C) = 1.0f;
        *(f32 *)(created + 0x150) = 1.0f;
        *(f32 *)(created + 0x154) = 1.0f;
        *(f32 *)(created + 0x158) = 1.0f;
    } else {
        *(f32 *)(created + 0x14C) = *(f32 *)(actor + 0x14C);
        *(f32 *)(created + 0x150) = *(f32 *)(actor + 0x150);
        *(f32 *)(created + 0x154) = *(f32 *)(actor + 0x154);
        *(f32 *)(created + 0x158) = *(f32 *)(actor + 0x158);
    }
    created[0x101] = inheritScale;
    created[0xAC] = flags;
    func_1503D774(identity, 0);
    if (flags & 1) {
        *(u32 *)(created + 0xF8) |= 0x4000;
        magnitude = *(volatile u16 *)(D_800D1C90[identity] + 0xE);
        *(f32 *)(created + 0x270) = (f32)magnitude * *(volatile f32 *)(created + 0x14C);
    }
    mode = 0;
    if (flags & 2) {
        mode = 1;
    }
    i = 0;
    cursor = created;
    if (D_80082FA0 >= 0) {
        do {
            *(u8 **)(cursor + 0x304) = func_1515D480(1);
            i++;
            cursor += 4;
        } while (i <= D_80082FA0);
    }
    if (*(u32 *)(created + i * 4 + 0x300) != 0) {
        created[0x301] = 1;
    }
    *(u8 **)(created + 0x314) = func_1515D440();
    if (D_800C35EA == 1) {
        active = 1;
    } else {
        active = 0;
    }
    if (active) {
        D_800C3638 = 0;
    }
    func_150839B8(created, identity, 0);
    func_150837D4((s32)((u32)created - (u32)D_800CC2D0) / 0x32C, identity, 1);
    func_150838EC(created, state, mode, scale);
    if (active) {
        D_800C3638 = 1;
    }
    return created;
}



s32 func_15083DA0(void) {
    s32 identity = 1;
    s32 i;

    for (i = 0; i < D_800D2100; i++) {
        if (D_800D20FC[i].identity == identity) {
            identity++;
            i = 0;
        }
    }
    if (identity >= 0x100) {
        identity = 0xFF;
    }
    return identity;
}

s32 func_15083E0C(u8 selector) {
    s32 i;

    if (selector == 0) {
        return -1;
    }
    for (i = 0; i < D_800D2100; i++) {
        if (D_800D20FC[i].identity == selector) {
            return &D_800D20FC[i] - D_800D20FC;
        }
    }
    return -1;
}

u8 *func_15083E90(u8 selector) {
    u8 *actor;
    s32 i;

    if (selector == 0) {
        return NULL;
    }
    actor = D_800CC2D0;
    for (i = 0; i < 26; i++, actor += 0x32C) {
        if ((*(s32 *)actor != 0) && (actor[0x3B] == selector)) {
            return actor;
        }
    }
    return NULL;
}

s32 func_15083FB0(u8 arg0) {
    u8 *temp_v0 = func_15083E90(arg0);

    if (temp_v0 != 0) {
        return ((s32)temp_v0 - (s32)D_800CC2D0) / 0x32C;
    }
    return -1;
}

s32 func_15084000(s32 arg0) {
    s32 temp_v0 = func_1505EEF4(arg0);

    if (temp_v0 != 0) {
        return (temp_v0 - (s32) D_800CC2D0) / 0x32C;
    }
    return -1;
}

typedef struct {
    u8 *config;
    u8 padding[0x328];
} ResourceParent15084044;
extern ResourceParent15084044 D_800CC0E8[];
extern u8 *D_800D19A0[];
extern u8 D_800D1F80[];
extern u16 D_800C57A0[];
void *allocate_memory(s32, s32, s32, s32);
void func_10004074(void *);

s32 func_15084044(u8 *actor, s32 channel) {
    u8 *config;
    s32 mode;
    s32 identity;
    u8 *pair;
    u8 *first;
    s32 failed;
    s32 size;
    s32 offset;
    u8 *cursor;

    pair = actor + channel * 8;
    if (actor[0x65] != 0) {
        config = D_800CC0E8[actor[0x65]].config;
    } else {
        config = *(u8 **)(actor + 0x144);
    }
    identity = (*(u8 **)(actor + 0x2C4))[channel];
    if (config != NULL) {
        mode = config[0x10] & 3;
    } else {
        mode = 0;
    }
    if (identity == 0) {
        mode = 2;
    }
    first = *(u8 **)(pair + 0x28C);
    if ((first != NULL) && (*(u8 **)(pair + 0x290) != NULL)) {
        return 0;
    }
    config = D_800D19A0[identity];
    if (config == NULL) {
        return 0;
    }
    failed = 0;
    if (mode == 0) {
        *(u8 **)(pair + 0x28C) = *(u8 **)(pair + 0x290) = config;
        D_800D1F80[identity] += 2;
    } else if (mode == 1) {
        if ((first == NULL) || (first == config)) {
            if (D_800D1F80[identity] != 0) {
                size = D_800C57A0[identity] * 16;
                config = allocate_memory(size, 1, 2, 2);
                *(u8 **)(pair + 0x28C) = config;
                if (config == NULL) {
                    failed = 1;
                } else {
                    first = *(u8 **)(pair + 0x28C);
                    if (first != NULL) {
                        bcopy(D_800D19A0[identity], first, size);
                    } else {
                        *(u8 **)(pair + 0x28C) = D_800D19A0[identity];
                    }
                }
                first = *(u8 **)(pair + 0x28C);
            } else {
                *(u8 **)(pair + 0x28C) = *(u8 **)(pair + 0x290) = config;
                D_800D1F80[identity] += 2;
                first = *(u8 **)(pair + 0x28C);
            }
        }
        *(u8 **)(pair + 0x290) = first;
    } else if (mode == 2) {
        offset = 0;
        cursor = actor + (channel << 3);
        for (; offset != 8; offset += 4, cursor += 4) {
            if ((*(u8 **)(cursor + 0x28C) == NULL) ||
                (*(u8 **)(cursor + 0x28C) == D_800D19A0[identity]) ||
                ((offset == 4) && (*(u8 **)(pair + 0x28C) == *(u8 **)(pair + 0x290)))) {
                if (D_800D1F80[identity] != 0) {
                    size = D_800C57A0[identity] * 16;
                    config = allocate_memory(size, 1, 2, 2);
                    *(u8 **)(cursor + 0x28C) = config;
                    if (config == NULL) {
                        failed = 1;
                        if (offset == 4) {
                            first = *(u8 **)(pair + 0x28C);
                            if (first != D_800D19A0[identity]) {
                                func_10004074(first);
                            } else {
                                D_800D1F80[identity] -= 1;
                            }
                            *(u8 **)(pair + 0x28C) = NULL;
                        }
                        break;
                    } else {
                        mode = (s32)*(u8 **)(cursor + 0x28C);
                        if (mode != 0) {
                            bcopy(D_800D19A0[identity], (void *)mode, size);
                        } else {
                            *(u8 **)(cursor + 0x28C) = D_800D19A0[identity];
                        }
                    }
                } else {
                    *(u8 **)(cursor + 0x28C) = D_800D19A0[identity];
                    D_800D1F80[identity] += 1;
                }
            }
        }
    }
    return failed;
}

void func_1508434C(u8 *arg0) {
    s32 count = arg0[0x2C9];
    s32 i;

    if (count == 0) {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        func_150843AC(arg0, i);
    }
}

void func_100043B4(s32 *, u32);

/* Release both selected resources, decrementing shared-resource references. */
void func_150843AC(u8 *record, s32 slot) {
    u8 *cursor;
    u8 *resource;
    s32 offset;
    s32 identity;
    register s32 limit;

    if (*(u8 **)((s32)record + slot * 8 + 0x28C) != NULL ||
        *(u8 **)((s32)record + slot * 8 + 0x290) != NULL) {
        identity = (*(u8 **)(record + 0x2C4))[slot];
        cursor = (u8 *)((s32)record + (slot << 3));
        for (offset = 0, limit = 8; offset != limit; offset += 4, cursor += 4) {
            resource = *(u8 **)(cursor + 0x28C);
            if (resource != NULL) {
                if (resource != D_800D19A0[identity]) {
                    func_100043B4((s32 *)resource, 3);
                } else {
                    D_800D1F80[identity]--;
                }
                *(u8 **)(cursor + 0x28C) = NULL;
            }
        }
    }
}

/* Load the selected resource and both resources named by each list byte. */
void func_15084488(u8 *record, s32 unused, s32 context) {
    s32 identity;
    s32 count;
    s32 i;
    u8 *resource;
    u8 *cursor;
    u8 *list;

    identity = record[4];
    if (identity != 255) {
        func_1503D774(identity, context);
        resource = D_800D1C90[identity];
        count = resource[4];
        list = record + 4;
        if (count == 0) {
            count = 1;
        } else {
            list = (u8 *)D_80086CAC[resource[5]];
        }
        count += resource[0x38];
        for (i = 0, cursor = list; i < count; i++) {
            func_1503D774(*cursor, context);
            func_1503D660(*cursor, context);
            cursor++;
        }
    }
}

extern s32 D_800C5C08[];
extern s32 D_800C6070[];
extern void *D_800C6360[];

/* Release resources only when no other active actor shares them. */
void func_15084558(struct127 *actor) {
    s32 i, j, k, slot;
    s32 count;
    s32 m;
    u8 *ids;
    struct127 *other;
    u8 *list;
    u8 *base;
    u8 otherCount;
    s32 freeId, freePrimary, freeSecondary;
    s32 identity;
    u32 primary;

    identity = actor->id;
    if (identity == 255 || D_800D19A0[identity] == 0) {
        return;
    }
    count = actor->unk2C9;
    ids = *(u8 **)((u8 *)actor + 0x2C4);
    func_1508434C((u8 *)actor);
    base = D_800CC2D0;
    slot = actor - (struct127 *)D_800CC2D0;
    for (i = 0; i < count; i++) {
        freeId = 1;
        freePrimary = 1;
        freeSecondary = 1;
        /* Retail walks prior IDs without changing the release flags. */
        for (j = 0; j < i; j++) {
            if (ids[i] == ids[j]) {
                /* The comparison has no observable effect. */
            }
        }
        for (j = 0; j < 25; j++) {
            if (j != slot) {
                other = &((struct127 *)base)[j];
                if (other->interaction_state == 0 || other->id == 255 || other->unk5 == 2) {
                    continue;
                }
                list = *(u8 **)((u8 *)other + 0x2C4);
                otherCount = other->unk2C9;
                for (k = 0; k < otherCount; k++) {
                    if (list[k] == ids[i]) {
                        freeId = 0;
                    }
                    if (D_800D1588[list[k]] == D_800D1588[ids[i]] &&
                            D_800D1588[list[k]] != 0) {
                        freePrimary = 0;
                    }
                    if (D_800D1C90[list[k]] == D_800D1C90[ids[i]] &&
                            D_800D1C90[list[k]] != 0) {
                        freeSecondary = 0;
                    }
                }
            }
        }

        /* Primary allocations may have multiple table entries. */
        if (freePrimary && D_800D1588[ids[i]] != 0) {
            primary = D_800D1588[ids[i]];
            func_100043B4((s32 *)(primary - 16), 3);
            for (m = 0; m < 187; m++) {
                if (D_800D1588[m] == primary) {
                    D_800D1588[m] = 0;
                }
            }
        }
        if (freeSecondary && D_800D1C90[ids[i]] != 0) {
            func_100043B4((s32 *)(D_800D1C90[ids[i]] - 16), 3);
            D_800D1C90[ids[i]] = 0;
        }

        /* These three tables are keyed by the owner, not by the list entry. */
        if (freeId && D_800D19A0[ids[i]] != 0) {
            if (D_800C5C08[identity] != 0) {
                func_10004074((void *)D_800C5C08[identity]);
                D_800C5C08[identity] = 0;
                func_10004074((void *)D_800C6070[identity]);
                D_800C6070[identity] = 0;
            }
            if (D_800C6360[identity] != 0) {
                func_10004074(D_800C6360[identity]);
                D_800C6360[identity] = 0;
            }
        }
    }
}

s32 func_150849A0(u8 *arg0) {
    s32 temp_v1 = arg0[0x1C9];

    if (temp_v1 != 0) {
        return (*(u8 **) (arg0 + 0x2C4))[temp_v1 - 1];
    }
    return **(u8 **) (arg0 + 0x2C4);
}

s32 func_150849CC(u8 *actor, s32 *outIndex) {
    s32 index;
    s32 value;

    /* Both selectors are one-based. Two zero bytes select the first entry. */
    value = actor[0x1C9];
    if (value != 0) {
        index = value - 1;
    } else {
        value = actor[0x2C8];
        if (value != 0) {
            index = value - 1;
        } else {
            index = 0;
        }
    }

    if (outIndex != NULL) {
        *outIndex = index;
    }
    return (*(u8 **) (actor + 0x2C4))[index];
}


typedef struct {
    u32 tag;
    s32 handle;
    u32 reserved;
} ResourceReleaseEntryAEB40;
extern ResourceReleaseEntryAEB40 *D_800C5338[];
extern u16 D_800C5628[];
extern u8 D_800D2040[];
extern s32 D_800D121C;
void func_1510D720(s32);

/* Expire unreferenced shared resources and detach their actor references. */
void func_15084A18(void) {
    register s32 identity;
    u8 **resource;
    u8 *record;
    s32 slot;
    s32 offset;
    u8 *cursor;
    u8 *timer;

    for (timer = D_800D2040, identity = 0;
         identity != 187; identity++, timer++) {
        if (*timer != 255 && *timer != 0) {
            if (*timer == 1) {
                resource = &D_800D19A0[identity];
                if (*resource != NULL && D_800C5C08[identity] == 0) {
                    record = D_800CC2D0;
                    do {
                        cursor = record;
                        if (*(u32 *)record != 0) {
                            for (slot = 0;
                                 slot < cursor[0x2C9]; slot++) {
                                offset = 0;
                                do {
                                    if (*(u8 **)(record + slot * 8 + offset + 0x28C) == *resource) {
                                        *(u8 **)(record + slot * 8 + offset + 0x28C) = NULL;
                                    }
                                    offset += 4;
                                } while (offset != 8);
                                if ((*(u8 **)(record + 0x2C4))[slot] == identity) {
                                    func_150843AC(record, slot);
                                }
                            }
                        }
                        record += 0x32C;
                    } while ((u32)record < (u32)&D_800D121C);
                    for (offset = 0, cursor = (u8 *)D_800C5338[identity];
                         offset < D_800C5628[identity]; offset++, cursor += sizeof(ResourceReleaseEntryAEB40)) {
                        if (((ResourceReleaseEntryAEB40 *)cursor)->tag >= 0x10000000U) {
                            func_1510D720(((ResourceReleaseEntryAEB40 *)cursor)->handle);
                        }
                    }
                    func_10004074(*resource - 0x38);
                    D_800D1F80[identity] = 0;
                    *resource = NULL;
                }
            }
            (*timer)--;
        }
    }
}


void func_15084C30(struct127 *arg0) {
    register struct197 *record;
    f32 value;

    if (arg0->id == 0x94) {
        record = arg0->unk2D0;
        value = (u32) func_150ADA20() % (s32) record->unk18;
        record->unk8 = value;
    }
}

/* A miss and a match in the first slot both select index zero. */
s32 func_15084CB0(s32 resourceId) {
    s32 found = 0;
    s32 index = 0;
    s32 count = D_800BE590;

    if (count > 0) {
        do {
            if (resourceId == D_800BE598[index]) {
                found = index;
                break;
            }
            index++;
        } while (index <= count - 1);
    }
    return found;
}
