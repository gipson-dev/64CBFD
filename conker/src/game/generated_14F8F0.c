#include <ultra64.h>
#include "structs.h"

extern struct17 D_800894C8;
extern f32 D_800894C0, D_800A3480, D_800A3484, D_800A3488, D_800A348C;
extern f32 D_800A3490, D_800A3494, D_800A3498;
void func_15123070(struct108 *);
void func_1512A390(void *);
void func_150491EC(struct17 *, struct17 *, struct17 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
f32 sqrtf(f32);
f32 sinf(f32);
f32 cosf(f32);
#pragma intrinsic (fabsf)
#define ORBIT(o) (*(f32 *)((u8 *)camera + (o)))
#define ACTOR(o) (((u8 *)camera->unk3D0)[o])
#define SPECIAL ACTOR(0x102)

/* Orbit the tracked actor and keep the camera above the terrain. */
void func_15122440(struct108 *camera) {
    struct17 target = D_800894C8;
    f32 horizontal;
    f32 heading;
    f32 pitch;
    f32 sine;
    f32 cosine;
    f32 z, y, x;
    f32 strength, damping;
    struct17 direction;

    heading = (*(f32 *)&ACTOR(0x40) + 90.0f) * D_800A3480;
    func_1512A390(camera);
    if (!(*(s32 *)((u8 *)camera + 0x5F0) & 1) && !SPECIAL) {
        heading = ORBIT(0x39C) - D_800A3484;
    }
    if (ORBIT(0x86C) != D_800A3488) pitch = ORBIT(0x86C);
    else if (!ACTOR(0x1CA)) pitch = 0.0f;
    else pitch = (SPECIAL ? 10.0f : 0.0f) + *(f32 *)&ACTOR(0xB8);
    if (SPECIAL) pitch *= 0.5f;
    pitch = pitch < -88.0f ? -88.0f : pitch > 88.0f ? 88.0f : pitch;
    if (fabsf(D_800894C0 - pitch) < 10.0f) pitch = D_800894C0;
    else D_800894C0 = pitch;
    pitch *= D_800A348C;
    func_15123070(camera);
    target.unk0 = (*camera->unk36C & 0x10) ? 150.0f : ORBIT(0x374);
    if (SPECIAL && !camera->unk3E8 && ORBIT(0x370) < ORBIT(0x374)) target.unk0 = ORBIT(0x370);
    horizontal = cosf(pitch) * target.unk0;
    y = sinf(pitch) * target.unk0;
    target.unk4 = y;
    target.unk0 = horizontal;
#if defined(__sgi) && !defined(__GNUC__)
    /* Finish the pitch offset before rotating it around the heading. */
rotateOrbitOffset: ;
#endif
    sine = sinf(heading);
    cosine = cosf(heading);
    /* Reuse pitch for the vertical displacement after rotation. */
    pitch = target.unk4;
    ORBIT(0x3DC) = heading;
    target.unk8 = -target.unk0 * sine;
    target.unk0 *= cosine;
    target.unk4 = pitch < -200.0f ? -200.0f : pitch > 200.0f ? 200.0f : pitch;
    target.unk0 += ORBIT(0x2BC);
    target.unk4 += ORBIT(0x2C0);
    target.unk8 += ORBIT(0x2C4);
    z = target.unk8;
    strength = 1.0f;
    if (camera->unk23C) {
        y = target.unk4;
        x = target.unk0;
        ORBIT(0x2F8) = x;
        ORBIT(0x2FC) = y;
        ORBIT(0x300) = z;
        ORBIT(0x3C0) = 0.0f;
        ORBIT(0x3C4) = 0.0f;
        ORBIT(0x3C8) = 0.0f;
    } else {
        y = target.unk4;
        x = target.unk0;
        damping = D_800A3490;
        strength += strength;
        damping += D_800A3494;
        if (SPECIAL) {
            strength += strength;
            damping += damping;
        }
        func_150495B0(&ORBIT(0x2F8), x, &ORBIT(0x3C0), strength, damping, ORBIT(0x7B4));
        func_150495B0(&ORBIT(0x2FC), y, &ORBIT(0x3C4), strength, damping, ORBIT(0x7B4));
        func_150495B0(&ORBIT(0x300), z, &ORBIT(0x3C8), strength, damping, ORBIT(0x7B4));
    }
    /* The spring temporaries now hold offsets in X, Y, Z order as x, damping, y. */
    if (!SPECIAL && !(*(u16 *)((u8 *)camera + 0x36A) & 0x10)) {
        x = ORBIT(0x2F8) - ORBIT(0x2BC);
        damping = ORBIT(0x2FC) - ORBIT(0x2C0);
        y = ORBIT(0x300) - ORBIT(0x2C4);
        if (sqrtf(x*x + damping*damping + y*y) < 120.0f) {
            func_150491EC((struct17 *)&ORBIT(0x2BC), (struct17 *)&ORBIT(0x2F8), &direction);
            ORBIT(0x2F8) = ORBIT(0x2BC) + 120.0f * direction.unk0;
            ORBIT(0x2FC) = ORBIT(0x2C0) + 120.0f * direction.unk4;
            ORBIT(0x300) = ORBIT(0x2C4) + 120.0f * direction.unk8;
        }
    }
    if (ORBIT(0x2FC) < ORBIT(0x35C) + 30.0f) ORBIT(0x2FC) = ORBIT(0x35C) + 30.0f;
    ORBIT(0x5E8) += (ORBIT(0x5EC) - ORBIT(0x5E8)) * D_800A3498;
    /* Report height relative to the reference plane and horizontal range. */
    x = ORBIT(0x2F8) - ORBIT(0x2BC);
    y = ORBIT(0x300) - ORBIT(0x2C4);
    ORBIT(0x370) = sqrtf(x*x + y*y);
    damping = ORBIT(0x2FC) - ORBIT(0x354);
    ORBIT(0x344) = damping;
    ORBIT(0x348) = damping;
}
#undef ORBIT
#undef ACTOR
#undef SPECIAL


extern f32 D_800A34A0;
void func_15048F90(struct17 *, struct17 *, struct17 *);
f32 func_15048FC8(struct17 *);
f32 func_15048A70(f32, f32);
void func_15123A54(void *);
void func_1512E140(void *);

/* Update the camera heading and always run its trailing state helpers. */
void func_15122980(struct108 *camera) {
    struct17 first;
    struct17 second;
    f32 current;
    f32 target;
    if (*(s32 *)((u8 *)camera + 0xDC) != 4) {
        func_15048F90((struct17 *)((u8 *)camera + 0x2F8), (struct17 *)((u8 *)camera + 0x2C8), &first);
        func_15048F90((struct17 *)((u8 *)camera + 0x2F8), (struct17 *)((u8 *)camera + 0x2BC), &second);
        current = func_15048FC8(&first);
        target = func_15048FC8(&second);
        if (*(s16 *)((u8 *)camera + 0x298) == 0) {
            *(f32 *)((u8 *)camera + 0x8D4) = 0.0f;
        } else if ((*(u32 *)((u8 *)camera + 0x84) & 0x100000) ||
                   (*(f32 *)((u8 *)camera + 0x390) > 180.0f && *(f32 *)((u8 *)camera + 0x390) < 270.0f)) {
            *(f32 *)((u8 *)camera + 0x8D4) = 0.75f;
        } else {
            *(f32 *)((u8 *)camera + 0x8D4) = 0.5f;
        }
        func_150495B0((f32 *)((u8 *)camera + 0x8DC), *(f32 *)((u8 *)camera + 0x8D4),
                      (f32 *)((u8 *)camera + 0x8D8), 1.0f, 2.0f, *(f32 *)((u8 *)camera + 0x7B4));
        *(f32 *)((u8 *)camera + 0x37C) += func_15048A70(current, target) * *(f32 *)((u8 *)camera + 0x8DC);
        *(f32 *)((u8 *)camera + 0x39C) = *(f32 *)((u8 *)camera + 0x37C) * D_800A34A0;
    }
    func_15123A54(camera);
    func_1512E140(camera);
    func_1512A390(camera);
}
