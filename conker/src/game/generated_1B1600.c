#include <ultra64.h>
#include "structs.h"
extern f32 D_8008D578;
void func_151EFE00(f32 [4][4]);
typedef struct {
    Mtx matrices[2];
    f32 rx, ry, rz;
    f32 baseIncrement;
    f32 accumulated;
    s16 elapsed;
    s16 duration;
    u8 alternate;
    u8 tail[7];
} DampedEffectRecord1B1600;
typedef struct {
    u8 retained[0x10];
    Mtx matrices[2];
    f32 x, y, z, radialScale, axialScale;
    DampedEffectRecord1B1600 *records;
    s16 age;
    s16 lifetime;
} TimedDampedEffect1B1600;
extern s32 D_800BE9E4;
void func_10004074(void *);
void func_1516972C(struct102 *);


typedef struct {
    f32 x, y, z;
    s16 first, second, third;
    u8 retained[2];
} ClipVertex;

/* Recovered functions and remaining placeholders for asm/1B1600.s. */

extern f32 D_800D3688;
extern f32 D_800D368C;

extern struct127 D_800CC2D0[26];
extern struct124 *D_800D1C90[187];
extern u8 D_800C3E90;
s32 func_1502DB20(s32);
typedef struct {
    u8 retained[0x30];
    f32 x, y, z;
    u32 retained3C;
} ExtentPosition15184150;

/* Measure actor-relative matrix positions, falling back to model dimensions.
 * The retail caller ignores the normal-path residual V0; early exits return zero. */
s32 func_15184150(s32 actorIndex, f32 *x, f32 *y, f32 *z) {
    s32 modelId;
    struct127 *actor;
    s32 count;
    s32 i;
    f32 dx, dy, dz;
    ExtentPosition15184150 *positions;

    actor = &D_800CC2D0[actorIndex];
    modelId = actor->id;
    *z = 0.0f;
    *y = 0.0f;
    *x = 0.0f;
    if (actor->unk1D4 == NULL || D_800C3E90 != 0) {
        return 0;
    }
    count = func_1502DB20(modelId);
    for (i = 0; i < count; i++) {
        positions = (ExtentPosition15184150 *)actor->unk1D4;
        dx = positions[i].x;
        dy = positions[i].y;
        dz = positions[i].z;
        dx -= actor->x_position;
        dy -= actor->y_position;
        dz -= actor->z_position;
        if (dx < 0.0f) dx = -dx;
        if (*x < dx) *x = dx;
        if (dy < 0.0f) dy = -dy;
        if (*y < dy) *y = dy;
        if (dz < 0.0f) dz = -dz;
        if (*z < dz) *z = dz;
    }
    if (*x == 0.0f || *y == 0.0f || *z == 0.0f) {
        dx = (f32)D_800D1C90[actor->id]->unk1A;
        dy = actor->xz_scale * dx;
        *z = dy;
        *x = dy;
        dx = (f32)(D_800D1C90[actor->id]->unk1C + D_800D1C90[actor->id]->unk1E);
        *y = actor->y_scale * dx;
    }
}


extern f32 D_800A7350;
extern volatile f32 D_800DE02C;

typedef struct {
    f32 x, y, z;
} ShadowVector;
typedef struct ShadowLight {
    struct ShadowLight *next;
    u8 disabled, pad[4], hidden, pad2[4];
    s16 x, y, z;
} ShadowLight;
typedef f32 ShadowMatrix[4][4];

extern ShadowLight *D_800DCD78;
extern s32 D_800DE034, D_800DE038, D_800DBFF4;
extern ShadowVector D_800DE010, D_800DDFB0[];
extern f32 D_800DE03C, D_800DF6F8, D_800DE028, D_800D3680, D_800D3684;
extern u8 D_800DE040, D_800DF0E1, D_800BE9C0, D_800DE048[], *D_800DF088;
extern s8 D_8008D3F8[8][3];
extern ShadowMatrix D_800DF0F8[];
extern Mtx D_800DF2F8[][2];
extern u16 D_800DF0D0[];

s32 func_150AD9A0(s32, s32, s32);
void func_15048F90(ShadowVector *, ShadowVector *, ShadowVector *);
f32 func_150AD930(ShadowVector *);
void func_15047390(ShadowMatrix, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A7960(ShadowMatrix, f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_150484A0(f32, f32);
void func_150A7A48(ShadowMatrix, ShadowMatrix, ShadowMatrix);
void func_150A7CB0(ShadowMatrix, f32, f32, f32);
f32 sqrtf(f32);
/* Select the nearest eligible light beyond the previous pass, then build
 * the view and projection for this shadow slot. Zero ends the pass loop. */
f32 func_15184368(s32 index, s32 slot, f32 width, f32 height, f32 depth, f32 previous) {
    ShadowVector delta;
    ShadowVector center;
    ShadowVector target;
    f32 x, y, z, maxX, maxY, maxZ;
    f32 best = D_800A7350, scale = 2.0f;
    f32 distance;
    ShadowMatrix projection, bias;
    f32 ratio;
    s32 ready = 0, found = 0;
    ShadowLight *light;
    f32 position[3];
    f32 minimum;
    u16 *norm;
    s32 i;
    f32 largest;
    struct127 *actor = &D_800CC2D0[index];
    f32(*matrix)[4];
    center.x = actor->x_position;
    center.y = actor->y_position;
    center.z = actor->z_position;
    if (D_800DE034 == 0) {
        for (light = D_800DCD78; light; light = light->next) {
            if (!light->disabled && !light->hidden) {
                position[0] = light->x;
                position[1] = light->y;
                position[2] = light->z;
                distance = func_150AD9A0(position[0] - center.x, position[1] - center.y,
                                         position[2] - center.z);
                if (distance < best && previous < distance) {
                    best = distance;
                    found++;
                    target.x = position[0];
                    target.y = position[1];
                    target.z = position[2];
                }
            }
        }
    }
    /* Only the initial pass may use the fallback light. */
    if (!found) {
        if (previous != 0) {
            return 0;
        }
        if (D_800DE010.y <= 0) {
            D_800DE010.x = 100;
            D_800DE010.y = 600;
            D_800DE010.z = -200;
        }
        best = 1;
        target.x = D_800DE010.x * D_800DE03C + center.x;
        target.y = D_800DE010.y * D_800DE03C + center.y;
        target.z = D_800DE010.z * D_800DE03C + center.z;
    }

    if (D_800DBFF4 || D_800DE038 >= 2) {
        D_800DDFB0[slot].x = target.x;
        D_800DDFB0[slot].y = target.y;
        D_800DDFB0[slot].z = target.z;
    } else {
        D_800DDFB0[slot].x += (target.x - D_800DDFB0[slot].x) * 0.3f;
        D_800DDFB0[slot].y += (target.y - D_800DDFB0[slot].y) * 0.3f;
        D_800DDFB0[slot].z += (target.z - D_800DDFB0[slot].z) * 0.3f;
    }
    func_15048F90(&center, &D_800DDFB0[slot], &delta);
    D_800DF6F8 = func_150AD930(&delta);
    /* Push close lights out to the minimum projection distance. */
    if (D_800DF6F8 < 200.0f) {
        ratio = 200.0f / D_800DF6F8;
        D_800DF6F8 = 200.0f;
        distance = delta.x * ratio;
        D_800DDFB0[slot].x += distance - delta.x;
        delta.x = distance;
        D_800DDFB0[slot].y += delta.y * ratio - delta.y;
        delta.y *= ratio;
        D_800DDFB0[slot].z += delta.z * ratio - delta.z;
        delta.z *= ratio;
    }
    if (D_800DE040) {
        minimum = sqrtf(delta.x * delta.x + delta.z * delta.z) * 0.57735002f;
        if (minimum < 10.0f) {
            minimum = 10.0f;
        }
    } else {
        minimum = 10.0f;
    }
    if (delta.y < minimum) {
        D_800DDFB0[slot].y += minimum - delta.y;
        delta.y = minimum;
        distance = func_150AD9A0(delta.x, delta.y, delta.z);
        ratio = D_800DF6F8 / distance;
        D_800DF6F8 = distance;
        D_800DDFB0[slot].x += delta.x * ratio - delta.x;
        D_800DDFB0[slot].y += delta.y * ratio - delta.y;
        D_800DDFB0[slot].z += delta.z * ratio - delta.z;
    }
    if (5000.0f * D_800DE03C < D_800DF6F8) {
        D_800D368C = D_800D3688 = 0;
        return 0;
    }
    if (D_800DF0E1) {
        height *= 0.25f;
        D_800D3688 = -(D_800DE028 * D_800DE03C * 0.5f) - D_800DF6F8;
    } else {
        D_800D3688 = -D_800DE028 * D_800DE03C - D_800DF6F8;
    }
    matrix = D_800DF0F8[slot];
    func_15047390(matrix, D_800DDFB0[slot].x, D_800DDFB0[slot].y, D_800DDFB0[slot].z, center.x, center.y,
                  center.z, 0, 1, 0);
    maxY = 0;
    maxX = 0;
    maxZ = -1000000.0f;
    /* Fit the projection to the eight transformed bounding-box corners. */
    for (i = 0; i < 8; i++) {
        func_150A7960(matrix, D_8008D3F8[i][0] * width + center.x, D_8008D3F8[i][1] * height + center.y,
                      D_8008D3F8[i][2] * depth + center.z, &x, &y, &z);
        if (z == 0) {
            z = 0.0001f;
        }
        x /= z;
        y /= z;
        if (x < 0) {
            x = -x;
        }
        if (maxX < x) {
            maxX = x;
        }
        if (y < 0) {
            y = -y;
        }
        if (maxY < y) {
            maxY = y;
        }
        if (maxZ < z) {
            maxZ = z;
        }
    }
    if (maxX < 0.01f || maxY < 0.01f) {
        D_800D368C = D_800D3688 = 0;
        return 0;
    }
    D_800D3680 = 1 / maxX;
    D_800D3684 = 1 / maxY;
    if (D_800D3680 < 1) {
        D_800D3680 = 1;
    }
    if (D_800D3684 < 1) {
        D_800D3684 = 1;
    }
    if (maxZ < -1.0f) {
        D_800D368C = maxZ;
        norm = &D_800DF0D0[slot];
        /* Reduce scale until conversion to the fixed-point matrix is safe. */
        do {
            largest = 1;
            guPerspectiveF(projection, norm, func_150484A0(1, D_800D3684) * 57.295776f,
                          func_150484A0(1, D_800D3680) * 57.295776f, -D_800D368C, -D_800D3688, scale);
            func_150A7A48(matrix, projection, projection);
            for (i = 0; i < 16; i++) {
                distance = ((f32 *)projection)[i];
                if (distance < 0) {
                    distance = -distance;
                }
                if (distance > largest) {
                    largest = distance;
                }
            }
            if (largest < 32767.0f) {
                ready = 1;
            } else {
                scale *= 0.5f;
            }
        } while (!ready);
        func_150A7CB0(bias, 0.5f, 0.5f, 1);
        func_150A7A48(projection, bias, projection);
        guMtxF2L(projection, &D_800DF2F8[slot][D_800BE9C0]);
    } else {
        D_800D368C = D_800D3688 = 0;
        return 0;
    }
    D_800DF088 = (u8 *)(((u32)D_800DE048 + 63) & ~63);
    /* Cap shadow opacity and fade it below the reference height. */
    D_800DE02C = 255 - (((u8 *)actor)[0x1DD] >> 1);
    if (D_800DE02C > 185.0f) {
        D_800DE02C = 185.0f;
    }
    ratio = actor->unkCC;
    if (ratio < -10.0f) {
        distance = D_800DE02C;
        D_800DE02C = (ratio + 10.0f) * distance * 0.02f + distance;
        if (D_800DE02C <= 5) {
            return 0;
        }
    }
    return best;
}

extern struct127 D_800CC2D0[26];
extern struct108 *D_800DBFF0;
extern f32 D_800A7378;
s32 func_150AD9A0(s32, s32, s32);

/* Reject distant reference records, then scale and validate the output vector. */
s32 func_15184DF0(s32 actorIndex, s32 recordIndex, f32 *x, f32 *y, f32 *z) {
    f32 actorX, actorY, actorZ;
    s32 distance;
    f32 scale;

    actorX = D_800CC2D0[actorIndex].x_position;
    actorY = D_800CC2D0[actorIndex].y_position;
    actorZ = D_800CC2D0[actorIndex].z_position;
    distance = func_150AD9A0(
        (s32)(actorX - D_800DBFF0[recordIndex].unk2F8),
        (s32)(actorY - D_800DBFF0[recordIndex].unk2FC),
        (s32)(actorZ - D_800DBFF0[recordIndex].unk300));
    if (distance >= 2001) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0;
    }
    func_15184150(actorIndex, x, y, z);
    scale = D_800A7378;
    *x *= scale;
    *y *= scale;
    *z *= scale;
    if (*x == 0.0f || *y == 0.0f || *z == 0.0f) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0;
    }
    return distance;
}


extern u8 *D_800DF088;
extern Gfx D_8008D448[];
extern u16 D_800DF0D0[];
extern Vp D_8008D3E8;
extern u8 D_800BE9C0;
extern Mtx D_800DF2F8[][2];
extern Mtx D_89470;
extern s16 D_80082FA6;
s32 func_1506196C(u8 *, s32);
Gfx *func_1502CCFC(Gfx *, s32, s32, u8 *, s32, s32 *, s32, s32);
Gfx *func_1501A680(Gfx *);
s32 func_1501A490(Gfx *, s16, s32, s32, s32, s32);
Gfx *func_1510B7B4(Gfx *, s32);

/* Render the actor into a 64 by 64 image, then restore the view. */
Gfx *func_15184FA4(Gfx *dl, s32 index, s32 camera, s32 view) {
    s32 filterLevel;
    s32 parameters[3];
    Gfx *sync;
    struct127 *actor;

    actor = &D_800CC2D0[index];
    filterLevel = actor->unk127 == 255 ? actor->pad1C8 + 1 : actor->pad1C8;
    sync = dl++;
    sync->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
    sync->words.w1 = 0;
    gDPSetColorImage(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, 64, D_800DF088);
    gSPDisplayList(dl++, D_8008D448);
    gSPPerspNormalize(dl++, D_800DF0D0[camera]);
    gSPViewport(dl++, &D_8008D3E8);
    gSPMatrix(dl++, &D_800DF2F8[camera][D_800BE9C0], G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(dl++, &D_89470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    parameters[0] = parameters[1] = parameters[2] = 0;
    dl = func_1502CCFC(dl, index, view, (u8 *)actor->unk1D4,
                      func_1506196C((u8 *)actor, view), parameters, 3, 1);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(dl++);
    /* Level zero samples the image twice. Level one samples it once. */
    if (filterLevel < 2) {
        gDPSetCombineMode(dl++, G_CC_DECALRGB, G_CC_DECALRGB);
        gDPSetPrimColor(dl++, 0, 0, 255, 255, 255, 255);
        gDPSetOtherMode(dl++, 0x003C3F, 0x0F0A4000);
        gDPLoadTextureBlock(dl++, D_800DF088, G_IM_FMT_I, G_IM_SIZ_8b,
                            64, 64, 0, G_TX_WRAP, G_TX_WRAP, 6, 6, 0, 0);
        gSPTextureRectangle(dl++, 0, 0, 63 << 2, 63 << 2, G_TX_RENDERTILE,
                            16, 16, 1 << 10, 1 << 10);
        if (filterLevel == 0) {
            sync = dl++;
            sync->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
            sync->words.w1 = 0;
            gDPLoadTextureBlock(dl++, D_800DF088, G_IM_FMT_I, G_IM_SIZ_8b,
                                64, 64, 0, G_TX_WRAP, G_TX_WRAP, 6, 6, 0, 0);
            gSPTextureRectangle(dl++, 0, 0, 63 << 2, 63 << 2, G_TX_RENDERTILE,
                                16, 16, 1 << 10, 1 << 10);
        }
        sync = dl++;
        sync->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
        sync->words.w1 = 0;
    }
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADING_SMOOTH);
    dl = func_1501A680(dl);
    dl = (Gfx *)func_1501A490(dl, D_80082FA6, 0, 0, 0, 0);
    dl = func_1510B7B4(dl, view);
    actor->unk123 = 1;
    return dl;
}

/* Interpolate the Y=Z crossing and advance the output vertex cursor. */
ClipVertex *func_15185454(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (a->z - a->y) / ((b->y - a->y) - (b->z - a->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = out->z = a->y + (b->y - a->y) * ratio;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_15185554(f32 *arg0) {
    return arg0[2] < arg0[1];
}

/* Interpolate the X=-Z crossing and advance the output vertex cursor. */
ClipVertex *func_1518557C(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (a->z + a->x) / ((a->x - b->x) + (a->z - b->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = -out->x;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_1518567C(f32 *arg0) {
    return arg0[0] < -arg0[2];
}

/* Interpolate the Y=-Z crossing and advance the output vertex cursor. */
ClipVertex *func_151856A8(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (a->z + a->y) / ((a->y - b->y) + (a->z - b->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = -out->y;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_151857B0(f32 *arg0) {
    return arg0[1] < -arg0[2];
}

/* Interpolate the X=Z crossing and advance the output vertex cursor. */
ClipVertex *func_151857DC(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (a->z - a->x) / ((b->x - a->x) - (b->z - a->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = out->x;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_151858D4(f32 *arg0) {
    return arg0[2] < arg0[0];
}

/* Interpolate the depth-plane crossing and advance the output vertex cursor. */
ClipVertex *func_151858FC(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (D_800D3688 - a->z) / (b->z - a->z);
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = D_800D3688;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_151859FC(f32 *arg0) {
    return D_800D3688 < arg0[2];
}

/* Interpolate the depth-plane crossing and advance the output vertex cursor. */
ClipVertex *func_15185A28(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = (D_800D368C - a->z) / (b->z - a->z);
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = D_800D368C;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_15185B28(f32 *arg0) {
    return arg0[2] < D_800D368C;
}


/* Interpolate the X=0 crossing and advance the output vertex cursor. */
ClipVertex *func_15185B54(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = a->x / (a->x - b->x);
    out->x = 0.0f;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = a->z + (b->z - a->z) * ratio;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_15185C44(f32 *arg0) {
    return arg0[0] <= 0.0f;
}

/* Interpolate the Y=0 crossing and advance the output vertex cursor. */
ClipVertex *func_15185C6C(ClipVertex *a, ClipVertex *b, ClipVertex *out) {
    f32 ratio;
    ratio = a->y / (a->y - b->y);
    out->y = 0.0f;
    out->x = a->x + (b->x - a->x) * ratio;
    out->z = a->z + (b->z - a->z) * ratio;
    out->first = a->first + (b->first - a->first) * ratio;
    out->second = a->second + (b->second - a->second) * ratio;
    out->third = a->third + (b->third - a->third) * ratio;
    return out + 1;
}

s32 func_15185D5C(f32 *arg0) {
    return arg0[1] <= 0.0f;
}

s32 func_15185D84(f32 *arg0) {
    return arg0[0] > 0.0f;
}

s32 func_15185DAC(f32 *arg0) {
    return arg0[1] > 0.0f;
}

typedef ClipVertex *(*ClipInterpolate)(ClipVertex *, ClipVertex *, ClipVertex *);
typedef s32 (*ClipClassify)(ClipVertex *);
extern ClipInterpolate D_8008D498[];
extern ClipClassify D_8008D4C0[];

/* Clip a closed polygon against the selected plane and return the output cursor. */
ClipVertex *func_15185DD4(ClipVertex *vertices, s32 count, u32 plane, ClipVertex *out) {
    ClipVertex *current;
    /* Preserve the guest's word-address calculation even when count is nonpositive. */
    ClipVertex *previous = (ClipVertex *)((u32)count * sizeof(ClipVertex) + (u32)vertices - sizeof(ClipVertex));
    ClipInterpolate interpolate = D_8008D498[plane];
    ClipClassify classify = D_8008D4C0[plane];
    s32 i;
    current = vertices;

    for (i = 0; i < count; i++) {
        if (classify(current)) {
            if (classify(previous)) {
                *out++ = *current;
            } else {
                out = interpolate(previous, current, out);
                *out++ = *current;
            }
        } else if (classify(previous)) {
            out = interpolate(previous, current, out);
        }
        previous = current;
        current++;
    }
    return out;
}

/* The incoming record holds a position pointer where the working copy
 * stores the three signed coordinates. Preserve the trailing two bytes. */
typedef union {
    ClipVertex vertex;
    struct {
        f32 x, y, z;
        s16 *position;
        u8 trailing[4];
    } source;
} ClipInput;



/* Clip against six planes, optionally partition into four runs, then project.
 * The caller passes 26 in the third slot. Retail reuses it as a plane index
 * without checking capacity. Offsets are cumulative vertex counts. */
s32 func_15185F24(ClipInput *input, s32 count, s32 plane, Vtx *out,
                  s32 *offsets, s32 split) {
    ClipVertex buffers[2][26];
    s32 i, j;
    ClipVertex *vertex, *dst;
    ClipInput *src;
    f32 factor;
    s32 ranges[3];
    s16 *position;

    src = input;
    dst = buffers[0];
    for (i = 0; i < count; i++) {
        position = input[i].source.position;
        *dst = src->vertex;
        dst->first = position[0];
        dst->second = position[1];
        dst->third = position[2];
        dst++;
        src++;
    }
    for (i = 0; i < 6; i++) {
        vertex = func_15185DD4(buffers[i & 1], count, i, buffers[(i & 1) ^ 1]);
        count = ((u32)vertex - (u32)buffers[(i & 1) ^ 1]) / sizeof(ClipVertex);
    }
    offsets[0] = ranges[0] = 0;
    if (split) {
        for (j = 0; j < 2; j++) {
            vertex = func_15185DD4(buffers[i & 1], count, j + 6, &buffers[(i & 1) ^ 1][ranges[j]]);
            ranges[j + 1] = ((u32)vertex - (u32)buffers[(i & 1) ^ 1]) / sizeof(ClipVertex);
        }
        i++;
        /* Process both halves for plane 8, then both for plane 9. */
        for (j = 0; j < 4; ) {
            plane = (j >> 1) + 8;
            count = ranges[1] - ranges[0];
            vertex = func_15185DD4(&buffers[i & 1][ranges[0]], count, plane,
                                 &buffers[(i & 1) ^ 1][offsets[j++]]);
            offsets[j] = ((u32)vertex - (u32)buffers[(i & 1) ^ 1]) / sizeof(ClipVertex);
            plane = (j >> 1) + 8;
            count = ranges[2] - ranges[1];
            vertex = func_15185DD4(&buffers[i & 1][ranges[1]], count, plane,
                                 &buffers[(i & 1) ^ 1][offsets[j++]]);
            offsets[j] = ((u32)vertex - (u32)buffers[(i & 1) ^ 1]) / sizeof(ClipVertex);
        }
        count = offsets[j];
        i++;
    } else {
        offsets[1] = offsets[2] = offsets[3] = offsets[4] = count;
    }
    vertex = buffers[i & 1];
    for (i = 0; i < count; i++) {
        out[i].v.ob[0] = vertex->first;
        out[i].v.ob[1] = vertex->second;
        out[i].v.ob[2] = vertex->third;
        factor = 1020.0f / vertex->z;
        vertex->x *= factor;
        vertex->y *= factor;
        out[i].v.tc[0] = 1024.0f - vertex->x;
        out[i].v.tc[1] = vertex->y + 1024.0f;
        out[i].v.cn[0] = 0;
        out[i].v.cn[1] = 0;
        out[i].v.cn[2] = 0;
        factor = D_800DE02C;
        out[i].v.cn[3] = factor - ((vertex->z - D_800D368C) / (D_800D3688 - D_800D368C)) * factor;
        out[i].v.flag = 0;
        vertex++;
    }
    return count;
}

extern u8 D_800DE041;
extern u8 *D_800D3668;
extern u32 *D_800D3694;
extern s32 D_800DBE3C, D_800D3690;
extern s32 D_800DF0E8, D_800DF0EC, D_800DF0F0, D_800DF0F4;
void func_1510F800(s32);
s32 func_1510F720(s32, s32, s32, u8 **);
ClipVertex *func_150A5B90(u32 *, ClipVertex *, f32 [4][4], ClipVertex *);
/* Decode nearby leaf visibility streams into a temporary bit set. */
s32 func_1518652C(s32 x, s32 z, s32 radius, ClipVertex *out,
                 f32 transform[4][4], ClipVertex *limit) {
    u8 *selected[16];
    s32 count;
    u32 visible[187];
    u32 maximum = 0;
    u8 *stream;
    u32 index;
    u8 byte;

    func_1510F800(0);
    count = func_1510F720(x, z, radius, selected);
    if (count == 0) goto empty;
    bzero(visible, sizeof(visible));
    for (; count != 0; count--) {
        stream = selected[count - 1] + 14;
        index = 0;
        if (D_800DE041 != 0) {
            while ((byte = *stream) != 0) {
                if (byte & 0x80) {
                    index = ((byte << 8) | stream[1]) & 0x7FFF;
                    stream += 2;
                } else {
                    index += byte;
                    stream++;
                }
                if (index < 0x1760 && D_800D3668[index] == 1) {
                    visible[index >> 5] |= 1u << (index & 31);
                    if (maximum < index) maximum = index;
                }
            }
        } else {
            while ((byte = *stream) != 0) {
                if (byte & 0x80) {
                    index = ((byte << 8) | stream[1]) & 0x7FFF;
                    stream += 2;
                } else {
                    index += byte;
                    stream++;
                }
                if (index < 0x1760) {
                    visible[index >> 5] |= 1u << (index & 31);
                    if (maximum < index) maximum = index;
                }
            }
        }
    }
    D_800D3690 = D_800DBE3C;
    D_800D3694 = visible + (maximum >> 5) + 1;
    D_800DF0E8 = (s32)((u32)x - (u32)radius);
    D_800DF0EC = (s32)((u32)x + (u32)radius);
    D_800DF0F0 = (s32)((u32)z - (u32)radius);
    D_800DF0F4 = (s32)((u32)z + (u32)radius);
    return func_150A5B90(visible, out, transform, limit) - out;
empty:
    return 0;
}

extern s32 D_8008D3E0, D_800DE01C, D_800DE020, D_800DE024, D_800DE030;
extern u16 *D_800B0DF0;
extern s32 D_80082FA4;
extern u8 *D_800BE628;
extern Vp D_800DF090[];
extern u8 D_800DF0E0;
extern void *D_800C48F0[];
extern Gfx D_8008D410[], *D_800BE9C8[];
extern s32 D_800BEBA4;
s32 allocate_memory(s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
s32 func_150849CC(u8 *, s32 *);
s32 func_1503DA9C(u8 *, s32, s32, s32);
s32 func_151873E4(s32, s32, s32, ClipVertex *, f32 [4][4], ClipVertex *, s32);

#define SHADOW_VIEWPORT (D_800BE628 + D_80082FA4 * 0x180 + D_800BE9C0 * 16 + 0x40)

/* Project visible actors onto nearby terrain and entities in the primary view. */
Gfx *func_15186794(Gfx *dl, s32 view) {
    ClipVertex *geometry;
    u32 count;
    Vtx *vertices;
    s32 vertex;
    u32 total;
    s32 split;
    u32 pass;
    s32 run, base, last;
    s32 offsets[5];
    s32 index;
    s32 slot;
    Gfx *batch;
    struct127 *actor;
    Gfx *saved;
    s32 identity;
    s32 channel;
    s32 size;
    f32 width, height, depth;
    f32 previous;
    Gfx *original;

    s32 pending;

    Gfx *packet;
    Vp *viewport;
    s32 first;

    slot = 0;
    original = dl;
    if (view != 0) return dl;
    if (D_8008D3E0 > D_800DE01C) {
        D_8008D3E0 = D_800DE01C;
        D_800DE028 *= 0.8f;
    } else {
        if (!D_800B0DF0[15]) D_800B0DF0[15] = 400;
        if (D_8008D3E0 < D_800DE020)
            D_800DE028 += (D_800B0DF0[15] - D_800DE028) * 0.95f;
        if (D_8008D3E0 < D_800DE024) D_8008D3E0 = D_800DE024;
    }
    vertices = (Vtx *)allocate_memory((D_8008D3E0 + 28) * sizeof(Vtx), 3, 1, 1);
    if (!vertices) return dl;
    geometry = (ClipVertex *)allocate_memory(D_8008D3E0 * sizeof(ClipVertex), 2, 1, 1);
    if (!geometry) {
        func_10004074(vertices);
        return dl;
    }
    viewport = &D_800DF090[view];
    memcpy(viewport, SHADOW_VIEWPORT, sizeof(Vp));
    viewport->vp.vtrans[2] = (viewport->vp.vtrans[2] * D_800DE030) >> 10;
    saved = dl;
    total = 0;
    for (index = 0; index < 25; index++) {
        actor = &D_800CC2D0[index];
        if (!actor->interaction_state || !actor->unk1D4 ||
            (actor->unk74 & (1 << view)) || actor->unk5 ||
            (actor->pad66 & 0x10) != 0x10 ||
            (actor->unk74 & (1 << view)) == (1 << view) ||
            actor->unk84.uh == 0x2D8) continue;
        if ((actor->unk31C && (((u8 *)actor->unk31C)[0x95] ||
                                         ((u8 *)actor->unk31C)[0x98])) ||
            (D_800DF0E0 & (1 << index))) continue;
        if (actor->unk65 && actor->id != 0x62) continue;
        if (actor->pad288[0x40]) {
            identity = func_150849CC((u8 *)actor, &channel);
            func_1503DA9C((u8 *)actor, identity, channel, 0);
        } else {
            identity = actor->id;
            channel = 0;
        }
        if (!D_800C48F0[identity]) continue;
        if (!func_15184DF0(index, view, &width, &height, &depth)) continue;
        previous = 0.0f;
        for (pass = 0; pass < (u32)D_800DE038 && slot < 8 && total < (u32)D_8008D3E0; pass++) {
            previous = func_15184368(index, slot, width, height, depth, previous);
            if (previous != 0.0f) {
                count = func_1518652C(actor->x_position, actor->z_position,
                                      230, geometry, D_800DF0F8[slot], geometry + D_8008D3E0 - 2);
                count = func_151873E4(actor->x_position, actor->z_position,
                                      230, geometry, D_800DF0F8[slot], geometry + D_8008D3E0 - 2, count);
                if (!count) continue;
                dl = func_15184FA4(dl, index, slot, view);
                if (actor->unk127 != 255 && actor->pad1C8 < 2) {
                    split = 1;
                } else if (D_800CC2D0[actor->unk124].unk65 == index + 1 &&
                           D_800CC2D0[actor->unk124].unk127 != 255 &&
                           actor->id == 0x53) {
                    split = 1;
                } else {
                    split = 0;
                }
                gSPDisplayList(dl++, D_8008D410);
                gSPViewport(dl++, &D_800DF090[view]);
                gDPSetOtherMode(dl++, 0x082C3F, 0x5049D8);
                gDPLoadTextureBlock(dl++, D_800DF088, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                                    G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                pending = 0;
                batch = dl++;
                for (vertex = 0; (u32)vertex < count && total < (u32)D_8008D3E0; vertex++) {
                    if (vertex % 3 == 2) {
                        func_15185F24((ClipInput *)(geometry + vertex - 2), 3, 26, vertices, offsets, split);
                        for (run = 0; run < 4; run++) {
                            size = offsets[run + 1] - offsets[run];
                            pending += size;
                            vertices += size;
                            total += size;

                            base = pending - size;
                            first = base;
                            if (pending > 16) {
                                gSPVertex(batch, vertices + (-pending), first, 0);
                                batch = dl++;
                                base = 0;
                                pending = size;
                            }

                            size -= 2;
                            last = base + size;
                            while (size > 0) {
                                if (size >= 4) {
                                    /* Rare packs four fan triangles into a single 64-bit command. */
                                    packet = dl++;
                                    packet->words.w0 = 0x10000000 | _SHIFTL(base, 23, 5) |
                                        _SHIFTL(last - 3, 18, 5) | _SHIFTL((last - 2) >> 2, 15, 3) |
                                        _SHIFTL(base, 10, 5) | _SHIFTL(last - 2, 5, 5) | _SHIFTL(last - 1, 0, 5);
                                    packet->words.w1 = _SHIFTL(last - 2, 30, 2) | _SHIFTL(base, 25, 5) |
                                        _SHIFTL(last, 20, 5) | _SHIFTL(last + 1, 15, 5) |
                                        _SHIFTL(base, 10, 5) | _SHIFTL(last - 1, 5, 5) | _SHIFTL(last, 0, 5);
                                    size -= 4;
                                    last -= 4;
                                } else if (size >= 2) {
                                    gSP2Triangles(dl++, base, last, last + 1, 0, base, last - 1, last, 0);
                                    size -= 2;
                                    last -= 2;
                                } else {
                                    gSP1Triangle(dl++, base, last, last + 1, 0);
                                    size--;
                                    last--;
                                }
                            }
                        }
                    }
                }
                if (pending) {
                    gSPVertex(batch, vertices + (-pending), pending, 0);
                } else {
                    dl = batch;
                }
                gDPPipeSync(dl++);
                slot++;
            } else {
                goto nextActor;
            }
        }
    nextActor: ;
    }
    if (slot == 0) {
        dl = saved;
    } else {
        dl = func_1510B7B4(dl, view);
        gSPViewport(dl++, SHADOW_VIEWPORT);
    }
    if (total >= (u32)D_8008D3E0) D_8008D3E0 = total + 48;
    else D_8008D3E0 = total;
    D_800DF0E0 = 0;
    D_800DF0E1 = 0;
    func_10004074(geometry);
    if ((dl - D_800BE9C8[D_800BE9C0] > D_800BEBA4) ? 1 : 0) return original;
    return dl;
}

#undef SHADOW_VIEWPORT




extern s32 D_800DE01C,D_800DE020,D_800DE024,D_800DE030,D_800DE034,D_800DE038;
extern f32 D_800DE03C;
extern u8 D_800DE040,D_800DE041;
/* Set parameter defaults before applying the selected variant's overrides. */
void func_151872B0(s32 variant) {
    D_800DE01C = 600;
    D_800DE020 = 180;
    D_800DE024 = 90;
    D_800DE030 = 1016;
    D_800DE034 = 0;
    D_800DE038 = 1;
    D_800DE03C = 1.0f;
    D_800DE040 = 1;
    D_800DE041 = 1;
    switch (variant) {
        case 0x21:
            D_800DE01C = 4800;
            D_800DE020 = D_800DE01C - 1;
            D_800DE024 = D_800DE01C - 2;
            D_800DE030 = 1010;
            D_800DE034 = 1;
            D_800DE038 = 4;
            D_800DE040 = 0;
            break;
        case 0x22:
            D_800DE01C = 2400;
            D_800DE020 = D_800DE01C - 1;
            D_800DE024 = D_800DE01C - 2;
            D_800DE038 = 4;
            D_800DE040 = 0;
            break;
        case 0x14:
            D_800DE041 = 0;
            break;
        case 0x29:
            D_800DE01C = 1200;
            D_800DE020 = 600;
            D_800DE024 = 300;
            break;
    }
}

typedef struct {
    u8 retained00[0x10];
    s16 x;
    s16 retained12;
    s16 z;
    u8 retained16[0x39];
    u8 flags;
    u16 width;
    u16 depth;
    u8 retained54[0x1A];
    u8 disabled;
    u8 retained6F[0x31];
} OverlapEntity1B1600;
extern s32 D_800DBEF0;
extern OverlapEntity1B1600 *D_800DBEF4;
extern s16 D_800D37E0[];
extern s32 D_800DBE3C, D_800D3690, D_800DF0E4;
extern s32 D_800DF0E8, D_800DF0EC, D_800DF0F0, D_800DF0F4;
void func_1510F800(s32);
void func_150A44F0(s32, s16 *, s32);
ClipVertex *func_150A5E44(s16 *, ClipVertex *, f32 [4][4], ClipVertex *);

/* Collect entity bounds overlapping the query and append their vertex output. */
s32 func_151873E4(s32 x, s32 z, s32 halfSize, ClipVertex *out,
                 f32 transform[4][4], ClipVertex *limit, s32 outCount) {
    s32 selectedCount;
    s32 index;
    s32 extent;
    OverlapEntity1B1600 *entity;
    ClipVertex *end;

    if (D_800DBEF0 == 0) return outCount;
    func_1510F800(2);
    out += outCount;
    D_800DF0E8 = (s32)((u32)x - (u32)halfSize);
    D_800DF0EC = (s32)((u32)x + (u32)halfSize);
    D_800DF0F0 = (s32)((u32)z - (u32)halfSize);
    D_800DF0F4 = (s32)((u32)z + (u32)halfSize);
    selectedCount = 0;
    for (index = 0; index < D_800DBEF0; index++) {
        entity = &D_800DBEF4[index];
        if (entity->disabled != 0 || (entity->flags & 0x60) != 0) continue;
        extent = entity->depth < entity->width ? entity->width : entity->depth;
        if (D_800DF0EC < (s32)((u32)(s32)entity->x - (u32)extent)) continue;
        if ((s32)((u32)(s32)entity->x + (u32)extent) < D_800DF0E8) continue;
        if (D_800DF0F4 < (s32)((u32)(s32)entity->z - (u32)extent)) continue;
        if ((s32)((u32)(s32)entity->z + (u32)extent) < D_800DF0F0) continue;
        D_800D37E0[selectedCount++] = index;
    }
    if (selectedCount != 0) {
        func_150A44F0(selectedCount, D_800D37E0, 0);
        D_800D3690 = D_800DBE3C;
        D_800DF0E4 = selectedCount;
        end = func_150A5E44(D_800D37E0, out, transform, limit);
        outCount += end - out;
    }
    return outCount;
}

void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 allocate_memory(s32, s32, s32, s32);
s32 func_150ADA20(void);

/* Create three groups of four records for the damped effect. */
void func_151875E0(f32 x, f32 y, f32 z, s32 step, s32 lifetime, s32 mask, f32 radial, f32 axial) {
    TimedDampedEffect1B1600 *effect;
    s32 i;

    effect = func_15167A68(6, 0, sizeof(*effect), 1, 255, 1);
    if (effect != NULL) {
        effect->records = (DampedEffectRecord1B1600 *)allocate_memory(sizeof(*effect->records) * 12, 1, 2, 1);
        if (effect->records == NULL) {
            func_1516972C((struct102 *)effect);
            return;
        }
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->age = 0;
        effect->lifetime = lifetime;
        effect->radialScale = radial;
        effect->axialScale = axial;

        /* Retail converts wrapped unsigned angles to float, including negative offsets. */
        for (i = 0; i < 12; i++) {
            if (i < 4) {
                effect->records[i].rx = 7 - ((u32)func_150ADA20() & 15);
                effect->records[i].ry = 0.0f;
                effect->records[i].rz = ((u32)func_150ADA20() & 63) + (i * 90 - 30);
                effect->records[i].alternate = 0;
            } else if (i < 8) {
                effect->records[i].rx = 0.0f;
                effect->records[i].ry = ((u32)func_150ADA20() & 63) + (i * 90 - 570);
                effect->records[i].rz = 7 - ((u32)func_150ADA20() & 15);
                effect->records[i].alternate = 0;
            } else {
                effect->records[i].rx = ((u32)func_150ADA20() & 63) + (i * 90 - 30);
                effect->records[i].ry = 97 - ((u32)func_150ADA20() & 15);
                effect->records[i].rz = 0.0f;
                effect->records[i].alternate = 1;
            }
            if (step >= 4) {
                effect->records[i].baseIncrement = (u32)func_150ADA20() % (step >> 2) + step;
            } else {
                effect->records[i].baseIncrement = step;
            }
            effect->records[i].accumulated = (u32)func_150ADA20() & 15;
            effect->records[i].elapsed = 0;
            effect->records[i].duration = lifetime - (func_150ADA20() & mask);
        }
    }
}

/* Advance twelve damped records; release the buffer and actor after expiry. */
void func_15187978(struct102 *input) {
    TimedDampedEffect1B1600 *effect = (TimedDampedEffect1B1600 *)input;
    DampedEffectRecord1B1600 *record;
    s32 offset;

    if (effect->age < 0) {
        func_10004074(effect->records);
        func_1516972C(input);
    } else {
        effect->age += (u32)D_800BE9E4;
        if (effect->age > effect->lifetime) {
            effect->age = -10;
        } else if (effect->age >= 0) {
            for (offset = 0; offset < 0x780; offset += 0xA0) {
                record = (DampedEffectRecord1B1600 *)((u8 *)effect->records + offset);
                if (record->elapsed < record->duration) {
                    record->elapsed += (u32)D_800BE9E4;
                    record = (DampedEffectRecord1B1600 *)((u8 *)effect->records + offset);
                    if (record->elapsed > record->duration) {
                        record->elapsed = record->duration;
                        record = (DampedEffectRecord1B1600 *)((u8 *)effect->records + offset);
                    }
                    record->accumulated += record->baseIncrement -
                        (record->baseIncrement / 3.0f) * record->elapsed / record->duration;
                }
            }
        }
    }
}

extern u8 D_800BE9C0;
extern Vtx D_8008D538[];
void func_150A7DA0(f32 [4][4], f32, f32, f32);
void guMtxF2L2(f32 [4][4], Mtx *);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_15187D6C(f32 [4][4], f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);

/* Draw the twelve damped records in the active matrix buffer. */
Gfx *func_15187A98(Gfx *dl, void *input, s16 view) {
    s32 i;
    TimedDampedEffect1B1600 *effect = input;
    f32 transform[4][4];
    f32 rotation[4][4];
    s32 alpha;

    if (effect->age >= 0) {
        func_150A7DA0(transform, effect->x, effect->y, effect->z);
        guMtxF2L2(transform, &effect->matrices[D_800BE9C0]);
        for (i = 0; i < 12; i++) {
            gSPMatrix(dl++, &effect->matrices[D_800BE9C0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            func_150A7DA0(transform, effect->records[i].accumulated, 0.0f, 0.0f);
            transform[0][0] *= effect->axialScale;
            transform[1][1] *= effect->radialScale;
            transform[2][2] *= effect->radialScale;
            if (!effect->records[i].alternate) {
                func_150A8050(rotation, effect->records[i].rx, effect->records[i].ry, effect->records[i].rz);
            } else {
                func_15187D6C(rotation, effect->records[i].rx, effect->records[i].ry, effect->records[i].rz);
            }
            func_150A7A48(transform, rotation, transform);
            guMtxF2L(transform, &effect->records[i].matrices[D_800BE9C0]);
            alpha = (effect->records[i].duration - effect->records[i].elapsed) * 255 / effect->records[i].duration;
            gDPSetPrimColor(dl++, 1, 0, 255, 255, 255, alpha);
            gSPMatrix(dl++, &effect->records[i].matrices[D_800BE9C0], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
            gSPVertex(dl++, D_8008D538, 4, 0);
            gSP1Triangle(dl++, 0, 1, 2, 0);
            gSP1Triangle(dl++, 0, 1, 3, 0);
            gSP1Triangle(dl++, 0, 2, 3, 0);
        }
    }
    return dl;
}

/* Construct the alternate Euler rotation matrix. */
void func_15187D6C(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 sx, cx, sy, sz, cy, cz, t;
    x *= D_8008D578; y *= D_8008D578; z *= D_8008D578;
    sx = sinf(x); cx = cosf(x);
    sy = sinf(y); cy = cosf(y);
    sz = sinf(z); cz = cosf(z);
    func_151EFE00(m);
    t = sx * sy;
    m[1][2] = sx;
    m[0][0] = cy * cz - t * sz;
    m[0][1] = cy * sz + t * cz;
    m[0][2] = -sy * cx;
    m[1][0] = -cx * sz;
    m[1][1] = cx * cz;
    t = sx * cy;
    m[2][0] = sy * cz + t * sz;
    m[2][1] = sy * sz - t * cz;
    m[2][2] = cx * cy;
}
