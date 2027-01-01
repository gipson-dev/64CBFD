#include <ultra64.h>
#include "structs.h"

/* Animated quad records and remaining functions from asm/19F150.s. */

typedef struct {
    u8 opaque0[0x10];
    Vtx vertices[4];
    s16 lifetime;
    s16 frame;
    s16 frameStep;
    u16 color;
    u8 imageIndex;
    u8 flags;
    u8 opaque5A[6];
} QuadEffect19F150;

void *func_15167A68(s32, s32, s32, s32, u8, u8);

/* Allocate an animated quad and initialize its metadata and vertex flags. */
void *func_15171CA0(s16 lifetime, u16 color, u8 imageIndex, s32 flags,
                    s32 frameStep, s32 alternate, u8 slot, s32 context) {
    QuadEffect19F150 *record;

    record = func_15167A68(alternate == 0 ? 0xF : 0x43, context,
                          sizeof(QuadEffect19F150), 1, slot, 1);
    if (record == NULL) {
        return NULL;
    }
    record->lifetime = lifetime;
    record->frame = 0;
    record->frameStep = frameStep;
    record->color = color;
    record->imageIndex = imageIndex;
    record->flags = flags;
    record->vertices[0].v.flag = 0;
    record->vertices[1].v.flag = 0;
    record->vertices[2].v.flag = 0;
    record->vertices[3].v.flag = 0;
    return record;
}

extern u8 *D_8008CA4C[];
s32 func_15172B20(Vtx *, f32, f32, f32, f32, s32, s32, u8);
void func_1516972C(struct102 *);

/* Create an animated quad and place it on the ground or in the XZ plane. */
void func_15171D4C(f32 x, f32 y, f32 z, s16 lifetime, u16 color,
                   u8 imageIndex, f32 angle, s32 radius, s32 scale,
                   s32 flags, s32 frameStep, s32 alternate, u8 slot,
                   s32 context) {
    QuadEffect19F150 *record;
    f32 extent;
    s32 scaleValue;
    u32 width;

    record = func_15171CA0(lifetime, color, imageIndex, flags,
                          frameStep, alternate, slot, context);
    if (record != NULL) {
        scaleValue = scale;
        if ((flags & 2) == 0) {
            if (func_15172B20(record->vertices, x, y, z, angle, radius, scaleValue,
                             *(u16 *)(D_8008CA4C[record->imageIndex] + 6)) == 0) {
                func_1516972C((struct102 *)record);
            }
        } else {
            extent = (f32)scaleValue;
            record->vertices[0].v.ob[1] = record->vertices[1].v.ob[1] =
                record->vertices[2].v.ob[1] = record->vertices[3].v.ob[1] = (s32)y;
            record->vertices[0].v.ob[0] = record->vertices[3].v.ob[0] = (s32)(x - extent);
            record->vertices[3].v.tc[0] = 0x2000;
            record->vertices[1].v.ob[0] = record->vertices[2].v.ob[0] = (s32)(extent + x);
            record->vertices[0].v.tc[0] = record->vertices[3].v.tc[0];
            record->vertices[0].v.ob[2] = record->vertices[1].v.ob[2] = (s32)(z - extent);
            record->vertices[2].v.ob[2] = record->vertices[3].v.ob[2] = (s32)(extent + z);
            width = *(u16 *)(D_8008CA4C[imageIndex] + 6);
            record->vertices[1].v.tc[1] = 0x2000;
            record->vertices[1].v.tc[0] = record->vertices[2].v.tc[0] =
                (width + 0x100) << 5;
            record->vertices[0].v.tc[1] = record->vertices[1].v.tc[1];
            record->vertices[2].v.tc[1] = record->vertices[3].v.tc[1] =
                (*(u16 *)(D_8008CA4C[imageIndex] + 8) + 0x100) << 5;
        }
    }
}

extern s32 D_800BE9E4;
extern u8 *D_8008CA4C[];
s32 func_151725FC(Vtx *, void *, f32, f32, f32, f32, s32, u8);
void func_1516972C(struct102 *);

/* Allocate an animated quad, build its vertices, and release it if geometry setup fails. */
void func_15171F04(f32 x, f32 y, f32 z, void *indirectVertices,
                   s16 lifetime, u16 color, u8 imageIndex, s32 scale,
                   s32 flags, s32 frameStep, s32 alternate, u8 slot, s32 context) {
    QuadEffect19F150 *record;

    record = func_15171CA0(lifetime, color, imageIndex, flags,
                          frameStep, alternate, slot, context);
    if (record != NULL) {
        if (func_151725FC(record->vertices, indirectVertices, x, y, z, 0.0f,
                         scale, *(u16 *)(D_8008CA4C[record->imageIndex] + 6)) == 0) {
            func_1516972C((struct102 *)record);
        }
    }
}

/* Advance an animated quad's lifetime and 8.8 fixed-point image frame. */
void func_15171FC0(QuadEffect19F150 *record) {
    s32 frameCount;

    if (record->lifetime < -1) {
        record->lifetime++;
        if (record->lifetime == -1) {
            func_1516972C((struct102 *)record);
        }
    } else if (record->lifetime == 0) {
        record->lifetime = -3;
    } else if (record->lifetime != -1) {
        if ((record->flags & 4) == 0) {
            if (record->lifetime > D_800BE9E4) {
                record->lifetime = (s32)((u32)record->lifetime -
                                         (u32)D_800BE9E4);
            } else {
                record->lifetime = 0;
            }
        }
        record->frame += record->frameStep;
        frameCount = D_8008CA4C[record->imageIndex][4];
        if (record->frame / 256 >= frameCount) {
            if (record->flags & 4) {
                record->lifetime = -3;
            } else {
                record->frame = (frameCount << 8) - 256;
            }
        }
    }
}

extern u32 D_800DD1B4, D_800D2C9C;
extern s32 D_800DD1B8;
extern s16 D_800DD1BC, D_800DD1C0, D_800DD1C2, D_800DD1C4, D_800DD1C6;
s32 func_15094F70(s32, u8 *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Draw a live animated quad, retaining texture, render mode and tint across draws. */
Gfx *func_151720C4(Gfx *dl, QuadEffect19F150 *record, s32 context) {
    s32 red, green, blue, alpha, next;
    s32 mode, combine;
    s32 other;
    u32 bits;

    u32 scratch[5];
    u32 image;
    s32 frame;
    s32 sync;
    u8 *descriptor;
    /* On a hit, IDO reloads the two words from the previous use of
     * this guest frame. Native replay supplies them explicitly below. */
    volatile u32 cycle, render;

    sync = 1;
    if (record->lifetime >= 2) {
        descriptor = D_8008CA4C[record->imageIndex];
        frame = record->frame >> 8;
        image = *(u32 *)descriptor;
        if (*(u32 *)descriptor >= 0x10000000) {
            image = ((u32 *)*(u32 *)descriptor)[frame];
            frame = 0;
        }
        if (image != D_800DD1B4 || frame != D_800DD1B8) {
            dl = (Gfx *)func_15094F70((s32)dl, descriptor, record->frame, (u8 *)scratch, 0, 0, 0, 2, 3);
            D_800DD1B4 = image;
            D_800DD1B8 = frame;
        }
        mode = D_800DD1BC & 15;
        combine = D_800DD1BC & 0xF0;
        next = !(record->flags & 1) ? 1 : 2;
        if (descriptor[10] == 5) next += 2;
        if (mode != next) {
            mode = next;
            if (sync) gDPPipeSync(dl++);
            sync = 0;
            switch (next) {
                case 1: cycle = G_CYC_1CYCLE; render = 0x504DD8; break;
                case 2: cycle = G_CYC_1CYCLE; render = 0x504B50; break;
                case 3: cycle = G_CYC_2CYCLE; render = 0xC184DD8; break;
                case 4: cycle = G_CYC_2CYCLE; render = 0xC184B50; break;
            }
            gDPSetAlphaCompare(dl++, G_AC_NONE);
            gSPClearGeometryMode(dl++, G_FOG | G_LOD);
        }
#if !defined(__sgi) || defined(__GNUC__)
        else {
            extern u32 overlayRenderStackWord(s32);
            cycle = overlayRenderStackWord(-76);
            render = overlayRenderStackWord(-80);
        }
#endif
        bits = cycle | G_TP_PERSP | D_800D2C9C;
        /* The helper sees the high byte of the guest sync word. */
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        dl = func_15142FBC(dl, bits | 0x2CB0, render, (u8 *)&sync + 3);
#else
        dl = func_15142FBC(dl, bits | 0x2CB0, render, (u8 *)&sync);
#endif
        if (!(record->flags & 8)) {
            if (descriptor[10] == 0) other = record->color ? 0x10 : 0x20;
            else if (descriptor[10] == 5) other = record->color ? 0x60 : 0x50;
            else other = 0x30;
        } else other = 0x40;
        if (combine != other) {
            combine = other;
            if (sync) gDPPipeSync(dl++);
            switch (other) {
                case 0x10: gDPSetCombine(dl++, 0x30B261, 0xFF67FFFF); break;
                case 0x20: gDPSetCombine(dl++, 0xFFB3FF, 0xFF64FE7F); break;
                case 0x30: gDPSetCombine(dl++, 0xFF97FF, 0xFF2DFEFF); break;
                case 0x40: gDPSetCombine(dl++, 0xFFFFFF, 0xFFFCF279); break;
                case 0x50: gDPSetCombine(dl++, 0xFFB5FF, 0xFFFCFE38); break;
                case 0x60: gDPSetCombine(dl++, 0x30B5FF, 0xFFFFFE38); break;
            }
        }
        D_800DD1BC = mode | combine;
        red = (record->color >> 8) & 248;
        green = (record->color >> 3) & 248;
        blue = (record->color << 2) & 248;
        alpha = record->lifetime > 25 ? 255 : record->lifetime * 10;
        if (red != D_800DD1C0 || green != D_800DD1C2 || blue != D_800DD1C4 || alpha != D_800DD1C6) {
            D_800DD1C0 = red;
            D_800DD1C2 = green;
            D_800DD1C4 = blue;
            D_800DD1C6 = alpha;
            if (sync) gDPPipeSync(dl++);
            gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
        }
        gSPVertex(dl++, record->vertices, 4, 0);
        gSP1Triangle(dl++, 0, 1, 2, 0);
        gSP1Triangle(dl++, 0, 2, 3, 0);
    }
    return dl;
}

extern f32 D_800A7144, D_800A7148, D_800A714C, D_800A7150;
extern s16 D_800A6FD0[][2], D_800A6FE0[][2], D_800A6FF0[][2];

f32 cosf(f32);
f32 sinf(f32);
f32 sqrtf(f32);
s32 func_1510E388(void *, void *, f32 *, f32 *);

/* Project a quad onto the hit triangle and rotate its texture about the image center. */
s32 func_151725FC(Vtx *vertices, void *indirectVertices, f32 x, f32 y, f32 z,
                   f32 rotation, s32 scale, u8 imageControl) {
    f32 pad[7];
    f32 axis[2][3];
    f32 span, rise, slopeZ, slopeX, divisor;
    f32 sine, cosine, length;
    s32 i;
    f32 centerT;
    s32 radius;
    s16 (*uv)[2];
    f32 radians;

    radius = scale / 16;
    if (radius == 0) {
        radius = 1;
    }
    if (!func_1510E388(indirectVertices, NULL, &slopeX, &slopeZ)) {
        return 0;
    }

    /* Start along negative Z, then solve for a perpendicular axis in the plane. */
    axis[0][0] = 0.0f;
    axis[0][2] = -radius;
    axis[0][1] = axis[0][2] * slopeZ + slopeX * axis[0][0];
    axis[1][0] = axis[0][2];
    span = -axis[0][2] - axis[0][2];
    rise = -axis[0][1] - axis[0][1];
    divisor = (span + span) + (slopeZ + slopeZ) * rise;
    if (0.0f == divisor) {
        divisor = D_800A7144;
    }
#if defined(__sgi) && !defined(__GNUC__)
    /* Resolve the fallback divisor before solving the second axis. */
solveSecondAxis: ;
#endif
    rise = slopeX * axis[1][0];
    axis[1][1] = (rise + rise) * span / divisor;
    span = 0.0f == slopeZ ? 0.0f : (axis[1][1] - rise) / slopeZ;
    axis[1][2] = span;

    /* Bound both squared lengths before normalizing the opposing vertex pairs. */
    length = (axis[0][0] * axis[0][0] + axis[0][1] * axis[0][1]) + axis[0][2] * axis[0][2];
    if (length > D_800A7148) {
        length = D_800A7148;
    }
    if (length < radius * radius) {
        length = radius * radius;
    }
    length = sqrtf(length);
    divisor = (axis[1][1] * axis[1][1] + axis[1][0] * axis[1][0]) + span * span;
    if (divisor > D_800A714C) {
        divisor = D_800A714C;
    }
    if (divisor < radius * radius) {
        divisor = radius * radius;
    }
    divisor = sqrtf(divisor);

    for (i = 0; i < 3; i++) {
        axis[0][i] = axis[0][i] * scale / length;
        axis[1][i] = axis[1][i] * scale / divisor;
        vertices[0].v.ob[i] = axis[0][i];
        vertices[1].v.ob[i] = axis[1][i];
        vertices[2].v.ob[i] = -axis[0][i];
        vertices[3].v.ob[i] = -axis[1][i];
    }

    radians = (rotation - 225.0f) * D_800A7150;
    cosine = cosf(radians);
    sine = sinf(radians);

    /* Reuse rise for the S center in fixed-point texture coordinates. */
    if (imageControl == 16) {
        centerT = rise = 256.0f;
        uv = D_800A6FF0;
    } else if (imageControl == 32) {
        centerT = rise = 512.0f;
        uv = D_800A6FE0;
    } else {
        centerT = rise = 1024.0f;
        uv = D_800A6FD0;
    }
    for (i = 0; i < 4; i++) {
        vertices[i].v.tc[0] = (uv[i][0] - rise) * cosine - (uv[i][1] - centerT) * sine + rise + 8192.0f;
        vertices[i].v.tc[1] = (uv[i][0] - rise) * sine + (uv[i][1] - centerT) * cosine + centerT + 8192.0f;
    }
    /* The local offsets truncate to s16 before the world translation. */
    for (i = 0; i < 4; i++) {
        vertices[i].v.ob[0] += x;
        vertices[i].v.ob[1] += y;
        vertices[i].v.ob[2] += z;
    }
    return 1;
}

extern f32 D_800A7154, D_800A7158;
f32 cosf(f32);
f32 sinf(f32);
void func_1510E82C(s32, s32, s32, s32, s32, s32,
                   f32, f32, f32, f32, u16, s32);

/* Place a quad at a projected ground contact, if one exists. */
s32 func_15172B20(Vtx *vertices, f32 x, f32 y, f32 z, f32 angle,
                  s32 radius, s32 scale, u8 imageControl) {
    f32 sine, cosine;
    f32 distance;
    s32 surface;
    f32 height;
    s32 hit;
    f32 radians;

    radians = (angle - 90.0f) * D_800A7154;
    cosine = cosf(radians);
    sine = sinf(radians);
    distance = (f32)radius;
    x += distance * sine;
    z += distance * cosine;
    func_1510E82C((s32)&hit, 0, (s32)&height, 0, (s32)&surface, 0,
                  x, y, z, y, 0, 0);
    if (hit == 0) return 0;
    if (height == D_800A7158) return 0;
    return func_151725FC(vertices, (void *)hit, x, height, z, angle, scale, imageControl);
}
