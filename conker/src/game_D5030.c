#include <ultra64.h>

typedef union {
    u64 pairs[8];
    s16 halves[32];
} FixedIdentityMatrix;

/* Clear both halves of the 16.16 matrix, then set the integer diagonal. */
void func_150A7B80(u64 *output) {
    FixedIdentityMatrix *matrix = (FixedIdentityMatrix *)output;

    matrix->pairs[0] = 0;
    matrix->pairs[1] = 0;
    matrix->pairs[2] = 0;
    matrix->pairs[3] = 0;
    matrix->pairs[4] = 0;
    matrix->pairs[5] = 0;
    matrix->pairs[6] = 0;
    matrix->pairs[7] = 0;

    matrix->halves[0] = 1;
    matrix->halves[5] = 1;
    matrix->halves[10] = 1;
    matrix->halves[15] = 1;
}
