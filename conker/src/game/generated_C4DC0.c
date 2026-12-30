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

void func_1503DE70(struct127 *, s32, s32);
void func_15042D78(u8);
void func_150432CC(s32, s32);
void func_150432FC(s16, s16);
s32 func_15048AD0(s32, s32);
void func_1504BAF0(struct127 *);
void func_15052F9C(struct127 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505959C(struct127 *, s32);
s32 func_1505D024(struct127 *, s32, u16, s32);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);
void func_1505E650(struct127 *, u16, f32, f32, f32, f32, s32);
void func_1506160C(struct127 *, u8, u8, u8, u8);
void func_15062BDC(struct127 *, f32, f32);
void func_15063254(struct127 *, u32, u32, f32);
void func_15063404(struct127 *);
void func_150634E4(struct127 *);
void func_15063570(struct127 *);
struct127 *func_15072208(struct127 *, s32);
s32 func_1507BB28(s32, s32);
void func_1507CD64(struct127 *, s32);
void func_1507D1D8(struct127 *);
void func_1507D4F8(s32);
void func_1507EB2C(s32);
void func_1507EB4C(u8 *, s32);
void func_15080620(s32, s32, s32, s32);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_150836CC(u8 *, s32);
void func_15085410(struct127 *, s32);
void func_15085710(s16, s16, s32);
s32 func_150ADA20(void);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1514DE94(u8 *);
void func_15172D28(u8 *, s32);
void func_1517EE40(s32, s32, s32, s32, s8, s32);
void *func_1518BA90(u8 *, u8, s32);
void func_1518BBF4(u8 *);
void func_15193660(u8 *, s32, s32);
void func_151937F4(u8 *, s32, s32);
void func_151D6BFC(u8 *, u8, s32);
extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u16 D_8008FDBC;
extern s32 D_800BE3E4;
extern u8 D_800BE616;
extern u16 **D_800BE728;
extern s8 D_800C3E78;
extern struct { s16 x, y, z; } D_800C3FF4;
extern struct127 *D_800D154C;
extern f32 D_800D1898[];
extern u8 D_800D18C0;
extern u8 D_800D2456;
extern u8 D_800D2457;
extern struct {
    u8 pad[0x2F8];
    f32 x, y, z;
    u8 gap[0x9C];
    f32 yaw;
} *D_800DBFF0;
extern s32 D_800E9D00;


/* The actor pool has a 0x32C-byte stride. Keep the signed division and
 * byte pointers used by the script handlers. */
#define COMMAND_SLOT(p) (((u8 *)(p) - (u8 *)D_800CC2D0) / 0x32C)

/* Actor command provider for script type 2. The selector and command occupy
 * the first two words of the shared argument buffer. */
s32 func_15097A8C(s32 selector, s32 command, s32 *args) {
    f32 savedX;
    f32 savedZ;
    f32 limit;
    f32 worldX;
    s32 spill; /* Reserve space for the original IDO spill offsets. */
    f32 radians;
    f32 worldZ;
    f32 offsetRadius;
    f32 worldY;
    s32 upperAngle;
    s32 screenCell;
    s32 slotA;
    struct127 *volatile savedLink;
    s32 sampleX;
    s32 sampleZ;
    f32 height;
    s32 slotB;
    f32 pointX;
    f32 pointY;
    f32 pointZ;
    s32 slotC;
    s32 slotD;
    s32 playerSlot;
    s32 angleXor;
    s32 actorIndex;
    s32 mask;
    s32 fieldValue;
    s32 angleMin;
    s32 firstValue;
    s32 value;
    s32 angleMax;
    u32 yaw;
    s32 i;
    s32 secondValue;
    struct127 *actor;
    struct127 *linkedActor;
    s32 angle;
    s32 radius;
    struct127 *effectTarget;
    struct127 *child;
    u16 *playerFlags;
    u16 *sharedFlags;
    u16 savedFlags;
    u32 turn;
    u8 *linkedObject;
    u8 *owner;
    s32 positionIndex;
    s32 pointIndex;
    void *record;
    s32 enabled;

    actor = func_1505EEF4(selector);
    if (actor == NULL) {
        return 0;
    }
    switch (command) {
    case 0x1:
        if (args[2] != 0) {
            actor->unk25C |= args[3];
        } else {
            actor->unk25C &= ~args[3];
        }
        return 1;
    case 0x7:
        D_800D154C = actor;
        func_1504BAF0(D_800D154C);
        break;
    case 0x2:
        actor->unk25C |= 8;
        return 1;
    case 0x3:
        actor->unk25C &= ~8;
        return 1;
    case 0x4:
        actor->unk25C |= 0x10;
        return 1;
    case 0xA:
        actor->unk25C &= ~4;
        break;
    case 0x6:
        actor->unk25C |= 4;
        actor->unk25C &= ~1;
        return 1;
    case 0x5:
        actor->unk25C |= 1;
        return 1;
    case 0x8:
        if (args[2] != 0x7FFFFFFF) {
            actor->x_position = (f32) args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            actor->y_position = (f32) args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            actor->z_position = (f32) args[4];
        }
        break;
    case 0x9:
        positionIndex = func_15086D48(args[2]);
        if (positionIndex != -1) {
            func_15086CBC(positionIndex, &actor->x_position, &actor->y_position, &actor->z_position);
        }
        return 1;
    case 0xC:
    case 0xD:
        actor->xz_velocity = (f32) args[2] * 0.000015258789f;
        break;
    case 0xE:
        actor->y_velocity = (f32) args[2] * 0.000015258789f;
        break;
    case 0xF:
        actor->gravity = (f32) args[2] * 0.000015258789f;
        break;
    case 0x10:
        /* Convert 16.16 degrees to binary angles relative to a quarter turn. */
        yaw = (u32)((f32) args[2] * 0.000015258789f * 182.04445f);
        actor->unk7A = yaw - 0x4000;
        actor->unk76 = actor->unk7A;
        break;
    case 0x11:
        turn = (u32) ((f32) args[2] * 0.00390625f);
        actor->unk7A = (u16) turn;
        actor->unk76 = actor->unk7A;
        break;
    case 0x12:
        actor->unk78 = (u16) (u32) ((f32) args[2] * 0.00390625f);
        break;
    case 0x13:
        actor->immune = (u8) args[2];
        break;
    case 0x14:
        actor->unk232 = (u8) args[2];
        D_800D154C = actor;
        D_800C3E78 = (s8) (COMMAND_SLOT(D_800D154C));
        actor->unk218 = (struct216 *)func_1507BB28(0, actor->unk232);
        actor->unk21C = 0;
        break;
    case 0x61:
        mask = args[2];
        if (actor->unk31C != NULL) {
            if (mask == -1) {
                mask = 0x8000;
            }
            actor->unk31C->unk8C = (u16) mask;
            actor->unk31C->unk8F = 0;
            slotA = args[2];
            if ((slotA == -1) || (slotA == 4) || (slotA == 0x2000)) {
                actor->unk31C->unk8A = (s16) mask;
                actor->unk31C->unk8E = 2;
                return 1;
            }
        }
        break;
    case 0x66:
        func_150432CC((s32)actor, args[2]);
        break;
    case 0x67:
        screenCell = args[2];
        func_15042D78(0);
        if ((D_80082FA0 == 2) || (D_80082FA0 == 3)) {
            func_150432FC((s16) (((screenCell & 1) * 0x96) + 0xA), (s16) ((screenCell >> 1) * 0x73));
        }
        break;
    case 0x62:
        slotA = COMMAND_SLOT(actor);
        if ((slotA >= 0) && (slotA < D_8008FD8C)) {
            func_15085710((s16) (COMMAND_SLOT(actor)), 0xA, args[2]);
        }
        D_800BE3E4 = func_150859AC((s16) (COMMAND_SLOT(actor)), 6);
        return 1;
    case 0x63:
        slotB = COMMAND_SLOT(actor);
        if ((slotB >= 0) && (slotB < D_8008FD8C)) {
            func_15085710((s16) (COMMAND_SLOT(actor)), 9, args[2]);
        }
        D_800BE3E4 = func_150859AC((s16) (COMMAND_SLOT(actor)), 6);
        return 1;
    case 0x64:
        fieldValue = args[2];
        if ((D_800BE616 == 0) && (D_800E9D00 & 0x200)) {
            fieldValue = 0x33;
        }
        slotC = COMMAND_SLOT(actor);
        if ((slotC >= 0) && (slotC < D_8008FD8C)) {
            func_15085710((s16) (COMMAND_SLOT(actor)), 2, fieldValue);
        }
        break;
    case 0x65:
        slotD = COMMAND_SLOT(actor);
        if ((slotD >= 0) && (slotD < D_8008FD8C)) {
            func_15085710((s16) (COMMAND_SLOT(actor)), 3, args[2]);
        }
        break;
    case 0x5F:
        limit = (f32) args[2];
        if (limit < actor->unk44) {
            actor->unk44 = limit;
        }
        break;
    case 0x60:
        if (args[2] < 0) {
            actor->unk211 = 0xFF;
        } else {
            actor->unk211 = func_15086D48(args[2]);
        }
        actor->unk20F = 0xFF;
        actor->unk25C &= ~0x800;
        actor->unk232 = (u8) args[3];
        D_800D154C = actor;
        D_800C3E78 = (s8) (COMMAND_SLOT(D_800D154C));
        actor->unk218 = (struct216 *)func_1507BB28(0, actor->unk232);
        actor->unk21C = 0;
        break;
    case 0x5B:
        if (args[2] < 0) {
            actor->unk211 = 0xFF;
        } else {
            actor->unk211 = func_15086D48(args[2]);
        }
        break;
    case 0x5C:
        if (args[2] < 0) {
            actor->unk20F = 0xFF;
        } else {
            actor->unk20F = func_15086D48(args[2]);
        }
        break;
    case 0x5D:
        if (args[2] < 0) {
            actor->unk212[0] = 0xFF;
        } else {
            actor->unk212[0] = func_15086D48(args[2]);
        }
        break;
    case 0xB:
        actor->unk13D = (u8) args[2];
        break;
    case 0x15:
        actor->unkB8 = (f32) args[2] * 0.000015258789f;
        break;
    case 0x16:
        actor->unk48 = (f32) args[2] * 0.000015258789f;
        break;
    case 0x17:
        if (args[2] != 0) {
            func_1518BA90((u8 *)actor, 0xFF, 0);
        } else {
            func_1518BBF4((u8 *)actor);
        }
        break;
    case 0x72:
        if (actor->unk31C != NULL) {
            actor->unk31C->pad129[0] = (u8) args[2];
        } else {
            actor->unk222 = (u8) args[2];
        }
        break;
    case 0x18:
        actor->unk247 = (u8) args[2];
        break;
    case 0x19:
        if (args[2] < 0) {
            actor->unk222 = (u8) args[2];
        } else if (func_15084000(args[2] & 0xFFFF0FFF) != -1) {
            actor->unk222 = func_15084000(args[2] & 0xFFFF0FFF);
        }
        break;
    case 0x1A:
        (*(s8 *)((u8 *)actor+0x20A)) = (s8) args[2];
        break;
    case 0x1B:
        if (args[2] == 1) {
            actor->unk9C |= args[3];
        } else {
            actor->unk9C &= ~args[3];
        }
        break;
    case 0x1C:
        actor->unk154 = (f32) args[2] * 0.000015258789f;
        actor->unk158 = (f32) args[3] * 0.000015258789f;
        actor->unk15C = (f32) args[4] * 0.000015258789f;
        break;
    case 0x1E:
        if (args[2] != 0) {
            actor->unk2FA |= 0x80;
        } else {
            actor->unk2FA &= 0xFF7F;
        }
        break;
    case 0x1F:
        func_15085410(actor, args[2] & 0xFFF);
        break;
    case 0x5A:
        func_15172D28((u8 *)actor, -1);
        break;
    case 0x20:
        actor->health = (u8) args[2];
        if (D_800D3840 == 4) {
            D_800D2456 = actor->health;
            D_800D2457 = D_800D2456;
        }
        break;
    case 0x1D:
        if (args[2] != 0) {
            actor->disable_run = 0xFF;
            actor->disable_jump = 0xFF;
            actor->unk83 = 0xFF;
        } else {
            actor->disable_run = 0;
            actor->disable_jump = 0;
            actor->unk83 = 0;
        }
        break;
    case 0x53:
        actor->disable_run = (u8) args[2];
        break;
    case 0x21:
        func_15085710((s16) selector, args[2], args[3]);
        break;
    case 0x22:
        /* The float and integer lists have distinct leave-unchanged values. */
        for (i = 0; i < D_800D3840 - 2; i++) {
            if (args[i + 2] != 0x78000000)
                ((f32 *)((u8 *)actor + 0x2D8))[i] = args[i + 2] * 0.000015258789f;
        }
        break;
    case 0x23:
        for (i = 0; i < D_800D3840 - 2; i++) {
            if (args[i + 2] != 0x7fffffff)
                ((s32 *)((u8 *)actor + 0x2E4))[i] = args[i + 2];
        }
        break;
    case 0x25:
        actor->unk31C->unk8 = (u16) args[2];
        actor->unk31C->unkE = 0xA6;
        break;
    case 0x24:
        if (args[2] == 0) {
            func_1507EB2C((s32)actor);
            actor->unk31C->unk8 = 0;
            actor->unk31C->unk16 = 0;
        } else {
            actor->unk31C->unk8 = 1;
            if (args[2] == 1U) {
                func_1507EB4C((u8 *)actor, 0x15);
            } else if (args[2] == 2U) {
                func_1507EB4C((u8 *)actor, 0x2A);
                actor->unk31C->unk16 = 0xFF;
            }
        }
        break;
    case 0x26:
        func_15080620(selector, 0, args[2], 0);
        break;
    case 0x27:
        func_15080620(selector, 1, args[2], 0);
        if ((D_800D3840 == 3) && (args[2] == 0)) {
            actor->unk31C->unk78 = 0;
        }
        break;
    case 0x70:
        if (args[3] == 0) {
            actor->unk31C->unk128 &= ~args[2];
        } else {
            actor->unk31C->unk128 |= args[2];
        }
        break;
    case 0x28:
        actor->unk31C->pad76[0] = (u8) args[2];
        break;
    case 0x29:
        actor->unk251 = (u8) args[2];
        break;
    case 0x2A:
        func_1505D024(actor, args[2], args[3], -1);
        break;
    case 0x2B:
        func_1505D024(actor, args[2], args[3], args[4]);
        break;
    case 0x2C:
        func_1505D1C4((f32) args[3], (f32) args[4], (f32) args[5], args[2], args[6], args[7], 0, 0);
        break;
    case 0x2D:
        actor->unk21E = (u8) args[2];
        break;
    case 0x2E:
        D_800BE710[args[2]] = (s16) args[3];
        *D_800BE728[args[2]] = (s16) args[3];
        break;
    case 0x56:
        actor->unk65 = (u8) args[2];
        break;
    case 0x2F:
        linkedActor = func_15072208(actor, args[2]);
        savedLink = linkedActor;
        if (linkedActor == NULL) {
            break;
        }
        {
            switch (args[3]) {
            case 0:
                func_15062BDC(actor, (f32) args[4] * 0.000015258789f, (f32) args[5] * 0.000015258789f);
                break;
            case 1:
                func_1505E650(savedLink, args[4], (f32) args[5] * 0.000015258789f, (f32) args[6] * 0.000015258789f, 0.0f, 0.0f, 0);
                break;
            case 2:
                linkedActor->unk218 = NULL;
                linkedActor->unk232 = (u8) args[4];
                break;
            }
        }
        return 1;
    case 0x30:
        actor->stunned = (u8) args[2];
        break;
    case 0x31:
        actor->unk239 = (s8) args[2];
        break;
    case 0x32:
        actor->pad10A = (u8) args[2];
        break;
    case 0x33:
        D_800D1898[args[2]] = (f32) args[3] * 0.000015258789f;
        break;
    case 0x34:
        /* Reflect a random position back across each exceeded boundary. */
        sampleX = (s32) D_800DBFF0->x;
        sampleZ = (s32) D_800DBFF0->z;
        sampleX = (s32) ((f32) sampleX - (sinf(D_800DBFF0->yaw) * 1800.0f));
        sampleZ = (s32) ((f32) sampleZ - (cosf(D_800DBFF0->yaw) * 1800.0f));
        sampleX += (func_150ADA20() % 800U) - 400;
        sampleZ += (func_150ADA20() % 800U) - 400;
        if (sampleX < args[2]) {
            sampleX = args[2] + (args[2] - sampleX);
        } else {
            if (args[3] < sampleX) {
                sampleX = args[3] + (args[3] - sampleX);
            }
        }
        if (sampleZ < args[4]) {
            sampleZ = args[4] + (args[4] - sampleZ);
        } else {
            if (args[5] < sampleZ) {
                sampleZ = args[5] + (args[5] - sampleZ);
            }
        }
        worldY = D_800DBFF0->y;
        worldX = (f32) sampleX;
        worldZ = (f32) sampleZ;
        savedX = worldX;
        savedZ = worldZ;
        height = worldY;
        func_1510E7A4(0, 0, (s32)&height, 0, 0, 0, worldX, worldY, worldZ, worldY, 0, 0, -10000.0f, 20000.0f);
        actor->x_position = savedX;
        actor->z_position = savedZ;
        actor->y_position = (f32) args[6] + height;
        return 1;
    case 0x35:
        D_800D154C = actor;
        D_800C3E78 = (s8) (COMMAND_SLOT(D_800D154C));
        actor->unk218 = (struct216 *)func_1507BB28(0, args[2]);
        actor->unk21C = 0;
        break;
    case 0x36:
        if (args[2] != 0) {
            actor->unk31C->pad20[0] |= args[3];
        } else {
            actor->unk31C->pad20[0] &= ~args[3];
        }
        break;
    case 0x37:
        actor->unk1E4 = (u8) args[2];
        break;
    case 0x38:
        actor->unk232 = (u8) args[2];
        break;
    case 0x39:
        actor->unk221 = (s8) args[2];
        break;
    case 0x3A: {
        /* A case-local speed preserves the 16.16 conversion schedule. */
        const f32 speed = (f32) args[2] * 0.000015258789f;
        func_15062BDC(actor, speed, speed);
        return 1;
    }
    case 0x3B:
        (*(u16 *)((u8 *)actor->unk31C+0x32)) |= args[2];
        if (D_800D3840 == 4) {
            (*(s16 *)((u8 *)actor->unk31C+0x34)) = (s16) args[3];
        }
        break;
    case 0x3C:
        enabled = 1;
        if (args[2] != 0) {
            actor->unk31C->pad1A[0] = enabled;
        } else {
            actor->unk31C->pad1A[0] = 0;
        }
        break;
    case 0x3D:
        if (args[2] == 0) {
            actor->unk94 = ~(args[3] | 1);
        } else if (args[2] == 1) {
            actor->unk94 &= ~args[3];
        } else {
            actor->unk94 |= args[3];
        }
        break;
    case 0x3E:
        func_1503DE70(actor, args[2], args[3]);
        break;
    case 0x3F:
        actor->disable_jump = (u8) args[2];
        break;
    case 0x40:
        if (args[2] != 0) {
            actor->unkF8 |= args[3];
        } else {
            actor->unkF8 &= ~args[3];
        }
        break;
    case 0x41:
        actor->unk1CC = (f32) args[2];
        break;
    case 0x42:
        actor->unk246 = (u8) ((s32) args[2] >> 8);
        actor->unk249 = args[2] & 255;
        break;
    case 0x43:
        D_800D2104[actor->unk13F][args[2]+1].x = (s16) args[3];
        D_800D2104[actor->unk13F][args[2]+1].y = (s16) args[4];
        D_800D2104[actor->unk13F][args[2]+1].z = (s16) args[5];
        break;
    case 0x44:
        pointIndex = func_15086D48(args[3]);
        if (pointIndex != -1) {
            func_15086CBC(pointIndex, &pointX, &pointY, &pointZ);
            D_800D2104[actor->unk13F][args[2]+1].x = (s16) (s32) pointX;
            D_800D2104[actor->unk13F][args[2]+1].y = (s16) (s32) pointY;
            D_800D2104[actor->unk13F][args[2]+1].z = (s16) (s32) pointZ;
        }
        break;
    case 0x45:
        actor->unk31C->pad79[2] = (u8) args[2];
        break;
    case 0x46:
        actor->unk234 = (u8) args[2];
        actor->unk236 = (u8) args[3];
        actor->unk237 = (u8) args[4];
        break;
    case 0x47:
        actor->unk31C->pad1A[1] = (u8) args[2];
        break;
    case 0x48:
        actor->unkD0 = (u8) args[2];
        actor->unk114 = (f32) args[3];
        break;
    case 0x49:
        actor->unk1C9 = (u8) args[2];
        break;
    case 0x4A:
        func_1507EB4C((u8 *)actor, args[2]);
        break;
    case 0x4B:
        func_15083568((u8 *)actor, args[2], 0.0f, 0);
        break;
    case 0x4C:
        func_150836CC((u8 *)actor, args[2]);
        break;
    case 0x4D:
        record = (void *)func_1503195C((u8 *)actor, args[2], args[3]);
        if (record != NULL) {
            *(s32 *)((u8 *)record+0x38) = (s32) args[4];
            return 1;
        }
        break;
    case 0x4E:
        linkedObject = func_15083E90(args[2] & 0xFF);
        if (linkedObject != NULL) {
            if (args[4] == 0) {
                actor->unk101 |= 4;
            }
            actor->unk65 = (COMMAND_SLOT(linkedObject)) + 1;
            actor->unk5C = args[3];
        }
        break;
    case 0x4F:
        actor->unique_id = (u8) args[2];
        break;
    case 0x50:
        actor->unk74 = (actor->unk74 & ~args[3]) | args[2];
        break;
    case 0x51:
        actor->unk31C->chased = (s8) args[2];
        break;
    case 0x54:
        /* The script count includes the selector and command. */
        firstValue = args[2];
        if (D_800D3840 == 3) {
            value = 1;
            secondValue = 0;
        } else {
            value = 2;
            secondValue = args[3];
        }
        func_1506160C(actor, value, firstValue, secondValue, 0);
        break;
    case 0x57:
        actor->unk21C = (u16) args[2];
        break;
    case 0x58:
        /* This command only touches the first byte at 0x140. */
        *((s8 *)actor + 0x140) = args[2];
        break;
    case 0x55:
        playerSlot = COMMAND_SLOT(actor);
        if (playerSlot < 4) {
            playerFlags = D_800BE728[playerSlot];
            sharedFlags = &D_800BE710[playerSlot];
            *playerFlags |= 0x4000;
            *sharedFlags |= 0x4000;
        }
        return 1;
    case 0x59:
        *(s8 *)((u8 *)actor + args[3] + 0x20B) = (s8) args[2];
        break;
    case 0x68:
        *(s16 *)((u8 *)actor + 0x10) = args[2];
        break;
    case 0x69:
        D_800D18C0 |= args[2];
        break;
    case 0x6C:
        if (args[2] == 9) {
            func_15063404(actor);
        } else if (args[2] == 0x3B) {
            func_15063570(actor);
        }
        break;
    case 0x6D:
        if (args[2] == 9) {
            func_150634E4(actor);
        }
        break;
    case 0x6A:
        if (args[2] != 0) {
            actor->unk101 |= 1;
        } else {
            actor->unk101 &= 0xFFFE;
        }
        break;
    case 0x6B:
        if (args[2] == 1) {
            actor->unk101 |= args[3];
        } else {
            actor->unk101 &= ~args[3];
        }
        break;
    case 0x6E:
        *(s8 *)((u8 *)actor + args[2] + 0x6C) = (s8) (args[3] + 0xA);
        return 1;
    case 0x6F:
        *(s8 *)((u8 *)actor + args[2] + 0x68) = (s8) args[3];
        return 1;
    case 0x71:
        /* Sorting also updates the shared script operands. */
        angleMin = args[6];
        angleMax = args[7];
        angleXor = angleMin ^ angleMax;
        if (angleMin >= angleMax) {
            upperAngle = angleMax ^ angleXor;
            angleMin = angleXor ^ upperAngle;
            args[6] = angleMin;
            args[7] = upperAngle;
            angleMax = upperAngle;
        }
        angle = func_15048AD0((s32) (f32) angleMin, (s32) (f32) angleMax);
        angle = args[6] + ((u32)func_150ADA20() % angle);
        radius = (func_150ADA20() % (u32) (args[5] - args[4])) + args[4];
        radians = (f32) angle * 0.017453292f;
        offsetRadius = -(f32) radius;
        actor->x_position = (f32) args[2] + (sinf(radians) * offsetRadius);
        actor->z_position = (f32) args[3] + (cosf(radians) * offsetRadius);
        return 1;
    case 0x73:
        actor->interaction_state = args[2];
        break;
    case 0x74:
        actor->unk31C->unk31 = (u8) args[2];
        break;
    case 0x75:
        if (args[2] != 0) {
            actor->unk2F8 |= args[3];
        } else {
            actor->unk2F8 &= ~args[3];
        }
        break;
    case 0x76:
        if (actor->unk31C != NULL) {
            (*(s8 *)((u8 *)actor->unk31C+0x1AE)) = (s8) args[2];
        }
        break;
    case 0x77:
        D_800C3FF4.x = (s16) args[2];
        D_800C3FF4.y = (s16) args[3];
        D_800C3FF4.z = (s16) args[4];
        break;
    case 0x78:
        switch (args[2]) {
        case 0:
            func_15083568((u8 *)actor, 0x79, 0.0f, 0);
            if ((COMMAND_SLOT(actor)) < D_8008FD90) {
                actor->unk31C->unk4E = 2;
                func_1505E650(actor, 5U, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            }
            break;
        case 1:
            func_1514DE94((u8 *)actor);
            break;
        case 2:
            actor->unk31C->pad17[0] = 1;
            actor->unk1C9 = 6;
            break;
        case 3:
            effectTarget = func_1505EEF4(args[3] & 0xFFFF0FFF);
            if (effectTarget != NULL) {
                actor->unk31C->unk4E = 1;
                func_15052F9C(effectTarget, 50.0f, 0x17, 4, 0, 1, 0, 0, 1, 0);
            }
            break;
        case 4:
            func_15193660((u8 *)actor, 0xFF, 1);
            func_151937F4((u8 *)actor, 0xFF, 1);
            func_151D6BFC((u8 *)actor, 0xFF, 1);
            break;
        case 5:
            func_1505E650(actor, 0x16U, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            break;
        }
        break;
    case 0x79:
        if (args[2] != 0) {
            actor->unk31C->matrix_physics = 1;
        } else {
            actor->unk31C->matrix_physics = 0;
        }
        break;
    case 0x7A:
        owner = func_15083E90(args[2] & 0xFF);
        if (owner != NULL) {
            actor->unk13C = (COMMAND_SLOT(owner)) + 0x64;
            actor->xz_velocity = 0.0f;
            func_1505959C((struct127 *)owner, COMMAND_SLOT(actor));
        }
        break;
    case 0x7B:
        (*(s8 *)((u8 *)actor->unk31C+0x1AF)) = (s8) args[2];
        break;
    case 0x7C:
        actor->unk23E = (u8) args[2];
        break;
    case 0x7D:
        actor->pad328[0] = args[2] + 1;
        break;
    case 0x7E:
        actor->unk31C->pad79[3] = (u8) args[2];
        break;
    case 0x7F:
        actor->unk144->unk0 = (u16) args[2];
        break;
    case 0x80:
        func_15063254(actor, args[2], args[3], (f32) args[4] * 0.01f);
        break;
    case 0x81:
        actor->pad275 = (u8) args[2];
        break;
    case 0x82:
        savedFlags = D_8008FDBC;
        D_8008FDBC = 0;
        func_1507D1D8(actor);
        D_8008FDBC = savedFlags;
        return 1;
    case 0x83:
        actor->unk238 = (u8) args[2];
        break;
    case 0x84:
        actor->unk31C->unk4E = (u8) args[2];
        break;
    case 0x85:
        func_1507D4F8(COMMAND_SLOT(actor));
        break;
    case 0x86:
        actor->unk23D = (u8) args[2];
        break;
    case 0x87:
        func_1507CD64(actor, 0xF);
        break;
    case 0x88:
        func_1507CD64(actor, 9);
        break;
    case 0x89:
        actor->unk22E = (s16) args[2];
        break;
    case 0x8A:
        (*(s8 *)((u8 *)actor+0xA4)) = (s8) args[2];
        (*(s8 *)((u8 *)actor+0xA5)) = (s8) args[3];
        (*(s8 *)((u8 *)actor+0xA6)) = (s8) args[4];
        actor->padA0 = (u32) args[5];
        (*(s8 *)((u8 *)actor+0xA7)) = (s8) args[6];
        break;
    case 0x8C:
        (*(s8 *)((u8 *)actor->unk31C+0x11A)) = (u8) args[2];
        break;
    case 0x8B:
        if (D_80082FA0 >= (COMMAND_SLOT(actor))) {
            func_1517EE40(args[2], args[3], args[4], args[5], args[6], COMMAND_SLOT(actor));
        }
        break;
    case 0x8D:
        /* Child links use one-based actor numbers. */
        for (actorIndex = 0; actorIndex < 25; actorIndex++) {
            child = (struct127 *)&D_800CC2D0[actorIndex];
            if ((child->interaction_state != 0) && (((COMMAND_SLOT(actor)) + 1) == child->unk124) && (child->unk5 == 5)) {

                func_15060F28(child, 0);
            }
        }
        break;
    case 0x8E:
        actor->unk180 = (f32) args[2];
        break;
    default:
        return 0;
    case 0x52:
    case 0x5E:
        break;
    }
    return 1;
}


#undef COMMAND_SLOT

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
