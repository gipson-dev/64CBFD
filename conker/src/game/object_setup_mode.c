#include <ultra64.h>
#include "structs.h"

u8 *func_15083568(u8 *, s32, f32, s32);
/* Apply setup-mode flags and request the corresponding animation.
 * The linked object is accessed as an opaque writable byte view at 0x1B2.
 */
void func_15083384(struct127 *object, s32 setupId) {
    s32 animation = -1;
    s32 difference, group;

    switch (setupId) {
        case 37:
        case 38:
            if (object->unk31C != 0) {
                ((u8 *)object->unk31C)[0x1B2] = 1;
            }
            break;
        case 9:
            object->unk94 |= 2;
            break;
        case 13:
            animation = 0x76;
            break;
        case 14:
            animation = 0x78;
            break;
        case 15:
            animation = 0x77;
            object->unk94 |= 2;
            break;
        case 29: case 30: case 31: case 32:
            difference = setupId - 29;
            object->unk94 = 0x1E;
            if (difference < 2) {
                object->unk94 &= ~0x14;
            } else {
                object->unk94 &= ~8;
            }
            if ((difference >> 1) != 0) {
                object->unk94 &= ~2;
                /* Keep the flag store ahead of the common animation path. */
                goto flagsStored;
flagsStored:
                ;
            }
            break;
        case 17: case 18: case 19: case 20:
        case 21: case 22: case 23: case 24:
        case 25: case 26: case 27: case 28:
            group = (setupId - 17) >> 2;
            object->unk94 = 0x3E;
            switch (group) {
                case 0: object->unk94 &= ~4; break;
                case 1: object->unk94 &= ~8; break;
                case 2: object->unk94 &= ~0x10; break;
            }
            switch (setupId - (group << 2) - 17) {
                case 1: object->unk94 &= ~2; break;
                case 2: object->unk94 &= ~0x20; break;
                case 3: object->unk94 &= ~0x22; break;
            }
            break;
    }
    if (animation != -1) {
        func_15083568((u8 *)object, animation, 0.0f, 0);
    }
}
