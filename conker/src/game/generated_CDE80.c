#include <ultra64.h>
#include "structs.h"

/* Non-matching placeholders for the text-only asm slice asm/CDE80.s. */

typedef struct {
    s16 origin0;
    s16 origin1;
    s16 origin2;
    s16 radius;
    s16 heightOffset;
    s16 halfDepth;
    f32 angle0;
    f32 parameter10;
    u8 disabled;
    u8 flags;
    u8 heightFlags;
    u8 field17;
    s32 field18;
    s32 field1C;
    u32 field20;
    f32 coefficient0;
    f32 scale;
    f32 coefficient1;
    f32 coefficient2;
} GeneratedCDE80Record;

extern GeneratedCDE80Record *D_800D3098;
extern s32 D_800D3094;
extern struct108 *D_800DBFF0;
extern f32 D_8009F5A0;
extern f32 D_8009F5A4;
extern f32 D_8009F5A8;
s32 func_150AD9A0(s32, s32, s32);
void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 D_8009F5AC;
s32 func_150A1DA0(struct127 *, s32, s32);

typedef struct {
    u8 pad0[0xC];
    f32 angle0;
    f32 angle1;
    u8 pad14[0x10];
    f32 cosine0;
    f32 sine0;
    f32 cosine1;
    f32 sine1;
} GeneratedCDE80TrigRecord;

typedef GeneratedCDE80Record GeneratedCDE80Plane;

f32 func_150AD780(f32);
f32 func_150AD78C(f32);

extern s32 D_80082FA0;
extern u8 D_800C35EA;
extern u8 D_800DDF5C[];
void func_1000FC18(u16, s16, s16, s16, u16);
s32 func_1000E46C(s32, s32, s32, s32);
void func_150A23E4(GeneratedCDE80Record *);
typedef struct {
    u8 pad0[0x938];
    f32 radius;
    f32 x;
    f32 y;
    f32 z;
    u8 enabled;
    u8 parameter18;
    u8 pad94A[0x56];
} GeneratedCDE80ViewUpdate;

/* Advance record states and publish eligible viewer parameters. */
void func_150A09D0(s32 unused) {
    extern struct127 D_800CC2D0[26];
    u32 index;
    s32 offset;
    GeneratedCDE80Record *record;
    u32 state;
    u32 low;
    s32 parameter18;
    s32 viewer;
    s32 viewOffset;
    GeneratedCDE80ViewUpdate *view;
    for (index = 0, offset = 0; index < (u32)D_800D3094; index++, offset += 0x34) {
        record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
        switch (record->flags >> 2) {
        case 2:
            state = record->field20;
            if (state == 1) {
                record->field20 = state ^ 3;
            } else if (state == 2) {
                func_1000FC18((u16)((u32)record->field1C >> 16),
                    record->origin0, record->origin1, record->origin2,
                    (u16)record->field18);
                ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->field20 = 0;
            }
            if (D_800C35EA == 1 &&
                func_150A1DA0(D_800CC2D0, offset + (u32)D_800D3098, 0) == 0) {
                func_150A23E4((GeneratedCDE80Record *)(offset + (u32)D_800D3098));
            }
            break;
        case 7:
            if ((record->flags & 3) == 3) {
                record->field20 = 0;
            } else {
                state = record->field20;
                if (state == 1) {
                    record->field20 = 2;
                } else if (state == 2) {
                    if (func_1000E46C(record->field17, 0, record->field18, 0) != 0) {
                        record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
                        if (func_1000E46C(record->field17, 100, record->field1C, 0) != 0) {
                            ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->field20 = 0;
                        }
                    }
                }
            }
            break;
        case 4:
            if (record->field17 != 9) {
                low = (u32)record->field1C & 255;
                if (low != 0) {
                    if (record->disabled == 0) { low--; }
                    else { low = 0; }
                    record->field1C = ((u32)record->field1C & ~255U) | low;
                    if (low == 0) {
                        record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
                        low = (u32)record->field1C;
                        D_800DDF5C[(low >> 8) & 255] = 0;
                        record->field1C &= 0xFFFF0000;
                    }
                }
            }
            record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
            /* fall through */
        case 0:
            if (record->field17 == 12 && record->disabled == 0) {
                for (viewer = 0, viewOffset = 0; viewer <= D_80082FA0; viewer++, viewOffset += 0x9A0) {
                    view = (GeneratedCDE80ViewUpdate *)((u32)D_800DBFF0 + viewOffset);
                    /* IDO folds this boundary and keeps the record index in s6. */
                    goto publishView;
publishView:
                    view->x = ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->origin0;
                    view->y = ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->origin1;
                    view->z = ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->origin2;
                    view->radius = ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->radius;
                    parameter18 = ((GeneratedCDE80Record *)((u32)D_800D3098 + offset))->field18;
                    view->enabled = 1;
                    view->parameter18 = parameter18;
                }
            }
            break;
        }
    }
}

void func_150A0D14(GeneratedCDE80TrigRecord *record) {
    f32 angle;

    angle = record->angle0 * D_8009F5A0;
    record->cosine0 = func_150AD78C(angle);
    record->sine0 = func_150AD780(angle);

    angle = record->angle1 * D_8009F5A4;
    record->cosine1 = func_150AD78C(angle);
    record->sine1 = func_150AD780(angle);
}

/* Submit effects for actors accepted by active class-6 records. */
/* Scan class-6 effect records. Callbacks can replace the table, so reload its base after each query. */
void func_150A0D8C(void) {
    extern struct127 D_800CC2D0[26];
    u32 index;
    s32 offset;
    struct127 *actor;
    s32 actorIndex;
    GeneratedCDE80Record *record;
    s16 yDelta;
    s32 distance;
    f32 inner;
    f32 scale;
    index = 0;
    offset = 0;
    if (D_800D3094 != 0) {
#if defined(__sgi) && !defined(__GNUC__)
        /* IDO places the radius factor before the dispatch tables. */
        scale = 0.2f;
#else
        scale = D_8009F5A8;
#endif
        do {
            record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
            if (record->disabled == 0 && (record->flags >> 2) == 6) {
                for (actor = D_800CC2D0, actorIndex = 0; actorIndex != 25; actorIndex++, actor++) {
                    if (!actor->interaction_state) continue;
                    if (actor->unk5 != 0 && actor->unk5 != 1) continue;
                    if (func_150A1DA0(actor, offset + (u32)D_800D3098, 1) == 0) {
                        record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
                        yDelta = (s16)(actor->y_position - record->origin1);
                        if (record->field17 == 0) {
                            distance = func_150AD9A0((s16)(actor->x_position - record->origin0),
                                yDelta, (s16)(actor->z_position - record->origin2));
                            record = (GeneratedCDE80Record *)((u32)D_800D3098 + offset);
                            if (distance < record->radius) {
                                inner = (f32)record->radius * scale;
                                if (inner > 100.0f) inner = 100.0f;
                                func_15035808(2, actorIndex, record->origin0, record->origin1,
                                    record->origin2, 0.0f, record->parameter10,
                                    (f32)record->radius - inner, (f32)record->radius, 255.0f);
                            }
                        } else {
                            func_15035808(1, actorIndex, actor->x_position, actor->unk180,
                                actor->z_position, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                        }
                    }
                }
            }
            index++;
            offset += 0x34;
        } while (index < (u32)D_800D3094);
    }
}

s32 func_150A1040(register s32 arg0) {
    return arg0 + 0x400;
}

/* Apply accepted class-1 records to the view flag and height. */
void func_150A104C(struct108 *view, GeneratedCDE80Record **records, s32 count) {
    struct127 query;
    GeneratedCDE80Record *record;
    query.x_position = view->unk2F8;
    query.y_position = view->unk2FC;
    query.z_position = view->unk300;
    query.unk180 = query.y_position;
    query.old_x_position = view->unk304;
    query.old_y_position = view->unk308;
    query.old_z_position = view->unk30C;
    view->unk364 = D_8009F5AC;
    view->unk84 &= ~0x40000;
    for (; count != 0; count--, records++) {
        record = *records;
        if (record == NULL) {
            continue;
        }
        if (func_150A1DA0(&query, (s32)record, 0) == 0) {
            record = *records;
            if ((record->flags >> 2) == 1) {
                switch (record->field17) {
                case 2:
                    view->unk364 = record->heightOffset + record->origin1;
                    break;
                case 0:
                    view->unk84 |= 0x40000;
                    break;
                case 6:
                    view->unk84 &= ~0x40000;
                    break;
                }
            }
        }
    }
}

typedef struct {
    u64 mask[3];
    u8 priority, pad19;
    s16 minX, maxX, minY, maxY, minZ, maxZ;
    u16 pad26;
} TriggerRegion;

extern struct127 D_800CC2D0[];
extern TriggerRegion *D_800D309C;
extern u64 D_800D30A0[3], D_800D30B8[3], D_800D30F0[];
extern u16 D_800D30D0[16];
extern GeneratedCDE80Record **D_800D3270;
extern s32 D_800D3274, D_800D3278, D_800BE9F0;
extern u8 D_800DF0E0, D_800DF0E1, D_800E0B94;
extern s8 D_80041FD8;
extern f32 D_8009F640;
void func_150806A8(s32);
void func_150829D8(u8 *);
void func_1512D560(u8 *, s32, void *);
void func_15055C88(struct127 *);
void func_1000D96C(s32, s32, s32);
void func_150A24C0(GeneratedCDE80Record *, s32);
void func_150A25D4(GeneratedCDE80Record *, struct127 *, s32, u64);
void func_15172E7C(struct127 *, s32, s32);
void func_151AE06C(u8 *, u8 *);
void func_1501D348(s32,s32,s32,s32,s32);
/* Retail passes field18 at sp+0x10 even though the selector ignores it. */
void func_15080500(struct127 *, struct178 *, s32, s32, s32);
void __osPiGetAccess(void);
void __osPiRelAccess(void);
s32 osPiRawReadIo(u32, u32 *);

#define IN_REGION(r, depth) ((r)->minX < x && x < (r)->maxX && (r)->minY < y && y < (r)->maxY && (r)->minZ < (depth) && (depth) < (r)->maxZ)
#define RECORD (&D_800D3098[index])
#define HEIGHT (*(s16 *)((u8 *)actor + 0x120))

/* Narrow the candidate set by region, then apply triggers in record order.
 * Only the first sixteen actors have persistent region and contact masks. */
void func_150A11C4(struct127 *actor) {
    u64 *block, *contactWord, *dst, *src;
    u32 priority = 1000;
    s32 selector = actor->unk127;
    s32 actorSlot;
    s16 x, y, z;
    struct108 *camera = actor->camera;
    s32 index;
    u32 blockBase;
    u64 candidates[3];
    TriggerRegion *region;
    f32 elevation;
    u64 pendingMask, previousMask;
    struct126 *state;
    s32 count;
    s32 actionValue;
    u32 angleDelta;

    if (!camera) selector = 255;
    else if (D_800D3274) func_150A104C(camera, D_800D3270, D_800D3274);
    x = actor->x_position;
    y = actor->y_position;
    z = actor->z_position;
    if (actor->unk127 != 255) func_150806A8(actor->unk127);
    func_150829D8((u8 *)actor);
    HEIGHT = -10000;
    D_800D3278 = 0;
    actorSlot = actor - D_800CC2D0;

    /* Count the cached regions used (zero or one) before scanning records. */
    count = 0;
    if (actorSlot < 16) {
        if (D_800D30D0[actorSlot] > 0) {
            region = &D_800D309C[D_800D30D0[actorSlot] - 1];
            if (IN_REGION(region, z)) {
                for (dst = candidates, src = region->mask; dst != candidates + 3; )
                    *dst++ = *src++;
                count = 1;
            }
        }
        D_800D30D0[actorSlot] = 0;
    }
    if (!count) {
        for (dst = candidates, src = D_800D30B8; src != D_800D30B8 + 3; )
            *dst++ = *src++;
    }

    /* Each mask word covers 64 records. Keep only intersecting regions. */
    count = D_800D3094;
    block = candidates;
    pendingMask = *block;
    for (index = blockBase = 0; index < (u32)count; index++) {
        if (!pendingMask) {
            blockBase += 64;
            index = blockBase;
            if (blockBase >= (u32)count) continue;
            pendingMask = *++block;
        }
        if (pendingMask & 1) {
            region = &D_800D309C[index];
            if (IN_REGION(region, z)) {
                for (dst = candidates, src = region->mask; dst != candidates + 3; )
                    *dst++ &= *src++;
                if (actorSlot < 16 && region->priority < priority) {
                    D_800D30D0[actorSlot] = index + 1;
                    priority = region->priority;
                }
            } else {
                *block ^= (u64)1 << (index - blockBase);
            }
        }
        pendingMask >>= 1;
        count = D_800D3094;
    }

    /* Forced triggers bypass region filtering. */
    for (dst = candidates, src = D_800D30A0; src < D_800D30A0 + 3; )
        *dst++ |= *src++;
    block = candidates;
    pendingMask = *block;
    if (actorSlot < 16) {
        contactWord = &D_800D30F0[actorSlot * 3];
        previousMask = *contactWord;
        *contactWord = 0;
    } else {
        contactWord = NULL;
        /* Retail leaves the previous-mask stack slot untouched here. */
#ifdef __GNUC__
        extern u64 triggerPreviousMaskAtStackOffset(s32);
        previousMask = triggerPreviousMaskAtStackOffset(0x80);
#endif
    }
    for (index = blockBase = 0; index < (u32)count; index++) {
        if (!pendingMask) {
            blockBase += 64;
            index = blockBase;
            if (blockBase >= (u32)count) continue;
            pendingMask = *++block;
            if (contactWord) {
                previousMask = *++contactWord;
                *contactWord = 0;
            }
        }
        if ((pendingMask & 1) && func_150A1DA0(actor, (s32)RECORD, 0) == 0) {
            switch (RECORD->flags >> 2) {
            case 0:
                if (camera && RECORD->field17 != 12) {
                    func_1512D560((u8 *)camera, 1, RECORD);
                    *(s16 *)((u8 *)camera + 0x700) = index;
                }
                break;
            case 1:
                switch (RECORD->field17) {
                case 0: actor->unkF8 &= ~4; break;
                case 1: actor->unkF8 &= ~2; break;
                case 2: HEIGHT = RECORD->heightOffset + RECORD->origin1; break;
                case 3: actor->unkF8 |= 2; break;
                case 4: func_15055C88(actor); break;
                case 5:
                    state = actor->unk31C;
                    if (!*(u8 *)&state->unk95 && !actor->stunned && actor->health && !actor->disable_run &&
                        (!state->unk11A || D_800BE9F0 == 6) && actor->unk44 > 8.0f) {
                        elevation = RECORD->heightOffset + RECORD->origin1;
                        /* A half turn reverses the accepted approach direction. */
                        actionValue = 0;
                        angleDelta = (u16)(u32)(RECORD->parameter10 * D_8009F640);
                        angleDelta = ((u32)angleDelta - state->unk4C) & 0xFFFF;
                        if (elevation < actor->y_position + 250.0f && actor->unk28 == 0.0f) {
                            angleDelta = (u16)(angleDelta + 0x8000);
                            actionValue = 1;
                        }
                        if ((u16)angleDelta > 0x2000 && (u16)angleDelta < 0x6000) {
                            state->unk97 = actionValue;
                            actor->unk31C->pad96 = 0;
                            actor->disable_jump = 18;
                            actor->unk31C->unk95 = index + 1;
                            if (RECORD->field18) *(u8 *)&actor->unk31C->unk95 |= 0x80;
                        }
                    }
                    break;
                case 6: actor->unkF8 |= 4; break;
                case 7: actor->unkF4 |= 0x100000; break;
                case 8:
                    if (RECORD->field18) D_800DF0E1 |= 1U << actorSlot;
                    else D_800DF0E0 |= 1U << actorSlot;
                    break;
                case 9: actor->unkF8 |= 0x08000000; break;
                }
                break;
            case 2: func_150A23E4(RECORD); break;
            case 7:
                if ((actionValue = RECORD->field20) == 0) {
                    if (func_1000E46C(RECORD->field17, 100, RECORD->field18, 0) &&
                        func_1000E46C(RECORD->field17, 0, RECORD->field1C, 0))
                        RECORD->field20 = 1;
                } else {
                    RECORD->field20 = 1;
                }
                break;
            case 14:
                if (selector == 255) break;
                if (!(previousMask & 1)) {
                    func_1000D96C(RECORD->field17, RECORD->field18, RECORD->field1C & 255);
                    if (RECORD->field17) func_1000E46C(RECORD->field17, 0, RECORD->field20 & 0xffff, 0);
                }
                break;
            case 25:
                if (!RECORD->field17) D_80041FD8 = RECORD->field18;
                break;
            case 4: func_150A24C0(RECORD, selector); break;
            case 8: {
                u32 value;
                __osPiGetAccess();
                osPiRawReadIo(func_150A1040(0xB0000054), &value);
                __osPiRelAccess();
                value = func_150A1040(value);
                if (value == 0x01090C2B && !D_800C35EA && (actionValue = actor->health)) {
                    /* The handler may change the current record table. */
                    actionValue = RECORD->field17;
                    func_15172E7C(actor, actionValue, RECORD->field18);
                    if (D_800BE9F0 != (actionValue = RECORD->field17)) {
                        actor->immune = 255;
                        actor->unk1CC = actor->y_position;
                    }
                }
                break;
            }
            case 11:
                func_15080500(actor, (struct178 *)RECORD, 1, RECORD->field17, RECORD->field18);
                break;
            case 12: func_150A25D4(RECORD, actor, selector, previousMask); break;
            case 3:
                if (RECORD->field17 == 5) func_151AE06C((u8 *)actor, (u8 *)RECORD);
                break;
            case 13:
                if (selector != 255 && !(previousMask & 1) && !D_800E0B94 && actor->health && !D_800C35EA) {
                    if (!RECORD->field17) RECORD->disabled = 1;
                    func_1501D348(D_800BE9F0, RECORD->field18, 0, 0, 0);
                    RECORD->field1C++;
                }
                break;
            }
            if (contactWord) *contactWord |= (u64)1 << (index - blockBase);
        }
        pendingMask >>= 1;
        previousMask >>= 1;
        count = D_800D3094;
    }
}
#undef HEIGHT
#undef RECORD
#undef IN_REGION


extern f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern f32 D_8009F644;
s32 func_150AD960(s32, s32, s32, s32);

/* Zero means inside the trigger or crossing its plane in the allowed direction.
 * The distance helpers take signed 16-bit local coordinates. Keep the
 * intermediate depth in floating point until the second rotation. */
s32 func_150A1DA0(struct127 *actor, s32 address, s32 expand) {
    GeneratedCDE80Record *record = (GeneratedCDE80Record *)address;
    s16 x;
    s16 y;
    volatile s16 z; /* Preserve the signed halfword spill across shape tests. */
    s16 margin;
    s16 crossingX;
    s16 oldX, oldY, oldZ;
    f32 axis, depth, otherAxis, oldDepth;
    f32 cosine, sine, fraction;
    f32 ox, oy, oz;

#ifdef __GNUC__
    /* Retail reads the flag first. Avoid dereferencing a null host pointer. */
    if (record == 0) return 1;
#endif
    if (record->disabled == 1 || actor == 0 || record == 0) return 1;
    ox = record->origin0;
    x = actor->x_position - ox;
    oy = record->origin1;
    y = actor->y_position - oy;
    oz = record->origin2;
    z = actor->z_position - oz;
    if (expand) {
        margin = actor->unkE4;
    } else {
        margin = 0;
    }
    if ((record->heightFlags & 1) && !((s32)actor->y_position - actor->unk180 <= 5.0f)) goto outside;

    switch (record->flags & 3) {
    case 0: /* Cylinder with optional rotation */
        if (record->angle0 > D_8009F644 || record->parameter10 > D_8009F644) {
            sine = record->coefficient1;
            cosine = record->coefficient2;
            axis = x;
            otherAxis = z;
            x = axis * cosine - otherAxis * sine;
            depth = otherAxis * cosine + axis * sine;
            cosine = record->scale;
            sine = record->coefficient0;
            z = depth * cosine - y * sine;
            y = y * cosine + depth * sine;
        }
        if (func_150AD960(x, z, 0, 0) < record->radius + margin &&
            y > 0 && y < record->heightOffset) return 0;
        break;
    case 1: /* Sphere */
        if (func_150AD9A0(x, y, z) < record->radius + margin) return 0;
        break;
    case 2: /* Oriented box */
        cosine = record->coefficient2;
        sine = record->coefficient1;
        axis = x;
        x = axis * cosine - z * sine;
        if (x < record->radius + margin && x > -record->radius - margin) {
            depth = z * cosine + axis * sine;
            cosine = record->scale;
            sine = record->coefficient0;
            axis = y;
            z = depth * cosine - axis * sine;
            if (z < record->halfDepth + margin && z > -record->halfDepth - margin) {
                y = axis * cosine + depth * sine;
                if (y < record->heightOffset && y > 0) return 0;
            }
        }
        break;
    case 3: /* One-way crossing from negative to nonnegative local Z */
        oldX = actor->old_x_position - ox;
        oldY = actor->old_y_position - oy;
        oldZ = actor->old_z_position - oz;
        cosine = record->coefficient2;
        sine = record->coefficient1;
        axis = x;
        depth = z;
        otherAxis = oldX;
        crossingX = axis * cosine - depth * sine;
        oldX = otherAxis * cosine - oldZ * sine;
        depth = depth * cosine + axis * sine;
        oldDepth = oldZ * cosine + otherAxis * sine;
        cosine = record->scale;
        sine = record->coefficient0;
        axis = y;
        otherAxis = oldY;
        z = depth * cosine - axis * sine;
        oldZ = oldDepth * cosine - otherAxis * sine;
        if (oldZ >= 0 || z < 0) break;
        {
            y = axis * cosine + depth * sine;
            fraction = (f32)oldZ / (oldZ - z);
            axis = oldX + fraction * (crossingX - oldX);
            if (fabsf(axis) < record->radius) {
                oldY = otherAxis * cosine + oldDepth * sine;
                axis = oldY + fraction * (y - oldY);
                if (axis >= 0.0f && axis < record->heightOffset) return 0;
            }
        }
        break;
    }
outside:
    return 1;
}

u16 func_1000FA64(u16,s16,s16,s16,s32,u16,s16,s32,void*,s32,s32,s32);
/* Submit an inactive record sound before publishing its active state. */
void func_150A23E4(GeneratedCDE80Record *record) {
    s32 mode;
    if (record->field20 == 0) {
        s32 extra = 0;
        mode = 8;
        if ((record->flags & 3) == 0) extra = 0x8000;
        if (record->field17 >> 7) mode = 0x108;
        func_1000FA64((u32)record->field1C >> 16,
            record->origin0, record->origin1, record->origin2,
            (record->field17 & 0x7F) * 327,
            record->field18 | extra, record->field1C & 0xFFFF, 0, 0, 0, mode, 0);
        record->field20 = 1;
    } else {
        record->field20 = 1;
    }
}

s32 func_15183290(s32 x, s32 y, s32 z, s32 value, s32 kind, s32 unused,
                   s32 view, s32 param0, s32 param1, s32 param2, s32 flags);

/* Submit eligible records, then publish the live service result or phase floor. */
void func_150A24C0(GeneratedCDE80Record *record, s32 selector) {
    u8 modeAfterCall;
    s32 result;
    s32 property;
    s16 parameter18;
    u8 parameter1A, parameter1C, parameter1D;
    s32 parameter20;
    u8 *bytes = (u8 *)record;
    if (selector != 255) {
        if (((u32)record->field1C & 255) == 0 || record->field17 == 9) {
            property = record->field18;
            parameter18 = *(s16 *)(bytes + 0x18);
            parameter1A = bytes[0x1A];
            parameter1C = bytes[0x1C];
            parameter1D = bytes[0x1D];
            parameter20 = record->field20;
            /* Pass the current mode, then recheck it after the service call. */
            result = func_15183290(record->origin0,
                record->origin1 + (parameter1D << 4), record->origin2,
                (u8)(property & 255), record->field17,
                *(s16 *)(bytes + 6), selector, parameter18,
                parameter1A, parameter1C, parameter20);
            if (result != -1) {
                modeAfterCall = record->field17;
                if (modeAfterCall == 9) return;
                record->field1C = (((u32)result << 8) | 0xF0) |
                    ((u32)record->field1C & 0xFFFF0000);
            }
        } else {
            result = (s32)((u32)record->field1C & 255);
            if (result < 2) result = 2;
            record->field1C = ((u32)record->field1C & 0xFFFFFF00) | (u32)result;
        }
    }
}

extern u8 D_800D3090;
extern s32 D_800BE9E4;
extern u8 D_800D9EB8[][3];
void func_150E7290(u8, u8, s32);
void func_150E68B0(struct127 *, s32, void *, u8);
s32 func_10010344(u16, void *, s32, s16, u16);
void func_151C8674(s32, s32);
void func_1515F270(u8 *, u8 *);
void func_151CE51C(struct127 *, u8 *);

/* Dispatch record subtypes and advance the actor timed parameter. */
void func_150A25D4(GeneratedCDE80Record *record, struct127 *actor,
                  s32 selector, u64 flags) {
    u8 *output;
    s32 value;
    s32 tick;
    switch (record->field17) {
    case 0:
        break;
    case 1:
        if (selector != 255) func_150E7290(selector, 255, 0);
        break;
    case 2:
        if (selector != 255) {
            output = D_800D9EB8[selector];
            output[0] = record->field18;
            output[1] = record->field1C;
            output[2] = record->field20;
        }
        break;
    case 3:
        if (selector != 255) {
            func_150E68B0(actor, selector, record, (u8)record->field18);
        }
        break;
    case 6:
        if ((flags & 1) == 0) {
            D_800D3090 = 30;
            func_10010344(0x66F, actor, 24000, 400, 500);
        }
        tick = (u8)(D_800D3090 + (u32)D_800BE9E4);
        D_800D3090 = tick;
        if (tick >= 31) {
            value = actor->unkB2;
            if (value >= 1441) actor->unkB2 = 1200;
            else if (value <= 240) actor->unkB2 = 90;
            else actor->unkB2 = value - 240;
            D_800D3090 = 0;
        }
        break;
    case 8:
        func_151C8674((s32)actor, (s32)record);
        break;
    case 9:
        func_1515F270((u8 *)actor, (u8 *)record);
        break;
    case 10:
        func_151CE51C(actor, (u8 *)record);
        break;
    }
}

void func_15172E7C(struct127 *, s32, s32);

/* Dispatch eligible records using the live table and count after each helper. */
void func_150A278C(struct127 *actor) {
    u32 index;

    if (((u8 *)actor)[0x65] == 0) {
        for (index = 0; index < (u32)D_800D3094; index++) {
            if ((D_800D3098[index].flags >> 2) == 8 &&
                func_150A1DA0(actor, (s32)&D_800D3098[index], 0) == 0) {
                func_15172E7C(actor, D_800D3098[index].field17,
                             D_800D3098[index].field18);
            }
        }
    }
}

extern u64 D_800D30F0[];


/* Set a resource status byte and clear its bit from each active-set row. */
void func_150A2864(u32 identity, s32 status) {
    u64 *row;
    u32 word;
    u64 *bitIndex;
    u64 shift;

    identity &= 0xFFF;
    if (identity < (u32)D_800D3094) {
        ((u8 *)&D_800D3098[identity])[0x14] = status;
    }
    if (status == 1) {
        bitIndex = &shift;
        for (shift = identity & 0x3F, word = identity >> 6, row = D_800D30F0; ; ) {
            row[word] = ~(1ULL << *bitIndex) & row[word];
            row += 3;
            if (row == (u64 *)&D_800D3270) break;
        }
    }
}

/* Update optional word/byte parameters and clear field 0x1C. */
void func_150A2940(u32 identity, s32 value, s32 kind) {
    identity &= 0xFFF;
    if (identity < (u32)D_800D3094) {
        if (value != -1) {
            D_800D3098[identity].field18 = value;
        }
        if (kind != -1) {
            D_800D3098[identity].field17 = kind;
        }
        D_800D3098[identity].field1C = 0;
    }
}

/* Query a record through the actor mask or collision provider. */
s32 func_150A29C8(u32 actorIndex, u32 identity) {
    extern u16 D_800D2340;
    extern struct127 D_800CC2D0[];
    identity &= 0xFFF;
    if ((u32)D_800D3094 < identity) return 1;
    if ((u32)actorIndex < 16 && (D_800D2340 & (1 << actorIndex))) {
        if ((((u64 (*)[3])D_800D30F0)[actorIndex][identity >> 6] >>
              (identity & 0x3F)) & 1) {
            return 0;
        } else {
            return 1;
        }
    }
    return func_150A1DA0(&D_800CC2D0[actorIndex],
                          (s32)&D_800D3098[identity], 1);
}

/* Return the first listed record active for this actor, or -1. */
s32 func_150A2AEC(s32 actorIndex, s32 count, s32 *identities) {
    extern u16 D_800D2340;
    extern struct127 D_800CC2D0[];
    s32 i;
    u32 identity;
    if ((u32)actorIndex < 16 && (D_800D2340 & (1 << actorIndex))) {
        for (i = 0; i < count; i++) {
            identity = identities[i] & 0xFFF;
            if (identity < (u32)D_800D3094 &&
                ((((u64 (*)[3])D_800D30F0)[actorIndex][identity >> 6] >>
                  (identity & 0x3F)) & 1)) {
                return identity;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            identity = identities[i] & 0xFFF;
            if (identity < (u32)D_800D3094 &&
                func_150A1DA0(&D_800CC2D0[actorIndex],
                              (s32)&D_800D3098[identity], 1) == 0) {
                return identity;
            }
        }
    }
    return -1;
}

/* Original active-actor volume occupancy; OGL Note 640. */
extern u8 D_800D2138[];

/* Return the first active slot whose contact bitmap contains the volume. */
s32 func_150A2CA4(s32 selector) {
    s32 slot;

    selector &= 0xFFF;
    if ((u32)D_800D3094 < (u32)selector) return -1;
    slot = 0;
    do {
        if ((*(u16 *)(D_800D2138 + 0x208) & (1 << slot)) &&
            ((((u64 (*)[3])D_800D30F0)[slot][(u32)selector >> 6] >> (selector & 63U)) & 1)) {
            return slot;
        }
    } while (++slot != 16);
    return -1;
}

/* Original view-volume query; OGL Note 545. */
/* Test the current and previous view coordinates against one volume. */
s32 func_150A2D84(s32 viewIndex, s32 selector) {
    struct108 *view;
    struct127 query;

    view = &D_800DBFF0[viewIndex];
    selector &= 0xFFF;
    if ((u32)D_800D3094 < (u32)selector) return 1;
    query.x_position = view->unk2F8;
    query.y_position = view->unk2FC;
    query.z_position = view->unk300;
    query.unk180 = query.y_position;
    query.old_x_position = view->unk304;
    query.old_y_position = view->unk308;
    query.old_z_position = view->unk30C;
    return func_150A1DA0(&query, (s32)&D_800D3098[selector], 0);
}

/* Return one on the plane or on its nonpositive side. */
s32 func_150A2E4C(GeneratedCDE80Plane *plane, f32 value0, f32 value1,
                   f32 value2) {
    const volatile GeneratedCDE80Plane *origin;
    f32 factor0;
    f32 factor2;
    f32 result;
    f32 coefficient0;

    origin = plane;
    value0 = value0 - origin->origin0;
    value1 = value1 - origin->origin1;
    /* Retail reuses the adjusted second coordinate and discards the fourth argument. */
    value2 = value1 - origin->origin2;

    factor0 = plane->coefficient1;
    factor2 = plane->coefficient2;
    result = value2 * factor2 + value0 * factor0;
    coefficient0 = plane->coefficient0;
    factor2 = plane->scale;
    result = result * factor2 - value1 * coefficient0;
    if (result <= 0.0f) {
        return 1;
    }
    return 0;
}

extern struct127 D_800CC2D0[26];

/* Test a masked volume selector against the selected actor position. */
s32 func_150A2EE4(s32 actorIndex, s32 selector) {
    selector &= 0xFFF;
    if ((u32)D_800D3094 < (u32)selector) {
        return 1;
    }
    if ((D_800D3098[selector].flags & 3) == 3) {
        return func_150A2E4C(&D_800D3098[selector], D_800CC2D0[actorIndex].x_position,
                            D_800CC2D0[actorIndex].y_position, D_800CC2D0[actorIndex].z_position);
    }
    return 0;
}

/* Test a masked volume selector against the selected view position. */
s32 func_150A2FA4(s32 viewIndex, s32 selector) {
    struct108 *view;

    view = &D_800DBFF0[viewIndex];
    selector &= 0xFFF;
    if ((u32)D_800D3094 < (u32)selector) {
        return 1;
    }
    if ((D_800D3098[selector].flags & 3) == 3) {
        return func_150A2E4C(&D_800D3098[selector], view->unk2F8, view->unk2FC, view->unk300);
    }
    return 0;
}

/* Test whether a class-3 record of this subtype accepts the position. */
s32 func_150A3058(s32 subtype, s16 x, s16 y, s16 z) {
    u32 index;
    struct127 query;
    s32 offset;
    query.x_position = x;
    query.y_position = y;
    query.z_position = z;
    query.old_x_position = x;
    query.unk180 = y;
    query.old_y_position = y;
    query.old_z_position = z;
    for (index = 0, offset = 0; index < (u32)D_800D3094; index++, offset += 0x34) {
        if ((((u8 *)D_800D3098)[offset + 0x14] == 0) &&
            ((((u8 *)D_800D3098)[offset + 0x15] >> 2) == 3) &&
            (((u8 *)D_800D3098)[offset + 0x17] == subtype)) {
            if (func_150A1DA0(&query, offset + (u32)D_800D3098, 0) == 0) return 1;
        }
    }
    return 0;
}

/* Find the first matching record accepted by the position query. */
GeneratedCDE80Record *func_150A3194(s32 kind, s32 subtype, s32 x, s32 y, s32 z) {
    u32 index;
    struct127 query;
    s32 offset;

    query.x_position = x;
    query.y_position = y;
    query.z_position = z;
    query.old_x_position = x;
    query.unk180 = y;
    query.old_y_position = y;
    query.old_z_position = z;

    for (index = 0, offset = 0; index < (u32)D_800D3094; index++, offset += 0x34) {
        if ((((u8 *)D_800D3098)[offset + 0x14] == 0) &&
            ((((u8 *)D_800D3098)[offset + 0x15] >> 2) == kind) &&
            (((u8 *)D_800D3098)[offset + 0x17] == subtype)) {
            if (func_150A1DA0(&query, offset + (u32)D_800D3098, 0) == 0) {
                return (GeneratedCDE80Record *)(offset + (u32)D_800D3098);
            }
        }
    }
    return NULL;
}

s32 func_150A32B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct127 query;

    query.x_position = arg1;
    query.y_position = arg2;
    query.z_position = arg3;
    query.old_x_position = arg1;
    query.unk180 = arg2;
    query.old_y_position = arg2;
    query.old_z_position = arg3;

    if (func_150A1DA0(&query, arg0, 0) == 0) {
        return 1;
    }
    return 0;
}

void func_150A3330(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    *arg1 = D_800D3098[arg0].field17;
    *arg2 = D_800D3098[arg0].field18;
    *arg3 = D_800D3098[arg0].field1C;
    *arg4 = D_800D3098[arg0].field20;
}

/* Update the selected byte and word fields of a 0x34-byte record. */
void func_150A3398(s32 index, u16 mask, s32 value17, s32 value18, s32 value1C, s32 value20) {
    if (mask & 1) {
        D_800D3098[index].field17 = value17;
    }
    if (mask & 2) {
        D_800D3098[index].field18 = value18;
    }
    if (mask & 4) {
        D_800D3098[index].field1C = value1C;
    }
    if (mask & 8) {
        D_800D3098[index].field20 = value20;
    }
}

void func_150A3444(s32 index, s16 arg1, s16 arg2, s16 arg3) {
    D_800D3098[index].origin0 = arg1;
    D_800D3098[index].origin1 = arg2;
    D_800D3098[index].origin2 = arg3;
}

s32 func_150A3504(u8 *, f32 *, f32 *, f32 *);

s32 func_150A34B0(u8 *arg0, f32 *start, f32 *end, f32 *output) {
    if (arg0[0x14] == 1) {
        return 0;
    }
    if ((arg0[0x15] & 3) == 0) {
        return func_150A3504(arg0, start, end, output);
    }
    return 0;
}

extern f32 D_8009F674, D_8009F678;
f32 sqrtf(f32);

/* Clip the segment to the record's local height and radial intervals.
 * Retail rejects motion parallel to the cylinder axis. */
s32 func_150A3504(u8 *record, f32 *start, f32 *end, f32 *output) {
    GeneratedCDE80Record *r = (GeneratedCDE80Record *)record;
    f32 temp, bottom, top;
    f32 local[6];
    f32 sine, cosine, angle;
    f32 x, y, z;
    f32 delta[3], origin[3];
    f32 discriminant, inverse, near, far;
    f32 *point;
    struct { f32 x, y, z; } hit;
    f32 a, b, c;

    /* These IDO-only labels control scheduling without changing the intersection math. */
#if defined(__sgi) && !defined(__GNUC__)
transformEndpoints:
#endif
    x = start[0] - r->origin0;
    y = start[1] - r->origin1;
    z = start[2] - r->origin2;
    for (point = local; point != local + 6; point += 3) {
        cosine = r->coefficient2;
        sine = r->coefficient1;
        point[0] = x * cosine - z * sine;
        z = z * cosine + x * sine;
        cosine = r->scale;
        sine = r->coefficient0;
        point[2] = z * cosine - y * sine;
        point[1] = y * cosine + z * sine;
        if (point == local) {
            x = end[0] - r->origin0;
            y = end[1] - r->origin1;
            z = end[2] - r->origin2;
        }
    }
    /* Preserve the assignment order for IDO register allocation. */
    origin[0] = local[0];
    delta[0] = local[3] - local[0];
    delta[1] = local[4] - local[1];
    delta[2] = local[5] - local[2];
    origin[1] = local[1];
    origin[2] = local[2];
    if (delta[1] != 0.0f) {
        inverse = 1.0f / delta[1];
        bottom = -local[1] * inverse;
        top = (r->heightOffset - local[1]) * inverse;
        if (top < bottom) {
            temp = bottom;
            bottom = top;
            top = temp;
        }
        if (top < 0.0f || bottom > 1.0f) return 0;
        if (bottom < 0.0f) bottom = 0.0f;
        if (top > 1.0f) top = 1.0f;
    } else {
        if (origin[1] < 0.0f || local[1] > r->heightOffset) return 0;
        bottom = 0.0f;
        top = 1.0f;
    }
    a = delta[2] * delta[2] + delta[0] * delta[0];
    if (a == 0.0f) return 0;
    b = local[2] * delta[2] + delta[0] * local[0];
    b += b;
    c = local[2] * local[2] + local[0] * local[0] - r->radius * r->radius;
    discriminant = b * b - c * (4.0f * a);
    if (discriminant < 0.0f) return 0;
    discriminant = sqrtf(discriminant);
    inverse = 0.5f / a;
    near = (-b + discriminant) * inverse;
    far = (-b - discriminant) * inverse;
#if defined(__sgi) && !defined(__GNUC__)
orderRadialRoots:
#endif
    if (far < near) {
        temp = near;
        near = far;
        far = temp;
    }
    if (far < 0.0f || near > 1.0f) return 0;
    if (near < 0.0f) near = 0.0f;
    if (far > 1.0f) far = 1.0f;
    if (far < bottom || top < near) return 0;
    temp = near < bottom ? bottom : near;
    hit.x = delta[0] * temp + origin[0];
#if defined(__sgi) && !defined(__GNUC__)
finishLocalHit:
#endif
    hit.y = delta[1] * temp + origin[1];
    hit.z = delta[2] * temp + origin[2];
    angle = -(r->angle0 * D_8009F674);
    sine = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    output[2] = hit.z * cosine - hit.y * sine;
    output[1] = hit.y * cosine + hit.z * sine;
    angle = -(r->parameter10 * D_8009F678);
    sine = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    output[0] = hit.x * cosine - output[2] * sine;
    output[2] = output[2] * cosine + hit.x * sine;
    output[0] += r->origin0;
    output[1] += r->origin1;
    output[2] += r->origin2;
    return 1;
}
