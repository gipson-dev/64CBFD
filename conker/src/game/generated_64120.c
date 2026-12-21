#include <ultra64.h>
#include "structs.h"
extern f32 D_80098648;
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);
void func_15038468(f32 *, f32 *, f32, f32, f32, s32);


extern u8 D_80084404[];
void func_150A7CB0(f32 [4][4], f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);

struct struct108;
extern struct struct108 *D_800DBFF0;
extern s16 D_800C3FF4[];
extern f32 D_8009862C;

extern f32 D_800986EC;
extern f32 D_800C3FD0[];

/* Keep the sentinel wrapper's indirect call syntax for the original register schedule. */
typedef s32 (*SentinelPrimaryQuery)(s32, f32 *);
typedef s32 (*SentinelFallbackQuery)(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);

extern u8 D_800C3FFA;
extern u8 D_800C3E78;
extern u8 D_800CC2D0[];

/* Non-matching placeholders for the text-only asm slice asm/64120.s. */

extern u8 D_80098068[];
extern f32 D_80098250;

s32 allocate_memory(s32, s32, s32, s32);

void func_15036C70(u8 *arg0) {
    s32 offset;
    f32 value;

    *(void **) (arg0 + 0x324) = (void *)(u32)allocate_memory(0x48, 1, 0, 0);
    bzero(*(void **) (arg0 + 0x324), 0x48);
    value = D_80098250;
    for (offset = 0; offset < 0xC; offset += 4) {
        *(f32 *) (*(u8 **) (arg0 + 0x324) + offset) = value;
        *(f32 *) (*(u8 **) (arg0 + 0x324) + offset + 0xC) = value;
    }
}

extern u8 D_800C35EA[2];
extern u8 *D_800D154C;
extern f32 D_800C3FE8[];
extern f32 D_80098354, D_80098358, D_8009835C;

/* Retain both call views to preserve the phase caller's indirect call schedule. */
typedef void (*OrientationPhaseQuery15036CE8)(f32 *, s32, s32, s32, f32, s32, s32);
typedef void (*OrientationPhaseApply15036CE8)(s32, s32, f32 *, s32, s32, s32,
                                           s32, s32, s32, s32, s32, s32, s32);
void func_150379DC(f32 *, s32, s32, s32, f32, s32, s32);
void func_15038620(s32,s32,f32 *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);

/* Advance the current actor's orientation-query phase. */
void func_15036CE8(void) {
    u8 *actor;
    u8 *state;
    s32 firstPass;
    s32 followingPass;
    s32 queryKind;
    f32 fallback;

    actor = D_800CC2D0 + (u32)D_800C3E78 * 0x32CU;
    state = *(u8 **)(actor + 0x324);
    if (state == NULL) {
        return;
    }
    switch (actor[4]) {
    case 59:
    case 117:
    case 128:
    case 136:
    case 144:
    case 150:
    case 152:
    case 156:
    case 157:
    case 159:
    case 160:
    case 176:
    case 177:
    case 178:
    case 180:
        if (D_800C3FFA == 0) {
            D_800C3FFA = 1;
            return;
        }
        break;
    }
    if (D_800C35EA[0] == 1 && D_800C3FFA == 0) {
        D_800C3FFA = 1;
        return;
    }
    firstPass = 0;
    followingPass = 1;
    if (D_800C3FFA == 0) {
        queryKind = 7;
        followingPass = 0;
        firstPass = 1;
        if (*(u16 *)(D_800D154C + 0x2F8) & 0x100) {
            *(s16 *)(state + 0x3A) = 45;
            *(s16 *)(state + 0x40) = 64;
            fallback = D_80098354;
        } else {
            fallback = D_80098358;
            if (*(f32 *)state == fallback) {
                D_800C3FFA = 1;
                return;
            }
        }
    } else {
        queryKind = 12;
        fallback = D_8009835C;
    }
    if (D_800C3FFA == 0 && !(*(u16 *)(D_800D154C + 0x2F8) & 0x100)) {
        D_800C3FE8[0] = fallback;
        D_800C3FE8[1] = fallback;
        D_800C3FE8[2] = fallback;
    } else {
        ((OrientationPhaseQuery15036CE8)func_150379DC)(
            D_800C3FE8, queryKind, 0, D_800C3E78, 90.0f, 255, 0);
    }
    ((OrientationPhaseApply15036CE8)func_15038620)(
        queryKind, 0, D_800C3FE8, D_800C3E78, firstPass, 0, D_800C3FFA,
        3, 0, 0, 0, followingPass, 0);
    D_800C3FFA++;
}

extern u8 D_800BE616;
void func_1503B708(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);

/* Select the actor's orientation pair and query the point on the requested pass. */
void func_15036F34(void) {
    s32 first;
    s32 second;
    s32 mode = 1;
    s32 profile = 2;
    s32 count = 3;
    f32 *params;
    f32 distance = 1600000000.0f;
    f32 offset;
    s32 fixed;
    s32 range = 256;
    s32 invert;
    s32 special;
    s32 flag;
    s32 refresh;
    s32 invalid;
    s32 following = 1;
    s32 variant;

#define ORIENTATION_ACTOR (D_800CC2D0 + (u32)D_800C3E78 * 0x32CU)
    refresh = 0;
    fixed = 0;
    invert = 0;
    special = 0;
    flag = 0;
    variant = 0;
    offset = 0.0f;
    invalid = 0;
    switch (ORIENTATION_ACTOR[4]) {
    case 130:
        first = 12;
        second = 1;
        break;
    case 162:
        first = 4;
        second = 3;
        break;
    case 164:
        first = 4;
        second = 3;
        break;
    case 94:
        first = 4;
        second = 3;
        break;
    case 151:
        first = 4;
        second = 3;
        break;
    case 49:
        first = 5;
        second = 4;
        break;
    case 139:
        first = 33;
        second = 32;
        break;
    case 135:
    case 181:
        first = 4;
        second = 3;
        break;
    case 134:
        if (D_800C3FFA == 0) {
            first = 4;
            second = 3;
            mode = 10;
        } else {
            first = 5;
            second = 4;
        }
        break;
    case 153:
        if (D_800C3FFA == 0) {
            first = 4;
            second = 3;
            mode = 10;
        } else {
            first = 5;
            second = 4;
        }
        break;
    case 17:
        if (D_800C3FFA == 0) {
            first = 4;
            second = 3;
            mode = 10;
        } else {
            first = 5;
            second = 4;
        }
        break;
    case 20:
        if (D_800C3FFA == 0) {
            first = 4;
            second = 3;
            mode = 10;
        } else {
            first = 5;
            second = 4;
        }
        break;
    case 121:
        first = 27;
        second = 26;
        break;
    case 33:
        first = 25;
        second = 24;
        break;
    /* Later passes either refresh a different pair or publish the sentinel. */
    case 123:
        if (D_800C3FFA == 0) {
            first = 3;
            second = 2;
        } else {
            offset = -165.0f;
            profile = 10;
            mode = 7;
            switch (*(u16 *)(ORIENTATION_ACTOR + 0x84)) {
            case 7:
            case 9:
                invert = 1;
                break;
            case 20:
                range = 126;
                offset = 0.0f;
                mode = 9;
                profile = 11;
                break;
            default:
                invalid = 1;
                break;
            }
            if (D_800C3FFA == 1) {
                first = 22;
                second = 22;
                variant = 2;
                refresh = 1;
            } else {
                first = 26;
                second = 26;
                variant = 1;
            }
        }
        flag = 1;
        break;
    case 124:
        first = 1;
        second = 0;
        invert = 1;
        variant = 3;
        break;
    case 108:
        first = 17;
        second = 16;
        break;
    case 52:
        first = 4;
        second = 3;
        break;
    case 118:
        first = 4;
        second = 3;
        break;
    case 105:
        first = 4;
        second = 3;
        break;
    case 138:
        if (D_800BE616 || *(s32 *)(ORIENTATION_ACTOR + 0x2E8) == 1) return;
        first = 4;
        second = 0;
        offset = -100.0f;
        count = 2;
        profile = 12;
        break;
    case 90:
    case 95:
    case 116:
    case 122:
    case 141:
        first = 3;
        second = 2;
        break;
    case 88:
        first = 4;
        second = 3;
        break;
    case 91:
        first = 4;
        second = 3;
        break;
    case 84:
        first = 29;
        second = 28;
        invert = 1;
        break;
    case 41:
        first = 2;
        second = 1;
        break;
    case 75:
        if (D_800C3FFA == 0) {
            first = 43;
            second = 4;
            mode = 6;
            following = 0;
        } else {
            first = 44;
            second = 4;
        }
        invert = 1;
        flag = 1;
        break;
    case 80:
    case 154:
    case 155:
        first = 13;
        second = 2;
        break;
    case 74:
        first = 1;
        second = 0;
        count = 1;
        fixed = 1;
        break;
    case 71:
        first = 1;
        second = 0;
        count = 1;
        fixed = 1;
        break;
    case 68:
        first = 3;
        second = 3;
        break;
    case 40:
        if (D_800C3FFA == 0) {
            first = 2;
            second = 0;
            count = 1;
            fixed = 1;
            mode = 4;
            special = 1;
        } else {
            first = 3;
            second = 2;
            count = 2;
            fixed = 1;
            mode = 4;
            special = 1;
        }
        break;
    case 43:
        first = 1;
        second = 0;
        profile = 3;
        mode = 3;
        count = 1;
        fixed = 1;
        invert = 1;
        break;
    case 58:
    case 61:
        first = 5;
        second = 4;
        profile = 5;
        break;
    case 83:
    case 165:
        first = 5;
        second = 0;
        profile = 7;
        break;
    case 54:
        first = 4;
        second = 3;
        profile = 4;
        break;
    case 45:
        first = 5;
        second = 4;
        invert = 1;
        break;
    case 12:
    case 22:
    case 34:
    case 179:
        first = 4;
        second = 3;
        break;
    case 125:
        first = 4;
        second = 3;
        break;
    case 32:
    case 140:
    case 147:
        first = 2;
        second = 1;
        break;
    case 5:
    case 173:
    case 174:
    case 175:
        if (D_800C3FFA == 0) {
            first = 1;
            second = 0;
            mode = 2;
            following = 0;
        } else {
            first = 16;
            second = 1;
        }
        break;
    case 18:
        count = 2;
        profile = 8;
        flag = 1;
        if (D_800C3FFA == 0) {
            first = 1;
            second = 0;
        } else if (D_800C3FFA == 1) {
            first = 3;
            second = 0;
        } else {
            first = 5;
            second = 0;
        }
        invert = 1;
        break;
    default:
        return;
    }

    if (invalid) {
        D_800C3FE8[0] = -99999.0f;
        D_800C3FE8[1] = -99999.0f;
        D_800C3FE8[2] = -99999.0f;
    } else if (D_800C3FFA == 0 || refresh) {
        params = (f32 *)(D_80098068 + profile * 24);
        func_1503B708(D_800C3FE8, first, second, D_800C3E78, params[-6] + params[-2],
                      range, &distance, fixed, invert, flag, variant);
        D_800C3FE8[1] += offset;
    }
    func_15038620(first, second, D_800C3FE8, D_800C3E78, profile, mode, D_800C3FFA,
                  count, fixed, special, 0, following, variant);
    D_800C3FFA++;
}
#undef ORIENTATION_ACTOR

typedef struct {
    f32 (*matrices)[4][4];
    u8 retained04[0x328];
} MatrixQueryActorSlot15037698;
extern MatrixQueryActorSlot15037698 D_800CC4A4[];

/* Publish the original point only when its matrix-derived angle is accepted. */
s32 func_15037698(s32 actorIndex, s32 sourceIndex, s32 basisIndex,
                  f32 x, f32 y, f32 z, f32 *output,
                  f32 limit, s32 bypass, s32 mode) {
    f32 (*source)[4];
    f32 (*basis)[4];
    f32 work[10]; /* Angle result, retained orientation and position delta. */
    f32 secondAngle;
    s32 *actorIndexAddress = &actorIndex;
    f32 unusedScratch[2]; /* Retain the retail scratch-frame extent. */

    if (bypass) {
        output[0] = x;
        output[1] = y;
        output[2] = z;
        return 1;
    }
    basis = (f32 (*)[4])D_800CC4A4[(u32)*actorIndexAddress].matrices;
    if (basis != NULL) {
        source = basis + ((u32)sourceIndex << 2);
        basis += (u32)basisIndex << 2;
        basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
        source[0][3] = 0.0f;
        source[1][3] = 0.0f;
        source[2][3] = 0.0f;
        basis[3][3] = 1.0f;
        source[3][3] = 1.0f;
        work[4] = source[1][0];
        work[5] = source[1][1];
        work[6] = source[1][2];
        work[7] = x - source[3][0];
        work[8] = y - source[3][1];
        work[9] = z - source[3][2];
        func_15038468(&work[0], &secondAngle,
            (work[7] * basis[0][0] + work[8] * basis[0][1]) + basis[0][2] * work[9],
            (work[7] * basis[1][0] + work[8] * basis[1][1]) + basis[1][2] * work[9],
            (work[7] * basis[2][0] + work[8] * basis[2][1]) + basis[2][2] * work[9], mode);
        if (work[0] < limit && -limit < work[0]) {
            output[0] = x;
            output[1] = y;
            output[2] = z;
            return 1;
        }
    }
    return 0;
}

/* Query the actor's override mode before falling back to ordinary targeting. */
s32 func_15037880(s32 index, f32 *output) {
    u8 *actor;
    s32 mode;
    f32 dx, dz;

    actor = D_800CC2D0 + ((u32)index * 0x32CU);
    mode = *(u16 *)(actor + 0x2F8) & 7;
    if (mode == 1) {
        output[0] = *(f32 *)((u8 *)D_800DBFF0 + 0x2F8);
        output[1] = *(f32 *)((u8 *)D_800DBFF0 + 0x2FC);
        output[2] = *(f32 *)((u8 *)D_800DBFF0 + 0x300);
        return 1;
    }
    if (mode == 2) {
        if (actor[5] == 4) {
            dx = *(f32 *)(actor + 0x14) - (f32)D_800C3FF4[0];
            dz = *(f32 *)(actor + 0x1C) - (f32)D_800C3FF4[2];
            if (dx * dx + dz * dz > D_8009862C) return 1;
        }
        output[0] = (f32)D_800C3FF4[0];
        output[1] = (f32)D_800C3FF4[1];
        output[2] = (f32)D_800C3FF4[2];
        return 1;
    }
    if (mode == 3) return 1;
    return 0;
}


extern f32 D_80098630, D_80098634, D_80098638;
extern u8 D_800BE9C0;
extern u32 D_80084400, D_800C6654;
typedef struct {
    s16 x, y, z;
    u16 disabled;
    u32 radiusSquared;
    s16 unused, upper, lower, actionIndex;
} QueryPoint150379DC;
typedef struct { s32 category[8]; } QueryTypes150379DC;
extern QueryPoint150379DC *D_800C6650;
extern QueryTypes150379DC D_800843E0;
extern u8 D_800DCE50[], D_800DD190[];
s32 func_150319CC(s32, u8 *);
u8 *func_15083E90(u8);
void func_15043FF0(vertex *, struct113 *);
void func_1507E9E8(s32, s32);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);

/* Resolve an orientation point, preferring overrides before the distance search. */
void func_150379DC(f32 *output, s32 source, s32 basis, s32 slot, f32 limit, s32 preferred, s32 mode) {
    s32 typeId;
    s32 actorResult;
    u8 *actor;
    s32 selectionKind;
    s16 actorX;
    f32 x, y, z, dx, dy, dz;
    s32 bestRecord;
    f32 distance;
    f32 rangeSquared;
    u8 *desc;
    vertex forcedPoint;
    u8 *attachment;
    u8 *state;
    struct113 *matrix;
    vertex target;
    u8 *linkedActor;
    f32 point[3];
    f32 listRadiusSquared;
    QueryTypes150379DC categories;
    s32 i;
    QueryPoint150379DC *record;
    u8 *node;
    s32 *category;
    s32 action; /* List validity during the scan, then the signed record action. */
    f32 sentinel;
    f32 squared;
    u8 *table;

    sentinel = D_80098630;
    output[0] = sentinel;
    output[1] = sentinel;
    output[2] = sentinel;
    D_800C3FD0[0] = sentinel;
    D_800C3FD0[1] = sentinel;
    D_800C3FD0[2] = sentinel;
    if (D_800C35EA[0] == 1 || D_800C35EA[1] == 1) return;

    actor = D_800CC2D0 + slot * 0x32C;
    desc = *(u8 **)(actor + 0x318);
    if (desc && *(s32 *)(desc + 0x2C) == 0x100 && *(s16 *)(desc + 0x73C)) {
        forcedPoint = *(vertex *)(desc + 0x740);
        output[0] = forcedPoint.x;
        output[1] = forcedPoint.y;
        output[2] = forcedPoint.z;
        return;
    }
    if (func_15037880(slot, output)) return;
    if (slot == 0 && *(u16 *)(actor + 0x84) == 0x81) {
        attachment = (u8 *)(u32)func_150319CC(31, actor);
        if (attachment && (state = *(u8 **)(attachment + 0x48)) && state[0x3F6] &&
            (matrix = ((struct113 **)(state + 0x3E8))[D_800BE9C0]) &&
            (linkedActor = func_15083E90(attachment[0]))) {
            if (linkedActor[5] == 5) {
                target.x = *(f32 *)(linkedActor + 0x14);
                target.y = *(f32 *)(linkedActor + 0x18);
                target.z = *(f32 *)(linkedActor + 0x1C);
            } else {
                func_15043FF0(&target, matrix);
            }
            if (func_15037698(slot, source, basis, target.x, target.y, target.z, output, limit, 0, mode)) return;
        }
    }
    actorX = (s16)*(f32 *)(actor + 0x14);
    rangeSquared = D_80098634;
    distance = rangeSquared;
    selectionKind = 0;
    actorResult = func_150380C0(output, source, basis, slot, limit, preferred, &distance, 0, 0, 0, mode);
    if (actorResult && distance != rangeSquared) selectionKind = 1;

    /* Scan once from the cached record. Apply the height adjustment only
     * when testing the angle, after comparing the unadjusted distance. */
    if (D_80084400 >= D_800C6654) D_80084400 = 0;
    bestRecord = -1;
    if (D_800C6654) {
        i = D_80084400;
        do {
            record = &D_800C6650[i];
            if (actorX < record->upper && actorX > record->lower && record->disabled == 0) {
                rangeSquared = (f32)record->radiusSquared;
                x = record->x;
                y = record->y;
                z = record->z;
                dx = actorX - x;
                dz = *(f32 *)(actor + 0x1C) - z;
                dy = *(f32 *)(actor + 0x18) - y;
                dz *= dz;
                dy *= dy;
                squared = dx * dx + dz + dy;
                if (squared < rangeSquared && squared < distance &&
                    func_15037698(slot, source, basis, x, y + 50.0f, z, output, limit, 0, mode)) {
                    bestRecord = i;
                    distance = squared;
                }
            }
            if ((u32)++i == D_800C6654) i = 0;
        } while ((u32)i != D_80084400);
        if (bestRecord != -1) {
            D_80084400 = bestRecord;
            selectionKind = 2;
        }
    }

    /* Each of the two tables has eight relevant lists. Types 25 and 72
     * use a separate position and can be suppressed by the halfword at 0x66. */
    categories = D_800843E0;
    rangeSquared = D_80098638;
    table = D_800DCE50;
    do {
        for (category = categories.category; category != categories.category + 8; category++) {
            typeId = *category;
            for (node = ((u8 **)table)[typeId]; node; node = *(u8 **)(node + 8)) {
                if (typeId == 25 || typeId == 72) {
                    if (!*(u16 *)(node + 0x66)) {
                        point[0] = *(f32 *)(node + 0x38);
                        point[1] = *(f32 *)(node + 0x3C);
                        point[2] = *(f32 *)(node + 0x40);
                        listRadiusSquared = rangeSquared;
                        action = 1;
                    } else {
                        action = 0;
                    }
                } else {
                    point[0] = *(f32 *)(node + 0x98);
                    point[1] = *(f32 *)(node + 0x9C);
                    point[2] = *(f32 *)(node + 0xA0);
                    listRadiusSquared = rangeSquared;
                    action = 1;
                }
                if (action) {
                    x = point[0];
                    y = point[1];
                    z = point[2];
                    dx = actorX - x;
                    dz = *(f32 *)(actor + 0x1C) - z;
                    dy = *(f32 *)(actor + 0x18) - y;
                    dz *= dz;
                    dy *= dy;
                    squared = dx * dx + dz + dy;
                    if (squared < listRadiusSquared &&
                        (actorX - point[0]) * (actorX - point[0]) + dz + dy < distance &&
                        func_15037698(slot, source, basis, x, y, z, output, limit, 0, mode)) {
                        selectionKind = 3;
                        distance = squared;
                    }
                }
            }
        }
        table += 0x1A0;
    } while (table != D_800DD190);
    /* Only actor and record selections can trigger a one-based action. */
    if (selectionKind == 1) {
        func_1507E9E8((s32)(u32)actor, actorResult - 1);
    } else if (selectionKind == 2) {
        action = D_800C6650[bestRecord].actionIndex;
        if (action) func_1507E9E8((s32)(u32)actor, action - 1);
    }
}

#define QUERY_ACTOR(i) (D_800CC2D0 + (u32)(i) * 0x32C)
extern f32 D_8009863C, D_80098640, D_80098644;
extern u8 D_800CC40B[];

/* Scan actor slots for the nearest eligible point within the angle limit.
 * A preferred type bypasses both distance tests and stops the search on success. */
s32 func_150380C0(f32 *output, s32 source, s32 basis, s32 slot, f32 limit,
                  s32 preferred, f32 *distance, s32 bypass, s32 filter,
                  s32 wideRange, s32 mode) {
    s32 index;
    f32 squared;
    f32 dx, dz, dy;
    s32 selected = -1;
    f32 range;
    s32 type;
    s32 slotNumber;
    s32 allowSame = 1;
    s32 excluded = -1;
    f32 sentinel;

    if (D_800C35EA[0] == 1 || D_800C35EA[1] == 1) {
        sentinel = D_8009863C;
        output[0] = sentinel;
        output[1] = sentinel;
        output[2] = sentinel;
        return 0;
    }
    slotNumber = slot + 1;
    type = QUERY_ACTOR(slot)[4];
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        allowSame = 0;
    }
    if (type == 0x2D) {
        excluded = 0x2C;
    }
    if (!wideRange) {
        range = (f32)(QUERY_ACTOR(slot)[0x23D] * 8);
        range *= range;
    } else {
        range = D_80098640;
    }
    for (index = 0; index < 25; index++) {
        if (!*(s32 *)QUERY_ACTOR(index)) continue;
        if (QUERY_ACTOR(index)[4] == 0xFF) continue;
        if (index == slot) continue;
        if (QUERY_ACTOR(index)[0x65] == slotNumber) continue;
        if (QUERY_ACTOR(slot)[0x65] == index + 1) continue;
        if (!allowSame && type == QUERY_ACTOR(index)[4]) continue;
        if (QUERY_ACTOR(index)[4] == excluded) continue;
        if ((filter || (*(u16 *)(QUERY_ACTOR(slot) + 0x2F8) & 7) == 4) && QUERY_ACTOR(index)[0x127] == 0xFF) continue;
        if ((*(u16 *)(QUERY_ACTOR(slot) + 0x2F8) & 7) == 5 && QUERY_ACTOR(index)[0x127] != 0xFF) continue;
        dx = *(f32 *)(QUERY_ACTOR(slot) + 0x14) - *(f32 *)(QUERY_ACTOR(index) + 0x14);
        dz = *(f32 *)(QUERY_ACTOR(slot) + 0x1C) - *(f32 *)(QUERY_ACTOR(index) + 0x1C);
        dy = *(f32 *)(QUERY_ACTOR(slot) + 0x18) - *(f32 *)(QUERY_ACTOR(index) + 0x18);
        dx *= dx;
        dz *= dz;
        dy *= dy;
        squared = dx + dz + dy;
        if (index == QUERY_ACTOR(slot)[0x222] && (QUERY_ACTOR(slot)[0x223] == 1 || QUERY_ACTOR(slot)[0x223] == 12)) {
            squared = 0.0f;
        }
        if ((squared < range && squared < *distance) || preferred == QUERY_ACTOR(index)[4]) {
            if (func_15037698(slot, source, basis, *(s16 *)(QUERY_ACTOR(index) + 0x1A4),
                              *(s16 *)(QUERY_ACTOR(index) + 0x1AA), *(s16 *)(QUERY_ACTOR(index) + 0x1A8),
                              output, limit, bypass, mode)) {
                *distance = squared;
                selected = index;
                if (preferred == QUERY_ACTOR(index)[4]) break;
            }
        }
    }
    if (selected != -1) {
        return D_800CC40B[(u32)selected * 0x32C] + 1;
    }
    sentinel = D_80098644;
    output[0] = sentinel;
    output[1] = sentinel;
    output[2] = sentinel;
    return 0;
}

#undef QUERY_ACTOR

/* Recover mode-selected angle pairs, then retain ordered output scaling.
 * Output aliases remain observable between each store, reload and wrap.
 */
void func_15038468(f32 *firstAngle, f32 *secondAngle,
                   f32 x, f32 y, f32 z, s32 mode) {
    f32 radiansToDegrees;

    switch (mode) {
    case 0:
        *firstAngle = func_150484A0(x, z);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 1:
        *firstAngle = func_150484A0(-z, x);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 2:
        *firstAngle = func_150484A0(z, -x);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 3:
        *firstAngle = func_150484A0(z, -y);
        *secondAngle = func_150484A0(-x, sqrtf(y * y + z * z));
        break;
    }
    radiansToDegrees = D_80098648;
    *firstAngle *= radiansToDegrees;
    *secondAngle *= radiansToDegrees;
    if (*firstAngle > 180.0f) {
        *firstAngle -= 360.0f;
    }
    if (*secondAngle > 180.0f) {
        *secondAngle -= 360.0f;
    }
}

typedef struct {
    u8 *object;
    u8 retained04[0x328];
} CoordinateBoundsActorSlot;
extern CoordinateBoundsActorSlot D_800CC5E8[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern u8 D_800BEAC0, D_800BEA0C, D_800BE9B4, D_800C3FDC;
extern f32 D_800C3FE0, D_800C3FE4;
extern s32 D_800BE9E4;
extern f32 D_8009864C, D_80098650, D_80098654, D_80098658, D_8009865C;
extern f32 D_800981A0[][4];
s32 func_15021DB8(f32 *, f32 *, f32 *, f32 *, s32, s32);
f32 *func_15039ED0(s32, f32 *, f32 *, f32 *, f32 *, f32, f32, s32, s32);
void func_150A8050(f32[4][4], f32, f32, f32);
void func_15049CB8(f32[4][4], f32 *);
void func_15049C40(f32 *, f32 *);
void func_15049EDC(f32 *, f32 *, f32, f32 *);
void func_1504A140(f32 *, f32 *);
typedef struct {
    f32 yaw[3], pitch[3], yawStep[3], pitchStep[3];
    u8 hold[3], fade[3], blocked[3], pad;
    s16 yawOffset[3], pitchOffset[3];
} OrientationState;
typedef f32 OrientationMatrix[4][4];
#define DOT(n) (vec[0] * basis[n][0] + vec[1] * basis[n][1] + vec[2] * basis[n][2])
#define ANGLES()                                                                                             \
    yawDelta = DOT(0);                                                                                       \
    pitchDelta = DOT(1);                                                                                     \
    length = DOT(2);                                                                                         \
    func_15038468(&yaw, &pitch, yawDelta, pitchDelta, length, axis)
#define LIMIT(a, b) func_15039ED0(profile, &yaw, &pitch, a, b, baseYaw, basePitch, actorIndex, slot)
#define RESET()                                                                                              \
    state->yawStep[slot] = 0;                                                                                \
    state->pitchStep[slot] = 0;                                                                              \
    state->yaw[slot] = pitchGain;                                                                            \
    state->pitch[slot] = pitchGain;                                                                          \
    state->yawOffset[slot] = 0;                                                                              \
    state->pitchOffset[slot] = 0
#define SMOOTH(step, delta, limit)                                                                           \
    if (fabsf(delta) < fabsf(step) + limit)                                                                  \
        step = delta;                                                                                        \
    else                                                                                                     \
        step += limit * (delta < 0.0f ? -1 : 1)
#define RESTORE(col)                                                                                         \
    if (scale[col] != 1.0f) {                                                                                \
        source[0][col] *= scale[col];                                                                        \
        source[1][col] *= scale[col];                                                                        \
        source[2][col] *= scale[col];                                                                        \
    }
#define DECAY(x)                                                                                             \
    if (column < ((x) < 0 ? -(x) : (x)))                                                                     \
        (x) -= column * ((x) < 0 ? -1 : 1);                                                                  \
    else                                                                                                     \
        (x) = 0
/* Aim the selected actor matrix at a focus point. Each of the three slots
 * retains its own angles, velocity limits, hold time and transition state. */
void func_15038620(s32 first, s32 second, f32 *focus, s32 actorIndex, s32 profile, s32 mode, s32 slot,
                   s32 mask, s32 fixed, s32 relative, s32 bias, s32 unusedFollowing, s32 axis) {
    f32(*source)[4], (*basis)[4];
    OrientationMatrix result;
    f32 scale[3], vec[3];
    s32 reservedFrame[3]; /* Preserve the IDO stack layout. */
    f32 yaw, pitch, roll;
    OrientationMatrix rotation, from, to;
    f32 direction[3];
    f32 baseYaw, basePitch, outYaw, outPitch;
    f32 reserved;
    s32 reservedWord, override, expired;
    s32 blend;
    f32 weight, limitY, limitP, pitchDelta, yawDelta;
    s32 missing, blocked;
    f32 forcedPitch, forcedYaw;
    f32 adjustedPitch, adjustedYaw;
    OrientationState *state;
    s32 column, row;
    f32 quatTo[4], quatFrom[4], quat[4];
    f32 yawGain, pitchGain, length, inverseLength;

    u8 *object;

#define AIM_ACTOR (D_800CC2D0 + actorIndex * 0x32C)
    state = *(OrientationState **)(AIM_ACTOR + 0x324);
    if (!state)
        return;
    yaw = 0;
    pitch = 0;
    roll = 0;
    if (!D_800C3FFA)
        AIM_ACTOR[0x2CA] = 0;
    override = func_15021DB8(&yaw, &pitch, &roll, focus, actorIndex, 0);
    if (override) {
        forcedYaw = yaw;
        forcedPitch = pitch;
    }
    blend = 0;
    outPitch = 0.0f;
    outYaw = 0.0f;
    D_800C3FDC = 0;
    /* The pitch gain temporary holds the missing-focus sentinel until smoothing. */
    pitchGain = D_8009864C;
    if (focus[0] == pitchGain && focus[1] == pitchGain && focus[2] == pitchGain)
        missing = 1;
    else
        missing = 0;
    if (missing) {
        if (!override && !state->hold[slot]) {
            state->yawStep[slot] = 0;
            state->pitchStep[slot] = 0;
            state->fade[slot] = 10;
            state->yaw[slot] = pitchGain;
            state->pitch[slot] = pitchGain;
            state->yawOffset[slot] = 0;
            state->pitchOffset[slot] = 0;
            return;
        }
    }
    blocked = AIM_ACTOR[0x2FB] & 4;
    if (!override && blocked) {
        if (!state->blocked[slot])
            state->fade[slot] = 10;
        if (!state->fade[slot]) {
            RESET();
            return;
        }
    }
    expired = 0;
    state->blocked[slot] = blocked;
    if (state->fade[slot] < 2) {
        if ((s32)state->hold[slot] > 0) {
            if (!D_800BEAC0 && !D_800BEA0C)
                state->hold[slot]--;
            if (state->hold[slot] == 0)
                expired = 1;
        }
    }
    if (!missing && state->hold[slot] && state->hold[slot] < 10) {
        state->fade[slot] = (-state->hold[slot] * 10 + 100) / 10.0f;
        state->hold[slot] = 0;
    }
    direction[1] = 0;
    switch (axis) {
    case 0:
        direction[0] = 0;
        direction[2] = 1.0f;
        break;
    case 1:
        direction[2] = 0;
        direction[0] = 1.0f;
        break;
    case 2:
        direction[2] = 0;
        direction[0] = -1;
        break;
    case 3:
        direction[0] = direction[2] = 0;
        direction[1] = -1;
        break;
    }
#define AIM_MATRICES (*(OrientationMatrix **)(AIM_ACTOR + 0x1D4))
    basis = AIM_MATRICES[second];
    source = AIM_MATRICES[first];
    basis[0][3] = basis[1][3] = basis[2][3] = 0;
    source[0][3] = source[1][3] = source[2][3] = 0;
    basis[3][3] = source[3][3] = 1;
    if (!override) {
#define PROJECT(n) direction[0] * source[0][n] + direction[1] * source[1][n] + direction[2] * source[2][n]
        vec[0] = PROJECT(0);
        vec[1] = PROJECT(1);
        vec[2] = PROJECT(2);
        ANGLES();
        pitchGain = D_80098650;
    }
    if (yaw > 180.0f)
        yaw -= 360;
    if (pitch > 180.0f)
        pitch -= 360;
    if (state->yaw[slot] == pitchGain) {
        state->yaw[slot] = yaw;
        state->pitch[slot] = pitch;
        state->yawStep[slot] = 0;
        state->pitchStep[slot] = 0;
    }
    if (!D_800C3FFA)
        AIM_ACTOR[0x2CA] = (s32)(yaw * D_80098654);
    baseYaw = yaw;
    basePitch = pitch;
    if ((expired && !override) || D_800BE9B4) {
        LIMIT(&outYaw, &outPitch);
        state->yawStep[slot] = 0;
        state->pitchStep[slot] = 0;
        state->yaw[slot] = yaw;
        state->fade[slot] = 10;
        state->yaw[slot] = state->pitch[slot] = D_80098658;
        return;
    }
    vec[0] = focus[0] - source[3][0];
    vec[1] = focus[1] - source[3][1];
    vec[2] = focus[2] - source[3][2];
    /* The object-type exception mirrors the vector about a point ten units up. */
    if (!missing || override) {
        if (!override) {
            ANGLES();
            if (yaw > 0)
                yaw -= bias;
            else if (yaw < 0)
                yaw += bias;
        } else {
            D_800C3FDC = 1;
            D_800C3FE0 = yaw;
            D_800C3FE4 = pitch;
        }
        object = D_800CC5E8[(u32)D_800C3E78].object;
        if (object && *(s32 *)(object + 0x2C) == 0x100 && (yaw > 100 || yaw < -100)) {
            vec[0] = -vec[0];
            vec[1] = 20.0f - vec[1];
            vec[2] = -vec[2];
            ANGLES();
        }
        D_800C3FD0[0] = vec[0] * 100.0f + source[3][0];
        D_800C3FD0[1] = vec[1] * 100.0f + source[3][1];
        D_800C3FD0[2] = vec[2] * 100.0f + source[3][2];
        if (!fixed)
            LIMIT(&outYaw, &outPitch);
    } else {
        yaw = baseYaw;
        pitch = basePitch;
    }
    /* Freeze both angles while either global pause flag is set. */
    if (!D_800BEAC0 && !D_800BEA0C) {
        yawGain = D_800981A0[mode][0];
        pitchGain = D_800981A0[mode][1];
        limitY = D_800981A0[mode][2];
        limitP = D_800981A0[mode][3];
        if (D_800C35EA[0] == 1) {
            yawGain = pitchGain = 1.0f;
            limitY = limitP = 5.0f;
        }
        if (state->fade[slot] > 0) {
            blend = 2;
            weight = 10 - state->fade[slot];
            weight /= 10;
            if (!blocked)
                weight = 1.0f - weight;
        } else if (state->hold[slot] && state->hold[slot] < 10) {
            blend = 1;
            weight = 10 - state->hold[slot];
            weight /= 10;
        }
        if (blend == 1) {
            yawGain += (1.0f - yawGain) * weight;
            pitchGain += (1.0f - pitchGain) * weight;
        }
        if (fixed) {
            if (yaw > 90 && state->yaw[slot] < -90)
                state->yaw[slot] += 360;
            else if (yaw < -90 && state->yaw[slot] > 90)
                state->yaw[slot] -= 360;
        }
        yawDelta = (yaw - state->yaw[slot]) * yawGain;
        pitchDelta = (pitch - state->pitch[slot]) * pitchGain;
        if (blend) {
            yaw = state->yaw[slot] + yawDelta;
            pitch = state->pitch[slot] + pitchDelta;
        } else {
            SMOOTH(state->yawStep[slot], yawDelta, limitY);
            SMOOTH(state->pitchStep[slot], pitchDelta, limitP);
            yaw = state->yawStep[slot] + state->yaw[slot];
            pitch = state->pitchStep[slot] + state->pitch[slot];
        }
        if (!fixed)
            LIMIT(NULL, NULL);
    } else {
        yaw = state->yaw[slot];
        pitch = state->pitch[slot];
    }
    if (!(mask & 1))
        yaw = baseYaw;
    if (!(mask & 2))
        pitch = basePitch;
    if (override) {
        blend = 0;
        yaw = forcedYaw;
        pitch = forcedPitch;
    }
    if (!D_800C3FFA)
        AIM_ACTOR[0x2CA] = (s32)(yaw * D_8009865C);
    adjustedYaw = state->yawOffset[slot] + yaw;
    adjustedPitch = state->pitchOffset[slot] + pitch;
    switch (axis) {
    case 0:
        func_150A8050(from, 0, 0, roll);
        func_150A8050(to, -adjustedPitch, adjustedYaw, 0);
        break;
    case 2:
        func_150A8050(from, 0, 0, -adjustedPitch);
        func_150A8050(to, roll, adjustedYaw, 0);
        break;
    case 1:
        func_150A8050(from, 0, 0, adjustedPitch);
        func_150A8050(to, roll, adjustedYaw, 0);
        break;
    case 3:
        func_150A8050(from, 0, 0, -adjustedPitch);
        func_150A8050(to, -adjustedYaw, roll, 0);
        break;
    }
    func_150A7A48(from, to, rotation);
    func_150A7A48(rotation, basis, result);
    result[3][0] = source[3][0];
    result[3][1] = source[3][1];
    result[3][2] = source[3][2];
    if (blend) {
        /* Retail measures rows but normalizes columns before quaternion interpolation. */
        bcopy(source, from, 64);
        bcopy(result, to, 64);
#define LENGTH(m)                                                                                            \
    sqrtf(m[column][0] * m[column][0] + m[column][1] * m[column][1] + m[column][2] * m[column][2])
        for (column = 0; column < 3; column++) {
            length = LENGTH(source);
            scale[column] = length;
            inverseLength = 1.0f / length;
            for (row = 0; row < 3; row++)
                from[row][column] = source[row][column] * inverseLength;
            length = LENGTH(result);
            inverseLength = 1.0f / length;
            for (row = 0; row < 3; row++)
                to[row][column] = result[row][column] * inverseLength;
        }
        func_15049CB8(to, quatTo);
        func_15049CB8(from, quatFrom);
        func_15049C40(quatTo, quatFrom);
        func_15049EDC(quatTo, quatFrom, weight, quat);
        func_1504A140(quat, &result[0][0]);
    } else {
        scale[0] = 1;
        scale[1] = 1;
        scale[2] = 1;
    }
    /* Relative mode composes the rotation directly with the original matrix. */
    if (relative) {
        func_150A7A48(rotation, source, from);
        bcopy(from, source, 64);
    } else {
        bcopy(result, source, 64);
        if (blend) {
            RESTORE(0);
            RESTORE(1);
            RESTORE(2);
        }
    }
    state->yaw[slot] = yaw;
    state->pitch[slot] = pitch;
    if (!D_800BEAC0 && !D_800BEA0C && state->fade[slot] > 0)
        state->fade[slot]--;
    if (!missing)
        state->hold[slot] = 40;
    /* Reuse the loop counter for the per-tick offset decay. */
    column = D_800BE9E4 * 10;
    DECAY(state->yawOffset[slot]);
    DECAY(state->pitchOffset[slot]);
}
#undef DOT
#undef ANGLES
#undef LIMIT
#undef RESET
#undef SMOOTH
#undef RESTORE
#undef DECAY
#undef PROJECT
#undef LENGTH
#undef AIM_ACTOR
#undef AIM_MATRICES



u8 *func_15039A54(s32 arg0, s32 arg1) {
    return D_80098068 + (arg1 * 0x18);
}



/* Apply ordinary actor bounds, retaining the resolved six-float record. */
f32 *func_15039A78(f32 *first, f32 *second,
                  f32 *outputFirst, f32 *outputSecond,
                  f32 fallbackFirst, f32 fallbackSecond, s32 index) {
    f32 *bounds;
    u8 *object;
    f32 margin;
    f32 value;

    object = D_800CC5E8[(u32)index].object;
    bounds = (f32 *)func_15039A54(index, 0);
    if (object != NULL && *(s32 *)(object + 0x2C) != 0x100) {
        margin = bounds[4];
        value = *first;
        if (bounds[0] + margin < value || value < bounds[1] - margin) {
            *first = fallbackFirst;
            *second = fallbackSecond;
            if (outputFirst != NULL) {
                *outputFirst = *first;
                *outputSecond = *second;
            }
        } else {
            if (outputFirst != NULL) {
                *outputFirst = value;
                *outputSecond = *second;
            }
            value = *first;
            *first = value < bounds[1] ? bounds[1] :
                bounds[0] < value ? bounds[0] : value;
            margin = bounds[5];
            value = *second;
            if (bounds[2] + margin < value || value < bounds[3] - margin) {
                *second = fallbackSecond;
            } else {
                *second = value < bounds[3] ? bounds[3] :
                    bounds[2] < value ? bounds[2] : value;
            }
        }
    } else {
        value = *first;
        *first = value < bounds[1] ? bounds[1] :
            bounds[0] < value ? bounds[0] : value;
        value = *second;
        *second = value < bounds[3] ? bounds[3] :
            bounds[2] < value ? bounds[2] : value;
    }
    return bounds;
}


extern u8 D_800BE9B4;
extern u8 D_80097E7C[];
extern u8 D_80098050[];
extern u16 *D_80084380[];

struct struct127;

/* Refresh descriptor channels and apply category-selected actor flag gates.
 * Byte views retain descriptor-channel offsets and ordered actor reads.
 */
void func_15039CC8(struct struct127 *actor) {
    u8 *descriptor;
    u8 *channel;
    s32 category;
    s32 selection;
    s32 count;
    s32 index;
    u16 *types;

    descriptor = actor->channel_descriptor;
    if (descriptor == NULL) {
        return;
    }
    category = actor->id;
    if ((category == 0x53 && actor->unk84.uh == 0x15) ||
        D_800BE9B4 != 0) {
        channel = descriptor;
        for (index = 0; index < 3; index++) {
            channel++;
            channel[0x2F] = 40;
            channel[0x32] = 0;
            channel[0x35] = 4;
        }
    }
    selection = D_80097E7C[category];
    if (selection == 0) {
        return;
    }
    selection--;
    count = D_80098050[selection];
    types = D_80084380[selection];
    for (index = 0; index < count; index++) {
        if (actor->unk84.uh == types[index]) {
            actor->unk2FB |= 4;
            return;
        }
    }
    if (actor->interaction_state == 1) {
        if (actor->health == 0 ||
            (actor->in_water != 0 && actor->xz_velocity < 5.0f) ||
            ((u8 *)actor->unk31C)[0x197] != 0 ||
            20.0f < actor->xz_velocity) {
            actor->unk2FB |= 4;
        }
    } else if (actor->health == 0) {
        actor->unk2FB |= 4;
    }
}

/* Apply mode-selected coordinate bounds and preserve optional outputs.
 * Mode zero delegates to the ordinary actor-bounds provider.
 * Repeated loads after output stores preserve coordinate/bounds aliases.
 * The final caller word is accepted but unused by the retail body.
 */
f32 *func_15039ED0(s32 mode, f32 *first, f32 *second,
                  f32 *outputFirst, f32 *outputSecond,
                  f32 fallbackFirst, f32 fallbackSecond, s32 index, s32 unused) {
    f32 *bounds;
    f32 margin;
    f32 value;

    if (mode == 0) {
        return func_15039A78(first, second,
            outputFirst, outputSecond, fallbackFirst, fallbackSecond, index);
    } else {
        bounds = (f32 *)func_15039A54(index, mode);
        margin = bounds[4];
        value = *first;
        if (bounds[0] + margin < value || value < bounds[1] - margin) {
            *first = fallbackFirst;
            *second = fallbackSecond;
            if (outputFirst != NULL) {
                *outputFirst = *first;
                *outputSecond = *second;
            }
        } else {
            if (outputFirst != NULL) {
                *outputFirst = value;
                *outputSecond = *second;
            }
            value = *first;
            *first = value < bounds[1] ? bounds[1] :
                bounds[0] < value ? bounds[0] : value;
            margin = bounds[5];
            value = *second;
            if (bounds[2] + margin < value || value < bounds[3] - margin) {
                *second = fallbackSecond;
            } else {
                *second = value < bounds[3] ? bounds[3] :
                    bounds[2] < value ? bounds[2] : value;
            }
        }
    }
    return bounds;
}

typedef struct BoundsActor64120 {
    u8 pad00[4], id, pad05[15];
    f32 x, y, z;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x50];
    s16 cx, cy, cz, top, ax, ay, az, bx, by, bz;
    s8 nx, ny, nz;
    u8 pad1BB[25];
    f32 (*matrices)[4][4];
    u8 pad1D8[0xF2], status;
} BoundsActor64120;

extern s8 *D_800D1C90[];
s32 func_1503D774(s32, s32);
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
f32 sqrtf(f32);

void func_1503A08C(BoundsActor64120 *actor) {
    f32 x, y, z, length;
    f32 (*m)[4];
    f32 extent;
    f32 dx, dy, dz;
    f32 width;
    f32 ux, uy, uz;

    s8 *model;
    s16 h, a, b;
    s32 base;

    if (actor->id == 255) return;
    if (actor->matrices && D_800D1C90[actor->id]) {
        if (func_1503D774(actor->id, 0)) return;

        model = D_800D1C90[actor->id];
        m = actor->matrices[(u8)model[0x26]];

        /* Scale each joint axis independently so nonuniform poses retain their proportions. */
        width = (u8)model[0x3A] * actor->scale;
        if (width != 0) {
            x = m[0][0]; y = m[0][1]; z = m[0][2];
            length = x * x + y * y + z * z;
            if (length != 0) length = sqrtf(length);
            if (length != 0) length = width / length;
            dx = x * length; dy = y * length; dz = z * length;
        } else {
            dz = 0.0f; dy = 0.0f; dx = 0.0f;
        }
        extent = *(s16 *)model * actor->scale;
        if (extent != 0) {
            x = m[1][0]; y = m[1][1]; z = m[1][2];
            length = sqrtf(x * x + y * y + z * z);
            if (length != 0) length = extent / length;
            ux = x * length; uy = y * length; uz = z * length;
        } else {
            ux = uy = uz = 0.0f;
        }
        /* A zero forward offset still needs a signed normal for the actor. */
        extent = model[0x30] * actor->scale;
        x = m[2][0]; y = m[2][1]; z = m[2][2];
        if (extent != 0) {
            length = sqrtf(x * x + y * y + z * z);
            if (length != 0) length = extent / length;
            x *= length; y *= length; z *= length;
            length = 127.0f / extent;
            actor->nx = x * length; actor->ny = y * length; actor->nz = z * length;
        } else {
            length = sqrtf(x * x + y * y + z * z);
            if (length != 0) length = 127.0f / length;
            actor->nx = x * length; actor->ny = y * length; actor->nz = z * length;
            x = y = z = 0.0f;
        }
        actor->cx = m[3][0] + x;
        actor->cy = m[3][1] + y;
        actor->cz = m[3][2] + z;
        actor->top = m[3][1] + uy;
        actor->ax = actor->cx + dx + ux;
        actor->ay = actor->cy + dy + uy;
        actor->az = actor->cz + dz + uz;
        actor->bx = actor->cx - dx + ux;
        actor->by = actor->cy - dy + uy;
        actor->bz = actor->cz - dz + uz;
    } else {
        /* Without a joint transform, collapse both endpoints onto the vertical bound. */
        base = D_800D1C90[actor->id] ? *(s16 *)D_800D1C90[actor->id] : 0;
        func_1507C3E0((struct127 *)actor, (u16 *)&h, (u16 *)&a, (u16 *)&b);
        actor->cx = actor->x;
        actor->cy = actor->y + (h * 7) / 8;
        actor->cz = actor->z;
        actor->top = actor->cy + base * actor->scale;
        actor->status = 0;
        actor->ax = actor->cx; actor->bx = actor->cx;
        actor->az = actor->cz; actor->bz = actor->cz;
        actor->ay = actor->top; actor->by = actor->top;
    }
}

void func_1503A60C(void) {
    u8 *destination = *(u8 **) (D_800CC2D0 + (D_800C3E78 * 0x32C) + 0x1D4) + 0x40;

    *(f32 *) (destination + 0x30) =
        *(f32 *) (D_800CC2D0 + (D_800C3E78 * 0x32C) + 0x174);
    *(f32 *) (destination + 0x34) =
        *(f32 *) (D_800CC2D0 + (D_800C3E78 * 0x32C) + 0x18);
    *(f32 *) (destination + 0x38) =
        *(f32 *) (D_800CC2D0 + (D_800C3E78 * 0x32C) + 0x178);
}

void func_1503A678(void) {
    f32 (*matrix)[4];
    f32 savedX;
    f32 scale[3];
    f32 factor, reciprocal;
    f32 scaling[4][4];
    f32 result[4][4];
    f32 translation[3];
    u8 *actor;

    actor = D_800CC2D0 + (u32)D_800C3E78 * 0x32CU;
    if (actor[4] == 0x22) {
        factor = (f32)(u32)actor[0x20A];
        factor = factor * 0.015625f + 1.0f;
        if (D_800C3FFA == 0) {
            scale[0] = factor;
            scale[1] = 1.0f;
            scale[2] = factor;
        } else {
            reciprocal = 1.0f / factor;
            scale[0] = reciprocal;
            scale[1] = 1.0f;
            scale[2] = reciprocal;
        }
        matrix = (f32 (*)[4])(*(u8 **)(actor + 0x1D4) + D_80084404[D_800C3FFA] * 64);
        savedX = matrix[3][0];
        matrix[3][3] = 1.0f;
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        translation[0] = savedX;
        translation[1] = matrix[3][1];
        translation[2] = matrix[3][2];
        guMtxIdentF(scaling);
        func_150A7CB0(scaling, scale[0], scale[1], scale[2]);
        func_150A7A48(matrix, scaling, result);
        bcopy(result, matrix, 64);
        matrix[3][0] = translation[0];
        matrix[3][1] = translation[1];
        matrix[3][2] = translation[2];
        D_800C3FFA++;
    }
}

void func_1503A7F0(void) {
    s32 saved = D_800C3FFA;

    D_800C3FFA = 0;
    func_15036F34();
    D_800C3FFA = saved;
    func_1503A678();
}

extern s32 D_800BE9E4;
extern u8 D_800C3FDC;
extern f32 D_800C3FE0, D_800C3FE4;
extern s8 *D_800D1C90[];
s32 func_15022024(f32 *, f32 *, s32, s32);
s32 func_1503195C(u8 *, s32, u32);
f32 func_15048A40(u8);
f32 func_150489B0(u8);
s32 func_150ADA20(void);

#define LIMIT_ANGLE_1503A830(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define APPROACH_1503A830(field, angle) do { \
    target = (s32)(angle); \
    difference = target - (field); \
    if ((difference < 0 ? -difference : difference) < step) { \
        (field) = target; \
    } else { \
        (field) += step * (difference < 0 ? -1 : 1); \
    } \
} while (0)

#define A830_TYPE (*(u8 *)(raw + 0x4))
#define A830_ACTION (*(u16 *)(raw + 0x84))
#define A830_MATRICES (*(f32 (**)[4][4])(raw + 0x1D4))
#define A830_MODE (*(u8 *)(raw + 0x276))
#define A830_PHASE (*(u16 *)(raw + 0x278))
#define A830_TIMER (*(u16 *)(raw + 0x282))
#define A830_FLAGS (*(u8 *)(raw + 0x2FB))
#define A830_STATE (*(u8 **)(raw + 0x31C))
#define A830_YAW0 (*(s16 *)(raw + 0x27A))
#define A830_YAW1 (*(s16 *)(raw + 0x27C))
#define A830_PITCH0 (*(s16 *)(raw + 0x27E))
#define A830_PITCH1 (*(s16 *)(raw + 0x280))
#define A830_OFFSETS0 (*(s8 *)(raw + 0x284))
#define A830_OFFSETS1 (*(s8 *)(raw + 0x285))
#define A830_OFFSETS2 (*(s8 *)(raw + 0x286))
#define A830_OFFSETS3 (*(s8 *)(raw + 0x287))

/* Update the paired yaw and pitch channels using the actor's selected matrix. */
void func_1503A830(u8 *raw) {
    s32 type;
    s32 index;
    s32 preferred;
    s32 query = 1;
    f32 (*matrix)[4];
    f32 delta[3];
    f32 yaw[2];
    f32 pitch[2];
    f32 leftYaw;
    f32 rightYaw;
    f32 leftPitch;
    f32 rightPitch;
    u8 padBC[8]; /* Preserve the original stack layout for the angle buffers. */
    f32 x;
    f32 y;
    f32 z;
    s32 step;
    s32 target;
    s32 difference;
    s32 mirror;
    s32 clamp;
    s32 direct;
    s8 *limits;
    s32 track;
    s32 respectFlags;
    s32 ticks;
    s32 low;
    s32 high;
    f32 sine;
    f32 cosine;
    s32 i;
    f32 scale;
    u8 *link;
    u8 *state;
    struct113 *basis;
    f32 (*root)[4][4];
    s32 slot;

    if (!A830_MATRICES) {
        return;
    }
    /* The N64 address cast keeps each component load paired with its store. */
    ((f32 *)(u32)D_800C3FE8)[0] = D_800C3FD0[0];
    ((f32 *)(u32)D_800C3FE8)[1] = D_800C3FD0[1];
    ((f32 *)(u32)D_800C3FE8)[2] = D_800C3FD0[2];
    type = A830_TYPE;
    preferred = 256;
    step = 8;
    mirror = 1;
    clamp = 1;
    direct = 0;
    track = 1;
    respectFlags = 1;
    switch (type) {
        case 154: index = 13; break;
        case 146: index = 3; break;
        case 82: index = 0; break;
        case 21: index = 3; break;
        case 84: index = 29; break;
        case 69: index = 3; break;
        case 24:
        case 30:
            index = 2;
            if (type == 30) {
                preferred = 34;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 130:
        case 150:
            index = 12;
            query = 0;
            break;
        default:
            return;
    }
    if (query) {
        func_150379DC(D_800C3FE8, index, index, (raw - D_800CC2D0) / 0x32C, 90.0f, preferred, 0);
    }
    slot = (raw - D_800CC2D0) / 0x32C;
    matrix = (*(f32 (**)[4][4])(D_800CC2D0 + slot * 0x32C + 0x1D4))[index];
    matrix[3][3] = 1.0f;
    matrix[2][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[0][3] = 0.0f;
    yaw[0] = pitch[0] = 0.0f;

    if (A830_TIMER == 0) {
        A830_PHASE = 0;
        A830_OFFSETS0 = 0;
        A830_OFFSETS1 = 0;
        A830_OFFSETS2 = 0;
        A830_OFFSETS3 = 0;
    }
    if (A830_TIMER) {
        track = 0;
        if (!A830_MODE) {
            /* Remove the previous oscillation before applying the next pair. */
            A830_YAW0 -= A830_OFFSETS0;
            A830_PITCH0 -= A830_OFFSETS1;
            A830_YAW1 -= A830_OFFSETS2;
            A830_PITCH1 -= A830_OFFSETS3;
            high = (A830_PHASE >> 8) - D_800BE9E4 * 4;
            low = (A830_PHASE & 255) + D_800BE9E4 * 3;
            A830_PHASE = (u32)high * 256 | low;
            scale = A830_TIMER < 30 ? (f32)A830_TIMER / 30.0f : 1.0f;
            low &= 255;
            sine = func_15048A40(low);
            cosine = func_150489B0(low);
            A830_OFFSETS0 = (s32)((11.0f * scale) * sine);
            A830_OFFSETS1 = (s32)((11.0f * scale) * cosine);
            high &= 255;
            sine = func_15048A40(high);
            cosine = func_150489B0(high);
            A830_OFFSETS2 = (s32)((11.0f * scale) * sine);
            A830_OFFSETS3 = (s32)((11.0f * scale) * cosine);
        } else if (A830_MODE == 1) {
            if (!A830_PHASE) {
                A830_PHASE = 1;
                A830_OFFSETS3 += func_150ADA20() % 20U;
            }
            ticks = A830_TIMER < 174 ? A830_TIMER / 6 + 1 : 30;
            A830_OFFSETS0 = 0;
            A830_OFFSETS1 += ticks;
            A830_OFFSETS3 += ticks;
            A830_OFFSETS2 = A830_OFFSETS0;
            direct = 1;
            yaw[0] = A830_OFFSETS0;
            pitch[0] = A830_OFFSETS1;
            yaw[1] = A830_OFFSETS2;
            pitch[1] = A830_OFFSETS3;
        } else if (A830_MODE == 2) {
            track = 1;
            link = (u8 *)func_1503195C(raw, 43, 0);
            if (link && (state = *(u8 **)(link + 0x48)) &&
                (basis = ((struct113 **)(state + 0x3E8))[D_800BE9C0])) {
                func_15043FF0((vertex *)D_800C3FE8, basis + 2);
                respectFlags = 0;
            }
        } else if (A830_MODE == 3) {
            /* Here the phase selects an attachment matrix. */
            i = A830_PHASE;
            if (i != -1 && (root = A830_MATRICES)) {
                D_800C3FE8[0] = root[i][3][0];
                D_800C3FE8[1] = root[i][3][1];
                D_800C3FE8[2] = root[i][3][2];
            }
        } else if (A830_MODE == 4) {
            if (A830_ACTION == 0x26) {
                if (!A830_PHASE) {
                    A830_OFFSETS0 -= D_800BE9E4;
                    if (A830_OFFSETS0 < -20) {
                        A830_OFFSETS0 = -20;
                        A830_PHASE = 1;
                    }
                } else {
                    A830_OFFSETS0 += D_800BE9E4 * 3;
                    if (A830_OFFSETS0 > 20) {
                        A830_OFFSETS0 = 20;
                        A830_PHASE = 0;
                    }
                }
                A830_OFFSETS3 = 0;
                A830_OFFSETS2 = A830_OFFSETS0;
                A830_OFFSETS1 = A830_OFFSETS3;
                direct = 1;
            } else {
                A830_TIMER = 0;
                track = 1;
            }
        } else if (A830_MODE == 5) {
            yaw[0] = A830_OFFSETS0 * (45.0f / 127.0f);
            yaw[1] = A830_OFFSETS2 * (45.0f / 127.0f);
            pitch[0] = A830_OFFSETS1 * (30.0f / 127.0f);
            pitch[1] = A830_OFFSETS3 * (30.0f / 127.0f);
            clamp = 0;
            mirror = 0;
        } else if (A830_MODE == 6) {
            if (A830_STATE[0x78] == 42) {
                pitch[0] = 30.0f;
                yaw[0] = -6.0f;
                yaw[1] = 6.0f;
            } else {
                pitch[0] = yaw[1] = yaw[0] = 0.0f;
                if (!A830_PITCH0) {
                    A830_MODE = 0;
                }
            }
            mirror = 0;
            pitch[1] = pitch[0];
        }
        if (A830_TIMER != 0xFFFF) {
            if (A830_TIMER >= D_800BE9E4) {
                A830_TIMER -= D_800BE9E4;
            } else {
                A830_TIMER = 0;
            }
        }
    }
    if (track != 0) {
        if (!(A830_FLAGS & 4) || !respectFlags) {
            if (D_800C3FE8[0] != (-99999.0f) || D_800C3FE8[1] != (-99999.0f) ||
                D_800C3FE8[2] != (-99999.0f)) {
                if (D_800C3FDC) {
                    D_800C3FDC = 0;
                    yaw[0] = D_800C3FE0;
                    pitch[0] = D_800C3FE4;
                } else {
                    /* Project the relative target onto the three local axes. */
                    delta[0] = D_800C3FE8[0] - matrix[3][0];
                    delta[1] = D_800C3FE8[1] - matrix[3][1];
                    delta[2] = D_800C3FE8[2] - matrix[3][2];
                    x = (delta[0] * matrix[0][0] + delta[1] * matrix[0][1]) + delta[2] * matrix[0][2];
                    y = (delta[0] * matrix[1][0] + delta[1] * matrix[1][1]) + delta[2] * matrix[1][2];
                    z = (delta[0] * matrix[2][0] + delta[1] * matrix[2][1]) + delta[2] * matrix[2][2];
                    yaw[0] = func_150484A0(x, z);
                    pitch[0] = func_150484A0(y, sqrtf(x * x + z * z));
                    /* Preserve the game's single-precision radians-to-degrees factor. */
                    yaw[0] *= 57.2957763671875f;
                    pitch[0] *= 57.2957763671875f;
                    if (yaw[0] > 180.0f) {
                        yaw[0] -= 360.0f;
                    }
                    if (pitch[0] > 180.0f) {
                        pitch[0] -= 360.0f;
                    }
                }
            } else {
                step = 4;
            }
        } else {
            yaw[0] = pitch[0] = 0.0f;
        }
    }
    /* An active paired record supplies independent angles for both sides. */
    if (A830_TIMER == 0 && func_15022024(&yaw[0], &pitch[0], slot, 0) != 0) {
        clamp = 1;
        mirror = 0;
        direct = 0;
        step = 8;
    }
    /* Both sides use identical limits. Copy first so C never clamps an unset pair. */
    if (mirror) {
        pitch[1] = pitch[0];
        yaw[1] = yaw[0];
    }
    if (clamp) {
        yaw[0] = LIMIT_ANGLE_1503A830(yaw[0], -45.0f, 45.0f);
        pitch[0] = LIMIT_ANGLE_1503A830(pitch[0], -15.0f, 30.0f);
        yaw[1] = LIMIT_ANGLE_1503A830(yaw[1], -45.0f, 45.0f);
        pitch[1] = LIMIT_ANGLE_1503A830(pitch[1], -15.0f, 30.0f);
    }
    limits = D_800D1C90[type];
    if (limits == NULL) {
        return;
    }
    rightYaw = yaw[0] >= 0.0f ? yaw[0] * limits[0x2D] / 45.0f : yaw[0] * limits[0x2C] / -45.0f;
    leftYaw = yaw[1] >= 0.0f ? yaw[1] * limits[0x2C] / 45.0f : yaw[1] * limits[0x2D] / -45.0f;
    leftYaw = -leftYaw;
    rightPitch = pitch[0] >= 0.0f ? pitch[0] * limits[0x2E] / 30.0f : pitch[0] * limits[0x2F] / -15.0f;
    leftPitch = pitch[1] >= 0.0f ? pitch[1] * limits[0x2E] / 30.0f : pitch[1] * limits[0x2F] / -15.0f;
    APPROACH_1503A830(A830_YAW0, leftYaw);
    APPROACH_1503A830(A830_YAW1, rightYaw);
    APPROACH_1503A830(A830_PITCH0, leftPitch);
    APPROACH_1503A830(A830_PITCH1, rightPitch);
    if (direct) {
        A830_YAW0 = A830_OFFSETS0;
        A830_PITCH0 = A830_OFFSETS1;
        A830_YAW1 = A830_OFFSETS2;
        A830_PITCH1 = A830_OFFSETS3;
    }
    if (A830_TIMER && A830_MODE == 0) {
        A830_YAW0 += A830_OFFSETS0;
        A830_PITCH0 += A830_OFFSETS1;
        A830_YAW1 += A830_OFFSETS2;
        A830_PITCH1 += A830_OFFSETS3;
    }
}
#undef APPROACH_1503A830
#undef LIMIT_ANGLE_1503A830
#undef A830_TYPE
#undef A830_ACTION
#undef A830_MATRICES
#undef A830_MODE
#undef A830_PHASE
#undef A830_TIMER
#undef A830_FLAGS
#undef A830_STATE
#undef A830_YAW0
#undef A830_YAW1
#undef A830_PITCH0
#undef A830_PITCH1
#undef A830_OFFSETS0
#undef A830_OFFSETS1
#undef A830_OFFSETS2
#undef A830_OFFSETS3

/* Initialize both sentinels and use the fallback only if the primary query declines. */
void func_1503B708(f32 *output, s32 arg1, s32 arg2, s32 playerIndex, f32 arg4, s32 arg5, f32 *distance, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    f32 sentinel = D_800986EC;

    output[0] = sentinel;
    output[1] = sentinel;
    output[2] = sentinel;
    D_800C3FD0[0] = sentinel;
    D_800C3FD0[1] = sentinel;
    D_800C3FD0[2] = sentinel;
    if (((SentinelPrimaryQuery) func_15037880)(playerIndex, output) == 0) {
        ((SentinelFallbackQuery) func_150380C0)(output, arg1, arg2, playerIndex, arg4, arg5, distance, arg7, arg8, arg9, arg10);
    }
}
