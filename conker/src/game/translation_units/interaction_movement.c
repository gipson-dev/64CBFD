#include <ultra64.h>
#include "structs.h"

typedef struct {u16 buttons; s8 stickX; s8 stickY; u16 tail;} Input90840;
extern Input90840 *D_800CC284;
extern struct127 D_800CC2D0[];
extern s32 D_800D1580;
extern u8 D_800BE616;

void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
s32 func_150ADA20(void);
s32 func_1504C078(void);
s32 func_1504C0B8(void);
void func_1506E5FC(void);
extern struct127 *D_800D154C;
extern u8 D_800B85A4[];
extern f32 D_800997E8, D_800997EC, D_800997F0, D_800997F4;
extern f32 D_800997F8, D_800997FC, D_80099800, D_80099804;
extern f32 D_80099808, D_8009980C, D_80099810, D_80099814;
extern f32 D_80099818, D_8009981C, D_80099820, D_80099824;
extern f32 D_80099828, D_8009982C, D_80099830, D_80099834;
extern f32 D_80099838, D_8009983C, D_80099840, D_80099844;
extern f32 D_80099848, D_8009984C, D_80099850, D_80099854;
extern f32 D_80099858, D_8009985C, D_80099860, D_80099864;
extern f32 D_80099868, D_8009986C, D_80099870, D_80099874;
extern f32 D_80099878, D_8009987C;

/* Keep the retail literal pool for IDO and named data for native callers. */
#if defined(__sgi) && !defined(__GNUC__)
#define CLIP_FACTOR(symbol, value) (value)
#else
#define CLIP_FACTOR(symbol, value) (symbol)
#endif

/* Select the movement clip and playback rate for the active interaction. */
s32 func_15064B94(struct127 *actor, f32 speed, f32 movement, s32 special, f32 inputSpeed) {
    s32 clip = 0;
    f32 blend = 4.0f;
    f32 rate = 1.0f;
    struct126 *state = actor->unk31C;
    f32 velocity;
    u16 current;

    if ((*(s16 *)((u8 *)state + 0x46)) > 0) {
        clip = 0x4C;
        rate = speed / 24.0f;
    } else if (state->unk4E == 2) {
        clip = 5;
        if ((*(s8 *)((u8 *)state + 0x50)) > 0) {
            clip = 0x54;
        }
        blend = 2.0f;
    } else if ((s32) actor->unk13C >= 0x64) {
        velocity = actor->xz_velocity;
        if (velocity < 1.0f) {
            clip = func_1504C078();
        } else {
            /* Linked actor ids are biased by 100 in this field. */
#if defined(__sgi) && !defined(__GNUC__)
            switch (D_800B85A4[D_800D154C->unk13C * 0x32C]) {
#else
            switch (D_800CC2D0[D_800D154C->unk13C - 100].id) {
#endif
            case 0x8C:
                actor->unkAA = 0x5A;
                clip = 0x1A6;
                rate = (speed / 6.0f) + D_800997E8;
                if (velocity > 14.0f) {
                    clip = 0x1A7;
                    rate = (speed / 26.0f) + 0.5f;
                }
                break;
            case 0x57:
                actor->unkAA = 0x5A;
                clip = 0x116;
                rate = (speed / 6.0f) + D_800997EC;
                if (velocity > 14.0f) {
                    clip = 0x117;
                    rate = (speed / 26.0f) + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (velocity > 14.0f) {
                    clip = 0x1B1;
                    rate = (speed / 22.0f) + D_800997F0;
                } else {
                    clip = 0x1B0;
                    rate = (speed * 0.0625f) + D_800997F4;
                }
                break;
            case 0x13:
                clip = 0x14C;
                rate = speed / 6.0f;
                break;
            case 0x89:
                clip = 0x1FB;
                rate = speed / 6.0f;
                break;
            default:
                if (velocity > 14.0f) {
                    clip = 0x2E4;
                    rate = (speed * 0.0625f) + 0.5f;
                } else {
                    clip = 0xD7;
                    rate = (speed / 6.0f) + D_800997F8;
                }
                break;
            }
        }
    } else if ((special != 0) && (state->unk78 == 0)) {
        clip = special;
        rate = (speed / 15.0f) + D_800997FC;
    } else {
        if ((D_80099800 < actor->unk44) && ((*(u16 *)((u8 *)state + 0x32)) & 1)) {
            actor->unkAA = 0x28;
            blend = 5.0f;
            rate = (actor->unk44 / 15.0f) + 0.5f;
            clip = func_1504C0B8();
        } else {
            /* Each interaction selects its own moving and idle clips. */
            if (state->unk78 == 0x16) {
                if (actor->unk44 >= 1.0f) {
                    clip = ((u8 *)state)[0x1B2] ? 0x2C6 : 0xE8;
                    actor->unkAA = 0x1E;
                    rate = (speed * 0.0625f) + D_80099804;
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 9) {
                if (actor->unk44 >= 1.0f) {
                    if (D_800BE616 == 0) {
                        actor->unkAA = 0x37;
                    }
                    clip = 0x7E;
                    if (D_800BE616 == 0) {
                        rate = (speed * 0.0625f) + D_80099808;
                    } else if (actor->unk44 >= 20.0f) {
                        clip = 0x22C;
                        rate = (speed / 22.0f) + D_8009980C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x38) {
                if (actor->unk44 >= 1.0f) {
                    clip = 0x1E1;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x1E2;
                        rate = (speed / 22.0f) + D_80099810;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x39) {
                if (actor->unk84.uh != 0x1EB) {
                    if (actor->unk44 >= 1.0f) {
                        clip = 0x1EC;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x1ED;
                            rate = (speed / 22.0f) + D_80099814;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if (state->unk78 == 0x37) {
                if (actor->unk84.uh != 0x1F4) {
                    if (actor->unk44 >= 1.0f) {
                        clip = 0x1F5;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x1F6;
                            rate = (speed / 22.0f) + D_80099818;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if (state->unk78 == 0x3B) {
                current = actor->unk84.uh;
                if ((current != 0x222) && (current != 0x236)) {
                    if ((actor->unk44 >= 1.0f) || ((s8)state->pad20[3] > 0)) {
                        clip = 0x223;
                        actor->unkAA = 0x37;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x224;
                            rate = (speed / 22.0f) + D_8009981C;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if ((state->unk78 == 0x12) || (state->unk78 == 0x18) || (state->unk78 == 0x41)) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xEC;
                    rate = (speed * 0.0625f) + D_80099820;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0xF8;
                        rate = (speed / 22.0f) + D_80099824;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x24) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x158;
                    rate = (speed * 0.0625f) + D_80099828;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x159;
                        rate = (speed / 22.0f) + D_8009982C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x22) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x15B;
                    rate = (speed * 0.0625f) + D_80099830;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x15C;
                        rate = (speed / 22.0f) + D_80099834;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x21) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x6E;
                    clip = 0x123;
                    rate = (speed * 0.0625f) + D_80099838;
                    if (actor->unk44 >= 15.0f) {
                        clip = 0x124;
                        rate = speed / 27.0f;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x26) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x178;
                    rate = (speed * 0.0625f) + D_8009983C;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x179;
                        rate = (speed / 22.0f) + D_80099840;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x3A) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x1FB;
                    rate = (speed * 0.0625f) + D_80099844;
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x25) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xD7;
                    rate = (speed * 0.0625f) + D_80099848;
                    if (actor->unk44 >= 20.0f) {
                        rate = (speed / 22.0f) + D_8009984C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->unk78 == 0x2D) || (state->unk78 == 0x2E)) {
                if (actor->unk44 >= 1.0f) {
                    clip = 0x1B0;
                    rate = (speed * 0.0625f) + D_80099850;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x1B1;
                        rate = (speed / 22.0f) + D_80099854;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x23) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x161;
                    rate = (speed * 0.0625f) + D_80099858;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x162;
                        rate = (speed / 22.0f) + D_8009985C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x15) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xED;
                    rate = (speed * 0.0625f) + D_80099860;
                    if (actor->unk44 >= 20.0f) {
                        rate = (speed / 22.0f) + D_80099864;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->unk78 == 0x19) || (state->unk78 == 0x40)) {
                velocity = actor->xz_velocity;
                if (velocity >= 1.0f) {
                    clip = 0x112;
                    blend = 8.0f;
                    rate = (speed * 0.125f) + CLIP_FACTOR(D_80099868, 0.3f);
                    if (velocity >= 18.0f) {
                        clip = 0x111;
                        rate = (speed / 20.0f) + CLIP_FACTOR(D_80099868, 0.3f);
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->pad1A[0] != 0) && (movement > 1.0f)) {
                actor->unkAA = 0x28;
                clip = 0x6D;
                rate = (speed / 6.5f) + CLIP_FACTOR(D_8009986C, 0.3f);
                blend = 8.0f;
            } else if ((s16)state->unk8 > 0) {
                if (movement < 1.0f) {
                    clip = func_1504C078();
                } else {
                    clip = (s32) state->unkE;
                    rate = (speed / 6.0f) + CLIP_FACTOR(D_80099870, 0.3f);
                    blend = 16.0f;
                }
            } else if (state->pad17[0] != 0) {
                blend = 5.0f;
                if (D_800CC284->buttons & 0x2000) {
                    if (actor->unk84.uh != 0x283) {
                        actor->xz_velocity = (f32) (actor->xz_velocity * CLIP_FACTOR(D_80099874, 0.2f));
                        D_800D1580 = 0xFF010604;
                        func_1506E5FC();
                    }
                    clip = 0x283;
                    actor->disable_run = 3U;
                    actor->disable_jump = 3;
                } else {
                    if (actor->unk84.uh == 0x283) {
                        D_800D1580 = 0xFF010604;
                        func_1506E5FC();
                    }
                    if (actor->unk44 >= 1.0f && !actor->disable_run) {
                        actor->unkAA = 0x2D;
                        rate = actor->xz_velocity / 9.0f;
                        clip = 0x4E;
                    } else {
                        clip = func_1504C078();
                    }
                }
            } else if (((*(u16 *)((u8 *)state + 0x32)) & 2) && (actor->unk44 >= 1.0f)) {
                state->pad3C[0] = 0x1C;
                actor->unkAA = 0xF;
                rate = (inputSpeed / 5.0f) + CLIP_FACTOR(D_80099878, 0.3f);
                blend = 8.0f;
                clip = 0x64;
                if ((u32)func_150ADA20() % 1000U >= 988U) {
                    clip = ((u32)func_150ADA20() & 1) + 0x65;
                    rate = CLIP_FACTOR(D_8009987C, 0.65f);
                    actor->disable_run = 0xFFU;
                    actor->unk83 = 0xFF;
                }
            }
        }
    }
    if ((clip != 0) && (clip != 0x3E7)) {
        func_1505E650((u8 *)actor, clip, rate, blend, 0.0f, 0.0f, 0);
    }
    return clip;
}
