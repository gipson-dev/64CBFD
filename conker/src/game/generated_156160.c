#include <ultra64.h>

#include "structs.h"
#include "variables.h"

/* Camera state and movement for asm/156160.s. */

typedef struct {
    u16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    u8 padC[0x18];
} Generated156160Slot;

extern f32 D_800A3610;
extern Generated156160Slot D_800DC028[];

typedef struct { f32 x,y,z; } CameraCommandVector;
typedef char CameraSizeCheck[sizeof(struct108)==0x9A0 ? 1 : -1];
#define COMMAND_FIELD(t,p,o) (*(t *)((u8 *)(p)+(o)))
f32 cosf(f32);
void func_1501B320(s32);
f32 func_15048A70(f32, f32);
s32 func_1509BE40(s32, ...);
void func_150A09D0(s32);
void func_150A11C4(struct127 *);
void func_1510B128(s32, f32, f32, f32, f32);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(struct108 *);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
void func_15126138(struct108 *);
void func_15127EB8(struct108 *);
void func_15127FEC(struct108 *, s32, s32);
void func_151283B8(struct108 *);
void func_151287E0(struct108 *, f32 *, f32 *);
void func_1512D560(u8 *, s32, void *);
u8 *func_1512D604(u8 *);
s32 func_1512D6B0(u8 *);
void func_1512D6F0(u8 *);
void func_1512E8E0(struct108 *);
void func_151C9BA0(struct108 *, s32);
void func_151C9ED4(void *);
f32 sinf(f32);
extern CameraCommandVector D_80089544;
extern f32 D_800C3648;
extern u8 D_800C3672;
extern s32 D_800C3678;
extern s32 D_800C367C;

/* Drain camera commands until the interpreter yields. Commands 5 and 6
 * transfer a complete camera between live and saved slots. */
void func_15128CB0(struct108 *camera) {
    CameraCommandVector *volatile source;
    CameraCommandVector *eye;
    f32 yaw;
    f32 height;
    f32 angleRadians;
    f32 surfaceResult;
    volatile CameraCommandVector point;
    f32 blendWeight = 1.0f;

    u8 *payload;
    u8 view;
    u8 *command;

    COMMAND_FIELD(s16, camera, 0x6CC) = 0;
    if ((COMMAND_FIELD(s32, camera, 0x734) != 0) && (func_1512D6B0((u8 *)camera) != 0)) {
        if ((func_1509BE40(1, COMMAND_FIELD(s32, camera, 0x734), 6, 0x9000) != 0) && (COMMAND_FIELD(s32, camera, 0x738) != 0)) {
            func_1512D560((u8 *)camera, 1, ((COMMAND_FIELD(s32, camera, 0x734) & 0xFFF) * 0x34) + *(u8 **)D_800D3098);
            COMMAND_FIELD(s16, camera, 0x700) = (s16) (COMMAND_FIELD(s32, camera, 0x734) & 0xFFF);
        } else {
            COMMAND_FIELD(s32, camera, 0x734) = 0;
            COMMAND_FIELD(s32, camera, 0x738) = 0;
        }
    }
    if (func_1512D6B0((u8 *)camera) != 0) {
        if (camera->unk2C & 1) {
            func_151239CC(camera, 0xC);
        }
    } else if (func_1512D6B0((u8 *)camera) == 0) {
        do {
            command = func_1512D604((u8 *)camera);

            switch (COMMAND_FIELD(s32, command, 0x0)) {
            case 5:
                camera->unk23E = COMMAND_FIELD(u8, camera->unk3D4, 0x78);
                if (!camera->unk23E) {
                    func_151239CC(camera, 1);
                    COMMAND_FIELD(u8, camera->unk3D4, 0x198) = 0U;
                    COMMAND_FIELD(u8, camera->unk3D4, 0x197) = 0U;
                    COMMAND_FIELD(s16, camera, 0x5F8) = 1;
                    COMMAND_FIELD(s16, camera, 0x5FC) = 2;
                    COMMAND_FIELD(u8, camera->unk3D4, 0x198) = 0U;
                    camera->unk73C = 0;
                    func_15127EB8(camera);
                    D_80089524[camera->unk23D] = 0;
                    D_80089534[camera->unk23D] = 0;
                } else {
                    D_80089524[camera->unk23D] = (s32) COMMAND_FIELD(u8, camera->unk3D4, 0x197);
                    D_80089534[camera->unk23D] = (s32) COMMAND_FIELD(u8, camera->unk3D4, 0x198);
                }
                func_1512D6F0((u8 *)camera);
                if (COMMAND_FIELD(u8, camera, 0x84C) != 0) {
                    func_151C9ED4(camera);
                    COMMAND_FIELD(u8, camera, 0x84C) = 0U;
                }

                ((struct108 *)D_800DC010)[COMMAND_FIELD(s32, command, 4)] = D_800DBFF0[camera->unk23D];
                func_15123934(camera, 0x40000, 0, 0, 0xA);
                camera->unk5F0 = (s32) (camera->unk5F0 | 4);
                COMMAND_FIELD(f32, camera, 0x3A4) = -1.0f;
                break;
            case 6:
                camera->unk23E = (u8) COMMAND_FIELD(u8, camera->unk3D4, 0x78);
                if (D_80089520 != 0) {
                    D_80089520 -= 1;
                } else if (camera->unk2C == 0x40000) {
                    yaw = COMMAND_FIELD(f32, camera, 0x3A4);
                    if (D_800D2DB0 != 999.0f) {
                        yaw = D_800D2DB0;
                        D_800D2DB0 = 999.0f;
                    }
                    func_151239CC(camera, 0xA);
                    if (D_800C3672 != 0) {
                        COMMAND_FIELD(f32, camera, 0x820) = 999.0f;
                        COMMAND_FIELD(u16, camera, 0x834) = 0U;
                        COMMAND_FIELD(s16, camera, 0x7F4) = 0;
                    }
                    if (COMMAND_FIELD(u16, camera, 0x834) == 0) {

                        D_800DBFF0[camera->unk23D] = ((struct108 *)D_800DC010)[COMMAND_FIELD(s32, command, 4)];

                        /* The global holds the base of a per-view pointer table. */
                        view = camera->unk23D;
                        camera->unk36C = ((u16 **)D_800BE728[0])[view];
                        camera->unk36A = (u16) D_800BE710[view];
                        camera->unk23C = 1;
                        camera->unk23E = (u8) COMMAND_FIELD(u8, camera->unk3D4, 0x78);
                        source = (CameraCommandVector *)((u8 *)camera + 0x2F8);
                        func_1512E8E0(camera);
                        eye = source;
                        if (D_80089534[camera->unk23D] != 0) {
                            camera->unk36A = (u16) (camera->unk36A | 0x10);
                            *(camera->unk36C) |= 0x10;
                            yaw = COMMAND_FIELD(f32, camera, 0x774);
                        } else if (D_80089524[camera->unk23D] != 0) {
                            if (((camera->unk23E == 0xC) && (COMMAND_FIELD(u16, camera->unk3D0, 0x84) != 0x76)) || (camera->unk23E == 0x1B) || (*camera->unk36C & 0x10)) {
                                camera->unk36A = (u16) (camera->unk36A | 0x10);
                                *(camera->unk36C) |= 0x10;
                                COMMAND_FIELD(u8, camera->unk3D4, 0x197) = (u8) D_80089524[camera->unk23D];
                                func_151C9BA0(camera, camera->unk23E);
                                yaw = COMMAND_FIELD(f32, camera, 0x774);
                            } else {
                                COMMAND_FIELD(u8, camera->unk3D4, 0x198) = 0U;
                                camera->unk73C = 0;
                                D_80089524[camera->unk23D] = 0;
                                D_80089534[camera->unk23D] = 0;
                                func_15127EB8(camera);
                            }
                        } else {
                            COMMAND_FIELD(u8, camera->unk3D4, 0x198) = 0U;
                            camera->unk73C = 0;
                            func_15127EB8(camera);
                        }
                        func_15126138(camera);
                        if (camera->unk5F0 & 2) {
                            yaw = COMMAND_FIELD(f32, camera->unk3D0, 0x40) - 180.0f;
                        }
                        camera->unk37C = yaw;
                        camera->unk39C = (f32) (yaw * 0.017453292f);
                        *(CameraCommandVector *)((u8 *)camera + 0x2E0) = *(CameraCommandVector *)((u8 *)camera + 0x2BC);
                        *(CameraCommandVector *)((u8 *)camera + 0x2EC) = *eye;
                        *(CameraCommandVector *)((u8 *)camera + 0x2C8) = *(CameraCommandVector *)((u8 *)camera + 0x2BC);
                        *(CameraCommandVector *)((u8 *)camera + 0x304) = *eye;
                        func_150A09D0(D_800BE9E4);
                        func_150A11C4(&D_800CC2D0[camera->unk23D]);
                        func_1512E8E0(camera);
                        func_151287E0(camera, 0, 0);
                        func_151283B8(camera);
                        func_15126138(camera);
                        camera->unk5F0 = (s32) (camera->unk5F0 | 4);
                        camera->unk670 = 0.0f;
                        COMMAND_FIELD(f32, camera, 0x678) = 0.0f;
                        COMMAND_FIELD(u8, camera, 0x8ED) = 1;
                        camera->unk23C = 1;
                        camera->unk674 = 1.0f;
                    } else {
                        view = camera->unk23D;
                        camera->unk36C = ((u16 **)D_800BE728[0])[view];
                        camera->unk36A = (u16) D_800BE710[view];
                        func_15127FEC(camera, D_800C367C, D_800C3678);
                        camera->unk23C = 0;
                    }
                }
                break;
            case 8:
                COMMAND_FIELD(f32, camera, 0x3A4) = (f32) COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 0x4), 0xC);
                break;
            case 9:
                camera->unk364 = COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 4), 0);
                break;
            case 10:
                payload = COMMAND_FIELD(u8 *, command, 0x4);
                COMMAND_FIELD(u16, camera, 0x834) = (u16) COMMAND_FIELD(s32, payload, 0x10);
                height = COMMAND_FIELD(f32, payload, 0xC);
                if (999.0f == height) {
                    COMMAND_FIELD(f32, camera, 0x820) = (f32) (COMMAND_FIELD(f32, camera->unk3D0, 0x40) - 180.0f);
                } else {
                    COMMAND_FIELD(f32, camera, 0x820) = height;
                }
                break;
            case 7:
                payload = COMMAND_FIELD(u8 *, command, 0x4);
                camera->unk2F8 = (f32) COMMAND_FIELD(f32, payload, 0x14);
                camera->unk2FC = (f32) COMMAND_FIELD(f32, payload, 0x18);
                camera->unk300 = (f32) COMMAND_FIELD(f32, payload, 0x1C);
                if (((COMMAND_FIELD(s32, payload, 0x0)) == 0) || ((COMMAND_FIELD(s32, payload, 0x0)) == 2)) {
                    camera->unk2A4 = (f32) COMMAND_FIELD(f32, payload, 0x20);
                    camera->unk2A8 = (f32) COMMAND_FIELD(f32, payload, 0x24);
                    COMMAND_FIELD(f32, camera, 0x2AC) = (f32) COMMAND_FIELD(f32, payload, 0x28);
                    camera->unk19C = (f32) COMMAND_FIELD(f32, payload, 0x30);
                    camera->unk1A0 = (f32) COMMAND_FIELD(f32, payload, 0x34);
                    camera->unk1A4 = (f32) COMMAND_FIELD(f32, payload, 0x30);
                    camera->unk1A8 = (f32) COMMAND_FIELD(f32, payload, 0x34);
                    *(CameraCommandVector *)((u8 *)camera + 0x2BC) = *(CameraCommandVector *)((u8 *)camera + 0x2A4);
                    camera->unk3A8 = 0.0f;
                    camera->unk5E8 = 0.0f;
                    camera->unk38C = 0.0f;
                    COMMAND_FIELD(f32, camera, 0x5EC) = (f32) COMMAND_FIELD(f32, payload, 0x2C);
                } else {
                    point = D_80089544;
                    if (COMMAND_FIELD(f32, payload, 0x20) > 180.0f) {
                        do {
                            COMMAND_FIELD(f32, payload, 0x20) = (f32) (COMMAND_FIELD(f32, payload, 0x20) - 360.0f);
                        } while (COMMAND_FIELD(f32, payload, 0x20) > 180.0f);
                    }
                    if (COMMAND_FIELD(f32, payload, 0x24) > 180.0f) {
                        do {
                            COMMAND_FIELD(f32, payload, 0x24) = (f32) (COMMAND_FIELD(f32, payload, 0x24) - 360.0f);
                        } while (COMMAND_FIELD(f32, payload, 0x24) > 180.0f);
                    }
                    if (COMMAND_FIELD(f32, payload, 0x28) > 180.0f) {
                        do {
                            COMMAND_FIELD(f32, payload, 0x28) = (f32) (COMMAND_FIELD(f32, payload, 0x28) - 360.0f);
                        } while (COMMAND_FIELD(f32, payload, 0x28) > 180.0f);
                    }
                    COMMAND_FIELD(f32, camera, 0x5EC) = (f32) COMMAND_FIELD(f32, payload, 0x20);
                    angleRadians = COMMAND_FIELD(f32, payload, 0x24) * 0.017453292f;
                    source = (CameraCommandVector *)((u8 *)camera + 0x2A4);
                    point.y = sinf(angleRadians) * -point.z;
                    point.z = cosf(angleRadians) * point.z;
                    if (D_800DBFF4.bytes[0] != 0) {
                        camera->unk37C = (f32) COMMAND_FIELD(f32, payload, 0x28);
                        camera->unk380 = (f32) COMMAND_FIELD(f32, payload, 0x28);
                        angleRadians = camera->unk37C;
                        camera->unk39C = angleRadians * 0.017453292f;
                        camera->unk3A0 = (f32) (camera->unk380 * 0.017453292f);
                    } else {
                        angleRadians = camera->unk37C;
                    }
                    angleRadians = (angleRadians + (func_15048A70(angleRadians, COMMAND_FIELD(f32, payload, 0x28)) * blendWeight)) * 0.017453292f;
                    point.x = sinf(angleRadians) * point.z;
                    point.z = cosf(angleRadians) * point.z;
                    point.x += COMMAND_FIELD(f32, payload, 0x14);
                    point.y += COMMAND_FIELD(f32, payload, 0x18);
                    point.z += COMMAND_FIELD(f32, payload, 0x1C);
                    camera->unk19C = (f32) COMMAND_FIELD(f32, payload, 0x2C);
                    camera->unk1A0 = (f32) COMMAND_FIELD(f32, payload, 0x30);
                    camera->unk1A4 = (f32) COMMAND_FIELD(f32, payload, 0x2C);
                    camera->unk1A8 = (f32) COMMAND_FIELD(f32, payload, 0x30);
                    camera->unk2A4 = point.x;
                    camera->unk2A8 = point.y;
                    COMMAND_FIELD(f32, camera, 0x2AC) = point.z;
                    *(CameraCommandVector *)((u8 *)camera + 0x2BC) = *source;
                    camera->unk3A8 = 0.0f;
                    camera->unk5E8 = 0.0f;
                    camera->unk38C = 0.0f;
                }
                if (COMMAND_FIELD(u8, &D_800C35EA, COMMAND_FIELD(s32, payload, 0x4)) == 1) {
                    D_800C3648 = COMMAND_FIELD(f32, payload, 0x8);
                    func_1510B128(camera->unk23D, camera->unk19C, camera->unk1A0, 1.0f, 0.0f);
                }
                if (D_800DBFF4.bytes[0] != 0) {
                    func_1501B320(0);
                }
                if (D_800BEAC0 == 0) {

                    func_1510E7A4((s32)camera + 0x644, (s32)camera + 0x648, (s32)&surfaceResult, (s32)camera + 0x360, (s32)camera + 0x640, 0, camera->unk2F8, camera->unk2FC, camera->unk300, camera->unk2FC, 0, 0, -10000.0f, camera->unk2FC);
                    func_151236D0(camera);
                }
                break;
            case 1:
                camera->unk6FC = (s32) COMMAND_FIELD(u8, COMMAND_FIELD(u8 *, command, 0x4), 0x17);
                COMMAND_FIELD(s32, camera, 0x718) = COMMAND_FIELD(s32, COMMAND_FIELD(u8 *, command, 0x4), 0x18);
                COMMAND_FIELD(s32, camera, 0x71C) = COMMAND_FIELD(s32, COMMAND_FIELD(u8 *, command, 0x4), 0x1C);
                COMMAND_FIELD(s32, camera, 0x704) = COMMAND_FIELD(s32, COMMAND_FIELD(u8 *, command, 0x4), 0x20);
                COMMAND_FIELD(s16, camera, 0x70C) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0x0);
                COMMAND_FIELD(s16, camera, 0x70E) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0x2);
                COMMAND_FIELD(s16, camera, 0x710) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0x4);
                COMMAND_FIELD(s16, camera, 0x712) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0x6);
                COMMAND_FIELD(s16, camera, 0x714) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0x8);
                COMMAND_FIELD(s16, camera, 0x716) = (s16) COMMAND_FIELD(s16, COMMAND_FIELD(u8 *, command, 0x4), 0xA);
                COMMAND_FIELD(f32, camera, 0x720) = (f32) COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 0x4), 0x28);
                COMMAND_FIELD(f32, camera, 0x724) = (f32) COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 0x4), 0x24);
                COMMAND_FIELD(f32, camera, 0x728) = (f32) COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 0x4), 0x30);
                COMMAND_FIELD(s16, camera, 0x6CC) = 1;
                COMMAND_FIELD(f32, camera, 0x72C) = (f32) COMMAND_FIELD(f32, COMMAND_FIELD(u8 *, command, 0x4), 0x2C);
                break;
            }
        } while (func_1512D6B0((u8 *)camera) == 0);
    }
}

#undef COMMAND_FIELD

void func_151298C0(struct108 *arg0, s32 arg1) {
    if (D_80089550 != 0) {
        D_800DC028[arg0->unk23D].unk2 = 0;
        D_800DC028[arg0->unk23D].unk4 = -1.0f;
        D_800DC028[arg0->unk23D].unk8 = D_800A3610;
    }
}

extern f32 D_800A3614, D_800A3618, D_800A361C;
void func_15048F90(struct17 *, struct17 *, struct17 *);
void func_1504917C(struct17 *, struct17 *);
void func_15049148(struct17 *, f32, struct17 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1512C150(struct108 *);
s32 func_150A3FC4(f32, f32, void *, s16 *, f32 *);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(struct108 *);
f32 sqrtf(f32);

#define FIELD(type, off) (*(type *)((u8 *)camera + (off)))
#define F(off) FIELD(f32, off)

/* Camera mode 0x40 follows the target outside a fixed radius. */
void func_15129934(struct108 *camera) {
    f32 distance;
    struct17 direction;
    f32 z, y, x;
    f32 surface;

    if (D_80089550 && !camera->unk73C) {
        F(0x27C) = F(0x288);
        F(0x280) = F(0x28C);
        F(0x284) = F(0x290);
        func_15048F90(&FIELD(struct17, 0x27C), &FIELD(struct17, 0x2BC), &direction);
        func_1504917C(&direction, &direction);
        /* Extend only by the portion of the separation beyond the radius. */
#define CAMERA_SQUARE(value) ((value) * (value))
        distance = sqrtf(CAMERA_SQUARE(camera->unk2C4 - F(0x284)) +
                         (CAMERA_SQUARE(camera->unk2C0 - F(0x280)) +
                          CAMERA_SQUARE(camera->unk2BC - F(0x27C)))) - F(0x278);
#undef CAMERA_SQUARE
        if (distance < 0) distance = 0;
        func_15049148(&direction, distance, &direction);
        x = F(0x27C) + direction.unk0;
        if (FIELD(s32, 0x704) & 15) y = F(0x280);
        else y = F(0x280) + direction.unk4 * D_800A3614;
        z = F(0x284) + direction.unk8;

        /* Each axis rechecks the reset flag after the preceding spring call. */
        if (camera->unk23C) {
            camera->unk2F8 = x;
            camera->unk304 = x;
            F(0x3C0) = 0.0f;
        } else {
            func_150495B0(&camera->unk2F8, x, &F(0x3C0), 1.0f, 3.0f, camera->unk7B4);
        }
        if (camera->unk23C) {
            camera->unk2FC = y;
            camera->unk308 = y;
            F(0x3C4) = 0.0f;
        } else {
            func_150495B0(&camera->unk2FC, y, &F(0x3C4), 1.0f, 2.0f, camera->unk7B4);
        }
        if (camera->unk23C) {
            camera->unk300 = z;
            camera->unk30C = z;
            F(0x3C8) = 0.0f;
        } else {
            func_150495B0(&camera->unk300, z, &F(0x3C8), 1.0f, 3.0f, camera->unk7B4);
        }
        func_1512C150(camera);
        /* Fall back to a surface query when the cached triangle cannot be used. */
        if (camera->unk23C || (camera->unk84 & 0x400000) ||
            !func_150A3FC4(camera->unk2F8, camera->unk300, FIELD(void *, 0x644),
                           &FIELD(s16, 0x648), &F(0x35C))) {
            func_1510E7A4(0, 0, (s32)&surface, (s32)&F(0x360), (s32)&F(0x640), 0,
                          camera->unk2F8, camera->unk2FC, camera->unk300, camera->unk2FC,
                          0, 0, D_800A3618, camera->unk2FC);
            if (F(0x364) != D_800A361C) F(0x360) = F(0x364);
            func_151236D0(camera);
        }
        F(0x974) = 1.0f;
        F(0x96C) = F(0x97C) = F(0x964) = 1.0f;
        F(0x978) = 2.0f;
        F(0x970) = F(0x980) = F(0x968) = 2.0f;
    }
}
#undef F
#undef FIELD
