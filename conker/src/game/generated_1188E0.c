#include <ultra64.h>
#include "structs.h"

/* Recovered record queries and remaining placeholders from asm/1188E0.s. */

typedef struct {
    s16 origin0;
    s16 origin1;
    s16 origin2;
    s16 radius;
    s16 heightOffset;
    u8 padA[6];
    f32 parameter10;
    u8 disabled;
    u8 flags;
    u8 pad16;
    u8 field17;
    s32 field18;
    s32 field1C;
    u32 field20;
    f32 coefficient0;
    f32 scale;
    f32 coefficient1;
    f32 coefficient2;
} GeneratedCDE80Record;

extern GeneratedCDE80Record *D_800D3098;
extern s32 D_80088AA0[];
extern s32 D_80088AB0[];
/* The float immediately following the eight-index secondary table. */
extern f32 D_80088AD0;
u8 *func_15083E90(u8);
s32 func_150A34B0(u8 *, f32 *, f32 *, f32 *);
void func_150A2864(u32, s32);
void func_150EBC80(GeneratedCDE80Record *, u8, s32);

s32 func_150EB484(f32 *, f32 *, f32 *);

void func_150EB430(f32 *arg0, f32 *arg1, f32 *output) {
    f32 sum[3];

    sum[0] = arg1[0] + arg0[0];
    sum[1] = arg1[1] + arg0[1];
    sum[2] = arg1[2] + arg0[2];
    func_150EB484(arg0, sum, output);
}

/* Test the priority group first, retaining its selected index across callbacks.
 * The null-context fallback marks record 76 but still returns zero. */
s32 func_150EB484(f32 *start, f32 *end, f32 *output) {
    u8 *context;
    s32 *cursor;
    s32 i;
    s32 index;

    context = func_15083E90(9);
    if (context != NULL) {
        cursor = D_80088AA0;
        for (i = 0; i < 4; i++, cursor++) {
            index = *cursor;
            if (func_150A34B0((u8 *)&D_800D3098[index], start, end, output)) {
                func_150A2864(index, 1);
                *(s32 *)(context + 0x2E8) = i + 1;
                func_150EBC80(&D_800D3098[index], 255, 1);
                return 1;
            }
        }
        cursor = D_80088AB0;
        do {
            if (func_150A34B0((u8 *)&D_800D3098[*cursor], start, end, output)) {
                return 1;
            }
            cursor++;
        } while (cursor != (s32 *)&D_80088AD0);
    } else if (func_150A34B0((u8 *)&D_800D3098[76], start, end, output)) {
        D_800D3098[76].field18 = 1;
    }
    return 0;
}


f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern struct127 D_800CC2D0[26];
extern s32 D_800BE9E4;
extern f32 D_800A14DC, D_800A14E0, D_800A14E4;
f32 func_15048A70(f32 current, f32 target);
void func_15117770(u8 *record);

/* Preset 44 tracks a distance-dependent angle. Finish the current update
 * when switching to state 2, then let the reflected spring settle. */
void func_150EB614(u8 *record) {
    f32 velocity;
    f32 dx;
    f32 target;
    f32 dy;
    f32 damping;
    f32 acceleration;
    f32 distance;
    f32 angle;
    f32 previous;
    f32 dz;
    f32 difference;
    f32 magnitude;

    if ((record[0x73] & 3) == 3) {
        return;
    }
    if ((record[0x73] & 3) != 2) {
        if (record[0x4F] & 4) {
            if (D_800CC2D0[0].unk31C->unk57) {
                record[0x73] &= ~3;
                record[0x73] |= 2;
                *(s32 *)(record + 0x3C) = 0;
                *(f32 *)(record + 0x7C) = 0.5f;
                *(f32 *)(record + 0x80) = D_800A14DC;
                *(f32 *)(record + 0x84) = 0.0f;
            }
            dz = (f32)*(s16 *)(record + 0x14) - D_800CC2D0[0].z_position;
            dx = (f32)*(s16 *)(record + 0x10) - D_800CC2D0[0].x_position;
            dy = (f32)*(s16 *)(record + 0x12) - D_800CC2D0[0].y_position;
            distance = sqrtf(dz * dz + (dx * dx + dy * dy));
            if (distance > 740.0f) {
                distance = 740.0f;
            }
            target = distance * D_800A14E0 + -40.0f;
        } else {
            target = -40.0f;
        }
        angle = *(f32 *)record;
        damping = *(f32 *)(record + 0x7C);
        acceleration = *(f32 *)(record + 0x80);
        velocity = *(f32 *)(record + 0x84);
        if (angle != target || velocity != 0.0f) {
            angle += velocity * (f32)D_800BE9E4;
            difference = func_15048A70(angle, target);
            magnitude = fabsf(difference);
            if (difference > 0.0f) {
                velocity += magnitude * acceleration;
            } else {
                velocity -= magnitude * acceleration;
            }
            velocity *= damping;
            acceleration = D_800A14E4;
            if (fabsf(difference) < acceleration && fabsf(velocity) < acceleration) {
                angle = target;
                velocity = 0.0f;
            } else if (angle < 0.0f) {
                angle += 360.0f;
            } else if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            *(f32 *)(record + 0x84) = velocity;
        }
        *(f32 *)record = angle;
    } else {
        previous = *(f32 *)record;
        func_15117770(record);
        if (previous == *(f32 *)record) {
            record[0x73] &= ~3;
            record[0x73] |= 3;
            *(f32 *)record = 0.0f;
        }
    }
}

s32 func_150EB8C4() {
    return 0;
}

typedef struct {
    u8 flags, reserved1;
    s16 duration;
    u8 level, players;
    s8 callback;
    u8 reserved7;
} TimedLevelRequest1188E0;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_150E83AC(struct17 *, s16, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
void func_15164F0C(u8, u8, s32, u8, s32);
void func_151D3FF4(struct17 *, u8, s32);
void func_151D5514(struct17 *, u8, s32);
u8 *func_151541B8(struct17 *, f32, f32, f32, f32, u8, s32);
extern f32 D_800A14FC;

/* Snapshot the resource and submit its paired effects at two vertical offsets. */
void func_150EBC80(GeneratedCDE80Record *record, u8 effect, s32 active) {
    struct17 position;
    f32 halfHeight;
    f32 sample;
    TimedLevelRequest1188E0 request;
    f32 burstParameter;
    u8 i;
    position.unk0 = (f32)record->origin0;
    position.unk4 = (f32)record->origin1;
    position.unk8 = (f32)record->origin2;
    halfHeight = (f32)record->heightOffset * 0.5f;
    func_150E83AC(&position, (s16)((u32)func_150ADA20() % 101U + 300U), effect, active);
    request.flags = 1;
    request.duration = (s16)((u32)func_150ADA20() % 21U + 15U);
    request.level = 0;
    request.callback = -1;
    request.players = 1;
    func_151D8868((u8 *)&request, 0, effect, active);
    func_15164F0C(0, 0, 0, effect, active);
    burstParameter = D_800A14FC;
    for (i = 0; i < 2; i++) {
        func_151D3FF4(&position, effect, active);
        func_151D5514(&position, effect, active);
        sample = func_150ADA68();
        func_151541B8(&position, sample * 4.0f + 12.0f, burstParameter,
                     (f32)((u32)func_150ADA20() % 56U + 200U), 0.0f, effect, active);
        position.unk4 += halfHeight;
    }
}
