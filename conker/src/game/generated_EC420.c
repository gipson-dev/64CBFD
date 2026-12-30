#include <ultra64.h>
#include "game/effect_preset.h"

extern s32 D_800BE9E4;

/* Non-matching placeholders for the text-only asm slice asm/EC420.s. */

void func_150BEF70(s32 arg0) {
}

void func_1516D99C(
    s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5,
    u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11,
    u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17,
    u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, u8 arg23,
    u8 arg24, u8 arg25, u8 arg26, s16 arg27, s16 arg28, s16 arg29,
    s16 arg30, u16 arg31, u8 arg32, u8 arg33, u8 arg34, u8 arg35,
    s16 arg36, u16 arg37, u16 arg38, u8 arg39, u8 arg40, u8 arg41,
    u8 arg42, u8 arg43, s32 arg44, u8 arg45, u8 arg46, s32 arg47,
    s32 arg48);

/* Submit the same factory request at two opposite signed positions. */
void func_150BEF7C(s32 parameter) {
    s32 position;
    s32 count;

    position = 380;
    count = 0;
    do {
        func_1516D99C(0x1FDB, 0x25, (s16)position, 0xD, 0, 0x50, 0x8F,
            0, 0, 0, 0, 0, 8, 200,
            10, 0, 0, 0, 0, 0, 40,
            40, 4, 0, 0, 0, 0, 0x555,
            0x555, 0x555, 0x555, parameter, 50, 0, 255,
            20, 4000, 2000, 1, 6, 0, 1,
            0, 0, 0, 0, 3, 255, 0);
        count++;
        position = -position;
    } while (count != 2);
}

/* Advance effect intensity and two signed accumulators; return 1 when finished. */
s32 func_150BF0F4(u8 *record) {
    s32 value = record[0x1F];
    s32 target = record[0x26];
    s32 phase;
    if (record[0x24] != 0) {
        if (value != target) {
            value = (s32)((u32)value + (u32)D_800BE9E4 * record[0x27]);
            if (value > target) value = target;
            record[0x1F] = value;
        }
    } else if (value != 0) {
        value = (s32)((u32)value - (u32)D_800BE9E4 * record[0x2F]);
        if (value < 0) value = 0;
        record[0x1F] = value;
    }
    if (record[0x24] == 0 && value == 0) return 1;
    *(s16 *)(record + 0x14) = (s32)((u32)*(s16 *)(record + 0x14) + (u32)(s32)*(s8 *)(record + 0x2D) * (u32)D_800BE9E4);
    *(s16 *)(record + 0x16) = (s32)((u32)*(s16 *)(record + 0x16) + (u32)(s32)*(s8 *)(record + 0x2E) * (u32)D_800BE9E4);
    if (*(s16 *)(record + 0x14) <= 0) {
        *(s16 *)(record + 0x16) = 0;
        *(s16 *)(record + 0x14) = *(s16 *)(record + 0x16);
        return 1;
    }
    phase = (s32)((u32)record[0x2C] + (u32)D_800BE9E4);
    if (phase >= 128) phase = 127;
    record[0x2C] = phase;
    return 0;
}

extern f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern u8 D_800C35EA, D_800C35E8, D_800BE9B4, D_800BE9C0;
extern f32 D_800BE9A4;
void func_15114D24(void *, s32, s32, s16, s16, s32);
void func_15114F04(void *, s32, s32);
f32 sinf(f32);
f32 cosf(f32);
void func_150A7DA0(void *, f32, f32, f32);
void func_15043F6C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
typedef struct {
    f32 ax, ay, az;
    u8 padC[4];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Vtx *buffers[2], *source;
    f32 sx, sy, sz;
    u8 pad38[4];
    s32 target;
    u8 pad40[0x33];
    u8 flags;
    u16 sound;
    u8 pad76[6];
    f32 height, phase, speed;
    u8 pad88[0x54];
    s32 state;
    u8 padE0[0x44];
    f32 offset;
} LiftEC420;

/* Update vertical motion and sway, then transform source vertices into the active buffer. */
void func_150BF21C(LiftEC420 *a) {
    Vtx *dst, *src;
    f32 delta, x, y, z, speed;
    s32 skip;
    f32 strength;
    f32 translate[4][4], transform[4][4];
    f32 rate;
    s32 i;
    s32 pad[1]; /* Preserve the retail matrix spill offset. */
    y = a->height;
    strength = 0.0f;
    rate = 0.05f;
    if (!D_800C35EA)
        skip = 0;
    else if (D_800C35E8 == 1)
        skip = 0;
    else
        skip = 1;
    if (D_800BE9B4) {
        y = a->target;
        a->height = y;
    }
    if (!skip) {
        delta = a->target - y;
        if (delta == 0.0f) {
            a->phase += rate;
            a->speed = 0.0f;
            strength = (y / 1500.0f + 1.0f) * D_800BE9A4;
            if (strength < 0.0f)
                strength = 0.0f;
            func_15114D24(a, -1, 32000, 500, 2000, 0);
        } else {
            rate = 0.2f;
            a->phase = 0.0f;
            speed = a->speed;
            if (delta < 0.0f) {
                if (speed > -60.0f)
                    speed -= 5.0f;
            } else {
                if (speed < 6.0f)
                    speed += 0.5f;
                func_15114D24(a, 185, 32000, 500, 2000, 1);
            }
            a->speed = speed;
            if (fabsf(speed) < fabsf(delta)) {
                y += speed * D_800BE9A4;
                if (speed < -25.0f)
                    a->offset = -10.0f;
                else
                    a->offset = speed * 0.4f;
                a->state = 32000;
                a->flags &= ~3;
                a->flags |= 2;
                if (!a->sound)
                    func_15114D24(a, 185, 16000, 1000, 4000, 0);
                func_15114F04(a, 16000, (s32)(speed * 500.0f));
            } else {
                y = a->target;
                if (speed < 0.0f)
                    a->state = 128;
                a->offset = 0.0f;
                a->flags &= ~3;
                a->flags |= 3;
                func_15114D24(a, -1, 0, 0, 0, 0);
            }
            a->height = y;
            a->speed = speed;
        }
        a->ax += (strength * 3.0f * sinf(a->phase) - a->ax) * rate;
        a->ay += (strength * 4.0f * sinf(a->phase * 1.1f) - a->ay) * rate;
        a->az += (strength * 3.0f * cosf(a->phase) - a->az) * rate;
    } else
        y = 0.0f;
    func_150A7DA0(translate, 0.0f, y, 0.0f);
    func_15043F6C(transform, a->ax, a->ay, a->az, a->sx, a->sy, a->sz, a->x, a->y, a->z);
    func_150A7A48(translate, transform, translate);
    src = a->source;
    dst = a->buffers[D_800BE9C0];
    for (i = 0; i < a->count; i++) {
        func_150A7960(translate, src->v.ob[0], src->v.ob[1], src->v.ob[2], &x, &y, &z);
        dst->v.ob[0] = (s32)x;
        dst->v.ob[1] = (s32)y;
        dst->v.ob[2] = (s32)z;
        src++;
        dst++;
    }
}

/* This callback only accesses byte +0x02 of each 48-byte resource record. */
typedef struct { u8 field00, field01, field02; u8 remaining[45]; } PhaseResourceEC420;
extern u8 D_800C35EA, D_800C35E8;
extern s32 D_800902B8;
extern PhaseResourceEC420 *D_800D20FC;
extern f32 D_800A0124, D_800A0128, D_800A012C, D_800A0130;
void func_1511B51C(u8 *);
s32 func_15195FB0(u8 *, s32, s32, s32, s32, s32, s32);
u8 *func_15083E90(u8);
s32 func_15083E0C(u8);
s32 func_150825C0(s32, s32);
void func_15060F28(u8 *, s32);
f32 sinf(f32);

/* Update the owner phase, resource handle, and phase-dependent object motion. */
void func_150BF760(u8 *owner) {
    u8 *object;
    u8 *animation;
    s32 phase;
    s32 index;
    f32 progress = 0.0f;

    if (D_800C35EA == 1 && D_800C35E8 != 1) {
        return;
    }
    func_1511B51C(owner);
    if (*(s32 *)(owner + 0x124) == 0) {
        *(s32 *)(owner + 0x124) = func_15195FB0(owner, D_800902B8, 1, -1, 0, 0, -8);
    }
    object = func_15083E90(20);
    phase = owner[0x73] & 3;
    if (object != NULL) {
        animation = *(u8 **)(object + 0x2D0);
        progress = *(f32 *)(animation + 8) / (*(f32 *)(animation + 0x18) - 2.0f);
    }
    *(f32 *)(owner + 0xA8) = 0.0f;
    if (phase == 2) {
        if (progress <= 0.75f) {
            *(f32 *)(owner + 0xA8) = -sinf(progress * D_800A0124 * D_800A0128) * 10.0f;
        }
        if (object == NULL) {
            index = func_15083E0C(20);
            D_800D20FC[index].field02 = 0;
            func_150825C0(index, 0);
            object = func_15083E90(20);
        }
        if (object[0x232] != 2) {
            object[0x232] = 2;
            *(s32 *)(object + 0x218) = 0;
        }
    } else if (phase == 3) {
        if (object != NULL && progress >= 1.0f) {
            func_15060F28(object, 0);
        }
    } else if (phase == 0) {
        if (progress >= 0.25f) {
            *(f32 *)(owner + 0xA8) = sinf(progress * D_800A012C - D_800A012C) * 10.0f;
        }
        if (object != NULL && progress >= 1.0f) {
            func_15060F28(object, 0);
        }
    } else if (phase == 1) {
        if (progress >= 0.25f) {
            *(f32 *)(owner + 0xA8) = sinf(progress * D_800A0130 - D_800A0130) * 10.0f;
        }
        if (object == NULL) {
            index = func_15083E0C(20);
            D_800D20FC[index].field02 = 0;
            func_150825C0(index, 0);
            object = func_15083E90(20);
        }
        /* Preserve the original final null-object condition during recovery. */
        if (object == NULL && object[0x232] != 3) {
            object[0x232] = 3;
            *(s32 *)(object + 0x218) = 0;
        }
    }
}


extern u8 D_800CC2D0[], D_800BE9EB;
extern u8 *D_800DBEF4;
void func_1518B6B0(f32, f32, f32, u8, s32);
void func_1518CD20(u8 *, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
s32 func_151EF610(void);
void func_1508EE0C(u16, u16);
typedef struct {
    f32 jitterX, unused04, jitterZ;
    u8 pad0C[6];
    s16 height;
    u8 pad14[0x28];
    s32 config;
    u8 pad40[15], contact, pad50[30], hidden, pad6F[4], flags, pad74[8];
    s32 home, timer, emitted;
    u8 pad88[24];
} MovingRecord150BFA7C;
typedef struct { u8 kind, pad; s16 time; u8 value, enabled; s8 slot; } Request150BFA7C;

/* Move a pair of 0xA0-byte script records between the rest and lower heights. */
void func_150BFA7C(MovingRecord150BFA7C *r) {
    s16 start;
    s16 home;
    s16 bounds[2];
    s32 threshold;
    s32 travel;
    s32 step = 16;
    s32 distance;
    s32 state;
    s32 mode;
    Request150BFA7C request;

    mode = (r->config >> 16) & 0xFFFF;
    state = r->flags & 3;
    travel = 0;
    if (mode == 0) travel = 130;
    else if (mode == 2) {
        travel = 1570;
        step = 48;
    }
    if (!r->home) r->home = r->height | 0x80000000;
    home = r->home & 0xFFFF;
    /* The threshold and destination wrap separately at signed halfword width. */
    distance = home - 80;
    start = distance;
    threshold = (s16)distance;
    bounds[1] = threshold - travel;
    if (mode == 1) {
        distance = home - r->height;
        if (distance != r->timer) r->height = home + r->timer;
        return;
    }
    if ((r->contact & 4) && (*(u8 **)(D_800CC2D0 + 0x31C))[0x57] == 1) {
        func_1518B6B0(*(f32 *)(D_800CC2D0+20), *(f32 *)(D_800CC2D0+24), *(f32 *)(D_800CC2D0+28), 255, 0);
        if (!state) {
            func_15164F0C(3, D_800BE9EB, 0, 255, 0);
            request.kind = 1;
            request.time = 60;
            request.enabled = 1;
            request.value = 8;
            request.slot = -1;
            func_151D8868((u8 *)&request, 0, 255, 0);
        }
    }
    if (state == 3) {
        if (r->height != threshold) r->height = threshold;
        if (!(r->contact & 4) && !(r->flags & 4)) state = 1;
    } else if (!state) {
        if (r->height != home) r->height = home;
    } else if (state == 2) {
        r->timer = (s32)((u32)r->timer + (u32)D_800BE9E4);
        if (r->timer < 0) {
            r->jitterX = (func_151EF610() % 5 - 2.0f) * 0.125f;
            r->jitterZ = (func_151EF610() % 5 - 2.0f) * 0.125f;
        } else {
            if (r->timer < 40) {
                r->jitterX = (func_151EF610() % 5 - 2.0f) / 12.0f;
                r->jitterZ = (func_151EF610() % 5 - 2.0f) / 12.0f;
            } else {
                r->jitterX = r->jitterZ = 0.0f;
            }
            if (r->height < threshold) {
                if (mode == 0) {
                    step = ((r->height - (s16)(threshold - travel) + 16) * step) / travel;
                    if (!r->emitted) {
                        func_1518CD20((u8 *)r, 255, 0);
                        r->emitted = 1;
                    }
                }
                r->height -= step;
                r[1].timer = r->height - threshold;
                distance = (s16)(threshold - travel);
            } else {
                r->height -= step;
                r->emitted = 0;
                distance = (s16)(threshold - travel);
            }
            if (r->height <= distance || step == 0) {
                r->height = bounds[1];
                /* Shift both home heights by the completed drop and mark them initialized. */
                threshold = bounds[1] - *(s16 *)&start;
                r->home = (s32)((u32)r->home + (u32)threshold);
                r->home |= 0x80000000;
                r[1].home = (s32)((u32)r[1].home + (u32)threshold);
                r->timer = 0;
                r[1].home |= 0x80000000;
                r[1].timer = 0;
                if (mode == 4 && state != 3) func_1518CD20((u8 *)r, 255, 0);
                state = 3;
                r->jitterX = r->jitterZ = 0.0f;
                if (mode == 2) {
                    r->hidden = 1;
                    r[1].hidden = 1;
                    func_1508EE0C(2, ((u8 *)r - D_800DBEF4) / 160);
                    func_1508EE0C(2, ((u8 *)&r[1] - D_800DBEF4) / 160);
                }
            }
        }
    } else if (state == 1) {
        state = 1;
        r->height += 3;
        if (r->height >= home) {
            r->height = home;
            state = 0;
        }
    }
    r->flags &= ~3;
    r->flags |= state;
}

typedef struct { f32 x, y, z; } EmissionPositionEC420;
typedef struct {
    s16 count, countRange;
    u8 kind, reserved05;
    u16 field06;
    u32 header, field0C;
    s16 field10, field12;
    u32 field14, field18;
    u8 field1C, field1D, field1E, field1F;
    u8 field20, field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    EmissionPositionEC420 position;
    s16 field44, field46, field48, field4A;
    f32 field4C, field50, field54, field58;
    u32 flags;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 reserved65[3];
    f32 payloadValue;
} EmissionPresetEC420;
extern f32 D_800A0134,D_800A0138,D_800A013C,D_800A0140,D_800A0144,D_800A0148;
void func_15136C3C(void *,u8,u8,u8,u8,u8,u8,s32);
void func_15153634(void *,u8,u8,s32);

/* Snapshot the actor position before the effect helper, then emit this preset. */
void func_150BFFE0(u8 *actor) {
    EmissionPositionEC420 position;
    EmissionPresetEC420 packet;
    position.x = *(f32 *)(actor + 0x14);
    position.y = *(f32 *)(actor + 0x180) + 70.0f;
    position.z = *(f32 *)(actor + 0x1C);
    func_15136C3C(actor,0,0,1,0,0,255,1);
    packet.count = 17;
    packet.countRange = 7;
    packet.kind = 108;
    packet.field06 = 0x5103;
    packet.header = 0x200005;
    packet.field0C = 0;
    packet.field10 = 40;
    packet.field12 = 20;
    packet.field14 = 0;
    packet.field18 = 0;
    packet.field1F = 255;
    packet.field1C = 78;
    packet.field1D = 84;
    packet.field1E = 123;
    packet.field20 = 164;
    packet.field21 = 161;
    packet.field22 = 200;
    packet.field23 = 155;
    packet.field24 = 100;
    packet.field25 = 255;
    packet.field26 = 30;
    packet.field28 = 8;
    packet.field2A = 30;
    packet.field2C = D_800A0134;
    packet.field30 = D_800A0138;
    packet.field34 = D_800A013C;
    packet.position.x = position.x;
    packet.position.y = position.y + 35.0f;
    packet.position.z = position.z;
    packet.field44 = 0;
    packet.field46 = -20;
    packet.field48 = 255;
    packet.field4A = 30;
    packet.field4C = 15.0f;
    packet.field50 = 39.0f;
    packet.field54 = D_800A0140;
    packet.field58 = D_800A0144;
    packet.flags = 0x40040E07;
    packet.field60 = 16;
    packet.field61 = -1;
    packet.field62 = 8;
    packet.field63 = 6;
    packet.field64 = 1;
    packet.payloadValue = D_800A0148;
    func_15153634(&packet,255,255,1);
}


typedef struct {
    s32 count, countRange;
    EmissionPositionEC420 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfigurationEC420;
typedef struct { s32 value; } ResourceOneEC420;
typedef struct { f32 value; } ScaleOneEC420;
extern ResourceOneEC420 D_800A0100;
extern ScaleOneEC420 D_800A0104;
extern f32 D_800A014C, D_800A0150, D_800A0154, D_800A0158, D_800A015C;
extern f32 D_800A0160, D_800A0164, D_800A0168, D_800A016C;
void func_15152190(BurstConfigurationEC420 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Impact callback: capture the owner position, then submit both effect presets.
 * The callback position arguments and contact pointer are unused by this preset. */
s32 func_150C01DC(u8 *owner, f32 unusedX, f32 unusedY, f32 unusedZ,
    f32 height, void *contact) {
    EmissionPositionEC420 position;

    /* Both submissions use the impact position captured before the first call. */
    position.x = *(f32 *)(owner + 0x38);
    position.y = height + 20.0f;
    position.z = *(f32 *)(owner + 0x40);

    {
        BurstConfigurationEC420 burst;
        ResourceOneEC420 resource;
        ScaleOneEC420 scale;
        EmissionPresetEC420 emission;
        f32 sharedScale;

        resource = D_800A0100;
        scale = D_800A0104;
        burst.count = 5;
        burst.countRange = 4;
        burst.position = position;
        burst.angle = 0;
        burst.angleRange = 255;
        burst.pitch = -64;
        burst.pitchRange = 34;
        burst.speed = 12.0f;
        burst.speedRange = 8.0f;
        burst.vertical = D_800A014C;
        burst.verticalRange = D_800A0150;
        burst.lifetime = 30;
        burst.lifetimeRange = 15;
        burst.scale = D_800A0154;
        burst.scaleRange = D_800A0158;
        burst.spread = D_800A015C;
        func_15152190(&burst, &resource.value, &scale.value, 1, 0.0f, 1,
            owner[0xC], owner[1]);

        sharedScale = D_800A0160;
        /* IDO folds this jump and preserves the retail instruction order. */
        goto configureSecondEmission;
configureSecondEmission:
        emission.field2C = D_800A0164;
        emission.field30 = 218.0f;
        emission.count = 5;
        emission.countRange = 8;
        emission.kind = 108;
        emission.field06 = 0x5103;
        emission.header = 0x200005;
        emission.field34 = D_800A0168;
        emission.field10 = 30;
        emission.field12 = 15;
        emission.field1F = 255;
        emission.field1C = 78;
        emission.field1D = 84;
        emission.field0C = 0;
        emission.field14 = 0;
        emission.field18 = 0;
        emission.field1E = 123;
        emission.field20 = 164;
        emission.field21 = 161;
        emission.field22 = 200;
        emission.field23 = 100;
        emission.field24 = 155;
        emission.field25 = 255;
        emission.field26 = 14;
        emission.field28 = 18;
        emission.field2A = 14;
        emission.position = position;
        emission.field44 = 0;
        emission.field46 = -40;
        emission.field48 = 255;
        emission.field4A = 40;
        emission.field54 = sharedScale;
        emission.field58 = sharedScale;
        emission.flags = 0x840E07;
        emission.field60 = 16;
        emission.field61 = -1;
        emission.field62 = 8;
        emission.field63 = 6;
        emission.field64 = 1;
        emission.field4C = 19.0f;
        emission.field50 = 8.0f;
        emission.payloadValue = D_800A016C;
        func_15153634(&emission, 255, owner[0xC], owner[1]);
    }
    return 0;
}


typedef struct { f32 x, y, z; } EffectPositionEC420;
struct ExtendedState15F680;
typedef struct EffectPresetEC420 {
    s32 countBase;
    s32 countRange;
    EffectPositionEC420 position;
    f32 speedBase;
    f32 speedRange;
    f32 verticalBase;
    f32 verticalRange;
    s16 lifetimeBase;
    s16 lifetimeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 jitter;
    struct ExtendedState15F680 *state;
    f32 chance;
    f32 offsetBase;
    f32 offsetRange;
    f32 aspect;
    s32 *resources;
    f32 *sizes;
    s32 resourceCount;
    f32 radius;
    u8 flags;
    u8 kind;
    u16 padding;
    s32 extraSize;
    void *extraData;
} EffectPresetEC420;
typedef struct { s16 first, firstRange, second, secondRange; } EffectAnglesEC420;
typedef struct { f32 value; } EffectSizeEC420;
extern EffectSizeEC420 D_800A0108;
extern f32 D_800A0170, D_800A0174, D_800A0178, D_800A017C;
extern f32 D_800A0180, D_800A0184, D_800A0188, D_800A018C, D_800A0190;
void func_15150400(EffectPresetEC420 *, EffectAnglesEC420 *, u8, s32);

void func_150C04C0(EffectPositionEC420 *position, struct ExtendedState15F680 *state, s32 variant,
    u8 enabled, u8 channel, s32 context) {
    EffectPresetEC420 preset;
    EffectAnglesEC420 angles;
    s32 localResource;
    EffectSizeEC420 sizes;
    f32 extra;
    s32 flag;

    sizes = D_800A0108;
    extra = D_800A0170;
    localResource = variant;
    preset.countBase = 9;
    preset.countRange = 4;
    preset.position = *position;
    preset.speedBase = 4.0f;
    preset.speedRange = 7.0f;
    preset.verticalBase = D_800A0174;
    preset.verticalRange = D_800A0178;
    preset.lifetimeBase = 80;
    preset.lifetimeRange = 60;
    preset.sizeBase = D_800A017C;
    preset.sizeRange = D_800A0180;
    preset.jitter = D_800A0184;
    preset.state = state;
    preset.chance = D_800A0188;
    preset.offsetBase = D_800A018C;
    preset.offsetRange = D_800A0190;
    preset.aspect = 10.0f;
    preset.resources = &localResource;
    preset.sizes = &sizes.value;
    preset.resourceCount = 1;
    preset.radius = 78.0f;
    if (enabled) {
        flag = 1;
    } else {
        flag = 0;
    }
    preset.flags = flag;
    preset.kind = 14;
    preset.extraSize = 4;
    preset.extraData = &extra;
    angles.first = 0;
    angles.firstRange = 255;
    angles.second = -50;
    angles.secondRange = 35;
    func_15150400(&preset, &angles, channel, context);
}


extern EffectSizeEC420 D_800A010C;
extern f32 D_800A0194, D_800A0198, D_800A019C, D_800A01A0, D_800A01A4;
extern f32 D_800A01A8, D_800A01AC, D_800A01B0;
f32 func_150ADA68(void);
s32 func_15133B98(u8 *, f32, f32, f32, f32, void *);

/* Choose a pair of elevated effects or forward the original contact. */
s32 func_150C0648(u8 *owner, f32 x, f32 y, f32 z, f32 height, void *contact) {
    s32 flag;
    EffectPresetEC420 preset;
    EffectAnglesEC420 angles;
    s32 localResource;

    if (func_150ADA68() < *(f32 *)(owner + 0x170)) {
        {
            EffectSizeEC420 localSize = D_800A010C;

            localResource = *(u16 *)(owner + 0x66);
            preset.countBase = 2;
            preset.countRange = 0;
            preset.position.x = *(f32 *)(owner + 0x38);
            preset.position.y = height + 20.0f;
            preset.position.z = *(f32 *)(owner + 0x40);
            preset.lifetimeBase = 40;
            preset.lifetimeRange = 30;
            preset.speedBase = 5.0f;
            preset.speedRange = 4.0f;
            preset.verticalBase = D_800A0194;
            preset.verticalRange = D_800A0198;
            preset.sizeBase = *(f32 *)(owner + 0x18) * D_800A019C;
            preset.sizeRange = *(f32 *)(owner + 0x18) * D_800A01A0;
            preset.jitter = D_800A01A4;
            preset.state = (struct ExtendedState15F680 *)(owner + 0x110);
            preset.chance = 1.0f;
            preset.offsetBase = 0.0f;
            preset.offsetRange = 0.0f;
            preset.aspect = 10.0f;
            preset.resources = &localResource;
            preset.sizes = &localSize.value;
            preset.resourceCount = 1;
            preset.radius = 0.0f;
            if (*(u32 *)(owner + 0x60) & 0x800) {
                flag = 1;
            } else {
                flag = 0;
            }
            preset.flags = flag;
            preset.kind = 10;
            preset.extraSize = 0;
            preset.extraData = NULL;
            angles.first = 0;
            angles.firstRange = 255;
            angles.second = -42;
            angles.secondRange = 25;
            func_15150400(&preset, &angles, owner[0xC], owner[1]);

            {
                EmissionPresetEC420 emission;

                emission.count = 1;
                emission.countRange = 2;
                emission.kind = 108;
                emission.field06 = 0x5103;
                emission.header = 0x200005;
                emission.field10 = 30;
                emission.field12 = 16;
                emission.field1F = 255;
                emission.field1C = 78;
                emission.field1D = 84;
                emission.field0C = 0;
                emission.field14 = 0;
                emission.field18 = 0;
                emission.field1E = 123;
                emission.field20 = 164;
                emission.field21 = 161;
                emission.field22 = 200;
                emission.field23 = 200;
                emission.field24 = 55;
                emission.field25 = 255;
                emission.field26 = 20;
                emission.field28 = 12;
                emission.field2A = 20;
                emission.field2C = D_800A01A8;
                emission.field30 = 178.0f;
                emission.field34 = 91.0f;
                emission.position.x = *(f32 *)(owner + 0x38);
                emission.position.y = height + 20.0f;
                emission.position.z = *(f32 *)(owner + 0x40);
                emission.field44 = 0;
                emission.field46 = -18;
                emission.field48 = 255;
                emission.field4A = 11;
                emission.flags = 0x40040E07;
                emission.field60 = 16;
                emission.field61 = -1;
                emission.field62 = 8;
                emission.field63 = 6;
                emission.field64 = 1;
                emission.field4C = 4.0f;
                emission.field50 = 6.0f;
                emission.field54 = D_800A01AC;
                emission.field58 = 0;
                emission.payloadValue = D_800A01B0;
                func_15153634(&emission, 255, owner[0xC], owner[1]);
            }
        }
        return 0;
    }
    return func_15133B98(owner, x, y, z, height, contact);
}
