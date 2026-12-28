#include <ultra64.h>

/* Build a homogeneous scale matrix. On o32 the leading pointer puts the
 * three float bit patterns in a1-a3. Native callers pass actual floats. */
#if defined(__sgi) && !defined(__GNUC__)
void func_150A7CB0(u32 matrix[4][4], u32 x, u32 y, u32 z) {
#else
void func_150A7CB0(f32 matrix[4][4], f32 x, f32 y, f32 z) {
#endif
    matrix[0][0] = x;
    matrix[0][1] = 0;
    matrix[0][2] = 0;
    matrix[0][3] = 0;
    matrix[1][0] = 0;
    matrix[1][1] = y;
    matrix[1][2] = 0;
    matrix[1][3] = 0;
    matrix[2][0] = 0;
    matrix[2][1] = 0;
    matrix[2][2] = z;
    matrix[2][3] = 0;
    matrix[3][0] = 0;
    matrix[3][1] = 0;
    matrix[3][2] = 0;
    *(f32 *)&matrix[3][3] = 1.0f;
}
