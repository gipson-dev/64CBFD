#include <ultra64.h>

extern u8 D_800BE9C0;
extern s32 D_800BE9E4, D_800BE9F0;
s32 allocate_memory(s32, s32, s32, s32);
s32 func_15195FB0(u8 *, s32, s32, s32, s32, s32, s32);
f32 func_150489B0(u8);
void func_1511CB2C(s32, f32 *);

extern f32 D_800A31F8, D_800A31FC;
extern s32 D_800902D8;
void func_15094AB8(Vtx *, s16 *, s32, f32, s32, s32);

typedef struct {
    u8 *phase;
    u16 angle, speed;
    f32 height;
    s32 handle;
    u8 fade, offset, pulse, lag;
    f32 rotation;
    s16 (*uv)[2];
} WaveSurfaceState;

typedef struct {
    u8 pad00[16];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Vtx *buffers[2], *base;
    u8 pad2C[0x46], variant, pad73[9];
    WaveSurfaceState *state;
    u8 pad80[10], alpha;
} WaveSurface;

/* Update the active mesh and rotate its cached UVs in the animated modes. */
void func_1511CB44(WaveSurface *mesh) {
    Vtx *dst;
    Vtx *src;
    s32 i;
    WaveSurfaceState *state;
    f32 scale, origin, distance;
    s32 fresh;
    f32 wave, y, z;
    u16 speed, half;
    u8 angle, shade, lag;
    f32 minimum, boundary;
    u8 framePad[8];
    s32 mode;
    s32 rotationPad; /* Align the three texture rotation arguments with retail. */
    f32 step = 0.0f;
    s32 width, height;

    if (D_800BE9F0 == 4) {
        mode = 0;
    } else if (D_800BE9F0 == 19) {
        mode = 1;
        if (mesh->variant == 254) {
            step = D_800A31F8;
            width = 32;
            height = 32;
        }
    } else {
        return;
    }
    func_1511CB2C((s32)mesh, &origin);
    origin -= mesh->z;
    if (mesh->state == NULL) {
        fresh = 1;
        mesh->state = (WaveSurfaceState *)allocate_memory(sizeof(WaveSurfaceState), 1, 0, 0);
        state = mesh->state;
        state->phase = (u8 *)allocate_memory(mesh->count, 1, 0, 0);
        if (step != 0.0f) {
            /* Rotate from the original texture coordinates, centered on (8192, 8192). */
            state->uv = (s16 (*)[2])allocate_memory(mesh->count * 4, 1, 0, 0);
            for (i = 0; i < mesh->count; i++) {
                state->uv[i][0] = mesh->base[i].v.tc[0] - 8192;
                state->uv[i][1] = mesh->base[i].v.tc[1] - 8192;
            }
            state->rotation = 0.0f;
        }
    } else {
        fresh = 0;
    }
    state = mesh->state;
    if (fresh) {
        if (mode == 0) {
            state->speed = 474;
            state->height = 100.0f;
            state->lag = 109;
            scale = D_800A31FC;
        } else {
            state->speed = 601;
            state->height = 36.0f;
            state->lag = 109;
            scale = 1.0f;
        }
        state->angle = 0;
        dst = mesh->buffers[D_800BE9C0];
        src = mesh->base;
        for (i = 0; i < mesh->count; i++, dst++, src++) {
            distance = origin - mesh->base[i].v.ob[2];
            state->phase[i] = (u32)(distance * scale);
            dst->v.ob[0] = src->v.ob[0] + mesh->x;
            dst->v.ob[2] = src->v.ob[2] + mesh->z;
        }
        /* Variant 242 keeps per-vertex shading. The other category 4 surfaces pulse alpha. */
        state->pulse = 0;
        state->fade = 0;
        if (D_800BE9F0 == 4 && mesh->variant != 242) {
            state->offset = mesh->variant == 241 ? 0 : 128;
            state->pulse = 1;
        }
        if (mode == 1) {
            state->handle = func_15195FB0((u8 *)mesh, D_800902D8, 0, 0, 0, 0, 8);
        }
    }
    dst = mesh->buffers[D_800BE9C0];
    src = mesh->base;
    minimum = 0.81f;
    boundary = 12000.0f;
    angle = state->angle >> 8;
    for (i = 0; i < mesh->count; i++, dst++, src++) {
        wave = func_150489B0(state->phase[i] + angle);
        y = src->v.ob[1] + mesh->y + wave * state->height;
        if (mode == 0) {
            z = src->v.ob[2] + mesh->z;
            /* Below the boundary the rescaled wave also drives the vertex shade. */
            if (z < boundary) {
                wave += 1.0f;
                wave *= 0.5f;
                distance = (z - boundary) * ((1.0f - minimum) * wave + minimum);
                z = boundary + distance;
                dst->v.ob[2] = z;
            }
        }
        dst->v.ob[1] = y;
        if (!state->pulse) {
            wave += 1.0f;
            shade = 32.5f * wave + 190.0f;
            dst->v.cn[0] = shade;
            dst->v.cn[1] = shade;
            dst->v.cn[2] = shade;
        }
    }
    speed = state->speed;
    if (mode == 0) {
        /* Modulate the phase speed with a delayed sample of the same wave. */
        half = state->speed >> 1;
        lag = state->lag;
        wave = func_150489B0((state->angle >> 8) + lag);
        speed = half + (wave + 1.0f) * 0.5f * half;
    }
    state->angle -= speed * D_800BE9E4;
    if (state->pulse) {
        state->fade += D_800BE9E4 * 2;
        mesh->alpha = (func_150489B0(state->fade + state->offset) + 1.0f) * 0.5f * 205.0f + 50.0f;
    }
    if (step != 0.0f) {
        func_15094AB8(mesh->buffers[D_800BE9C0], state->uv[0], mesh->count, state->rotation, width, height);
        state->rotation += step;
        if (state->rotation >= 360.0f) {
            state->rotation -= 360.0f;
        } else if (state->rotation < 0.0f) {
            state->rotation += 360.0f;
        }
    }
}
