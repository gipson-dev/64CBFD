#include <ultra64.h>

void func_15136F50(f32 *, f32 *, f32 *, u8, u8, s32);
void func_151036B4(f32 *, u8, s32);
void func_151C577C(f32 *, f32 *, f32 *, u8, u8, u8, u8, s32);
void func_151C329C(f32 *, u8, s32);
s32 func_150ADA20(void);

/* Select the impact response. A world hit has no actor and uses the basic burst. */
void func_15137610(u8 *actor, f32 *start, f32 *end, f32 *direction, u8 slot, s32 context) {
    s32 effect;

    if (actor) {
        if (!*(void **)(actor + 0x1D4)) return;
        if ((actor[0x74] & 15) == 15) return;
        if (actor[0x1CA] <= 0) return;
        switch (actor[4]) {
            case 5: case 173: case 174: case 175:
                effect = 3;
                break;
            case 91: case 112: case 166: case 178: case 180:
                func_151036B4(start, slot, context);
                effect = 2;
                break;
            case 40: case 119: case 138: case 140:
                if (func_150ADA20() & 1) return;
                effect = 2;
                break;
            case 66:
                if (func_150ADA20() & 3) return;
                effect = 2;
                break;
            case 90: case 95: case 116: case 117: case 122: case 141: case 177:
                if (actor[0x125] == 255) {
                    if (func_150ADA20() & 31) return;
                    effect = 1;
                } else {
                    if (actor[0x125] || actor[0x104]) return;
                    effect = 1;
                }
                break;
            default:
                if (actor[0x125] || actor[0x104]) return;
                effect = 0;
                break;
        }
    } else {
        effect = 0;
    }

    switch (effect) {
        case 1:
            func_151C577C(start, end, direction, 1, 1, 1, slot, context);
            break;
        case 2:
            func_151C329C(start, slot, context);
            break;
        case 3:
            func_15136F50(start, end, direction, 1, slot, context);
            break;
        case 0:
        default:
            func_15136F50(start, end, direction, 0, slot, context);
            break;
    }
}
