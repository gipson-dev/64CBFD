#include <ultra64.h>
#include "structs.h"

/* Local view of the 0x32C-byte actor; unknown fields retain their offsets. */
typedef struct TimedMotionActor {
    u8 reserved00[0x14];
    f32 x, y, z;
    u8 reserved20[0xC];
    f32 previousX, previousY, previousZ;
    u8 reserved38[8];
    f32 rotationY;
    u8 reserved44[0x32];
    u16 heading, desiredHeading, facing;
    u8 reserved7C[4];
    u8 counter80;
    u8 reserved81[2];
    u8 timer;
    u8 reserved84[3];
    u8 triggered;
    u8 reserved88[0x28];
    s8 statusB0;
    u8 reservedB1[0xB];
    f32 deltaX;
    u8 reservedC0[0x44];
    u8 stunned;
    u8 reserved105[0x43];
    f32 deltaZ;
    u8 reserved14C[0xCC];
    void *state;
    u8 reserved21C[0x16];
    u8 mode;
    u8 reserved233[0x1E];
    u8 variant;
    u8 reserved252[0xDA];
} TimedMotionActor;

extern u8 D_800BE9A0;
extern u8 D_800CC2D0[];
extern u16 D_800CC346;
extern u32 D_800D1580;
extern TimedMotionActor *D_800D154C;
extern void func_1506E8D8(void);
extern u8 func_150599C8(TimedMotionActor *, u8, u16);
extern s32 func_15056B08(TimedMotionActor *);
extern void func_150585F0(TimedMotionActor *, f32);
extern void func_15059140(TimedMotionActor *);
extern s32 func_150535F4(TimedMotionActor *);
void func_1502178C(void *, s32, s32);

typedef struct {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} BurstHeight;

extern u8 D_800C35EA;
void func_10010630(u16, TimedMotionActor *, s32, s16, u16);
void func_1504715C(BurstHeight *, TimedMotionActor *);
s32 func_15046C80(f32 *, u16, f32, BurstHeight *);
f32 func_150ADA68(void);
u32 func_150ADA20(void);
void func_150E7FEC(f32, u8, s16 *, f32 *, u32, s32, s32, s32, s32, s32, u8, s32);
void func_151D5404(f32 *, f32, f32, f32, s32, s32, u8, s32);
void func_151D5334(f32 *, f32, f32, f32, s32, u8, s32);
void func_151D5514(f32 *, u8, s32);
void func_151D3FF4(f32 *, u8, s32);
void func_150E83AC(f32 *, s16, u8, s32);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);
s32 func_15136C3C(TimedMotionActor *, u8, u8, u8, u8, u8, u8, s32);
void func_151D40D4(struct17 *, struct17 *, void *, void *, struct17 *, s32, s32, s32);

/* Place the burst above the actor and anchor its surface effects to a flagged hit. */
void func_150E0870(TimedMotionActor *actor, u8 slot, s32 context) {
    union { f32 coords[3]; struct17 point; } burst;
    f32 contact[3];
    u8 hit;
    f32 probe[3];
    BurstHeight result;

    if (actor != NULL) {
        if (D_800C35EA != 1) {
            func_10010630(699, actor, 32767, 1000, 2000);
            func_10010630(698, actor, 32767, 1000, 2000);
        }
        burst.coords[0] = actor->x;
        burst.coords[1] = actor->y + 20.0f;
        burst.coords[2] = actor->z;
        hit = 0;
        probe[0] = burst.coords[0];
        probe[1] = burst.coords[1] + 100.0f;
        probe[2] = burst.coords[2];
        func_1504715C(&result, actor);
        if (func_15046C80(probe, 0, burst.coords[1] - 200.0f, &result) && (result.flags & 1)) {
            contact[0] = probe[0];
            contact[1] = result.height;
            contact[2] = probe[2];
            hit = 1;
            /* Preserve IDO draw order on hosts with different argument evaluation order. */
#if defined(__sgi) && !defined(__GNUC__)
            func_150E7FEC(func_150ADA68() * 125.0f + 204.0f, func_150ADA20() % 101 + 155,
                          result.vertices, contact, func_150ADA20() % 302 + 500, 0, 1, 0, 0, 0, slot, 0);
#else
            {
                f32 sample = func_150ADA68();
                u32 shade = func_150ADA20();
                func_150E7FEC(sample * 125.0f + 204.0f, shade % 101 + 155,
                              result.vertices, contact, func_150ADA20() % 302 + 500, 0, 1, 0, 0, 0, slot, 0);
            }
#endif
        }
        func_151D5404(burst.coords, 506.0f, 1013.0f, 0.0009871669f, 15, 20, slot, context);
        func_151D5334(burst.coords, 506.0f, 1013.0f, 0.0009871669f, 5, slot, context);
        func_151D5514(burst.coords, slot, context);
        func_151D3FF4(burst.coords, slot, context);
        func_150E83AC(hit ? contact : burst.coords, func_150ADA20() % 62 + 120, slot, context);
        /* Preserve IDO draw order on hosts with different argument evaluation order. */
#if defined(__sgi) && !defined(__GNUC__)
        func_151541B8(burst.coords, func_150ADA68() * 4.0f + 12.0f, 1.640999913f, func_150ADA20() % 56 + 200,
                      0.0f, slot, context);
#else
        {
            f32 sample = func_150ADA68();
            func_151541B8(burst.coords, sample * 4.0f + 12.0f, 1.640999913f, func_150ADA20() % 56 + 200,
                          0.0f, slot, context);
        }
#endif
        func_15136C3C(actor, 1, 1, 1, 1, 0, slot, context);
        func_151D40D4(&burst.point, NULL, actor, actor, 0, 22, 21, 0);
    }
}

/* MATCHING: Update the actor's timer, facing angle and horizontal movement. */
void func_150E0BE0(TimedMotionActor *actor) {
    actor->statusB0 = 15;
    actor->counter80 = 10;
    if (actor->triggered) {
        if (actor->timer < 100) {
            actor->timer += D_800BE9A0;
        }
        if (actor->timer >= 5) {
            if (actor->variant != 3) {
                actor->desiredHeading = D_800CC346;
                actor->state = 0;
                actor->mode = 4;
                if (actor->variant == 2) {
                    actor->mode = 2;
                }
            }
        }
    } else {
        if (actor->timer >= 61) {
            D_800D1580 = 0xFF020133;
            D_800D154C = (TimedMotionActor *)D_800CC2D0;
            func_1506E8D8();
            D_800D154C = actor;
        }
        actor->timer = 0;
    }
    if (actor->mode == 4) {
        if (!actor->timer) {
            actor->desiredHeading = actor->heading;
        }
        func_150599C8(actor, 3, actor->desiredHeading);
    }
    actor->triggered = 0;
    if (!actor->stunned) {
        func_15056B08(actor);
    } else {
        func_150585F0(actor, 0.05f);
    }
    actor->rotationY = (s16)(actor->facing + 0x4000) * 0.0054931640625f;
    func_15059140(actor);
    actor->deltaX = actor->x - actor->previousX;
    actor->deltaZ = actor->z - actor->previousZ;
    if (!func_150535F4(actor)) {
        func_1502178C(actor, 0, -1);
    }
}
