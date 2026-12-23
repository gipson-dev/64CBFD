#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void func_15143134(f32 *, f32 *, u8 *);

/* Generated placeholder declarations. */

void func_1507D1D8(struct127 *actor);
void func_1507DFE4();
s32 func_1507E114(s32 *unusedSelection);
/* End generated placeholder declarations. */

void func_1507C8E0(struct127 *arg0, s32 arg1) {
    arg0->unk31C->unk120 = (u8)2;
    arg0->unk31C->unk124 = arg1;
}

void func_1507CD0C(struct127 *);
void func_1507D4F8(s32);
void func_1507E1D0(struct127 *, f32 *, f32 *, f32 *);
void func_1517EE40(s32, s32, s32, s32, s8, s32);
s32 func_1517EFAC(s32);
void func_1517F814(s32, f32, f32, f32, s32);

/* Advance actor transitions and track the fade origin for each player view. */
void func_1507C8FC(void) {
    s32 i;
    f32 x, y, z;

    if (D_800BEAC0) return;
    for (i = 0; i < D_8008FD8C; i++) {
        if (!D_800CC2D0[i].unk31C) continue;
        if (D_800CC2D0[i].unk31C->unk120 == 0) {
            (*(s16 *)&D_800CC2D0[i].unk31C->pad126) = 0;
            continue;
        }
        if (D_800CC2D0[i].unk31C->unk120 == 1) continue;
        if (i <= D_80082FA0) {
            if (D_800BE616 && (D_800D18A2 & (1 << i))) {
                D_800CC2D0[i].unk31C->unk120 = 2;
                D_800CC2D0[i].unk31C->unk124 = 60;
            }
            if (D_800CC2D0[i].unk31C->unk120 == 11) {
                func_1517EE40(0, 0, 0, 15, 1, i);
                D_800CC2D0[i].unk31C->unk120 = 12;
                continue;
            }
            if (D_800CC2D0[i].unk31C->unk120 == 12) {
                if (func_1517EFAC(i)) func_1507D4F8(i);
                continue;
            }
            if (D_800CC2D0[i].unk31C->unk120 == 2) {
                if (D_800CC2D0[i].unk31C->unk124 > 0) {
                    D_800CC2D0[i].unk31C->unk124 -= D_800BE9E4;
                } else {
                    func_1507CD0C(&D_800CC2D0[i]);
                }
            } else if (D_800CC2D0[i].unk31C->unk120 == 7) {
                if (D_800CC2D0[i].unk31C->unk124 > 0) {
                    D_800CC2D0[i].unk31C->unk124 -= D_800BE9E4;
                } else {
                    D_800CC2D0[i].unk31C->unk120 = 8;
                    func_1506160C(&D_800CC2D0[i], 2, 0, 60, 0);
                }
            }
            (*(s16 *)&D_800CC2D0[i].unk31C->pad126) += D_800BE9E4;
            if ((D_800BE710[i] & 0x8000) || (D_800BE616 && !D_800CC2D0[i].unk31C->unk84) ||
                func_150859AC(i, 3) < 2 ||
                (D_800CC2D0[i].unk31C->unk84 == 1 && (*(s16 *)&D_800CC2D0[i].unk31C->pad126) > 180)) {
                D_800CC2D0[i].unk31C->unk122 = 1;
            }
            if (D_8008FDBC & 0x80) D_800CC2D0[i].unk31C->unk122 = 0;
            func_1507E1D0(&D_800CC2D0[i], &x, &y, &z);
            func_1517F814(0, x, y, z, i);
            if (D_800CC2D0[i].unk31C->unk122 && D_800CC2D0[i].unk31C->unk120 == 5)
                D_800CC2D0[i].unk31C->unk120 = 6;
            if (D_800CC2D0[i].unk31C->unk120 == 9) func_1507D4F8(i);
        } else {
            if (D_800CC2D0[i].unk31C->unk120 == 11) {
                func_1507D4F8(i);
                continue;
            }
            if (D_800CC2D0[i].unk31C->unk120 == 2) {
                if (D_800CC2D0[i].unk31C->unk124 > 0)
                    D_800CC2D0[i].unk31C->unk124 -= D_800BE9E4;
                else
                    D_800CC2D0[i].unk31C->unk120 = 7;
            } else {
                (*(s16 *)&D_800CC2D0[i].unk31C->pad126) += D_800BE9E4;
                if (((u8 *)&D_800CC2D0[i])[7] == 255 && (*(s16 *)&D_800CC2D0[i].unk31C->pad126) > 160)
                    func_1506160C(&D_800CC2D0[i], 2, 0, 60, 0);
                if ((*(s16 *)&D_800CC2D0[i].unk31C->pad126) > 180 && D_800CC2D0[i].unk31C->unk120 != 10)
                    func_1507D4F8(i);
            }
        }
    }
    D_8008FDBC &= ~0x80;
}

void func_1507CD0C(struct127 *arg0) {
    s32 temp_lo = ((s32)arg0 - (s32)&D_800CC2D0) / (s32)sizeof(struct127);

    arg0->unk31C->unk120 = 3;

    if (temp_lo <= D_80082FA0) {
        func_15181D70(temp_lo);
    }
}

extern u8 D_800CC40F[];


extern s16 D_800E0AD0[];
extern u8 D_800D18A9;
extern f32 D_8009B6D4, D_8009B6D8;
void func_15169040(s32, u8);
void func_1504BAF0(struct127 *);
void *func_150E7994(s16, f32, u8, s32);

/* Start the actor's death transition. Only reason 9 can supersede a pending one. */
void func_1507CD64(struct127 *actor, s32 reason) {
    s32 animation;
    s32 option;
    s32 replacing;
    s32 transition;
    s32 index;
    struct {
        struct127 *actor;
        u8 identity;
    } event;
    struct127 *previous;

    if (actor->unk31C == NULL) return;
    index = actor - D_800CC2D0;
    if (index >= D_8008FD8C) return;
    if (actor->unk31C->unk120) {
        if (reason == 9 && reason != actor->unk31C->unk121) replacing = 1;
        else return;
    } else replacing = 0;
    actor->unk31C->unk121 = reason;
    if (D_800BE616 && !replacing) {
        if (index < 16) D_800E0AD0[index]++;
        if ((D_8008FDBC & 0x20) && !*(u8 *)&actor->pad128) {
            func_15085710(1, 10, 1);
        }
    }
    event.actor = actor;
    event.identity = actor->unique_id;
    func_15169040((s32)&event, 3);
    /* These cases follow the retail jump table's target order. */
    animation = -1;
    option = 0;
    transition = 0;
    D_800D18A9 = 0;
    if (*((u8 *)actor->unk31C + 0x1AC)) D_800D18A9 = 2;

    switch (reason) {
        case 11: animation = 0x2D4; break;
        case 12: animation = 0x2D6; break;
        case 0: animation = 0x58; break;
        case 1: animation = 0x13; option = 1; break;
        case 2: animation = 7; option = 1; break;
        case 3: animation = 0x28; D_800D18A9 = 1; break;
        case 4: animation = 0x24; transition = 1; D_800D18A9 = 1; break;
        case 5: animation = 0x24; transition = 1; D_800D18A9 = 3; break;
        case 6:
            if (actor->interaction_state == 1 || actor->interaction_state == 21 ||
                actor->unk5 == 3 || actor->unk65) {
                animation = 0x170;
            }
            transition = 1;
            break;
        case 7: animation = 0x16F; break;
        case 8: animation = 0x170; transition = 1; D_800D18A9 = 3; break;
        case 15: animation = 0x170; transition = 3; D_800D18A9 = 3; break;
        case 9: transition = 2; break;
        case 10: animation = 0x2F; D_800D18A9 = 3; break;
        case 14: animation = 0x1E; transition = 1; break;
        case 13: animation = 0x2D8; transition = 1; break;
        case 16: animation = 0xF6; transition = 1; break;
    }
    if (animation != -1) {
        func_1505E650(actor, animation, 1.0f, 3.0f, 0.0f, 0.0f, option);
    }
    actor->health = 0;
    actor->immune = 255;
    actor->stunned = 255;
    actor->disable_run = 255;
    actor->unkF8 |= 0x200;
    actor->unkE4 = 0;
    actor->unkE6 = 0;
    actor->xz_velocity = 0.0f;
    *(s16 *)&actor->unk31C->pad45[1] = 0;
    /* Cleanup uses the current player pointer, even for another actor. */
    if (actor->unk13C) {
        previous = D_800D154C;
        D_800D154C = actor;
        func_1504BAF0(actor);
        D_800D154C = previous;
    }
    if (transition == 0 || transition == 3) actor->unk31C->unk120 = 1;
    else func_1507C8E0(actor, 0);
    if (transition == 2) actor->unk31C->unk120 = 11;
    else if (transition == 3) func_1507D4F8(index);
    if (index == 0 && D_800BE9F0 == 4) {
        u32 choice = func_150ADA20();
        func_150E7994(choice % 3U + 4, func_150ADA68() * D_8009B6D4 + D_8009B6D8, 255, 0);
    }
}

/* Submit command 3 using the selected actor's byte selector and four payload words. */
void func_1507D158(s32 actorIndex, s32 value0, s32 value1, s32 value2, s32 value3) {
    u8 selector = D_800CC40F[actorIndex * 812];
    func_1509BFB0(3, selector | 0x2000, value0, value1, value2, value3);
}

extern s16 D_800BE9F2;
s32 func_15082A44(u8 *, s32, s32, s32, s32);
void func_150054C4(struct108 *, u32, s16, s32);
void func_15181DC8(s32);
void func_15085430(struct127 *, s32, s32);
void func_15088D58(u8 *);

/* The respawn state continues past the shared struct126 prefix. */
typedef struct {
    struct126 base;
    u8 reserved1AC[3];
    s8 field1AF, field1B0;
    u8 immunity;
} RespawnState;

typedef struct {
    u8 pad[4], identity, rest[43];
} RespawnRecord;

/* Preserve player fields across actor setup, which can replace unk31C. */
void func_1507D1D8(struct127 *actor) {
    s32 index;
    s32 saved1AA;
    s8 mode;
    s8 field1B0;
    s8 field328;
    s8 field1AF;
    s32 selection;
    s32 status;

    saved1AA = actor->unk31C->unk1AA;
    field1B0 = ((RespawnState *)actor->unk31C)->field1B0;
    field328 = *(s8 *)actor->pad328;
    field1AF = ((RespawnState *)actor->unk31C)->field1AF;
    mode = D_800BE616 ? actor->unk31C->pad11B : -1;
    /* Only status values 17 through 32 participate in the identity reroll. */
    if (D_800BE9F0 == 0x2B) {
        index = actor - D_800CC2D0;
        status = func_150859AC(index, 1);
        if (status >= 17 && status < 33) {
            selection = (func_150ADA20() & 15) + 17;
            func_15085710(index, 0, selection);
            if (selection < 29) {
                ((RespawnRecord *)D_800D20FC)[index].identity = 0x9C;
            } else {
                ((RespawnRecord *)D_800D20FC)[index].identity = 0x9D;
            }
        }
    }
    index = actor - D_800CC2D0;
    func_15060F28(actor, 0);
    D_800D18A8 = 1;
    func_15082A44(index * sizeof(RespawnRecord) + (u8 *)D_800D20FC, index, 0, 0, 0);
    ((RespawnState *)actor->unk31C)->field1B0 = field1B0;
    ((RespawnState *)actor->unk31C)->field1AF = field1AF;
    actor->pad328[0] = field328;
    /* Only local players have a view to rebuild and fade in. */
    if (index <= D_80082FA0) {
        func_150054C4(&D_800DBFF0[index], index, D_800BE9F2, mode);
        func_15181DC8(index);
        func_1517EE40(0, 0, 0, 0, 1, index);
        func_1517EE40(0, 0, 0, 30, 0, index);
    } else {
        func_15085430(actor, mode, 0);
    }
    D_800D18A8 = 0;
    actor->unk31C->unk120 = 0;
    actor->unk31C->unk122 = 0;
    actor->unk31C->unk124 = 0;
    actor->unk31C->unk1AA = saved1AA;
    actor->health = D_8008726C;
    actor->unk22C |= 0x100;
    actor->unk31C->unk75 = 0;
    actor->unk20F = 255;
    actor->pad210 = 255;
    actor->unk211 = 255;
    actor->unk232 = 1;
    actor->unk218 = NULL;
    actor->unk31C->pad11B = mode;
    if (D_800BE616) {
        ((RespawnState *)actor->unk31C)->immunity = actor->immune = 150;
        if (D_800BE9F0 == 0x33) {
            func_1507D158(index, 120, 0, 0, 0);
            func_15088D58((u8 *)actor);
        }
    }
}

void func_1509C3A0(void);
void func_1501C730(s32, s32, s32, s32, s32);

/* Resolve the player's status and update the actor or request a transition. */
void func_1507D4F8(s32 index) {
    struct126 *state;
    struct127 *actor;

    /* Status helpers take a signed halfword. Actor addressing uses the full index. */
    if (!(D_8008FDBC & 1)) {
        func_15085710(index, 4, 1);
    }
    if (func_150859AC(index, 3)) {
        func_15085710(index, 5, D_8008726C);
        actor = &D_800CC2D0[index];
        actor->unkB2 = 0;
        if (D_800BE616) {
            if (*(s8 *)&D_800E0C20 == 0) {
                func_1507D1D8(actor);
                return;
            }
            actor->unk31C->unk120 = 10;
        } else {
            D_800D18A8 = 1;
            if (!(D_800D2E4C->unk19 & 4) && D_8008FDA8 >= 0) {
                func_1501C730(1, 0x22, 0, 0, 0);
                return;
            }
            func_1501C730(2, (s8)D_800BE3DF, D_800BE3E0, 0, 0);
        }
        return;
    }

    if (!D_800BE616) {
        D_800D2E43 = 1;
        func_1509C3A0();
        D_800D18A8 = 1;
        func_15085710(index, 5, D_8008726C);
        func_15085710(index, 2, D_80087260);
        func_1501C730(1, 0x18, 0, 0, 0);
    } else {
        D_800D18A0 |= 1U << index;
    }
    actor = &D_800CC2D0[index];
    state = actor->unk31C;
    if (!state->unk84) {
        /* Retail commits the byte decrement before reloading the actor state. */
        *(volatile s8 *)&D_8008FD94 = *(s8 *)&D_8008FD94 - 1;
        state = ((volatile struct127 *)actor)->unk31C;
    }
    state->unk120 = 10;
    D_800BE618--;
}


void func_150B0348(u8 *, u8, s32);
void func_150BFFE0(u8 *);
void func_150D85AC(u8 *);
void func_150F1D10(struct127 *, u8, s32);
void func_151C9740(u32, u8, s32);
void func_151CFA4C(struct127 *, u8, s32);
void func_150BE494(struct127 *, u8, s32);
void func_1507DB44(s32, s32);
void func_150AEB9C(u8 *);
void func_151BA518(struct127 *, u8, s32);
u8 *func_151149AC(u8);
struct127 *func_1507515C(struct127 *);
void func_15136C3C(u8 *, u8, u8, u8, u8, u8, u8, s32);
void func_150B7B40(u8 *, u8, s32);
s32 func_150BC488(u8 *);
s32 func_150BBB5C(u8 *);
void func_151A6C90(u8 *, u8, s32);
void func_150E0870(u8 *, u8, s32);
void func_151D22B0(struct127 *, u8, s32);

typedef struct {
    f32 components[3];
    u8 reserved0C[4];
    s16 position[3];
    u8 reserved16[0x58];
    u8 field6E;
    u8 reserved6F[13];
    s32 field7C, field80, field84;
    u8 reserved88[2];
    u8 field8A;
} ActorImpactEffect;

/* Dispatch the actor-specific response to flag 4 in func_15053430. */
s32 func_1507D754(struct127 *actor) {
    ActorImpactEffect *effect;
    struct127 *other;

    switch (actor->id) {
        case 127: func_150B0348((u8 *)actor, 255, 1); break;
        case 16:
        case 56:
        case 145: func_150BFFE0((u8 *)actor); break;
        case 58:
        case 61: func_150D85AC((u8 *)actor); break;
        case 74: func_150F1D10(actor, 255, 1); break;
        case 71: func_151C9740((u32)actor, 255, 1); break;
        case 37:
            if (actor->unk2EC || D_800BE9F0 == 6 || D_800BE9F0 == 0x3B) {
                func_151CFA4C(actor, 255, 1);
            }
            return 0;
        case 121: func_150BE494(actor, 255, 1); break;
        case 5:
        case 173:
        case 174:
        case 175:
            actor->pad328[0] = 0;
            func_1507DB44((s32)actor, 0);
            func_150AEB9C((u8 *)actor);
            return 1;
        case 83:
            if (D_800BE616) {
                func_1507CD64(actor, 10);
                return 2;
            }
            break;
        case 144:
            if (D_800BE616 && D_800BE9F0 == 0x33) {
                func_1507CD64(actor, 8);
                return 2;
            }
            break;
        case 40:
        case 119:
            effect = NULL;
            func_151BA518(actor, 255, 1);
            func_15145A50(actor);
            if (D_800BE616) {
                func_1507CD64(actor, 6);
                effect = (ActorImpactEffect *)func_151149AC(actor->unk127 + 11);
            } else {
                if (D_800BE9F0 == 0x23) effect = (ActorImpactEffect *)func_151149AC(1);
                other = func_1507515C(actor);
                if (other && D_800C35EA != 1) {
                    func_15136C3C((u8 *)other, 1, 1, 1, 1, 0, 255, 1);
                }
            }
            /* The effect stores truncated coordinates and three float components. */
            if (effect) {
                effect->field6E = 0;
                effect->position[0] = actor->x_position;
                effect->position[1] = actor->y_position;
                effect->position[2] = actor->z_position;
                effect->components[0] = actor->unkB8;
                effect->components[1] = actor->unk40;
                effect->components[2] = actor->unkC4;
                effect->field8A = 255;
                effect->field7C = 0;
                effect->field80 = 0;
                effect->field84 = 0;
            }
            if (D_800BE616) return 2;
            break;
        case 13: func_150B7B40((u8 *)actor, 255, 1); break;
        case 32:
            if (actor->y_velocity < -20.0f) func_150BC488((u8 *)actor);
            else func_150BBB5C((u8 *)actor);
            break;
        case 79:
        case 131: func_151A6C90((u8 *)actor, 255, 1); break;
        case 52: func_150E0870((u8 *)actor, 255, 1); break;
        case 68: func_151D22B0(actor, 255, 1); break;
    }
    return 0;
}

/* The retail slot ends with two unreferenced jr ra / nop pairs after the epilogue. */

void func_1507DB44(s32 arg0, s32 arg1) {
    func_1503DE70(arg0, arg1, -1);
}

void func_1507DB64(void) {
}

typedef struct {
    u8 retained00[0x24];
    f32 top, bottom, left, right;
    u8 retained34[0x14C];
} PlayerOverlayView;

extern Gfx D_80086B80[];
extern u8 D_D0F[];
u32 func_1510D0EC(s32, s32 *, s32, s32);
void func_1517EE40(s32, s32, s32, s32, s8, s32);

/* Scale a square texture about the view center until this player's fade ends. */
Gfx *func_1507DB6C(Gfx *commands, s32 player) {
    u32 texture;
    u8 *sizes = (u8 *)&D_800D18A4;
    PlayerOverlayView *view;
    s32 x, y;
    s32 left, top;
    s32 radius;
    s32 step;

    gSPDisplayList(commands++, D_80086B80);
    texture = func_1510D0EC((s32)D_D0F, NULL, 3, 0);
    gDPLoadTextureBlockS(commands++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32,
                         0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    gDPSetOtherMode(commands++, 0x2C3F, 0x0F0A4004);

    if (D_800D18A2 & (1 << player)) {
        if (sizes[player] >= 4) {
            sizes[player] -= 4;
        } else {
            D_800D18A2 &= ~(1 << player);
            func_15181DC8(player);
            func_1517EE40(0, 0, 0, 120, 0, player);
            return commands;
        }
    } else {
        sizes[player] += 4;
        if (sizes[player] > 60) {
            sizes[player] = 60;
        }
    }

    radius = sizes[player] + 4;
    view = &((PlayerOverlayView *)D_800BE628)[player];
    x = (s32)(view->right + view->left) * 2;
    y = (s32)(view->bottom + view->top) * 2;
    left = x - radius;
    x += radius;
    top = y - radius;
    y += radius;
    step = 0x20000 / (x - left);
    gSPTextureRectangle(commands++, left, top, x, y,
                        G_TX_RENDERTILE, 0, 0, step, step);
    return commands;
}

void func_1507DE4C(struct127 *arg0) {

    if (arg0->interaction_state == 1) {
        func_150836CC(arg0, 0x44);
        func_150836CC(arg0, 0x23);
        arg0->unk9C |= 0xF000;
        func_150836CC(arg0, 0x44);
        func_150836CC(arg0, 0x23);
        return;
    }

    switch(arg0->id) {
        case 0x9F:
        case 0xa0:
            arg0->unk9C |= 0xF000;
            break;
        case 0x5A:
        case 0x74:
        case 0x7A:
            arg0->unk9C |= 0xFF8;
            break;
    }
}


/* Apply the selected actor mode's flag masks, preserving all other fields. */
void func_1507DF10(struct127 *actor, s32 mode) {
    switch (mode) {
        case 9:
            actor->unk94 |= 0x20;
            actor->unk9C |= 0x78;
            actor->unk2E4 = 1;
            break;
        case 8:
            actor->unk94 |= 0x40;
            actor->unk94 &= ~0x200;
            actor->unk9C |= 0xF00;
            actor->unk2E4 = 2;
            break;
        case 6:
        case 7:
            actor->unk94 |= 0xE;
            actor->unk94 &= ~0x410;
            actor->unk9C |= 0xEE0000;
            actor->unk2E4 = 4;
            break;
        case 4:
        case 5:
            actor->unk94 |= 0x80;
            actor->unk94 &= ~0x500;
            actor->unk2E4 = 8;
            break;
    }
}
/* Spawn-based scene transition. */
s32 func_15084D70(s32, s32, s32, s16 *, f32 *, u8 *, u8 *, s32 *, s32 *, s32, s32 *);
void func_15022190(s16, s16, s16, f32);
void func_1501D348(s32, s32, s32, s32, s32);
/* Start the requested scene transition using the selected spawn record. */
void func_1507DFE4(s32 selection, volatile s32 unused) {
    s32 saved;
    s16 position[3];
    f32 rotation[3];
    u8 firstByte, secondByte;
    s32 signedTag, flags;
    f32 angle;
    s32 sequence, result;
    if (D_800C35EA == 1) return;
    func_15084D70(0, selection, 1, position, rotation, &firstByte, &secondByte,
                  &flags, &signedTag, 1, &result);
    angle = (secondByte - 64) * 1.40625f + 180.0f;
    if (result == 0) sequence = 1;
    else if (result == 1) sequence = 3;
    else return;
    func_15022190(position[0], position[1], position[2], angle);
    saved = D_800BE9F0;
    D_800BE9F0 = 0x25;
    D_800C3671 = 1;
    func_1501D348(0x25, sequence, 0, 0, 0);
    D_800C3670 = 1;
    D_800BE9F0 = saved;
}
#include "variables.h"

s32 func_15084D70(s32, s32, s32, s16 *, f32 *, u8 *, u8 *, s32 *, s32 *, s32, s32 *);

/* Query the pending spawn result while preserving the legacy context word and signed byte. */
s32 func_1507E114(s32 *unusedSelection) {
    s32 result;
    s16 position[3];
    f32 rotation[3];
    s32 flags;
    u8 firstByte;
    u8 secondByte;
    s32 signedTag;

    if (!D_800D18A8) {
        return 0;
    }
    if (((s32)D_800BE9F4 == 0x22) || ((s32)D_800BE9F4 == 0x18)) {
        return 0;
    }
    D_800BE9F4 = (u16 *)(s32)(s8)D_800BE3DF;
    func_15084D70(0, D_800BE3E0, 1, position, rotation, &firstByte, &secondByte,
                  &flags, &signedTag, 1, &result);
    return result + 1;
}
/* Query the actor's transformed vertical offset, or its live world position. */
void func_1507E1D0(struct127 *actor, f32 *x, f32 *y, f32 *z) {
    u8 *matrix;

    if (actor->unk1D4 != NULL) {
        struct17 offset;
        struct17 position;
        offset.unk0 = 0.0f;
        offset.unk4 = actor->y_scale * 30.0f;
        offset.unk8 = 0.0f;
        matrix = (u8 *)actor->unk1D4;
        if (actor->interaction_state == 1) {
            matrix += 0x300;
        } else if (actor->interaction_state == 30) {
            matrix += 0xC0;
        }
        func_15143134((f32 *)&offset, (f32 *)&position, matrix);
        *x = position.unk0;
        *y = position.unk4;
        *z = position.unk8;
    } else {
        *x = actor->x_position;
        *y = actor->y_position;
        *z = actor->z_position;
    }
}
