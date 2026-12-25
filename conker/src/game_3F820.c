#include <ultra64.h>

#include "functions.h"
#include "variables.h"

typedef struct {
    f32 unused0;
    f32 horizontalExtent;
    f32 verticalExtent;
    u8 opaqueC[0x174];
} ViewProjectionSetup15012370;

void func_15012370(void);
typedef struct {
    f32 x, y, z;
    u32 retainedC;
} DirectionSample150124A0;
typedef struct {
    u8 retained0[12];
    u8 heading;
    u8 retainedD[3];
} DirectionSampleConfig150124A0;
extern DirectionSample150124A0 D_800DCA30[30];
extern DirectionSampleConfig150124A0 D_8009F920[3];
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
    f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);

void func_150124A0(void);

/* Rebuild each active view's projection matrix from its half extents. */
void func_15012370(void) {
#define PROJECTION_VIEW(i) (((ViewProjectionSetup15012370 *)(u32)D_800BE628)[i])
    u8 index;
    f32 farPlane;

    index = 0;
    if (D_80082FA0 >= 0) {
        farPlane = D_80096560;
        do {
            func_151EF954(((f32 (*)[4][4])D_800DCC10)[index],
                -(PROJECTION_VIEW(index).horizontalExtent * 0.5f), (PROJECTION_VIEW(index).horizontalExtent * 0.5f),
                -(PROJECTION_VIEW(index).verticalExtent * 0.5f), (PROJECTION_VIEW(index).verticalExtent * 0.5f),
                1.0f, farPlane, 1.0f);
            index++;
        } while (index <= D_80082FA0);
    }
#undef PROJECTION_VIEW
}

void func_15012470(void) {
    D_80088750 = func_1518AADC(4, 300, 0);
}

/* Build three ten-ray sample rows, then attach the six-byte effect payload. */
void func_150124A0(void) {
    f32 headingX, headingZ, pitchY, pitchRadius;
    f32 scale;
    f32 hit[3];
    s16 heading, pitch;
    s32 index;
    f32 *outX, *outY, *outZ;
    s16 payload[3];
    struct260 *created;
    DirectionSampleConfig150124A0 *config;
    DirectionSample150124A0 *row;

    outX = &hit[0];
    outY = &hit[1];
    outZ = &hit[2];
    scale = D_80096570;
    row = D_800DCA30;
    config = D_8009F920;
    do {
        for (index = 0; index < 10; index++) {
            heading = (u32)func_150ADA20() % 13 + config->heading - 134;
            pitch = ((u32)func_150ADA20() & 15) - 10;
            headingX = func_151423D8(heading - 64);
            headingZ = func_151423D8(heading);
            pitchY = func_151423D8(pitch - 64);
            pitchRadius = func_151423D8(pitch);
            if (func_150AC9C0(0.0f, 300.0f, 0.0f,
                    (10.0f * pitchRadius) * headingX,
                    -10.0f * pitchY,
                    (10.0f * pitchRadius) * headingZ,
                    0, NULL, outX, outY, outZ, NULL, NULL, 0, 0.0f) == 0) {
                row[index].x = 0.0f;
                row[index].y = 0.0f;
                row[index].z = 0.0f;
            } else {
                row[index].x = hit[0] * scale;
                row[index].y = (hit[1] - 300.0f) * scale + 300.0f;
                row[index].z = hit[2] * scale;
            }
        }
        row += 10;
        config++;
    } while ((void *)row != (void *)D_800DCC10);
    payload[0] = 20;
    payload[1] = 50;
    payload[2] = 0;
    created = func_151491F4(300, -1, 7, 0, 0, 6, 255, 0);
    if (created != NULL) {
        memcpy((u8 *)created + 0x28, payload, sizeof(payload));
    }
}
