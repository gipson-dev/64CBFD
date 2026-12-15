#include <ultra64.h>

extern u8 D_800CC2D0[];
/* Guest bases are four bytes apart. Slot zero is the caller's normal path. */
extern Vtx *D_800C3FC0[];
extern s16 D_800C3FC4[][3];
extern f32 D_80097D80; /* Default midpoint weight, 0.7f. */

void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Place vertex zero at the animation anchor or approach the transformed
 * midpoint of vertices 2 and 3. The next frame starts from signed halfwords. */
void func_15036570(s32 slot, f32 anchor[4][4], f32 midpoint[4][4]) {
    f32 x, y, z;
    f32 targetX, targetY, targetZ;
    Vtx *vertices;
    u8 *actor;
    s32 animation;
    f32 frame;
    s16 *previous;
    f32 weight;
    f32 delta;

    vertices = D_800C3FC0[slot];
    actor = D_800CC2D0 + (u32)slot * 0x32C;
    animation = *(u16 *)(actor + 0x84);
    frame = *(f32 *)(*(u8 **)(actor + 0x2D0) + 8);
    if (animation == 0x3E || animation == 0x41 ||
        (animation == 0x138 && frame >= 36.0f) ||
        ((animation == 0x3D || animation == 0xD9) && frame > 21.0f)) {
        func_150A7960(anchor, -7.0f, -17.0f, -7.0f, &x, &y, &z);
        /* Keep the guest byte address calculation for the packed XYZ history. */
        previous = (s16 *)((u32)D_800C3FC4 + (u32)slot * sizeof(D_800C3FC4[0]));
        previous[0] = (s32)x;
        previous[1] = (s32)y;
        previous[2] = (s32)z;
    } else {
        if (((animation == 0x3D || animation == 0xD9) && frame > 7.0f) ||
            animation == 0x138 || animation == 0x139) {
            weight = 1.0f;
        } else {
            weight = D_80097D80;
        }
        x = (vertices[2].v.ob[0] + vertices[3].v.ob[0]) * 0.5f;
        y = (vertices[2].v.ob[1] + vertices[3].v.ob[1]) * 0.5f;
        z = (vertices[2].v.ob[2] + vertices[3].v.ob[2]) * 0.5f;
        func_150A7960(midpoint, x, y, z, &targetX, &targetY, &targetZ);
        previous = (s16 *)((u32)D_800C3FC4 + (u32)slot * sizeof(D_800C3FC4[0]));
        delta = targetX - previous[0];
        previous[0] = (s32)(delta * weight + previous[0]);
        delta = targetY - previous[1];
        previous[1] = (s32)(delta * weight + previous[1]);
        delta = targetZ - previous[2];
        previous[2] = (s32)(delta * weight + previous[2]);
        /* Write back the rounded-toward-zero coordinates used for history. */
        x = previous[0];
        y = previous[1];
        z = previous[2];
    }
    vertices[0].v.ob[0] = (s32)x;
    vertices[0].v.ob[1] = (s32)y;
    vertices[0].v.ob[2] = (s32)z;
}

s32 func_150368C4() {
    return 0;
}
