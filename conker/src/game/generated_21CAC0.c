#include <ultra64.h>

extern u32 D_80091970;

/* Advance the 30-bit random state using the low word of the product. */
s32 func_151EF610(void) {
    u32 seed = D_80091970;
    u32 product;

    seed <<= 2;
    product = (seed + 2) * (seed + 3);
    product >>= 2;
    D_80091970 = product;
    return product;
}
