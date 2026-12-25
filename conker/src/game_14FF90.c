#include <ultra64.h>

/* Retail keeps the camera in the vector helper's unused fourth argument. */
#define func_15048F90 func_15048F90_legacy_three_argument_signature
#include "functions.h"
#undef func_15048F90
extern void func_15048F90();
#define D_800C3600 D_800C3600_legacy_pointer_declaration
#include "variables.h"
#undef D_800C3600
void func_151C9ED4(struct108 *);

typedef struct {
    u8 opaque0[0x114];
    s16 height;
} ActorPositionMetadata14FF90;
void func_15143134(f32 *, f32 *, u8 *);


typedef struct {
    u16 soundId;
    s16 x, y, z;
    u8 pad08[8];
    u32 flags;
    u32 pad14;
    struct108 *camera;
    u32 packedScale;
    u32 pad20;
    u16 handle;
    u8 pad26[10];
} CameraSoundRecord14FF90;
typedef struct {
    u8 pad00[0x174];
    f32 factor174, factor178;
    u8 pad17C[0x1B];
    u8 state;
} CameraActorScale14FF90;

extern u16 D_800894E0[2][3];
extern f32 D_800A3580;
void func_151CC290(void *);

void func_1508EF80(f32 *, f32 *, f32, f32 *);

/* Float fields hidden by the shared camera padding, plus its two vectors. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad00[0x2C];
    s32 flags;
    u8 pad30[0x26C];
    f32 phase;
    u8 pad2A0[0x1C];
    f32 pivot[3];
    u8 pad2C8[0x30];
    f32 position[3];
    u8 pad304[0x2E8];
    f32 amplitude;
    s32 secondaryFlags;
} CameraWobble14FF90;

void func_1515BA10(s32);
void func_1515BA1C(s16);
void func_1515BA48(s32);
void func_1515BA54(s16);
s32 func_1515BA80(s16);
s32 func_1515BAAC(s16);
void func_15124B18(struct108 *);
/* Access recovered scalar fields inside unresolved SDK storage. */
#ifdef __GNUC__
typedef f32 CameraFlagFloat14FF90 __attribute__((__may_alias__));
typedef s16 CameraFlagShort14FF90 __attribute__((__may_alias__));
#else
typedef f32 CameraFlagFloat14FF90;
typedef s16 CameraFlagShort14FF90;
#endif

void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15125594(struct108 *);
/* Camera-local layout for the actor blend and its offset springs. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad00[0x95];
    u8 state;
    u8 pad96[6];
    u32 flags;
} CameraPositionActivity14FF90;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad00[0x23C];
    u8 counter;
    u8 pad23D[7];
    s16 paired;
    u16 pad246;
    struct127 *partner;
    u8 pad24C[0x58];
    f32 x, y, z;
    u8 pad2B0[0xC];
    f32 outputX, outputY, outputZ;
    u8 pad2C8[0xD4];
    f32 heading;
    u8 pad3A0[0x14];
    f32 strength, damping;
    u8 pad3BC[0x14];
    struct127 *primary;
    CameraPositionActivity14FF90 *secondary;
    u8 pad3D8[0x298];
    f32 factor, targetFactor, factorVelocity;
    u8 pad67C[0x138];
    f32 deltaTime;
    u8 pad7B8[0x3C];
    u16 disabled;
    u8 pad7F6[0x19E];
    f32 offset, offsetVelocity, targetOffset;
} CameraPosition14FF90;

struct127 *func_15125490(struct108 *);
void func_1511FC60(struct108 *);

/* Camera update helpers. */
void func_15097798(s32 view);
void func_1510B128(s32 index, f32 offsetX, f32 offsetY, f32 scale, f32 nearFallback);
void func_151287E0(struct108 *, f32 *, f32 *);
void func_15128CB0(struct108 *camera);
void func_1512B100(u8 *camera);
void func_1512BB10(struct108 *camera);
void func_1512C068(struct108 *camera);
void func_1512C150(struct108 *camera);
void func_1512C200(s32 address);
/* The radius helper uses a private camera layout in generated_157840.c. */
void func_1512C20C();
void func_1512D390(u8 *camera);
void func_1512D980(struct108 *camera);
void func_1512E8E0(struct108 *camera);
void func_15130230(s32 address, s32 mode);
void func_151284C4(struct108 *camera);
void func_15122C5C(struct108 *);
void func_15123070(struct108 *camera);
void func_1512317C(struct108 *camera);
void func_15123568(struct108 *camera);
void func_151236D0(struct108 *camera);
void func_15123A54(struct108 *);
extern f32 D_800895B0, D_800DC000;
extern u8 D_800BEA0C;
void func_150AD8B0(struct17 *, struct17 *, struct17 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32, s32, f32);
void func_151247C0(CameraPosition14FF90 *camera);
void func_15124C38(struct108 *, f32 *);
void func_151256BC(CameraWobble14FF90 *camera);
void func_15125924(struct108 *camera);
void func_15125A6C(struct108 *camera);
void func_15125C40(struct108 *camera);
void func_15125DB4(struct108 *camera);
void func_1512623C(struct127 *, ActorPositionMetadata14FF90 *, s32, f32 *, f32 *, f32 *, s32);
s32 func_15126378(struct108 *camera);
s32 func_15127520(CameraSoundRecord14FF90 *, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
s32 func_151277B0(CameraSoundRecord14FF90 *, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
s32 func_15128030(struct108 *);
void func_151283B8(struct108 *camera);
s32 func_15128540(s32 arg0);

void func_15120158(struct108 *);
void func_15121C80(struct108 *, f32);
void func_151220D0(struct108 *);
void func_15122170(struct108 *);
void func_15122440(struct108 *);
void func_15122980(struct108 *);
void func_15129934(struct108 *);
void func_1512DEA4(struct108 *);

extern f32 D_800A34B0[4][2];
extern f32 D_800A34D0;
extern f32 D_800A34D4;
extern f32 D_800A34D8;
extern f32 D_800A34DC;
extern f32 D_800A34E0;
extern f32 D_800A34E4;
extern f32 D_800A34E8;
extern f32 D_800A34EC;
extern f32 D_800A34F0;
extern f32 D_800A34F4;
extern f32 D_800A34F8;
extern f32 D_800A34FC;
extern f32 D_800A3500;
extern f32 D_800A3504;
extern f32 D_800A3508;
extern f32 D_800A350C;
extern f32 D_800A3510;
extern f32 D_800A3514;
extern f32 D_800A3518;
extern f32 D_800A351C;
extern f32 D_800A3520;
extern f32 D_800A3524;
extern f32 D_800A3528;
extern f32 D_800A352C;
extern f32 D_800A3530;
extern f32 D_800A3534;
extern f32 D_800A3538;
extern f32 D_800A353C;
extern f32 D_800A3540;
extern f32 D_800A3544;
extern f32 D_800A3548;
extern f32 D_800A354C;
extern f32 D_800A3550;
extern f32 D_800A3554;
extern f32 D_800A3558;
extern f32 D_800A355C;
extern f32 D_800A3560;
extern f32 D_800A3564;
extern f32 D_800A3568;
extern f32 D_800A356C;
extern f32 D_800A3570;
extern f32 D_800A3574;
extern f32 D_800A3578;
extern f32 D_800A357C;
extern f32 D_800A3580;
extern f32 D_800A3584;
extern f32 D_800A3588;
extern f32 D_800A358C;
extern f32 D_800A3590;
extern f32 D_800A3594;
extern f32 D_800A3598;
extern f32 D_800A359C;
extern f32 D_800A35A0;
extern f32 D_800A35A4;
extern f32 D_800A35A8;
extern f32 D_800A35AC;


#if 0
f32 D_800A34B0[4][2] = {
    { 267.0f, 100.0f },
    { 247.0f, 100.0f },
    { 370.0f, 185.0f },
    { 530.0f, 400.0f }
};

f32 D_800A34D0 = 0.01666666753590107f;
f32 D_800A34D4 = 0.10000000149011612f;
f32 D_800A34D8 = 999.0f;
f32 D_800A34DC = 0.01745329238474369f;
f32 D_800A34E0 = 0.01745329238474369f;
f32 D_800A34E4 = 0.01745329238474369f;
f32 D_800A34E8 = 0.01745329238474369f;
f32 D_800A34EC = 530.0f;
f32 D_800A34F0 = 3.1415927410125732f;
f32 D_800A34F4 = 3.1415927410125732f;
f32 D_800A34F8 = 0.3253220021724701f;
f32 D_800A34FC = 1.5707963705062866f;
f32 D_800A3500 = 1.5707963705062866f;
f32 D_800A3504 = 0.6499999761581421f;
f32 D_800A3508 = 0.550000011920929f;
f32 D_800A350C = 0.8999999761581421f;
f32 D_800A3510 = 0.8500000238418579f;
f32 D_800A3514 = -10000.0f;
f32 D_800A3518 = 0.0033333334140479565f;
f32 D_800A351C = 57.2957763671875f;
f32 D_800A3520 = 0.01745329238474369f;
f32 D_800A3524 = 0.01745329238474369f;
f32 D_800A3528 = 0.01745329238474369f;
f32 D_800A352C = 0.01745329238474369f;
f32 D_800A3530 = 0.01745329238474369f;
f32 D_800A3534 = 6.2831854820251465f;
f32 D_800A3538 = 0.01745329238474369f;
f32 D_800A353C = 0.03999999910593033f;
f32 D_800A3540 = 0.05000000074505806f;
f32 D_800A3544 = 0.07999999821186066f;
f32 D_800A3548 = 0.03999999910593033f;
f32 D_800A354C = 0.05000000074505806f;
f32 D_800A3550 = 0.01745329238474369f;
f32 D_800A3554 = 0.01745329238474369f;
f32 D_800A3558 = 0.019999999552965164f;
f32 D_800A355C = 0.01745329238474369f;
f32 D_800A3560 = 0.6000000238418579f;
f32 D_800A3564 = 10000.0f;
f32 D_800A3568 = 10000.0f;
f32 D_800A356C = -0.01745329238474369f;
f32 D_800A3570 = -0.01745329238474369f;
f32 D_800A3574 = -0.01745329238474369f;
f32 D_800A3578 = -0.01745329238474369f;
f32 D_800A357C = -0.9399999976158142f;
f32 D_800A3580 = -10000.0f;
f32 D_800A3584 = 0.01666666753590107f;
f32 D_800A3588 = 0.01745329238474369f;
f32 D_800A358C = 0.02500000037252903f;
f32 D_800A3590 = -0.01745329238474369f;
f32 D_800A3594 = -0.01745329238474369f;
f32 D_800A3598 = -0.01745329238474369f;
f32 D_800A359C = -0.01745329238474369f;
f32 D_800A35A0 = 999.0f;
f32 D_800A35A4 = 0.01745329238474369f;
f32 D_800A35A8 = 999.0f;
f32 D_800A35AC = 999.0f;
#endif

void func_15122AE0(void) {
    struct108 *temp_s0;
    s16 i;
    f32 temp_f20;

    temp_f20 = D_800BEA08 * D_800A34D0;

    for (i = 0; i <= D_80082FA0; i++) {
        temp_s0 = &D_800DBFF0[i]; // ???
        if (func_150859AC(i, 0) || (i == 0)) {
            temp_s0->unk7B4 = temp_f20;
            if ((D_800BEAC0 == 0) || (D_800C35EA != 0) || (D_800D2DB4 != 0)) {
                func_151239CC(temp_s0, 5);
                func_15122C5C(temp_s0);
            } else {
                func_15123934(temp_s0, 8192, 0, temp_s0->unk134, 5);
                func_1512C490(temp_s0);
            }
        }
    }
    D_800894B0 += 1;
}

/* Update one camera view and its projection for the current frame. */
void func_15122C5C(struct108 *camera) {
    u8 view;
    struct17 *target;
    struct17 *position;

    if (camera->unk23C) {
        *(struct17 *)&camera->unk2E0 = *(struct17 *)&camera->unk2BC;
        *(struct17 *)&camera->unk2EC = *(struct17 *)&camera->unk2F8;
    }
    position = (struct17 *)&camera->unk2BC;
    target = (struct17 *)&camera->unk2F8;

    if ((camera->unk3D4 != NULL) && (camera->unk73C != 3) &&
        ((camera->unk2C != 0x100) || (camera->unk73C != 0))) {
        camera->unk23E = ((u8 *)camera->unk3D4)[0x78];
    }

    if (D_800DBFF4.bytes[camera->unk23D] != 4) {
        camera->unk5F0 &= ~4;
    }
    if (!(camera->unk2C & 0x400000)) {
        *position = *(struct17 *)&camera->unk2E0;
        *target = *(struct17 *)&camera->unk2EC;
    }

    /* Snapshot the view before applying this frame's camera updates. */
    view = camera->unk23D;
    camera->unk36C = ((u16 **)D_800BE728[0])[view];
    camera->unk36A = D_800BE710[view];
    *(struct17 *)&camera->unk304 = *target;
    camera->unk358 = camera->unk35C;
    *(struct17 *)&camera->unk2C8 = *position;

    /* Snap the projection offsets on reset and ease toward them afterward. */
    if (camera->unk23C != 0) {
        camera->unk19C = camera->unk1A4;
        camera->unk1A0 = camera->unk1A8;
    } else {
        f32 x = camera->unk19C;
        f32 y = camera->unk1A0;
        f32 blend = D_800A34D4;
        camera->unk19C = camera->unk19C + (camera->unk1A4 - x) * blend;
        camera->unk1A0 = camera->unk1A0 + (camera->unk1A8 - y) * blend;
    }

    {
        f32 nearFallback = (camera->unk2C & 0x100) ? 16.0f : 0.0f;
        u32 slot = camera->unk23D;

        func_1510B128(camera->unk23D, camera->unk19C, camera->unk1A0,
                      *(f32 *)((u8 *)D_800BE628 + slot * 0x180 + 0x84), nearFallback);
    }
    func_15097798(camera->unk23D);
    func_15125A6C(camera);
    func_15128CB0(camera);
    func_15125DB4(camera);
    if ((camera->unk3D4->unk120 != 0) && (camera->unk3D4->unk197 != 0)) {
        func_15127EB8(camera);
    }
    if (func_15128540((s32)camera) == 0) {
        if ((camera->unk84 & 0x8000000) && ((camera->unk84 & 0x400) == 0)) {
            func_1512E8E0(camera);
        }
        func_15130230((s32)camera, D_800BE9F0);
        func_15126138(camera);
        func_15125C40(camera);
        func_15128680(camera);
        func_1512317C(camera);
        func_15125394(camera);
        if (!(camera->unk84 & 0x8000000) && ((camera->unk84 & 0x400) == 0)) {
            func_1512E8E0(camera);
        }
        func_15123568(camera);
        func_1512C200((s32)camera);
        func_15125924(camera);
        func_151283B8(camera);
        /* Reset runs two additional passes through the position solver. */
        if (camera->unk23C != 0) {
            func_15125594(camera);
            func_15123070(camera);
            func_151283B8(camera);
            func_151283B8(camera);
        }
        func_15123508(camera);
        if (((camera->unk84 & 2) != 0) && (camera->unk3D4->unk120 == 0)) {
            func_1512D390((u8 *)camera);
        }
        func_15125594(camera);
        func_151256BC((CameraWobble14FF90 *)camera);
        func_1512D980(camera);
        func_1512C068(camera);
        func_1512B100((u8 *)camera);
        func_1512C20C(camera);
        func_1512BB10(camera);
        if (camera->unk23C != 0) {
            func_1512C068(camera);
            func_1512B100((u8 *)camera);
            func_1512C20C(camera);
            func_1512BB10(camera);
        }
        func_15125594(camera);
        func_15123070(camera);
        if (camera->unk7F4 == 0) {
            func_151287E0(camera, 0, 0);
        }
        func_1512C150(camera);
        func_151284C4(camera);
    }
}
/* Update and normalize the camera heading relative to its tracked actor. */
void func_15123070(struct108 *camera) {
    f32 heading;
    struct17 direction;
    f32 special_heading;

    if ((camera->unk6C8 != 0) &&
            ((camera->unk6FC == 10) || (camera->unk6FC == 14))) {
        func_15048F90((struct17 *)&camera->unk618, &camera->unk2A4, &direction, camera);
        special_heading = camera->unk37C - func_15048FC8(&direction);
        camera->unk390 = special_heading;
    } else {
        heading = camera->unk3D0->unk40 - camera->unk37C - 180.0f;
        while (heading < 0.0f) {
            heading += 360.0f;
        }
        camera->unk390 = heading;
    }
    while (camera->unk390 < -360.0f) {
        camera->unk390 += 360.0f;
    }
}
/* Gate camera mode 0x100 and maintain its actor transition state. */
void func_1512317C(struct108 *camera) {
    struct127 *actor;
    s32 old100;
    s32 old200;
    s32 stunned;
    s32 blocked;
    actor = camera->unk3D0;
    old100 = camera->unk5F0 & 0x100;
    old200 = camera->unk5F0 & 0x200;
    stunned = actor->stunned != 0 && camera->unk23E != 9 &&
        camera->unk23E != 0x38 && camera->unk23E != 0x39 &&
        camera->unk23E != 0x3B && camera->unk23E != 0x37 &&
        camera->unk23E != 0x15 && camera->unk23E != 0x26 && camera->unk23E != 0x3A;
    /* Reload the primary actor after the query, preserving the retail access order. */
    blocked = (camera->unk2C & 0x80) != 0 || (camera->unk84 & 0x1000000) != 0 ||
        (actor->unk28 != 0 && actor->in_water == 0 && camera->unk3D4->unk9C == 0 &&
         old100 == 0 && old200 == 0 && camera->unk23E != 3) ||
        (actor->unk65 != 0 && old100 == 0 && old200 == 0) || stunned ||
        func_15125490(camera) != 0 || (actor = camera->unk3D0)->health == 0 ||
        ((((u8 *)camera->unk3D4)[0x4E] & 0xF) == 1 && actor->xz_velocity > 15.0f) ||
        ((u8 *)camera->unk3D4)[0x1AC] != 0;
    if ((*camera->unk36C & 0x10) != 0 && !blocked) {
        if ((camera->unk36A & 0x10) != 0) {
            if (func_15123934(camera, 0x100, 4, camera->unk134, 1) != 0) {
                func_1511FC60(camera);
            }
        }
    } else {
        if (camera->unk2C == 0x100 && camera->unk73C == 0) {
            func_151239CC(camera, 1);
            camera->unk3D4->unk198 = 0;
            camera->unk3D4->unk197 = 0;
            *(CameraFlagShort14FF90 *)((u8 *)camera + 0x5F8) = 1;
            camera->unk5FC = 2;
            camera->unk36A &= ~0x10;
            *camera->unk36C &= ~0x10;
        }
        if (camera->unk2C == 0x100 || camera->unk73C != 0) {
            camera->unk36A &= ~0x10;
            *camera->unk36C &= ~0x10;
        }
        camera->unk3D4->unk198 = camera->unk73C;
        if (camera->unk73C != 0 || camera->unk73C == 3) {
            func_150495B0((f32 *)((u8 *)camera + 0x74C), 0.0f,
                (f32 *)((u8 *)camera + 0x79C), 4.0f, 9.0f, camera->unk7B4);
            func_150495B0((f32 *)((u8 *)camera + 0x754), 0.0f,
                (f32 *)((u8 *)camera + 0x7A0), 4.0f, 9.0f, camera->unk7B4);
        }
        if (camera->unk2C != 0x100 && camera->unk73C != 0) camera->unk73C = 0;
    }
}

void func_15123508(struct108 *arg0) {
    if ((arg0->unk84 & 2) != 0) {
        if (((arg0->unk36A & 2) != 0) && (arg0->unk698 == 0)) {
            arg0->unk6B0 = -1;
        }
        if (((arg0->unk36A & 1) != 0) && (arg0->unk698 == 0)) {
            arg0->unk6B0 = 1;
        }
    }
}
/* These unresolved camera words use integer cooldown and float distance storage. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ s32 cooldown; u32 reserved; f32 distance; } CameraPresetStorage14FF90;
/* Native builds explicitly reproduce MIPS variable-shift count masking. */
#ifdef __GNUC__
#define CAMERA_PRESET_SHIFT14FF90(value) ((u32)(value) & 31)
#else
#define CAMERA_PRESET_SHIFT14FF90(value) (value)
#endif
/* Cycle enabled camera presets after the retail cooldown and actor gates. */
void func_15123568(struct108 *camera) {
    s32 shouldCyclePreset;

    if (((u8 *)camera->unk3D4)[0x120] == 4 && camera->unk2C != 0x40 && ((u8 *)camera)[0x92C] == 0) {
        ((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->distance = D_800A34D8;
        camera->unk1B4 = 1;
        func_15124B18(camera);
        camera->unk198 = 0.0f;
        camera->unk190 = 0.0f;
        return;
    }
    if (((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown > 0) {
        ((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown = (s32)((u32)((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown - (u32)D_800BE9E4);
        if (((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown < 0) ((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown = 0;
        return;
    }
    if (!(camera->unk84 & 4) || !(camera->unk36A & 8) || camera->unkDC == 4) return;
    if (camera->unk6C8 && (u32)camera->unk6FC != 4U) return;
    if (((u8 *)camera->unk3D0)[0xAD] == 1 && camera->unk1B4 == 1) return;
    shouldCyclePreset = camera->unk1B4 != 1;
    if (shouldCyclePreset) {
        do {
            camera->unk1B4--;
            if (camera->unk1B4 <= 0) camera->unk1B4 = 3;
        } while (!((1U << CAMERA_PRESET_SHIFT14FF90(camera->unk1B4)) & camera->unk1E0));
        func_15124B18(camera);
        func_15125608(camera);
        ((CameraPresetStorage14FF90 *)((u8 *)camera + 0x7B8))->cooldown = 20;
    }
}

#undef CAMERA_PRESET_SHIFT14FF90
/* Update actor/height flags and dispatch the player's camera transitions. */
void func_151236D0(struct108 *camera) {
    s32 oldHeightFlag;
    oldHeightFlag = camera->unk5F0 & 1;
    if (camera->unk3D4 != 0) {
        if (camera->unk3D4->unk9C != 0 || (((u8 *)camera->unk3D4)[0x95] != 0 && camera->unk3D0->unk137 == 0)) {
            camera->unk5F0 |= 0x40;
        } else {
            camera->unk5F0 &= ~0x40;
        }
        if (camera->unk3D0->unk28 == 0.0f) camera->unk5F0 &= ~0x400;
        if (*(CameraFlagShort14FF90 *)((u8 *)camera->unk3D4 + 8) != 0 && ((u8 *)camera->unk3D4)[0x16] == 0) {
            camera->unk5F0 |= 8;
        } else {
            camera->unk5F0 &= ~8;
        }
        if (((u8 *)camera->unk3D4)[0x4E] == 2) {
            camera->unk5F0 |= 0x80;
        } else {
            camera->unk5F0 &= ~0x80;
        }
    }
    /* +0x360 is a float height limit; +0x7B0 is cleared after func_1515BA48. */
    if (camera->unk2FC <= *(CameraFlagFloat14FF90 *)((u8 *)camera + 0x360) && camera->unk2C != 0x100) {
        camera->unk5F0 |= 1;
    } else {
        camera->unk5F0 &= ~1;
    }
    if (camera->unk23C != 0) {
        if (camera->unk5F0 & 1) {
            func_1515BA80(camera->unk23D);
        } else {
            func_1515BA48(camera->unk23D);
            *(CameraFlagFloat14FF90 *)((u8 *)camera + 0x7B0) = 0.0f;
        }
    } else if (!oldHeightFlag && (camera->unk5F0 & 1)) {
        if ((camera->unk5F0 & 4) || (camera->unk2C & 0x40000)) func_1515BA80(camera->unk23D);
        else func_1515BAAC(camera->unk23D);
    } else if (oldHeightFlag && !(camera->unk5F0 & 1)) {
        if ((camera->unk5F0 & 4) || (camera->unk2C & 0x40000)) {
            func_1515BA48(camera->unk23D);
            *(CameraFlagFloat14FF90 *)((u8 *)camera + 0x7B0) = 0.0f;
        } else {
            func_1515BA54(camera->unk23D);
            func_15124B18(camera);
        }
    } else if (camera->unk5F0 & 1) {
        func_1515BA1C(camera->unk23D);
    } else {
        func_1515BA10(camera->unk23D);
    }
}

s32 func_15123934(struct108 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 *slot16;

    slot16 = (s16 *) arg0 + arg4;
    if (slot16[0x106] == 0) {
        ((u16 *) slot16)[1] = arg0->unk0;
        ((s32 *) arg0 + arg4)[0xC] = arg0->unk2C;
        ((s32 *) arg0 + arg4)[0x22] = arg0->unk84;
        ((s32 *) arg0 + arg4)[0x38] = arg0->unkDC;
        ((s32 *) arg0 + arg4)[0x4E] = arg0->unk134;
        slot16[0xDB] = arg0->unk1B4;
        slot16[0xF1] = arg0->unk1E0;
        arg0->unk2C = arg1;
        arg0->unkDC = arg2;
        arg0->unk134 = arg3;
        slot16[0x106] = 1;
        func_15125394(arg0);
        return 1;
    }
    return 0;
}
s32 func_151239CC(struct108 *state, s32 index) {
    if (state->unk20C[index] != 0) {
        state->unk0 = ((u16 *)state + index)[1];
        state->unk2C = ((s32 *) state + index)[0xC];
        state->unkDC = ((s32 *) state + index)[0x38];
        state->unk84 = ((s32 *) state + index)[0x22];
        state->unk134 = ((s32 *) state + index)[0x4E];
        state->unk1B4 = ((s16 *)state + index)[0xDB];
        state->unk1E0 = ((s16 *)state + index)[0xF1];
        /* Refresh while the selected slot is still active. */
        func_15124B18(state);
        state->unk20C[index] = 0;
        return 1;
    }
    return 0;
}
/* Resolve the horizontal camera orbit against terrain, then ease the radius. */
#define ORBIT_FIELD(type, offset) (*(type *)((u8 *)camera + (offset)))
void func_15123A54(struct108 *camera) {
    f32 angle;
    f32 savedRadius;
    struct17 ray;
    s16 triangle[10];
    f32 hitZ;
    f32 hitY;
    f32 hitX;
    f32 distance;
    s16 reverseTriangle[12];
    f32 offsetZ, dx, offsetX;
    struct17 ab;
    struct17 ac;
    struct17 normal;
    f32 reverseZ;
    f32 reverseY;
    f32 reverseX;
    f32 reverseDistance;
    f32 dz;
    struct17 a;
    struct17 b;
    struct17 c;

    savedRadius = camera->unk374;
    ORBIT_FIELD(u8, 0x600) = 0;
    ORBIT_FIELD(f32, 0x604) = camera->unk374;
    if (D_800C3671 == 0) {
        if (0.0f != (ORBIT_FIELD(f32, 0x6F8))) {
            camera->unk374 =
                (ORBIT_FIELD(f32, 0x6F8)) < camera->unk374 ? (ORBIT_FIELD(f32, 0x6F8)) : camera->unk374;
        }
        if (camera->unk23C == 0) {
            if ((camera->unk5F0 & 0x10) && (*camera->unk36C & 0x10)) {
                camera->unk374 = 130.0f;
            }
            if ((camera->unk73C == 0) && (camera->unk5F0 & 0x40)) {
                camera->unk374 = 420.0f;
            }
            if (camera->unk2C & 0x403) {
                if (camera->unk36A & 4) {
                    ORBIT_FIELD(u8, 0x8E4) = 1;
                    ORBIT_FIELD(s32, 0x8E8) = 0xB4;
                    ORBIT_FIELD(f32, 0x8E0) = 0.0f;
                } else {
                    if (((*camera->unk36C & 4) != 0) || (ORBIT_FIELD(u8, 0x8E4) != 0)) {
                        if ((ORBIT_FIELD(u8, 0x8E4) != 0) && ((*camera->unk36C & 4) != 0)) {
                            ORBIT_FIELD(u8, 0x8E4) += D_800BEA08;
                            ORBIT_FIELD(u8, 0x8E4) =
                                ORBIT_FIELD(u8, 0x8E4) > 15 ? 15 : ORBIT_FIELD(u8, 0x8E4);
                        }
                        if (ORBIT_FIELD(u8, 0x8E4) == 0xF) {
                            ORBIT_FIELD(u8, 0x8EC) = 1;
                            ORBIT_FIELD(s32, 0x7B8) = 20;
                            camera->unk374 = 300.0f;
                            camera->unk348 = 150.0f;
                            func_15049688(&camera->unk37C, camera->unk3D0->unk40 - 180.0f,
                                          &ORBIT_FIELD(f32, 0x8E0), 1.5f, 2.0f, camera->unk7B4);
                            if (!(*camera->unk36C & 4)) {
                                ORBIT_FIELD(u8, 0x8E4) = 0;
                            }
                        } else {
                            func_15049688(&camera->unk37C, camera->unk3D0->unk40 - 180.0f,
                                          &ORBIT_FIELD(f32, 0x8E0), 2.0f, 4.0f, camera->unk7B4);
                        }
                        camera->unk39C = camera->unk37C * D_800A34DC;
                        if (((s32)ORBIT_FIELD(u8, 0x8E4) < 0xF) && !(*camera->unk36C & 4)) {
                            if ((s16)ORBIT_FIELD(s16, 0x298) == 0) {
                                ORBIT_FIELD(s32, 0x8E8) -= D_800BEA08;
                                if (ORBIT_FIELD(s32, 0x8E8) <= 0) {
                                    ORBIT_FIELD(u8, 0x8E4) = 0;
                                } else if (fabsf(camera->unk37C - (camera->unk3D0->unk40 - 180.0f)) <= 2.0f) {
                                    ORBIT_FIELD(u8, 0x8E4) = 0;
                                }
                            } else {
                                ORBIT_FIELD(u8, 0x8E4) = 0;
                            }
                        }
                    } else if (ORBIT_FIELD(u8, 0x8EC) != 0) {
                        func_15124B18(camera);
                        ORBIT_FIELD(u8, 0x8EC) = 0;
                        ORBIT_FIELD(u8, 0x8E4) = 0;
                    }
                }
            }
        } else {
            camera->unk39C = camera->unk37C * D_800A34E0;
        }
        angle = camera->unk39C;
        if (D_800BEA0C != 0) {

            camera->unk37C += (f32)1 * ORBIT_FIELD(f32, 0x7E0) * (f32)D_800BEA08;
            angle = camera->unk39C = camera->unk37C * D_800A34E4;
        } else if (func_150ADA20() & 1) {
            ORBIT_FIELD(f32, 0x7E0) = -1.0f;
        } else {
            ORBIT_FIELD(f32, 0x7E0) = 1.0f;
        }
        if ((((u8 *)camera->unk3D4)[0x95] != 0) && (camera->unk5F0 & 0x40)) {
            angle = camera->unk3D0->unk40 + 180.0f;
            func_15049688(&camera->unk37C, angle, &ORBIT_FIELD(f32, 0x844), 2.0f, 4.0f, camera->unk7B4);
            angle = camera->unk39C = camera->unk37C * D_800A34E8;
            camera->unk374 = D_800A34EC;
        }
        /* Mode 0x2000 retains the adjusted radius and skips orbit placement. */
        if (camera->unk2C != 0x2000) {
            dx = camera->unk2F8 - camera->unk2BC;
            dz = camera->unk300 - camera->unk2C4;
            ORBIT_FIELD(f32, 0x370) = sqrtf((dx * dx) + (dz * dz));
            if ((camera->unk73C != 0) || (camera->unk23C != 0) || (camera->unk3D0->unk102 != 0) ||
                ((((camera->unk84 & 0x1000) == 0)) && (ORBIT_FIELD(u8, 0x92C) == 0) &&
                 !(camera->unk84 & 0x40000) && !(camera->unk5F0 & 0x80))) {
                ray.unk0 = sinf(camera->unk39C);
                ray.unk4 = 0.0f;
                ray.unk8 = cosf(camera->unk39C);
                if ((func_150AC9C0(camera->unk2A4, camera->unk2A8 + 140.0f, ORBIT_FIELD(f32, 0x2AC), ray.unk0,
                                   ray.unk4, ray.unk8, 0, triangle, &hitX, &hitY, &hitZ, &distance, 0, 0,
                                   camera->unk374 + 30.0f) != 0) &&
                    (distance < camera->unk374)) {
                    offsetX = sinf(camera->unk39C + D_800A34F0) * camera->unk374;
                    offsetZ = cosf(camera->unk39C + D_800A34F4) * camera->unk374;
                    a.unk0 = (f32)triangle[0];
                    a.unk4 = (f32)triangle[1];
                    a.unk8 = (f32)triangle[2];
                    b.unk0 = (f32)triangle[3];
                    b.unk4 = (f32)triangle[4];
                    b.unk8 = (f32)triangle[5];
                    c.unk0 = (f32)triangle[6];
                    c.unk4 = (f32)triangle[7];
                    c.unk8 = (f32)triangle[8];
                    func_15048F90(&a, &b, &ab);
                    func_15048F90(&a, &c, &ac);
                    func_150AD8B0(&ac, &ab, &normal);
                    func_1504917C(&normal, &normal);
                    /* Check the triangle facing and confirm the hit from the opposite side. */
                    if ((D_800A34F8 < func_150AD900(&ray.unk0, &normal.unk0)) &&
                        (func_150AC9C0(camera->unk2A4 - offsetX, camera->unk2A8 + 140.0f,
                                       (ORBIT_FIELD(f32, 0x2AC) - offsetZ), offsetX, 0.0f, offsetZ, 0,
                                       reverseTriangle, &reverseX, &reverseY, &reverseZ, &reverseDistance, 0,
                                       0, camera->unk374 + 30.0f) != 0)) {
                        dx = reverseX - hitX;
                        dz = reverseZ - hitZ;
                        if ((sqrtf((dx * dx) + (dz * dz)) < 1.0f) || (camera->unk5F0 & 0x10) ||
                            ((camera->unk23E == 0xC)) || (camera->unk23E == 9) || (camera->unk23E == 0x38) ||
                            (camera->unk23E == 0x39) || (camera->unk23E == 0x37) ||
                            (camera->unk23E == 0x3B) || (camera->unk23E == 0x12) ||
                            (camera->unk23E == 0x15) || (camera->unk23E == 0x26) ||
                            (camera->unk23E == 0x3A) || (camera->unk23C != 0)) {
                            f32 requestedRadius = camera->unk374;
                            if (camera->unk73C != 0) {
                                distance = distance - 16.0f;
                            } else {
                                distance = distance - 12.0f;
                            }
                            distance = distance < 50.0f ? 50.0f : distance;
                            camera->unk374 = distance < (camera->unk374) ? distance : (camera->unk374);
                            if (camera->unk23E == 3) {
                                camera->unk348 *= camera->unk374 / requestedRadius;
                                if (camera->unk5F0 & 0x10) {
                                    camera->unk348 = (camera->unk348) < (camera->unk2C0 - camera->unk354)
                                                         ? (camera->unk2C0 - camera->unk354)
                                                         : (camera->unk348);
                                }
                            }
                            ORBIT_FIELD(f32, 0x604) = distance;
                            ORBIT_FIELD(u8, 0x600) = 1;
                        }
                    }
                }
            }
            if (camera->unk7F4 != 0) {
                camera->unk374 = D_800DC000;
            }
            if (camera->unk23C != 0) {
                ORBIT_FIELD(f32, 0x370) = (f32)camera->unk374;
                ORBIT_FIELD(f32, 0x258) = 0.0f;
                if (camera->unk84 & 0x200000) {
                    if (camera->unk2C & 0x40) {
                        ORBIT_FIELD(f32, 0x974) = 1.0f;
                        ORBIT_FIELD(f32, 0x964) = 1.0f;
                        ORBIT_FIELD(f32, 0x978) = 2.0f;
                        ORBIT_FIELD(f32, 0x968) = 2.0f;
                    } else {
                        ORBIT_FIELD(f32, 0x978) = 8.0f;
                        ORBIT_FIELD(f32, 0x968) = 8.0f;
                        ORBIT_FIELD(f32, 0x974) = 6.0f;
                        ORBIT_FIELD(f32, 0x964) = 6.0f;
                    }
                    ORBIT_FIELD(f32, 0x984) = 0.0f;
                    ORBIT_FIELD(f32, 0x988) = 0.0f;
                }
            } else {
                if ((ORBIT_FIELD(s32, 0x7B8) != 0) || (((camera->unk2C & 0x100) != 0)) ||
                    ((camera->unk2C & 0x80) && (*camera->unk36C & 0x10))) {
                    ORBIT_FIELD(f32, 0x3B4) = 6.0f;
                    ORBIT_FIELD(f32, 0x3B8) = 10.0f;
                } else if ((D_800BE616 != 0) || (camera->unk84 & 0x200000)) {
                    if (camera->unk2C & 0x40) {
                        ORBIT_FIELD(f32, 0x974) = 1.0f;
                        ORBIT_FIELD(f32, 0x978) = 2.0f;
                    } else {
                        ORBIT_FIELD(f32, 0x974) = 6.0f;
                        ORBIT_FIELD(f32, 0x978) = 8.0f;
                    }
                    func_150495B0(&ORBIT_FIELD(f32, 0x964), ORBIT_FIELD(f32, 0x974), &ORBIT_FIELD(f32, 0x984),
                                  1.0f, 2.0f, camera->unk7B4);
                    func_150495B0(&ORBIT_FIELD(f32, 0x968), ORBIT_FIELD(f32, 0x978), &ORBIT_FIELD(f32, 0x988),
                                  1.0f, 2.0f, camera->unk7B4);
                    ORBIT_FIELD(f32, 0x3B4) = ORBIT_FIELD(f32, 0x964);
                    ORBIT_FIELD(f32, 0x3B8) = (f32)ORBIT_FIELD(f32, 0x968);
                } else if ((camera->unk3D0->unk102 != 0) || (ORBIT_FIELD(u8, 0x8EC) != 0) ||
                           ((ORBIT_FIELD(u8, 0x92C) != 0) && (ORBIT_FIELD(u16, 0x920) & 0x40))) {
                    ORBIT_FIELD(f32, 0x3B4) = 6.0f;
                    ORBIT_FIELD(f32, 0x3B8) = 8.0f;
                } else if ((camera->unk36A & 3) || (camera->unk2C & 0x40)) {
                    ORBIT_FIELD(f32, 0x3B4) = 1.0f;
                    ORBIT_FIELD(f32, 0x3B8) = 2.0f;
                } else {
                    ORBIT_FIELD(f32, 0x3B4) = 2.0f;
                    ORBIT_FIELD(f32, 0x3B8) = 3.0f;
                }
                if (D_800BEA0C == 0) {
                    if (ORBIT_FIELD(u8, 0x600) != 0) {
                        if ((camera->unk73C != 0) || (D_800BE616 != 0)) {
                            func_150495B0(&ORBIT_FIELD(f32, 0x370), camera->unk374, &ORBIT_FIELD(f32, 0x258),
                                          8.0f, 10.0f, camera->unk7B4);
                        } else {
                            func_150495B0(&ORBIT_FIELD(f32, 0x370), camera->unk374, &ORBIT_FIELD(f32, 0x258),
                                          6.0f, 8.0f, camera->unk7B4);
                        }
                    } else {
                        func_150495B0(&ORBIT_FIELD(f32, 0x370), camera->unk374, &ORBIT_FIELD(f32, 0x258),
                                      ORBIT_FIELD(f32, 0x3B4), ORBIT_FIELD(f32, 0x3B8), camera->unk7B4);
                    }
                } else if ((D_800895B0 == 0.0f) && ((camera->unk3E8 != 0) || (camera->unk3D0->unk102 != 0))) {
                    func_150495B0(&ORBIT_FIELD(f32, 0x370), 200.0f, &ORBIT_FIELD(f32, 0x258), 4.0f, 8.0f,
                                  camera->unk7B4);
                } else {
                    func_150495B0(&ORBIT_FIELD(f32, 0x370), 200.0f, &ORBIT_FIELD(f32, 0x258), 0.5f, 1.0f,
                                  camera->unk7B4);
                }
            }
            camera->unk2F8 = (ORBIT_FIELD(f32, 0x370) * sinf(angle)) + camera->unk2BC;
            camera->unk300 = (ORBIT_FIELD(f32, 0x370) * cosf(angle)) + camera->unk2C4;
            dx = camera->unk2F8 - camera->unk2BC;
            dz = camera->unk300 - camera->unk2C4;
            ORBIT_FIELD(f32, 0x370) = sqrtf((dx * dx) + (dz * dz));
            if ((2.0f * camera->unk374) < ORBIT_FIELD(f32, 0x370)) {
                if (((*(camera->unk36C)) & 3) && (D_800BE616 == 0)) {
                    *camera->unk36C &= 0xFFFC;
                    camera->unk36A &= 0xFFFC;
                }
            }
            camera->unk374 = savedRadius;
        }
    }
}
#undef ORBIT_FIELD



void func_15124770(struct108 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk244 = arg1;
        arg0->unk248 = &D_800CC2D0[arg1];
    } else {
        arg0->unk244 = 0;
        arg0->unk248 = NULL;
    }
}
/* Smooth the selected actor target and apply the camera heading offset. */
void func_151247C0(CameraPosition14FF90 *camera) {
    u8 active;
    struct127 *primary;
    struct127 *partner;
    f32 x;
    f32 z;
    if (camera->disabled != 0) return;
    active = camera->secondary != 0 ? (camera->secondary->flags | camera->secondary->state) : 0;
    camera->targetFactor = active ? 0.25f : 1.0f;
    if (camera->counter != 0) {
        camera->factor = camera->targetFactor;
        camera->factorVelocity = 0.0f;
    } else {
        func_150495B0(&camera->factor, camera->targetFactor,
            &camera->factorVelocity,
            camera->strength * 0.25f,
            camera->damping * 0.25f,
            camera->deltaTime);
    }
    if (camera->paired != 0) {
        if (camera->counter != 0) {
            primary = camera->primary;
            partner = camera->partner;
            camera->x = (primary->x_position + partner->x_position) * 0.5f;
            camera->y = (primary->y_position + partner->y_position) * 0.5f;
            camera->z = (primary->z_position + partner->z_position) * 0.5f;
        } else {
            primary = camera->primary;
            partner = camera->partner;
            camera->x = camera->x + (((primary->x_position + partner->x_position) * 0.5f) - camera->x) * camera->factor;
            camera->y = (primary->y_position + partner->y_position) * 0.5f;
            camera->z = camera->z + (((primary->z_position + partner->z_position) * 0.5f) - camera->z) * camera->factor;
        }
    } else {
        if (camera->counter != 0) {
            primary = camera->primary;
            camera->x = primary->x_position;
            camera->z = primary->z_position;
        } else {
            primary = camera->primary;
            camera->x = camera->x + (primary->x_position - camera->x) * camera->factor;
            camera->z = camera->z + (primary->z_position - camera->z) * camera->factor;
        }
        camera->y = primary->y_position;
    }
    if (camera->offset != 0 || camera->targetOffset != 0) {
        if (camera->counter != 0) {
            camera->offset = camera->targetOffset;
            camera->offsetVelocity = 0.0f;
        } else {
            func_150495B0(&camera->offset,
                camera->targetOffset,
                &camera->offsetVelocity, 4.0f, 6.0f, camera->deltaTime);
        }
        x = sinf(camera->heading - D_800A34FC) * camera->offset;
        z = cosf(camera->heading - D_800A3500) * camera->offset;
        camera->x += x;
        camera->z += z;
    }
    camera->outputX = camera->x;
    camera->outputZ = camera->z;
    func_15125594((struct108 *)camera);
}
void func_15124AB4(struct108 *arg0) {
    arg0->unk668 = -sinf(arg0->unk398);
    arg0->unk66C = cosf(arg0->unk398);
    arg0->unk664 = sinf(arg0->unk39C) * arg0->unk66C;
    arg0->unk66C = cosf(arg0->unk39C) * arg0->unk66C;
}

void func_15124B18(struct108 *arg0) {
    s32 temp_t8;
    f32 *temp_v0;

    if (arg0->unk1B4 == 0) {
        arg0->unk1B4 = 4;
    }
    temp_t8 = arg0->unk2C & 0x80;
    if ((temp_t8 != 0) && ((*arg0->unk36C & 0x10) != 0)) {
        arg0->unk348 = 40.0f;
        arg0->unk34C = 40.0f;
        arg0->unk374 = 150.0f;
    } else if (temp_t8 != 0) {
        arg0->unk348 = (f32) (arg0->unk2FC - arg0->unk354);
    } else if ((temp_t8 != 0) && (arg0->unk3D0->unk102 == 0) && (D_800BE9F0 != 0x17)) {
        arg0->unk348 = 40.0f;
        arg0->unk34C = 40.0f;
        arg0->unk374 = 150.0f;
    } else if (arg0->unk3D0->unk102 != 0) {
        arg0->unk348 = 40.0f;
        arg0->unk34C = 40.0f;
        arg0->unk374 = 194.0f;
    } else {
        temp_v0 = D_800A34B0[arg0->unk1B4];
        arg0->unk374 = temp_v0[0]; //->unk0;
        arg0->unk348 = temp_v0[1]; //->unk4;
        arg0->unk34C = arg0->unk348;
    }
}
extern f32 D_800A3504, D_800A3508, D_800A350C, D_800A3510, D_800A3514, D_800A3518;
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
void func_1507E1D0(struct127 *, f32 *, f32 *, f32 *);
#define HEIGHT_FIELD(o) (*(f32 *)((u8 *)c + (o)))
#define ACTOR_HEIGHT ((s16)*(u16 *)(state + 0x114))
/* Return a sampled height through out, or update the live camera when out is null.
 * The special position mode always smooths the live camera. */
void func_15124C38(struct108 *c, f32 *out) {
    f32 target, speed, offset;
    u16 height, baseRadius, radius;
    f32 position[3];
    f32 limit;
    u8 *state;
    if (c->unk7F4 && !out) return;
    state = (u8 *)c->unk3D4;
    if (state) {
        if ((state[0x4E] & 15) == 1) {
            if (c->unk2C & 0x100) offset = ACTOR_HEIGHT * D_800A3504;
            else offset = ACTOR_HEIGHT * D_800A3508;
        } else if (c->unk2C & 0x100) {
            if (!c->unk23E) {
                if (HEIGHT_FIELD(0x77C) < -15.0f) offset = c->unk3D0->unkCC + ACTOR_HEIGHT * D_800A350C;
                else offset = c->unk3D0->unkCC + ACTOR_HEIGHT * 0.75f;
            } else offset = c->unk3D0->unkCC + ACTOR_HEIGHT * D_800A3510;
        } else if (!c->unk23C && c->pad600[0]) {
            offset = (f32)c->unk3D0->unkCC + (f32)ACTOR_HEIGHT;
        } else offset = c->unk3D0->unkCC + ACTOR_HEIGHT * 0.75f;
        if (c->unk5F0 & 0x100) offset += 50.0f;
        else if (c->unk5F0 & 0x200) offset += 150.0f;
        else if (c->unk5F0 & 0x800) offset = 135.0f;
    } else {
        func_1507C3E0(c->unk3D0, &height, &baseRadius, &radius);
        offset = (s16)height;
        state = (u8 *)c->unk3D4;
    }
    /* Retail reloads the state after the dimension query. A native caller
     * without a state can still use the fallback height. */
#ifdef __GNUC__
    if (state && state[0x120]) {
#else
    if (state[0x120]) {
#endif
        func_1507E1D0(c->unk3D0, &position[0], &position[1], &position[2]);
        func_150495B0(&c->unk2C0, position[1], &HEIGHT_FIELD(0x2A0), 4.0f, 8.0f, c->unk7B4);
        return;
    }
    if ((c->unk23E == 12 || c->unk23E == 9 || c->unk23E == 56 || c->unk23E == 57 ||
         c->unk23E == 55 || c->unk23E == 59 || c->unk23E == 18 || c->unk23E == 21 ||
         c->unk23E == 38 || c->unk23E == 58) && (c->unk2C & 0x100)) offset += 30.0f;
    if ((c->unk2C & 0x80) || func_15125490(c)) {
        target = c->unk3D0->y_position + offset * 0.25f;
    } else if (c->unk84 & 0x20000000) {
        target = c->unk3D0->unk180 + offset;
    } else if (D_800C3671 || c->unk3D0->unk137 || c->unk3D0->unk84.uh == 0x194 || c->unk3D0->in_water == 1) {
        target = c->unk3D0->y_position + offset;
    } else if (D_800A3514 == HEIGHT_FIELD(0x360) && !(c->unk84 & 0x20000000) &&
               !(c->unk84 & 0x200000) && c->unk3D0->unk28 < 170.0f && HEIGHT_FIELD(0x370) > 300.0f) {
        target = c->unk3D0->unk180 + offset;
    } else {
        /* Blend from ground height as the actor rises. */
        speed = c->unk3D0->unk28 * D_800A3518;
        speed = speed < 0.0f ? 0.0f : (speed > 1.0f ? 1.0f : speed);
        target = c->unk3D0->unk180 + c->unk3D0->unk28 * speed + offset;
    }
    if (c->unk3D0->unk102) {
        if (HEIGHT_FIELD(0x370) < 100.0f) {
            if (c->unk2FC < c->unk3D0->y_position) target = c->unk3D0->y_position - 10.0f;
            else target = c->unk3D0->y_position + 10.0f;
        } else target = c->unk3D0->y_position;
    }
    if (out) *out = target;
    else if (c->unk23C) {
        c->unk2C0 = target;
        HEIGHT_FIELD(0x2A0) = 0.0f;
    } else {
        if (c->unk5F0 & 0x80) { speed = 5.0f; limit = 8.0f; }
        else if (c->unk2C & 0x100) { speed = 5.0f; limit = 9.0f; }
        else if (c->unk3D0->unk102) { speed = 7.0f; limit = 9.0f; }
        else { speed = 4.0f; limit = 8.0f; }
        if ((c->unk84 & 0x200000) && target < HEIGHT_FIELD(0x2CC)) {
            speed += speed;
            limit += limit;
        }
        func_150495B0(&c->unk2C0, target, &HEIGHT_FIELD(0x2A0), speed, limit, c->unk7B4);
    }
}
#undef ACTOR_HEIGHT
#undef HEIGHT_FIELD
void func_1512523C(struct108 *arg0) {
    f32 temp_f12;
    f32 temp_f2;
    f32 phi_f14;

    temp_f2 = arg0->unk2BC - arg0->unk2F8;
    temp_f12 = arg0->unk2C4 - arg0->unk300;
    temp_f12 = sqrtf((temp_f2 * temp_f2) + (temp_f12 * temp_f12));
    if (temp_f12 < 0.0f) {
        phi_f14 = -temp_f12;
    } else {
        phi_f14 = temp_f12;
    }
    temp_f2 = func_150484A0(arg0->unk2FC - arg0->unk2C0, phi_f14) * D_800A351C;
    arg0->unk388 = temp_f2;
    if (temp_f2 > 180.0f) {
        arg0->unk388 -= 360.0f;
    }
    arg0->unk388 = -arg0->unk388;
    arg0->unk388 -= arg0->unk3A8;
    arg0->unk388 += arg0->unk38C;
    arg0->unk398 = arg0->unk388 * D_800A3520;
}

void func_15125330(struct108 *arg0) {
    struct17 tmp;

    tmp.unk0 = arg0->unk2BC - arg0->unk2F8;
    tmp.unk4 = 0.0f;
    tmp.unk8 = arg0->unk2C4 - arg0->unk300;

    arg0->unk37C = func_15048FC8(&tmp);
    arg0->unk39C = arg0->unk37C * D_800A3524;
}

void func_15125394(struct108 *arg0) {
    s32 i = 0;

    while ((arg0->unk2C & (1 << i)) == 0) {
        i += 1;
    }
    arg0->unk0 = i;
}

s32 func_151253CC(struct108 *arg0) {
    f32 temp_f0;
    f32 temp_f2;

    if (arg0->unk2C & 0x40000) {
        arg0->unk84 &= ~0x4F;
        arg0->unk84 |= 0x2680;
        arg0->unk3A8 = 0.0f;
        arg0->unk5E8 = 0.0f;
        arg0->unk38C = 0.0f;
        func_15125330(arg0);
        func_1512523C(arg0);
        temp_f0 = arg0->unk37C;
        temp_f2 = D_800A3528;
        arg0->unk380 = arg0->unk37C;
        arg0->unk3A0 = (f32) (temp_f0 * temp_f2);
        arg0->unk398 = (f32) (arg0->unk388 * temp_f2);
        func_15124AB4(arg0);
        if (arg0->unk3D4->unk197 != 0) {
            func_15127EB8(arg0);
        }
        func_1512C490(arg0);
        return 1;
    }
    return 0;
}

/* Return the actor at distances 100 through 300 and the sentinel 1
 * above that band. Only an in_water value of exactly one qualifies. */
struct127 *func_15125490(struct108 *camera) {
    struct127 *result = camera->unk3D0;

    if (result->in_water == 1) {
        s32 distance = (s32) fabsf(result->y_position - result->unk118);

        if (distance < 100) {
            return NULL;
        }
        if (distance >= 301) {
            return (struct127 *) 1;
        }
    } else {
        result = NULL;
    }
    return result;
}

// Matched with guarded relocation-preserving opening-load scheduling.
void func_151254F4(struct108 *arg0, s32 arg1) {
    f32 tmp = D_800A352C;

    arg0->unk3A0 = tmp * arg0->unk380;
    arg0->unk398 = tmp * arg0->unk388;
    func_15124AB4(arg0);
    func_151239CC(arg0, 1);
    arg0->unk3D4->unk198 = 0;
    arg0->unk73C = 0;
    arg0->unk3D0 = &D_800CC2D0[arg1];
    arg0->unk670 = 0.0f;
}

void func_15125594(struct108 *arg0) {
    f32 temp_f0;
    f32 temp_f2;

    func_1512523C(arg0);
    func_15125330(arg0);

    temp_f0 = arg0->unk37C;
    temp_f2 = arg0->unk5E8;
    arg0->unk380 = temp_f0 - temp_f2;
    if (temp_f0 < temp_f2) {
        arg0->unk380 += 360.0f;
    }
    arg0->unk3A0 = arg0->unk380 * D_800A3530;
    func_15124AB4(arg0);
}


void func_15125608(struct108 *arg0) {
    arg0->unk24C = 3.0f;
    arg0->unk250 = 2.5f;
}

/* Tick the four nonzero timer bytes without wrapping zero to 255. */
void func_15125628(void) {
    s32 slot;
    for (slot = 0; slot < 4; slot++) {
        if (D_800DBFF4.bytes[slot] != 0) {
            D_800DBFF4.bytes[slot]--;
        }
    }
}

void func_15125690(struct108 *arg0, s32 arg1) {
    u8 *temp_v0 = &D_800DBFF4.bytes[arg0->unk23D];

    if (*temp_v0 < arg1) {
        *temp_v0 = arg1;
    }
}
/* Advance or decay camera wobble, then rotate both X/Z position vectors. */
void func_151256BC(CameraWobble14FF90 *camera) {
    u32 randomWord;
    f32 amount;
    f32 firstScale;
    f32 secondScale;
    if ((camera->flags & 0x80000) || ((camera->secondaryFlags & 8) && !(camera->flags & 0x40000))) {
        randomWord = (u32)func_150ADA20() % 3;
        /* The phase-limit local becomes the first rotation scale below. */
        firstScale = D_800A3534;
        camera->phase += (((f32)randomWord + (f32)randomWord) * D_800A3538) * D_800BE9A4;
        while (camera->phase > firstScale) {
            camera->phase -= firstScale;
        }
        camera->amplitude += ((sinf(camera->phase) * 4.0f) - camera->amplitude) * D_800A353C;
        amount = camera->amplitude * D_800A3540;
        if (camera->flags & 0x80000) {
            firstScale = 4.0f;
            secondScale = 4.0f;
        } else {
            firstScale = 1.0f;
            secondScale = 20.0f;
        }
        func_1508EF80(camera->position, camera->pivot, amount * firstScale, camera->position);
        func_1508EF80(camera->pivot, camera->position, amount * secondScale, camera->pivot);
    } else if (camera->phase != 0.0f) {
        camera->phase -= camera->phase * D_800A3544;
        camera->amplitude += ((sinf(camera->phase) * 4.0f) - camera->amplitude) * D_800A3548;
        amount = camera->amplitude * D_800A354C;
        func_1508EF80(camera->position, camera->pivot, amount, camera->position);
        func_1508EF80(camera->pivot, camera->position, amount * 20.0f, camera->pivot);
    }
}

/* Update camera state from the selected actor and camera flags. */
void func_15125924(struct108 *camera) {
    struct { s32 coordinate; s32 status; } work;
    if (camera->unk3D4 != 0) {
        work.status = ((u8 *)camera->unk3D4)[0x4E];
        work.coordinate = (s32)*(f32 *)((u8 *)camera->unk3D4 + 0x1C);
    } else {
        work.coordinate = 0;
        work.status = 0;
    }
    if (*(u32 *)((u8 *)camera + 0x2C) & 0x40) return;
    if (!(*(u32 *)((u8 *)camera + 0x84) & 0x4000) && !(*(u8 **)((u8 *)camera + 0x3D0))[0x102]) return;
    if (func_15125490(camera) != 0 && work.status == 0 && work.coordinate == 0) {
        if (func_15123934(camera, 0x80, 1, 1, 13) && !*(u32 *)((u8 *)camera + 0x6C8)) {
            func_15124B18(camera);
            *(u32 *)((u8 *)camera + 0x5F0) |= 0x1000;
        }
        return;
    }
    if (*(u32 *)((u8 *)camera + 0x2C) & 0x80) {
        func_151239CC(camera, 13);
        *(f32 *)((u8 *)camera + 0x190) = 0.0f;
    }
    if (*(u32 *)((u8 *)camera + 0x5F0) & 0x1000) {
        f32 offset = *(f32 *)((u8 *)camera + 0x2FC) - *(f32 *)((u8 *)camera + 0x354);
        *(u32 *)((u8 *)camera + 0x5F0) &= ~0x1000;
        *(f32 *)((u8 *)camera + 0x344) = offset;
        *(f32 *)((u8 *)camera + 0x348) = offset;
    }
}
/* Retail stores an inline camera setup here, including a byte at +0x5C. */
typedef struct {
    s32 active;
    s32 word04;
    f32 zero08;
    u8 pad0C[8];
    f32 x, y, z;
    f32 zero20;
    f32 angle24;
    f32 heading28;
    u8 pad2C[0x30];
    u8 byte5C;
    u8 pad5D[3];
} CameraOrbitSetup14FF90;
extern CameraOrbitSetup14FF90 D_800C3600;
extern f32 D_800C3614, D_800C3618, D_800C361C, D_800C3624;
extern u8 D_800C365C;
void func_1512D560(u8 *, s32, void *);

/* Build the state-0x2A orbit setup and release it when that state ends. */
void func_15125A6C(struct108 *camera) {
    s32 state;
    /* These unused locals preserve retail's frame and float homes under IDO. */
    f32 padding0;
    f32 padding1;
    f32 heading;
    f32 padding2;
    f32 padding3;
    f32 trig;
    f32 angle;
    f32 phase;
    state = camera->unk23E;
    if (state == 0x2A) {
        heading = camera->unk3D0->unk40;
        if (camera->unk2C != 0x40000) {
            func_1512D560((u8 *)camera, 5, 0);
            camera->unk7E4 = 1;
        }
        D_800DBFF4.bytes[0] = 3;
        D_800C3600.active = 1;
        D_800C3600.word04 = 0;
        angle = heading * D_800A3550;
        trig = sinf(angle);
        phase = (heading - 90.0f) * D_800A3554;
        D_800C3614 = (sinf(phase) * 46.0f) + (camera->unk3D0->x_position + (138.0f * trig));
        D_800C3618 = camera->unk3D0->y_position + 96.0f;
        trig = cosf(angle);
        D_800C361C = (cosf(phase) * 46.0f) + (camera->unk3D0->z_position + (138.0f * trig));
        D_800C3600.zero20 = 0.0f;
        D_800C3624 = -180.0f;
        D_800C3600.zero08 = 0.0f;
        D_800C3600.heading28 = heading - 180.0f;
        D_800C365C = 0;
        func_1512D560((u8 *)camera, 7, &D_800C3600);
        return;
    }
    if (camera->unk7E4 != 0) {
        func_1512D560((u8 *)camera, 6, 0);
        camera->unk7E4 = 0;
    }
}
/* Maintain the camera-state countdown and its associated script events. */
void func_15125C40(struct108 *camera) {
    s32 state;
    s32 special;
    s32 active;
    state = camera->unk23E;
    special = D_800D1940 == 0x42 && state == 0x1A;
    active = state == 3 || state == 0x1A || special;
    camera->unk7CC--;
    if (active) {
        if (camera->unk7CC == 0) {
            if (special) {
                func_1509BFB0(3, 0x9000, 0x18, (s32)camera->unk3D0->unk40, 0, 250);
            } else if (state == 0x1A) {
                func_1509BFB0(3, 0x9000, 0x18, 0, 0, 250);
            }
            camera->unk5F0 |= 2;
            *camera->unk36C |= 0x10;
            camera->unk36A |= 0x10;
            camera->unk7CC = 1;
        }
    } else {
        if ((camera->unk5F0 & 2) && !active) {
            func_1509BFB0(1, 0x9000, 0x10, 0);
            func_1509BFB0(1, 0x9000, 0x0F, 0);
            camera->unk5F0 &= ~2;
        }
        camera->unk7CC = 2;
    }
}
/* View of the signed suppression timer in the camera's unresolved padding. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ u8 prefix[0x84A]; s16 timer; } CameraControlTimer14FF90;

/* Filter camera control bits against its state, actor flags and suppression timer. */
void func_15125DB4(struct108 *camera) {
    s32 state;
    state = camera->unk23E;
    if (((u8 *)camera->unk3D4)[0x120] != 0 || D_80084480 != 0) {
        camera->unk36A = 0;
        *camera->unk36C &= ~0x1F;
        return;
    }
    if (state != 0) {
        if (state == 2 || state == 0x12 || state == 0x13 || state == 0x0A ||
            state == 0x34 || state == 0x10 || state == 0x0F) {
            if (state == 0x0F) func_1509BFB0(3, 0x9000, 0x18, 0x25, 0x13, 480);
            *camera->unk36C |= 0x10;
            camera->unk36A |= 0x10;
            *camera->unk36C &= ~0x0F;
        } else {
            camera->unk36A = D_800BE710[camera->unk368];
        }
        if (state == 3 || state == 0x0D || state == 0x1A || state == 0x2A) {
            camera->unk36A &= ~0x0F;
            *camera->unk36C &= ~0x0F;
        }
        if (state == 0x29) {
            *camera->unk36C |= 0x10;
            camera->unk36A |= 0x10;
        }
    } else if (camera->unk2C & 0x100) {
        camera->unk36A &= ~0x0F;
        *camera->unk36C &= ~0x0F;
    }
    if (((u8 *)camera->unk3D0)[0xAD] == 1 && (camera->unk2C & 0x80)) {
        camera->unk36A &= ~0x1C;
        *camera->unk36C &= ~0x0C;
    }
    if (camera->unk84 & 0x200000) camera->unk36A &= ~0x0F;
    if (D_800C3671 != 0 || (camera->unk5F0 & 0x80)) {
        camera->unk36A &= ~0x1F;
        *camera->unk36C &= ~0x1F;
    }
    if (((u8 *)camera->unk3D4)[0x7D] != 0 || ((u8 *)camera->unk3D4)[0x1AC] != 0 ||
        ((u8 *)camera->unk3D4)[0x27] != 0) {
        camera->unk36A &= ~0x10;
        *camera->unk36C &= ~0x10;
    }
    if (((u8 *)camera->unk3D4)[0x95] != 0 || ((s16)camera->unk5FC != 0 &&
        ((u8 *)camera->unk3D4)[0x1B3] != 0)) {
        camera->unk36A &= ~0x1F;
        *camera->unk36C &= ~0x1F;
    }
    if (((camera->unk2C & 0x100) && camera->unk73C == 0) || camera->unk73C == 3) {
        camera->unk36A &= ~0x10;
        *camera->unk36C &= ~0x10;
    }
    if ((camera->unk2C & 0x40) && ((CameraControlTimer14FF90 *)camera)->timer != 0) {
        ((CameraControlTimer14FF90 *)camera)->timer -= D_800BE9E4;
        camera->unk36A &= ~0x10;
        *camera->unk36C &= ~0x10;
        if (((CameraControlTimer14FF90 *)camera)->timer <= 0) ((CameraControlTimer14FF90 *)camera)->timer = 0;
    }
}
void func_15126138(struct108 *arg0) {
    struct127 *temp_v0_2;
    struct108 *phi_a0;

    func_151247C0((CameraPosition14FF90 *)arg0);

    temp_v0_2 = arg0->unk3D0;

    if (((temp_v0_2->x_position != arg0->unk2B0) ||
         (temp_v0_2->y_position != arg0->unk2B4) ||
         (temp_v0_2->z_position != arg0->unk2B8)) && ((arg0->unk2C & ~0x100) != 0)) {
        arg0->unk298 = 1;
        arg0->unk7E6 = 60;
        arg0->unk8ED = 0;
    } else {
        arg0->unk298 = 0;
    }

    if (arg0->unk84 & 0x200000) {
        temp_v0_2 = arg0->unk3D0; // again?!
        if (temp_v0_2->interaction_state != 0x1E) {
            if (temp_v0_2->unk102 == 0) {
                if ((*(arg0->unk36C) & 0xF) != 0) {
                    if ((arg0->unk2C & 0x40) == 0) {
                        func_151220D0(arg0);
                    }
                }
            }
        }
    }
    func_15124C38(arg0, 0);
}
/* Query a selected matrix point, falling back to the actor's raised position. */
void func_1512623C(struct127 *actor, ActorPositionMetadata14FF90 *metadata, s32 category,
                  f32 *x, f32 *y, f32 *z, s32 alternate) {
    s32 fallback = 1;
    f32 input[3];
    f32 output[3];
    s32 matrixIndex;

    if (actor->unk1D4 != NULL) {
        fallback = 0;
        if (alternate != 0) {
            matrixIndex = 3;
            input[0] = 0.0f;
            input[2] = 0.0f;
            input[1] = 20.0f;
        } else if (category == 0x1B) {
            matrixIndex = 4;
            input[1] = 116.0f;
            input[0] = 0.0f;
            input[2] = 130.0f;
        } else {
            fallback = 1;
        }
        if (!fallback) {
            s32 offset = matrixIndex * 0x40;
            u8 *matrix = (u8 *)actor->unk1D4;
            matrix += offset;
            func_15143134(input, output, matrix);
            *x = output[0];
            *y = output[1];
            *z = output[2];
        }
    }
    if (fallback) {
        *x = actor->x_position;
        *y = actor->y_position + (f32)metadata->height * 0.75f;
        *z = actor->z_position;
    }
}
// ooh mama
void func_151C9BA0(struct108 *, s32);
typedef struct
#ifdef __GNUC__
    __attribute__((__may_alias__))
#endif
{
    f32 x, y, z;
} AimVector14FF90;
typedef struct
#ifdef __GNUC__
    __attribute__((__may_alias__))
#endif
{
    u8 pad00[0x78], mode, pad79[0x9B];
    s16 height;
    u8 pad116[4];
    u8 enabled, pad11B[0x15];
    AimVector14FF90 direction, origin, point;
    u8 pad154[12];
    AimVector14FF90 initial;
    f32 yaw, pitch, desiredYaw, desiredPitch, yawRate, pitchRate, zoomX, zoomY, oldHeading;
    s32 lastMode;
    u8 reset, pad195[2], status, other, pad199[0x13], cancel;
} AimState14FF90;
typedef struct
#ifdef __GNUC__
    __attribute__((__may_alias__))
#endif
{
    u8 pad00[0x6C];
    f32 width, height;
    u8 pad74[16];
    f32 factor;
    u8 pad88[0xF8];
} AimView14FF90;

#define AIM_VIEW (((AimView14FF90 *)D_800BE628)[camera->unk23D])
#define AIM_LIMIT(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
/* Enter or update the player aiming camera. The actor slot is one-based.
 * The state byte also carries non-aim modes which pass back to the caller. */
s32 func_15126378(struct108 *camera) {
    AimState14FF90 *state;
    struct127 *target;
    f32 zoom;
    f32 ratio, offset, scale;
    s32 mode;
    AimView14FF90 *view;
    f32 heading, weight, angle;
    s32 allow;
    f32 sound;
    s32 buttons;
    AimVector14FF90 direction;
    f32 temp;
    f32 minStick, maxStick, inv, dx, dy;
    s32 slow;
    s32 special;
    AimVector14FF90 *pos;
    AimVector14FF90 *origin;

    state = (AimState14FF90 *)camera->unk3D4;
    view = &AIM_VIEW;
    ratio = view->height / view->width;
    offset = -(view->width - 5.0f);
    scale = view->width * 0.02f;
    mode = camera->unk23E;
    if ((mode == 0xC && camera->unk3D0->unk84.uh != 0x76) || mode == 0x1B) {
        camera->unk36A |= 0x10;
        *camera->unk36C |= 0x10;
    }

    if (!state->status && (((s8 *)camera->unk36C)[2] || ((s8 *)camera->unk36C)[3])) {
        state->reset = 1;
    }
    target = camera->unk3D0->unk65 ? &D_800CC2D0[camera->unk3D0->unk65 - 1] : camera->unk3D0;
    allow = state->enabled == 2 || mode == 0x1B || mode == 0x1F || mode == 0x29;
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x18 || mode == 0x41 || mode == 0xC ||
         mode == 0x14 || mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (*camera->unk36C & 0x10) && allow && ((s32)camera->unk3D0->unk28 == 0 || (s32)target->unk28 == 0) &&
        !camera->unk3D0->stunned && !state->status) {
        camera->unk3D4->unk198 = 0;
        camera->unk73C = 0;
        special = mode == 0x1F;
        if ((special || mode == 0x29) && !(camera->unk5F0 & 4)) {
            angle = *(CameraFlagShort14FF90 *)&target->unk2E4 * 0.02f;
            heading = target->unk40 - 90.0f - angle;
            state->reset = 1;
        } else {
            heading = camera->unk3D0->unk40 - 90.0f;
        }
        func_15048758(&heading);
        angle = heading * 0.017453292f;
        func_151239CC(camera, 1);
        state->status = 2;
        func_151C9BA0(camera, mode);
        pos = (AimVector14FF90 *)&camera->unk2F8;
        func_1512623C(target, (ActorPositionMetadata14FF90 *)camera->unk3D4, mode, &pos->x, &pos->y,
                      &pos->z, camera->unk5F0 & 0x10);
        camera->unk2BC = sinf(angle) * 100.0f + camera->unk2F8;
        camera->unk2C0 =
            camera->unk3D0->y_position + ((ActorPositionMetadata14FF90 *)camera->unk3D4)->height * 0.75f;
        camera->unk2C4 = cosf(angle) * 100.0f + camera->unk300;
        state->origin = *pos;
        state->oldHeading = camera->unk37C;
        state->initial = *pos;
        if (mode != state->lastMode) {
            if (mode == 0x1B)
                weight = 1.0f;
            else if (mode == 0x16)
                weight = 0.75f;
            else
                weight = 0.5f;
            if (mode == 0x18 || mode == 0x41 || mode == 0x3F || mode == 0x14 || mode == 0x12) {
                weight = AIM_LIMIT(weight, 0.0f, 0.6f);
            }
            state->zoomX = (0.0f - offset) * weight + offset;
            state->reset = 1;
            state->lastMode = mode;
        }
        if (state->reset) {
            state->desiredYaw = heading;
            state->desiredPitch = 0.0f;
            state->pitch = 0.0f;
            state->yawRate = 0.0f;
            state->pitchRate = 0.0f;
            state->reset = 0;
            state->yaw = state->desiredYaw;
        }
        state->zoomY = state->zoomX * ratio;
        camera->unk19C = state->zoomX;
        camera->unk1A0 = state->zoomY;
        camera->unk1A4 = state->zoomX;
        camera->unk1A8 = state->zoomY;
        func_1510B32C(camera->unk23D, camera->unk19C, camera->unk1A0, 1.0f);
        AIM_VIEW.factor = 1.0f;
        func_150627D4(camera->unk3D0);
        D_800DBFF4.bytes[camera->unk23D] = 2;
        if (mode == 0x24 || mode == 0x23) {
            func_1000FA64(0x605, 0, 0, 0, 0x6590, 300, 299, (s32)func_15127520, camera,
                          (u32)(-camera->unk1A4 * 10000.0f), 0, 0);
        } else if (mode == 0x1B || special || mode == 0x29) {
            sound = state->desiredYaw * state->desiredPitch;
            func_1000FA64(0x622, 0, 0, 0, 0x6590, 300, 299, (s32)func_15127520, camera,
                          (u32)(-camera->unk1A4 * 10000.0f) | 0x80000000, 0x100, 0);
            func_1000FA64(0x622, 0, 0, 0, 0x3E80, 300, 299, (s32)func_151277B0, camera, *(s32 *)&sound,
                          0x100, 0);
        }
        ((u8 *)target)[0x2FC] |= 1 << camera->unk23D;
        ((u8 *)target)[0x74] |= 1 << camera->unk23D;
    }
    if (!state->status)
        return 0;
    if (state->status != 2)
        return state->status;
    buttons = *camera->unk36C;
    pos = (AimVector14FF90 *)&camera->unk2F8;
    func_1512623C(target, (ActorPositionMetadata14FF90 *)camera->unk3D4, mode, &pos->x, &pos->y, &pos->z,
                  camera->unk5F0 & 0x10);
    zoom = camera->unk19C / offset;
    zoom = AIM_LIMIT(zoom, 0.0f, 1.0f);
    if (!(buttons & 0x10) || !mode || state->cancel || (!((u8 *)camera->unk3D0)[0x1CA] && mode != 0x29) ||
        (camera->unk3D0->stunned && !camera->unk3D0->unk65 && (s32)camera->unk3D0->unk28 && mode != 0x1F &&
         mode != 0x29)) {
        func_15127EB8(camera);
        return 0;
    }
    origin = &state->origin;
    slow = mode == 0x1B;
    special = mode == 0x1F;
    if (slow) {
        minStick = 19.0f;
        maxStick = 31.0f;
    } else {
        minStick = 25.0f;
        maxStick = 90.0f;
    }
    /* Preserve the stick sign after squaring its scaled magnitude. */
    inv = 1.0f / ((maxStick - minStick) * zoom + minStick);
    inv *= inv;
    dx = ((s8 *)camera->unk36C)[2];
    dy = ((s8 *)camera->unk36C)[3];
    dx = (((s8 *)camera->unk36C)[2] < 0 ? -1 : 1) * (dx * dx * inv);
    dy = (((s8 *)camera->unk36C)[3] < 0 ? -1 : 1) * (dy * dy * inv);
    if (slow) {
        dx *= 0.25f;
        dy *= 0.5f;
        dx = AIM_LIMIT(dx, -3.0f, 3.0f);
        dy = AIM_LIMIT(dy, -3.0f, 3.0f);
    } else if (mode == 12) {
        dx *= 1.5f;
        dy *= 1.5f;
    }
    state->desiredYaw -= dx;
    state->desiredPitch += dy;
    func_15048758(&state->desiredYaw);
    if (special || mode == 0x29) {
        state->desiredPitch = AIM_LIMIT(state->desiredPitch, -80.0f, 30.0f);
    } else if (slow) {
        state->desiredPitch = AIM_LIMIT(state->desiredPitch, -60.0f, 50.0f);
    } else {
        state->desiredPitch = AIM_LIMIT(state->desiredPitch, -80.0f, 80.0f);
    }
    func_15049688(&state->yaw, state->desiredYaw, &state->yawRate, 6.0f, 8.0f, camera->unk7B4);
    func_15049688(&state->pitch, state->desiredPitch, &state->pitchRate, 6.0f, 8.0f, camera->unk7B4);
    /* Retail checks for 0x29 and 0x1F together before consulting the override.
     * Keep both comparisons even though no single mode can satisfy both. */
    if (mode != 0x16 && mode != 12 && (mode != 0x29 || mode != 0x1F || D_800BE616) &&
        (buttons & 12) != 12) {
        if ((buttons & 8) && camera->unk1A4 > offset && mode != 12) {
            camera->unk1A4 -= scale;
            camera->unk1A8 -= scale * ratio;
        } else if ((buttons & 4) && camera->unk1A4 < 0.0f) {
            camera->unk1A4 += scale;
            camera->unk1A8 += scale * ratio;
        }
    }
    if (mode == 0x24) {
        camera->unk1A4 = AIM_LIMIT(camera->unk1A4, offset, 0.0f);
        camera->unk1A8 = AIM_LIMIT(camera->unk1A8, offset * ratio, 0.0f);
    } else if (slow) {
        camera->unk1A4 = AIM_LIMIT(camera->unk1A4, offset * 0.5f, 0.0f);
        camera->unk1A8 = AIM_LIMIT(camera->unk1A8, offset * 0.5f * ratio, 0.0f);
    } else {
        camera->unk1A4 = AIM_LIMIT(camera->unk1A4, offset * 0.75f, 0.0f);
        camera->unk1A8 = AIM_LIMIT(camera->unk1A8, offset * 0.75f * ratio, 0.0f);
    }
    camera->unk19C = camera->unk1A4;
    camera->unk1A0 = camera->unk1A8;
    state->zoomX = camera->unk1A4;
    state->zoomY = camera->unk1A8;
    /* Rotate a unit direction by pitch before applying yaw. */
    direction.x = 1.0f;
    temp = cosf(state->pitch * -0.017453292f) * direction.x;
    direction.y = sinf(state->pitch * -0.017453292f) * direction.x;
    direction.x = temp;
    temp = cosf(state->yaw * -0.017453292f) * direction.x;
    direction.z = sinf(state->yaw * -0.017453292f) * direction.x;
    direction.x = temp;
    camera->unk2BC = camera->unk2F8 + direction.x;
    camera->unk2C0 = camera->unk2FC + direction.y;
    camera->unk2C4 = camera->unk300 + direction.z;
    camera->unk2A4 = camera->unk3D0->x_position;
    camera->unk2A8 = camera->unk3D0->y_position;
    *(CameraFlagFloat14FF90 *)&camera->unk2AC = camera->unk3D0->z_position;
    state->point = *(AimVector14FF90 *)&camera->unk2BC;
    *origin = *pos;
    state->direction = direction;
    func_15048F90(origin, &state->point, &state->direction);
    AIM_VIEW.factor = -0.94f * zoom + 1.0f;
    func_1510B128(camera->unk23D, camera->unk19C, camera->unk1A0, AIM_VIEW.factor, 71.0f * zoom + 54.0f);
    return 1;
}
#undef AIM_VIEW


/* Select camera sound transitions from its packed history and mode table. */
s32 func_15127520(CameraSoundRecord14FF90 *slot, s32 *unusedCallbackValue, s32 *unusedVolume, s32 *unusedPan, s32 *unusedCents, s32 *unusedFx, u16 *pendingSoundId) {
    struct108 *camera;
    u32 selector;
    u32 previous;
    u16 *sounds;
    s32 changed;
    f32 scaled;
    camera = slot->camera;
    selector = slot->packedScale >> 31;
    previous = slot->packedScale & 0xFFFFFF;
    sounds = D_800894E0[selector];
    scaled = camera->unk1A4 * D_800A3580;
    changed = 0;
    if (*pendingSoundId == sounds[2]) *pendingSoundId = 0;
    slot->x = (s16)camera->unk3D0->x_position;
    slot->y = (s16)camera->unk3D0->y_position;
    slot->z = (s16)camera->unk3D0->z_position;
    if (camera->unk3D4->unk197 == 2) {
        if (previous != (u32)scaled) {
            changed = 1;
            slot->packedScale = (selector << 31) | (u32)scaled;
        }
        if (changed) {
            if (*pendingSoundId != sounds[0]) {
                if (slot->handle != 0) func_100111C8(slot->handle);
                slot->handle = 0;
                slot->flags &= ~0x80;
                *pendingSoundId = sounds[0];
            }
        } else {
            if (*pendingSoundId == D_800894E0[selector][0]) {
                if (slot->handle != 0) func_100111C8(slot->handle);
                slot->handle = 0;
                *pendingSoundId = sounds[1];
                func_10010F30(sounds[1], 20000, 64, 0, 0);
                slot->flags &= ~0x80;
            } else if (slot->flags & 0x80) {
                func_151CC290(camera);
                func_10010F30(D_800894E0[selector][2], 20000, 64, 0, 0);
            }
        }
    } else {
        return 1;
    }
    slot->flags &= ~0x80;
    return 0;
}

/* Track actor scale changes and select the associated sound transition. */
s32 func_151277B0(CameraSoundRecord14FF90 *slot, s32 *unusedCallbackValue, s32 *unusedVolume, s32 *unusedPan, s32 *unusedCents, s32 *unusedFx, u16 *state) {
    struct108 *camera;
    u32 previous;
    u32 count;
    u32 current;
    s32 stopped;
    union { f32 real; u32 word; } scale;
    camera = slot->camera;
    previous = slot->packedScale & 0xFFFFFF;
    count = slot->packedScale >> 24;
    stopped = 0;
    scale.real = ((CameraActorScale14FF90 *)camera->unk3D4)->factor174 * ((CameraActorScale14FF90 *)camera->unk3D4)->factor178;
    current = scale.word & 0xFFFFFF;
    if (*state == 0x622) *state = 0;
    slot->x = (s16)camera->unk3D0->x_position;
    slot->y = (s16)camera->unk3D0->y_position;
    slot->z = (s16)camera->unk3D0->z_position;
    if (((CameraActorScale14FF90 *)camera->unk3D4)->state == 2) {
        if (previous != current) {
            if (count < 10) {
                if (previous - current > 100) count += D_800BE9E4;
            } else {
                stopped = 1;
            }
        } else {
            count = 0;
        }
        slot->packedScale = (count << 24) | current;
        if (stopped) {
            if (*state != 0x61C) {
                if (slot->handle != 0) func_100111C8(slot->handle);
                slot->handle = 0;
                slot->flags &= ~0x80;
                *state = 0x61C;
            }
        } else {
            if (*state == 0x61C) {
                if (slot->handle != 0) func_100111C8(slot->handle);
                slot->handle = 0;
                *state = 0x61D;
                slot->flags &= ~0x80;
            }
        }
    } else {
        return 1;
    }
    if (slot->handle == 0 && *state == 0) slot->flags &= ~0x80;
    return 0;
}

typedef struct { u16 buttons; s8 stickX, stickY; u16 tail; } AimInput14FF90;

/* Update aiming for actors driven by recorded input without a camera. */
s32 func_151279A0(struct127 *actor, AimInput14FF90 *input) {
    AimState14FF90 *state;
    s32 mode;
    AimVector14FF90 point, origin;
    f32 step;
    AimVector14FF90 direction;
    f32 horizontal;
    f32 stickScale;
    s32 buttons;
    f32 angle;

    state = (AimState14FF90 *)actor->unk31C;
    mode = state->mode;
    step = D_800BE9E4 * D_800A3584;
    if (mode == 12 || mode == 0x1B) {
        input->buttons |= 0x10;
    }
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x12 || mode == 0x18 ||
         mode == 0x41 || mode == 12 || mode == 0x14 || mode == 0x3F || mode == 0x1B ||
         mode == 0x1F || mode == 0x29) && (input->buttons & 0x10) && !state->status) {
        state->status = 2;
#ifdef __sgi
        /* IDO copies the incoming stack vector here. The flag refresh does not
         * consume it and the active path replaces it before returning. */
        state->origin = origin;
#endif
        state->desiredYaw = actor->unk40 - 90.0f;
        state->desiredPitch = 0.0f;
        state->pitch = 0.0f;
        state->yawRate = 0.0f;
        state->pitchRate = 0.0f;
        state->yaw = state->desiredYaw;
        func_150627D4(actor);
    }
    if (!state->status)
        return 0;
    if (state->status == 2) {
        buttons = input->buttons;
        angle = (actor->unk40 - 90.0f) * D_800A3588;
        point.x = actor->x_position;
        point.y = actor->y_position + state->height * 0.75f;
        point.z = actor->z_position;
        origin = point;
        /* Retail computes a provisional look point before the release check. */
        point.x = sinf(angle) * 100.0f + origin.x;
        point.z = cosf(angle) * 100.0f + origin.z;
        origin.y += actor->y_position - actor->old_y_position;
        if (!(buttons & 0x10) || !mode) {
            state->status = 0;
            func_150627D4(actor);
            return 0;
        }
        stickScale = D_800A358C;
        state->desiredYaw -= input->stickX * stickScale;
        state->desiredPitch += input->stickY * stickScale;
        func_15048758(&state->desiredYaw);
        if (mode == 0x1F || mode == 0x29) {
            state->desiredPitch = AIM_LIMIT(state->desiredPitch, -20.0f, 80.0f);
        } else {
            state->desiredPitch = AIM_LIMIT(state->desiredPitch, -80.0f, 80.0f);
        }
        func_15049688(&state->yaw, state->desiredYaw, &state->yawRate, 6.0f, 8.0f, step);
        func_15049688(&state->pitch, state->desiredPitch, &state->pitchRate, 6.0f, 8.0f, step);
        direction.x = 1.0f;
        horizontal = cosf(state->pitch * D_800A3590) * direction.x;
        direction.y = sinf(state->pitch * D_800A3594) * direction.x;
        direction.x = horizontal;
        horizontal = cosf(state->yaw * D_800A3598) * direction.x;
        direction.z = sinf(state->yaw * D_800A359C) * direction.x;
        direction.x = horizontal;
        point.x = origin.x + direction.x;
        point.y = origin.y + direction.y;
        point.z = origin.z + direction.z;
        state->point = point;
        state->origin = origin;
        state->direction = direction;
        return 1;
    }
#ifndef __sgi
    /* IDO leaves mode in v0 for other statuses. The sole caller ignores it. */
    return mode;
#endif
}
#undef AIM_LIMIT
/* Reset camera state and release the selected actor slot. */
void func_15127EB8(struct108 *camera) {
    struct127 *actor;
    struct127 *original;
    func_151239CC(camera, 1);
    camera->unk3D4->unk197 = 0;
    func_151C9ED4(camera);
    camera->unk19C = 0.0f;
    camera->unk1A0 = 0.0f;
    camera->unk1A4 = 0.0f;
    camera->unk1A8 = 0.0f;
    func_1510B32C(camera->unk23D, 0.0f, 0.0f, 1.0f);
    *(f32 *)((u8 *)D_800BE628 + camera->unk23D * 0x180 + 0x84) = 1.0f;
    func_150627D4(camera->unk3D0);
    D_800DBFF4.bytes[camera->unk23D] = 2;
    original = camera->unk3D0;
    if (original->unk65 != 0) actor = &D_800CC2D0[original->unk65 - 1];
    else actor = original;
    ((u8 *)actor)[0x2FC] &= ~(1 << camera->unk23D);
    actor->unk74 &= ~(1 << camera->unk23D);
    camera->unk23C = 1;
}

void func_15127FEC(struct108 *arg0, s32 arg1, s32 arg2) {
    arg0->unk7F4 = 1;
    arg0->unk7F8 = arg0->unk2A4;
    arg0->unk7FC = arg0->unk2A8;
    arg0->unk800 = *(f32*)&arg0->unk2AC;
    func_1512A390(arg0);
}
extern f32 D_800A35A0, D_800A35A4, D_800A35A8;
extern f32 D_800DC000, D_800DC004;
/* Camera blend record starting at camera offset 0x7F4. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u16 state, unused;
    f32 x, y, z, tx, ty, tz;
    f32 distance, heading, unused24, endDistance, endHeading, unused30;
    f32 shift, tilt, fraction;
    u16 duration;
} Blend15128030;

s32 func_15128030(struct108 *c) {
    Blend15128030 *b = (Blend15128030 *)&c->unk7F4;
    s32 done;
    f32 angle;
    if (c->unk23C) {
        *(f32 *)((u8 *)c + 0x820) = D_800A35A0;
        *(u16 *)((u8 *)c + 0x834) = 0;
        c->unk7F4 = 0;
        return 0;
    }
    switch (b->state) {
    case 0:
        return 0;
    case 1:
        b->distance = sqrtf((c->unk2F8 - c->unk3D0->x_position) * (c->unk2F8 - c->unk3D0->x_position) +
                            (c->unk300 - c->unk3D0->z_position) * (c->unk300 - c->unk3D0->z_position));
        *(f32 *)((u8 *)c + 0x83C) = c->unk2FC - c->unk35C;
        c->unk5E8 = 0.0f;
        *(f32 *)((u8 *)c + 0x660) = 0.0f;
        c->unk3A8 = 0.0f;
        *(f32 *)((u8 *)c + 0x65C) = 0.0f;
        func_15125594(c);
        b->heading = c->unk37C;
        func_151287E0(c, &b->shift, &b->tilt);
        *(s16 *)((u8 *)c + 0x840) = b->duration;
        b->fraction = 0.0f;
        b->state = 2;
        /* Fall through to apply the initial sample in the same frame. */
    case 2:
        done = *(s16 *)((u8 *)c + 0x840) == 0;
        if (c->unk23C) {
            b->fraction = 1.0f;
            done = 1;
            *(s16 *)((u8 *)c + 0x840) = 0;
        } else {
            b->fraction = 1.0f - (f32)*(s16 *)((u8 *)c + 0x840) / b->duration;
        }
        func_15123568(c);
        b->endDistance = c->unk374;
        *(f32 *)((u8 *)c + 0x838) = c->unk348;
        b->tx = c->unk3D0->x_position;
        func_15124C38(c, &b->ty);
        b->tz = c->unk3D0->z_position;
        angle = b->endHeading;
        while (angle < 0.0f) angle += 360.0f;
        c->unk2A4 = c->unk3D0->x_position;
        c->unk2A8 = c->unk3D0->y_position;
        *(f32 *)&c->unk2AC = c->unk3D0->z_position;
        c->unk390 = angle;
        while (c->unk390 < -360.0f) c->unk390 += 360.0f;
        c->unk2BC = b->x + (b->tx - b->x) * b->fraction;
        c->unk2C0 = b->y + (b->ty - b->y) * b->fraction;
        c->unk2C4 = b->z + (b->tz - b->z) * b->fraction;
        if (c->unk2C != 0x40) {
            c->unk37C = func_15048720(b->fraction, b->heading, b->endHeading);
            c->unk39C = c->unk37C * D_800A35A4;
        }
        D_800DC000 = b->distance + (b->endDistance - b->distance) * b->fraction;
        D_800DC004 = (*(f32 *)((u8 *)c + 0x838) - *(f32 *)((u8 *)c + 0x83C)) * b->fraction + *(f32 *)((u8 *)c + 0x83C);
        c->unk5E8 = func_15048720(b->fraction, 0.0f, b->shift);
        c->unk3A8 = func_15048720(b->fraction, 0.0f, b->tilt);
        if (done) {
            *(f32 *)((u8 *)c + 0x820) = D_800A35A8;
            *(u16 *)((u8 *)c + 0x834) = 0;
            c->unk7F4 = 0;
            c->unk84 |= 8;
        } else {
            *(s16 *)((u8 *)c + 0x840) -= D_800BE9E4;
            if (*(s16 *)((u8 *)c + 0x840) < 0) *(s16 *)((u8 *)c + 0x840) = 0;
            return 1;
        }
#ifdef __GNUC__
        /* The last angle call preserves the actor address in v0 on retail. */
        return (s32)c->unk3D0;
#endif
        break;
    }
#ifdef __GNUC__
    /* Unknown states leave their halfword in v0. */
    return b->state;
#endif
}
/* Dispatch the camera update selected by its sparse mode word. */
void func_151283B8(struct108 *camera) {
    switch (camera->unk2C) {
    case 0x80:
        func_15122440(camera);
        break;
    case 0x40:
        func_15129934(camera);
        break;
    case 1:
        func_15122980(camera);
        break;
    case 8:
        func_15121C80(camera, 0.0f);
        break;
    case 2:
        func_151220D0(camera);
        break;
    case 0x400:
        func_15122170(camera);
        break;
    case 0x800:
        func_15122980(camera);
        break;
    case 0x100:
        func_15120158(camera);
        break;
    case 0x800000:
        func_1512DEA4(camera);
        break;
    case 0x2000:
        break;
    }
}
void func_151284C4(struct108 *arg0) {
    u8 counter;

    func_1512C490(arg0);
    arg0->unk2B0 = arg0->unk3D0->x_position;
    arg0->unk2B4 = arg0->unk3D0->y_position;
    arg0->unk2B8 = arg0->unk3D0->z_position;

    counter = arg0->unk23C;
    if (counter != 0) {
        arg0->unk23C = counter - 1;
    }

    if (((arg0->unk84 & 8) != 0) && (arg0->unk5FE <= 0)) {
        arg0->unk5FE = 0x3C;
        func_15128774(arg0, arg0->unk3D0);
    }
}
/* Copy stored position bits without converting the unresolved third field.
 * GCC's alias view keeps this representation access valid with strict aliasing. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ u32 words[3]; } CameraPositionBits14FF90;
extern void func_1512A360(u8 *);
extern void func_1512E4B0(struct108 *);
/* Dispatch camera transitions in the original flag-priority order. */
s32 func_15128540(s32 address) {
    if (func_151253CC((struct108 *)address)) return 1;
    if (func_15128030((struct108 *)address)) return 0;
    if (*(u32 *)((u8 *)address + 0x2C) & 0x80000) {
        func_1512A360((u8 *)address);
        *(CameraPositionBits14FF90 *)((u8 *)address + 0x2BC) = *(CameraPositionBits14FF90 *)((u8 *)address + 0x2A4);
        func_151256BC((CameraWobble14FF90 *)address);
        func_151236D0((struct108 *)address);
        func_151284C4((struct108 *)address);
        return 1;
    } else if (*(u32 *)((u8 *)address + 0x2C) & 0x100000) {
        func_1512E4B0((struct108 *)address);
        func_151236D0((struct108 *)address);
        func_151284C4((struct108 *)address);
        return 1;
    } else if (*(u32 *)((u8 *)address + 0x2C) & 0x200000) {
        func_151219D0(address);
        func_151236D0((struct108 *)address);
        func_151284C4((struct108 *)address);
        return 1;
    } else if (*(u32 *)((u8 *)address + 0x2C) & 0x400000) {
        func_1512D380(address);
        func_151236D0((struct108 *)address);
        func_151284C4((struct108 *)address);
        return 1;
    } else if (func_15126378((struct108 *)address)) {
        func_151284C4((struct108 *)address);
        return 1;
    }
    return 0;
}

void func_15128680(struct108 *arg0) {
}

void func_1512868C(struct108 *arg0) {
    struct127 *temp_v1_2;
    u8 idx;
    s32 i;

    for (i = 0; i < 21; i++)
    {
        arg0->unk20C[i] = 0;
    }

    arg0->unk2C = 1;
    arg0->unkDC = 0;
    arg0->unk134 = 1;
    arg0->unk84 = 14;
    arg0->unk1B4 = 3;
    func_15124B18(arg0);
    idx = arg0->unk23D;
    arg0->unk3D0 = temp_v1_2 = &D_800CC2D0[idx];
    arg0->unk368 = arg0->unk3CC = idx;
    arg0->unk3D4 = temp_v1_2->unk31C;
    arg0->unk190 = 0.0f;
    arg0->unk198 = 0.0f;
    arg0->unk18C = 0.0f;
    arg0->unk194 = 0.0f;
    arg0->unk674 = 1.0f;
    arg0->unk3D4->unk198 = 0;
    arg0->unk73C = 0;
}

void func_15128774(struct108 *arg0, struct127 *arg1) {
    arg0->unk35C = arg1->unk180;
    arg0->unk304 = arg0->unk2F8 = arg1->x_position;
    arg0->unk308 = arg0->unk2FC = arg1->y_position;
    arg0->unk30C = arg0->unk300 = arg1->z_position;
    arg0->unk37C = arg0->unk3D0->unk40 - 180.0f;
    arg0->unk3D4->unk18C = D_800A35AC;
    arg0->unk23C = 1;
}
