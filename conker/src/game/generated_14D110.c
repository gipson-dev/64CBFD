#include <ultra64.h>
#include "structs.h"
void func_1506160C(struct127 *, u8, u8, u8, u8);
void func_151C9ED4(void *);

/* Camera and actor view updates from asm/14D110.s. */

extern u8 D_800D1940;
extern f32 D_800A3380, D_800A3384, D_800A3388;
void func_151C9BA0(struct108 *, s32);
void func_151216F8(u8 *);
void func_15048758(f32 *);
f32 sqrtf(f32);

typedef struct {
    struct17 eye;
    f32 offsetX, unused10, offsetZ, yawRate, pitchRate;
    f32 yaw, distance, height, mode, targetY;
    f32 targetYaw, pitch, pitchStart, wrappedPitch, targetDistance, limit;
    u8 override, follow;
    s8 direction;
    u8 pad4F;
    f32 pitchOverride, yawOffset, distanceOverride;
    f32 rateX, rateZ;
    s32 stickLatch;
} CameraEntry;

/* Set the camera transition targets for the active actor type. */
void func_1511FC60(struct108 *camera) {
    CameraEntry *state = (CameraEntry *)((u8 *)camera + 0x740);
    s32 type = camera->unk23E;

    *(s16 *)((u8 *)camera + 0x84A) = 60;
    if ((camera->unk5F0 & 2) || camera->unk23E == 9 || camera->unk23E == 56 ||
            camera->unk23E == 57 || camera->unk23E == 55 || camera->unk23E == 59) {
        /* Retail writes both values on this path. */
        ((volatile CameraEntry *)state)->follow = 0;
        state->follow = 1;
    } else {
        state->follow = 1;
    }
    ((u8 *)camera)[0x84C] = 0;
    if (*(s32 *)((u8 *)camera + 0x34) == 64) {
        state->targetYaw = camera->unk37C;
    } else if (state->follow) {
        if (camera->unk23E == 9 || camera->unk23E == 56 ||
            camera->unk23E == 57 || camera->unk23E == 55 || camera->unk23E == 59 ||
            camera->unk23E == 21 || camera->unk23E == 38 || camera->unk23E == 58) {
            state->targetYaw = (*(u16 *)((u8 *)camera->unk3D0 + 0x7A) -
                                *(s16 *)((u8 *)camera->unk3D4 + 0x12) + 0xC000) * (360.0f / 65536.0f);
        } else if (D_800D1940 == 66 && type == 26) {
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64);
        } else {
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) - 180.0f;
        }
    } else {
        state->targetYaw = camera->unk37C;
        *(s32 *)((u8 *)camera + 0x84) &= ~0x280;
    }
    if (type == 9 || type == 56 || type == 57 || type == 55 ||
        type == 59 || type == 21 || type == 38 || type == 58) {
        state->pitch = 0.0f;
        state->pitchStart = 0.0f;
        func_151C9BA0(camera, type);
        ((u8 *)camera)[0x84C] = 1;
    } else if (type == 2 || type == 19) {
        state->pitch = 0.0f;
        state->pitchStart = 0.0f;
    } else if (type != 28) {
        if (type == 52) {
            state->pitch = 0.0f;
            state->pitchStart = 0.0f;
        } else if (type == 15) {
            state->pitch = 27.0f;
            state->pitchStart = 27.0f;
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) + 225.0f;
        } else {
            state->pitch = 0.0f;
            state->pitchStart = 0.0f;
        }
    }
    func_151216F8(((u8 *)camera));
    func_15048758(&state->targetYaw);
    if (state->override) {
        state->pitch = state->pitchOverride;
        state->pitchStart = state->pitchOverride;
        state->targetDistance = state->distanceOverride;
        state->targetYaw += state->yawOffset;
    }
    state->yaw = camera->unk37C;
    state->mode = camera->unk134;
    if (((u8 *)camera)[0x92C]) {
        state->distance = sqrtf((camera->unk2BC - camera->unk2F8) *
                               (camera->unk2BC - camera->unk2F8) +
                               (camera->unk2C4 - camera->unk300) *
                               (camera->unk2C4 - camera->unk300));
        state->height = *(f32 *)((u8 *)camera + 0x344);
        state->targetY = camera->unk354;
    } else {
        state->distance = camera->unk374;
        state->height = camera->unk348;
        state->targetY = camera->unk354;
    }
    camera->unk35C = camera->unk2C0;
    camera->unk354 = camera->unk2C0;
    state->targetDistance = 110.0f;
    camera->unk348 = 30.0f;
    *(f32 *)((u8 *)camera->unk3D4 + 364) = state->targetYaw;
    if (type == 0 || type == 12 || type == 9 || type == 56 || type == 57 || type == 55 ||
        type == 59 || type == 21 || type == 38 || type == 58) {
        camera->unk348 += 30.0f;
    }
    state->stickLatch = 0;
    camera->unk73C = 1;
    if (camera->unk23C) {
        state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) - 180.0f;
        camera->unk37C = state->targetYaw;
        camera->unk39C = camera->unk37C * D_800A3380;
        camera->unk194 = *(f32 *)((u8 *)camera + 0x198);
        camera->unk18C = camera->unk190;
    }
    if (state->targetDistance < *(f32 *)((u8 *)camera + 0x370)) {
        state->limit = state->targetDistance * D_800A3384;
        state->direction = -1;
    } else {
        state->limit = state->targetDistance * D_800A3388;
        state->direction = 1;
    }
    if (type == 10 || type == 2 || type == 18 || type == 3 || type == 52) {
        state->limit = camera->unk374;
        state->direction = -1;
    }
    *(s32 *)((u8 *)camera + 0x84) &= ~0x280;
    camera->unk374 = state->targetDistance;
}

typedef struct {
    u8 pad0[0x2C];
    f32 angle;
    u8 pad30[0x1C];
    u8 active;
} ResetView151218C4;

typedef struct {
    u8 pad0[0x34];
    s32 kind;
    u8 pad38[0xFC];
    s32 angleInteger;
    u8 pad138[0x58];
    f32 reset190;
    u8 pad194[0x4];
    f32 reset198;
    u8 pad19C[0xA1];
    u8 commandByte;
    u8 pad23E[0x10A];
    f32 distance348;
    u8 pad34C[0x20];
    u16 *resourceFlags;
    u8 pad370[0x4];
    f32 distance374;
    u8 pad378[0x58];
    struct127 *commandTarget;
    struct127 *target;
    u8 pad3D8[0x324];
    s32 mode;
    u8 pad700[0x3C];
    s16 state;
    u8 pad73E[0x2];
    ResetView151218C4 view;
    u8 pad790[0xBA];
    s16 timer;
    u8 cleanupPending;
    u8 pad84D[0x4B];
    f32 reset898;
    f32 reset89C;
    u8 pad8A0[0xFC];
    f32 reset99C;
} ResetActor151218C4;

extern f32 D_800A338C, D_800A3390, D_800A3394, D_800A3398, D_800A339C, D_800A33A0, D_800A33A4, D_800A33A8,
    D_800A33AC, D_800A33B0, D_800A33B4, D_800A33B8, D_800A33BC, D_800A33C0, D_800A33C4, D_800A33C8,
    D_800A33CC, D_800A33D0, D_800A33D4, D_800A33D8, D_800A33DC, D_800A33E0, D_800A33E4, D_800A33E8,
    D_800A33EC, D_800A33F0, D_800A33F4, D_800A33F8, D_800A33FC, D_800A3400, D_800A3404;
extern s32 D_800BE9E4;
extern u8 D_800BE616;
void func_1510E7A4(void *, s16 *, f32 *, void *, void *, void *, f32, f32, f32, f32, s32, s32, f32, f32);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
void func_150491EC(struct17 *, struct17 *, struct17 *);
void func_15123A54(struct108 *);
void func_1512E140(void *);
void func_15125594(struct108 *);
void func_151218C4(volatile ResetActor151218C4 *);
f32 func_15048A70(f32, f32);
f32 sinf(f32);
f32 cosf(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
#define STICK(o) (*(s8 *)((u8 *)camera->unk36C + (o)))
#define ACTOR_YAW (*(u16 *)((u8 *)camera->unk3D0 + 0x7A))
#define TILT (*(u16 *)((u8 *)camera->unk3D0->unk31C + 0x1A2) >> 8)
#define CAM(t, o) (*(t *)((u8 *)camera + (o)))
#define VIEW(t, o) (*(t *)((u8 *)camera->unk3D4 + (o)))
#define FOLLOW_TYPE(t)                                                                                       \
    ((t) == 9 || (t) == 56 || (t) == 57 || (t) == 55 || (t) == 59 || (t) == 21 || (t) == 38 || (t) == 58)
#define CLAMP_PITCH(x, a, b) ((x) < (a) ? (a) : ((b) < (x) ? (b) : (x)))
#define YAW(rate, cap)                                                                                       \
    func_15049688(&camera->unk37C, state->targetYaw, &state->yawRate, rate, cap, camera->unk7B4)
#define PITCH(rate, cap)                                                                                     \
    func_15049688(&state->pitchStart, state->pitch, &state->pitchRate, rate, cap, camera->unk7B4)
#define HEIGHT(rate, cap)                                                                                    \
    func_150495B0(&camera->unk194, camera->unk198, &CAM(f32, 0x7D0), rate, cap, camera->unk7B4)
#define ZOOM(rate, cap)                                                                                      \
    func_150495B0(&camera->unk18C, camera->unk190, &CAM(f32, 0x7D4), rate, cap, camera->unk7B4)

/* Mode 0x100. Enter the actor view, track input and restore the saved view. */
void func_15120158(struct108 *camera) {
    s32 reserved; /* Preserve the original frame layout. */
    f32 floorY;
    f32 radius;
    s32 type = camera->unk23E;
    s32 special = D_800D1940 == 0x42 && type == 26;
    s32 transitionFlag;

    s32 horizontal;
    s32 vertical;
    f32 projected, lift;
    f32 sensitivity;
    f32 dx, dz, delta;
    f32 z, x, scale, targetZ;
    CameraEntry *state;

    func_1510E7A4(NULL, NULL, &floorY, &CAM(f32, 0x360), NULL, NULL, camera->unk2F8, camera->unk2FC,
                  camera->unk300, camera->unk2FC, 0, 0, D_800A338C, camera->unk2FC);
    VIEW(u8, 0x198) = camera->unk73C;
    dx = camera->unk2F8 - camera->unk2BC;
    dz = camera->unk300 - camera->unk2C4;
    CAM(f32, 0x370) = sqrtf(dx * dx + dz * dz);
    state = (CameraEntry *)((u8 *)camera + 0x740);
    if (camera->unk23C)
        state->targetY = floorY;
    if (type != 42 && camera->unk73C != 3) {
        if (type == 13)
            camera->unk190 = 100.0f;
        else if (type == 3) {
            state->pitch = 15.0f;
            camera->unk198 = 0.0f;
            state->targetDistance = 350.0f;
            if (CAM(u8, 0x600)) {
                state->pitchStart *= CAM(f32, 0x604) * D_800A3390;
                state->pitchStart = state->pitchStart < 0.0f ? 0.0f : state->pitchStart;
            }
        } else if (special) {
            camera->unk190 = 18.0f;
            camera->unk198 = 60.0f;
            state->targetDistance = 250.0f;
            state->targetYaw = camera->unk3D0->unk40;
        } else if (type == 26) {
            camera->unk190 = 35.0f;
            camera->unk198 = 100.0f;
            state->targetDistance = 250.0f;
        } else {
            camera->unk190 = 20.0f;
            camera->unk198 = 0.0f;
            func_151216F8((u8 *)camera);
        }
    }
    camera->unk35C = camera->unk354 = camera->unk2C0;
    func_1506160C(camera->unk3D0, 2, 255, 32, camera->unk23D);
    radius = state->targetDistance;
    if (camera->unk73C == 1) {
        if (CAM(s16, 0x84A)) {
            CAM(s16, 0x84A) -= D_800BE9E4;
            if (CAM(s16, 0x84A) <= 0) {
                VIEW(u8, 0x198) = 1;
                camera->unk73C = 2;
                state->targetYaw = camera->unk37C;
                return;
            }
        }
        CAM(s32, 0x134) = 1;
        horizontal = cosf(state->pitchStart * D_800A3394) * radius;
        vertical = sinf(state->pitchStart * D_800A3398) * radius;
        camera->unk374 = horizontal;
        camera->unk348 = vertical;
        if (camera->unk23C) {
            state->targetYaw = special ? camera->unk3D0->unk40 : camera->unk3D0->unk40 - 180.0f;
            camera->unk37C = state->targetYaw;
            camera->unk39C = camera->unk37C * D_800A339C;
            camera->unk194 = camera->unk198;
            camera->unk18C = camera->unk190;
        }
        if (state->follow) {
            /* Both outcomes continue to the distance test in retail. */
            if (fabsf(func_15048A70(camera->unk37C, state->targetYaw)) < D_800A33A0) {
            }
        } else {
            VIEW(u8, 0x198) = 1;
            camera->unk73C = 2;
            goto offsets;
        }
        transitionFlag =
            (state->direction == -1 ? CAM(f32, 0x370) < state->limit : CAM(f32, 0x370) > state->limit);
        if (transitionFlag || ((volatile CameraEntry *)state)->override) {
            if (CAM(u8, 0x600))
                YAW(10.0f, 18.0f);
            else
                YAW(5.0f, 9.0f);
            HEIGHT(5.0f, 9.0f);
            ZOOM(5.0f, 9.0f);
            camera->unk39C = camera->unk37C * D_800A33A4;
        }
    } else if (camera->unk73C == 2) {
        sensitivity = type ? D_800A33A8 : D_800A33AC;
        if (camera->unk23C) {
            state->targetYaw = special ? camera->unk3D0->unk40 : camera->unk3D0->unk40 - 180.0f;
            camera->unk37C = state->targetYaw;
            camera->unk39C = camera->unk37C * D_800A33B0;
            camera->unk194 = camera->unk198;
            camera->unk18C = camera->unk190;
        }
        if (FOLLOW_TYPE(type)) {
            if (!CAM(u8, 0x84C)) {
                func_151C9BA0(camera, type);
                CAM(u8, 0x84C) = 1;
            }
        } else if (CAM(u8, 0x84C)) {
            func_151C9ED4(camera);
            CAM(u8, 0x84C) = 0;
        }

        if (type != 13) {
            /* Ignore stick movement in the original direction until released. */
            transitionFlag = !camera->unk3E8;
            if (!state->follow) {
                if (!transitionFlag)
                    state->stickLatch = 0;
                else {
                    if (!state->stickLatch)
                        state->stickLatch |= STICK(2) > 0 ? 1 : STICK(2) < 0 ? 2 : 0;
                    CAM(struct17, 0x2F8) = CAM(struct17, 0x304);
                    if (state->stickLatch & 1)
                        STICK(2) = STICK(2) > 0 ? 0 : STICK(2);
                    else if (state->stickLatch & 2)
                        STICK(2) = STICK(2) < 0 ? 0 : STICK(2);
                }
            }
            if (FOLLOW_TYPE(type)) {
                state->targetYaw = (ACTOR_YAW - VIEW(s16, 0x12) + 0xC000) * (360.0f / 65536.0f);
            } else if (special)
                state->targetYaw = camera->unk3D0->unk40;
            else if (type != 15) {
                if (camera->unk5F0 & 2) {
                    state->targetYaw =
                        ((u32)ACTOR_YAW - VIEW(s16, 0x12) * D_800A33B4 + 49152.0f) * (360.0f / 65536.0f);
                } else {
                    if (type == 52)
                        state->targetYaw -= STICK(2) * sensitivity * D_800BE9E4;
                    state->targetYaw -= STICK(2) * sensitivity * D_800BE9E4;
                }
            }
            if (type != 3 && type != 26 && !special && type != 15)
                state->pitch += STICK(3) * sensitivity * D_800BE9E4;
            if (type == 56) {
                state->pitch += (*camera->unk36C & 0x2000) ? CAM(f32, 0x8B4) - TILT * D_800A33B8 : 0.0f;
                CAM(f32, 0x8B4) = TILT * D_800A33BC;
            }
            func_15048758(&state->targetYaw);
            if (type == 52)
                state->pitch = CLAMP_PITCH(state->pitch, -5.0f, 15.0f);
            else if (type == 18)
                state->pitch = CLAMP_PITCH(state->pitch, -40.0f, 15.0f);
            else if (type == 2 || type == 10 || type == 19)
                state->pitch = CLAMP_PITCH(state->pitch, -37.0f, 30.0f);
            else
                state->pitch = CLAMP_PITCH(state->pitch, -45.0f, 80.0f);
            if (!D_800BE616 && FOLLOW_TYPE(type))
                state->pitch = state->pitch < -20.0f ? -20.0f : state->pitch;
            if (camera->unk23C) {
                camera->unk37C = state->targetYaw;
                state->pitchStart = state->pitch;
                camera->unk194 = camera->unk198;
                camera->unk18C = camera->unk190;
            } else if (type || special) {
                YAW(3.91f, D_800A33C0);
                PITCH(3.91f, D_800A33C4);
                HEIGHT(3.91f, D_800A33C8);
                ZOOM(3.91f, D_800A33CC);
            } else {
                YAW(4.3f, D_800A33D0);
                PITCH(4.3f, D_800A33D4);
            }
        }
        VIEW(f32, 0x16C) = camera->unk37C;
        VIEW(f32, 0x170) = state->pitchStart;
        VIEW(struct17, 0x148) = CAM(struct17, 0x2BC);
        VIEW(struct17, 0x13C) = CAM(struct17, 0x2F8);
        while (VIEW(f32, 0x170) > 180.0f)
            VIEW(f32, 0x170) -= 360.0f;
        while (VIEW(f32, 0x170) < -180.0f)
            VIEW(f32, 0x170) += 360.0f;
        projected = cosf(state->pitchStart * D_800A33D8) * radius;
        lift = sinf(state->pitchStart * D_800A33DC) * radius;
        camera->unk374 = projected;
        camera->unk348 = lift;
        state->eye.unk0 = sinf(camera->unk37C * D_800A33E0 + D_800A33E4) * radius + camera->unk2BC;
        state->eye.unk4 = sinf(state->pitchStart * D_800A33E8 + D_800A33EC) * radius + camera->unk2C0;
        state->eye.unk8 = cosf(camera->unk37C * D_800A33F0 + D_800A33F4) * radius + camera->unk2C4;
        state->wrappedPitch = state->pitchStart >= 180.0f ? state->pitchStart - 360.0f : state->pitchStart;
        func_151218C4((volatile ResetActor151218C4 *)camera);
    } else if (camera->unk73C == 3) {
        delta = fabsf(func_15048A70(camera->unk37C, state->yaw));
        CAM(s32, 0x134) = CAM(s32, 0x13C);
        if (CAM(s16, 0x84A)) {
            CAM(s16, 0x84A) -= D_800BE9E4;
            if (CAM(s16, 0x84A) <= 0) {
                VIEW(u8, 0x198) = 0;
                camera->unk73C = 0;
                return;
            }
        }
        if ((CAM(s32, 0x84) & 0x200000) || FOLLOW_TYPE(camera->unk23E))
            state->follow = 0;
        if (!state->follow || delta < 45.0f) {
            camera->unk374 = state->distance;
            camera->unk348 = state->height;
            if ((camera->unk5F0 & 64) || CAM(f32, 0x360) != 0.0f) {
                camera->unk35C = state->targetY;
                camera->unk354 = state->targetY;
            } else {
                camera->unk35C = *(f32 *)((u8 *)camera->unk3D0 + 0x180);
                camera->unk354 = *(f32 *)((u8 *)camera->unk3D0 + 0x180);
            }
        }
        if (!state->follow || delta < D_800A33F8) {
            VIEW(u8, 0x198) = 0;
            camera->unk73C = 0;
        } else
            func_15049688(&camera->unk37C, state->yaw, &state->yawRate, 5.0f, 9.0f, camera->unk7B4);
    }
offsets:
    camera->unk39C = CAM(volatile f32, 0x37C) * D_800A33FC;
    if ((type == 2 || type == 19 || type == 18 || type == 10 || type == 52) && type != 13) {
        scale = (camera->unk5F0 & 2) ? state->targetYaw * -3.0f : -35.0f;
        x = sinf(camera->unk39C - D_800A3400) * scale;
        targetZ = z = cosf(camera->unk39C - D_800A3404) * scale;
        if (camera->unk23C) {
            state->offsetX = x;
            state->offsetZ = z;
            state->rateX = 0.0f;
        } else {
            func_150495B0(&state->offsetX, x, &state->rateX, 4.0f, 9.0f, camera->unk7B4);
            func_150495B0(&state->offsetZ, targetZ, &state->rateZ, 4.0f, 9.0f, camera->unk7B4);
        }
    } else {
        func_150495B0(&state->offsetX, 0.0f, &state->rateX, 4.0f, 9.0f, camera->unk7B4);
        func_150495B0(&state->offsetZ, 0.0f, &state->rateZ, 4.0f, 9.0f, camera->unk7B4);
    }
    VIEW(f32, 0x148) += state->offsetX;
    VIEW(f32, 0x150) += state->offsetZ;
    VIEW(f32, 0x13C) += state->offsetX;
    VIEW(f32, 0x144) += state->offsetZ;
    func_150491EC(&VIEW(struct17, 0x13C), &VIEW(struct17, 0x148), &VIEW(struct17, 0x130));
    func_15123A54(camera);
    func_1512E140(camera);
    func_15125594(camera);
}
#undef STICK
#undef ACTOR_YAW
#undef TILT
#undef CAM
#undef VIEW
#undef FOLLOW_TYPE
#undef CLAMP_PITCH
#undef YAW
#undef PITCH
#undef HEIGHT
#undef ZOOM

typedef struct { u16 buttons; s8 stickX; s8 stickY; u16 tail; } Input77AD0;
typedef struct {
    u8 reserved00[0x114];
    s16 height;
    u8 reserved116[0x1A];
    vertex direction, origin, target;
    u8 reserved154[0x18];
    f32 yaw, pitch;
    u8 reserved174[0x24];
    u8 active;
} ActorView14D110;

extern f32 D_800A3408, D_800A340C, D_800A3410, D_800A3414, D_800A3418;

/* Refresh the actor's view vectors only while the button and state allow it. */
void func_15121490(struct127 *actor, Input77AD0 *input) {
    ActorView14D110 *view;
    s32 mode;
    vertex target, origin;
    f32 angle;
    vertex direction;
    f32 projected;

    actor->unk31C->unk198 = 0;
    if (!(input->buttons & 0x10)) return;
    mode = actor->unk31C->unk78;
    if (mode == 9 || mode == 0x38 || mode == 0x39 || mode == 0x37 ||
        mode == 0x3B || mode == 0x15 || mode == 0x26 || mode == 0x3A) {
        view = (ActorView14D110 *)actor->unk31C;
        angle = (actor->unk40 - 90.0f) * D_800A3408;
        target.x = actor->x_position;
        target.y = actor->y_position + view->height * 0.75f;
        target.z = actor->z_position;
        origin = target;
        target.x = sinf(angle) * 100.0f + origin.x;
        target.y = origin.y;
        target.z = cosf(angle) * 100.0f + origin.z;
        origin.y += actor->y_position - actor->old_y_position;
        view->origin = origin;
        view->target = target;
        view->active = 1;
        direction.x = 1.0f;
        projected = cosf(view->pitch * D_800A340C) * direction.x;
        direction.y = sinf(view->pitch * D_800A3410) * direction.x;
        direction.x = projected;
        projected = cosf(view->yaw * D_800A3414) * direction.x;
        direction.z = sinf(view->yaw * D_800A3418) * direction.x;
        direction.x = projected;
        view->direction = direction;
    }
}

extern s32 D_800BE9F0;

/* Select the actor type's default motion parameters and optional flag. */
void func_151216F8(u8 *actor) {
    s32 type = actor[0x23E];

    if (type != 0) {
        if (type == 0x34) {
            *(f32 *)(actor + 0x190) = 80.0f;
            *(f32 *)(actor + 0x784) = 350.0f;
        } else if (type == 0x3B && (D_800BE9F0 == 0x41 || D_800BE9F0 == 0x3C)) {
            *(f32 *)(actor + 0x190) = -12.0f;
            *(f32 *)(actor + 0x99C) = -28.0f;
            *(f32 *)(actor + 0x784) = 106.0f;
        } else if (type == 2 || type == 0xA || type == 0x13) {
            *(u32 *)(actor + 0x84) |= 0x80;
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 135.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x12 && D_800BE9F0 == 0x3C) {
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 180.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0xF) {
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 480.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x38) {
            *(f32 *)(actor + 0x784) = 110.0f;
            *(f32 *)(actor + 0x190) = 5.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x15) {
            *(f32 *)(actor + 0x784) = 110.0f;
            *(f32 *)(actor + 0x190) = 25.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else {
            *(f32 *)(actor + 0x190) = 5.0f;
            *(f32 *)(actor + 0x784) = 75.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        }
    } else {
        *(f32 *)(actor + 0x784) = 90.0f;
        *(f32 *)(actor + 0x190) = 25.0f;
        *(f32 *)(actor + 0x99C) = 0.0f;
    }
}

/* Reset the actor's view state unless its resource blocks the reset. */
void func_151218C4(volatile ResetActor151218C4 *actor) {
    volatile ResetView151218C4 *view;

    if ((*actor->resourceFlags & 0x10) == 0) {
        if (actor->kind == 0x40) {
            if (actor->mode == 0xF) {
                actor->reset898 = 0.0f;
                actor->reset89C = 0.0f;
            }
            actor->target->unk198 = 0;
            actor->state = 0;
            actor->timer = 0x3C;
            view = &actor->view;
        } else {
            actor->timer = 0x3C;
            actor->state = 3;
            view = &actor->view;
        }
        actor->distance374 = 200.0f;
        actor->distance348 = 100.0f;
        actor->angleInteger = (s32)view->angle;
        view->active = 0;
        ((ResetActor151218C4 *)actor)->reset190 = 0.0f;
        ((ResetActor151218C4 *)actor)->reset99C = 0.0f;
        ((ResetActor151218C4 *)actor)->reset198 = 0.0f;
        func_1506160C(actor->commandTarget, 2, 0xFF, 0x20,
                      ((ResetActor151218C4 *)actor)->commandByte);
        if (actor->cleanupPending != 0) {
            func_151C9ED4((void *)actor);
            actor->cleanupPending = 0;
        }
    }
}
