#include "game/debug_packet.h"

/* Submit the original fixed debug-display argument packet to its retail stub. */
void func_151A0F28(f32 x, f32 y, f32 value, u8 variant, s32 flags) {
    func_151A11CC(
        x, y, value, 163.0f, 2.019f,
        160, 75, 1055, 1270, 1, 2.019f,
        135, 68, 1055, 1270, 2, 1, 2.019f,
        70, 66, 1055, 1270, 7, 65, 4, 1, variant, flags);
}
