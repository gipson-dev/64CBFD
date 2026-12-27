#include <ultra64.h>

extern s32 D_800BE9E4;
extern f32 D_800A03F0, D_800A03F4, D_800A03F8;
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
f32 func_15048A40(u8);
/* Known prefix of the script-object record; the rest is owned by the engine. */
typedef struct {
    f32 angle;
    u8 pad4[0xC];
    s16 x, y, z;
    u8 pad16[0x39];
    u8 flags;
    u8 pad50[0x10];
    f32 angular_velocity;
    u8 pad64[0x18];
    s32 phase;
} AnglePhaseRecord;

extern u8 D_800C35E8;
extern u8 D_800C35EA;
extern s32 (*D_8008ADA8)();
extern void *D_800D98D0[4];
extern void *D_800D98E0;
extern void func_1516972C(void *arg0);

/* Non-matching placeholders for the text-only asm slice asm/F21D0.s. */

/* Advance angular spring motion and its periodic positional sound. */
void func_150C4D20(AnglePhaseRecord *state) {
    f32 velocity;
    f32 oscillation;
    f32 scale;
    s32 phase;
    f32 angle;

    angle = state->angle;
    velocity = state->angular_velocity;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    phase = state->phase;
    phase = (s32)((u32)phase + (u32)D_800BE9E4);
    velocity -= angle * D_800A03F0;
    if ((f32)phase >= 256.0f) {
        phase = (s32)((f32)phase - 256.0f);
        func_10010F88(15, 0x55F0, 0, 0, 0, state->x, state->y, state->z, 500, 1000);
    }
    state->phase = phase;
    oscillation = func_15048A40((u8)phase);
    /* IDO loads the shared oscillation and flag increment from its pool. */
#ifdef __sgi
    scale = 0.1f;
#else
    scale = D_800A03F4;
#endif
    velocity += oscillation * scale;
    if ((state->flags & 4) == 4) {
        velocity += scale;
    }
    velocity *= D_800A03F8;
    state->angular_velocity = velocity;
    state->angle += velocity;
    if (state->angle < 0.0f) {
        state->angle += 360.0f;
    } else if (state->angle >= 360.0f) {
        state->angle -= 360.0f;
    }
}

extern u8 D_800BE9C0;
extern u8 D_2C1[], D_1C0[];
s32 allocate_memory(s32, s32, s32, s32);
s32 func_1511A410(s8 *, s32 *);
u32 func_1510D0EC(s32, s32 *, s32, s32);
void func_1510D874(s32, s32, s32, s32, s32);

typedef struct {
    s32 palette;
    s16 origin;
    f32 speed, phase;
} ScrollState150C4E9C;

typedef struct {
    u8 pad00[0x16];
    u16 count;
    u8 pad18[4];
    s8 *records;
    Vtx *bank[2], *source;
    u8 pad2C[0x47];
    u8 flags;
    u8 pad74[8];
    ScrollState150C4E9C *state;
} ScrollRecord150C4E9C;

/* Scroll the active vertex bank and select the texture for script preset 37.
 * Mode 1 stops on the original T coordinate modulo one texture repeat. */
void func_150C4E9C(ScrollRecord150C4E9C *record) {
    s32 resource;
    s32 extent;
    u32 address;
    u32 palette;
    ScrollState150C4E9C *state;
    s32 mode;
    s32 origin;
    s32 i;

    mode = record->flags & 3;
    if (!record->state) {
        state = (ScrollState150C4E9C *)allocate_memory(16, 1, 0, 0);
        record->state = state;
        func_1511A410(record->records, &state->palette);
        state->origin = record->source->v.tc[1];
        state->speed = 0.0f;
        state->phase = 0.0f;
    } else {
        state = record->state;
    }
    if (mode == 0 || mode == 2) {
        resource = (s32)D_2C1;
    } else {
        resource = (s32)D_1C0;
    }
    if (mode == 0 || mode == 3) {
        state->speed = 0.0f;
        state->phase = 0.0f;
    } else if (mode == 2) {
        if (state->speed < 300.0f) {
            state->speed += 25.0f * D_800BE9E4;
        } else {
            state->speed = 300.0f;
        }
    } else if (mode == 1) {
        {
            s32 current;
            if (state->speed > 100.0f) {
                state->speed -= 25.0f * D_800BE9E4;
            } else {
                state->speed = 100.0f;
                current = record->bank[D_800BE9C0][0].v.tc[1] % 1024;
                while (current < 0) current += 1024;
                origin = state->origin % 1024;
                while (origin < 0) origin += 1024;
                if (current >= origin && current - state->speed <= origin) {
                    state->speed = current - origin;
                    record->flags &= ~3;
                    record->flags |= 3;
                }
            }
        }
    }
    if (state->speed) {
        for (i = 0; i < record->count; i++) {
            record->bank[D_800BE9C0][i].v.tc[1] -= state->speed;
        }
    }
    if (record->bank[D_800BE9C0][0].v.tc[1] < -10240) {
        for (i = 0; i < record->count; i++) {
            record->bank[D_800BE9C0][i].v.tc[1] += 10240;
        }
    }
    palette = 0;
    address = func_1510D0EC(resource, &extent, 3, 0);
    if (state->palette) {
        palette = extent + address - 512;
    }
    func_1510D874((s32)record, address, palette, 4, 5);
}

void func_150C522C(void) {
    void **current = D_800D98D0, **end = &D_800D98E0;

    do {
        if (*current != NULL) {
            func_1516972C(*current);
        }
        *current++ = NULL;
    } while (current != end);
}

s32 func_150C5280(void) {
    if (D_800C35EA == 1) {
        u8 temp_v0 = D_800C35E8;

        if ((temp_v0 == 0xB) || (temp_v0 == 0xC) || (temp_v0 == 0xD)) {
            return 1;
        }
    }
    return 0;
}

s32 func_150C52CC(u8 *arg0) {
    if (func_150C5280() != 0) {
        return 0;
    }
    return D_8008ADA8(arg0);
}

s32 func_150C5310(u32 *arg0) {
    if (func_150C5280() != 0) {
        arg0[0x18] |= 0x20000;
    } else {
        arg0[0x18] &= ~0x20000;
    }
    return 1;
}
