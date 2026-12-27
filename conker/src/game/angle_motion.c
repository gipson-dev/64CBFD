#include <ultra64.h>

extern s32 D_800BE9E4;
s32 func_150ADA20(void);
void func_15114D24(void *, s32, s32, s16, s16, s32);

typedef struct {
    s16 soundIds[4];
    s16 approachSound;
    s16 leadTicks;
} AngleSpringSound151172D8;
extern AngleSpringSound151172D8 D_80089260[];

extern f32 D_800A3354, D_800A3358, D_800A335C, D_800A3360;
extern f32 D_800A3364, D_800A3368;
extern f64 D_800A3370;

typedef struct {
    f32 angle[3];
    u8 reserved0C[0x30];
    s32 control;
    u8 reserved40[0x33];
    u8 flags;
    u8 reserved74[8];
    s32 initialized, command;
    f32 origin;
} AngleMotion1511E780;

/* Apply a commanded turn or oscillation and preserve the upper flag bits. */
void func_1511E780(AngleMotion1511E780 *actor) {
    f32 step, extent, speed;
    s32 phase, mode, direction, sound;

    phase = actor->flags & 3;
    direction = -1;
    if (actor->command == 1) {
        if (phase == 0 || phase == 1) {
            phase = 2;
            direction = 0;
        }
        step = 1.0f;
    } else if (actor->command == 0) {
        if (phase == 3 || phase == 2) {
            phase = 1;
            direction = 1;
        }
        step = -1.0f;
    } else {
        step = 90.0f;
    }
    if (direction != -1) {
        sound = actor->control & 0xFFFF;
        sound = D_80089260[sound].soundIds[direction];
        if (sound > 0) {
            func_15114D24((u8 *)actor, sound, 24000, 200, 2500, 0);
        }
    }

    step *= D_800BE9E4;
    mode = actor->control >> 16;
    extent = 70.0f;
    speed = 6.0f;
    switch (mode) {
        case 6:
            speed = 3.0f;
            extent = 82.0f;
            break;
        case 2:
        case 4:
            extent = 80.0f;
            break;
    }

    switch (mode) {
        case 0:
            if (!actor->initialized) actor->origin = actor->angle[2];
            actor->angle[2] -= step * speed;
            if (actor->angle[2] > actor->origin) {
                actor->angle[2] = actor->origin;
                phase = 0;
            }
            if (actor->angle[2] < -110.0f) {
                actor->angle[2] = -110.0f;
                phase = 3;
            }
            break;
        case 3:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] -= step * 3.0f;
            if (actor->angle[1] < 260.0f) {
                actor->angle[1] = 260.0f;
                phase = 3;
            }
            if (actor->angle[1] > actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            break;
        case 2:
        case 8:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] += step * speed;
            if (actor->angle[1] > actor->origin + extent) {
                actor->angle[1] = actor->origin + extent;
                phase = 3;
            }
            if (actor->angle[1] < actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            break;
        case 4:
        case 6:
        case 7:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] -= step * speed;
            if (actor->angle[1] > actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            if (actor->angle[1] < actor->origin - extent) {
                actor->angle[1] = actor->origin - extent;
                phase = 3;
            }
            break;
        case 10:
            actor->origin += D_800A3354;
            /* fall through */
        case 11:
            actor->origin += D_800A3358 * D_800BE9E4;
            actor->angle[2] = sinf(actor->origin) * 10.0f;
            if (actor->origin > D_800A335C) {
                actor->origin -= D_800A3360 * (((u32)func_150ADA20() & 4) + 1);
                func_15114D24((u8 *)actor, 0x503, 8000, 150, 600, 0);
            }
            break;
        case 12:
            actor->origin += D_800A3364;
            /* fall through */
        case 13:
            actor->origin += D_800A3368 * D_800BE9E4;
            actor->angle[2] = D_800A3370 - sinf(actor->origin) * 10.0f;
            break;
    }
    actor->initialized = 1;
    actor->flags &= ~3;
    actor->flags |= phase;
}
