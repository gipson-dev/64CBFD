#include <ultra64.h>
#include "structs.h"
extern f32 D_80098648;
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);

/* Recover mode-selected angle pairs, then retain ordered output scaling.
 * Output aliases remain observable between each store, reload and wrap.
 */
void func_15038468(f32 *firstAngle, f32 *secondAngle,
                   f32 x, f32 y, f32 z, s32 mode) {
    f32 radiansToDegrees;

    switch (mode) {
    case 0:
        *firstAngle = func_150484A0(x, z);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 1:
        *firstAngle = func_150484A0(-z, x);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 2:
        *firstAngle = func_150484A0(z, -x);
        *secondAngle = func_150484A0(y, sqrtf(x * x + z * z));
        break;
    case 3:
        *firstAngle = func_150484A0(z, -y);
        *secondAngle = func_150484A0(-x, sqrtf(y * y + z * z));
        break;
    }
#ifdef __sgi
    radiansToDegrees = 57.295776f;
#else
    radiansToDegrees = D_80098648;
#endif
    *firstAngle *= radiansToDegrees;
    *secondAngle *= radiansToDegrees;
    if (*firstAngle > 180.0f) {
        *firstAngle -= 360.0f;
    }
    if (*secondAngle > 180.0f) {
        *secondAngle -= 360.0f;
    }
}
