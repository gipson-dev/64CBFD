#include <ultra64.h>
#include "game/event_payload.h"
#include <string.h>

extern f32 D_800BE9A4;
extern f32 D_800A13B8;
extern f32 D_800A13BC;
extern f32 D_800A13C0;
extern f32 D_800A13C4;
extern s32 D_800BE9E8;
extern u8 *D_800DCDC4;
extern f32 D_800DCD90;
f32 func_150ADA68(void);
void func_1514470C(void *descriptor, void *position);
f32 *func_15144B34(s32 player);
s32 func_150ADA20(void);
void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);

#if defined(__sgi) && !defined(__GNUC__)
#define RETAIL_EVENT_LITERALS
#endif

/* Emit nearby type 0x37 children from a weighted descriptor list. */
void func_150E9178(u8 *record) {
    void *result;
    f32 limit;
#ifndef RETAIL_EVENT_LITERALS
    f32 first;
    f32 second;
#endif
    f32 parameter;
    EventPayload113D60 *payload;
    ExtendedEventPositionPayload113D60 child;
    EventWeightNode113D60 *node;
    f32 *origin;
    f32 fraction;
    f32 dx;
    f32 dy;
    f32 dz;

    origin = func_15144B34(D_800BE9E8);
    payload = (EventPayload113D60 *)(record + 0x28);
    fraction = func_150ADA68();
    payload->field08 += ((payload->field00 + fraction * payload->field04) * D_800BE9A4) * D_800DCD90;
    if (payload->field08 > 1.0f) {
#ifdef RETAIL_EVENT_LITERALS
        /* The four coefficients share the literal pool at D_800A13B8. */
        parameter = 99999.9f;
        limit = 1960000.0f;
#else
        parameter = D_800A13B8;
        second = D_800A13BC;
        first = D_800A13C0;
        limit = D_800A13C4;
#endif

        do {
            fraction = func_150ADA68();
            fraction *= D_800DCD90;
            node = (EventWeightNode113D60 *)D_800DCDC4;
            while (node->weight < fraction) {
                fraction -= node->weight;
                node = node->next;
            }
            func_1514470C(node->descriptor, &child.payload.position);
            dx = child.payload.position.x - origin[0];
            dy = child.payload.position.y - origin[1];
            dz = child.payload.position.z - origin[2];
            if ((dx * dx + dy * dy) + dz * dz < limit) {
                s16 duration;

                /* Retail leaves the reserved bytes unspecified. */
#ifdef RETAIL_EVENT_LITERALS
                child.payload.parameters.field00 = 0.19324f;
                child.payload.parameters.field04 = 0.31401f;
#else
                child.payload.parameters.field00 = first;
                child.payload.parameters.field04 = second;
#endif
                child.payload.parameters.field08 = 0.0f;
                child.field18 = parameter;
                child.field30 = 0;
                child.field34 = 0;
                child.field35 = 0;
                child.field38 = 0;
                duration = (u32)func_150ADA20() % 13 + 5;
                result = func_15149130(duration, -1, 0x37, -1,
                                      1, 0, 60, record[0xC], record[1]);
                if (result != NULL) {
                    memcpy((u8 *)result + 0x28, &child, 60);
                }
            }
            payload->field08 -= 1.0f;
        } while (payload->field08 > 1.0f);
    }
}
