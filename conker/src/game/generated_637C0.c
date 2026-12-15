#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[26];
extern struct108 *D_800DBFF0;
typedef f32 BoneMatrix15036310[4][4];
void func_150440A0(f32 matrix[4][4], f32 eyeX, f32 eyeY, f32 eyeZ,
                  f32 atX, f32 atY, f32 atZ, f32 upX, f32 upY, f32 upZ);

/* Build camera-relative orientation for a selected bone, then apply live scales.
 * The first word argument is retained for the original call interface. */
void func_15036310(s32 unused, s32 slot, s32 bone, s32 rotate) {
    BoneMatrix15036310 *matrix;
    f32 up[3];
    f32 position[3];
    f32 direction[3];
    f32 side[3];
    struct127 *owner;
    f32 temporary;

    if (D_800CC2D0[(u32)slot].unk1D4 != NULL) {
        matrix = (BoneMatrix15036310 *)D_800CC2D0[(u32)slot].unk1D4 + (u32)bone;
        position[0] = (*matrix)[3][0];
        position[1] = (*matrix)[3][1];
        position[2] = (*matrix)[3][2];
        direction[0] = D_800DBFF0->unk2F8 - position[0];
        direction[1] = D_800DBFF0->unk2FC - position[1];
        direction[2] = D_800DBFF0->unk300 - position[2];
        if (rotate != 0) {
            temporary = direction[0];
            direction[0] = direction[2];
            direction[2] = -temporary;
        }
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        side[0] = direction[1] * up[2] - direction[2] * up[1];
        side[1] = direction[2] * up[0] - direction[0] * up[2];
        side[2] = direction[0] * up[1] - direction[1] * up[0];
        up[0] = direction[1] * side[2] - direction[2] * side[1];
        up[1] = direction[2] * side[0] - direction[0] * side[2];
        up[2] = direction[0] * side[1] - direction[1] * side[0];
        func_150440A0(*matrix, position[0], position[1], position[2],
                     position[0] - direction[0], position[1] - direction[1],
                     position[2] - direction[2], up[0], up[1], up[2]);
        owner = &D_800CC2D0[(u32)slot];
        if (owner->xz_scale != 1.0f) {
            (*matrix)[0][0] *= owner->xz_scale;
            (*matrix)[1][0] *= owner->xz_scale;
            (*matrix)[2][0] *= owner->xz_scale;
            (*matrix)[0][2] *= owner->xz_scale;
            (*matrix)[1][2] *= owner->xz_scale;
            (*matrix)[2][2] *= owner->xz_scale;
        }
        if (owner->y_scale != 1.0f) {
            (*matrix)[0][1] *= owner->y_scale;
            (*matrix)[1][1] *= owner->y_scale;
            (*matrix)[2][1] *= owner->y_scale;
        }
    }
}
