#include <ultra64.h>
#include "functions.h"
#include "variables.h"

/* Blend from the near scale to the saved scale over 200 to 1500 units. */
void func_15074A94(void) {
    f32 scale;
    f32 distance;

    distance = func_1505A72C(D_800CC2D0, D_800D154C);
    if (D_800D154C->unk148 < 0.2f) {
        D_800D154C->unk148 = D_800D154C->unk154;
    }

    if (distance < 200.0f) {
        scale = 0.3f;
    } else if (1500.0f < distance) {
        scale = D_800D154C->unk148;
    } else {
        f32 base = 0.3f;
        f32 span = D_800D154C->unk148 - base;

        scale = ((distance - 200.0f) / 1300.0f) * span + base;
    }
    D_800D154C->unk154 = D_800D154C->unk158 = scale;
    D_800D154C->unk15C = 0.02f;
}
