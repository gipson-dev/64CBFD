#include <ultra64.h>

extern u32 D_80091970;

/* Advance the 30-bit random state using the low word of the product. */
s32 func_151EF610(void) {
    u32 product;
    u32 result;
    u32 shifted = D_80091970 << 2;

    /* IDO shares the shift between factors. Discard overflow before shifting back. */
    product = (shifted + 2) * ((D_80091970 << 2) + 3);
    result = product >> 2;
    D_80091970 = result;
    return result;
}
