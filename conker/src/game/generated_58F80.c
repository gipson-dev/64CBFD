#include <ultra64.h>
#include "structs.h"
extern u8 *D_8008CA4C[];
extern s32 D_80082FA0;
typedef struct { u32 address; u32 reserved[2]; } ActorSegmentRow58F80;
extern u8 *D_800D1C90[];
extern ActorSegmentRow58F80 *D_800C5338[];
u8 *func_1507E908(u8 *, s32);
void func_1507E3C0(u8 *);
extern s32 D_800BE9E4;
extern f32 D_80096F38, D_80096F3C;
f32 cosf(f32);

extern u8 D_800CC406[];
extern s32 D_800C3E80[];
extern u8 D_800BE9C0;
extern s32 D_800C3E88;
extern s32 D_800C3E8C;
extern u16 D_800C3E7A;
extern u8 D_800C3E90;
extern u16 D_800C4ED0[];
extern u8 D_800CC33A[];
extern u8 D_80038080;
extern s32 D_800BE9F0;
extern u8 D_800D2040[];

typedef struct ActorDisplay58F80 {
    s32 active;
    u8 id;
    u8 state;
    u8 pad6[0x5F];
    u8 unk65;
    u8 flags66;
    u8 pad67[0x21];
    u8 unk88;
    u8 pad89[0x43];
    s16 unkCC;
    u8 padCE[0x55];
    u8 unk123;
    u8 pad124[0x3C];
    u16 unk160;
    u8 pad162[0x22];
    u32 flags;
    u8 pad188[0x14C];
    struct102 *effect;
    u8 pad2D8[0x54];
} ActorDisplay58F80;

extern ActorDisplay58F80 D_800CC2D0[26];
extern Gfx D_80084160[], D_80084190[];
extern s32 D_8003C8E0;
s32 func_1506196C(ActorDisplay58F80 *actor, s32 view);
Gfx *func_1502C408(Gfx *, s32);
Gfx *func_1502C974(Gfx *, s32, s32, s32, s32);
Gfx *func_150368C4(Gfx *commands, s32 slot, s32 view);
Gfx *func_15030E08(Gfx *commands, s32 view, s32 mode);

Gfx *func_1502BAD0(Gfx *commands, s32 mode, s16 view) {
    ActorDisplay58F80 *actor;
    s32 slot;
    s32 state;
    s8 stateOne = 1;
    s8 stateSeven = 7;
    s8 spriteState = 2;

    gSPDisplayList(commands++, D_80084160);
    actor = D_800CC2D0;
    for (slot = 0; slot != 25; slot++, actor++) {
        D_8003C8E0 = (slot & 0xFFFFFF) | 0x1000000;
        state = actor->active;
        if (state == 0) {
            continue;
        }
        state = actor->state;
        if (state == 3 || state == 5) {
            continue;
        }
        if (state == spriteState) {
            if (mode != 2) {
                continue;
            }
        } else if (actor->id == 255) {
            continue;
        }
        if (mode == 6) {
            if (state != stateSeven) {
                continue;
            }
        } else if (mode == 0) {
            if (((actor->flags >> 9) & 1) == 0) {
                continue;
            }
        } else if (mode == 1) {
            if (state == stateSeven || state == stateOne) {
                continue;
            }
            if (state == 0 && func_1506196C(actor, view) < 255) {
                continue;
            }
        } else if (mode == 2) {
            if (state != spriteState) {
                if (state == stateSeven || (state != 0 && state != stateOne)) {
                    continue;
                }
                if (state == 0 && func_1506196C(actor, view) == 255) {
                    continue;
                }
            }
        }
        /* The filter callback can change the state used to select a renderer. */
        if (actor->state == spriteState) {
            commands = func_1502C408(commands, slot);
        } else {
            commands = func_1502C974(commands, slot, view, mode, 0);
            if (slot == 0) {
                commands = func_150368C4(commands, slot, view);
            }
            /* Keep the slot-zero follow-up inside the generic rendering path. */
            goto genericDone;
genericDone:
            ;
        }
    }
    D_8003C8E0 = 0x1FFFFFF;
    if (mode == 1) {
        commands = func_15030E08(commands, view, 0);
    } else if (mode == 2) {
        commands = func_15030E08(commands, view, 1);
    } else if (mode == 6) {
        commands = func_15030E08(commands, view, 2);
    }
    gSPDisplayList(commands++, D_80084190);
    D_8003C8E0 = 0;
    return commands;
}

typedef struct ActorUpdate58F80 {
    s32 active;
    u8 id;
    u8 state;
    u8 pad6[0x5F];
    u8 predecessor;
    u8 pad66[0x3E];
    u8 signal;
    u8 padA5[0x53];
    u32 flags;
    u8 padFC[0x38];
    u8 eventA;
    u8 eventB;
    u8 pad136[0x93];
    u8 prepare;
    u8 pad1CA[0xA];
    s32 work;
    u8 pad1D8[0x24];
    u8 status;
    u8 pad1FD[0x63];
    u32 optional;
    u8 pad264[0x10];
    u8 maskId;
    u8 pad275[0xB7];
} ActorUpdate58F80;

extern u8 D_800C666F[];
void func_1502DF38(s32, s32);
void func_1502C608(s32 slot);
void func_1502FBE8(u8 *);
void func_1502E4C4(s32);
struct BoundsActor64120; void func_1503A08C(struct BoundsActor64120 *);
void func_150345E4(s32 slot);
void func_1503A830(u8 *);
void func_1503DF48(s32);
void func_1502EEF4(s32 slot);
void func_1502F264(s32 slot);
void func_1502EAFC(u8 *object);
s32 func_150A4B04();
s32 func_1517AD00();

void func_1502BD84(ActorUpdate58F80 *actor, s32 slot) {
    s32 state;

    state = actor->state;
    actor->work = 0;
    if (state == 5) {
        func_1502DF38(slot, 1);
        return;
    }
    if (actor->id == 255 || state == 3) {
        return;
    }
    if (state == 2) {
        func_1502C608(slot);
        return;
    }
    if (actor->prepare != 0) {
        func_1502FBE8((u8 *)actor);
    }
    func_1502E4C4(slot);
    func_1502DF38(slot, 0);
    func_1503A08C((struct BoundsActor64120 *)actor);
    if (actor->work == 0) {
        actor->status = 2;
    } else {
        func_150345E4(slot);
        func_1503A830((u8 *)actor);
    }
    if (D_800C666F[slot * 16] != 0) {
        func_1503DF48(slot);
    }
    if (actor->active != 0) {
        func_1502EEF4(slot);
        func_1502F264(slot);
        if (actor->signal != 0) {
            func_1502EAFC((u8 *)actor);
        }
        if ((actor->flags & 0x4000) != 0) {
            func_150A4B04(actor);
        }
        if (actor->optional != 0) {
            func_1517AD00(actor->eventA, actor->eventB, slot);
        }
    }
}

typedef struct ActorCopy58F80 {
    u8 pad0[4];
    u8 id;
    u8 pad5[0xF3];
    u32 flags;
    u8 padFC[0xD8];
    void *source;
    void *buffer;
    u8 pad1DC[0x88];
    u32 copyState;
    u8 pad268[0xC4];
} ActorCopy58F80;

extern u32 D_800C3E74;
extern u8 D_800C3E70, D_800BEAC0;
extern ActorUpdate58F80 D_800D121C[];
void func_1503F964(void);
void func_1502F3C8(void);
void func_1502F948(ActorCopy58F80 *actor);
void func_15030468(void);
void func_1507C22C(s32 mode);

/* Update roots first, then dependency levels in stable actor-slot order. */
void func_1502BEE4(void) {
    ActorUpdate58F80 *actor;
    ActorUpdate58F80 *cursor;
    s32 slot;
    s32 maxDepth;
    s32 index;
    u8 ordered[25];
    u8 depths[25];
    s32 count;

    func_1503F964();
    D_800C3E90 = 0;
    D_800C3E74 = 0;
    maxDepth = 0;
    /* Every slot contributes to the mask, including inactive actors. */
    actor = ((ActorUpdate58F80 *)D_800CC2D0);
    do {
        if (actor->maskId != 0) {
            D_800C3E74 |= 1u << ((actor->maskId + 31) & 31);
        }
        actor++;
    } while (actor < (((ActorUpdate58F80 *)D_800CC2D0) + 25));
    bzero(depths, 25);
    slot = 0;
    actor = ((ActorUpdate58F80 *)D_800CC2D0);
    do {
        if (actor->active != 0) {
            if (actor->predecessor != 0) {
                /* Parent slots are one based; cache depths before later callbacks. */
                cursor = actor;
                depths[slot] = 0;
                while (cursor->predecessor != 0) {
                    cursor = ((ActorUpdate58F80 *)D_800CC2D0) + (cursor->predecessor - 1);
                    depths[slot]++;
                }
                if (maxDepth < depths[slot]) {
                    maxDepth = depths[slot];
                }
            } else {
                func_1502BD84(actor, slot);
            }
        }
        slot++;
        actor++;
    } while (slot < 25);
    count = 0;
    if (maxDepth != 0) {
        for (slot = 1; slot <= maxDepth; slot++) {
            for (index = 0; index < 25; index++) {
                if (depths[index] == slot) {
                    ordered[count++] = index;
                }
            }
        }
        for (slot = 0; slot < count; slot++) {
            func_1502BD84(((ActorUpdate58F80 *)D_800CC2D0) + ordered[slot], ordered[slot]);
        }
    }
    /* Attachment work can change the live active flags for the copy pass. */
    func_1502F3C8();
    actor = ((ActorUpdate58F80 *)D_800CC2D0);
    do {
        if (actor->active != 0) {
            func_1502F948((ActorCopy58F80 *)actor);
        }
        actor++;
    } while (actor != D_800D121C);
    func_15030468();
    /* Read the gate after post-update work, then clear the frame flag. */
    if (D_800BEAC0 == 0) {
        func_1507C22C(0);
    }
    D_800C3E70 = 0;
}

extern u8 D_800C3638, D_800C3656;
s32 func_150229E4(struct127 *);
void *func_1510D970(s32, void *, s32, s32, s32);
void func_1516972C(struct102 *);

/* Keep each active actor's effect handle in step with its visible views. */
void func_1502C1A4(void) {
    ActorDisplay58F80 *actor;
    s32 visible;
    s32 view;
    s32 mode, variant;
    s32 id;

    /* Keep the base assignment and loop header together for IDO address scheduling. */
    actor = D_800CC2D0; do {
        id = actor->active;
        if (id != 0) {
            id = actor->id;
            visible = 0;
            if (actor->state != 3 && id != 255 &&
                actor->unk123 == 0 && (actor->flags66 & 0x10) != 0x10 &&
                actor->unk160 != 0 && actor->unk65 == 0 &&
                (D_800C3638 == 0 || D_800C3656 != 0 ||
                 func_150229E4((struct127 *)actor) != 0) &&
                (actor->unk88 == 0 || actor->unkCC >= -150)) {
                for (view = 0; view <= D_80082FA0; view = (s32)((u32)view + 1)) {
                    if (func_1506196C(actor, view) != 0) {
                        visible = 1;
                    }
                }
            }
            if (visible != 0) {
                if (actor->effect == NULL) {
                    if (actor->id == 0x4D) {
                        mode = 2;
                        variant = 1;
                    } else {
                        mode = 0;
                        variant = 0;
                    }
                    actor->effect = func_1510D970(0, actor, mode, 0, variant);
                    /* Keep the handle store before the branch past disposal. */
                    goto finishCreation;
finishCreation:
                    ;
                }
            } else if (actor->effect != NULL) {
                func_1516972C(actor->effect);
                actor->effect = NULL;
            }
        }
        actor++;
    } while (actor != (ActorDisplay58F80 *)D_800D121C);
}

void func_1502C380(void) {
    D_800C3E88 = D_800C3E80[D_800BE9C0];
    D_800C3E8C = D_800C3E88;
    D_800C3E7A = 0;
}

s32 func_1502C3BC(s32 arg0) {
    s32 temp_v1 = *(D_800CC406 + arg0 * 0x32C);

    if (temp_v1 >= 0x46) {
        temp_v1 = 0xB;
    }
    return temp_v1;
}

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;

typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
} structC1D70Descriptor;

typedef struct {
    s16 coordinates[3];
    s16 extentX, extentY;
    u8 alpha;
    u8 animationStep;
    u8 animationFrame;
    u8 flipFlags;
    u8 paddingE[2];
    structC1D70Descriptor *descriptor;
} ProjectedPacket95B08;

typedef struct {
    s32 active;
    u8 identity, state, pad6, alpha;
    u8 pad8[0xC];
    f32 x, y, z;
    u8 pad20[0x40];
    s16 frame;
    u8 pad62[0xC0];
    u8 width;
    u8 pad123[0x209];
} ProjectedActorC40858F80;
extern u8 D_800873D0[], D_80087408[];
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15095760(Gfx *, s16 *);

/* Emit a projected actor sprite, preserving the helper-populated packet. */
Gfx *func_1502C408(Gfx *commands, s32 slot) {
    ProjectedPacket95B08 packet;
    ProjectedActorC40858F80 *actor;
    s32 alpha;
    s32 width;
    s16 frame;
    s32 extentX;
    s32 extentY;
    s32 index;

    if (D_800BEAC0 != 0) {
        return commands;
    }
    actor = (ProjectedActorC40858F80 *)((u8 *)D_800CC2D0 + (u32)slot * 0x32C);
    alpha = actor->alpha;
    width = actor->width;
    frame = actor->frame;
    if (alpha == 0) {
        return commands;
    }
    extentX = width * 19;
    extentY = extentX;
    if (actor->active == 3) {
        extentX = width * 15;
        extentY = extentX;
    }
    index = func_1502C3BC(slot);
    gSPDisplayList(commands++, D_800873D0);
    gDPPipeSync(commands++);
    commands = (Gfx *)func_15094F70((s32)commands,
        (structC1D70Source *)D_8008CA4C[index], frame, (u8 *)&packet,
        0, 0, 0, 2, 3);
    /* Retail truncates to a signed word before retaining the low halfword. */
    packet.coordinates[0] = (s16)(s32)actor->x;
    packet.coordinates[1] = (s16)(s32)(actor->y + (f32)(width / 2));
    packet.coordinates[2] = (s16)(s32)actor->z;
    packet.extentX = extentY;
    packet.extentY = extentX;
    packet.alpha = alpha;
    packet.flipFlags = 0;
    commands = func_15095760(commands, packet.coordinates);
    gSPDisplayList(commands++, D_80087408);
    return commands;
}

void func_1502C608(s32 slot) {
    u8 *actor;
    s16 value;
    s16 step;
    s32 period;

    if (D_800BEAC0 == 0) {
        actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
        value = *(volatile s16 *)(actor + 0x60);
        step = *(volatile s16 *)(actor + 0x62);
        if (actor[7] != 0) {
            period = func_1502C3BC(slot);
            period = D_8008CA4C[period][4] << 8;
            value = value + step;
            if (value >= period) {
                value = value - period;
            } else if (value < 0) {
                value = value + period;
            }
            *(s16 *)(actor + 0x60) = value;
        }
    }
}

extern u8 *D_800DBFF0;
extern u8 D_800BE616, D_800C35EA;
extern f32 D_80096DE0, D_80096DE4;
s32 func_150849A0(u8 *);
void func_150837D4(s32, s32, s32);

/* Choose the actor's distance tier and update its animation only on a change. */
void func_1502C6E8(s32 slot, s16 view, s32 unused) {
    u8 *player;
    u8 *actor;
    f32 delta;
    s32 tier;
    s32 selector, identity;
    f32 thresholds[4];
    f32 distanceSquared;
    s32 animation;

    actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
    player = D_800DBFF0 + view * 0x9A0;
    if (actor[0x1C9] != 0 || actor[5] == 7) { return; }
    thresholds[0] = 500.0f;
    thresholds[1] = D_80096DE0;
    thresholds[2] = D_80096DE4;
    thresholds[3] = 2000.0f;
    selector = actor[0x2C8] - 1;
    if (selector == -1) { return; }

    identity = func_150849A0(actor);
    delta = *(f32 *)(player + 0x2F8) - *(f32 *)(actor + 0x14);
    distanceSquared = delta * delta;
    delta = *(f32 *)(player + 0x2FC) - *(f32 *)(actor + 0x18);
    delta *= delta;
    distanceSquared += delta;
    delta = *(f32 *)(player + 0x300) - *(f32 *)(actor + 0x1C);
    delta *= delta;
    distanceSquared += delta;
    if (distanceSquared < thresholds[0] * thresholds[0]) {
        tier = 0;
    } else if (distanceSquared < thresholds[1] * thresholds[1]) {
        tier = 1;
    } else if (distanceSquared < thresholds[2] * thresholds[2]) {
        tier = 2;
    } else if (distanceSquared < thresholds[3] * thresholds[3]) {
        tier = 3;
    } else {
        tier = 4;
    }
    if (tier >= 2 && *(f32 *)(actor + 0x3C) < 3.0f) {
        tier--;
    }
    if (identity != 0) {
        if (identity == 0x5A && tier == 0) {
            tier = 1;
        }
    } else if (D_800BE616 != 0) {
        tier = 1;
    }
    if (D_800C35EA == 1) {
        tier = 0;
    }
    if (selector < tier) {
        tier = selector;
        if (selector < 0) {
            tier = 0;
        }
    }
    if (tier != -1 && tier != actor[0x1C8]) {
        animation = (*(u8 **)(actor + 0x2C4))[tier];
        func_150837D4(slot, animation, 0);
        actor[0x1C8] = tier;
    }
}

extern u8 D_800C3638,D_800C3656,D_800DF7C4,D_800BE9C0;
extern u8 *D_800B0DF0,*D_800DF7C0;
extern Gfx *D_800BE9C8[];
extern s32 D_800BEBA4;
struct struct127;
s32 func_150229E4(struct struct127 *);


s32 func_150849CC(u8 *,s32 *);
void func_1502D54C(s32, s32 *);
void func_1502D630(u8 *, s32 *, s32);
Gfx *func_1502CCFC(Gfx *, s32, s32, u8 *, s32, s32 *, s32, s32);

/* SLLV masks the view index on MIPS. Keep the full signed view for callbacks. */
#if defined(__sgi) && !defined(__GNUC__)
#define ACTOR_VIEW_BIT(view) (1U << (view))
#else
#define ACTOR_VIEW_BIT(view) (1U << ((u32)(view) & 31))
#endif

/* Select the actor matrix and alpha, then submit the display list. */
Gfx *func_1502C974(Gfx *commands, s32 slot, s32 view, s32 mode, s32 extra) {
    s32 tier;
    u8 *actor;
    s32 parameters[4];
    s32 alpha;
    u8 *matrix;
    Gfx *original;
    s32 overflow;

    original = commands;
    if (D_800C3638 != 0 && D_800C3656 == 0) {
        if (func_150229E4((struct struct127 *)((u8 *)D_800CC2D0 + (u32)slot * 0x32C)) == 0) {
            return commands;
        }
    }
    actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
    if ((actor[0x74] & ACTOR_VIEW_BIT(view)) == ACTOR_VIEW_BIT(view)) {
        return commands;
    }
    if (func_1506196C((ActorDisplay58F80 *)actor, view) == 0) {
        return commands;
    }
    if (*(u8 **)(actor + 0x1D4) == NULL) {
        return commands;
    }
    if (mode != 4 && mode != 5 && mode != 3) {
        func_1502C6E8(slot, (s16)view, mode);
        tier = actor[0x1C8];
    } else {
        func_150849CC(actor, &tier);
    }
    func_1502D54C(slot, parameters);
    if (*(s16 *)(D_800B0DF0 + 0x3E) != 0) {
        func_1502D630(actor, parameters, view);
    } else {
        parameters[3] = 255;
    }
    alpha = func_1506196C((ActorDisplay58F80 *)actor, view);
    if (alpha < 255) {
        if (*(u8 **)(actor + 0x318) != NULL &&
            *(s32 *)(*(u8 **)(actor + 0x318) + 0x2C) == 0x100 &&
            view != actor[0x127]) {
            alpha = 255;
        }
    }
    if (mode == 4) {
        alpha = (s32)((u32)D_800DF7C4 * (u32)alpha) >> 8;
        matrix = D_800DF7C0;
    } else {
        matrix = *(u8 **)(actor + 0x1D4);
    }
    commands = (Gfx *)func_1502CCFC(commands, slot, view, matrix, alpha, parameters, mode, extra);
    overflow = (D_800BEBA4 < ((s32)((u32)commands - (u32)D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    /* Roll back only the cursor if the renderer exceeded the active buffer. */
    if (overflow) {
        return original;
    }
    return commands;
}

#undef ACTOR_VIEW_BIT

extern u8 D_800D9B68[], D_800D9B78[];
void func_1502EC34(u8 *, s32 *, s32 *, s32 *, s32 *);

void func_1502CC34(u8 *actor, s32 view, s32 alpha, s32 *parameters,
    s32 *primitiveR, s32 *primitiveG, s32 *primitiveB,
    s32 *environmentR, s32 *environmentG, s32 *environmentB,
    s32 *fogR, s32 *fogG, s32 *fogB, s32 *fogA) {
    u8 *primitive = D_800D9B68 + (u32)view * 3;
    u8 *environment = D_800D9B78 + (u32)view * 3;

    *primitiveR = primitive[0];
    *primitiveG = primitive[1];
    *primitiveB = primitive[2];
    *environmentR = environment[0];
    *environmentG = environment[1];
    *environmentB = environment[2];
    *fogR = 0;
    *fogG = 0;
    *fogB = 0;
    *fogA = parameters[3];
    if (actor[0xA4] != 0) {
        func_1502EC34(actor, fogR, fogG, fogB, fogA);
    }
}

extern u8 D_800BE9C0, D_800D9900, D_800DD2E4[];
extern u8 *D_800B0DF0;
extern s32 D_800DCD7C;
extern u16 D_800C4778[];
extern Gfx **D_800C48F0[], **D_800C4488[];
extern Gfx D_80084160[], D_80084190[], D_800832C0[], D_80082FC0[], D_80083140[];
extern Mtx D_800C3E98, D_C3E98;
extern u8 D_800D9E28[];
s32 func_150849CC(u8 *, s32 *);
s32 func_1503DA9C(u8 *, s32, s32, s32);
Gfx *func_1502F01C(Gfx *, s32);
Gfx *func_1502F9FC(Gfx *, s32);

Gfx *func_1515D914(Gfx *, s32, s32, s32, s32, s32, u8 *, s32,
    u8 *, u8 *, s32, u8 *, s32, u8 **);
void func_151EFE88(Mtx *);
void func_1502FD70(u8 *);
Gfx *func_15030F94(Gfx *, u8 *, s32, s32);

/* Part masks use the low five index bits, as in the R4300 SLLV instruction. */
#if defined(__sgi) && !defined(__GNUC__)
#define ACTOR_PART_BIT(part) (1U << (part))
#else
#define ACTOR_PART_BIT(part) (1U << ((u32)(part) & 31))
#endif

/* Submit each visible actor part with its matrix, lighting and color state. */
Gfx *func_1502CCFC(Gfx *commands, s32 slot, s32 view, u8 *matrix,
    s32 alpha, s32 *parameters, s32 mode, s32 extra) {
    u8 *actor;
    s32 selectedMode, tier, identity, colorState, flags, allowed, enabled, lighting;
    s32 primitiveR, primitiveG, primitiveB;
    s32 environmentR, environmentG, environmentB;
    s32 fogR, fogG, fogB, fogA;
    s32 part, page;

    selectedMode = mode;
    actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
    identity = actor[4];
    if (selectedMode == 3 || selectedMode == 4 || selectedMode == 5) {
        identity = func_150849CC(actor, &tier);
        selectedMode = mode;
    } else {
        tier = actor[0x1C8];
    }
    if (selectedMode == 3) { allowed = 0; } else { allowed = 1; }
    if (func_1503DA9C(actor, identity, tier, allowed) != 0) {
        return commands;
    }
    page = D_800BE9C0;
    if (*(u8 **)(actor + 0x28C + tier * 8 + page * 4) == NULL) {
        return commands;
    }
    if (extra != 0) {
        gSPDisplayList(commands++, D_80084160);
    } else {
        gDPPipeSync(commands++);
    }
    commands = func_1502F01C(commands, slot);
    commands = func_1502F9FC(commands, slot);
    gSPSegment(commands++, 3, matrix);
    gSPSegment(commands++, 1, *(u8 **)(actor + 0x28C + tier * 8 + page * 4) - 0x38);
    func_1502CC34(actor, view, alpha, parameters, &primitiveR, &primitiveG,
        &primitiveB, &environmentR, &environmentG, &environmentB,
        &fogR, &fogG, &fogB, &fogA);
    if (mode == 5) {
        gSPSegment(commands++, 8, D_800832C0);
    } else if (mode == 3) {
        gSPSegment(commands++, 8, D_800832C0);
    } else if (alpha < 255) {
        gSPSegment(commands++, 8, D_80082FC0);
    } else {
        gSPSegment(commands++, 8, D_80083140);
    }
    gSPClearGeometryMode(commands++, G_CULL_BOTH);
    if (mode == 0) {
        gSPSetGeometryMode(commands++, G_CULL_FRONT);
    } else {
        gSPSetGeometryMode(commands++, G_CULL_BACK);
    }
    enabled = *(s16 *)(D_800B0DF0 + 0x3E);
    lighting = 1;
    if ((actor[0x66] & 0xC) == 0xC) {
        gSPSetGeometryMode(commands++, G_LIGHTING);
        gSPClearGeometryMode(commands++, 0x400000);
    } else if ((actor[0x66] & 0xC) != 8) {
        gSPClearGeometryMode(commands++, G_LIGHTING | 0x400000);
        lighting = 0;
    } else if (D_800DCD7C != 0) {
        gSPSetGeometryMode(commands++, G_LIGHTING | 0x400000);
    } else {
        gSPClearGeometryMode(commands++, G_LIGHTING | 0x400000);
        lighting = 0;
    }
    if (mode == 3) {
        gSPClearGeometryMode(commands++, G_LIGHTING | 0x400000);
        lighting = 0;
    }
    if (lighting != 0) {
        flags = actor[0x2FE] == 0 ? 10 : 2;
        if (D_800D9900 != 0) {
            flags |= 8;
        }
        commands = func_1515D914(commands, view, (s32)*(f32 *)(actor + 0x14),
            (s32)*(f32 *)(actor + 0x18), (s32)*(f32 *)(actor + 0x1C),
            *(s32 *)(actor + 0x184), *(u8 **)(actor + 0x304 + view * 4),
            actor[0x301], *(u8 **)(actor + 0x314) + D_800BE9C0 * 8,
            actor + 0x302, 2, actor + 0x1DD, flags, (u8 **)D_800D9E28);
    }
    colorState = -1;
    for (part = 0; part < D_800C4778[identity]; part++) {
        if ((*(u32 *)(actor + 0x94) & ACTOR_PART_BIT(part)) != 0) {
            continue;
        }
        if ((*(u32 *)(actor + 0x98) & ACTOR_PART_BIT(part)) == 0) {
            if (colorState != 0) {
                gDPPipeSync(commands++);
                colorState = 0;
                if (enabled == 0) {
                    gDPSetFogColor(commands++, fogR, fogG, fogB, fogA);
                } else {
                    gDPSetFogColor(commands++, D_800DD2E4[0], D_800DD2E4[1],
                        D_800DD2E4[2], fogA);
                }
                gDPSetPrimColor(commands++, 0xF2, 0, primitiveR, primitiveG, primitiveB, 0);
                gDPSetEnvColor(commands++, environmentR, environmentG, environmentB, alpha);
            }
        } else if (colorState != 1) {
            gDPPipeSync(commands++);
            gDPSetFogColor(commands++, 0, 0, 0, 255);
            gDPSetPrimColor(commands++, 0xF2, 0, 0, 0, 0, 0);
            gDPSetEnvColor(commands++, 0, 0, 0, 255);
            colorState = 1;
        }
        if (mode == 3) {
            if (D_800C48F0[identity] != NULL) {
                gSPDisplayList(commands++, D_800C48F0[identity][part]);
                /* The alternate list completes this part without a matrix load. */
                continue;
            }
        } else {
            func_151EFE88(&D_800C3E98);
            gSPMatrix(commands++, &D_C3E98,
                G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(commands++, D_800C4488[identity][part]);
        }
    }
    func_1502FD70(actor);
    actor[0x2FE] = 1;
    if (mode == 0) {
        commands = func_15030F94(commands, actor, view, 1);
    }
    if (extra != 0) {
        gSPDisplayList(commands++, D_80084190);
    }
    if (mode == 0) {
        gSPGeometryMode(commands++, G_CULL_FRONT, G_CULL_BACK);
    }
    return commands;
}

#undef ACTOR_PART_BIT

void func_1502D54C(s32 slot, s32 *parameters) {
    u8 *actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;

    if ((actor[0x66] & 0xC) == 4) {
        parameters[0] = (actor[0x1E0] + actor[0x1DD]) / 2;
        parameters[1] = (actor[0x1E1] + actor[0x1DE]) / 2;
        parameters[2] = (actor[0x1E2] + actor[0x1DF]) / 2;
        parameters[0] = 255 - parameters[0];
        parameters[1] = 255 - parameters[1];
        parameters[2] = 255 - parameters[2];
        return;
    }
    parameters[0] = parameters[1] = parameters[2] = 255;
}

extern f32 D_800D9B1C, D_800D9B20;
extern u16 D_800DD2E8, D_800DD2EC;
extern f32 D_800D2CA8[][16];
extern f32 D_80096DE8, D_80096DEC, D_80096DF0, D_80096DF4;
void func_150A7A00(f32 *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void func_1502D630(u8 *actor, s32 *parameters, s32 view) {
    f32 end, start, first, second, step;
    f32 x, y, z, w;
    f32 factor;

    if (D_800D9B1C != 0.0f) { first = 1.0f / D_800D9B1C; } else { first = D_80096DE8; }
    if (D_800D9B20 != 0.0f) { second = 1.0f / D_800D9B20; } else { second = D_80096DEC; }
    step = (first - second) * D_80096DF0;
    start = (f32)(u32)D_800DD2E8 * step + second;
    end = (f32)(u32)D_800DD2EC * step + second;
    func_150A7A00(D_800D2CA8[view], *(f32 *)(actor + 0x14),
        *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), &x, &y, &z, &w);
    if (w != 0.0f) {
        w = 1.0f / w;
    } else {
        w = D_80096DF4;
    }
    /* Integer zeros keep IDO from sharing the reciprocal comparison register. */
    if (w < 0) {
        factor = 0;
    } else if (end <= w) {
        factor = 0;
    } else if (w <= start) {
        factor = 1.0f;
    } else {
        factor = (w - end) / (start - end);
    }
    parameters[3] = (s32)((1.0f - factor) * 255.0f);
}

void func_1505DFDC(u8 *);
void func_1000480C(s32, void *, u32);
s32 func_10004514(s32, void *, u32, s32);

void func_1502D824(u8 *node, u8 *actor, u8 *scratch) {
    s32 banks = 1;
    s32 bank;
    u8 *state;
    u8 *fields;
    s32 length;
    s32 wrap;
    s32 index;
    s32 stride;
    u32 address;
    u32 amount;
    u8 offset;
    f32 frame;
    f32 end;

    if (actor != NULL) {
        if (*(u16 *)(actor + 0x84) == 0xFFFF) {
            func_1505DFDC(actor);
        }
        node = *(u8 **)(actor + 0x2D0);
    }
    if (node != NULL) {
        if (*(s16 *)(node + 0x3C) > 0) {
            banks = 2;
        }
        bank = 0;
        if (banks > 0) {
            state = node;
            do {
                length = state[0x45];
                fields = node + bank * 4;
                wrap = 0;
                if (length == 0) {
                    node[0x38 + bank] = 0;
                } else if (*(u8 **)(fields + 0x28) != NULL) {
                    frame = *(f32 *)(fields + 8);
                    end = *(f32 *)(fields + 0x18);
                    scratch = (u8 *)(((u32)scratch + 15) >> 4 << 4);
                    amount = length * 2;
                    index = (s32)frame;
                    if (end <= (f32)index) {
                        index = (s32)(end - 1.0f);
                    }
                    stride = state[0x48] + 1;
                    if (stride >= 2) {
                        if (end - 1.0f <= (f32)index) {
                            index = (s32)((end - 1.0f + (f32)(stride - 1)) / (f32)stride);
                        } else {
                            index /= stride;
                        }
                    }
                    address = (u32)*(u8 **)(fields + 0x28) + length * index;
                    offset = address & 3;
                    address -= offset;
                    if (end <= frame + 1.0f) {
                        wrap = 1;
                        amount = length;
                    } else {
                        node[0x38 + bank] = length;
                    }
                    amount += offset;
                    *(u8 **)(fields + 0x30) = scratch + offset;
                    if (amount < 0xC8U) {
                        func_1000480C(address, scratch, amount);
                    } else {
                        func_10004514(address, scratch, (amount + 15) & ~15, 1);
                    }
                    scratch += amount;
                    if (wrap != 0) {
                        address = (u32)*(u8 **)(fields + 0x28);
                        scratch = (u8 *)(((u32)scratch + 15) >> 4 << 4);
                        offset = address & 1;
                        amount = offset + length;
                        address -= offset;
                        if (amount < 0xC8U) {
                            func_1000480C(address, scratch, amount);
                        } else {
                            func_10004514(address, scratch, (amount + 15) & ~15, 1);
                        }
                        node[0x38 + bank] = (u32)(scratch + offset) - (u32)*(u8 **)(fields + 0x30);
                        scratch += amount;
                    }
                }
                bank++;
                state += 0x1D0;
            } while (bank != banks);
        }
    }
}

s32 func_1502DB20(s32 arg0) {
    switch (arg0) {
        case 59:
        case 117:
        case 130:
        case 136:
        case 144:
        case 150:
        case 152:
        case 156:
        case 157:
        case 159:
        case 160:
        case 177:
        case 178:
        case 180:
            return D_800C4ED0[arg0] - 4;
        default:
            return D_800C4ED0[arg0];
    }
}

typedef struct {
    u8 pad00[4], id, pad05[0x37];
    f32 speed;
    u8 pad40[0x3C];
    s16 result;
    u8 pad7E[0x2E], flagsAC, padAD[0x1F];
    s16 pitch;
    u8 padCE[0x76];
    u8 *config;
    u32 pad148;
    f32 scale, amplitude;
    u8 pad154[0x80];
    s32 matrices;
    u8 pad1D8[0x1C];
    f32 delta, previous;
    u8 flags, pad1FD[0x49], options, pad247[0x89];
    u8 *animation;
} ActorPose1502DB84;
extern u8 *D_800D19A0[], *D_8008422C[], *D_800C4BE0[];
extern u16 D_800C3E7C;
extern u8 D_800C3FFA;
extern s32 D_8008857C, D_80088558, D_80088554;
s32 func_1503CF20(s32, s32, u8 *, s32, s32);
s32 func_150838EC(u8 *, s32, s32, f32);
void func_15033FE0(u8 *, s32);
void func_150A81D0(u8 **, void *, u8 *, u8 *, s32, s16 *, s32, s32);

/* Build one actor's pose matrices and apply the animation's displacement. */
void func_1502DB84(void *matrix, s32 slot) {
    s16 pose[42];
    s32 id;
    u8 *mapping;
    u8 *pair;
    s32 count;
    u8 scratch[804];
    u8 indices[68];
    ActorPose1502DB84 *actor;
    f32 value;
    s32 amount;
    s32 pad;

    actor = (ActorPose1502DB84 *)&D_800CC2D0[slot];
    id = actor->id;
    mapping = NULL;
    /* A successful request can still leave the model table empty. */
    if (!D_800D19A0[id]) {
        if (func_1503CF20(id, 0, actor->config, 1, actor->flagsAC)) {
            actor->matrices = 0;
            return;
        }
        if (!D_800D19A0[id]) {
            actor->matrices = 0;
            return;
        }
        /* Keep the animation check after the model request and retry. */
        goto modelReady;
modelReady:
        ;
    }
    if (!actor->animation && func_150838EC((u8 *)actor, 0, 0, 1.0f)) return;
    if (D_800C4ED0[id] > 1 && !actor->animation) return;
    count = func_1502DB20(id);
    if (((u32)D_800C3E88 + (u32)count * 64 - (u32)D_800C3E8C) > D_800C3E7C * 64U) {
        actor->matrices = 0;
        return;
    }
    func_1502FD70((u8 *)actor);
    actor->matrices = D_800C3E88;
    /* Sparse byte pairs override the default joint mapping. */
    if (D_800D1C90[id][0x29]) {
        D_800C3FFA = 0;
        bzero(indices, D_800C4ED0[id]);
        pair = D_8008422C[D_800D1C90[id][0x29]];
        goto scanPairs;
scanPairs:
        if (*pair != 255) {
            do {
                indices[pair[0]] = pair[1];
                pair += 2;
            } while (*pair != 0xFFU);
        }
        mapping = indices;
    }
    func_15033FE0((u8 *)pose, slot);
    func_1502D824(NULL, (u8 *)actor, scratch);
    func_150A81D0((u8 **)&D_800C3E88, matrix, actor->animation, D_800C4BE0[id],
                  count, pose, (s32)mapping, D_800C35EA != 1 ? (s16)(actor->amplitude * actor->pitch) : 0);
    actor->result = D_8008857C;
    amount = D_80088558;
    if (amount) {
        value = D_80088554 / 32768.0f;
        if (actor->flags & 4) actor->previous -= amount * 0.03125f;
        actor->delta = value - actor->previous;
        actor->previous = value;
        if (actor->flags & 2) {
            actor->delta = actor->speed;
            actor->flags &= ~3;
        } else actor->flags |= 1;
        if (actor->options & 0x40) {
            value = amount * 0.03125f;
            value = actor->scale * value;
            value /= *(f32 *)(actor->animation + 0x18);
            value = actor->speed / value;
            *(f32 *)(actor->animation + 0x10) = value * 0.5f;
        }
    }
    D_800C3E7A += count;
}

typedef f32 PoseMatrix58F80[4][4];
typedef struct {
    u8 reserved00[4], id, reserved05[15];
    f32 x, y, z;
    u8 reserved20[0x20];
    f32 yaw;
    u8 reserved44[0x18];
    s32 joint;
    u8 reserved60[5], parent, flags, reserved67[13], visibility, reserved75[0x43];
    f32 pitch;
    u8 reservedBC[8];
    f32 roll, lift;
    s16 offset;
    u8 reservedCE[0x33], attachment, reserved102[0x4A];
    f32 scale, vertical, savedScale, savedVertical;
    u8 reserved15C[0x78];
    PoseMatrix58F80 *matrices;
    u8 reserved1D8[0xF8];
    u8 *animation;
    u8 reserved2D4[0x48];
    u8 *owner;
    u8 reserved320[12];
} PoseActor58F80;
typedef struct { PoseMatrix58F80 *matrices; u8 pad[808]; } MatrixRow58F80;
extern MatrixRow58F80 D_800CC4A4[];
extern s32 D_80082FA4;
extern u8 D_800C3E78;
extern f32 D_80096EF8, D_80096EFC;
struct127 *func_15072208(struct127 *, s32);
void func_150A9B0C(f32 [4][4], f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);

void func_1502DF38(s32 slot, s32 single) {
    PoseMatrix58F80 m;
    PoseActor58F80 *actor;
    PoseActor58F80 *parent;
    s32 i, j;
    s32 checkVisibility = 1;
    s32 best;
    s32 value;
    PoseMatrix58F80 *src;
    f32 scale, length;

    actor = (PoseActor58F80 *)&D_800CC2D0[slot];
    if (actor->scale == 0.0f) {
        length = D_80096EF8;
        actor->scale = length;
        actor->savedScale = length;
    }
    length = D_80096EFC;
    if (actor->vertical == 0.0f) {
        actor->vertical = length;
        actor->savedVertical = length;
    }
    /* Keep the owner and exitLoop labels for IDO branch layout. */
    if ((actor->flags & 0x20) == 0x20) {
        checkVisibility = 0;
        goto owner;
    }
owner:
    if (actor->owner && actor->owner[0x197]) checkVisibility = 0;
    if (D_800C3E74 & (1U << slot)) checkVisibility = 0;
    if (actor->id == 0x8A) {
        parent = (PoseActor58F80 *)func_15072208((struct127 *)actor, 0);
        if (parent && parent->owner && parent->owner[0x197]) checkVisibility = 0;
    }
    if (checkVisibility) {
        if ((actor->visibility & 15) == 15) return;
        best = 0;
        for (i = 0; i <= D_80082FA4; i++) {
            value = func_1506196C((ActorDisplay58F80 *)actor, i);
            if (best < value) best = value;
        }
        if (!best) return;
    }
    D_800C3E78 = slot;
    if (actor->parent && !(actor->attachment & 0x10)) {
        /* Parent slots are one-based. Bit 2 removes inherited axis scale. */
        value = actor->parent - 1;
        src = D_800CC4A4[value].matrices;
        if (!src) return;
        src += actor->joint;
        if (!(actor->attachment & 4)) {
            for (i = 0; i < 3; i++) {
                scale = i == 1 ? actor->vertical : actor->scale;
                j = 0;
                do {
                    m[i][j] = (*src)[i][j] * scale;
                    j++;
                } while (j < 3);
                m[i][3] = 0.0f;
                m[3][i] = (*src)[3][i];
            }
            m[3][3] = 1.0f;
        } else {
            i = 0;
            for (;;) {
                f32 z = (*src)[i][2], x = (*src)[i][0], y = (*src)[i][1];
                length = sqrtf(z*z + (x*x + y*y));
                scale = i == 1 ? actor->vertical / length : actor->scale / length;
                j = 0;
                do {
                    m[i][j] = (*src)[i][j] * scale;
                    j++;
                } while (j < 3);
                m[i][3] = 0.0f;
                m[3][i] = (*src)[3][i];
                if (++i >= 3) break;
            }
            m[3][3] = 1.0f;
            goto final;
        }
exitLoop: ;
    } else {
        func_150A9B0C(m, actor->pitch, actor->yaw, actor->roll, actor->scale, actor->vertical, actor->scale);
        if (actor->attachment & 0x10) {
            parent = (PoseActor58F80 *)&D_800CC2D0[actor->parent];
            parent--;
            src = parent->matrices;
            if (!src) {
                m[3][0] = 0; m[3][1] = 0; m[3][2] = 0;
            } else {
                src += actor->joint;
                m[3][0] = (*src)[3][0];
                m[3][1] = (*src)[3][1];
                m[3][2] = (*src)[3][2];
            }
        } else {
            parent = actor;
            m[3][0] = actor->x;
            m[3][1] = actor->y + actor->vertical * actor->lift;
            m[3][2] = actor->z;
        }
        if (parent->animation && !*(u32 *)(parent->animation + 0x28)) m[3][1] += parent->offset;
    }
final:
    if (single) {
        actor->matrices = (PoseMatrix58F80 *)D_800C3E88;
        bcopy(m, actor->matrices, 64);
        D_800C3E88 += 64;
        D_800C3E7A++;
    } else {
        func_1502DB84(m, slot);
    }
}

void func_1502E474(void) {
    if (D_800C3E7A != 0) {
        func_150A9984(D_800C3E80[D_800BE9C0], D_800C3E7A);
    }
    D_800C3E90 = 1;
}

extern u16 D_800D2340;
extern u8 D_800C3660;
extern u8 *D_800BE628;
extern PoseMatrix58F80 D_800D9C10[];
extern f32 D_80096F00;
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);
void func_1506160C(struct127 *, u8, u8, u8, u8);
s32 func_1503F904(void *, s32, s32);
void func_1502E9FC(s32, s32);

void func_1502E4C4(s32 slot) {
    PoseActor58F80 *actor;
    s32 id;
    s32 flag;
    s32 view;
    f32 radius, height, offset, nearLimit;
    s32 distance;
    s32 hidden;
    s32 mode;
    s32 mask = 1;
    s32 limit;
    s32 maximum;
    s32 oldVisibility;

    u8 *camera;
    f32 (*matrix)[4];

    actor = (PoseActor58F80 *)&D_800CC2D0[slot];

    id = actor->id;
    if (((u8 *)actor)[5] == 7) {
        actor->visibility &= ~15;
        return;
    }
    /* Start hidden in all four views. A parent supplies the entire visibility byte. */
    oldVisibility = actor->visibility;
    actor->visibility |= 15;
    if (D_800C3638 && !D_800C3656 && !func_150229E4((struct127 *)actor)) return;
    flag = ((u8 *)actor)[0x127];
    if (flag != 255 && !(D_800D2340 & (1U << flag))) return;
    if ((actor->attachment & 1) == 1 || !((u8 *)actor)[7]) return;
    if (actor->parent) {
        actor->visibility = ((PoseActor58F80 *)D_800CC2D0)[actor->parent - 1].visibility;
        return;
    }

    radius = *(u16 *)(D_800D1C90[id] + 14) * actor->scale;
    height = *(u16 *)(D_800D1C90[id] + 14) * actor->vertical;
    offset = (*(s16 *)(D_800D1C90[id] + 16) + actor->offset) * actor->vertical;
    *(f32 *)((u8 *)actor + 0x270) = radius;
    limit = *(u16 *)((u8 *)actor + 16);
    if (D_800C35EA == 1 && !D_800C3660) limit = 0;
    maximum = 0;
    if (actor->attachment & 0x80) nearLimit = 0.0f;
    else if (*(u16 *)(D_800D1C90[id] + 62) == 0) nearLimit = *(s16 *)((u8 *)actor + 0xE4);
    else if (*(u16 *)(D_800D1C90[id] + 62) == 1) nearLimit = 0.0f;
    else nearLimit = *(u16 *)(D_800D1C90[id] + 62) * actor->scale;
    /* A zero projection rejects the actor. Otherwise use absolute depth for the range checks. */
    for (view = 0; view <= D_80082FA0; mask <<= 1, view++) {
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the projection argument loads together in IDO. */
prepareViewProjection:
#endif
        camera = D_800BE628 + view * 0x180;
        matrix = D_800D9C10[view];
        hidden = 0;
        mode = (*(u8 **)(D_800DBFF0 + view * 0x9A0 + 0x3D4))[0x197] ? 100000 : limit;
        distance = func_150A6360(camera, matrix, actor->x,
                                 actor->y + offset, actor->z, radius, height, D_80096F00);
        if (!distance) hidden = 1;
        else {
            if (distance < 0) distance = -distance;
            if (maximum < distance) maximum = distance;
            if ((actor->flags & 0x80) != 0x80 && distance <= nearLimit && D_800C35EA != 1) hidden = 1;
        }
        if (!hidden) {
            if (mode && view != slot) {
                mode = mode < distance ? 8 : 9;
                func_1506160C((struct127 *)actor, mode, 0, 0, view);
            } else {
                ((u8 *)actor)[15] |= (1 << view) << 4;
                func_1506160C((struct127 *)actor, 9, 0, 0, view);
                /* The per-view bit already selects command 9. Skip its second pass. */
                mode = -1;
            }
            if ((*(u32 *)((u8 *)actor + 0xF8) & 0x800000) && mode != 8 && D_800C35EA != 1 &&
                func_1503F904(actor, view, oldVisibility)) hidden = 1;
        } else mode = 10;
        if (mode != -1) func_1506160C((struct127 *)actor, mode, 1, 0, view);
        if (!hidden) actor->visibility &= ~mask;
        if (!func_1506196C((ActorDisplay58F80 *)actor, view)) actor->visibility |= mask;

    }
    func_1502E9FC((s32)actor, maximum);
    if (*(u8 **)((u8 *)actor + 0x318) &&
        (*(s32 *)(*(u8 **)((u8 *)actor + 0x318) + 44) == 0x10000 || actor->owner[0x197]))
        actor->visibility |= 1U << slot;
    if (D_800C35EA != 1 && ((u8 *)actor)[0x2FC]) actor->visibility |= ((u8 *)actor)[0x2FC];
}

void func_1502E9FC(s32 arg0, s32 arg1) {
}

void func_1502EA0C(u8 *state, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    state[0xA4] = 4;
    state[0xA5] = 0;
    state[0xA6] = arg5;
    *(u32 *) (state + 0xA0) = ((u32)arg4 << 24) | ((u32)arg1 << 16) | ((u32)arg2 << 8) | arg3;
    state[0xA7] = 0xFF;
}

void func_1502EA50(u8 *arg0) {
    arg0[0xA4] = 5;
}

void func_1502EA60(u8 *arg0, s32 arg1) {
    arg0[0xA4] = 2;
    arg0[0xA5] = 0xFF;
    arg0[0xA6] = arg1;
}

void func_1502EA7C(u8 *arg0, s32 arg1) {
    arg0[0xA4] = 3;
    arg0[0xA5] = 0xFF;
    arg0[0xA6] = arg1;
}

/* Restart the fade-in phase without replacing an active transition's settings. */
void func_1502EA98(u8 *object, u32 red, u32 green, u32 blue, u32 alpha, s32 startOpaque, s32 step) {
    if (object[0xA4] != 6 && object[0xA4] != 7) {
        if (startOpaque) {
            object[0xA5] = 0xFF;
        } else {
            object[0xA5] = 0;
        }
        *(u32 *)(object + 0xA0) = (alpha << 24) | (red << 16) | (green << 8) | blue;
        object[0xA6] = step;
    }
    object[0xA4] = 6;
}

void func_1502EAFC(u8 *object) {
    s32 delta, phase;

    switch (object[0xA4]) {
    case 2:
    case 3:
        delta = (u32)object[0xA6] * (u32)D_800BE9E4;
        phase = object[0xA5];
        if (delta < phase) {
            object[0xA5] = (u32)phase - (u32)delta;
        } else {
            object[0xA5] = 0;
        }
        break;
    case 5:
        delta = (u32)D_800BE9E4 * 10;
        phase = object[0xA7];
        if (delta < phase) {
            object[0xA7] = (u32)phase - (u32)delta;
        } else {
            object[0xA4] = 0;
        }
        /* Fall through. */
    case 4:
        object[0xA5] += (u32)object[0xA6] * (u32)D_800BE9E4;
        break;
    case 6:
        delta = (u32)object[0xA6] * (u32)D_800BE9E4;
        phase = object[0xA5];
        if (phase < (s32)(255u - (u32)delta)) {
            object[0xA5] = (u32)phase + (u32)delta;
        } else {
            object[0xA5] = 255;
        }
        object[0xA4] = 7;
        break;
    case 7:
        delta = (u32)object[0xA6] * (u32)D_800BE9E4;
        phase = object[0xA5];
        if (delta < phase) {
            object[0xA5] = (u32)phase - (u32)delta;
        } else {
            object[0xA4] = 0;
        }
        break;
    }
}

void func_1502EC34(u8 *object, s32 *red, s32 *green, s32 *blue, s32 *opacity) {
    /* Retain retail scratch extent; these reserved words are not accessed. */
    s32 reserved0, reserved1;
    s32 high, value;
    f32 amount;

    switch (object[0xA4]) {
    case 1:
        *red = object[0xA5];
        *green = object[0xA6];
        *blue = object[0xA7];
        value = *(s32 *)(object + 0xA0);
        if ((u32)value >= 256) {
            amount = *(f32 *)value;
            amount = amount < 0.0f ? 0.0f : (amount > 255.0f ? 255.0f : amount);
            *opacity = (s32)(amount * D_80096F38);
        } else {
            *opacity = value;
        }
        break;
    case 2:
    case 3:
        *red = 0;
        *green = 0;
        *blue = 0;
        value = object[0xA5];
        *opacity = value;
        if (object[0xA4] == 3) {
            *opacity = 255 - value;
        }
        break;
    case 4:
    case 5:
        value = *(s32 *)(object + 0xA0);
        high = (value >> 24) & 255;
        *red = (value >> 16) & 255;
        *green = (*(s32 *)(object + 0xA0) >> 8) & 255;
        *blue = *(s32 *)(object + 0xA0) & 255;
        amount = cosf((u32)object[0xA5] * D_80096F3C);
        value = (s32)(high + 64.0f * ((amount + 1.0f) * 0.5f));
        *opacity = value;
        *opacity = value + (((255 - value) * (255 - object[0xA7])) >> 8);
        break;
    case 6:
    case 7:
        value = *(s32 *)(object + 0xA0);
        *red = (value >> 16) & 255;
        high = (value >> 24) & 255;
        *green = (*(s32 *)(object + 0xA0) >> 8) & 255;
        *blue = *(s32 *)(object + 0xA0) & 255;
        *opacity = 255 - ((object[0xA5] * high) >> 8);
        break;
    }
}

/* Control pairs 0/2 and 1/3 step the channel down and up. Higher values reset it. */
s32 func_1502EE8C(s32 slot, s32 channel) {
    s32 value = D_800CC33A[slot * 0x32C + channel];
    s32 result;

    if (value >= 2) {
        if (value >= 4) {
            result = 2;
        } else {
            result = value - 2;
        }
    } else {
        result = value;
    }
    return result;
}

void func_1502EEF4(s32 actorSlot) {
    u32 slot = (u32)actorSlot;
    u8 *actor;
    s32 index;
    u8 state;

    actor = (u8 *)D_800CC2D0 + slot * 0x32C;
    /* Bytes at or above ten are locked. The classifier may change either byte. */
    for (index = 0; index != 2; index++, actor++) {
        if (actor[0x6C] < 10) {
            state = func_1502EE8C(actorSlot, index);
            if (state == 0) {
                if (actor[0x6C] > 0) {
                    actor[0x6C]--;
                }
            } else if (state == 1) {
                if (actor[0x6C] < 2) {
                    actor[0x6C]++;
                }
            } else {
                actor[0x6C] = 1;
            }
        }
    }
    /* Keep the final slot lookup separate from the advanced byte cursor. */
    func_1507E3C0((u8 *)D_800CC2D0 + slot * 0x32C);
}

Gfx *func_1502F01C(Gfx *commands, s32 slot) {
    u8 *actor;
    u8 *cursor;
    u8 *pair;
    s32 index;
    u8 identity;
    u8 selected[2];
    ActorSegmentRow58F80 *rows;

    actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
    identity = actor[4];
    pair = NULL;
    cursor = actor;
    for (index = 0; index != 2; index++, cursor++) {
        if (cursor[0x6C] >= 10) {
            selected[index] = cursor[0x6C] - 10;
        } else {
            selected[index] = D_800D1C90[identity][((u32)index << 2) - index + cursor[0x6C] + 8];
            if (actor[0x6F] != 0 && pair == NULL) {
                pair = func_1507E908(actor, actor[0x6F]);
            }
            if (pair != NULL) {
                s32 pairValues[2];
                pairValues[0] = pair[0];
                pairValues[1] = pair[1];
                if (pair != NULL) {
                    if (pairValues[index] == (D_800D1C90[identity] + (u32)index * 4 - index)[10]) {
                        selected[index] = pairValues[index];
                    } else if (cursor[0x6C] == 0) {
                        selected[index] = pairValues[index];
                    }
                }
            }
        }
    }
    rows = D_800C5338[actor[4]];
    if (rows != NULL) {
        gSPSegment(commands++, 6, rows[selected[0]].address);
        gSPSegment(commands++, 7, rows[selected[1]].address);
        gSPSegment(commands++, 10, rows[actor[0x68]].address);
        gSPSegment(commands++, 11, rows[actor[0x69]].address);
    }
    return commands;
}

void func_1502F264(s32 slot) {
    typedef struct {
        u8 pad0[0x14];
        f32 x, y, z, field20;
        u8 pad24[0x18];
        f32 field3C, field40;
        u8 pad44[0x18];
        u32 joint;
        u8 pad60[5];
        u8 predecessor;
        u8 pad66[0x10];
        u16 angle76, angle78, angle7A;
        u8 pad7C[0x85];
        u8 flags;
        u8 pad102[0x7E];
        f32 boundY;
        u8 pad184[0x50];
        f32 *matrices;
        u8 pad1D8[0x154];
    } AttachmentBinding;
    AttachmentBinding *actor;
    AttachmentBinding *attached;
    u8 *source;
    u8 *target;
    f32 *matrix;
    s32 index;
    u32 flags;

    /* The predecessor is one-based. Zero leaves this actor independent. */
    actor = (AttachmentBinding *)((u8 *)D_800CC2D0 + slot * 0x32C);
    if (actor->predecessor != 0) {
        attached = (AttachmentBinding *)((u8 *)D_800CC2D0 + actor->predecessor * 0x32C - 0x32C);
        if ((actor->flags & 2) != 2) {
            matrix = attached->matrices;
            if (matrix == NULL) {
                actor->x = attached->x;
                actor->y = attached->y;
                actor->z = attached->z;
            } else {
                matrix = (f32 *)((u8 *)matrix + actor->joint * 0x40);
                actor->x = matrix[12];
                actor->y = matrix[13];
                actor->z = matrix[14];
            }
            flags = *(volatile u8 *)&actor->flags;
            actor->boundY = attached->boundY;
            actor->field20 = -4.0f;
            if ((flags & 0x20) == 0) {
                /* Retail copies this angle both before and after the float pair. */
                actor->angle76 = attached->angle76;
                flags = *(volatile u8 *)&actor->flags;
                actor->field3C = attached->field3C;
                actor->field40 = attached->field40;
                actor->angle76 = attached->angle76;
                actor->angle7A = attached->angle7A;
                actor->angle78 = attached->angle78;
            }
            if ((flags & 0x40) == 0) {
                ((volatile u8 *)actor)[7] = ((u8 *)attached)[7];
                ((volatile u8 *)actor)[8] = ((u8 *)attached)[8];
                ((volatile u8 *)actor)[9] = ((u8 *)attached)[9];
                ((volatile u8 *)actor)[10] = ((u8 *)attached)[10];
                ((volatile u8 *)actor)[15] = ((u8 *)attached)[15];
                index = 0;
                source = (u8 *)attached;
                target = (u8 *)actor;
                /* A copied byte may change the inclusive limit. */
                if (*(volatile s32 *)&D_80082FA0 >= 0) {
                    do {
                        ((volatile u8 *)target)[11] = source[11];
                        index++;
                        source++;
                        target++;
                    } while (*(volatile s32 *)&D_80082FA0 >= index);
                }
            }
        }
    }
}

typedef struct ActorAttachment58F80 {
    s32 active;
    u8 pad4[0x10];
    f32 x, y, z;
    u8 pad20[0x160];
    f32 boundY;
    u8 pad184[0x1A];
    u16 joint;
    u8 pad1A0[0xD4];
    u8 reference;
    u8 pad275[0xB7];
} ActorAttachment58F80;

typedef struct ActorVertex58F80 {
    s16 x, y, z;
    u8 pad6[10];
} ActorVertex58F80;

typedef struct ActorRange58F80 {
    u32 start, count, matrix;
} ActorRange58F80;

extern u32 *D_800C6070[];
extern u8 *D_800D19A0[];
extern u16 D_800C5EF8[];
extern ActorRange58F80 *D_800C5C08[];
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1502F490(ActorCopy58F80 *, f32 *, f32 *, f32 *, s32);

void func_1502F3C8(void) {
    f32 y, boundY;
    s32 slot = 0;
    ActorAttachment58F80 *end = (ActorAttachment58F80 *)D_800D121C;
    ActorAttachment58F80 *actor;

    /* Scan slots 0 through 24. The reserved last slot can still be a reference. */
    do {
        actor = &((ActorAttachment58F80 *)D_800CC2D0)[slot];
        if (actor->active != 0 && actor->reference != 0) {
            actor->y = actor->boundY;
            func_1502F490((ActorCopy58F80 *)(((ActorAttachment58F80 *)D_800CC2D0) + actor->reference - 1),
                         &actor->x, &actor->y, &actor->z, actor->joint);
            /* The transform may update the bound as well as the coordinates. */
            y = actor->y;
            boundY = actor->boundY;
            if (y < boundY) {
                actor->y = actor->boundY;
            } else {
                actor->boundY = y;
            }
        }
        slot++;
    } while (end != &((ActorAttachment58F80 *)D_800CC2D0)[slot]);
}

/* Carry a point between two poses using the joint triangle in the XZ plane. */
void func_1502F490(ActorCopy58F80 *actor, f32 *x, f32 *y, f32 *z, s32 joint) {
    f32 offset[3];
    f32 mappedOffset[3];
    u32 matrixIndices[3];
    s32 actorId;
    s32 i;
    u32 resolvedMask;
    s32 j;
    u8 *matrixBase;
    ActorVertex58F80 *vertices[3];
    f32 points[6][3];
    f32 edgeA[2][3];
    f32 edgeB[2][3];
    u8 *vertexBase;
    f32 weightA;
    f32 weightB;

    /* Resolve the three vertex offsets for this joint. */
    actorId = actor->id;
    if (D_800C6070[actorId] == NULL) {
        return;
    }
    vertexBase = D_800D19A0[actorId];
    joint *= 3;
    for (i = 0; i != 3; i++) {
        vertices[i] = (ActorVertex58F80 *)(vertexBase + D_800C6070[actorId][joint + i]);
    }

    /* Use the first matching range for each vertex. */
    i = 0;
    resolvedMask = 0;
    for (; resolvedMask != 7; i++) {
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep IDO's vertex counter reset inside each range scan. */
scanJointRange:
#endif
        j = 0;
        if (i == D_800C5EF8[actorId]) {
            return;
        }
        do {
            if ((resolvedMask & (1u << j)) == 0) {
                if ((u32)vertices[j] >= D_800C5C08[actorId][i].start &&
                    (u32)vertices[j] < D_800C5C08[actorId][i].start + (D_800C5C08[actorId][i].count << 4)) {
                    matrixIndices[j] = D_800C5C08[actorId][i].matrix;
                    resolvedMask = (1u << j) | resolvedMask;
                }
            }
        } while (++j < 3);
    }
    if (actor->buffer == NULL || actor->source == NULL) {
        return;
    }

    /* Transform the same triangle in both poses. */
    matrixBase = actor->buffer;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            matrixBase = actor->source;
        }
        for (j = 0; j < 3; j++) {
            func_150A7960((f32 *)(matrixBase + (matrixIndices[j] << 6)),
                         (f32)vertices[j]->x, (f32)vertices[j]->y, (f32)vertices[j]->z,
                         &points[i * 3 + j][0], &points[i * 3 + j][1], &points[i * 3 + j][2]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j != 3; j++) {
            edgeA[i][j] = points[i * 3 + 1][j] - points[i * 3][j];
            edgeB[i][j] = points[i * 3 + 2][j] - points[i * 3][j];
        }
    }

    /* Solve in XZ. The two weights are bounded independently. */
    offset[0] = *x - points[0][0];
    offset[1] = *y - points[0][1];
    offset[2] = *z - points[0][2];
    weightA = edgeA[0][0] * edgeB[0][2] - edgeA[0][2] * edgeB[0][0];
    if (weightA != 0.0f) {
        weightA = (offset[0] * edgeB[0][2] - offset[2] * edgeB[0][0]) / weightA;
    } else {
        weightA = -100.0f;
    }
    if (weightA < 0.0f || 1.0f < weightA) {
        return;
    }
    if (edgeB[0][2] != 0.0f) {
        weightB = (offset[2] - weightA * edgeA[0][2]) / edgeB[0][2];
    } else {
        weightB = -100.0f;
    }
    if (weightB < 0.0f || 1.0f < weightB) {
        return;
    }
    for (i = 0; i != 3; i++) {
        mappedOffset[i] = weightA * edgeA[1][i] + edgeB[1][i] * weightB;
    }
    offset[1] = weightA * edgeA[0][1] + edgeB[0][1] * weightB;
    *x += ((mappedOffset[0] + points[3][0]) - offset[0]) - points[0][0];
    *y += ((mappedOffset[1] + points[3][1]) - offset[1]) - points[0][1];
    *z += ((mappedOffset[2] + points[3][2]) - offset[2]) - points[0][2];
}

s32 allocate_memory(s32, s32, s32, s32);

void func_1502F948(ActorCopy58F80 *actor) {
    s32 id;

    if ((actor->flags & 0x4000) != 0 && actor->copyState != 0 && actor->source != NULL) {
        id = actor->id;
        if (actor->buffer == NULL) {
            actor->buffer = (void *)allocate_memory(D_800C4ED0[id] << 6, 1, 1, 2);
            if (actor->buffer == NULL) {
                return;
            }
        }
        bcopy(actor->source, actor->buffer, D_800C4ED0[id] << 6);
    }
}

Gfx *func_150C3160(Gfx *, u8 *);

Gfx *func_1502F9FC(Gfx *commands, s32 slot) {
    u8 *actor;
    s16 *coordinates;
    u8 *record;
    s32 kind, selected, part;
    u16 left, top, right, bottom;

    actor = (u8 *)D_800CC2D0 + (u32)slot * 0x32C;
    kind = actor[4];
    if (kind == 0x89 || kind == 0xBA) {
        return func_150C3160(commands, actor);
    }
    if (kind == 0) {
        selected = 14;
    } else if (kind == 0x96) {
        selected = 7;
    } else if (kind == 0x28) {
        selected = 4;
    } else if (kind == 1 || kind == 2 || kind == 3 || kind == 4) {
        selected = 5;
    } else {
        selected = 0;
    }
    if (D_800C5338[kind] != NULL) {
        coordinates = (s16 *)D_800CC2D0 + (u32)slot * 0x196;
        for (part = 0; part != 2; part++, coordinates++) {
            record = (u8 *)D_800C5338[kind] + selected * 12;
            left = coordinates[0x13D];
            top = coordinates[0x13F];
            right = *(u16 *)(record + 8);
            bottom = *(u16 *)(record + 10);
            left += 2;
            top += 2;
            right = right * 4 - 2;
            bottom = bottom * 4 - 2;
            gDPSetTileSize(commands++, 5 - part, left, top, right, bottom);
        }
    }
    return commands;
}

extern u32 D_800D1588[];
extern u16 D_800C5A90[];
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
void func_1507EABC(u8 *);

void func_1502FBE8(u8 *actor) {
    s32 index;
    u32 resource;
    s32 animation;

    if (actor[0x1C9] != 0) {
        resource = D_800D1588[actor[4]];
        /* Request 255 resets the selector. Other requests are one-based. */
        if (actor[0x1C9] == 255) {
            actor[0x1C9] = 0;
            index = 0;
        } else {
            index = actor[0x1C9] - 1;
            if (index >= actor[0x2C9] || index == actor[0x1C8]) {
                return;
            }
        }
        animation = (*(u8 **)(actor + 0x2C4))[index];
        func_150837D4((s32)((u32)actor - (u32)D_800CC2D0) / 0x32C, animation, 0);
        actor[0x1C8] = index;
        if (D_800C35EA == 1) {
            D_800C3638 = 0;
        }
        if (resource != D_800D1588[animation]) {
            if (*(u16 *)(actor + 0x84) >= D_800C5A90[animation]) {
                *(u16 *)(actor + 0x84) = 0xFFFF;
                func_1505E650(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            } else {
                /* Save the valid frame before invalidating the actor field. */
                s32 frame = *(u16 *)(actor + 0x84);
                *(u16 *)(actor + 0x84) = 0xFFFF;
                func_1505E650(actor, frame, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            }
        }
        if (D_800C35EA == 1) {
            D_800C3638 = 1;
        }
        func_1507EABC(actor);
    }
}

/* The mode 0x1D override runs before the actor slot timer sentinel check. */
void func_1502FD70(u8 *actor) {
    u8 index = actor[4];
    u8 *state;
    u8 *object;
    s32 sentinel;
    s32 scaled;

    if ((D_80038080 == 0) && (D_800BE9F0 == 0x1D)) {
        D_800D2040[index] = 2;
        return;
    }

    state = &D_800D2040[index];
    sentinel = 0xFF;
    if (*state != sentinel) {
        object = *(u8 **)(actor + 0x144);
        if (object == NULL) {
            scaled = 3;
        } else {
            s32 duration = object[0x2E];

            /* Testing the field directly preserves the retail register allocation. */
            if (object[0x2E] == sentinel) {
                return;
            }
            if (duration == 0) {
                scaled = 3;
            } else {
                scaled = duration * 30;
                if (*state < scaled) {
                    *state = scaled;
                    return;
                }
                return;
            }
        }
        *state = scaled;
    }
}
