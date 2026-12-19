#include <ultra64.h>

extern u8 *D_800B0DF0;
extern u8 D_80038080;
extern s32 *D_800891BC[];
extern void *D_800DBE80;
void func_10004074(void *);
void func_1510D694(s32);
void func_15111858(void);
void func_1502B7F0(void **, s32, s32, s32);


extern s32 D_80082FA0, D_80082FA4;
s32 func_1501A490(Gfx *, s16, s32, s32, s32, s32);
Gfx *func_1501A6CC(Gfx *, s32, s32, s32, s32);
Gfx *func_15110544(Gfx *, s32, s32, s32, s32, u8, u8, u8);

extern s32 D_800BE9F0, D_800BE620, D_800BE624;
extern u8 *D_800DBFF0;
extern u8 D_800DBEA8[];

void func_150A7CB0(f32 matrix[4][4], f32 x, f32 y, f32 z);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);
typedef struct {
    u8 pad0[0x24];
    f32 top, bottom, left, right;
    u8 pad34[0x88];
    f32 mtx[4][4];
    u8 padFC[0x84];
} Record13D350;
extern Record13D350 *D_800BE628;
extern s32 D_800DBEF0;
extern u8 *D_800DBEF4;
extern s32 *D_800DBF94;

/* Partially recovered text-only slice asm/13D350.s. */

typedef struct {
    u8 pad0[0x2F8];
    f32 x, y, z;
    u8 pad304[0x7C];
    f32 yaw;
    u8 pad384[4];
    f32 pitch;
    u8 pad38C[0x260];
    f32 roll;
    u8 pad5F0[0x3B0];
} Player13D350;

typedef struct {
    f32 position[3];
    f32 pitch, yaw, roll;
} ViewOffset13D350;

extern ViewOffset13D350 D_800DCDE0[];
extern u8 D_800BE635, D_800C35EA, D_800C3681, D_800C3682;
extern s16 D_80082FA6;
extern Gfx *(*D_800891D8[])(Gfx *, f32, f32, f32, f32, f32, f32, s32);
Gfx *func_151106A8(Gfx *);
s32 func_151108C4(f32, f32, f32, f32, f32);
extern u8 D_800D9B68, D_800D9B69, D_800D9B6A, D_800D9B78, D_800D9B79, D_800D9B7A;
extern u8 D_800D9B6B, D_800D9B6C, D_800D9B6D, D_800D9B7B, D_800D9B7C, D_800D9B7D;
extern u8 D_800D9B6E, D_800D9B6F, D_800D9B70, D_800D9B7E, D_800D9B7F, D_800D9B80;
extern u8 D_800D9B71, D_800D9B72, D_800D9B73, D_800D9B81, D_800D9B82, D_800D9B83;

Gfx *func_1510FEA0(Gfx *dl, s32 scene) {
    s32 view;
    f32 pitch, yaw, roll;
    ViewOffset13D350 *offset;
    f32 x, y, z;
    Player13D350 *player;
    s32 limit;

    /* Clear the two banks of four RGB triplets, leaving their padding untouched. */
    D_800D9B68 = 0;
    D_800D9B69 = 0;
    D_800D9B6A = 0;
    D_800D9B78 = 0;
    D_800D9B79 = 0;
    D_800D9B7A = 0;
    D_800D9B6B = 0;
    D_800D9B6C = 0;
    D_800D9B6D = 0;
    D_800D9B7B = 0;
    D_800D9B7C = 0;
    D_800D9B7D = 0;
    D_800D9B6E = 0;
    D_800D9B6F = 0;
    D_800D9B70 = 0;
    D_800D9B7E = 0;
    D_800D9B7F = 0;
    D_800D9B80 = 0;
    D_800D9B71 = 0;
    D_800D9B72 = 0;
    D_800D9B73 = 0;
    D_800D9B81 = 0;
    D_800D9B82 = 0;
    D_800D9B83 = 0;
    gSPClearGeometryMode(dl++, G_CULL_BOTH);
    dl = func_151106A8(dl);
    gDPPipeSync(dl++);
    if (D_800BE635) dl = func_15110544(dl, 0, 0, D_800BE620, D_800BE624, 0, 0, 0);
    if (D_800C35EA == 1 && D_800C3681) return dl;

    view = D_80082FA4;
    offset = &D_800DCDE0[view];
    player = &((Player13D350 *)D_800DBFF0)[view];
    /* Pitch and roll wrap at 180 degrees. Yaw wraps at 360. */
    pitch = 360.0f - (offset->pitch + player->pitch);
    while (pitch < -180.0f) pitch += 360.0f;
    while (pitch >= 180.0f) pitch -= 360.0f;
    yaw = 360.0f - (offset->yaw + player->yaw);
    while (yaw < 0.0f) yaw += 360.0f;
    while (yaw >= 360.0f) yaw -= 360.0f;
    roll = offset->roll + player->roll;
    while (roll < -180.0f) roll += 360.0f;
    while (roll >= 180.0f) roll -= 360.0f;
    x = player->x;
    y = player->y;
    z = player->z;
    if (D_800C3682) {
        return func_15110544(dl, D_800BE628[view].left,
            D_800BE628[view].top, D_800BE628[view].right - 1.0f,
            D_800BE628[view].bottom, 22, 28, 27);
    }
    /* The selected scene callback receives the full orientation and the view limit. */
    limit = func_151108C4(x, y, z, pitch, yaw);
    if (limit) dl = D_800891D8[D_800B0DF0[8]](dl, x, y, z, pitch, yaw, roll, limit);
    dl = (Gfx *)func_1501A490(dl, D_80082FA6, 0, 0, 0, 0);
    gSPSetGeometryMode(dl++, G_CULL_BACK);
    return dl;
}

/* Compose separate Y, X and Z rotations using one temporary matrix. */
void func_151102CC(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    f32 temporary[4][4];

    func_150A8050(matrix, 0.0f, y, 0.0f);
    func_150A8050(temporary, x, 0.0f, 0.0f);
    func_150A7A48(matrix, temporary, matrix);
    func_150A8050(temporary, 0.0f, 0.0f, z);
    func_150A7A48(matrix, temporary, matrix);
}

void func_15110360(s32 arg0, f32 arg1[4][4], f32 arg2, f32 arg3, f32 arg4) {
    func_151102CC(arg1, arg2, arg3, arg4);
    func_150A7A48(arg1, D_800BE628[arg0].mtx, arg1);
}

/* Fill the selected view and append the active split-screen dividers. */
Gfx *func_151103C8(Gfx *commands, f32 unusedX, f32 unusedY, f32 unusedZ) {
    Record13D350 *view = (Record13D350 *)((u32)D_800BE628 + (u32)D_80082FA4 * 0x180);

    commands = func_15110544(commands, (s32)view->left, (s32)view->top,
        (s32)(view->right - 1.0f), (s32)view->bottom,
        D_800DBEA8[0], D_800DBEA8[1], D_800DBEA8[2]);
    if (D_80082FA0 != 0 && D_80082FA4 == 0) {
        gDPPipeSync(commands++);
        commands = (Gfx *)func_1501A490(commands, 0xFF, 0, 0, 0, 0);
        gDPSetFillColor(commands++, 0x00010001);
        commands = func_1501A6CC(commands, 0, (D_800BE624 >> 1) - 6,
            D_800BE620, (D_800BE624 >> 1) + 6);
        if (D_80082FA0 != 1) {
            commands = func_1501A6CC(commands, (D_800BE620 >> 1) - 1, 0,
                (D_800BE620 >> 1) + 1, D_800BE624);
        }
    }
    return commands;
}

Gfx *func_1501A680(Gfx *commands);
Gfx *func_1501A6CC(Gfx *commands, s32 left, s32 top, s32 right, s32 bottom);

/* Append an RGBA16 fill rectangle, with the retail legacy blend-mask bits. */
Gfx *func_15110544(Gfx *commands, s32 left, s32 top, s32 right, s32 bottom,
                    u8 red, u8 green, u8 blue) {
    gDPPipeSync(commands++);
    gDPSetOtherMode(commands++, G_CYC_FILL | G_TF_BILERP | G_TC_FILT | 0xF,
        G_AC_NONE | G_ZS_PRIM | G_RM_NOOP | G_RM_NOOP2);
    commands = func_1501A680(commands);
    gDPSetFillColor(commands++, ((u32)GPACK_RGBA5551(red, green, blue, 1) << 16) |
        GPACK_RGBA5551(red, green, blue, 1));
    return func_1501A6CC(commands, left, top, right, bottom);
}

/* Fill the frame for the selected categories and qualifying child state. */
Gfx *func_15110600(Gfx *commands, f32 unusedX, f32 unusedY, f32 unusedZ) {
    if (D_800BE9F0 == 0x1B || D_800BE9F0 == 0x1E ||
        (D_800BE9F0 == 0x31 && (*(u8 **)(D_800DBFF0 + 0x3D4))[0x78] == 3)) {
        commands = (Gfx *)func_15110544(commands, 2, 0,
            (s32)((u32)D_800BE620 - 2), D_800BE624,
            D_800DBEA8[0], D_800DBEA8[1], D_800DBEA8[2]);
    }
    return commands;
}

extern s32 D_800BE9C4;
extern u8 D_800BEAC2;

/* Clear depth once for the frame, then append the active split-screen dividers. */
Gfx *func_151106A8(Gfx *commands) {
    if (D_80082FA4 == 0) {
        gDPPipeSync(commands++);
        gDPSetOtherMode(commands++, G_CYC_FILL | G_TF_BILERP | G_TC_FILT | 0xF,
        G_AC_NONE | G_ZS_PRIM | G_RM_NOOP | G_RM_NOOP2);
        gDPSetCombineMode(commands++, G_CC_SHADE, G_CC_SHADE);
        gDPSetColorImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b,
        (u32)D_800BE620, D_800BE9C4);
        gDPSetFillColor(commands++, ((u32)GPACK_ZDZ(G_MAXFBZ, 0) << 16) |
        GPACK_ZDZ(G_MAXFBZ, 0));
        commands = (Gfx *)func_1501A490(commands, 0xFF, 0, 0, 0, 0);
        gDPFillRectangle(commands++, 2, 0, (u32)D_800BE620 - 2, D_800BE624);
        gDPPipeSync(commands++);
        commands = func_1501A680(commands);
        if (D_80082FA0 != 0) {
            gDPPipeSync(commands++);
            commands = (Gfx *)func_1501A490(commands, 0xFF, 0, 0, 0, 0);
            gDPSetFillColor(commands++, ((u32)GPACK_RGBA5551(0, 0, 0, 1) << 16) |
            GPACK_RGBA5551(0, 0, 0, 1));
            commands = func_1501A6CC(commands, 0, (D_800BE624 >> 1) - 6,
            D_800BE620, (D_800BE624 >> 1) + 6);
            if (D_80082FA0 != 1) {
                commands = func_1501A6CC(commands, (D_800BE620 >> 1) - 1, 0,
                (D_800BE620 >> 1) + 1, D_800BE624);
            }
            if (D_800BEAC2 != 0) {
                commands = func_1501A6CC(commands, 0, 0, D_800BE620, D_800BE624);
            }
        }
    }
    return commands;
}

extern u8 D_800C35E8, D_800C35EA;
s32 func_150A29C8(u32, u32);

/* Select the scene-dependent limit passed to the view callback.
 * Zero skips the callback. Preserve the order of the two actor queries. */
s32 func_151108C4(f32 x, f32 y, f32 z, f32 angle, f32 yaw) {
    s32 result;
    s32 active;
    switch (D_800BE9F0) {
        case 6: case 59:
            result = y * 40.0f / 1800.0f + 200.0f;
            break;
        case 20:
            result = y * 22.0f / 1800.0f + 113.0f;
            break;
        case 12:
            result = y * 90.0f / 1800.0f + 150.0f;
            break;
        case 0:
            if (y < 1600.0f && angle > 26.0f) result = 0;
            else result = y * 51.0f / 1800.0f + 134.0f;
            break;
        case 7:
            if (z < -1100.0f) result = 320;
            else if (angle > 20.0f) result = 0;
            else result = y * 54.0f / 1800.0f + 167.0f;
            break;
        case 65:
            result = 137;
            break;
        case 60:
            if (z < -1650.0f || (x > 3495.0f && x < 4578.0f && z < 2960.0f)) result = 320;
            else result = 0;
            break;
        case 11:
            active = 0;
            if (func_150A29C8(0, 24) == 1) {
                if (!func_150A29C8(0, 46)) {
                    if (angle > 0.0f) result = 0;
                    else active = 1;
                } else result = 0;
            } else active = 1;
            if (active) {
                if (y < 1218.0f) result = 30;
                else if (y < 2000.0f) result = 160;
                else { result = 320; return result; }
            }
            break;
        case 19:
            if (D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1)) result = 320;
            else if (y < 1900.0f) result = 270;
            else result = 320;
            break;
        case 28:
            result = y * 34.0f / 1800.0f + 130.0f;
            break;
        case 14:
            result = 165;
            break;
        case 57:
            result = 84;
            break;
        case 45:
            result = y * 53.0f / 1800.0f + 139.0f;
            break;
        case 48:
            result = y * 53.0f / 1800.0f + 139.0f;
            break;
        default:
            result = 320;
            break;
    }
    return result;
}

s32 func_15110CFC() {
    return 0;
}

/* Process a requested mode change and optional slot cleanup. */
void func_1511172C(s32 mode) {
    s32 index;
    if (mode == 1) {
        D_800B0DF0[8] = 1;
        if (D_800DBE80) { void *allocation = D_800DBE80; func_10004074(allocation); }
        func_15111858();
    } else if (mode != D_800B0DF0[9] && D_800B0DF0[8] == 4) {
        if (D_80038080 != 0) {
            for (index = 0; index < 360; index++) {
                func_1510D694(D_800891BC[D_800B0DF0[9]][0] + index);
            }
        }
        func_10004074(D_800DBE80);
        D_800B0DF0[9] = mode;
        func_1502B7F0(&D_800DBE80, 2, 13, D_800B0DF0[9]);
    }
}

s32 allocate_memory(s32, s32, s32, s32);
s32 func_150ADA20(void);
f32 func_150AD78C(f32);
f32 func_150AD780(f32);

#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define POINT_HIGH_16 1
#else
#define POINT_HIGH_16 0
#endif

/* Build the 8,000 points used by mode 1. Store the upper half of each float. */
void func_15111858(void) {
    typedef struct {
        u16 x, y, z;
        u8 kind, brightness;
    } Point;
    Point *p;
    s32 i;
    s32 height;
    f32 angle;
    f32 latitude;
    f32 sample;
    f32 radius;
    union { f32 value; u16 half[2]; } packed;

    D_800DBE80 = (void *)allocate_memory(0xFA00, 1, 0, 0);
    for (i = 0, p = D_800DBE80; i < 8000; ) {
        angle = ((u32)func_150ADA20() % 36000) * 0.00017453292f;
        sample = (s32)((u32)func_150ADA20() % 0x182D10 - 0xC1624) * 0.01f;
        if (sample >= 0.0f) {
            latitude = 89.0f - sqrtf(sample);
        } else {
            latitude = sqrtf(-sample) + -89.0f;
        }
        /* Convert the signed latitude to radians before projecting the point. */
        latitude *= 0.017453292f;
        height = (s32)(func_150AD78C(latitude) * 256.0f);
        /* Round each coordinate toward zero before packing it as a float. */
        packed.value = (f32)height;
        p->y = packed.half[POINT_HIGH_16];
        radius = sqrtf((f32)(65536 - height * height));
        packed.value = (f32)(s32)(func_150AD78C(angle) * radius);
        p->x = packed.half[POINT_HIGH_16];
        packed.value = (f32)(s32)(func_150AD780(angle) * radius);
        p->z = packed.half[POINT_HIGH_16];
        p->brightness = (u32)func_150ADA20() % 191 + 64;
        p->kind = (u32)func_150ADA20() % 5;
        i++;
        p++;
    }
}

#undef POINT_HIGH_16

s32 func_15111AF4() {
    return 0;
}

s32 func_15112520() {
    return 0;
}

s32 func_15112A80() {
    return 0;
}

/* Refresh bit 0x40 from each record's flags and attached-object state. */
void func_15113180(void) {
    s32 index = 0;
    u32 offset = 0;
    u8 *record;
    u32 flags;

    if (D_800DBEF0 > 0) {
        do {
            record = D_800DBEF4 + offset;
            record[0x6F] &= ~0x40;
            record = D_800DBEF4 + offset;
            flags = record[0x6F];
            if (((flags & 0x0F) != 0 || (record[0x70] & 4) == 4) &&
                *(s32 *)(record + 0x38) != 0) {
                record[0x6F] = flags | 0x40;
            }
            index++;
            offset += 0xA0;
        } while (index < D_800DBEF0);
    }
}

typedef struct {
    u16 actor_index;
    u16 parameter;
} ViewDrawItem151135C4;
extern u8 D_800BE9C0;
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20, D_800D9E21;
extern u16 D_800DBEE8[];
extern ViewDrawItem151135C4 **D_80089240[];
extern Mtx **D_80089250[];
extern Mtx D_80089470;
Gfx *func_151733D8(Gfx *, s32);
Gfx *func_1515E544(Gfx *, s32, u8, u8, u8 *);
Gfx *func_151137D4();

/* Read the current pair through the mutable view root; helpers may replace it. */
#define VIEW_DRAW_ITEM_151135C4(view, byte_offset) \
    ((ViewDrawItem151135C4 *)((u8 *)*D_80089240[(view)] + (byte_offset)))

extern u8 D_800CC2D0[];
extern f32 D_800DBF08[][4][4];
s32 func_150859AC(s16, s16);
void func_150A7B80(u64 *);
void func_150442C0(f32 [4][4], f32, f32, f32);
void func_1511490C(f32 [4][4], u8 *);

#define VIEW_MATRIX(view, index) (*D_80089250[D_800BE9C0] + VIEW_DRAW_ITEM_151135C4(view, (index) * 4)->actor_index)

/* Prepare the current matrix page for each active view's draw list. */
void func_15113218(void) {
    /* Preserve the retail stack slots for the matrix and translation vector. */
    u8 padTop[12];
    f32 matrix[4][4];
    s32 index;
    s32 view;
    s32 kind;
    u8 padMid[4];
    f32 translation[3];
    u8 *record, *actor, *parent;
    u8 padBottom[8];

    for (view = 0; view <= D_80082FA0; view++) {
        if (!func_150859AC(view, 0)) {
            continue;
        }
        for (index = 0; index < D_800DBEE8[view]; index++) {
            record = VIEW_DRAW_ITEM_151135C4(view, (index) * 4)->actor_index * 0xA0 + D_800DBEF4;
            if ((record[0x70] & 1) == 1) {
                func_150A7B80((u64 *)VIEW_MATRIX(view, index));
                continue;
            }
            kind = record[0x4E];
            if (kind == 3) {
                continue;
            }
            if (kind < 3) {
                func_1511490C(matrix, record);
                guMtxF2L(matrix, VIEW_MATRIX(view, index));
            } else if (kind >= 101 && kind < 125) {
                actor = (u8 *)((kind - 100) * 0x32C + (u32)D_800CC2D0);
                if (*(u8 **)(actor + 0x1D4) == NULL) {
                    func_150A7CB0(matrix, *(f32 *)(record + 0x2C), *(f32 *)(record + 0x30), *(f32 *)(record + 0x34));
                    matrix[3][0] = *(f32 *)(actor + 0x14);
                    matrix[3][1] = *(f32 *)(actor + 0x18);
                    matrix[3][2] = *(f32 *)(actor + 0x1C);
                    guMtxF2L(matrix, VIEW_MATRIX(view, index));
                } else {
                    translation[0] = translation[2] = 0.0f;
                    translation[1] = *(s16 *)(actor + 0x90);
                    parent = *(u8 **)(actor + 0x1D4);
                    func_150A7CB0(matrix, *(f32 *)(record + 0x2C), *(f32 *)(record + 0x30), *(f32 *)(record + 0x34));
                    matrix[3][0] = *(f32 *)(parent + 0x30);
                    matrix[3][1] = *(f32 *)(parent + 0x34);
                    matrix[3][2] = *(f32 *)(parent + 0x38);
                    func_150442C0(matrix, translation[0], translation[1], translation[2]);
                    *(s16 *)(record + 0x10) = matrix[3][0];
                    *(s16 *)(record + 0x12) = matrix[3][1];
                    *(s16 *)(record + 0x14) = matrix[3][2];
                    guMtxF2L(matrix, VIEW_MATRIX(view, index));
                }
            } else {
                guMtxF2L(D_800DBF08[D_800BE9C0], VIEW_MATRIX(view, index));
            }
        }
    }
}
#undef VIEW_MATRIX

/* Draw this view's actor list and restore the identity matrix/geometry state.
 * Keep the count, page and record roots reloaded around drawing helpers. */
Gfx *func_151135C4(Gfx *gfx, s32 mode, s16 view) {
    s32 index;
    s32 flags;
    s32 offset;
    Gfx *next;

    if (mode == 0) {
        flags = 0;
    } else {
        flags = 16;
    }
    gfx = func_151733D8(gfx, 0);
    /* Preserve the retail microcode's unnamed 0x00400000 geometry bit. */
    gSPClearGeometryMode(gfx++, G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | 0x00400000);
    gSPSetGeometryMode(gfx++, G_LIGHTING);
    gfx = func_1515E544(gfx, D_800D9E10[view], D_800D9E20, D_800D9E21,
                       D_800D9BD0 + view * 16 + D_800BE9C0 * 8);
    index = 0;
    if (D_800DBEE8[view] > 0) {
        offset = 0;
        do {
            next = func_151137D4(gfx,
                D_800DBEF4 + VIEW_DRAW_ITEM_151135C4(view, offset)->actor_index * 0xA0,
                *D_80089250[D_800BE9C0] + VIEW_DRAW_ITEM_151135C4(view, offset)->actor_index,
                view, VIEW_DRAW_ITEM_151135C4(view, offset)->parameter, flags);
            index++;
            offset += 4;
            gfx = next;
        } while (index < D_800DBEE8[view]);
    }
    gSPMatrix(gfx++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gfx++, G_LOD | G_CULL_FRONT | 0x00400000);
    gSPSetGeometryMode(gfx++, G_LIGHTING);
    return gfx;
}
#undef VIEW_DRAW_ITEM_151135C4

/* Typed return only; the six-word retail helper body remains a placeholder. */
Gfx *func_151137D4() {
    return NULL;
}

#include "structs.h"
extern u8 D_800C3658, D_800C35EA;
s32 func_150859AC(s16, s16);
s32 func_15022B08(s32, s32);
void *func_1510D970(s32, void *, s32, s32, s32);
void func_1516972C(struct102 *);

/* Maintain each record's resource using its player and session gates. */
void func_15113C88(void) {
    s32 index;
    s32 player;
    s32 blocked;
    s32 enabled;
    u32 offset;
    u8 *record;

    index = 0;
    offset = 0;
    if (D_800DBEF0 > 0) {
        do {
            record = D_800DBEF4 + offset;
            blocked = 0;
            for (player = 0; player < D_80082FA0; player++) {
                if (func_150859AC((s16)player, 0) != 0 && record[0x8B + player] == 0) {
                    blocked = 1;
                    break;
                }
            }
            if (!(record[0x70] & 8) && record[0x4C] != 0 &&
                      (record[0x4F] & 0x10) != 0x10 && !blocked &&
                      (D_800C3658 != 0 || D_800C35EA != 1 || func_15022B08(index, 0) != 0) &&
                      (record[0x4F] & 1)) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            if (enabled) {
                if (*(struct102 **)(record + 0x94) == NULL) {
                    *(struct102 **)(record + 0x94) = func_1510D970(1, record, 0, 1, 0);
                }
            } else if (*(struct102 **)(record + 0x94) != NULL) {
                func_1516972C(*(struct102 **)(record + 0x94));
                *(struct102 **)(record + 0x94) = NULL;
            }
            index++;
            offset += 0xA0;
        } while (index < D_800DBEF0);
    }
}

typedef struct {
    u16 unknown0;
    u16 count;
    u32 unknown4;
    /* Eight inline words fix the retail stride; count controls the stream. */
#if defined(__GNUC__) && __GNUC__ >= 13
    u16 keys[8] __attribute__((strict_flex_array(0)));
#else
    u16 keys[8];
#endif
} ObjectCallbackGroup13D350;

extern u32 D_800DBF98;
extern u32 D_80087380;
extern u8 *D_800D23C0;

/* Dispatch active object callbacks, sharing the first item's group fields. */
void func_15113E54(s32 unused) {
    s32 count;
    s32 index;
    s32 saved_x = 0;
    s32 saved_y = 0;
    s32 saved_z = 0;
    s32 saved_value = 0;
    s32 member;
    u32 object_offset;
    u16 packed;
    u8 *record;

    count = (s32)((u32)D_800DBEF0 - D_800DBF98);
    index = 0;
    if (count > 0) {
        object_offset = 0;
        do {
            record = object_offset + D_800DBEF4;
            if (((record[0x6F] & 0x40) == 0x40) && (record[0x6E] == 0)) {
                (*(void (**)(u8 *))(record + 0x38))(record);
            }
            index++;
            object_offset += 0xA0U;
        } while (index != count);
        index = 0;
    }
    for (index = 0; index < (s32)D_80087380; index++) {
        if ((((ObjectCallbackGroup13D350 *)D_800D23C0)[index].keys[0] >> 12) == 2) {
            for (member = 0; member < ((ObjectCallbackGroup13D350 *)D_800D23C0)[index].count; member++) {
                packed = ((ObjectCallbackGroup13D350 *)D_800D23C0)[index].keys[member];
                if ((packed >> 12) == 2) {
                    record = D_800DBEF4 + (packed & 0xFFF) * 0xA0;
                    if (((record[0x6F] & 0x40) == 0x40) && (record[0x6E] == 0)) {
                        if (member != 0) {
                            *(s16 *)(record + 0x5A) = (s16)saved_x;
                            *(s16 *)(record + 0x5C) = (s16)saved_y;
                            *(s16 *)(record + 0x5E) = (s16)saved_z;
                            *(s32 *)(record + 0x80) = saved_value;
                        }
                        (*(void (**)(u8 *))(record + 0x38))(record);
                    }
                    if (member == 0) {
                        saved_x = *(s16 *)(record + 0x5A);
                        saved_y = *(s16 *)(record + 0x5C);
                        saved_z = *(s16 *)(record + 0x5E);
                        saved_value = *(s32 *)(record + 0x80);
                    }
                }
            }
        }
    }
}

s32 func_15114050(u8 *arg0, s32 arg1) {
    if (arg0[0x4F] & 0x80) {
        if (arg1 == -1) {
            return 1;
        }
        if (D_800DBF94[(arg0 - D_800DBEF4) / 0xA0] & (1 << arg1)) {
            return 1;
        }
    }
    return 0;
}

/* Return the first set record-mask bit, or zero when disabled or empty. */
s32 func_151140C4(u8 *record) {
    s32 index = 0;
    s32 mask;
    if (record[0x4F] & 0x80) {
        mask = D_800DBF94[(record - D_800DBEF4) / 0xA0];
        for (; index < 32; index++) {
            if (mask & (1U << index)) {
                return index;
            }
        }
    }
    return 0;
}

typedef void (*RecordActorCallback13D350)(u8 *, u8 *, u8 *);
extern u8 D_800CC2D0[];
void func_1511473C(u8 *, s32);

/* Consume pending actor bits and synchronize each selected actor.
 * Keep the live record base in the optional callback's third argument. */
void func_15114188(void) {
    s32 recordIndex = 0;
    s32 actorIndex;
    u8 *record;
    RecordActorCallback13D350 callback;

    if (D_800DBEF0 > 0) {
        do {
            if (D_800DBF94[recordIndex] != 0) {
                for (actorIndex = 0;
                     actorIndex < 25 && D_800DBF94[recordIndex] != 0;
                     actorIndex++) {
                    if (D_800DBF94[recordIndex] & (1U << actorIndex)) {
                        D_800DBF94[recordIndex] ^= 1U << actorIndex;
                        record = D_800DBEF4 + recordIndex * 0xA0;
                        callback = *(RecordActorCallback13D350 *)(record + 0x78);
                        if (callback != 0 && (record[0x92] != 0 ||
                            D_800CC2D0[actorIndex * 0x32C + 0x127] != 0xFF)) {
                            callback(record, D_800CC2D0 + actorIndex * 0x32C, D_800DBEF4);
                        }
                        record = D_800DBEF4 + recordIndex * 0xA0;
                        if ((record[0x4F] & 4) == 4 && !(record[0x4F] & 8)) {
                            func_1511473C(D_800CC2D0 + actorIndex * 0x32C, recordIndex);
                        }
                    }
                }
                record = D_800DBEF4 + recordIndex * 0xA0;
                record[0x4F] &= ~0x8C;
            }
            recordIndex++;
        } while (recordIndex < D_800DBEF0);
    }
}

typedef struct {
    f32 angle[3];
    u8 pad0C[4];
    s16 pivot[3];
    u8 pad16[0x44];
    s16 movement[3];
    f32 rotation[3];
    u8 pad6C[0x34];
} MovingFrame15114348;

void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
#define MOVING_FRAME(index) (((MovingFrame15114348 *)D_800DBEF4)[index])

/* Build the local axes in X, Z, Y order, then apply the frame's rotation
 * and translation to the point relative to its pivot. */
void func_15114348(s32 index, void *x, void *y, void *z) {
    f32 dx, dy, dz;
    f32 rx, ry, rz;
    f32 matrix[4][4], temp[4][4];
    f32 axisZ[3], axisY[3], axisX[3];

    axisX[0] = 1.0f;
    axisX[1] = 0.0f;
    axisX[2] = 0.0f;
    axisY[0] = 0.0f;
    axisY[1] = 1.0f;
    axisY[2] = 0.0f;
    axisZ[0] = 0.0f;
    axisZ[1] = 0.0f;
    axisZ[2] = 1.0f;
    dx = *(f32 *)x - MOVING_FRAME(index).pivot[0];
    dy = *(f32 *)y - MOVING_FRAME(index).pivot[1];
    dz = *(f32 *)z - MOVING_FRAME(index).pivot[2];

    if (MOVING_FRAME(index).angle[0] != 0.0f) {
        guRotateF(matrix, MOVING_FRAME(index).angle[0], 1, 0, 0);
        func_150A7960(matrix, axisY[0], axisY[1], axisY[2],
                      &axisY[0], &axisY[1], &axisY[2]);
        func_150A7960(matrix, axisZ[0], axisZ[1], axisZ[2],
                      &axisZ[0], &axisZ[1], &axisZ[2]);
    }

    if (MOVING_FRAME(index).angle[2] != 0.0f) {
        guRotateF(matrix, MOVING_FRAME(index).angle[2], axisZ[0], axisZ[1], axisZ[2]);
        func_150A7960(matrix, axisY[0], axisY[1], axisY[2],
                      &axisY[0], &axisY[1], &axisY[2]);
        func_150A7960(matrix, axisX[0], axisX[1], axisX[2],
                      &axisX[0], &axisX[1], &axisX[2]);
    }

    if (MOVING_FRAME(index).angle[1] != 0.0f) {
        guRotateF(matrix, MOVING_FRAME(index).angle[1], axisY[0], axisY[1], axisY[2]);
        func_150A7960(matrix, axisX[0], axisX[1], axisX[2],
                      &axisX[0], &axisX[1], &axisX[2]);
        func_150A7960(matrix, axisZ[0], axisZ[1], axisZ[2],
                      &axisZ[0], &axisZ[1], &axisZ[2]);
    }
    guRotateF(matrix, MOVING_FRAME(index).rotation[0], axisX[0], axisX[1], axisX[2]);
    guRotateF(temp, MOVING_FRAME(index).rotation[2], axisZ[0], axisZ[1], axisZ[2]);
    func_150A7A48(matrix, temp, matrix);
    guRotateF(temp, MOVING_FRAME(index).rotation[1], axisY[0], axisY[1], axisY[2]);
    func_150A7A48(matrix, temp, matrix);
    func_150A7960(matrix, dx, dy, dz, &rx, &ry, &rz);
    rx = MOVING_FRAME(index).movement[0] + (rx - dx);
    ry = MOVING_FRAME(index).movement[1] + (ry - dy);
    rz = MOVING_FRAME(index).movement[2] + (rz - dz);
    *(f32 *)x += rx;
    *(f32 *)y += ry;
    *(f32 *)z += rz;
}
#undef MOVING_FRAME

extern f32 D_800A2F60;
extern u8 D_800CC2D0[];
extern u16 D_800CBDA0[];
/* Update actor fields and a running halfword from an indexed record. */
void func_1511473C(u8 *actor, s32 index) {
    u32 value;
    if (actor != 0 && index < D_800DBEF0) {
        func_15114348(index, actor + 0x14, actor + 0x18, actor + 0x1c);
        value = (u32)(*(f32 *)((u32)D_800DBEF4 + (u32)index * 0xa0 + 0x64) * D_800A2F60 + *(u16 *)(actor + 0x76));
        *(u16 *)(actor + 0x76) = value;
        if (actor[0x137] != 0 && (u32)index + 1 == D_800CBDA0[(s32)((u32)actor - (u32)D_800CC2D0) / 0x32c]) {
            *(u16 *)(actor + 0x7a) = value;
        }
    }
}

void func_151148A8(f32 arg0[4][4], f32 arg1[3]) {
    f32 temp[4][4];

    func_150A8050(arg0, 0.0f, arg1[1], 0.0f);
    func_150A8050(temp, arg1[0], 0.0f, arg1[2]);
    func_150A7A48(temp, arg0, arg0);
}

/* Build the actor's rotated, translated and scaled world matrix. */
void func_1511490C(f32 matrix[4][4], u8 *actor) {
    f32 scale[4][4];

    func_151148A8(matrix, (f32 *)actor);
    matrix[3][0] = *(s16 *)(actor + 0x10);
    matrix[3][1] = *(f32 *)(actor + 0x18) + *(s16 *)(actor + 0x12);
    matrix[3][2] = *(s16 *)(actor + 0x14);
    func_150A7CB0(scale, *(f32 *)(actor + 0x2C), *(f32 *)(actor + 0x30), *(f32 *)(actor + 0x34));
    func_150A7A48(scale, matrix, matrix);
}

u8 *func_151149AC(u8 arg0) {
    s32 offset;
    s32 i;
    u8 *base;
    u8 *record;

    if (arg0 == 0) {
        return NULL;
    }

    i = 0;
    if (D_800DBEF0 > 0) {
        base = D_800DBEF4;
        offset = 0;
        record = base;
        do {
            if (record[0x72] == arg0) {
                return offset + base;
            }
            i++;
            offset += 0xA0;
            record += 0xA0;
        } while (i < D_800DBEF0);
    }
    return NULL;
}

extern void **D_800DBEF8;
extern u8 *D_800DBEFC;

/* Age retained render resources and release entries that are no longer owned. */
void func_15114A1C(void) {
    s32 index;
    s32 offset;
    u8 *record;
    void *resource;
    u8 *age;

    index = 0;
    offset = 0;
    if (D_800DBEF0 > 0) {
        do {
            record = D_800DBEF4 + offset;
            if ((record[0x70] & 1) != 1) {
                resource = D_800DBEF8[index];
                if (resource != NULL) {
                    if (record[0x4E] != 3 && !(record[0x6F] & 0x80)) {
                        func_10004074(resource);
                        D_800DBEF8[index] = NULL;
                    } else {
                        age = D_800DBEFC + index;
                        if (*age != 0) {
                            (*age)--;
                        } else {
                            func_10004074(resource);
                            D_800DBEF8[index] = NULL;
                        }
                    }
                }
            } else if (!(record[0x6F] & 0x80)) {
                D_800DBEF8[index] = NULL;
            }
            index++;
            offset += 0xA0;
        } while (index < D_800DBEF0);
    }
}



#include "structs.h"
extern u32 D_800DBF98;
void func_1516972C(struct102 *);

/* Mark a record as released, then trim released records from the tail. */
void func_15114B94(u32 index) {
    u32 count, boundary, offset;
    u8 *record;
    if (index < (u32)D_800DBEF0) {
        offset = index * 0xA0;
        record = D_800DBEF4 + offset;
        if (*(struct102 **)(record + 0x94) != NULL) {
            func_1516972C(*(struct102 **)(record + 0x94));
            *(struct102 **)(D_800DBEF4 + offset + 0x94) = NULL;
        }
        D_800DBEF4[offset + 0x70] |= 8;
        D_800DBEF4[offset + 0x6E] = 1;
    }
    count = (u32)D_800DBEF0;
    boundary = count - D_800DBF98;
    while (count != 0 && (D_800DBEF4[(count - 1) * 0xA0 + 0x70] & 8)) {
        if (count - 1 >= boundary && D_800DBF98 != 0) D_800DBF98--;
        else boundary--;
        D_800DBEF0 = --count;
    }
}

extern s32 func_15114CC4();

#pragma GLOBAL_ASM("asm/nonmatchings/generated_13D350/func_15114CC4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_13D350/func_15114D24.s")

void func_15114F04(s32 arg0, s32 arg1, s32 arg2) {
    func_1001001C(func_15114CC4, arg0, 0, arg1, arg2);
}

extern u32 *D_800DBDD8[];
extern s32 D_800DBE18[];
extern s32 D_800DBE20[];
extern s32 D_8003C8E0, D_800DBF9C, D_800DBFA0, D_800DBFA4;
void func_150AD770(void);
/* Check two pointer lists in selected modes and publish the supplied values. */
void func_15114F44(s32 a, s32 b, s32 c) {
    s32 *counts;
    u32 **lists;
    s32 count, index;
    u32 *entry, x, y, z;
    if (D_800BE9F0 == 0x12 || D_800BE9F0 == 0x36 || D_800BE9F0 == 0x13) {
        lists = D_800DBDD8;
        counts = D_800DBE18;
        do {
            count = *counts;
            entry = *lists;
            for (index = 0; index < count; index++, entry += 3) {
                x = entry[0];
                if ((x & 0xF0000000) != 0x80000000 ||
                    ((y = entry[1]) & 0xF0000000) != 0x80000000 ||
                    ((z = entry[2]) & 0xF0000000) != 0x80000000 ||
                    (x & 3) || (y & 3) || (z & 3)) {
                    D_8003C8E0 = 0x0C00005A;
                    func_150AD770();
                    count = *counts;
                }
            }
            counts++;
            lists++;
        } while ((u32)counts != (u32)D_800DBE20);
        D_800DBF9C = a;
        D_800DBFA0 = b;
        D_800DBFA4 = c;
    }
}
