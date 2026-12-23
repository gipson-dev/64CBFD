#include <ultra64.h>

/* Recovered C for asm/12D7F0.s. */

extern u8 D_800BE500[5], D_800DD405;
s32 func_150ADA20(void);
void func_151616D0(u8, u8, s32);
typedef struct SlotIdentifiers15100340 { u8 ids[5]; } SlotIdentifiers15100340;
extern SlotIdentifiers15100340 D_80088BC0;
/* Advance the five registered slot states for the primary view. */
void func_15100340(s32 view) {
    u32 random;
    SlotIdentifiers15100340 identifiers;
    s32 index;
    u32 chance;
    u8 *states;
    identifiers = D_80088BC0;

    if (view == 0) {
        D_800DD405++;
        states = D_800BE500;
        index = 0;
        do {
            chance = *states != 0 ? 70 : 35;
            random = (u32)func_150ADA20();
            if (random % 1000 < chance) {
                *states ^= 1;
                if (*states != 0) func_151616D0(identifiers.ids[index], 0x18, 0);
                else {
                    func_151616D0(identifiers.ids[index], 0x1C, 0);
                    func_151616D0(identifiers.ids[index], 0x17, 0);
                }
            }
            index++;
            states++;
        } while (index != 5);
    }
}

extern s32 D_80090324[];
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Cycle segments 2 and 3, then bind the five slot states to segments 4 through 8. */
Gfx *func_15100464(Gfx *dl) {
    u32 nextAddress;
    u32 slotAddress;
    s32 frame;
    s32 extent;
    s32 count = 3;
    s32 segment;
    u8 *state;
    u32 address;

    frame = D_800DD405;
    frame >>= 2;
    address = func_1510D0EC(D_80090324[frame % count], &extent, count, 0);
    gSPSegment(dl++, 2, address);
    nextAddress = func_1510D0EC(D_80090324[(frame + 1) % count], &extent, count, 0);
    gSPSegment(dl++, 3, nextAddress);

    state = D_800BE500;
    for (segment = 4; segment < 9; segment++) {
        slotAddress = func_1510D0EC(D_80090324[*state + 3], &extent, 3, 0);
        gSPSegment(dl++, segment, slotAddress);
        state++;
    }
    return dl;
}
