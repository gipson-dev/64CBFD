#include "game/sequence_reset.h"

/* Reset the selected slot and shared sequence state before clearing actor records. */
void func_1501D044(s32 slot) {
    /* Capture the shared limit before resetting indexed state. */
#ifdef __sgi
    f32 limit = 999.0f;
#else
    f32 limit = D_800969C0;
#endif

    D_800C35B8[slot] = -100;
    D_800C35B0[slot] = 0;
    D_800C35C0[slot] = 0;
    D_800C3C8E = 0;
    D_800C363A[slot] = 0;
    D_800C35EA[slot] = 0;
    D_800C3D50 = NULL;
    D_800C35F8 = 255;
    D_800C3648 = 0.0f;
    D_800C364C = 0.0f;
    D_800C3650 = 0.0f;
    D_800C3654[slot] = 0;
    D_800C3656[slot] = 0;
    D_800C3658[slot] = 1;
    D_800C365A[slot] = 0;
    D_800C365C[slot] = 0;
    D_800C365E[slot] = 0;
    D_800C3660[slot] = 0;
    D_800C3638 = 0;
    D_800C3662 = 0;
    D_800C3C8C = 0;
    D_800C3C8D = 0;
    D_800C35C2 = 0;
    D_800C3A58 = 0;
    D_800C35A4 = 0.0f;
    D_800C3C8A = -1;
    D_800C3C8B = 0;
    D_800C3674 = limit;
    D_800C3678 = limit;
    D_800C367C = 0;
    D_800C3680 = 0;
    D_800C3672 = 0;
    D_800C3C9D = 100;
    D_800C3C9E = -1;
    func_150233BC();
    /* These flags are cleared only after the actor-table helper returns. */
    D_8008FD84 = 0;
    D_800C3670 = 0;
}
