#include <ultra64.h>
#include "functions.h"
#include "actor_commands.h"

extern u8 D_800BEAC0;
extern struct108 *D_800DBFF0;
extern f32 D_800BE6C0[], D_800BE6D0[];
extern f32 D_80096910, D_80096914, D_80096918, D_8009691C;
extern s8 D_800DCD30[][3];
f32 sinf(f32);
f32 cosf(f32);

/* Smooth the camera angles and pack a signed unit direction for this view. */
void func_1501B320(s32 view) {
    f32 x, z;
    f32 angle;
    /* Retain the stack copy across the first angle helper call. */
    volatile f32 blend;
    f32 pitch;
    f32 y, horizontal;
    f32 heading;

    if (!D_800BEAC0) {
        if (D_800DBFF0[view].unk698) {
            blend = D_80096910;
        } else if (D_800DBFF4.word) {
            blend = 1.0f;
        } else {
            blend = D_80096914;
        }
        /* Convert the vertical angle to a signed offset. */
        pitch = D_800DBFF0[view].unk388;
        heading = D_800DBFF0[view].unk380;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }

        D_800BE6C0[view] += (pitch - D_800BE6C0[view]) * blend;
        D_800BE6D0[view] += blend * func_15048A70(D_800BE6D0[view], heading);
        if (D_800BE6D0[view] < 0.0f) {
            D_800BE6D0[view] += 360.0f;
        } else if (D_800BE6D0[view] >= 360.0f) {
            D_800BE6D0[view] -= 360.0f;
        }

        /* Limit heading lag to a quarter turn before wrapping again. */
        angle = func_15048A70(D_800BE6D0[view], heading);
        if (fabsf(angle) > 90.0f) {
            D_800BE6D0[view] = heading - (angle < 0 ? -1 : 1) * 90.0f;
        }
        if (D_800BE6D0[view] < 0.0f) {
            D_800BE6D0[view] += 360.0f;
        } else if (D_800BE6D0[view] >= 360.0f) {
            D_800BE6D0[view] -= 360.0f;
        }

        /* Truncate each signed component after scaling to byte range. */
        angle = D_800BE6C0[view] * D_80096918;
        y = -sinf(angle);
        horizontal = cosf(angle);
        angle = D_800BE6D0[view] * D_8009691C;
        x = sinf(angle) * horizontal;
        z = cosf(angle) * horizontal;
        D_800DCD30[view][0] = (s32)(x * 127.0f);
        D_800DCD30[view][1] = (s32)(y * 127.0f);
        D_800DCD30[view][2] = (s32)(z * 127.0f);
    }
}

void func_1501B640(s32 arg0) {
    func_1501B320(arg0);
}

typedef struct {
    u8 pad0[4];
    u8 model;
    u8 pad5[0x1C3];
    u8 bank;
    u8 pad1C9[0xC3];
    Vtx *vertices[][2];
} PaletteModel487D0;

typedef struct {
    u8 r, g, b;
} PaletteColor487D0;

extern u8 D_800BE9C0;
extern u16 D_800C57A0[];
extern u8 D_80096920[];
extern PaletteColor487D0 *D_80084040[];

/* Blend tagged vertex colors using one shared weight or one per palette. */
void func_1501B660(PaletteModel487D0 *model, f32 *weights, s32 perGroup) {
    Vtx *vertices;
    s32 vertexIndex;
    s32 previous;
    s32 length;
    s32 group;
    PaletteColor487D0 *first;
    PaletteColor487D0 *next;
    u8 index;
    f32 value, step;
    u8 r, g, b;
    f32 fraction;

    vertices = model->vertices[model->bank][D_800BE9C0];
    if (vertices != NULL) {
        previous = -1;
        for (vertexIndex = 0; vertexIndex < D_800C57A0[model->model]; vertexIndex++) {
            if (vertices[vertexIndex].v.flag & 0x7F00) {
                group = (vertices[vertexIndex].v.flag & 0x7F00) >> 8;
                /* Only a valid group fills the cache. Untagged vertices leave it intact. */
                if (group != previous) {
                    if (group >= 6) {
                        continue;
                    }
                    previous = group;
                    group--;
                    length = D_80096920[group];
                    step = 1.0f / (length - 1);
                    value = perGroup ? weights[group] : weights[0];
                    index = value / step;
                    fraction = (value - index * step) / step;
                    first = D_80084040[group] + index;
                    next = D_80084040[group] + (index + 1);
                    r = (next->r - first->r) * fraction + first->r;
                    g = (next->g - first->g) * fraction + first->g;
                    b = (next->b - first->b) * fraction + first->b;
                }
                vertices[vertexIndex].v.cn[0] = r;
                vertices[vertexIndex].v.cn[1] = g;
                vertices[vertexIndex].v.cn[2] = b;
            }
        }
    }
}
