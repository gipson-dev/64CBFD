#include <ultra64.h>

typedef union {
    f32 values[4][4];
    u32 words[16];
} TranslationMatrix;

/* The three o32 argument words carry the float offsets without conversion.
 * Preserve the interleaved diagonal and zero stores of the retail leaf. */
void func_150A7DA0(f32 output[4][4], u32 x, u32 y, u32 z) {
    volatile TranslationMatrix *matrix = (volatile TranslationMatrix *)output;

    matrix->words[1] = 0;
    matrix->values[0][0] = 1.0f;
    matrix->words[2] = 0;
    matrix->words[3] = 0;
    matrix->words[4] = 0;
    matrix->values[1][1] = 1.0f;
    matrix->words[6] = 0;
    matrix->words[7] = 0;
    matrix->words[8] = 0;
    matrix->words[9] = 0;
    matrix->values[2][2] = 1.0f;
    matrix->words[11] = 0;
    matrix->words[12] = x;
    matrix->words[13] = y;
    matrix->words[14] = z;
    matrix->values[3][3] = 1.0f;
}
