#include <ultra64.h>

typedef union {
    u64 pairs[8];
    s16 halves[32];
} FixedIdentityMatrix;

/* Clear both halves of the 16.16 matrix, then set the integer diagonal. */
void func_150A7B80(u64 *output) {
    FixedIdentityMatrix *matrix = (FixedIdentityMatrix *)output;

    /* IDO coalesces the four 16.16 integer components into one register. */
    s32 scaleX = 1;
    s32 scaleY = scaleX;
    s32 scaleZ = scaleY;
    s32 homogeneous = scaleZ;

    matrix->pairs[0] = 0;
    matrix->pairs[1] = 0;
    matrix->pairs[2] = 0;
    matrix->pairs[3] = 0;
    matrix->pairs[4] = 0;
    matrix->pairs[5] = 0;
    matrix->pairs[6] = 0;
    matrix->pairs[7] = 0;

    matrix->halves[0] = scaleX;
    matrix->halves[5] = scaleY;
    matrix->halves[10] = scaleZ;
    matrix->halves[15] = homogeneous;
}
