#include <ultra64.h>

/* Non-matching placeholders for the text-only asm slice asm/1EF500.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2050.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C229C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2734.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2AD0.s")

s32 func_151C2E4C(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (*(arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}

s32 func_151C2E94(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (arg0[4] == 0xFF) {
        return 0;
    }
    if (arg0[0x127] == 0xFF) {
        return 0;
    }
    return 1;
}

void func_151D4DAC(void *, u8 *, f32 *, f32 *, void *, s32, f32 *, u8, s32);

/* Forward the impact with the projectile's type, direction and owner fields. */
void func_151C2EF0(void *target, u8 *owner, u8 *projectile, f32 *point, f32 *normal, void *hit) {
    func_151D4DAC(target, owner, point, normal, hit, *(s32 *)(projectile + 0x1B4),
                  (f32 *)(projectile + 0x170), projectile[0xC], projectile[1]);
}

/* Note 364: original projectile impact callback. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2F48.s")

/* Note 362: original ROM hit effect dispatch. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C329C.s")


#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C36D8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C3B0C.s")

typedef struct {
    u8 pad00[0x10];
    f32 x, y, z;
    f32 targetX, targetY, targetZ;
} SmoothedPosition;

/* Apply one interpolation step per elapsed tick. */
void func_151C436C(void *unused, SmoothedPosition *p, s32 ticks) {
    while (ticks > 0) {
        p->x += (p->targetX - p->x) * 0.228659f;
        p->y += (p->targetY - p->y) * 0.228659f;
        p->z += (p->targetZ - p->z) * 0.228659f;
        ticks--;
    }
}

typedef struct {
    void *target;
    f32 distance;
    f32 point[3];
    u8 pad14[12];
    f32 normal[3];
    u8 pad2C[0x2D];
    u8 hit;
    u8 pad5A[10];
    /* Space up to the saved owner in this frame. No additional hit fields are assumed. */
    u8 reserved64[0x10];
} ProjectileTrace151C43E0;

typedef struct {
    u8 flags;
    u8 pad01[0x5F];
    f32 direction[3];
    u8 pad6C[0x20];
    f32 remaining;
    u8 *owner;
    u8 pad94[4];
    f32 speed;
    u8 pad9C[12];
    s8 filter;
    u8 padA9[3];
    s32 parameter;
} ProjectileMotion151C43E0;

void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);

/* Trace the remaining step and stop the projectile on a blocking impact. */
s32 func_151C43E0(u8 *projectile, ProjectileMotion151C43E0 *motion, f32 ticks) {
    u8 keepMoving = 1;
    u8 *owner = motion->owner;
    ProjectileTrace151C43E0 trace;
    f32 distance;

    if (motion->flags & 4) {
        if (motion->remaining < ticks) {
            distance = motion->speed * motion->remaining;
        } else {
            distance = motion->speed * ticks;
        }
        if (distance != 0.0f) {
            func_15081690(owner, *(f32 *)(projectile + 0x34), *(f32 *)(projectile + 0x38),
                          *(f32 *)(projectile + 0x3C), motion->direction[0], motion->direction[1],
                          motion->direction[2], &trace, distance, 1, 0, !(motion->flags & 8),
                          motion->filter, 0, motion->parameter);
            if (trace.hit >= 2) {
                func_151C2EF0(trace.target, owner, projectile, trace.point, trace.normal, &trace);
                keepMoving = 0;
            }
        }
    }
    return keepMoving;
}

void func_151C4510(u8 *arg0, f32 *arg1, f32 arg2) {
    f32 x;
    f32 y;
    f32 z;

    x = *(f32 *) (arg0 + 0x34);
    y = *(f32 *) (arg0 + 0x38);
    *(f32 *) (arg0 + 0x34) = x + arg1[1] * arg2;
    z = *(f32 *) (arg0 + 0x3C);
    *(f32 *) (arg0 + 0x38) = y + arg1[2] * arg2;
    *(f32 *) (arg0 + 0x3C) = z + arg1[3] * arg2;
}

typedef struct {
    u8 flags, reserved01[0x2F];
    u8 position[0x54];
    u8 *linked;
    u8 reserved88[4];
    f32 remaining;
    u8 reserved90[0xC];
    s8 callback;
} Effect1EF500;

extern void (*D_800E0940)(void *, s32);
extern u8 *D_800DBEF4;
extern void (*D_8008FBD0[])(void *);

/* Run the configured callbacks when the effect timer expires. */
s32 func_151C455C(void *owner, Effect1EF500 *effect, f32 elapsed) {
    s32 active = 1;

    effect->remaining -= elapsed;
    if (effect->remaining <= 0.0f) {
        if (D_800E0940 && (effect->flags & 1) && effect->linked) {
            D_800E0940(effect->position, (effect->linked - D_800DBEF4) / 0xA0);
        }
        if ((effect->flags & 2) && effect->callback != -1) {
            D_8008FBD0[effect->callback](owner);
        }
        active = 0;
    }
    return active;
}

#include "structs.h"
extern s32 D_800BE9E4;
extern f32 D_800AAA80, D_800AAA84;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);
void *memcpy(void *, const void *, u32);

/* Emit a complete particle packet when the timer expires, then rearm it.
 * The legacy factory carries its payload size in a pointer-sized address word. */
void func_151C4644(struct260 *record) {
    struct260 *created;
    f32 packet[17];
    u8 *data = (u8 *)record + 0x28;
    u32 randomValue;

    *(u32 *)(data + 4) -= (u32)D_800BE9E4;
    if (*(s32 *)(data + 4) < 0) {
        packet[0] = *(f32 *)(data + 0x1C);
        packet[1] = *(f32 *)(data + 0x20);
        packet[2] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[3] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[4] = func_150ADA68() * D_800AAA80;
        packet[5] = func_150ADA68() * D_800AAA84;
        packet[6] = *(f32 *)(data + 0x28);
        packet[7] = *(f32 *)(data + 0x28);
        packet[8] = 0.0f;
        packet[9] = *(f32 *)(data + 0x14) +
                    *(f32 *)(data + 0x18) * func_150ADA68();
        packet[10] = 0.0f;
        packet[11] = (*(s16 **)data)[0];
        packet[12] = (*(s16 **)data)[1];
        packet[13] = (*(s16 **)data)[2];
        packet[14] = *(f32 *)(data + 0x2C);
        packet[15] = *(f32 *)(data + 0x30);
        packet[16] = *(f32 *)(data + 0x34);
        randomValue = (u32)func_150ADA20();
        created = func_15149130(
            (s16)((u32)*(s16 *)(data + 0x10) +
                  randomValue % (u32)(*(s16 *)(data + 0x12) + 1)),
            -1, 0x2B, -1, 1, 0, (struct37 *)sizeof(packet),
            ((u8 *)record)[0xC], ((u8 *)record)[1]);
        if (created != NULL) {
            memcpy((u8 *)created + 0x28, packet, sizeof(packet));
        }
        randomValue = (u32)func_150ADA20();
        *(u32 *)(data + 4) = *(u32 *)(data + 8) +
                            randomValue % (*(u32 *)(data + 0xC) + 1U);
    }
}

extern f32 D_800BE9A4;
f32 sinf(f32);
void func_151436B4(f32, f32, f32, vertex *);
f32 func_15144B68(f32);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);

/* Accumulate emissions and advance the two sine phases for each particle. */
void func_151C4820(struct260 *record) {
    f32 *data = (f32 *)((u8 *)record + 0x28);
    f32 reciprocal;
    f32 age;
    f32 ageStep;
    f32 phase0;
    f32 phase1;
    f32 delta0;
    f32 delta1;
    f32 phaseStep0;
    f32 phaseStep1;
    vertex point;
    f32 sine0;
    f32 sine1;
    f32 angle0;
    f32 angle1;
    f32 random0;
    f32 random1;
    u32 randomValue;

    data[10] += data[9] * D_800BE9A4;
    if (data[10] > 1.0f) {
        reciprocal = 1.0f / data[10];
        age = data[8] + D_800BE9A4;
        ageStep = age * reciprocal;
        delta0 = data[6] * D_800BE9A4;
        delta1 = data[7] * D_800BE9A4;
        phase0 = data[4];
        phase1 = data[5];
        phaseStep0 = delta0 * reciprocal;
        phaseStep1 = delta1 * reciprocal;
        do {
            sine0 = sinf(phase0);
            sine1 = sinf(phase1);
            angle0 = sine0 * data[2] + data[0];
            angle1 = sine1 * data[3] + data[1];
            func_151436B4(angle0, angle1, 5.0f, &point);
            random0 = func_150ADA68();
            random1 = func_150ADA68();
            randomValue = (u32)func_150ADA20();
            func_151C229C(data + 11, &point, NULL, NULL, 0, NULL,
                data[14], data[15], random0 * 40.0f + 55.0f,
                random1 * 300.0f + 250.0f, data[16],
                randomValue % 56U + 200U, 0, 0, 0, 0, 0, 0, 0,
                -1, 0, age, 255, -1, 0,
                ((u8 *)record)[0xC], ((u8 *)record)[1]);
            phase0 += phaseStep0;
            phase1 += phaseStep1;
            age -= ageStep;
            data[10] -= 1.0f;
        } while (data[10] > 1.0f);
        data[4] = func_15144B68(phase0);
        data[5] = func_15144B68(phase1);
        data[8] = age;
    }
}

typedef struct {
    u8 reserved[0x90];
    void *target;
    u8 index;
} EffectLink;
typedef struct {
    void *first, *second;
    u8 firstIndex, secondIndex;
} EffectLinkSwap;

/* Follow the opposite endpoint and copy its corresponding index. */
void func_151C4AB0(void *actor, s32 eventAddress, u8 command) {
    EffectLinkSwap *event = (EffectLinkSwap *)eventAddress;
    EffectLink *link = (EffectLink *)((u8 *)actor + 0x110);

    if (command == 0x2D) {
        if (link->target == event->first) {
            link->target = event->second;
            link->index = event->secondIndex;
        } else if (link->target == event->second) {
            link->target = event->first;
            link->index = event->firstIndex;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C4B0C.s")
