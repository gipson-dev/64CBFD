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
    u8 pad34[0x84]; u16 perspNorm; u16 padBA;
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
    /* Pitch and roll wrap at 180 degrees. Yaw wraps at 360. */
    pitch = 360.0f - (offset->pitch + ((Player13D350 *)D_800DBFF0 + view)->pitch);
    while (pitch < -180.0f) pitch += 360.0f;
    while (pitch >= 180.0f) pitch -= 360.0f;
    yaw = 360.0f - (offset->yaw + ((Player13D350 *)D_800DBFF0 + view)->yaw);
    while (yaw < 0.0f) yaw += 360.0f;
    while (yaw >= 360.0f) yaw -= 360.0f;
    roll = offset->roll + ((Player13D350 *)D_800DBFF0 + view)->roll;
    while (roll < -180.0f) roll += 360.0f;
    while (roll >= 180.0f) roll -= 360.0f;
    x = ((Player13D350 *)D_800DBFF0 + view)->x;
    y = ((Player13D350 *)D_800DBFF0 + view)->y;
    z = ((Player13D350 *)D_800DBFF0 + view)->z;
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
                else {
                    s32 upperLimit = 320;
                    if (y < 2000.0f) result = 160;
                    else result = upperLimit;
                }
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

typedef struct {
    u8 *image;
    s32 tile;
} SkyBatch13D350;
extern u8 D_800DBEAB, D_800DBEAC;
s32 func_150A6210(f32 matrix[4][4], f32, f32, f32, f32, f32, f32);
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Absolute linker symbol for the first of six alternate sky textures (5747). */
extern u8 D_1673[];

/* Walk a sky face in texture order, retaining partial batches between faces. */
Gfx *func_15110CFC(Gfx *dl, Vtx **buffer, s32 base, s32 unused, s32 layer, u32 width, u32 height,
                   u32 stepX, u32 stepY, f32 x, f32 y, f32 z, u8 axis, f32 matrix[4][4], s32 limit,
                   s32 *pending, s32 *start, SkyBatch13D350 *batch, s32 *previous, u8 *bias, u8 *shift,
                   s16 *offset, u8 *palette, u8 *tiles, s32 face) {
    Vtx *vertices;
    u32 py, px;
    s32 u, v, originU, originV;
    s32 ax, ay, az, cx, cy, cz, bx, by, bz, dx, dy, dz;
    s32 i, tile, id, rows;
    Vtx *out;
    s32 t, s;
    u16 left, top;
    s32 dxStep, dyStep, centerX, centerY;
    s32 col, row, texel, faceOffset, last, count, first;
    SkyBatch13D350 *slot;
    u8 *image;

    vertices = *buffer;
    count = *pending;
    first = *start;
    x *= 8.0f;
    y *= 8.0f;
    z *= 8.0f;
    last = *previous;
    if (axis == 'x') {
        originU = z;
        originV = y;
    } else if (axis == 'y') {
        originU = x;
        originV = z;
    } else if (axis == 'z') {
        originU = x;
        originV = y;
    }
    row = 0;
    if (face < 4) {
        if (limit > 320)
            limit = 320;
        limit = ((s32)(limit * (height / stepY)) + 319) / 320;
    } else
        limit = 32767;
    dyStep = (s32)stepY * 8;
    v = originV - dyStep;
    for (py = 0; py < height; py += stepY, v -= dyStep, row++) {
        col = 0;
        for (px = 0, u = originU; px < width; px += stepX, u += (s32)stepX * 8, col++) {
            dxStep = (s32)stepX * 8;
            switch (axis) {
            case 'X':
            case 'x':
                ax = cx = bx = dx = x;
                ay = by = v;
                az = dz = u;
                cy = dy = v + dyStep;
                bz = cz = u + dxStep;
                break;
            case 'Y':
            case 'y':
                ay = by = cy = dy = y;
                bx = cx = u + dxStep;
                az = bz = v;
                ax = dx = u;
                cz = dz = v + dyStep;
                break;
            case 'Z':
            case 'z':
                az = bz = cz = dz = z;
                cy = dy = v + dyStep;
                bx = cx = u + dxStep;
                ax = dx = u;
                ay = by = v;
                break;
            }
            centerX = (ax + cx) >> 1;
            centerY = (ay + cy) >> 1;
            if (func_150A6210(matrix, centerX, centerY, (az + cz) >> 1, dxStep, dyStep,
                              20000.0f)) {
                /* Some scenes request offscreen tiles before applying the row limit. */
                if (!D_800DBEAB && row >= limit)
                    continue;
                rows = height / stepY;
                id = col * rows + base + row;
                if (D_800DBEAC && D_800B0DF0[9] == 1 && (face == 2) != 0 && row >= 4 && row < 7 && col >= 2 &&
                    col < 4) {
                    id = (col * 3 + row - 10) + (s32)D_1673;
                }
                image = (u8 *)func_1510D0EC(id, NULL, 3, 0);
                if (D_800DBEAB && row >= limit)
                    continue;
                left = top = 16;
                t = (u16)(s32)((stepY + 0.5f) * 32.0f);
                s = (u16)(s32)((stepX + 0.5f) * 32.0f);
                out = vertices + first + count;
                faceOffset = face * (width / stepX) * rows;
                /* Overlap the outer quads of the horizontal faces to hide seams. */
                if (axis == 'y' && (px == 0 || px == width - stepX)) {
                    ax -= 3;
                    dx -= 3;
                    cx += 3;
                    bx += 3;
                    az -= 3;
                    cz += 3;
                    bz -= 3;
                    dz += 3;
                }
                {
                    Vtx *vertex = out;
                    vertex->v.ob[0] = ax;
                    vertex->v.ob[1] = ay;
                    vertex->v.ob[2] = az;
                    vertex->v.flag = 0;
                    vertex->v.tc[0] = left;
                    vertex->v.tc[1] = top;
                }
                {
                    Vtx *vertex = &out[1];
                    vertex->v.ob[0] = bx;
                    vertex->v.ob[1] = by;
                    vertex->v.ob[2] = bz;
                    vertex->v.flag = 0;
                    vertex->v.tc[0] = s;
                    vertex->v.tc[1] = top;
                }
                {
                    Vtx *vertex = &out[2];
                    vertex->v.ob[0] = cx;
                    vertex->v.ob[1] = cy;
                    vertex->v.ob[2] = cz;
                    vertex->v.flag = 0;
                    vertex->v.tc[0] = s;
                    vertex->v.tc[1] = t;
                }
                {
                    out[3].v.ob[0] = dx;
                    out[3].v.ob[1] = dy;
                    out[3].v.ob[2] = dz;
                    out[3].v.flag = 0;
                    out[3].v.tc[0] = left;
                    out[3].v.tc[1] = t;
                }
                slot = batch + (count >> 2);
                slot->image = image;
                count += 4;
                texel = col * rows + row + faceOffset;
                slot->tile = ((u8 *)D_800DBE80)[texel];
                if (count == 16) {
                    gSPVertex(dl++, (u32)vertices + first * sizeof(Vtx), 16, 0);
                    for (i = 0; i < 16; i += 4) {
                        tile = batch[i >> 2].tile;
                        gDPPipeSync(dl++);
                        gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, batch[i >> 2].image);
                        gDPLoadBlock(dl++, 7, 0, 0, ((2048 + bias[tile]) >> shift[tile]) - 1, 0);
                        gDPSetTextureImage(dl++, 0, 2, 1, batch[i >> 2].image + offset[tile]);
                        gDPLoadSync(dl++);
                        gDPLoadTLUTCmd(dl++, 6, palette[tile]);
                        if (tile != last) {
                            last = tile;
                            gSPTexture(dl++, 65535, 65535, 0, tiles[tile], G_ON);
                        }
                        gSP1Triangle(dl++, i + 2, i, i + 1, 0);
                        gSP1Triangle(dl++, i + 3, i, i + 2, 0);
                    }
                    count = 0;
                    first += 16;
                }
            }
        }
    }
    *pending = count;
    *start = first;
    *buffer = vertices;
    return dl;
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
        /* IDO folds this boundary and finishes the kind store before the loop test. */
        goto advancePoint;
advancePoint:
        p++;
    }
}

#undef POINT_HIGH_16

typedef struct {
    u16 w, h;
    s16 x, y, z, endX, endY, endZ;
} SkyFace13D350;

extern SkyFace13D350 D_800A2DA0[];
extern Mtx D_80089470;
extern u16 D_800891EC, D_800891F0, D_800891F8, D_800891FC;
extern u32 D_800891F4;
typedef union {
    u16 packed;
    u8 bytes[2];
} SkyPair;
typedef union {
    u32 packed;
    s16 halves[2];
} SkyOffsets;
extern u8 D_800BE9C0;
extern Mtx *D_800DBEB0;
extern Vtx *D_800DBE88[][2];
#define VIEW D_800BE628[D_80082FA4]
#define SKY_CMD(x, y)                                                                                  \
    {                                                                                                  \
        Gfx *g = dl++;                                                                                 \
        g->words.w0 = (x);                                                                             \
        g->words.w1 = (y);                                                                             \
    }
/* Dispatch visible sky faces, then flush the remaining quads. */
Gfx *func_15111AF4(Gfx *dl, f32 x, f32 y, f32 z, f32 pitch, f32 yaw, f32 roll, s32 limit) {
    s32 face, end, mode, index, i, tile;
    s32 *textures;
    f32 rotation[4][4], combined[4][4];
    Vtx *vertices;
    s32 count, first;
    SkyBatch13D350 batch[4];
    SkyFace13D350 *faceInfo;
    s32 last;
    f32 halfFov;
    u8 rgb[3];
    SkyPair loadBias;
    SkyPair loadShift;
    SkyOffsets paletteOffsets;
    SkyPair paletteSizes;
    SkyPair tiles;

    loadBias.packed = D_800891EC;
    loadShift.packed = D_800891F0;
    paletteOffsets.packed = D_800891F4;
    paletteSizes.packed = D_800891F8;
    tiles.packed = D_800891FC;
    gSPTexture(dl++, 65535, 65535, 0, 0, G_ON);
    dl = (Gfx *)func_1501A490(dl, D_80082FA6, 0, 0, 0, 0);
    dl = func_1501A680(dl);
    if (D_80082FA0 != 1)
        halfFov = 80.0f;
    else
        halfFov = 95.0f;
    if (D_800BE9F0 == 65) {
        yaw -= 119.0f;
        if (yaw < 0)
            yaw += 360.0f;
    } else if (D_800BE9F0 == 60 ||
               (D_800BE9F0 == 19 && D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1))) {
        dl = func_15110544(dl, VIEW.left, VIEW.top, VIEW.right - 1.0f, VIEW.bottom, 0, 0, 0);
    }
    rgb[0] = D_800B0DF0[5];
    rgb[1] = D_800B0DF0[6];
    rgb[2] = D_800B0DF0[7];
    gDPPipeSync(dl++);
    if (rgb[0] + rgb[1] + rgb[2] == 765) {
        SKY_CMD(0xfcffffff, 0xfffcf279);
    } else {
        gDPSetEnvColor(dl++, rgb[0], rgb[1], rgb[2], 255);
        SKY_CMD(0xfc129a25, 0xff37ffff);
    }
    SKY_CMD(0xef08ac0f, 0x0f0a4004);
    SKY_CMD(0xf5500000, 0x07000000);
    SKY_CMD(0xf5481000, 0x00080200);
    SKY_CMD(0xf2000000, 0x000f407c);
    SKY_CMD(0xf5400800, 0x01080200);
    SKY_CMD(0xf2000000, 0x010f407c);
    SKY_CMD(0xf5000100, 0x06000000);
    func_151102CC(rotation, pitch, yaw, roll);
    func_150A7A48(rotation, VIEW.mtx, combined);
    guMtxF2L(combined, &D_800DBEB0[D_80082FA4 * 2 + D_800BE9C0]);
    gSPMatrix(dl++, &D_800DBEB0[D_80082FA4 * 2 + D_800BE9C0],
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(dl++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(dl++, VIEW.perspNorm);
    textures = D_800891BC[D_800B0DF0[9]];
    vertices = D_800DBE88[D_80082FA4][D_800BE9C0];
    count = 0;
    first = 0;
    last = -1;
    if (limit < 0)
        limit = 0;
    if (D_800BE9F0 == 12)
        end = 6;
    else
        end = 5;
    mode = D_800BE9F0 != 25 ? 0 : 4;
    for (face = mode; face < end; face++) {
        switch (face) {
        case 0:
            if (yaw <= 180 && yaw > halfFov)
                continue;
            if (yaw > 180 && yaw < 360 - halfFov)
                continue;
            break;
        case 1:
            if (yaw > 270 + halfFov || yaw < 270 - halfFov)
                continue;
            break;
        case 2:
            if (yaw > 180 + halfFov || yaw < 180 - halfFov)
                continue;
            break;
        case 3:
            if (yaw > 90 + halfFov || yaw < 90 - halfFov)
                continue;
            break;
        case 4:
            if (pitch > -90 + halfFov || pitch < -90 - halfFov)
                continue;
            break;
        case 5:
            if (pitch > 90 + halfFov || pitch < 90 - halfFov)
                continue;
            if (limit < 300)
                continue;
            break;
        }
        faceInfo = &D_800A2DA0[face];
        if (faceInfo->endX == faceInfo->x)
            mode = 'x';
        else if (faceInfo->endY == faceInfo->y)
            mode = 'y';
        else
            mode = 'z';
        if (face == 5)
            index = 0;
        else
            index = face;
        dl = func_15110CFC(dl, &vertices, textures[index], 0, 2, faceInfo->w, faceInfo->h, 60, 30,
                           (f32)faceInfo->x, (f32)faceInfo->y, (f32)faceInfo->z, mode, rotation, limit,
                           &count, &first, batch, &last, loadBias.bytes, loadShift.bytes,
                           paletteOffsets.halves, paletteSizes.bytes, tiles.bytes, index);
    }
    if (count) {
        gSPVertex(dl++, vertices + first, count, 0);
        for (i = 0; i < count; i += 4) {
            tile = batch[i >> 2].tile;
            gDPPipeSync(dl++);
            gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, batch[i >> 2].image);
            gDPLoadBlock(dl++, 7, 0, 0, 2047, 0);
            gDPSetTextureImage(dl++, 0, 2, 1, batch[i >> 2].image + paletteOffsets.halves[tile]);
            gDPLoadSync(dl++);
            gDPLoadTLUTCmd(dl++, 6, paletteSizes.bytes[tile]);
            if (tile != last) {
                last = tile;
                gSPTexture(dl++, 65535, 65535, 0, tiles.bytes[tile], G_ON);
            }
            gSP1Triangle(dl++, i + 2, i, i + 1, 0);
            gSP1Triangle(dl++, i + 3, i, i + 2, 0);
        }
    }
    return dl;
}
#undef SKY_CMD
#undef VIEW

f32 fabsf(f32);
#pragma intrinsic (fabsf)
typedef struct {
    f32 trackingRate, returnRate, maxStep;
    f32 maxYaw, minYaw, yawMargin;
    f32 maxPitch, minPitch, pitchMargin;
    f32 homeYaw, homePitch, range;
    u16 sound, delay;
} TrackingLimits;

typedef struct {
    f32 pitch, yaw;
    u8 pad08[8];
    s16 x, y, z;
    u8 pad16[0x26];
    TrackingLimits *limits;
} TrackingNode;

extern u8 D_800CC2D0[];
extern f32 D_800DBEC0, D_800A2F50, D_800A2F54;
extern s16 D_80089234;
f32 func_150484A0(f32, f32);
f32 func_15048A70(f32, f32);
u16 func_10010F30(s32, u16, u8, s16, u8);

#define TRACK_WRAP(a) if ((a) < 0.0f) (a) += 360.0f; else if ((a) >= 360.0f) (a) -= 360.0f

/* Track the elevated player position within the configured yaw and pitch limits.
 * The distance attenuates the sound eligibility check, not the submitted volume. */
void func_15112520(TrackingNode *node) {
    f32 dx, dy, dz;
    f32 yaw, pitch;
    f32 delta, absolute, rate;
    TrackingLimits *p = node->limits;

    s32 timer;

    dx = *(f32 *)(D_800CC2D0 + 20) - node->x;
    dy = *(f32 *)(D_800CC2D0 + 24) + 65.0f - node->y;
    dz = *(f32 *)(D_800CC2D0 + 28) - node->z;

    D_800DBEC0 = dx*dx + dy*dy + dz*dz;
    if (D_800DBEC0 > p->range * p->range) {
        yaw = p->homeYaw;
        pitch = p->homePitch;
        if (pitch < 0.0f) pitch += 360.0f;
        rate = p->returnRate;
    } else {
        yaw = func_150484A0(dx, dz);
        pitch = func_150484A0(dy, sqrtf(dx*dx+dz*dz));
        yaw *= D_800A2F50;
        pitch *= D_800A2F50;
        TRACK_WRAP(pitch);
        TRACK_WRAP(yaw);
        delta = func_15048A70(p->homeYaw, yaw);
        if (pitch > 180.0f) pitch -= 360.0f;
        if (delta > p->maxYaw + p->yawMargin || delta < p->minYaw - p->yawMargin) {
            yaw = p->homeYaw;
            pitch = p->homePitch;
            rate = p->returnRate;
        } else {
            rate = p->trackingRate;
            delta = delta < p->minYaw ? p->minYaw : (delta > p->maxYaw ? p->maxYaw : delta);
            yaw = p->homeYaw + delta;
            TRACK_WRAP(yaw);
            if (pitch > p->maxPitch + p->pitchMargin || pitch < p->minPitch - p->pitchMargin) {
                pitch = 0.0f;
            } else {
                pitch = pitch < p->minPitch ? p->minPitch : (pitch > p->maxPitch ? p->maxPitch : pitch);
            }
        }
        if (pitch < 0.0f) pitch += 360.0f;
    }
    delta = func_15048A70(node->yaw, yaw);
    absolute = fabsf(delta);
    if (absolute > p->maxStep) delta = (delta < 0.0f ? -1.0f : 1.0f) * p->maxStep;
    node->yaw += delta * rate;
    timer = D_80089234;
    if (timer == 0 && absolute > 4.0f) D_80089234 = timer = -1;
    TRACK_WRAP(node->yaw);
    delta = func_15048A70(node->pitch, 360.0f - pitch);
    node->pitch += delta * rate;
    timer = D_80089234;
    if (timer == 0 && fabsf(delta) > 4.0f) timer = -1;
    TRACK_WRAP(node->pitch);
    if (timer == -1 && p->delay != 0) {
        D_80089234 = p->delay;
        if((s32)(32000.0f - D_800DBEC0 * D_800A2F54)>0) func_10010F30(p->sound, 32000, 64, 0, 0);
    } else {
        D_80089234 = timer;
        if (timer > 0) D_80089234 = timer - 1;
    }
}
#undef TRACK_WRAP

typedef struct {
    u8 pad[980];
    u8 *actor;
    u8 tail[1480];
} VisibilityPlayer;
typedef struct {
    u8 pad[16];
    s16 x, y, z;
    u8 pad22[2];
    f32 height;
    u8 pad28[51];
    u8 flags;
    u16 radius, depth;
    u8 pad84[24];
    u16 mask;
    u8 mode, views, group;
    u8 pad113[23];
    u16 fadeThreshold;
    u8 active, alpha[4], pad143;
    u16 limit;
    u8 pad146[6], node[8];
} VisibilityRecord;
typedef struct {
    u16 actor_index, parameter;
} ViewDrawItem151135C4;
extern s32 D_80082FA0, D_800DBEF0, D_800BE9E4;
#define VIS_RECORDS ((VisibilityRecord *)D_800DBEF4)
extern Record13D350 *D_800BE628;

extern u16 D_800DBEE8[];
extern u8 D_800C3658, D_800D9C10[];
extern f32 D_800D9B1C;
extern ViewDrawItem151135C4 **D_80089240[];
s32 func_150859AC(s16, s16);
s32 func_15022B08(s32, s32);
s32 func_1503F800(void *, s16, s16, s32, s32);
s32 func_150A6360(Record13D350 *, void *, f32, f32, f32, f32, f32, f32);
void func_15112A80(s32 mode) {
    /* Retail reuses this scratch space. A skipped member of a visible group
     * keeps the prior slot contents. Only tested records write distances. */
    s32 distances[20];
    s32 index, visibleMask, last, first;
    VisibilityRecord *record;
    s32 view, limit, fade;
    Record13D350 *camera;
    s32 alphaStep;
    s32 offset;
    for (view = 0; view <= D_80082FA0; view++) {
        camera = &D_800BE628[view];
        if (!func_150859AC(view, 0)) {
            continue;
        }
        D_800DBEE8[view] = 0;
        for (index = 0; index < D_800DBEF0;) {
            /* The high nibble counts the records following the group leader. */
            offset = VIS_RECORDS[index].group;
            visibleMask = 0;
            first = index;
            last = index;
            last += offset >> 4;
            for (; index <= last; index++) {
                offset = index - first;
                record = index + VIS_RECORDS;
                record->views &= ~(1 << view);
                if (record->mode == 1 || record->group & 8 || !(record->flags & 1) || !record->active) {
                    continue;
                }
                /* Recheck the mode after the first visibility callback. */
                if (!(&D_800C3658)[mode] && (&D_800C35EA)[mode] == 1 && !func_15022B08(index, mode)) {
                    continue;
                }
                if (((&D_800C35EA)[mode] != 1 || !func_15022B08(index, mode)) && (record->mask & 256) &&
                    func_1503F800(record->node, record->x, record->z, view, 0)) {
                    continue;
                }
                if (((VisibilityPlayer *)D_800DBFF0)[view].actor[407]) {
                    limit = D_800D9B1C;
                } else if (record->limit == 0) {
                    limit = D_800D9B1C;
                } else if (record->limit == 1) {
                    limit = 40000;
                } else {
                    limit = record->limit;
                }
                distances[offset] =
                    func_150A6360(camera, D_800D9C10 + view * 64, record->x, record->y + record->height,
                                  record->z, record->radius, record->depth, limit);
                if (distances[offset] < 0) {
                    distances[offset] = -distances[offset];
                }
                if (!distances[offset]) {
                    record->alpha[view] = 0;
                    continue;
                }
                if (distances[offset] > limit) {
                    record->alpha[view] = 0;
                    continue;
                }
                if (distances[offset] < limit - 200) {
                    alphaStep = D_800BE9E4 * 10;
                    if (record->fadeThreshold) {
                        if (distances[offset] < record->fadeThreshold) {
                            if (record->alpha[view] > alphaStep) {
                                record->alpha[view] -= alphaStep;
                            } else {
                                record->alpha[view] = 0;
                            }
                        } else {
                            if (record->alpha[view] < 255 - alphaStep) {
                                record->alpha[view] += alphaStep;
                            } else {
                                record->alpha[view] = 255;
                            }
                        }
                        if (!record->alpha[view]) {
                            continue;
                        }
                    } else {
                        record->alpha[view] = 255;
                        /* Keep the mask reload after the opaque alpha store. */
                        goto alphaStored;
alphaStored:
                        ;
                    }
                } else {
                    fade = (limit - distances[offset]) * 255 / 200;
                    if (fade > 255) {
                        fade = 255;
                    }
                    record->alpha[view] = fade;
                }
                visibleMask |= 1 << view;
            }
            /* One visible member submits the whole group in source order. */
            if (visibleMask) {
                for (index = first; index <= last; index++) {
                    offset = index - first;
                    VIS_RECORDS[index].views |= 1 << view;
                    (*D_80089240[view])[D_800DBEE8[view]].actor_index = index;
                    (*D_80089240[view])[D_800DBEE8[view]].parameter = distances[offset];
                    D_800DBEE8[view]++;
                }
            }
        }
    }
}
#undef VIS_RECORDS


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
Gfx *func_151137D4(Gfx *, u8 *, Mtx *, s32, s32, s32);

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
    for (index = 0; index < D_800DBEE8[view]; index++) {
        next = func_151137D4(gfx,
            D_800DBEF4 + VIEW_DRAW_ITEM_151135C4(view, index * 4)->actor_index * 0xA0,
            *D_80089250[D_800BE9C0] + VIEW_DRAW_ITEM_151135C4(view, index * 4)->actor_index,
            view, VIEW_DRAW_ITEM_151135C4(view, index * 4)->parameter, flags);
        gfx = next;
    }
    gSPMatrix(gfx++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gfx++, G_LOD | G_CULL_FRONT | 0x00400000);
    gSPSetGeometryMode(gfx++, G_LIGHTING);
    return gfx;
}
#undef VIEW_DRAW_ITEM_151135C4

extern Gfx D_80083D40[], D_80083EC0[];
extern u8 D_800D9C10[];
extern Gfx *D_800BE9C8[];
extern s32 D_800BEBA4;
Gfx *func_1511FC2C(Gfx *, f32, f32, f32, f32, s32);
Gfx *func_1511FC44(Gfx *, f32, f32, f32, s32);
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);
Gfx *func_1510D8C0(Gfx *, u8 *);
Gfx *func_150CF5E8(Gfx *);
Gfx *func_150A50C0(Gfx *, Gfx *, u8 *, s32, s32, u32);

/* Draw one actor in its selected opacity pass. Roll the cursor back on overflow. */
Gfx *func_151137D4(Gfx *gfx, u8 *actor, Mtx *matrix, s32 view, s32 parameter, s32 pass) {
    s32 alpha;
    Gfx *start;
    Gfx *command;

    start = gfx;
    if (*(actor + view + 0x8B) == 255 && actor[0x8A] == 255) {
        alpha = 255;
    } else {
        alpha = actor[0x8A] * *(actor + view + 0x8B) / 255;
        if (!alpha) return gfx;
    }
    if (alpha == 255) {
        if (pass == (actor[0x4F] & 0x10)) return gfx;
    } else if (pass) {
        return gfx;
    }
    if (*(u16 *)(actor + 0x6C)) {
        if (*(u16 *)(actor + 0x6C) & 1) {
            gfx = func_1511FC2C(gfx, *(s16 *)(actor + 0x10),
                *(f32 *)(actor + 0x18) + *(s16 *)(actor + 0x12),
                *(s16 *)(actor + 0x14), *(f32 *)(actor + 4), view);
        } else if (*(u16 *)(actor + 0x6C) & 0x10) {
            gfx = func_1511FC2C(gfx, *(s16 *)(actor + 0x10),
                *(f32 *)(actor + 0x18) + *(s16 *)(actor + 0x12),
                *(s16 *)(actor + 0x14), *(s32 *)(actor + 0x7C), view);
        } else if (*(u16 *)(actor + 0x6C) & 0x20) {
            gfx = func_1511FC44(gfx, *(s16 *)(actor + 0x10),
                *(f32 *)(actor + 0x18) + *(s16 *)(actor + 0x12),
                *(s16 *)(actor + 0x14), view);
        }
    }

    gDPPipeSync(gfx++);
    if (alpha < 255) {
        gSPSegment(gfx++, 8, D_80083D40);
    } else {
        gSPSegment(gfx++, 8, D_80083EC0);
    }
    if ((actor[0x4F] & 2) == 2) {
        gSPSetGeometryMode(gfx++, 0x00400000);
    } else {
        gSPClearGeometryMode(gfx++, 0x00400000);
    }
    gSPSetGeometryMode(gfx++, G_LIGHTING);
    gfx = func_1510CDB8(gfx, 255, alpha, view);
    gfx = func_1510D8C0(gfx, actor);
    if (!pass) {
        gSPSetGeometryMode(gfx++, G_LOD | G_FOG);
    }
    gSPSegment(gfx++, 1, ((Vtx **)(actor + 0x20))[D_800BE9C0]);
    gSPMatrix(gfx++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gfx++, G_TEXTURE_GEN_LINEAR);
    if (*(u16 *)(actor + 0x6C) & 0x200) gfx = func_150CF5E8(gfx);
    if ((actor[0x70] & 2) == 2) {
        gfx = func_150A50C0(*(Gfx **)(actor + 0x1C), gfx, D_800D9C10 + view * 64,
                             0, 0, (u32)((Vtx **)(actor + 0x20))[D_800BE9C0] - 0x01000000);
    } else {
        gSPDisplayList(gfx++, *(Gfx **)(actor + 0x1C));
    }

    /* Keep each command on one IDO source line and reuse the packet temporary. */
#define EMIT_DRAW_COMMAND(opcode) \
    do { \
        command = gfx++; \
        command->words.w0 = (opcode); \
        command->words.w1 = 0; \
    } while (0)
    EMIT_DRAW_COMMAND(_SHIFTL(G_GEOMETRYMODE, 24, 8) | _SHIFTL(~(u32)(G_LOD | G_FOG), 0, 24));
    EMIT_DRAW_COMMAND(_SHIFTL(G_RDPPIPESYNC, 24, 8));
#undef EMIT_DRAW_COMMAND

    {
        s32 overflow = (D_800BEBA4 < gfx - D_800BE9C8[D_800BE9C0]) ? 1 : 0;
        if (overflow) return start;
    }
    return gfx;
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
            record = offset + D_800DBEF4;
            blocked = 0;
            for (player = 0; player < D_80082FA0; player++) {
                if (func_150859AC((s16)player, 0) != 0 && (record + player)[0x8B] == 0) {
                    blocked = 1;
                    break;
                }
            }
            /* Keep the eligibility decision separate so IDO shares the false path. */
            do {
                if ((record[0x70] & 8) || record[0x4C] == 0 ||
                    (record[0x4F] & 0x10) == 0x10 || blocked ||
                    (D_800C3658 == 0 && D_800C35EA == 1 && func_15022B08(index, 0) == 0) ||
                    !(record[0x4F] & 1)) {
                    enabled = 0;
                } else {
                    enabled = 1;
                }
            } while (0);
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
    s32 packed;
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
                /* Start the actor scan after testing the live record mask. */
                goto scanActors;
scanActors:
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
    if (actor == NULL || index >= D_800DBEF0) {
        return;
    }
    func_15114348(index, actor + 0x14, actor + 0x18, actor + 0x1C);
    *(u16 *)(actor + 0x76) = (u32)(*(f32 *)((u32)D_800DBEF4 + (u32)index * 0xA0 + 0x64) *
        D_800A2F60 + *(u16 *)(actor + 0x76));
    if (actor[0x137] != 0 && (u32)index + 1 == D_800CBDA0[(s32)((u32)actor - (u32)D_800CC2D0) / 0x32C]) {
        *(u16 *)(actor + 0x7A) = *(u16 *)(actor + 0x76);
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
    /* The N64 table uses 0xA0-byte records with a child pointer at 0x94. */
    typedef struct {
        u8 pad00[0x6E];
        u8 marker;
        u8 flags6F;
        u8 flags;
        u8 pad71[0x23];
        struct102 *child;
        u8 pad98[8];
    } ReleaseRecord;

    u32 boundary;

    if (index < (u32)D_800DBEF0) {
        if (((ReleaseRecord *)D_800DBEF4)[index].child != NULL) {
            func_1516972C(((ReleaseRecord *)D_800DBEF4)[index].child);
            /* The release helper may replace the table. */
            ((ReleaseRecord *)D_800DBEF4)[index].child = NULL;
        }
        ((ReleaseRecord *)D_800DBEF4)[index].flags |= 8;
        ((ReleaseRecord *)D_800DBEF4)[index].marker = 1;
    }

    /* Reuse index for the last slot. Test the count before indexing an empty table. */
    boundary = (u32)D_800DBEF0 - D_800DBF98;
    index = (u32)D_800DBEF0 - 1;
    while ((u32)D_800DBEF0 != 0 && (((ReleaseRecord *)D_800DBEF4)[index].flags & 8)) {
        if (index >= boundary && D_800DBF98 != 0) D_800DBF98--;
        else boundary--;
        D_800DBEF0 = (s32)((u32)D_800DBEF0 - 1);
        index--;
    }
}

typedef struct {
    u8 pad00[0x10];
    s16 x, y, z;
    u8 pad16[0x5E];
    u16 sound;
} SoundPositionSource;

typedef struct {
    u8 pad00[2];
    s16 x, y, z;
    u8 pad08[0x10];
    SoundPositionSource *source;
    s32 initialized;
} SoundPositionState;

/* Copy the source coordinates on the first update or nonzero volume. */
s32 func_15114CC4(SoundPositionState *state, s32 *callbackValue, s32 *volume,
                  s32 *pan, s32 *cents, s32 *fx, u16 *soundId) {
    s32 remove = 1;
    SoundPositionSource *source = state->source;

    if (source != NULL && (*volume || !state->initialized)) {
        state->initialized = 1;
        state->x = source->x;
        state->y = source->y;
        state->z = source->z;
        return 0;
    }
    return remove;
}

s32 func_1001147C(u16);
void func_100111C8(u16);
void func_1001123C(u16);
u16 func_10010E78(u16, s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);

#define SOUND_SOURCE ((SoundPositionSource *)source)
/* Stop, replace or start a positional sound on this source. */
void func_15114D24(void *source, s32 soundId, s32 volume, s16 pitch, s16 range, s32 flags) {
    u16 handle;

    if ((flags & 1) && SOUND_SOURCE->sound && func_1001147C(SOUND_SOURCE->sound) == soundId) {
        return;
    }
    if (soundId == -1) {
        if (SOUND_SOURCE->sound) {
            func_100111C8(SOUND_SOURCE->sound);
            SOUND_SOURCE->sound = 0;
        }
        return;
    }

    handle = (flags & 8) ? 0 : SOUND_SOURCE->sound;
    if (flags & 4) {
        func_10010E78(handle, soundId, volume, 0, 0, -1,
                                    SOUND_SOURCE->x, SOUND_SOURCE->y, SOUND_SOURCE->z, pitch, range);
        if (!(flags & 8)) {
            SOUND_SOURCE->sound = 0;
        }
    } else if (flags & 2) {
        if (handle) {
            func_1001123C(handle);
            handle = 0;
        }
        SOUND_SOURCE->sound = func_10010E78(handle, soundId, volume, 0, 0, -1,
                                    SOUND_SOURCE->x, SOUND_SOURCE->y, SOUND_SOURCE->z, pitch, range);
    } else {
        if (handle) {
            func_1001123C(handle);
        }
        SOUND_SOURCE->sound = func_1000FA64(soundId,
                                      SOUND_SOURCE->x, SOUND_SOURCE->y, SOUND_SOURCE->z, volume, range, pitch,
                                      (s32)func_15114CC4, source, 0, 0, 0);
    }
}
#undef SOUND_SOURCE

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
    u32 *entries, x, y, z;
    if (D_800BE9F0 == 0x12 || D_800BE9F0 == 0x36 || D_800BE9F0 == 0x13) {
        lists = D_800DBDD8;
        /* IDO schedules the count base last when paired with the loop header. */
        counts = D_800DBE18; do {
            count = *counts;
            entries = *lists;
            for (index = 0; index < count; index++) {
                x = entries[index * 3U];
                if ((x & 0xF0000000) != 0x80000000 ||
                    ((y = entries[index * 3U + 1]) & 0xF0000000) != 0x80000000 ||
                    ((z = entries[index * 3U + 2]) & 0xF0000000) != 0x80000000 ||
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
