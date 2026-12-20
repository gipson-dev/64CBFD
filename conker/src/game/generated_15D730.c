#include <ultra64.h>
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


#pragma GLOBAL_ASM("asm/nonmatchings/generated_15D730/func_15130280.s")


void *func_15130374(void *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    return func_15130280(arg0, arg1, 0, arg2, arg3, arg4);
}

void *func_151303BC(void *arg0, u8 arg1, s32 arg2) {
    return func_15130374(arg0, arg1, arg2, 0xFF, 0);
}

typedef struct {
    f32 x, y, z;
} Vec151303EC;
typedef struct {
    u8 pad[26];
    s16 life;
    s32 frame, step;
    u8 pad36[7], alpha, pad44, sprite;
    s16 fade, decay, resize;
    f32 rate, width, height;
    Vec151303EC pos;
    u8 pad76[12];
    Vec151303EC velocity;
    f32 gravity;
    u32 flags;
    u8 pad108[6];
    s8 update, finish;
} Particle151303EC;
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


s32 func_15130A9C() {
    return 0;
}

void func_1513137C(s16 *, s16 *, s16 *, s16 *, u8 *);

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

/* Write the two phase-driven offsets, then advance the byte phases by the live tick count. */
void func_15131828(u8 *record, f32 *amplitudes, u8 *phases, u8 *rates) {
    f32 sample;

    sample = func_151423D8((u8)(phases[0] - 0x40));
    *(f32 *)(record + 0x4C) = sample * amplitudes[0];
    sample = func_151423D8((u8)(phases[1] - 0x40));
    *(f32 *)(record + 0x54) = sample * amplitudes[1];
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
    f32 contact[3];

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
                contact[0] = point[0];
                contact[2] = point[2];
                contact[1] = ((HeightResult71820 *)((u8 *)record + 0x80))->height;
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
    f32 sample;

    phases[0] += rates[0] * (u32)D_800BE9E4;
    phases[1] += rates[1] * (u32)D_800BE9E4;
    sample = func_151423D8((u8)(phases[0] - 0x40));
    *first = sample * amplitudes[0] + base;
    sample = func_151423D8((u8)(phases[1] - 0x40));
    *second = sample * amplitudes[1] + base;
}

void func_15131D4C(s32 arg0, u8 arg1) {
    ThreeWord15D730 tmp;

    tmp = *(ThreeWord15D730 *) D_800A37F0;
    func_15169260(&tmp, 3, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_15D730/func_15131D9C.s")

/* Update the paired scale, curve byte, and bounded timer. */
s32 func_15131DEC(u8 *record, s32 event) {
    f32 scale;
    f32 time;

    scale = sqrtf(*(f32 *)(record + 0xA8)) * *(f32 *)(record + 0xB0);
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
void *memcpy(void *, const void *, u32);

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
