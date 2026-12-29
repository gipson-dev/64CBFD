#include <ultra64.h>

s32 func_150ADA20(void);
void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_1510E82C(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32);
extern f32 D_800A7220, D_800A7224, D_800A7228;


typedef struct {
    u8 retained00[0x90];
    s16 x, y, z;
    s16 angleX, angleY, angleZ;
    s8 spinX, spinY, spinZ;
    u8 variant;
    s16 speedX, speedY, speedZ;
    u16 timer;
    f32 scale;
    u16 motionMode;
    u16 dampingRange;
    s16 floorY;
    u8 retireNibbles;
    u8 opacity;
    u8 retainedB4[4];
} SettleFade1517A84C;
extern s32 D_800BE9E4;
void func_1516972C(void *);

extern s16 D_800DD450;
extern s32 D_800DD1B0;
extern u8 D_80090614[];

s32 func_15094F70(s32, u8 *, s32, u8 *, s32, s32, s32, s32, s32);

extern f32 D_800D9B20, D_800D9B1C, D_800D35E0, D_800D35E4;
extern u8 D_800D9C10[], D_800BE9C0;
extern u32 D_800D2C9C;
extern Gfx D_8008CDF0[];
s32 func_1510AEE0(void *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
void func_15043D90(Mtx *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
s32 func_1517A9A8(s32, s32);


typedef struct { u32 owner; Vtx *first, *second; u32 retained0C[2]; } WaveBuffers15179DB0;
typedef struct { u8 retained00[0x18]; f32 step[2], phase[2], amplitude; u8 retained2C[0xC]; } WaveState15179DB0;
extern WaveBuffers15179DB0 D_800DDE80[];
extern WaveState15179DB0 D_8008D0B0[];
extern u8 D_800A7210[];
extern f32 D_800A7218;
f32 sinf(f32);


/* Recovered routines for the text-only asm slice asm/1A7260.s. */

/* Deform both vertex banks from their phases, then advance each wave once. */
void func_15179DB0(u8 index) {
    s16 displacement;
    s32 i;
    f32 factor;
    Vtx *vertices[2];
    f32 *phases[2];
    f32 *steps[2];
    s32 j;

    vertices[1] = D_800DDE80[index].first;
    vertices[0] = D_800DDE80[index].second;
    phases[0] = &D_8008D0B0[index].phase[0];
    phases[1] = &D_8008D0B0[index].phase[1];
    steps[0] = &D_8008D0B0[index].step[0];
    steps[1] = &D_8008D0B0[index].step[1];
    factor = D_800A7218;
    for (i = 0; i < 2; i++) {
        /* Read amplitude after sampling, even if the provider updates the wave. */
#if defined(__sgi) && !defined(__GNUC__)
        displacement = (s32)(D_8008D0B0[index].amplitude * sinf(*phases[i] * factor));
#else
        f32 sample = sinf(*phases[i] * factor);
        displacement = (s32)(sample * D_8008D0B0[index].amplitude);
#endif
        vertices[i][2].v.ob[0] = displacement;
        vertices[i][3].v.ob[0] = displacement;
        /* Negate after shifting so negative odd displacements round as on MIPS. */
        displacement = -(displacement >> 1);
        for (j = 0; j < 7; j++) {
            vertices[i][D_800A7210[j]].v.ob[0] = displacement;
        }
        vertices[i][6].v.ob[0] = displacement + 18;
        vertices[i][8].v.ob[0] = displacement - 18;
        *phases[i] += *steps[i];
        if (*phases[i] >= 360.0f) {
            *phases[i] -= 360.0f;
        }
    }
}

/* Construct a moving piece with centered random velocity and signed spin. */
void func_15179FE0(u8 variant, s16 x, s16 y, s16 z, s8 verticalSpeed,
                  u16 lifetime, u16 mode, u8 movementRange, u8 spinRange,
                  u8 dampingRange, s32 category) {
    s32 effectVariant = variant;
    SettleFade1517A84C *record;

    record = func_15167A68(category, 0, 0xB8, 1, 255, 1);
    if (record != NULL) {
        record->x = x;
        record->y = y;
        record->z = z;
        record->speedY = verticalSpeed;
        record->speedX = (u32)func_150ADA20() % movementRange - (movementRange >> 1);
        record->speedZ = (u32)func_150ADA20() % movementRange - (movementRange >> 1);
        if (mode == 5) {
            record->x += record->speedX * 4;
            record->y -= record->speedY * 4;
            record->z += record->speedZ * 4;
        }
        record->angleX = 0;
        record->angleY = 0;
        record->angleZ = 0;
        record->spinX = (u32)func_150ADA20() % spinRange - (spinRange >> 1);
        record->spinY = (u32)func_150ADA20() % spinRange - (spinRange >> 1);
        record->spinZ = (u32)func_150ADA20() % spinRange - (spinRange >> 1);
        record->scale = ((func_150ADA20() & 127) + 140) * D_800A7220;
        record->timer = lifetime;
        record->variant = effectVariant;
        record->motionMode = mode;
        record->dampingRange = dampingRange;
        record->retireNibbles = 0;
        record->opacity = 255;
    }
}

/* Advance the piece, damp its horizontal motion, then fade and retire it. */
void func_1517A1EC(SettleFade1517A84C *record) {
    s32 ticks;
    s32 remaining;
    s32 opacity;

    record->x += record->speedX;
    record->y -= record->speedY;
    record->z += record->speedZ;
    record->angleX += record->spinX;
    record->angleY += record->spinY;
    record->angleZ += record->spinZ;
    if (record->motionMode == 5) {
        record->speedY++;
    }
    if (record->timer < record->motionMode) {
        u32 randomWord = (u32)func_150ADA20();
        u32 step = randomWord % record->dampingRange;
        record->speedX += -(record->speedX < 0 ? -1 : 1) * step;
        randomWord = (u32)func_150ADA20();
        step = randomWord % record->dampingRange;
        record->speedZ += -(record->speedZ < 0 ? -1 : 1) * step;
    }
    ticks = D_800BE9E4;
    remaining = record->timer;
    remaining = (s32)((u32)remaining - (u32)ticks);
    if (remaining < 0) {
        remaining = 0;
        opacity = record->opacity;
        opacity = (s32)((u32)opacity - ((u32)ticks << 2));
        if (opacity < 0) {
            opacity = 0;
        }
        record->opacity = opacity;
    }
    record->timer = remaining;
    if (record->opacity != 0) {
        if (!record->retireNibbles ||
            (record->retireNibbles >> 4) != (record->retireNibbles & 15)) {
            return;
        }
    }
    func_1516972C(record);
}

s32 func_1517A394(register s32 arg0) {
    return arg0;
}

/* Cull each view, mark retirement visibility, and draw the transformed piece. */
Gfx *func_1517A3A0(Gfx *commands, SettleFade1517A84C *record, s16 view) {
    if (record->retained00[0] != 12 && record->retained00[0] != 89 &&
        func_1510AEE0(D_800D9C10 + view * 64, record->x, record->y, record->z,
                      D_800D9B20, D_800D9B1C, D_800D35E0, D_800D35E4, 0, 0)) {
        if (record->retained00[0] == 8 && (record->retireNibbles & (1 << view))) {
            record->retireNibbles |= 16 << view;
        }
        return commands;
    }
    if (record->retained00[0] != 9) {
        record->retireNibbles |= 1 << view;
    }
    commands = (Gfx *)func_1517A9A8((s32)commands, record->variant);
    func_15043D90((Mtx *)((u8 *)record + D_800BE9C0 * 64 + 16),
                  record->angleX, record->angleY, record->angleZ,
                  record->scale, record->scale, record->scale,
                  record->x, record->y, record->z);
    gSPMatrix(commands++, (u8 *)record + D_800BE9C0 * 64 + 16,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (D_800DD450 != record->opacity) {
        gDPPipeSync(commands++);
        gDPSetPrimColor(commands++, 0, 0, 0, 0, 0, record->opacity);
        D_800DD450 = record->opacity;
    }

    {
        u32 material;
        u32 mode;
        u8 sync;

        sync = 0;
        material = record->retained00[0] == 8 || record->retained00[0] == 9 ? 0x5049D8 : 0x504240;
        mode = D_800D2C9C | 0x80000 | 0x2CA0;
        commands = func_15142FBC(commands, mode, material, &sync);
    }

    gSPDisplayList(commands++, D_8008CDF0);
    return commands;
}

/* Allocate and initialize one settling burst piece, including its random spin. */
void func_1517A644(f32 size, u8 kind, s16 x, s16 y, s16 z) {
    SettleFade1517A84C *record;
    s32 range;
    f32 height;
    s32 halfSize;

    range = size;
    if (range != 0) {
        record = func_15167A68(9, 0, 0xB8, 1, 255, 1);
        if (record != NULL) {
            func_1510E82C(0, 0, &height, 0, 0, 0, (f32)x, (f32)y,
                          (f32)z, (f32)y, 0, 0);
            record->y = record->floorY = (s16)(s32)(height + 3.0f);
            record->x = x;
            record->z = z;
            record->angleX = 90;
            record->angleY = (u32)func_150ADA20() % 360;
            record->angleZ = 0;
            record->speedX = 0;
            record->speedZ = 0;
            record->variant = kind;
            record->scale = (s32)((u32)func_150ADA20() % 80 + 100) * D_800A7224;
            record->speedY = (s16)(s32)(size * D_800A7228);
            record->spinX = (u32)func_150ADA20() % range - (halfSize = size * 0.5f);
            record->spinY = (u32)func_150ADA20() % range - halfSize;
            record->spinZ = (u32)func_150ADA20() % range - halfSize;
            record->timer = 0;
            record->opacity = 255;
        }
    }
}

/* Move and rotate the record until it lands, then fade and retire it. */
void func_1517A84C(SettleFade1517A84C *record) {
    s32 remaining = record->timer;

    if (remaining == 0) {
        record->x += record->speedX;
        record->y += record->speedY;
        record->z += record->speedZ;
        if (record->speedY > 0) {
            record->speedY--;
            if (record->speedY <= 0) {
                record->speedY = -3;
            }
        }
        remaining = record->y - record->floorY;
        if (remaining <= 0) {
            record->angleX = 90;
            record->angleZ = 0;
            record->timer = 60;
            record->y = record->floorY;
        } else {
            record->angleX += record->spinX;
            record->angleY += record->spinY;
            record->angleZ += record->spinZ;
        }
    } else {
        remaining = (s32)((u32)remaining - (u32)D_800BE9E4);
        if (remaining > 0) {
            record->timer = remaining;
            record->opacity = (s32)((u32)remaining << 8) / 60;
        } else {
            func_1516972C(record);
        }
    }
}

u8 *func_1517A958(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800DD450 = -1;
    if ((arg1 == 0xC) || (arg1 == 0x59)) {
        arg0 = (u8 *) func_1517A394((s32) arg0);
    }
    return arg0;
}

s32 func_1517A9A8(s32 commands, s32 variant) {
    u8 output[0x14];

    if ((u32)variant != (u32)D_800DD1B0) {
        commands = func_15094F70(commands, D_80090614, variant << 8, output,
                                 0, 0, 0, 2, 3);
        D_800DD1B0 = variant;
    }
    return commands;
}

/* Emit a randomized burst around the supplied position when its size permits. */
void func_1517AA20(f32 size, s32 x, s32 yArgument, s32 z, s32 count) {
    s32 dx;
    s32 dz;
    s32 i;
    s32 range;
    f32 pieceSize;
    s32 kind;
    s16 y;

    if (size < 12.0f) {
        return;
    }
    range = size * 8.0f;
    size *= 0.5f;
    y = yArgument;
    for (i = 0; i < count; i++) {
        dx = func_150ADA20() & 63;
        dz = func_150ADA20() & 63;
        dx -= 32;
        dz -= 32;
        pieceSize = (f32)(((u32)func_150ADA20() % range) >> 4) + size;
        kind = func_150ADA20();
        func_1517A644(pieceSize, kind & 1, (s16)((u32)x + (u32)dx), y,
                     (s16)((u32)z + (u32)dz));
    }
}

Gfx *func_1510B7B4(Gfx *commands, s32 view);

void func_1517AB7C(Gfx *commands, s16 unused, s16 view) {
    func_1510B7B4(commands, view);
}
