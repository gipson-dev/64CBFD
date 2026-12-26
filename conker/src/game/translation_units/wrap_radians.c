#include <ultra64.h>

/* Keep an exact positive turn at the upper endpoint. */
f32 func_15144B68(f32 radians) {
    f32 wrapped = radians;

    while (6.2831855f < wrapped) {
        wrapped -= 6.2831855f;
    }

    while (wrapped < 0.0f) {
        wrapped += 6.2831855f;
    }

    return wrapped;
}
