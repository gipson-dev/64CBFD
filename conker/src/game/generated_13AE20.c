#include <ultra64.h>

/* Recovered functions for asm/13AE20.s. */

void *func_15167A68(s32, s32, s32, s32, u8, u8);
/* Allocate two quad-coordinate banks and optional signed-halfword state. */
void *func_1510D970(s32 kind, void *owner, s32 mode, s32 flags, s32 variant) {
    u8 *record;
    s32 bytes = 0x128;
    s32 i;

    if (flags & 1) {
        bytes = 0x13A;
    }
    record = func_15167A68(0x4B, 0, bytes, 1, 0xFF, 1);
    if (record != NULL) {
        /* Each bank contains four vertex flags and texture-coordinate pairs. */
        for (i = 0; i < 2; i++) {
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.tc[0] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.tc[1] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.tc[0] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.tc[1] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.tc[0] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.tc[1] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.tc[0] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.tc[1] = 0x800;
        }
        record[0x120] = kind;
        *(void **)(record + 0x110) = owner;
        record[0x121] = mode;
        record[0x124] = variant;
        if (flags & 1) {
            for (i = 0; i < 9; i++) {
                ((s16 *)(record + 0x128))[i] = 0x7FFF;
            }
        }
    }
    return record;
}

extern u8 D_800BE9C0;
extern s32 D_800BE9E4;
s32 func_150A3FC4(f32, f32, void *, s16 *, f32 *);
void func_1510E7A4(void *, s16 *, f32 *, void *, void *, void *, f32, f32, f32, f32, s32, s32, f32, f32);
s32 func_1510E388(void *, void *, f32 *, f32 *);
f32 func_15048A40(u8);
f32 func_150489B0(u8);
f32 sqrtf(f32);

#define QUAD_FIELD(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define QUAD_VERTEX(n) (((Vtx *)(record + (D_800BE9C0 << 6) + 0x90))[n])

/* Kind 0 uses the actor contact. Kind 1 queries the support under a record.
 * Keep the quad hidden until both opposing vertex pairs are written. */
void func_1510DA84(u8 *record) {
    /* Preserve the retail stack offsets for the coordinate arrays. */
    f32 pad[7];
    f32 axis[2][3];
    f32 length0, length1, scale;
    f32 slopeZ, slopeX;
    f32 original;
    f32 unused[3];
    f32 x, y, z, ground;
    f32 radius;
    void *triangle;
    s16 *vertices;
    u8 angle;
    f32 sine, cosine;

    s32 i;
    u8 *owner;
    s32 opacity;

    record[0x123] = 0;
    switch (record[0x120]) {
    case 0:
        owner = QUAD_FIELD(u8 *, record, 0x110);
        x = QUAD_FIELD(f32, owner, 0x14);
        y = QUAD_FIELD(f32, owner, 0x18);
        z = QUAD_FIELD(f32, owner, 0x1C);
        ground = QUAD_FIELD(f32, owner, 0x180);
        if (owner[4] == 0x25) y = ground;
        triangle = QUAD_FIELD(void *, owner, 0x188);
        vertices = (s16 *)(owner + 0x18C);
        radius = QUAD_FIELD(f32, owner, 0x14C) * QUAD_FIELD(u16, owner, 0x160);
        angle = (QUAD_FIELD(u16, owner, 0x7A) >> 8) + 32;
        break;
    case 1:
        owner = QUAD_FIELD(u8 *, record, 0x110);
        if (owner[0x6E] == 1) return;
        vertices = (s16 *)(QUAD_FIELD(u8 *, owner, 0x94) + 0x128);
        if (!func_150A3FC4(QUAD_FIELD(s16, owner, 0x10), QUAD_FIELD(s16, owner, 0x14), NULL, vertices, &ground)) {
            func_1510E7A4(NULL, vertices, &ground, NULL, NULL, NULL,
                          QUAD_FIELD(s16, owner, 0x10), QUAD_FIELD(s16, owner, 0x12),
                          QUAD_FIELD(s16, owner, 0x14), QUAD_FIELD(s16, owner, 0x12),
                          owner[0x71] + 1, 0, -10000.0f, QUAD_FIELD(s16, owner, 0x12));
        }
        triangle = NULL;
        x = QUAD_FIELD(s16, owner, 0x10);
        y = QUAD_FIELD(s16, owner, 0x12);
        z = QUAD_FIELD(s16, owner, 0x14);
        radius = QUAD_FIELD(f32, owner, 0x2C) * (owner[0x4D] * 4);
        angle = 0;
        break;
    }
    QUAD_FIELD(f32, record, 0x114) = x;
    QUAD_FIELD(f32, record, 0x118) = z;
    QUAD_FIELD(f32, record, 0x11C) = ground;
    if (y < ground) return;
    /* IDO folds this jump and keeps the slope arguments after the height check. */
    goto querySlope;
querySlope:
    if (!func_1510E388(triangle, vertices, &slopeX, &slopeZ)) return;
    i = angle;
    if (radius == 0) radius = 1.0f;
    length1 = (y - ground) + 200.0f;
    if (length1 == 0) length1 = 0.0001f;
    if (length1 > 800.0f) length1 = 800.0f;
    scale = radius / length1;

    if (record[0x124] & 1) {
        opacity = record[0x122];
        if (opacity != 255) {
            opacity += D_800BE9E4 * 5;
            if (opacity > 255) opacity = 255;
        }
    } else {
        opacity = 32000.0f / length1;
        if (opacity > 160) opacity = 160;
    }
    record[0x122] = opacity;

    axis[0][0] = 0.0f;
    axis[0][2] = -100.0f;
    if (i) {
        original = axis[0][0];
        sine = func_15048A40(angle);
        cosine = func_150489B0(angle);
        axis[0][0] = axis[0][2] * sine + axis[0][0] * cosine;
        axis[0][2] = axis[0][2] * cosine - original * sine;
    }
    axis[0][1] = slopeX * axis[0][0] + axis[0][2] * slopeZ;
    axis[1][0] = -100.0f;
    axis[1][2] = 0.0f;
    if (i) {
        original = axis[1][0];
        axis[1][0] = axis[1][2] * sine + axis[1][0] * cosine;
        axis[1][2] = axis[1][2] * cosine - original * sine;
    }
    axis[1][1] = slopeX * axis[1][0] + axis[1][2] * slopeZ;

    /* Limit stretching on steep surfaces before scaling the two axes. */
    length0 = axis[0][0] * axis[0][0] + axis[0][1] * axis[0][1] + axis[0][2] * axis[0][2];
    if (length0 > 100000000.0f) length0 = 100000000.0f;
    if (length0 < 10000.0f) length0 = 10000.0f;
    length0 = sqrtf(length0);
    length1 = axis[1][0] * axis[1][0] + axis[1][1] * axis[1][1] + axis[1][2] * axis[1][2];
    if (length1 > 100000000.0f) length1 = 100000000.0f;
    if (length1 < 10000.0f) length1 = 10000.0f;
    length1 = sqrtf(length1);
    for (i = 0; i < 3; i++) {
        axis[0][i] = axis[0][i] * 100.0f * scale / length0;
        axis[1][i] = axis[1][i] * 100.0f * scale / length1;
        QUAD_VERTEX(0).v.ob[i] = axis[0][i];
        QUAD_VERTEX(1).v.ob[i] = axis[1][i];
        QUAD_VERTEX(2).v.ob[i] = -axis[0][i];
        QUAD_VERTEX(3).v.ob[i] = -axis[1][i];
    }
    record[0x123] = 1;
}
#undef QUAD_VERTEX
#undef QUAD_FIELD

extern u8 D_800BE9C0;
extern s32 D_800DD1B4;
extern s16 D_800DD1C6;
extern s32 D_80091770[];
void func_150A7D00(volatile s16 *, f32, f32, f32);
u32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_1506196C(u8 *, s32);

/* Draw a double-buffered quad using its resource and cached primitive alpha.
 * Active factory records use kind 0 (actor) or kind 1 (record). */
Gfx *func_1510E120(Gfx *g, void *record, s16 index) {
    s32 opacity;
    s32 alpha;
    if (((u8 *)record)[0x123] != 0) {
        func_150A7D00((volatile s16 *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x10),
                     *(f32 *)(((u8 *)record) + 0x114), *(f32 *)(((u8 *)record) + 0x11C),
                     *(f32 *)(((u8 *)record) + 0x118));
        gSPMatrix(g++, (Mtx *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x10),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (D_800DD1B4 != ((u8 *)record)[0x121]) {
            u32 texture;
            D_800DD1B4 = ((u8 *)record)[0x121];
            texture = func_1510D0EC(D_80091770[((u8 *)record)[0x121]], 0, 0x3E, 0);
            gDPPipeSync(g++);
            gDPSetTextureImage(g++, G_IM_FMT_I, G_IM_SIZ_16b, 1, texture);
            gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 2047, 0);
        }
        gDPPipeSync(g++);
        gSPClearGeometryMode(g++, G_CULL_BOTH);
        opacity = ((u8 *)record)[0x122];
        switch (((u8 *)record)[0x120]) {
        case 0:
            alpha = func_1506196C(*(u8 **)(((u8 *)record) + 0x110), index);
            break;
        case 1: {
            u8 *owner = *(u8 **)(((u8 *)record) + 0x110);
            alpha = (owner[index + 0x8B] * owner[0x8A] + 255) >> 8;
            break;
        }
        }
        alpha = (s32)((u32)opacity * (u32)alpha + 255) >> 8;
        if (alpha != D_800DD1C6) {
            D_800DD1C6 = alpha;
            gDPPipeSync(g++);
            gDPSetPrimColor(g++, 1, 0, 0, 0, 0, alpha);
        }
        gSPVertex(g++, (Vtx *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x90), 4, 0);
        gSP1Triangle(g++, 0, 1, 2, 0);
        gSP1Triangle(g++, 0, 2, 3, 0);
        gDPPipeSync(g++);
    }
    return g;
}


/* Solve two plane slopes from packed vertices or three vertex pointers.
 * Retail tries both edge orders and treats the sixth attempt as failure. */
s32 func_1510E388(void *indirectVertices, void *packedVertices,
                  f32 *first, f32 *second) {
    s16 *a;
    s16 *b;
    s16 *c;
    s32 i = 0;
    s32 j;
    s32 next;
    s32 last;
    s32 accepted;
    f32 x1, y1, z1, x2, y2, z2;
    f32 left, right;
    f32 result;

    if (indirectVertices == NULL && packedVertices == NULL) {
        *second = 0.0f;
        *first = 0.0f;
        return 0;
    }
    do {
        accepted = 1;
        if (i >= 3) j = i - 3; else j = i;
        if (j != 2) next = j + 1; else next = 0;
        if (next != 2) last = next + 1; else last = 0;
        if (packedVertices != NULL) {
            b = (s16 *)((u8 *)packedVertices + next * 6);
            a = (s16 *)((u8 *)packedVertices + j * 6);
            x1 = (s32)b[0] - a[0];
            y1 = (s32)b[1] - a[1];
            z1 = (s32)b[2] - a[2];
            c = (s16 *)((u8 *)packedVertices + last * 6);
            x2 = (s32)c[0] - a[0];
            y2 = (s32)c[1] - a[1];
            z2 = (s32)c[2] - a[2];
        } else {
            s16 **vertices = indirectVertices;
            x1 = (s32)vertices[next][0] - vertices[j][0];
            y1 = (s32)vertices[next][1] - vertices[j][1];
            z1 = (s32)vertices[next][2] - vertices[j][2];
            x2 = (s32)vertices[last][0] - vertices[j][0];
            y2 = (s32)vertices[last][1] - vertices[j][1];
            z2 = (s32)vertices[last][2] - vertices[j][2];
        }
        if (i >= 3) {
            right = x1; x1 = x2; x2 = right;
            right = y1; y1 = y2; y2 = right;
            right = z1; z1 = z2; z2 = right;
        }
        right = x2 * z1;
        left = x1 * z2;
        if (right == left) accepted = 0;
        if (x2 == 0.0f) accepted = 0;
        i++;
        if (i == 6) accepted = 2;
    } while (accepted == 0);
    if (accepted == 2) {
        *first = 0.0f;
        *second = 0.0f;
        return 0;
    }
    result = (x2 * y1 - x1 * y2) / (right - left);
    *second = result;
    *first = (y2 - result * z2) / x2;
    return 1;
}

/* Note 317: guarded expansion preserves the retail display-list cursor lifetime. */
Gfx *func_1510E634(Gfx *commands, s32 unused1, s32 unused2) {
    extern u8 D_80089470[];
    gSPMatrix(commands++, (Mtx *)D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return commands;
}
