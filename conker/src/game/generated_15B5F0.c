#include <ultra64.h>
#include <functions.h>
#include <variables.h>

extern f32 D_800A3720, D_800DC004;
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);

#define CAMERA ((struct108 *)camera)
#define CAM_FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))
#define CAM_FLOAT(o) CAM_FIELD(CAMERA, f32, o)

/* Set the vertical eye offset relative to the focus point. Limit it below
 * the ceiling before applying the camera range and blend overrides. */
void func_1512E140(void *camera) {
    f32 target;
    f32 offset;
    s32 restricted;
    f32 ceiling;

    /* Retail reuses the previous stack word when the ceiling test is skipped.
     * Native builds default to the configured smoothing rates in that case. */
#ifdef __GNUC__
    restricted = 0;
#endif

    if (D_800C3671) return;
    if (!(CAMERA->unk2C & 0x100) && CAM_FIELD(CAMERA, u8, 0x92C) && !(CAM_FIELD(CAMERA, u16, 0x920) & 8)) return;
    offset = CAMERA->unk2FC - CAMERA->unk354;
    if ((CAMERA->unk5F0 & 0x10) && (*CAM_FIELD(CAMERA, u16 *, 0x36C) & 0x10)) target = 95.0f;
    else target = CAMERA->unk348;
    if (CAMERA->unk5F0 & 0x400) target *= 1.5f;

    if (!(CAMERA->unk84 & 0x10) && CAMERA->unk3D0->unk180 < CAM_FIELD(CAMERA->unk3D0, f32, 0x17C)) {
        ceiling = CAM_FIELD(CAMERA->unk3D0, f32, 0x17C) - 40.0f;
        if (ceiling < CAMERA->unk354 + target && CAMERA->unk354 < ceiling) {
            /* Repeat the ceiling expression here to retain the retail schedule. */
            target = (CAM_FIELD(CAMERA->unk3D0, f32, 0x17C) - 40.0f) - CAMERA->unk354;
            restricted = 1;
        } else restricted = 0;
    }
    if (CAM_FLOAT(0x6F0) != 0.0f && CAM_FLOAT(0x6F4) != 0.0f)
        target = target < CAM_FLOAT(0x6F0) ? CAM_FLOAT(0x6F0) : target > CAM_FLOAT(0x6F4) ? CAM_FLOAT(0x6F4) : target;
    if (CAMERA->unk7F4) target = D_800DC004;

    if (CAMERA->unk23C) {
        CAM_FLOAT(0x25C) = 0;
        offset = target;
    } else {
        if (((CAMERA->unk5F0 & 0x40) && CAMERA->unk2C != 0x100) || (CAMERA->unk2C & 0x1000000)) target = 0;
        else if (CAMERA->unk3D0->y_position - CAMERA->unk3D0->unk180 > 600.0f && !(CAMERA->unk5F0 & 0x400)
            && !CAMERA->unk3D0->in_water && !CAMERA->unk3D0->unk102 && !CAM_FIELD(CAMERA->unk3D4, s32, 0x9C)
            && !CAM_FIELD(CAMERA->unk3D4, u8, 0x95) && !CAMERA->unk3D0->unk137 && CAMERA->unk3D0->unk84.uh != 0x194
            && !(CAMERA->unk5F0 & 0x80)) return;
        if ((CAMERA->unk2C & 0x100) || restricted)
            func_150495B0(&offset, target, &CAM_FLOAT(0x25C), 5.0f, 9.0f, CAMERA->unk7B4);
        else
            func_150495B0(&offset, target, &CAM_FLOAT(0x25C), CAM_FLOAT(0x3B4), CAM_FLOAT(0x3B8), CAMERA->unk7B4);
    }

    CAMERA->unk2FC = CAMERA->unk354 + offset;
    CAM_FLOAT(0x344) = CAMERA->unk2FC - CAMERA->unk354;
    /* Keep the eye above the water surface when the height is valid. */
    if (CAMERA->unk3D0->in_water == 1 && CAM_FIELD(CAMERA, s16, 0x73C) && CAM_FLOAT(0x360) != D_800A3720
        && CAMERA->unk2FC < CAM_FLOAT(0x360) + 5.0f) {
        CAMERA->unk2FC = CAM_FLOAT(0x360) + 5.0f;
        CAM_FLOAT(0x344) = 5.0f;
    }
}

#undef CAM_FLOAT
#undef CAM_FIELD
#undef CAMERA
