#include <ultra64.h>
#include "particle_update.h"
extern f32 D_800BE9A4;
typedef struct { s32 a, b, c; } ThreeWord15D730;
void func_15169260(void *, s32, s32, u8);
void *func_15130280(void *, u8, void *, s32, u8, s32);
extern u8 D_800A37F0[];
extern void (*D_80089844[])();
extern void (*D_80089814[])();
extern void (*D_80089878[])(u8 *, s32, u8);
extern s32 D_800BE9E4;

/* Recovered routines and remaining placeholders from asm/15D730.s. */

void func_151318E8(f32 *, f32);

void func_15131918(f32 *, f32);
void func_15131958(f32 *, f32);

#include "structs.h"

typedef struct {
    u8 reserved[0x3C];
    f32 extent;
    f32 position[3];
    u8 reserved4C[0xC];
    f32 velocity[3];
    f32 verticalAcceleration;
    u32 flags;
} BounceRecord15D730;

typedef struct {
    u8 flags;
    s8 kind;
    u8 reserved[2];
    f32 damping;
} BounceResponse15D730;

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
extern f32 D_800A3844;
s32 func_1514672C(struct17 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
extern s32 (*D_80089874[])(BounceRecord15D730 *, void *, f32 *, BounceResponse15D730 *);

s32 func_151319C4(BounceRecord15D730 *, void *, BounceResponse15D730 *);


void *func_15167A68(s32, s32, s32, s32, u8, u8);
void *memcpy(void *, const void *, u32);

/* Reserve the fixed particle record followed by the caller's payload. */
void *func_15130280(void *request, u8 type, void *surface, s32 extraBytes, u8 slot, s32 context) {
    u8 *particle;
    s32 category;

    switch (type) {
        case 0:
            category = 0x2B;
            break;
        case 1:
            category = 0x52;
            break;
        case 2:
            category = 0x47;
            break;
        default:
            category = 0x2B;
            break;
    }
    particle = func_15167A68(category, context, (s32)((u32)extraBytes + 0xA8U), 1, slot, 1);
    if (particle == NULL) {
        return NULL;
    }
    memcpy(particle + 0x10, request, 0x70);
    if (surface != NULL) {
        *(HeightResult71820 *)(particle + 0x80) = *(HeightResult71820 *)surface;
    } else {
        particle[0x9C] = 0;
    }
    return particle;
}


void *func_15130374(void *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    return func_15130280(arg0, arg1, 0, arg2, arg3, arg4);
}

void *func_151303BC(void *arg0, u8 arg1, s32 arg2) {
    return func_15130374(arg0, arg1, arg2, 0xFF, 0);
}


typedef struct {
    u8 count, pad[11];
} ParticleSprite151303EC;
extern ParticleSprite151303EC D_80090B64[];
extern s32 (*D_80089760[])(Particle151303EC *, Vec151303EC *);
extern void (*D_80089800[])(Particle151303EC *);
void func_1516972C(void *);
/* Integrate a particle, advance its fixed-point animation and dispatch its callbacks. */
void func_151303EC(Particle151303EC *p) {
    /* Preserve the retail stack offset of the pre-integration position. */
    u32 reserved;
    Vec151303EC prev;
    u8 done = 0;

    s32 value, limit;
    if (p->flags & 1) {
        p->life -= D_800BE9E4;
        if (p->life < 0) {
            done = 1;
        }
    }
    if (p->flags & 2) {
        p->velocity.y += p->gravity * D_800BE9A4;
    }
    prev = p->pos;
    if (p->flags & 4) {
        p->pos.x += p->velocity.x * D_800BE9A4;
        p->pos.y += p->velocity.y * D_800BE9A4;
        p->pos.z += p->velocity.z * D_800BE9A4;
    }
    if (p->flags & 0x200) {
        s16 remaining = p->life;
        if (remaining < p->fade) {
            value = (s16)(remaining * p->decay);
            if (value < p->alpha) {
                p->alpha = value;
            }
        }
    }
    if ((p->flags & 0x400) && p->life < p->resize) {
        if (p->flags & 0x800) {
            value = D_800BE9E4;
            if (p->flags & 0x80000) {
                for (; value != 0; value--) {
                    p->width *= p->rate;
                }
            } else if (p->flags & 0x100000) {
                for (; value != 0; value--) {
                    p->height *= p->rate;
                }
            } else {
                for (; value != 0; value--) {
                    p->width *= p->rate;
                    p->height *= p->rate;
                }
            }
        } else {
            if (!(p->flags & 0x80000)) {
                p->height += p->rate * D_800BE9E4;
            }
            if (!(p->flags & 0x100000)) {
                p->width += p->rate * D_800BE9E4;
            }
        }
    }
    if (!done && p->step) {
        u8 count = D_80090B64[p->sprite].count;

        /* Retail wraps at the last fractional frame, not at count << 16. */
        limit = (count << 16) - 1;
        p->frame += p->step * D_800BE9E4;
        if (p->frame > limit) {
            if (p->flags & 16) {
                done = 1;
            } else if (p->flags & 8) {
                p->frame = limit - p->frame % limit;
                p->step = -p->step;
            } else {
                do {
                    p->frame -= limit;
                } while (p->frame > limit);
            }
        } else if (p->frame < 0) {
            if (p->flags & 32) {
                done = 1;
            } else if (p->flags & 8) {
                p->frame = (-p->frame) % limit;
                p->step = -p->step;
            } else {
                do {
                    p->frame += limit;
                } while (p->frame < 0);
            }
        }
    }
    if (p->update != -1 && !done) {
        if (!D_80089760[p->update](p, &prev)) {
            done = 1;
        }
    }
    if (done) {
        if (p->finish != -1) {
            D_80089800[p->finish](p);
        }
        func_1516972C(p);
    }
}


typedef struct {
    u8 pad0[0x10];
    u32 geometry0, geometry1;
    u16 material;
    s16 life;
    s32 frame;
    u8 pad20[11], alpha, opacity, texture;
    u8 pad2E[10];
    f32 width, height;
    struct17 pos, offset;
    u8 pad58[16];
    u32 flags;
    s16 *owner;
    u8 modes[4];
    s8 filter;
    u8 pad75, views, pad77;
    s16 minimum;
    u16 pad7A;
    f32 maximum;
} ParticleDraw15D730;

typedef struct {
    u8 pad0[0x1C];
    f32 scaleX, scaleY, top, bottom, left, right;
    u8 pad34[0x10];
    struct { s16 scaleZ, pad[3], centerZ, tail[3]; } depth[2];
    u8 pad64[0x11C];
} ParticleView15D730;

typedef struct {
    u32 unk0;
    u8 unk4, pad5;
    u16 unk6, unk8;
    u8 unkA, unkB;
} GameTextureSource;

extern s32 (*D_80089804[])(ParticleDraw15D730 *, s16);
extern ParticleView15D730 *D_800BE628;
extern f32 D_800A37FC;
extern u8 D_800BE9C0;
extern GameTextureSource D_80090B60[];
extern u32 D_800D2C9C, D_800A4AC8[][2];

void func_1513137C(s16 *, s16 *, s16 *, s16 *, u8 *);
void func_1513164C(s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, u8 *);
s32 func_15144CEC(struct17 *, f32 *, f32 *, f32 *, f32 *, u8);
void func_1515E888(s32, s32, s32, s32, s32, u8 *, s32, u32);
Gfx *func_15142E24(Gfx *, GameTextureSource *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Project a particle into the selected view and draw a depth-tested texture rectangle. */
Gfx *func_15130A9C(Gfx *dl, ParticleDraw15D730 *p, s16 view) {
    f32 scale;
    struct17 pos;
    u8 sync;
    u8 mode, material;
    s16 red, green, blue, alpha;
    s16 envR, envG, envB, envA;
    f32 screen[2], z, w, reciprocal;
    f32 halfWidth, halfHeight;
    f32 xl, yl, xh, yh;
    f32 width, height;
    f32 texWidth, texHeight;
    Gfx *result;

    /* Apply both the particle and optional owner view masks. */
    if ((p->flags & 0x40000) && !(p->views & (1 << view))) return dl;
    sync = 1;
    mode = p->material & 0xFF;
    material = (p->material & 0xFF00) >> 8;
    if ((p->flags & 0x8000) && p->filter != -1 && !D_80089804[p->filter](p, view)) return dl;
    if ((p->flags & 0x20000) && p->owner && !(p->owner[1] & (1 << view))) return dl;

    if (p->flags & 0x1000) {
        pos.unk0 = p->pos.unk0 + p->offset.unk0;
        pos.unk4 = p->pos.unk4 + p->offset.unk4;
        pos.unk8 = p->pos.unk8 + p->offset.unk8;
    } else {
        pos = p->pos;
    }
    /* Keep texture coordinates and gradients local to projection and drawing. */
    {
        s32 s, t, dsdx, dtdy;

        if (func_15144CEC(&pos, screen, &z, &w, &reciprocal, view)) {
            scale = D_800A37FC;
#if defined(__sgi) && !defined(__GNUC__)
            /* Load the projection scale before computing the screen extents. */
computeParticleExtents: ;
#endif
            halfWidth = p->width * reciprocal * D_800BE628[view].scaleX * scale;
            halfHeight = p->height * reciprocal * D_800BE628[view].scaleY * scale;
            if (p->flags & 0x200000) {
                if (halfWidth > p->maximum) halfWidth = p->maximum;
                if (halfHeight > p->maximum) halfHeight = p->maximum;
            }
            if (p->flags & 0x400000) {
                if (halfWidth < p->minimum) halfWidth = p->minimum;
                if (halfHeight < p->minimum) halfHeight = p->minimum;
            }
            if (screen[0] + halfWidth >= D_800BE628[view].left &&
                screen[0] - halfWidth <= D_800BE628[view].right &&
                screen[1] + halfHeight >= D_800BE628[view].top &&
                screen[1] - halfHeight <= D_800BE628[view].bottom) {
                /* The SDK rectangle uses quarter pixels and signed 10.5 texture origins. */
                xl = (screen[0] - halfWidth) * 4.0f;
                yl = (screen[1] - halfHeight) * 4.0f;
                xh = (screen[0] + halfWidth) * 4.0f;
                yh = (screen[1] + halfHeight) * 4.0f;
                if (sync) {
                    gDPPipeSync(dl++);
                    sync = 0;
                }
                gDPSetPrimDepth(dl++, (s32)((D_800BE628[view].depth[D_800BE9C0].centerZ +
                    z * reciprocal * D_800BE628[view].depth[D_800BE9C0].scaleZ) * 32.0f), 0);
                texWidth = (u32)D_80090B60[p->texture].unk6;
                texHeight = (u32)D_80090B60[p->texture].unk8;
                width = xh - xl;
                height = yh - yl;
                dsdx = width > 0.0f ? (s32)(4096.0f * texWidth / width) : 0;
                dtdy = height > 0.0f ? (s32)(4096.0f * texHeight / height) : 0;
                s = 0;
                t = 0;
                if (p->flags & 0x40) {
                    s = (D_80090B60[p->texture].unk6 - 1U) << 5;
                    dsdx = (0U - (u32)dsdx) & 0xFFFF;
                }
                if (p->flags & 0x80) {
                    t = (D_80090B60[p->texture].unk8 - 1U) << 5;
                    dtdy = (0U - (u32)dtdy) & 0xFFFF;
                }
                /* Dynamic lighting replaces only the environment RGB channels. */
                if (p->flags & 0x10000) {
                    u8 rgb[3];

                    func_1513137C(&red, &green, &blue, &alpha, (u8 *)p);
                    func_1515E888(view, pos.unk0, pos.unk4, pos.unk8, 255, rgb, 0, 0);
                    envR = rgb[0];
                    envG = rgb[1];
                    envB = rgb[2];
                    envA = p->alpha;
                } else {
                    func_1513164C(&red, &green, &blue, &alpha, &envR, &envG, &envB, &envA, (u8 *)p);
                }
                dl = func_1513F4E4(dl, material, &sync);
                dl = func_15142B7C(dl, p->geometry0, p->geometry1 | 0x10000 | 0x100000);
                dl = func_15142CF0(dl, 0, 0, red, green, blue, alpha, &sync);
                dl = func_15142C10(dl, envR, envG, envB, envA, &sync);
                dl = func_15142E24(dl, &D_80090B60[p->texture], p->frame, 2,
                    0, 0, p->texture, 0, NULL, &sync, (p->flags & 0x800000) ? 62 : 3);
                dl = func_15142FBC(dl,
                    ((p->flags & 0x100) ? 0x100000 : 0) | D_800D2C9C | 0x2CA0,
                    4 | D_800A4AC8[mode][1] | D_800A4AC8[mode][0], &sync);
                gSPScisTextureRectangle(dl++, (s32)xl, (s32)yl, (s32)xh, (s32)yh,
                    G_TX_RENDERTILE, s, t, dsdx, dtdy);
            }
        }
    }
    result = dl;
    return result;
}

/* Select base color channels while preserving ordered, potentially aliased stores. */
void func_1513137C(s16 *red, s16 *green, s16 *blue, s16 *alpha, register u8 *record) {
    switch (record[0x70]) {
        case 1:
            *blue = 0;
            *red = *green = *blue;
            *alpha = (record[0x2B] * record[0x27]) >> 8;
            break;
        case 2:
            *red = record[0x24];
            *green = record[0x25];
            *blue = record[0x26];
            *alpha = (record[0x2B] * record[0x27]) >> 8;
            break;
        case 3:
            *red = record[0x28];
            *green = record[0x29];
            *blue = record[0x2A];
            *alpha = (record[0x2B] * record[0x27]) >> 8;
            break;
        case 4:
        case 6:
            *alpha = 0;
            *red = *green = *blue = *alpha;
            break;
        case 5:
            *blue = 0;
            *red = *green = *blue;
            *alpha = record[0x2B];
            break;
        case 7:
            *red = record[0x24];
            *green = record[0x25];
            *blue = record[0x26];
            *alpha = record[0x2B];
            break;
        case 8:
            *red = record[0x24];
            *green = record[0x25];
            *blue = record[0x26];
            *alpha = 0;
            break;
        default:
            *red = (record[0x2C] * record[0x24]) >> 8;
            *green = (record[0x2C] * record[0x25]) >> 8;
            *blue = (record[0x2C] * record[0x26]) >> 8;
            *alpha = 0;
            break;
    }
}

/* Select the record's color mode and write four halfword output channels. */
void func_15131514(s16 *red, s16 *green, s16 *blue, s16 *alpha, register u8 *record) {
    switch (record[0x71]) {
        case 1:
        case 5:
            *blue = 0;
            *red = *green = *blue;
            *alpha = 0;
            break;
        case 2:
            *red = *green = *blue = record[0x2C];
            *alpha = 0;
            break;
        case 8:
            *blue = 0;
            *red = *green = *blue;
            *alpha = record[0x2B];
            break;
        case 3:
            *red = record[0x24];
            *green = record[0x25];
            *blue = record[0x26];
            *alpha = 0;
            break;
        case 4:
        case 6:
            *red = record[0x28];
            *green = record[0x29];
            *blue = record[0x2A];
            *alpha = record[0x2B];
            break;
        case 7:
            *red = *green = *blue = record[0x2C];
            *alpha = record[0x2B];
            break;
        case 9:
            *red = record[0x24];
            *green = record[0x25];
            *blue = record[0x26];
            *alpha = record[0x2B];
            break;
        default:
            *red = *green = *blue = record[0x2C];
            *alpha = (record[0x2B] * record[0x27]) >> 8;
            break;
    }
}

void func_1513164C(s16 *baseRed, s16 *baseGreen, s16 *baseBlue, s16 *baseAlpha,
                   s16 *colorRed, s16 *colorGreen, s16 *colorBlue, s16 *colorAlpha,
                   u8 *record) {
    func_15131514(colorRed, colorGreen, colorBlue, colorAlpha, record);
    func_1513137C(baseRed, baseGreen, baseBlue, baseAlpha, record);
}

s32 func_151316AC(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0;

    func_151318E8((f32 *)(temp_a2 + 0x58), *(f32 *)(temp_a2 + 0xA8));
    return 1;
}

s32 func_151316DC(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0;

    func_15131918((f32 *) (temp_a2 + 0x58), *(f32 *) (temp_a2 + 0xA8));
    return 1;
}

s32 func_1513170C(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0;

    func_15131958((f32 *) (temp_a2 + 0x58), *(f32 *) (temp_a2 + 0xA8));
    return 1;
}

void func_1513173C() {
    func_15169804();
}

void func_1513175C(u8 *arg0) {
    func_15169824(arg0);
}

s32 func_1513177C(u8 *arg0) {
    s32 idx = (*(u32 *) (arg0 + 0x68) & 0x4000) ? *(arg0 + 0x75) : 0;

    D_80089814[idx]();
}

s32 func_151317C8(u8 *arg0) {
    s32 idx = (*(u32 *) (arg0 + 0x68) & 0x4000) ? *(arg0 + 0x75) : 0;

    D_80089844[idx]();
}

s32 func_15131814(s32 arg0, s32 arg1) {
    return 0;
}

f32 func_151423D8(u8);

/* IDO schedules the cosine call before loading the amplitude. On other
 * compilers sequence the lookup explicitly so a changed amplitude is observed. */
#if defined(__sgi) && !defined(__GNUC__)
#define scaledPhaseOffset(phase, amplitude) \
    (*(amplitude) * func_151423D8((u8)((phase) - 0x40)))
#else
static f32 scaledPhaseOffset(u8 phase, const f32 *amplitude) {
    f32 sample = func_151423D8((u8)(phase - 0x40));

    return sample * *amplitude;
}
#endif

/* Write the two phase-driven offsets, then advance the byte phases by the live tick count. */
void func_15131828(u8 *record, f32 *amplitudes, u8 *phases, u8 *rates) {
    *(f32 *)(record + 0x4C) = scaledPhaseOffset(phases[0], &amplitudes[0]);
    *(f32 *)(record + 0x54) = scaledPhaseOffset(phases[1], &amplitudes[1]);
    phases[0] += rates[0] * (u32)D_800BE9E4;
    phases[1] += rates[1] * (u32)D_800BE9E4;
}

/* The mixed pointer/float ABI carries arg1's raw bits in a1. */
void func_151318E8(f32 *arg0, f32 arg1) {
    s32 count = D_800BE9E4;

    while (count > 0) {
        arg0[1] *= arg1;
        count--;
    }
}

void func_15131918(f32 *arg0, f32 arg1) {
    s32 count = D_800BE9E4;

    while (count > 0) {
        arg0[0] *= arg1;
        arg0[2] *= arg1;
        count--;
    }
}

void func_15131958(f32 *arg0, f32 arg1) {
    s32 count = D_800BE9E4;

    while (count > 0) {
        arg0[0] *= arg1;
        arg0[1] *= arg1;
        arg0[2] *= arg1;
        count--;
    }
}

void func_151319A4(register u8 *arg0, register s32 arg1) {
    func_151319C4((BounceRecord15D730 *)arg0, (void *)arg1, (BounceResponse15D730 *)(arg0 + 0xA8));
}

/* Probe the response plane and dispatch its live collision callback. */
s32 func_151319C4(BounceRecord15D730 *record, void *surface, BounceResponse15D730 *response) {
    u8 result = 1;
    f32 point[3];

    if (response->flags & 1) {
        if (response->kind != -1 && D_80089874[response->kind] != NULL &&
            record->position[1] < ((f32 *)surface)[1]) {
            point[0] = record->position[0];
            point[1] = ((f32 *)surface)[1];
            point[2] = record->position[2];
            if (!func_1514672C((struct17 *)point)) {
                return 0;
            }
            if (func_15046C80(point, 0,
                             record->position[1] - record->extent * D_800A3844,
                             (HeightResult71820 *)((u8 *)record + 0x80))) {
                f32 contact[3];

                contact[0] = point[0];
                contact[1] = ((HeightResult71820 *)((u8 *)record + 0x80))->height;
                contact[2] = point[2];
                result = D_80089874[response->kind](record, surface, contact, response);
            }
        }
    }
    return result;
}

void func_15131AFC(u8 *arg0, s32 arg1) {
    func_15131958((f32 *) (arg0 + 0x58), *(f32 *) (arg0 + 0xA8));
    func_151319C4((BounceRecord15D730 *)arg0, (void *)arg1, (BounceResponse15D730 *)(arg0 + 0xB0));
}

void func_15131B3C(u8 *arg0, s32 arg1) {
    func_15131918((f32 *) (arg0 + 0x58), *(f32 *) (arg0 + 0xA8));
    func_151319C4((BounceRecord15D730 *)arg0, (void *)arg1, (BounceResponse15D730 *)(arg0 + 0xB0));
}

extern f32 D_800A3848, D_800A384C;
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Reflect and damp collision velocity, then settle motion below the threshold. */
s32 func_15131B7C(BounceRecord15D730 *record, void *surface, f32 *point, BounceResponse15D730 *response) {
    record->position[1] = point[1] + record->extent * D_800A3848;
    record->velocity[0] *= response->damping;
    record->velocity[1] *= -response->damping;
    record->velocity[2] *= response->damping;
    if (fabsf(record->velocity[1]) < D_800A384C) {
        record->velocity[0] = 0.0f;
        record->velocity[1] = 0.0f;
        record->velocity[2] = 0.0f;
        record->verticalAcceleration = 0.0f;
        response->flags &= ~1;
        record->flags &= ~6;
    }
    return 1;
}

void func_15131C2C(u8 *arg0, s32 arg1, u8 arg2) {
    void (*callback)(u8 *, s32, u8);

    if ((*(u32 *)(arg0 + 0x68) & 0x4000) != 0) {
        callback = D_80089878[arg0[0x75]];
        if (callback != NULL) {
            callback(arg0, arg1, arg2);
        }
    }
}

/* Advance the byte phases, then write their scaled offsets around the base. */
void func_15131C84(u8 *phases, s8 *rates, f32 base, f32 *amplitudes,
                  f32 *first, f32 *second) {
    phases[0] += rates[0] * (u32)D_800BE9E4;
    phases[1] += rates[1] * (u32)D_800BE9E4;
    *first = scaledPhaseOffset(phases[0], &amplitudes[0]) + base;
    *second = scaledPhaseOffset(phases[1], &amplitudes[1]) + base;
}

#ifdef scaledPhaseOffset
#undef scaledPhaseOffset
#endif

void func_15131D4C(s32 arg0, u8 arg1) {
    ThreeWord15D730 tmp;

    tmp = *(ThreeWord15D730 *) D_800A37F0;
    func_15169260(&tmp, 3, arg0, arg1);
}

typedef struct {
    u8 phases[2];
    s8 rates[2];
    f32 base;
    f32 amplitudes[2];
} ScaleMotion15131D9C;

/* Advance both scale phases and keep the particle active. */
s32 func_15131D9C(Particle151303EC *particle, Vec151303EC *previous) {
    ScaleMotion15131D9C *motion = (ScaleMotion15131D9C *)((u8 *)particle + 0xA8);

    func_15131C84(motion->phases, motion->rates, motion->base, motion->amplitudes,
                  &particle->width, &particle->height);
    return 1;
}

/* Update the paired scale, curve byte, and bounded timer. */
s32 func_15131DEC(u8 *record, s32 event) {
    f32 scale;
    f32 time;

    scale = *(f32 *)(record + 0xB0) * sqrtf(*(f32 *)(record + 0xA8));
    *(f32 *)(record + 0x3C) = scale;
    *(f32 *)(record + 0x38) = scale;
    time = *(f32 *)(record + 0xA8);
    record[0x2B] = (u32)(*(f32 *)(record + 0xB4) -
                         *(f32 *)(record + 0xB8) * time * time);
    *(f32 *)(record + 0xA8) += D_800BE9A4;
    if (*(f32 *)(record + 0xAC) < *(f32 *)(record + 0xA8)) {
        return 0;
    }
    return 1;
}

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    struct17 first, second, third;
    f32 acceleration;
    u32 flags58, zero5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 value66, pad67;
    u8 pad68[8];
} EffectDefinition15131EE4;
typedef struct { f32 time, duration, scale, opacity, falloff; } Fade15131EE4;
extern f32 D_800A3850;
extern struct17 D_800A5480;
s32 func_150ADA20(void);
f32 func_150ADA68(void);

/* Create an effect whose scale and quadratic fade are advanced by func_15131DEC. */
u8 *func_15131EE4(struct17 *position, f32 scale, u8 priority, s32 context) {
    EffectDefinition15131EE4 p;
    Fade15131EE4 fade;
    u8 *effect;
    s32 mirror;
    s32 flip;

    fade.time = 0.0f;
    fade.scale = D_800A3850 * scale;
    fade.duration = func_150ADA68() * 2.0f + 5.0f;
    fade.opacity = func_150ADA68() * 15.0f + 240.0f;
    fade.falloff = fade.opacity / (fade.duration * fade.duration);
    p.rgba18[3] = (u32)fade.opacity;
    p.paletteIndex = 105;
    p.code08 = 0x4417;
    p.flags00 = 0x200004;
    p.zero04 = 1;
    p.zero0C = 0;
    p.zero10 = 0;
    p.rgba18[0] = 255;
    p.rgba18[1] = 255;
    p.rgba18[2] = 255;
    p.rgba14[3] = 255;
    p.rgba14[0] = 255;
    p.rgba14[1] = 255;
    p.rgba14[2] = 255;
    p.value1C = 255;
    p.first = *position;
    p.second = D_800A5480;
    p.value1E = 1;
    p.value20 = 255;
    p.value22 = 1;
    p.scale = 1.0f;
    flip = (func_150ADA20() & 1) ? 0x40 : 0;
    mirror = (func_150ADA20() & 1) ? 0x80 : 0;
    p.flags58 = mirror | 0x4C000 | flip;
    p.value60 = 6;
    p.value61 = 6;
    p.value62 = 39;
    p.value63 = -1;
    p.value64 = -1;
    p.value65 = 0;
    p.zero5C = 0;
    p.value66 = 255;
    p.third = D_800A5480;
    p.lifetime = 300;
    p.extentX = p.extentY = p.acceleration = 0.0f;
    effect = func_15130280(&p, 1, NULL, sizeof(fade), priority, context);
    if (effect != NULL) {
        memcpy(effect + 0xA8, &fade, sizeof(fade));
    }
    return effect;
}
