#include <ultra64.h>
#include "structs.h"

/* Both vectors are floats; the shared SDK still calls the first Z word s32. */
typedef struct {
    u8 retained000[0x2A4];
    struct17 origin;
    u8 retained2B0[0x10];
    f32 value2C0;
    u8 retained2C4[0x34];
    struct17 target;
    u8 retained304[0x78];
    f32 value37C;
    u8 retained380[0x10];
    f32 value390;
    u8 retained394[8];
    f32 heading;
    u8 retained3A0[4];
    f32 value3A4;
    u8 retained3A8[0x28];
    struct127 *actor;
    u8 retained3D4[0x5CC];
} CameraShiftC3E20;
extern CameraShiftC3E20 *D_800DBFF0;
extern s32 D_800D2E30[];
typedef struct {
    s16 x, y, z;
    u8 retained06[6];
    f32 value0C, value10, value14;
} CameraQueryPoint;
extern CameraQueryPoint *D_800DC020;
extern s32 D_80082FA0;
extern f32 D_8009DF4C;
struct127 *func_1505EEF4(s32);
f32 func_150AD900(struct17 *, struct17 *);
f32 sqrtf(f32);
f32 sinf(f32);
f32 cosf(f32);

void func_15048F90(struct17 *, struct17 *, struct17 *);
void func_1504917C(struct17 *, struct17 *);


/* Three queued camera events share a single setup block and saved value. */

typedef struct {
    u8 state, view, point, retained03;
    s16 timer;
    u8 retained06[6];
    u32 flags;
    f32 scale;
    u8 retained14[0xC];
    f32 restore;
} CameraEventC3E20;
typedef struct {
    s32 active, word04;
    f32 zero08;
    u8 retained0C[8];
    f32 x, y, z;
    f32 value20, value24, value28;
    u8 retained2C[0x34];
} CameraEventSetupC3E20;
extern CameraEventSetupC3E20 D_800C3600;
extern f32 D_800D2DB8;
extern u8 D_800DBFF4[];
extern u8 D_800BE9A0;
void func_1512D560(u8 *, s32, void *);

extern s32 D_800D2DB4;
extern CameraEventC3E20 D_800D2DC0[3];
extern u8 D_800C35EA;

s32 func_15096A68(s32);

s32 func_15096970(void) {
    bzero(D_800D2DC0, 0x6C);
    D_800D2DB4 = 0;
}

/* Return whether any preceding 0x24-byte record has an active flag. */
s32 func_150969A0(s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (D_800D2DC0[i].state != 0) {
            return 1;
        }
    }
    return 0;
}

/* Start or advance one queued camera event and return zero only on completion. */
s32 func_15096A68(s32 index) {
    CameraEventC3E20 *event = &D_800D2DC0[index];
    CameraQueryPoint *point;
    CameraShiftC3E20 *startCamera;
    CameraShiftC3E20 *endCamera;

    switch (event->state) {
        case 1:
            startCamera = &D_800DBFF0[D_800D2DC0[index].view];
            point = &D_800DC020[event->point];
            D_800D2DB8 = startCamera->value2C0;
            D_800D2DB4 = 1;
            D_800DBFF4[D_800D2DC0[index].view] = 3;
            D_800C3600.active = 1;
            D_800C3600.word04 = 0;
            D_800C3600.x = point->x;
            D_800C3600.y = point->y;
            D_800C3600.z = point->z;
            D_800C3600.value20 = point->value14;
            D_800C3600.value24 = point->value0C;
            D_800C3600.value28 = point->value10;
            D_800C3600.zero08 = 0.0f;
            func_1512D560((u8 *)startCamera, 5, 0);
            func_1512D560((u8 *)startCamera, 7, &D_800C3600);
            if (!(D_800D2DC0[index].flags & 1)) {
                startCamera->actor->unk7 = 0;
                startCamera->actor->unk25C |= 0x200;
            }
            D_800D2E30[index] = (s32)event->scale;
            event->state = 2;
            /* Keep the success return in the delay slot after the state store. */
            goto started;
started:
            return 1;
        case 2:
            endCamera = &D_800DBFF0[D_800D2DC0[index].view];
            event->timer -= D_800BE9A0;
            if (endCamera->actor->health == 0) {
                event->timer = 0;
            }
            if (event->timer <= 0) {
                endCamera->value3A4 = event->restore;
                if (!(D_800D2DC0[index].flags & 2)) {
                    func_1512D560((u8 *)endCamera, 6, 0);
                }
                D_800D2DB4 = 0;
                if (!(D_800D2DC0[index].flags & 1)) {
                    endCamera->actor->unk25C &= ~0x200;
                    endCamera->actor->unk7 = 255;
                }
                event->timer = 0;
                event->state = 0;
                endCamera->value2C0 = D_800D2DB8;
                return 0;
            }
            break;
    }
    return 1;
}

void func_15096D08(void) {
    s32 i;
    u8 *entry;

    i = 0;
    if (D_800C35EA != 1) {
        entry = (u8 *)D_800D2DC0;
        while (i != 3) {
            if ((*entry != 0) && (func_15096A68(i) != 0)) {
                break;
            }
            i++;
            entry += 0x24;
        }
    }
}

extern s32 D_800D3840, D_80089520;
extern u8 D_800C365C;
extern struct127 D_800CC2D0[];
extern s32 D_800DC310[][26];
extern f32 D_800D2DB0;
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
void func_1512A390(void *);
void func_1512D748(struct108 *, s32, s32);
void func_151254F4(struct108 *, s32);
void func_15124770(struct108 *, s32);
void func_1512868C(struct108 *);
s32 func_15084000(s32);

#define CAMERA_FIELD(type, offset) (*(type *)((u8 *)camera + (offset)))
#define CAMERA_FIXED(value) ((value) * (1.0f / 65536.0f))

/* Dispatch camera script commands. The first two words precede the operands. */
s32 func_15096D78(s32 view, s32 command, s32 *p) {
    CameraShiftC3E20 *camera = &D_800DBFF0[view];
    CameraQueryPoint *point;
    CameraQueryPoint *dest;

    if (view > D_80082FA0) return 0;
    switch (command) {
    case 12:
        D_800D2DC0[p[2]].restore = camera->value37C;
        D_800D2DC0[p[2]].view = view;
        D_800D2DC0[p[2]].point = p[3];
        D_800D2DC0[p[2]].timer = p[4];
        D_800D2DC0[p[2]].state = 1;
        if (D_800D3840 >= 6) D_800D2DC0[p[2]].flags = p[5];
        else D_800D2DC0[p[2]].flags = 0;
        if (D_800D3840 >= 7) D_800D2DC0[p[2]].scale = CAMERA_FIXED(p[6]);
        else D_800D2DC0[p[2]].scale = 1.0f;
        if (!func_150969A0(p[2])) {
            func_15096A68(p[2]);
            return 0;
        }
        break;
    case 4:
        func_15123934((struct108 *)camera, p[2], p[3], p[4], 17);
        return 1;
    case 5:
        func_151239CC((struct108 *)camera, 17);
        return 1;
    case 6:
        if (p[2]) CAMERA_FIELD(s32, 0x84) |= p[3];
        else CAMERA_FIELD(s32, 0x84) &= ~p[3];
        return 1;
    case 8:
        if (CAMERA_FIELD(u8 *, 0x3D4)[0x120] == 0) {
            CAMERA_FIELD(f32, 0x374) = p[2];
            CAMERA_FIELD(f32, 0x34C) = p[3];
            CAMERA_FIELD(f32, 0x348) = p[3];
        }
        return 1;
    case 7:
        CAMERA_FIELD(s16, 0x1E0) = p[2];
        CAMERA_FIELD(s16, 0x1B4) = p[3];
        return 1;
    case 9:
        CAMERA_FIELD(s32, 0x134) = p[2];
        return 1;
    case 10: {
        CameraEventSetupC3E20 *setup = &D_800C3600;
        point = D_800DC020;
        point = (p[2] & 0xFFF) + point;
        D_800D2DB4 = 1;
        D_800DBFF4[view] = 3;
        setup->active = 1;
        setup->word04 = 0;
        setup->x = point->x;
        setup->y = point->y;
        setup->z = point->z;
        setup->value20 = point->value14;
        setup->value24 = point->value0C;
        setup->value28 = point->value10;
        setup->zero08 = 0.0f;
        D_800C365C = 0;
        func_1512D560((u8 *)camera, 5, NULL);
        func_1512D560((u8 *)camera, 7, setup);
        D_800CC2D0[0].unk25C |= 0x200;
        /* IDO folds both point-command jumps and keeps the following cases independent. */
        goto finishPointSetup;
finishPointSetup:
        return 0;
    }
    case 11:
        func_1512D560((u8 *)camera, 6, NULL);
        D_800D2DB4 = 0;
        D_800CC2D0[0].unk25C &= ~0x200;
        break;
    case 14:
        camera->origin.unk0 = p[2];
        camera->origin.unk4 = p[3];
        camera->origin.unk8 = p[4];
        CAMERA_FIELD(f32, 0x2BC) = p[2];
        camera->value2C0 = p[3];
        CAMERA_FIELD(f32, 0x2C4) = p[4];
        camera->target.unk0 = p[5];
        camera->target.unk4 = p[6];
        camera->target.unk8 = p[7];
        CAMERA_FIELD(f32, 0x358) = camera->target.unk4;
        func_1512A390(camera);
        return 0;
    case 2:
        camera->target.unk0 = p[2];
        camera->target.unk4 = p[3];
        camera->target.unk8 = p[4];
        CAMERA_FIELD(f32, 0x358) = camera->target.unk4;
        func_1512A390(camera);
        return 0;
    case 3:
        camera->origin.unk0 = p[2];
        camera->origin.unk4 = p[3];
        camera->origin.unk8 = p[4];
        break;
    case 15:
        CAMERA_FIELD(f32, 0x198) = p[2];
        if (D_800D3840 == 4) CAMERA_FIELD(f32, 0x194) = p[3];
        break;
    case 16:
        CAMERA_FIELD(f32, 0x190) = p[2];
        if (D_800D3840 == 4) CAMERA_FIELD(f32, 0x18C) = p[3];
        break;
    case 17:
        if (D_800D3840 == 5 && p[4]) {
            func_1512D748((struct108 *)camera, p[2], p[3]);
            return 1;
        }
        if (D_800DC310[view][0] == 5) {
            func_1512D748((struct108 *)camera, p[2], p[3]);
            return 1;
        }
        return 0;
    case 18:
        func_151254F4((struct108 *)camera, func_15084000(p[2] & 0xFFF));
        return 0;
    case 19:
        func_15124770((struct108 *)camera, func_15084000(p[2] & 0xFFF));
        return 0;
    case 20:
        CAMERA_FIELD(f32, 0x1A4) = CAMERA_FIXED(p[2]);
        CAMERA_FIELD(f32, 0x1A8) = CAMERA_FIXED(p[3]);
        if (D_800D3840 == 5 && p[4]) {
            CAMERA_FIELD(f32, 0x19C) = CAMERA_FIELD(f32, 0x1A4);
            CAMERA_FIELD(f32, 0x1A0) = CAMERA_FIELD(f32, 0x1A8);
        }
        break;
    case 21:
        dest = D_800DC020;
        dest = (p[2] & 0xFFF) + dest;
        dest->x = p[3];
        dest->y = p[4];
        dest->z = p[5];
        goto finishPointWrite;
finishPointWrite:
        return 0;
    case 22:
        CAMERA_FIELD(u8, 0x23C) = 1;
        break;
    case 23:
        CAMERA_FIELD(f32, 0x7C0) = CAMERA_FIXED(p[2]);
        break;
    case 24:
        if (D_800D3840 == 5) {
            CAMERA_FIELD(u8, 0x78C) = 1;
            CAMERA_FIELD(f32, 0x794) = p[2];
            CAMERA_FIELD(f32, 0x790) = p[3];
            CAMERA_FIELD(f32, 0x798) = p[4];
        } else {
            CAMERA_FIELD(u8, 0x78C) = 0;
        }
        break;
    case 25:
        camera->value3A4 = CAMERA_FIXED(p[2]);
        D_800D2DB0 = camera->value3A4;
        break;
    case 26:
        func_1512868C((struct108 *)camera);
        return 0;
    case 27:
        D_80089520 = p[2] - 1;
        break;
    case 13:
        break;
    default:
        return 0;
    }
    return 0;
}
#undef CAMERA_FIXED
#undef CAMERA_FIELD

/* Query the active flag, two fixed-point camera values, distance or facing side. */
s32 func_1509759C(s32 view, s32 command, s32 *parameters) {
    CameraShiftC3E20 *camera = &D_800DBFF0[view];
    CameraQueryPoint *point;
    struct17 forward;
    struct17 offset;
    f32 angle;
    struct127 *actor;
    f32 x;
    f32 z;

    if (D_80082FA0 < view) {
        return 0;
    }
    switch (command) {
        case 31:
            return (s32)(camera->value390 * 65536.0f);
        case 30:
            return (s32)(camera->value37C * 65536.0f);
        case 29:
            return D_800D2DC0[parameters[2]].state;
        case 32:
            point = D_800DC020;
            point = &point[parameters[2] & 0xFFF];
            x = camera->target.unk0 - point->x;
            z = camera->target.unk8 - point->z;
            return (s32)sqrtf(x * x + z * z);
        case 33:
            actor = func_1505EEF4(parameters[2] & 0xFFF);
            if (actor == 0) {
                return -1;
            }
            angle = camera->heading + D_8009DF4C;
            forward.unk0 = sinf(angle);
            forward.unk4 = 0.0f;
            forward.unk8 = cosf(angle);
            func_15048F90(&camera->target, (struct17 *)&actor->x_position, &offset);
            offset.unk4 = 0.0f;
            return 0.0f <= func_150AD900(&forward, &offset) ? -1 : 1;
        default: goto no_value;
    }
no_value:
    return 0;
}

/* Move both camera points opposite their normalized separation. */
void func_15097798(s32 view) {
    CameraShiftC3E20 *camera = &D_800DBFF0[view];
    struct17 direction;

    if (D_800D2DB4 != 0) {
        func_15048F90(&camera->origin, &camera->target, &direction);
        func_1504917C(&direction, &direction);
        camera->origin.unk0 += direction.unk0 * -2.5f * D_800D2E30[view];
        camera->origin.unk4 += direction.unk4 * -2.0f * D_800D2E30[view];
        camera->origin.unk8 += direction.unk8 * -2.5f * D_800D2E30[view];
        camera->target.unk0 += direction.unk0 * -2.5f * D_800D2E30[view];
        camera->target.unk4 += direction.unk4 * -2.0f * D_800D2E30[view];
        camera->target.unk8 += direction.unk8 * -2.5f * D_800D2E30[view];
    }
}
