#include <ultra64.h>

/* Actor script handlers from asm/C4DC0.s. */

typedef struct {
    u8 reserved0[2];
    u8 state;
    u8 reserved3[0x2D];
} SpawnLookupRecord;
extern SpawnLookupRecord *D_800D20FC;
s32 func_15083E0C(u8);
u8 *func_15083E90(u8);
s32 func_15082A44(SpawnLookupRecord *, s32, s32, s32, s32);

/* Ensure the selected object's record is active and return its tagged index. */
s32 func_15097910(s32 selector, u8 identity) {
    s32 index;
    u8 *actor;

    identity = selector;
    index = func_15083E0C(identity);
    if (index != -1) {
        actor = func_15083E90(identity);
        if (actor == NULL) {
            D_800D20FC[index].state = 0;
            if (func_15082A44(&D_800D20FC[index], index, 0, 0, 0) == 0) {
                return -1;
            }
            index = func_15083E0C(identity);
        } else {
            index = actor[0x13F];
        }
    }
    if (index != 0) {
        index |= 0x2000;
    }
    return index;
}

#include "structs.h"
extern u8 D_800D2100;
extern s32 D_800D3840;
struct127 *func_1505EEF4(s32);
void func_15060F28(struct127 *, s32);
s32 func_15053430(struct127 *);

/* Activate a resolved actor record and dispatch its mode-dependent action. */
s32 func_150979CC(s32 index, s32 *context) {
    struct127 *actor = func_1505EEF4(index);

    if (actor == NULL) {
        return 0;
    }
    if (index < D_800D2100) {
        D_800D20FC[index].state = 1;
    }
    if (D_800D3840 == 2) {
        if (context[1] == 0) {
            func_15060F28(actor, 0);
        } else {
            func_15053430(actor);
        }
    } else {
        func_15060F28(actor, 0);
    }
    return 999999;
}

s32 func_15097A8C() {
    return 0;
}

typedef struct {
    s16 x, y, z, flags;
} ScriptQueryPoint;

extern ScriptQueryPoint **D_800D2104;
extern u8 *D_800D2108;
extern u8 (*D_800D2350)[16];
typedef struct {
    u8 data[0x32C];
} ScriptQueryActor;
extern ScriptQueryActor D_800CC2D0[];
extern u8 D_800E0BB8[], D_80087298, D_8008729C;
extern u8 D_800D18A9, D_800D18A8;
extern s8 D_8008FD8C, D_800E0AC0[];
extern u16 D_800BE710[];
extern u8 *D_800D3098;
extern f32 D_8009E43C;
s32 func_150859AC(s16, s16);
s32 func_15084000(s32);
u8 func_15085420(void *);
s32 func_150A2AEC(s32, s32, s32 *);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15085DA8(f32);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
s32 func_15086D48(s32);
f32 func_15086D94(f32, f32, f32, f32, f32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *, f32 *, f32 *, f32 *, f32 *, s32, s32, f32);
s32 func_151E564C(void);
s32 func_151E565C(void);
s32 func_1503195C(u8 *, s32, u32);
u16 func_1505A630(f32, f32, s32);
f32 func_15144BC8(f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
u8 *func_150A3194(s32, s32, s32, s32, s32);
f32 sqrtf(f32);

#define QUERY_FIELD(type, offset) (*(type *)(actor + (offset)))
#define QUERY_FLOAT(off) QUERY_FIELD(f32, off)
#define QUERY_U16(off) QUERY_FIELD(u16, off)
#define QUERY_WORD(off) QUERY_FIELD(s32, off)
#define QUERY_ATTACHMENT QUERY_FIELD(u8 *, 0x31C)
#define QUERY_TARGET ((u8 *)func_1505EEF4(args[2] & 0xFFFF0FFF))
#define POS_X QUERY_FLOAT(0x14)
#define POS_Y QUERY_FLOAT(0x18)
#define POS_Z QUERY_FLOAT(0x1C)
#define TARGET_X (*(f32 *)(target + 0x14))
#define TARGET_Y (*(f32 *)(target + 0x18))
#define TARGET_Z (*(f32 *)(target + 0x1C))
#define QUERY_SLOT ((ScriptQueryActor *)actor - D_800CC2D0)
#define PACK_XZ(x, z) (xOrNode = (x), zCoord = (z), ((u32)xOrNode << 16) | (zCoord & 0xFFFF))

/* Dispatch an actor query. Script operands start at args[2]. The two existence
 * checks also accept absent actors, and 0xB7 bypasses actor resolution.
 * Keep the case order for both retail jump tables. Reserved locals preserve
 * the original IDO frame and scratch offsets. */
s32 func_15099C14(s32 index, s32 command, s32 *args) {
    u8 *actor, *target;
    s32 xOrNode, zCoord;

    if (command == 0xB7)
        return func_15083E0C(index);
    actor = (u8 *)func_1505EEF4(index);
    if (command == 0xB0) {
        if (!actor)
            return 1;
        return 0;
    }
    if (command == 0xB1) {
        if (!actor)
            return 1;
        if (QUERY_WORD(0) == 8 || QUERY_WORD(0) == 39)
            return 1;
        return 0;
    }
    if (!actor)
        return 0;
    switch (command) {
    case 0xA5:
        return func_150859AC(index, args[2]);
    case 0x91:
        return actor[0x232];
    case 0x92:
        return QUERY_U16(0x21C);
    case 0x93:
        return actor[0x1CA];
    case 0xA8:
        if (actor[0x104])
            return 1;
        break;
    case 0x94:
        if (actor[0x13D])
            return 1;
        break;
    case 0x95:
        if (actor[0x13C] && func_15084000(args[2] & 0xFFFF0FFF) + 100 == actor[0x13C])
            return 1;
        break;
    case 0x96:
        if (actor[0xAD] == 1)
            return 1;
        break;
    case 0x97:
        return PACK_XZ(POS_X, POS_Z);
    case 0x98:
        return (s16)POS_Y;
    case 0x99: {
        f32 dx, dz;
        target = QUERY_TARGET;
        dx = POS_X - TARGET_X;
        dz = POS_Z - TARGET_Z;
        if (dx * dx + dz * dz < args[3] * args[3])
            return 1;
        return 0;
    }
    case 0x9A: {
        f32 dx, dz;
        target = QUERY_TARGET;
        if (!target)
            return 32000;
        dx = POS_X - TARGET_X;
        dz = POS_Z - TARGET_Z;
        return sqrtf(dx * dx + dz * dz);
    }
    case 0x9B: {
        f32 dz = POS_Z - args[3], dx = POS_X - args[2];
        return sqrtf(dz * dz + dx * dx);
    }
    case 0x9C: {
        u8 *target = QUERY_TARGET;
        return (s32)(func_1505A630(TARGET_X - POS_X, POS_Z - TARGET_Z, 0) + 0x4000) * 0.0054931640625f *
               65536.0f;
    }
    case 0x9D:
        return ((func_1505A630(args[2] - POS_X, POS_Z - args[3], 0) - 0x4000) & 0xFFFFU) * 0.0054931640625f *
               65536.0f;
    case 0x9E: {
        s32 dx = (s32)POS_X - args[2], dz = (s32)POS_Z - args[3];
        if (dx * dx + dz * dz < args[4] * args[4])
            return 1;
        return 0;
    }
    case 0x9F:
        return QUERY_FLOAT(0x48);
    case 0xA0:
        return actor[0x223];
    case 0xA1:
        return actor[0x234];
    case 0xB3:
        return QUERY_FLOAT(0x40) * 65536.0f;
    case 0xA4:
        return QUERY_U16(0x7A);
    case 0xA2: {
        s32 active = 0;
        if (QUERY_ATTACHMENT[0x57])
            active = 1;
        return active;
    }
    case 0xA3:
        return QUERY_WORD(0x25C) & 0x40;
    case 0xA6:
        return QUERY_FLOAT(0x1CC) - POS_Y > 150.0f;
    case 0xA7:
        return func_15085420(actor) | 0xD000;
    case 0xA9:
        return QUERY_ATTACHMENT[0x77];
    case 0xAA:
        return QUERY_ATTACHMENT[0x78];
    case 0xAB:
        return QUERY_ATTACHMENT[0x79];
    case 0xAC: {
        s32 result = func_150A2AEC(QUERY_SLOT, D_800D3840 - 2, args + 2);
        if (result != -1)
            return result | 0x4000;
        return 0;
    }
    case 0xAD:
        return actor[0x251];
    case 0xAE:
        return QUERY_FLOAT(0x3C);
    case 0xAF:
        if (QUERY_ATTACHMENT[0x16])
            return 2;
        if (*(s16 *)(QUERY_ATTACHMENT + 8))
            return 1;
        return 0;
    case 0xB2:
        return ((s32 *)(actor + 0x2E4))[args[2]];
    case 0xB4:
        return actor[0x10A];
    case 0xB5: {
        s32 link = actor[0x10A];
        if (link & 0x80)
            return *(s32 *)D_800CC2D0[link & ~0x80].data;
        return 0xFFFF;
    }
        /* Consume the high bit but report the complete pre-read value. */
    case 0xB6: {
        s32 previous = D_800E0BB8[QUERY_SLOT];
        D_800E0BB8[QUERY_SLOT] &= 0x7F;
        return previous;
    }
    case 0xB8:
        return QUERY_FIELD(s8, 0x2CA);
    case 0xB9: {
        ScriptQueryPoint *point = args[2] + D_800D2104[actor[0x13F]];
        return PACK_XZ(point->x, point->z);
    }
    case 0xBA:
        return D_800D2104[actor[0x13F]][args[2]].y;
    case 0xBB:
        if (actor[0x65])
            return D_800CC2D0[(actor[0x65] - 1)].data[0x13F];
        return -1;
    case 0xBC:
        return actor[0x13C];
    case 0xBE:
        return QUERY_FLOAT(0x20);
    case 0xBD: {
        u8 *target = QUERY_TARGET;
        f32 dx = POS_X - TARGET_X, dz = POS_Z - TARGET_Z;
        return sqrtf(dx * dx + dz * dz);
    }
    case 0xBF:
        return (s32)QUERY_FLOAT(0x28) * 65536.0f;
    case 0xC0:
        return QUERY_ATTACHMENT[0x1B];
    case 0xC1:
        return QUERY_ATTACHMENT[0x4E];
    case 0xC2:
        return actor[0x3B];
    case 0xC3:
        return QUERY_WORD(0xF4);
    case 0xC4:
        return QUERY_WORD(0x25C);
    case 0xC5:
        return actor[0x89];
    case 0xC7:
        if (actor[0x211] == 255)
            return 1;
        return QUERY_WORD(0x25C) & 0x800;
    case 0xDB:
        if (args[2] == 1) {
            if (actor[0x20F] == 255)
                return 255;
            return D_800D2350[actor[0x20F]][7];
        }
        if (actor[0x211] == 255)
            return 255;
        return D_800D2350[actor[0x211]][7];
        /* Only compare the second endpoint after resolving the first. */
    case 0xC8: {
        f32 x, y, z;
        s32 valid, distance, second;
        if (actor[0x20F] == 255 || actor[0x211] == 255)
            return 0;
        valid = func_15086CBC(actor[0x20F], &x, &y, &z);
        distance = -1;
        if (valid) {
            x -= POS_X;
            y -= POS_Y;
            z -= POS_Z;
            distance = QUERY_FIELD(s16, 0x216) + (s32)sqrtf(x * x + y * y + z * z);
            if (actor[0x211] != actor[0x20F] && func_15086CBC(actor[0x211], &x, &y, &z)) {
                x -= POS_X;
                y -= POS_Y;
                z -= POS_Z;
                second = sqrtf(x * x + y * y + z * z);
                if (distance < second)
                    return second;
            }
        }
        return distance;
    }
    case 0xC9:
        return func_15085DA8(POS_Y);
    case 0xCA: {
        u8 node = 255;

        if (actor[0x20F] != 255)
            return D_800D2350[actor[0x20F]][7];
        D_8008729C = actor[0x213];
        xOrNode = func_15086098(POS_X, POS_Y, POS_Z, 0, 0, &node, &node);
        actor[0x213] = xOrNode;
        if (xOrNode != 255)
            return D_800D2350[xOrNode][7];
        return 255;
    }
    case 0xCB: {
        f32 dx, dy, dz, hitX, hitY, hitZ, limit, distance;
        u8 *target = QUERY_TARGET;
        if (!target)
            return 0;
        dx = TARGET_X - POS_X;
        dy = TARGET_Y - POS_Y;
        dz = TARGET_Z - POS_Z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!func_150AC9C0(POS_X, POS_Y + 100.0f, POS_Z, dx, dy, dz, 0, NULL, &hitX, &hitY, &hitZ, &limit, 0,
                           0, 0.0f))
            return distance;
        if (distance < limit) {
            if (func_15086D94(POS_X, POS_Y, POS_Z, dx, dz) > 0.0f)
                return 0;
            return distance;
        }
        return 0;
    }
    case 0xCC: {
        u8 *p = func_150A3194(3, 11, POS_X, POS_Y, POS_Z);
        if (!p)
            return -1;
        return (p - D_800D3098) / 0x34;
    }
        /* Compact valid goals, then reuse the input count for the result. */
    case 0xCF: {
        s32 reservedPath, i, countOrResult;
        s8 count = 0, avoidCount = 0;
        u8 goals[16];
        countOrResult = args[2];
        for (i = 0; i < countOrResult; i++) {
            goals[count] = func_15086D48(args[i + 3]);
            if (goals[count] != 255)
                count++;
        }
        countOrResult = -1;
        if (count) {
            u8 start = func_15086098(POS_X, POS_Y, POS_Z, count, avoidCount, goals, (u8 *)&avoidCount);
            D_80087298 = 255;
            if (start != 255)
                func_15086364(start, count, avoidCount, goals, (u8 *)&avoidCount);
            if (D_80087298 != 255)
                countOrResult = D_800D2350[D_80087298][7];
        }
        return countOrResult;
    }
    case 0xD0: {
        f32 x, y, z;
        s32 valid = func_15086CBC(func_15086D48(args[2]), &x, &y, &z);
        s32 result;
        if (valid) {
            x -= POS_X;
            z -= POS_Z;
            result = sqrtf(x * x + z * z);
        } else
            result = 30000;
        return result;
    }
    case 0xCD: {
        u8 *target = QUERY_TARGET;
        f32 angle = (s32)(func_1505A630(TARGET_X - POS_X, POS_Z - TARGET_Z, 0) + 0x4000) * 0.0054931640625f;
        f32 current = QUERY_FLOAT(0x40), diff;
        angle = func_15144BC8(angle);
        current = func_15144BC8(current);
        diff = func_15144BC8(current - angle);
        if (diff > 180.0f)
            diff = -360.0f + diff;
        if (args[3] == 1 && diff < 0.0f)
            diff = -diff;
        return diff;
    }
    case 0xCE: {
        u8 *target = QUERY_TARGET;
        f32 dx = TARGET_X - POS_X, dz = TARGET_Z - POS_Z;
        s32 reservedElevation;
        f32 diff =
            func_15144BC8((u32)func_1505A630(sqrtf(dx * dx + dz * dz), TARGET_Y - POS_Y, 0) * 0.0054931640625f);
        if (diff > 180.0f)
            diff = -360.0f + diff;
        if (args[3] == 1 && diff < 0.0f)
            diff = -diff;
        return diff;
    }
        /* Consume each event bit independently. */
    case 0xD1: {
        s32 previous;
        previous = QUERY_U16(0x22C);
        QUERY_U16(0x22C) &= ~0x100;
        return previous & 0x100;
    }
    case 0xD2: {
        s32 previous;
        previous = QUERY_U16(0x22C);
        QUERY_U16(0x22C) &= ~0x200;
        return previous & 0x200;
    }
    case 0xD4: {
        u8 *obj = QUERY_ATTACHMENT;
        s32 result = 0;
        if (obj)
            result = obj[0x78];
        return result;
    }
    case 0xD3: {
        u8 *obj = QUERY_ATTACHMENT;
        s32 result = 0;
        if (obj) {
            switch (obj[0x75] & 0x7F) {
            case 3:
            case 9:
            case 0x15:
                return 2;
            case 0x21:
            case 0x22:
                return 3;
            case 0x14:
            case 0x16:
            case 0x18:
            case 0x23:
            case 0x24:
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3F:
            case 0x41:
                result = 1;
            }
        }
        return result;
    }
    case 0xD5:
        return func_151E564C();
    case 0xD6:
        return func_151E565C();
    case 0xD7:
        if (QUERY_FLOAT(0x1CC) - POS_Y > 600.0f && D_8009E43C == QUERY_FLOAT(0x118))
            return 1;
        return 0;
    case 0xD8:
        return actor[0xAD];
    case 0xD9:
        if (actor[0xA9] == 2)
            return 1;
        return 0;
    case 0xDA:
        return QUERY_FLOAT(0x180);
    case 0xDC:
        if ((s8)QUERY_ATTACHMENT[0x195])
            return (s8)QUERY_ATTACHMENT[0x196] | 0x80;
        return 0;
    case 0xDD:
        if (QUERY_ATTACHMENT)
            return (s8)QUERY_ATTACHMENT[0x23];
        return 0;
    case 0xDE:
        return QUERY_SLOT;
    case 0xC6:
        if (QUERY_SLOT >= 0 && QUERY_SLOT < D_8008FD8C)
            return func_150859AC(QUERY_SLOT, 6);
        break;
    case 0xDF:
        if (QUERY_ATTACHMENT)
            return (s8)QUERY_ATTACHMENT[0x1AE];
        return 0;
    case 0xE0:
        return QUERY_FLOAT(0x150) * 65536.0f;
    case 0xE1:
        return actor[0x125];
    case 0xE2:
        return QUERY_ATTACHMENT[0x7D];
    case 0xE3:
        return D_800D18A9;
    case 0xE4:
        return D_800D18A8;
    case 0xE5:
        return actor[0x275];
        /* Clear the pending link even if the actor ID does not match. */
    case 0xE6:
        if (actor[0x275]) {
            ScriptQueryActor *linked = &D_800CC2D0[actor[0x275] - 1];
            actor[0x275] = 0;
            if (linked->data[4] == args[2])
                return 1;
            return 0;
        }
        return 0;
        /* Find the nearest point strictly inside the requested distance range. */
    case 0xE7: {
        ScriptQueryPoint *point = D_800D2104[actor[0x13F]];
        s32 count = D_800D2108[actor[0x13F]], best = -1;
        if (point && count) {
            u8 *target = QUERY_TARGET;
            s32 x = TARGET_X, z = TARGET_Z, max = 100000000, min = -1, i, radius;
            if (D_800D3840 >= 4) {
                radius = args[3];
                min = radius * radius;
                if (D_800D3840 >= 5) {
                    radius = args[4];
                    max = radius * radius;
                }
            }
            for (i = 0; i < count; i++, point++) {
                s32 dx = point->x - x, dz = point->z - z;
                dx = dz * dz + dx * dx;
                if (dx < max && min < dx) {
                    best = i;
                    max = dx;
                }
            }
        }
        return best;
    }
    case 0xE8:
        return QUERY_U16(0x84);
    case 0xE9:
        return QUERY_ATTACHMENT[0x51];
    case 0xEA: {
        u8 *p = (u8 *)func_1503195C(actor, args[2], args[3]);
        if (p)
            return *(s32 *)(p + 0x38);
        return 0;
    }
        /* Clamp the actor position to the horizontal radius around the supplied center. */
    case 0xEB: {
        s32 reservedClamp[2];
        f32 radius, vec[3], dist, factor;
        xOrNode = args[2];
        zCoord = args[3];
        radius = args[4];
        vec[0] = POS_X - xOrNode;
        vec[1] = 0;
        vec[2] = POS_Z - zCoord;
        dist = vec[0] * vec[0] + vec[2] * vec[2];
        if (dist <= radius * radius) {
            xOrNode = POS_X;
            zCoord = POS_Z;
        } else {
            factor = radius / sqrtf(dist);
            vec[0] *= factor;
            vec[2] *= factor;
            xOrNode = vec[0] + xOrNode;
            zCoord = vec[2] + zCoord;
        }
        return ((u32)xOrNode << 16) | (zCoord & 65535);
    }
    case 0xEC:
        return QUERY_ATTACHMENT[0x95];
    case 0xED:
        return D_800BE710[index];
    case 0xEE: {
        f32 x, y, z;
        func_1505A184(QUERY_U16(0x7A) + 0x8000, args[2], 0.0f, &x, &z, &y);
        return PACK_XZ((s16)POS_X + x, (s16)POS_Z + z);
    }
    case 0xEF:
        return QUERY_WORD(0);
    case 0xF0:
        return D_800E0AC0[actor[0x128]];
    case 0xF1:
        return (actor[0x74] & 15) == 15;
    case 0xF2:
        if (actor[0x13C])
            return D_800CC2D0[actor[0x13C]].data[0x13F] | 0x2000;
        return 0;
    case 0xF3:
        if (actor[0xA9] == 2)
            return 1;
        return 0;
    default:
        return 0;
    }
    return 0;
}
#undef QUERY_FIELD
#undef QUERY_FLOAT
#undef QUERY_U16
#undef QUERY_WORD
#undef QUERY_ATTACHMENT
#undef QUERY_TARGET
#undef POS_X
#undef POS_Y
#undef POS_Z
#undef TARGET_X
#undef TARGET_Y
#undef TARGET_Z
#undef QUERY_SLOT
#undef PACK_XZ
