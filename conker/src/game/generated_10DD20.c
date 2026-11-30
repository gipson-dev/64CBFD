#include <ultra64.h>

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
extern s32 func_1502178C(TimedMotionActor *, s32, s32);

/* Non-matching placeholder retained for the other routine in asm/10DD20.s. */
s32 func_150E0870() {
    return 0;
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
