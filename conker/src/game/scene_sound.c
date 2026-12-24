#include <ultra64.h>
#include "structs.h"

s32 func_150ADA20(void);
void func_10010630(u16, struct127 *, s32, s16, u16);
void func_10010558(u16, struct127 *, s32, s16, u16, s32);

/* Select the scene record's sound and any extra sound for this actor type. */
void func_1511DD98(u8 *record, struct127 *actor) {
    s32 sound = 0;
    s32 volume = 26000;
    s32 isType3B = actor->id == 0x3B;
    s32 isType80 = actor->id == 0x80;

    switch (*(u16 *)(record + 0x54)) {
        case 0x39:
        case 0x5C:
        case 0x5D:
        case 0x5E:
            if (isType3B) {
                func_10010630(0x542, actor, 26000, 100, 1000);
            } else if (isType80) {
                func_10010630(0x567, actor, 26000, 100, 1000);
            }
            sound = 0x2B0;
            break;
        case 0x3A:
            if (isType3B) {
                sound = (func_150ADA20() & 1) + 0x53E;
            } else if (isType80) {
                sound = 0x567;
            } else {
                sound = 0x60A;
            }
            break;
        case 0x3B:
        case 0x51:
            sound = 0x181;
            break;
        case 0x3C:
        case 0x6A:
            sound = 0xB1;
            break;
        case 0x3D:
        case 0x6B:
            sound = 0x442;
            break;
        case 0x3E:
            sound = 0x444;
            break;
        case 0x46:
            sound = 0x2F0;
            break;
        case 0x47:
            sound = 0x4A3;
            break;
        case 0x50:
        case 0x55:
            sound = (func_150ADA20() & 1) + 11;
            break;
        case 0x52:
        case 0x58:
            sound = 0x510;
            break;
        case 0x53:
            sound = 0x2AF;
            if (isType80) {
                func_10010558(0x567, actor, 32000, 100, 1000, 30);
            }
            break;
        case 0x56:
            if (isType80) {
                func_10010630(0x567, actor, 26000, 100, 1000);
            }
            sound = 0x5AE;
            break;
        case 0x57:
        case 0x6D:
        case 0x6E:
            sound = 0x51;
            volume = 9000;
            break;
        case 0x64:
        case 0x65:
            sound = 0x629;
            volume = 32767;
            break;
    }
    if (sound) {
        func_10010630(sound, actor, volume, 100, 1000);
    }
}
