#include <ultra64.h>
extern s32 D_800BE9E4;
extern s32 D_800DC290[];

#include "structs.h"
typedef struct { f32 x,y,z; } ViewPoint;
typedef struct { ViewPoint position, rotation; } ViewOffset;
extern f32 (*D_800BE628)[96];
extern u8 D_800BE9C0;
extern Mtx *D_800DC2A0[];
extern void *D_800DC280[];
extern LookAt D_800D9B90[];
extern ViewOffset D_800DCDE0[];
extern f32 D_800DC2C0[][26];
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1512523C(struct108 *);
void func_15125594(struct108 *);
void func_150491EC(ViewPoint *,ViewPoint *,ViewPoint *);
void func_15047B80(Mtx *,LookAt *,f32,f32,f32,f32,f32,f32,f32,f32,f32);
void func_1512D070(u8 *);
void func_1512D368(s32);
void func_1512D2F8(u8 *);
void func_150A7DF0(Mtx *, f32,f32,f32);
void func_150A7D00(volatile s16 *, f32,f32,f32);
void func_150A8050(f32 [4][4],f32,f32,f32);
f32 func_15048FC8(ViewPoint *);
f32 func_150484A0(f32,f32);
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);

#define FIELD(t,n) (*(t *)((u8 *)camera + (n)))
#define F(n) FIELD(f32,n)
#define V(n) FIELD(ViewPoint,n)
#define STATE FIELD(u8 *,0x3D4)
#define DIR (*(ViewPoint *)(STATE+0x130))
#define MODE FIELD(u32,0x2C)
#define SLOT camera->unk23D
#define VIEW (SLOT + D_800DC2A0[D_800BE9C0])
#define OFFSET D_800DCDE0[SLOT]
#define SHAKE V(0x854)
#define SHIFT V(0x860)

/* Build the view matrix, apply shake and roll, and publish the adjusted view direction. */
void func_1512C490(struct108 *camera) {
    Mtx rotate, translate;
    f32 pad114;
    f32 side, height, x, z;
    f32 rollLimit, dz, dx;
    ViewPoint eye, at, savedEye, savedAt;
    f32 gain;
    ViewPoint direction;
    f32 padB0[2];
    ViewPoint axis;
    f32 matrix[4][4];

    gain = D_800BE628[SLOT][33];
    gain = (1.0f - gain) * 0.5f + gain;
    if (STATE[0x120]) {
        F(0x198) = 0.0f;
        F(0x190) = 0.0f;
        F(0x74C) = 0.0f;
        F(0x754) = 0.0f;
    }
    if (FIELD(u8,0x23C)) {
        F(0x7D0) = 0.0f;
        F(0x7D4) = 0.0f;
        F(0x194) = F(0x198);
        F(0x18C) = F(0x190);
    } else if (MODE == 256 || FIELD(u8,0x23E)) {
        func_150495B0(&F(0x194), F(0x198), &F(0x7D0), 4.0f, 6.0f, F(0x7B4));
        func_150495B0(&F(0x18C), F(0x190), &F(0x7D4), 4.0f, 6.0f, F(0x7B4));
    } else {
        func_150495B0(&F(0x194), F(0x198), &F(0x7D0), 0.75f, 1.1f, F(0x7B4));
        func_150495B0(&F(0x18C), F(0x190), &F(0x7D4), 0.75f, 1.1f, F(0x7B4));
    }
    /* Save the unshifted target and eye before applying the camera offsets. */
    V(0x2E0) = V(0x2BC);
    V(0x2EC) = V(0x2F8);
    if ((MODE & 0x40000) || (MODE & 0x20)) {
        eye = V(0x2F8);
        at = V(0x2A4);
    } else if (STATE[0x197]) {
        eye = V(0x2F8);
        at = V(0x2BC);
        func_1512523C(camera);
        func_15125594(camera);
    } else {
        side = F(0x194);
        height = F(0x18C);
        x = F(0x74C);
        z = F(0x754);
        dx = sinf(F(0x3A0) - 1.57079637f) * side;
        dz = cosf(F(0x3A0) - 1.57079637f) * side;
        eye.x = F(0x2F8) + x + dx;
        eye.y = F(0x2FC) + height;
        eye.z = F(0x300) + z + dz;
        at.x = F(0x2BC) + x + dx;
        at.y = F(0x2C0) + height;
        at.z = F(0x2C4) + z + dz;
        savedEye = V(0x2F8);
        savedAt = V(0x2BC);
        V(0x2F8) = eye;
        V(0x2BC) = at;
        func_1512523C(camera);
        func_15125594(camera);
    }
    func_150491EC(&eye, &at, &direction);
    *(ViewPoint *)(STATE+0x148) = at;
    *(ViewPoint *)(STATE+0x13C) = eye;
    DIR = direction;
    {
        f32 yaw, pitch;

        func_15047B80(VIEW, &D_800D9B90[D_800BE9C0], eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0f, 1.0f, 0.0f);
        if (MODE & 0x80000) {
            func_1512D070((u8 *)camera);
            func_1512D368((s32)camera);
            return;
        }
        if (MODE == 0x40000) {
            func_150A7DF0(&rotate, 0.0f, 0.0f, F(0x5EC));
            guMtxCatL(VIEW, &rotate, VIEW);
            func_1512D070((u8 *)camera);
            return;
        }
        /* Each 24-byte sample holds translation first and rotation second. */
        if (STATE[0x197]) {
            if (FIELD(u8,0x84D) == 2) {
                ViewOffset *sample;
                ViewOffset *samples = (ViewOffset *)D_800DC280[FIELD(s32,0x850)];
                sample = FIELD(u8,0x84E) + samples;
                SHAKE.x += sample->rotation.x;
                SHAKE.y += sample->rotation.y;
                SHAKE.z += sample->rotation.z;
                SHIFT.x += sample->position.x;
                SHIFT.y += sample->position.y;
                SHIFT.z += sample->position.z;
            } else {
                SHAKE.x -= SHAKE.x * 0.08f;
                SHAKE.y -= SHAKE.y * 0.08f;
                SHAKE.z -= SHAKE.z * 0.08f;
                SHIFT.x -= SHIFT.x * 0.08f;
                SHIFT.y -= SHIFT.y * 0.08f;
                SHIFT.z -= SHIFT.z * 0.08f;
            }
            func_1512D2F8((u8 *)camera);
        } else {
            SHAKE.x -= SHAKE.x * 0.08f;
            SHAKE.y -= SHAKE.y * 0.08f;
            SHAKE.z -= SHAKE.z * 0.08f;
            SHIFT.x -= SHIFT.x * 0.08f;
            SHIFT.y -= SHIFT.y * 0.08f;
            SHIFT.z -= SHIFT.z * 0.08f;
        }
        F(0x5EC) += SHAKE.x * gain;
        func_150A7DF0(&rotate, -SHAKE.y * gain, SHAKE.z * gain, SHAKE.x * gain);
        guMtxCatL(VIEW, &rotate, VIEW);
        if (STATE) {
            yaw = func_15048FC8(&DIR) - 180.0f;
            pitch = -func_150484A0(DIR.y, sqrtf(DIR.z * DIR.z + DIR.x * DIR.x)) * 57.295776f;
            func_150A8050(matrix, pitch - SHAKE.y * gain, yaw - SHAKE.z * gain, 0.0f);
            guMtxXFMF(matrix, 0.0f, 0.0f, 1.0f, &axis.x, &axis.y, &axis.z);
            DIR.x = axis.x;
            DIR.y = axis.y;
            DIR.z = axis.z;
        }
        if (STATE[0x197]) {
            func_150A7DF0(&rotate, OFFSET.rotation.x, OFFSET.rotation.y, OFFSET.rotation.z);
            func_150A7D00((volatile s16 *)&translate, OFFSET.position.x, OFFSET.position.y, OFFSET.position.z);
            guMtxCatL(&rotate, &translate, &rotate);
            guMtxCatL(VIEW, &rotate, VIEW);
            return;
        }
        /* Reuse the pitch and side-offset temporaries for the roll controller. */
#define targetRoll pitch
#define rollAcceleration dz
        if (((MODE & 0x80) || FIELD(u8 *,0x3D0)[0x102]) && FIELD(s16,0x298)) {
            targetRoll = *(f32 *)(FIELD(u8 *,0x3D0)+0xC4) * 0.25f;
        } else if ((FIELD(u32,0x5F0) & 0x80) && MODE != 64) {
            targetRoll = *(f32 *)(FIELD(u8 *,0x3D0)+0xC4) * 0.5f;
        } else {
            targetRoll = 0.0f;
        }
        if (!(MODE & 0x40000)) {
            if ((FIELD(u32,0x5F0) & 0x80) || FIELD(u8 *,0x3D0)[0x102]) {
                rollAcceleration = 2.0f;
                rollLimit = 4.0f;
            } else {
                rollAcceleration = 4.0f;
                rollLimit = 8.0f;
            }
            func_150495B0(&F(0x5EC), targetRoll, &F(0x264), rollAcceleration, rollLimit, F(0x7B4));
        }
#undef targetRoll
#undef rollAcceleration
        func_1512D368((s32)camera);
        /* Mode 0x8000 reuses the shake rotation already in rotate. */
        if (MODE != 0x8000) {
            if (MODE == 1) {
                F(0x388) -= F(0x5D0);
                F(0x398) = F(0x388) * 0.017453292f;
            }
            func_150A7DF0(&rotate, (F(0x5D0) + F(0x3A8) + F(0x38C)) + OFFSET.rotation.x,
                F(0x5E8) + OFFSET.rotation.y, (F(0x5EC) + D_800DC2C0[SLOT][24] * 0.5f) + OFFSET.rotation.z);
            if (MODE == 0x40000) {
                func_150A7DF0(&rotate, 0.0f, 0.0f, F(0x5EC));
            }
        }
        guMtxCatL(VIEW, &rotate, VIEW);
        func_1512D070((u8 *)camera);
        if (!(MODE & 0x40000)) {
            func_150A7D00((volatile s16 *)&translate, D_800DC2C0[SLOT][21] + OFFSET.position.x,
                D_800DC2C0[SLOT][22] + OFFSET.position.y, D_800DC2C0[SLOT][23] + OFFSET.position.z);
            guMtxCatL(VIEW, &translate, VIEW);
        }
    }
}
#undef SHIFT
#undef SHAKE
#undef OFFSET
#undef VIEW
#undef SLOT
#undef MODE
#undef DIR
#undef STATE
#undef V
#undef F
#undef FIELD


extern f32 D_800A36C0, D_800A36C4, D_800A36C8, D_800A36CC;
extern f32 D_800A36D0, D_800A36D4, D_800A36D8;
extern u8 D_800BE9C0;
extern Mtx *D_800DC2A0[];
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

/* Update the pulse phase and concatenate its two-axis scale matrix. */
void func_1512D070(u8 *actor) {
    Mtx fixed;
    f32 matrix[4][4];
    f32 scale;
    f32 pulse;

    if ((*(u32 *)(actor + 0x2C)) & 0x80000) {
        scale = D_800A36C0;
    } else if (*(s16 *)(actor + 0x298) != 0) {
        scale = D_800A36C4;
    } else {
        scale = D_800A36C8;
    }
    if (((*(u32 *)(actor + 0x2C)) & 0x80000) || (*(u32 *)(actor + 0x5F0) & 1) ||
        ((*(u32 *)(actor + 0x2C)) != 0x40000 && (*(u32 *)(actor + 0x5F0) & 8))) {
        *(f32 *)(actor + 0x7B0) += D_800A36CC * (f32)D_800BE9E4;
        if (*(f32 *)(actor + 0x7B0) > D_800A36D0) {
            *(f32 *)(actor + 0x7B0) -= D_800A36D4;
        }
    } else {
        scale = 0.0f;
    }
    if (actor[0x23C] != 0 || (*(u32 *)(actor + 0x5F0) & 4)) {
        *(f32 *)(actor + 0x7DC) = scale;
    } else {
        func_150495B0((f32 *)(actor + 0x7DC), scale,
            (f32 *)(actor + 0x7D8), 0.2f, D_800A36D8, *(f32 *)(actor + 0x7B4));
    }
    guMtxIdentF(matrix);
    /* Reload the amplitude after each trig call, as in the original matrix update. */
    scale = func_150AD78C(*(f32 *)(actor + 0x7B0));
    pulse = *(f32 *)(actor + 0x7DC);
    matrix[0][0] = (scale * pulse + scale * pulse) + (pulse + pulse) + 1.0f;
    scale = func_150AD780(*(f32 *)(actor + 0x7B0));
    pulse = *(f32 *)(actor + 0x7DC);
    matrix[1][1] = (pulse + scale * pulse) + 1.0f;
    guMtxF2L(matrix, &fixed);
    guMtxCatL(actor[0x23D] + D_800DC2A0[D_800BE9C0], &fixed,
        actor[0x23D] + D_800DC2A0[D_800BE9C0]);
}




extern void *D_800DC280[];
void *func_1502B5C8(s32 *, u32, ...);

/* Load four entries and record their counts of 24-byte elements. */
void func_1512D238(void) {
    s32 size;
    s32 index;

    for (index = 0; index < 4; index++) {
        D_800DC280[index] = func_1502B5C8(&size, 2, 27, index);
        D_800DC290[index] = (u32)size / 24;
    }
}

void func_1512D2E4(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x850) = arg1;
    *(u8 *)(arg0 + 0x84D) = 1;
}

void func_1512D2F8(u8 *arg0) {
    switch (*(u8 *) (arg0 + 0x84D)) {
        case 1:
            *(u8 *) (arg0 + 0x84E) = 0;
            *(u8 *) (arg0 + 0x84D) = 2;
            return;
        case 2:
            *(u8 *) (arg0 + 0x84E) += D_800BE9E4;
            if (*(u8 *) (arg0 + 0x84E) >= D_800DC290[*(s32 *) (arg0 + 0x850)]) {
                *(u8 *) (arg0 + 0x84D) = 0;
            }
            return;
        default:
            return;
    }
}

void func_1512D368(s32 arg0) {
}
