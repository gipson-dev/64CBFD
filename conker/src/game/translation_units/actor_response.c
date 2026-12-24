#include <ultra64.h>
#include "structs.h"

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
