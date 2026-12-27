#include <ultra64.h>

#include "functions.h"
#include "variables.h"
#include "game/triangle_box.h"

/* Three points passed by value through the original 36-byte aggregate ABI. */
typedef struct { f32 a[3], b[3], c[3]; } PlanePoints;

extern f32 D_80099080;
s32 func_150AAD98(BoxTriangle triangle);

s32 func_15049260(BoxTriangle triangle) {
    return func_150AAD98(triangle);
}

/* Preserve the box dimensions before guarding the ratio divisor.
 * The integer divisor keeps IDO's three floating-point divisions. */
void func_150492CC(f32 width, f32 height, f32 depth) {
    D_800CC220 = width;
    D_800CC224 = height;
    D_800CC228 = depth;
    D_800CC22C = width / 2;
    D_800CC230 = height / 2;
    D_800CC234 = depth / 2;

    if (width == 0.0f) {
        width = D_80099080;
    }

    D_800CC238 = height / width;
    D_800CC23C = depth / width;
}

/* Publish the unnormalized plane normal and its dot product with point A. */
void func_15049350(PlanePoints points) {
    f32 abx, aby, abz, acx, acy, acz;
    f32 nx, ny, nz;
    abx = points.a[0] - points.b[0];
    aby = points.a[1] - points.b[1];
    abz = points.a[2] - points.b[2];
    acx = points.a[0] - points.c[0];
    acy = points.a[1] - points.c[1];
    acz = points.a[2] - points.c[2];
    nx = aby * acz - abz * acy;
    D_800CC210 = nx;
    ny = -abx * acz + abz * acx;
    D_800CC214 = ny;
    nz = abx * acy - aby * acx;
    D_800CC218 = nz;
    D_800CC21C = nx * points.a[0] + ny * points.a[1] + nz * points.a[2];
}
