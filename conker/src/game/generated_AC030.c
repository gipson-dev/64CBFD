#include <ultra64.h>

/* Retail C recoveries and remaining placeholders for asm/AC030.s. */

extern u8 D_800B85A4[];
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

void func_1507EEB8(u8 arg0, u8 *arg1);
extern u8 *D_800D154C;
extern u8 *D_80086BA0[];
extern u8 *D_80086C24[];
extern u8 D_8009BBF0[];
extern s32 D_800BE9F0;
extern s32 D_800BE9E4;
extern u8 D_800C35EA;
void func_1507FF94(u8 *);

s32 func_150ADA20(void);

void func_1507EB80(u8 *arg0, s32 *arg1, u8 arg2) {
    if (*arg1 + 1 < 0x28) {
        arg0[*arg1] = arg2;
        *arg1 = *arg1 + 1;
    }
}

void func_1507EBB8(u8 *arg0, s32 *arg1, s32 arg2) {
    u8 *source = D_80086C24[arg2];
    s32 length = D_8009BBF0[arg2];

    if (*arg1 + length < 0x28) {
        bcopy(source, arg0 + *arg1, length);
        *arg1 += length;
    }
}

/* Append unique input bytes that are not among the five excluded keys.
 * If none survive, copy the last max(1, matching_keys / 2) nonzero matching
 * keys in reverse order. Only this keyed fallback returns 1; the single
 * zero-byte default and the ordinary filtered result both return 0. */
s32 func_1507EC38(u8 *input, s32 input_count, u8 *output,
                  s32 *output_count, u8 *keys) {
    s32 index;
    s32 scan;
    s32 found;
    s32 fallback_count;
    s32 result = 0;
    u8 fallback[5];
    s32 copy_count;

    *output_count = 0;
    for (index = 0; index < input_count; index++) {
        found = 0;
        for (scan = 0; scan < *output_count; scan++) {
            if (output[scan] == input[index]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            for (scan = 0; scan != 5; scan++) {
                if (keys[scan] == input[index]) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                output[*output_count] = input[index];
                *output_count = (s32)((u32)*output_count + 1U);
            }
        }
    }
    if (*output_count == 0) {
        fallback_count = 0;
        for (index = 0; index < 5; index++) {
            if (keys[index] != 0) {
                for (scan = 0; scan < input_count; scan++) {
                    if (keys[index] == input[scan]) {
                        fallback[fallback_count] = keys[index];
                        fallback_count++;
                        break;
                    }
                }
            }
        }
        if (fallback_count == 0) {
            output[0] = 0;
            *output_count = 1;
        } else {
            copy_count = fallback_count >> 1;
            if (copy_count == 0) {
                copy_count = 1;
            }
            for (; copy_count != 0; copy_count--, fallback_count--) {
                output[*output_count] = fallback[fallback_count - 1];
                *output_count = (s32)((u32)*output_count + 1U);
            }
            result = 1;
        }
    }
    return result;
}

void func_1507EE58(u8 arg0, u8 *arg1) {
    func_1507EEB8(arg0, arg1);
    if (arg0 == 0x11) {
        func_1507EEB8(0x12, arg1);
    } else if (arg0 == 0x12) {
        func_1507EEB8(0x11, arg1);
    }
}

void func_1507EEB8(u8 arg0, u8 *arg1) {
    s32 i;

    for (i = 4; i > 0; i--) {
        arg1[i] = arg1[i - 1];
    }
    arg1[0] = arg0;
}

/* Advance the captured player byte-state using a fresh random threshold. */
void func_1507EEF4(void) {
    u8 *state = *(u8 **)(D_800D154C + 0x31C) + 0x58;
    s32 threshold;

    if (state[0xC] == 0) {
        state[0xC] = 1;
        state[0xD] = 0;
    } else if (state[0xC] == 1) {
        func_150ADA20();
        if (state[0xD] >= 3) {
            state[0xC] = 2;
            state[0xD] = 0;
        }
    } else {
        threshold = (func_150ADA20() & 3) + 8;
        if (state[0xD] >= threshold) {
            state[0xC] = 1;
            state[0xD] = 0;
        }
    }
}

void func_1507EFA0(s32 arg0, u8 *arg1) {
    s32 i = 4;
    u8 *ptr = arg1 + 4;

    for (; i >= 0; i--) {
        if (arg0 == *ptr) {
            *ptr = 0;
            return;
        }
        ptr--;
    }
}

typedef struct {
    f32 x, y, z;
} NearbyPositionAC030;

typedef struct {
    u8 retained0[0x14];
    NearbyPositionAC030 position;
    u8 retained20[0x30C];
} NearbyActorAC030;

extern u8 D_800D18C0, D_800C3E78, D_800CC2D0[];
s32 func_1515942C(u8 *, s16, s16, s16, s16, s16);
s32 func_1503195C(u8 *, s32, u32);
s32 func_1507F4C0(s32);
s32 func_1507FFD8(NearbyActorAC030 *);

/* Choose the next player sequence, avoiding the five recent entries. */
void func_1507EFD0(void) {
    u8 *state = *(u8 **)(D_800D154C + 0x31C) + 0x58;
    u8 candidates[40], choices[40];
    s32 count = 0;
    s32 available;
    s32 index;
    u8 *history;
    s32 group;
    s32 reused;
    s32 sequence;

    if (D_800D154C[0x13A]) {
        if (D_800D154C[0x139] < 33) {
            func_1507EB80(candidates, &count, D_800D154C[0x139]);
        }
    } else if (D_800D18C0 & 2) {
        func_1507EB80(candidates, &count, 3);
        D_800D18C0 = 0;
    } else if (*(s16 *)(*(u8 **)(D_800D154C + 0x31C) + 0x66) &&
               !(*(u8 **)(D_800D154C + 0x31C))[0x78]) {
        if (*(u16 *)(state + 2) > 120) {
            *(s16 *)(*(u8 **)(D_800D154C + 0x31C) + 0x66) = 0;
            sequence = 12;
            *(u16 *)(state + 2) = 0;
            state[12] = 0;
            func_1507FF94(D_800D154C);
        } else {
            sequence = 11;
        }
        func_1507EB80(candidates, &count, sequence);
    } else if (D_800D154C[0x1CA] < 2) {
        func_1507EB80(candidates, &count, 0);
    } else if (func_1515942C(D_800CC2D0 + D_800C3E78 * 0x32C, 0, 0, -1, -1, -1)) {
        func_1507EB80(candidates, &count, 0);
    } else if (*(u16 *)(state + 2) >= func_1507F4C0(state[12])) {
        func_1507EEF4();
        group = -1;
        if (*(u16 *)(D_800D154C + 0x2F8) & 0x200) {
            group = 2;
        } else if ((*(u8 **)(D_800D154C + 0x31C))[0x78] == 9) {
            group = 5;
        } else if ((*(u8 **)(D_800D154C + 0x31C))[0x78] == 0x23) {
            group = 9;
        } else if ((*(u8 **)(D_800D154C + 0x31C))[0x78] == 0x16) {
            group = 10;
        } else if (func_1503195C(D_800D154C, 0x17, 0)) {
            group = 6;
        } else if (D_800BE9F0 == 0x31) {
            if (D_800D18C0 & 4) {
                group = 8;
            } else {
                group = 7;
            }
        } else if (D_800D154C[4] == 0x96 || D_800BE9F0 == 0x10 ||
                   D_800BE9F0 == 0x1B || D_800BE9F0 == 0x1E || D_800BE9F0 == 0x26 ||
                   D_800BE9F0 == 0x2F || D_800BE9F0 == 0xE || D_800BE9F0 == 0x28 ||
                   D_800BE9F0 == 0x23 || D_800BE9F0 == 0x1C || D_800BE9F0 == 0x36 ||
                   D_800BE9F0 == 0x3A) {
            group = 2;
        } else if (D_800D18C0) {
            if (D_800D18C0 & 1) {
                group = 4;
            }
            D_800D18C0 = 0;
        }
        if (group != -1) {
            count = 0;
            func_1507EBB8(candidates, &count, group);
        } else if (state[12] == 1) {
            func_1507EBB8(candidates, &count, 0);
        } else {
            func_1507EBB8(candidates, &count, 1);
            if (state[12] == 2 && state[13] >= 4 &&
                func_1507FFD8((NearbyActorAC030 *)D_800D154C)) {
                func_1507EBB8(candidates, &count, 3);
            }
        }
    } else {
        func_1507EB80(candidates, &count, 0);
    }

    history = state + 7;
    reused = func_1507EC38(candidates, count, choices, &available, history);
    if (available >= 2) {
        index = (u32)func_150ADA20() % available;
    } else {
        index = 0;
    }
    state[4] = choices[index];
    state[5] = 0;
    state[13]++;
    if (state[12]) {
        *(u16 *)(state + 2) = 0;
    }
    if (reused) {
        func_1507EFA0(state[4], history);
    }
    func_1507EE58(state[4], history);
}

s32 func_1507F454(void) {
    u8 *state;
    s32 sequence;
    s32 value;

    state = *(u8 **)(D_800D154C + 0x31C) + 0x58;
    sequence = state[4];
    if (sequence == 0) {
        return 1;
    }

    state[5]++;
    /* A zero byte ends the sequence, including when the byte cursor wraps. */
    value = *(state[5] + D_80086BA0[sequence]);
    if (value == 0) {
        state[4] = 0;
        state[5] = 0;
        return 1;
    }
    return 0;
}

s32 func_1507F4C0(s32 mode) {
    u32 draw;
    s32 base;
    s32 span;

    if (mode == 0) {
        base = 180;
        span = 60;
    } else {
        if (D_800BE9F0 == 0x31) {
            return 0;
        }
        if (mode == 1) {
            base = 60;
            span = 60;
        } else {
            base = 0;
            span = 30;
        }
    }

    draw = func_150ADA20();
    return (draw % (u32) span) + base;
}

/* Start the actor animation selected for its current slot. */
void func_1507F54C(u8 *actor) {
    s32 animation;

    if (actor[0x13C] >= 100) {
        switch (D_800B85A4[actor[0x13C] * 0x32C]) {
        case 0x57:
            animation = 0x115;
            break;
        case 0x8C:
            animation = 0x1A5;
            break;
        case 0xA8:
        case 0xA9:
            animation = 0x1AF;
            break;
        case 0x89:
        case 0xBA:
            animation = 0x1FA;
            break;
        default:
            animation = 0xD8;
            break;
        }
        func_1505E650(actor, animation, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    } else {
        func_1505E650(actor, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
    }
}

extern u8 D_800C3E78, D_800BE616;
extern s8 D_8008FD8C;
extern u8 D_8009B8B0[];
extern f32 D_8009BCFC, D_8009BD00;
struct struct127;
void func_1507CD64(struct struct127 *, s32);

#define PLAYER_EXTRA (*(u8 **)(D_800D154C + 796))
#define PLAYER_HALFWORD(p, o) (*(u16 *)((p) + (o)))
#define PLAY_PLAYER_ANIMATION(animId, s, b)                                                      \
    func_1505E650(D_800D154C, animId, s, b, 0.0f, 0.0f, 0)
void func_1507F640(void) {
    s32 sequenceAnimation;
    u8 *entry, *state;
    s32 animation;
    f32 speed = 1.0f, blend = 4.0f;
    s32 alternateAnimation;
    s32 fallbackIndex;
    s32 entryIndex;
    s32 sequence, cursor;
    if (D_800C35EA == 1 || D_800D154C[5] == 4 || D_800C3E78 >= D_8008FD8C) {
        return;
    }
    /* The active flag is visible even on a paused or cooling-down frame. */
    state = PLAYER_EXTRA + 88;
    state[0] = 1;
    if (PLAYER_HALFWORD(D_800D154C, 760) & 32 || PLAYER_EXTRA[288]) {
        return;
    }
    if (state[1] > 0) {
        state[1]--;
        PLAYER_HALFWORD(state, 2) = 0;
        return;
    }
    if (!D_800D154C[458]) {
        func_1507CD64((struct struct127 *)D_800D154C, 0);
        return;
    }
    alternateAnimation = 79;
    if (D_800D154C[137] >= 250) {
        D_800D154C[137] = 0;
    }
    if (D_800D154C[138] == 255) {
        D_800D154C[138] = 0;
    }
    D_800D154C[131] = 0;
    D_800D154C[170] = 0;
    PLAYER_HALFWORD(D_800D154C, 118) = PLAYER_HALFWORD(D_800D154C, 122);
    D_800D154C[256] &= 0xfe;
    PLAYER_HALFWORD(D_800D154C, 760) &= ~7;
    /* Retail repeats the halfword access after clearing the low three bits. */
    PLAYER_HALFWORD(D_800D154C, 760) |= 0;
    if (PLAYER_EXTRA[23]) {
        enum { ALTERNATE_ANIMATION = 77 };

        if (func_150ADA20() & 3) {
            alternateAnimation = ALTERNATE_ANIMATION;
        }
        PLAY_PLAYER_ANIMATION(alternateAnimation, 1.0f, 4.0f);
        return;
    }
    /* Later status overrides take priority over the state animation. */
    animation = -1;
    switch (PLAYER_EXTRA[120]) {
    case 2:
    case 19:
        animation = 62;
        break;
    case 56:
        animation = 479;
        break;
    case 57:
        animation = 490;
        break;
    case 55:
        animation = 499;
        break;
    case 59:
        animation = 545;
        break;
    case 38:
        animation = 375;
        break;
    case 58:
        animation = 506;
        break;
    case 37:
        animation = 216;
        break;
    case 45:
    case 46:
        animation = 431;
        break;
    case 21:
        animation = 226;
        break;
    case 12:
        animation = 189;
        break;
    case 20:
    case 63:
        animation = 249;
        break;
    case 34:
        animation = 346;
        break;
    case 33:
        animation = 290;
        break;
    case 25:
    case 64:
        animation = 271;
        break;
    case 18:
        animation = 266;
        break;
    case 24:
    case 65:
        animation = 197;
        break;
    case 36:
        animation = 339;
        break;
    }
    if (PLAYER_EXTRA[434] && PLAYER_EXTRA[120] == 22) {
        animation = 709;
    }
    if (PLAYER_EXTRA[78] == 2) {
        animation = 5;
    }
    if (*(s16 *)(PLAYER_EXTRA + 8)) {
        animation = 171;
        speed = 1.5f;
        blend = 8.0f;
    }
    if (PLAYER_EXTRA[26]) {
        animation = 99;
        blend = 8.0f;
    }
    if (PLAYER_HALFWORD(PLAYER_EXTRA, 50) & 2) {
        animation = 107;
        blend = 8.0f;
    } else if (PLAYER_HALFWORD(PLAYER_EXTRA, 50) & 1) {
        animation = 175;
        blend = 8.0f;
    }
    if (animation != -1) {
        PLAY_PLAYER_ANIMATION(animation, speed, blend);
        return;
    }
    if (D_800D154C[316] >= 100) {
        func_1507F54C(D_800D154C);
        return;
    }
    if (D_800BE616 && PLAYER_EXTRA[120] != 35 && PLAYER_EXTRA[120] != 22 && PLAYER_EXTRA[120] != 9) {
        PLAY_PLAYER_ANIMATION(15, 1.0f, 3.0f);
        return;
    }
    if (func_1507F454()) {
        if (PLAYER_EXTRA[408] && !state[4]) {
            switch (PLAYER_EXTRA[120]) {
            case 3:
                sequenceAnimation = 44;
                break;
            case 22:
                sequenceAnimation = 189;
                break;
            case 9:
                sequenceAnimation = 127;
                break;
            case 35:
                sequenceAnimation = 357;
                break;
            default:
                func_1507F54C(D_800D154C);
                return;
            }
            if (sequenceAnimation != -1) {
                PLAY_PLAYER_ANIMATION(sequenceAnimation, 1.0f, 4.0f);
                return;
            }
        }
        func_1507EFD0();
    }
    /* An empty sequence entry can still select a contextual fallback. */
    sequence = state[4];
    cursor = state[5];
    entryIndex = D_80086BA0[sequence][cursor];
    entry = D_8009B8B0 + entryIndex * 8;
    if (!entryIndex) {
        fallbackIndex = -1;
        switch (PLAYER_EXTRA[120]) {
        case 9:
            fallbackIndex = 58;
            break;
        case 35:
            fallbackIndex = 66;
            break;
        case 22:
            fallbackIndex = 68;
            break;
        default:
            if (D_800D154C[458] == 1) {
                fallbackIndex = 14;
            } else if (PLAYER_EXTRA[26]) {
                fallbackIndex = 37;
            }
            break;
        }
        if (fallbackIndex != -1) {
            entry = D_8009B8B0 + fallbackIndex * 8;
        }
    }
    PLAY_PLAYER_ANIMATION(PLAYER_HALFWORD(entry, 0), entry[2] * D_8009BCFC, entry[3] * D_8009BD00);
    state[1] = entry[4];
    state[0] = 1;
}
#undef PLAY_PLAYER_ANIMATION
#undef PLAYER_HALFWORD
#undef PLAYER_EXTRA


typedef struct struct127 struct127;
extern u8 D_8009B8B0[];
extern u8 D_800419A0;
extern s32 D_800418B0[];
extern s32 D_800D18C4;
void func_1000E7A0(u32, s32);
void func_1000E8C4(s32);
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_100109D0(struct127 *);

/* Apply the current sequence entry and dispatch changes to its effect flags. */
void func_1507FC2C(u8 *actor) {
    u8 sequence;
    u8 index;
    u8 *entry;
    s32 flags = 0;
    s32 previous;
    u8 *state = *(u8 **)(actor + 0x31C) + 0x58;
    f32 amount;
    f32 *scale;
    s32 changed;
    s32 enabled;

    if (state[4] != 0) {
        sequence = state[4];
        index = state[5];
        entry = &D_8009B8B0[D_80086BA0[sequence][index] * 8];
        flags = entry[6];
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        amount = ((s32 (*)[16])D_800418B0)[D_800419A0][0];
        if (amount >= 0.0f) {
            scale = *(f32 **)(actor + 0x2D0);
            scale[2] = scale[6] * (32768.0f - amount) / 32768.0f;
        }
    }
    previous = state[6];
    if (flags != previous) {
        changed = flags ^ previous;
        enabled = changed & flags;
        if ((enabled & 1) == 1) {
            *(u16 *)(actor + 0x2F8) |= 1;
        } else if ((changed & previous & 1) == 1) {
            *(u16 *)(actor + 0x2F8) &= ~1;
        }
        if ((enabled & 2) == 2) {
            func_1000E7A0(1, 0);
        } else if ((changed & previous & 2) == 2) {
            func_1000E8C4(1);
        }
        if ((enabled & 4) == 4) {
            if (D_800D18C4 == 0) {
                D_800D18C4 = 21;
            } else if (D_800D18C4++ == 23) {
                D_800D18C4 = 21;
            }
            func_1000D96C(D_800D18C4, 0, 0);
        } else if ((changed & previous & 4) == 4) {
            func_1000DE1C(D_800D18C4, 0);
        }
        if ((enabled & 8) != 8 && (changed & previous & 8) == 8) {
            func_100109D0((struct127 *)actor);
        }
        state[6] = flags;
    }
}


/* Advance or reset an actor's child state, then finish its update. */
void func_1507FEA0(u8 *actor) {
    u8 *child = *(u8 **)(actor + 0x31C);
    u8 *state;
    s16 timer;
    s32 tick;
    u16 count;

    if (child == NULL || actor[0x127] == 0xFF) {
        return;
    }
    /* The child may be absent. Form the state address only after the guard. */
    state = child + 0x58;
    /* IDO folds both jumps. The first keeps the countdown load ahead of
     * state address calculation, the second preserves the count register. */
    goto updateCountdown;
updateCountdown:
    tick = actor[0x13A];
    if (tick != 0) {
        actor[0x13A] = tick - 1;
    }
    if (state[0] == 1 && D_800C35EA != 1) {
        tick = D_800BE9E4;
        count = *(u16 *)(state + 2);
        /* The machine wraps subtraction before the signed comparison. */
        if (count < (s32)(0xFFFFU - tick)) {
            goto storeCount;
storeCount:
            *(u16 *)(state + 2) = count + (u32)tick;
        }
    } else {
        *(u16 *)(state + 2) = 0;
        state[4] = 0;
        state[5] = 0;
        state[0xC] = 0;
        state[0xD] = 0;
    }
    child = *(u8 **)(actor + 0x31C);
    timer = *(s16 *)(child + 0x66);
    if (timer != 0) {
        tick = D_800BE9E4;
        if (tick < timer) {
            *(s16 *)(child + 0x66) = (s16)((u32)timer - tick);
        } else {
            func_1507FF94(actor);
            /* Reset can replace the child. Clear the replacement timer. */
            child = *(u8 **)(actor + 0x31C);
            *(s16 *)(child + 0x66) = 0;
        }
    }
    func_1507FC2C(actor);
}

void func_15191B8C(s32, u8);
void func_151494E0(s32, u8);

void func_1507FF94(u8 *arg0) {
    struct {
        u8 *target;
        u8 code;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    func_15191B8C((s32)&rec, 0xD);
    func_151494E0((s32)&rec, 0xD);
}

typedef struct NearbyNodeAC030 {
    u8 retained0[8];
    struct NearbyNodeAC030 *next;
    u8 retainedC[0x8C];
    NearbyPositionAC030 position;
} NearbyNodeAC030;

typedef struct { s32 values[3]; } NearbyGroupsAC030;
extern NearbyGroupsAC030 D_80086C50;
extern NearbyNodeAC030 *D_800DCE50[];
extern u8 D_800CC2D0[];
extern f32 D_8009BD04;
void *func_150A3194(s32, s32, s32, s32, s32);
s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);

/* Find a nearby list node accepted by the actor's matrix-angle query. */
s32 func_1507FFD8(NearbyActorAC030 *actor) {
    f32 output[3];
    NearbyGroupsAC030 groups;
    NearbyNodeAC030 *node;
    s32 *group;
    s32 *end;
    f32 rangeSquared;
    f32 dx, dy, dz;
    f32 distanceSquared;
    f32 x, y, z;

    if (func_150A3194(4, 5, (s32)actor->position.x,
            (s32)actor->position.y, (s32)actor->position.z) != NULL ||
        func_150A3194(4, 11, (s32)actor->position.x,
            (s32)actor->position.y, (s32)actor->position.z) != NULL) {
        groups = D_80086C50;
        rangeSquared = D_8009BD04;
        end = groups.values + 3;
        for (group = groups.values; group != end; group++) {
            node = D_800DCE50[*group];
            while (node != NULL) {
                x = node->position.x;
                y = node->position.y;
                z = node->position.z;
                dx = x - actor->position.x;
                dy = y - actor->position.y;
                dz = z - actor->position.z;
                distanceSquared = (dx * dx + dy * dy) + dz * dz;
                if (distanceSquared < rangeSquared) {
                    if (func_15037698((s32)((u32)actor - (u32)D_800CC2D0) / 0x32C,
                            0, 0, x, y, z, output, 90.0f, 0, 0)) {
                        return 1;
                    }
                }
                node = node->next;
            }
        }
    }
    return 0;
}
