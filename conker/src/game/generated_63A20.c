#include <ultra64.h>

extern u8 D_800CC2D0[];
/* Guest bases are four bytes apart. Slot zero is the caller's normal path. */
extern Vtx *D_800C3FC0[];
extern s16 D_800C3FC4[][3];
extern f32 D_80097D80; /* Default midpoint weight, 0.7f. */

void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Place vertex zero at the animation anchor or approach the transformed
 * midpoint of vertices 2 and 3. The next frame starts from signed halfwords. */
void func_15036570(s32 slot, f32 anchor[4][4], f32 midpoint[4][4]) {
    f32 x, y, z;
    f32 targetX, targetY, targetZ;
    Vtx *vertices;
    u8 *actor;
    s32 animation;
    f32 frame;
    s16 *previous;
    f32 weight;
    f32 delta;

    vertices = D_800C3FC0[slot];
    actor = D_800CC2D0 + (u32)slot * 0x32C;
    animation = *(u16 *)(actor + 0x84);
    frame = *(f32 *)(*(u8 **)(actor + 0x2D0) + 8);
    if (animation == 0x3E || animation == 0x41 ||
        (animation == 0x138 && frame >= 36.0f) ||
        ((animation == 0x3D || animation == 0xD9) && frame > 21.0f)) {
        func_150A7960(anchor, -7.0f, -17.0f, -7.0f, &x, &y, &z);
        /* Keep the guest byte address calculation for the packed XYZ history. */
        previous = (s16 *)((u32)D_800C3FC4 + (u32)slot * sizeof(D_800C3FC4[0]));
        previous[0] = (s32)x;
        previous[1] = (s32)y;
        previous[2] = (s32)z;
    } else {
        if (((animation == 0x3D || animation == 0xD9) && frame > 7.0f) ||
            animation == 0x138 || animation == 0x139) {
            weight = 1.0f;
        } else {
            weight = D_80097D80;
        }
        x = (vertices[2].v.ob[0] + vertices[3].v.ob[0]) * 0.5f;
        y = (vertices[2].v.ob[1] + vertices[3].v.ob[1]) * 0.5f;
        z = (vertices[2].v.ob[2] + vertices[3].v.ob[2]) * 0.5f;
        func_150A7960(midpoint, x, y, z, &targetX, &targetY, &targetZ);
        previous = (s16 *)((u32)D_800C3FC4 + (u32)slot * sizeof(D_800C3FC4[0]));
        delta = targetX - previous[0];
        previous[0] = (s32)(delta * weight + previous[0]);
        delta = targetY - previous[1];
        previous[1] = (s32)(delta * weight + previous[1]);
        delta = targetZ - previous[2];
        previous[2] = (s32)(delta * weight + previous[2]);
        /* Write back the rounded-toward-zero coordinates used for history. */
        x = previous[0];
        y = previous[1];
        z = previous[2];
    }
    vertices[0].v.ob[0] = (s32)x;
    vertices[0].v.ob[1] = (s32)y;
    vertices[0].v.ob[2] = (s32)z;
}

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;

extern u8 D_800BE9C0;
extern s32 D_800DCD7C;
extern Mtx D_80089470;
extern Gfx D_80084350[];
extern structC1D70Source D_800903BC;
s32 func_1503195C(u8 *, s32, u32);
Gfx *func_1515E544(Gfx *, s32, u8, u8, u8 *);
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);

#define VERTEX_ACTOR(index) (D_800CC2D0 + (u32)(index) * 0x32C)

/* Draw two triangles with the leading vertex in a separate matrix space. */
Gfx *func_150368C4(Gfx *cursor, s32 slot, s32 view) {
    s32 i;
    u8 *node;
    u8 *colors;
    u8 *matrices;

    if ((*(u8 **)(VERTEX_ACTOR(slot) + 0x31C))[0x75] != 2 &&
        (*(u8 **)(VERTEX_ACTOR(slot) + 0x31C))[0x75] != 0x13) {
        return cursor;
    }
    node = (u8 *)func_1503195C(VERTEX_ACTOR(slot), 8, 0);
    if (node == NULL) {
        return cursor;
    }
    if (slot > 0) {
        return cursor;
    }

    /* Tint all five vertices even if the matrix block is unavailable. */
    colors = ((u8 **)(node + 0x28))[D_800BE9C0] + 0x300;
    for (i = 0; i < 5; i++) {
        D_800C3FC0[slot][i].v.cn[0] = colors[0xC];
        D_800C3FC0[slot][i].v.cn[1] = colors[0xD];
        D_800C3FC0[slot][i].v.cn[2] = colors[0xE];
    }
    matrices = *(u8 **)(VERTEX_ACTOR(slot) + 0x1D4);
    if (matrices == NULL) {
        return cursor;
    }
    func_15036570(slot, (f32 (*)[4])(matrices + 0x240), (f32 (*)[4])(matrices + 0x100));
    gSPDisplayList(cursor++, D_80084350);
    cursor = func_1515E544(cursor, ((s32 *)(VERTEX_ACTOR(slot) + 0x304))[view],
        VERTEX_ACTOR(slot)[0x301], VERTEX_ACTOR(slot)[0x302],
        *(u8 **)(VERTEX_ACTOR(slot) + 0x314) + D_800BE9C0 * 8);
    if ((VERTEX_ACTOR(slot)[0x66] & 0xC) == 0xC) {
        gSPClearGeometryMode(cursor++, G_LIGHTING);
    } else if ((VERTEX_ACTOR(slot)[0x66] & 0xC) != 8 && !(node[4] & 1)) {
        gSPClearGeometryMode(cursor++, G_LIGHTING);
    } else if (D_800DCD7C != 0) {
        gSPSetGeometryMode(cursor++, G_LIGHTING);
    } else {
        gSPClearGeometryMode(cursor++, G_LIGHTING);
    }

    cursor = (Gfx *)func_15094F70((s32)cursor, &D_800903BC, 0, NULL, 0, 0, 0, 2, 3);
    gSPMatrix(cursor++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(cursor++, D_800C3FC0[slot], 1, 0);
    gSPMatrix(cursor++, (f32 (*)[4])(matrices + 0x100), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(cursor++, D_800C3FC0[slot] + 1, 4, 1);
    gSP1Triangle(cursor++, 0, 1, 2, 0);
    gSP1Triangle(cursor++, 0, 3, 4, 0);
    return cursor;
}

#undef VERTEX_ACTOR
