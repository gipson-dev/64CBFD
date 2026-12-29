#include <ultra64.h>
#include "game/event_payload.h"
#include <string.h>

extern f32 D_800BE9A4;
extern f32 D_800A1384;
extern f32 D_800A1388;
extern f32 D_800A138C;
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

/* Emit type 0x34 children near the current player from the weighted list. */
void func_150E8B1C(u8 *record) {
    void *result;
    f32 limit;
    f32 first;
    f32 second;
    EventPositionPayload113D60 child;
    EventPayload113D60 *payload;
    EventWeightNode113D60 *node;
    f32 *origin;
    f32 fraction;
    f32 dx;
    f32 dy;
    f32 dz;

    origin = func_15144B34(D_800BE9E8);
    fraction = func_150ADA68();
    /* Keep the payload address in its own register for IDO. */
    payload = (EventPayload113D60 *)((size_t)record - (-0x28));
    payload->field08 += ((payload->field00 + fraction * payload->field04) * D_800BE9A4) * D_800DCD90;
    if (payload->field08 > 1.0f) {
        /* Snapshot the parameters together before any selection callbacks. */
#ifdef RETAIL_EVENT_LITERALS
        second = 1.04651f;
        first = 0.31712f;
        limit = 3240000.0f;
#else
        second = D_800A1384;
        first = D_800A1388;
        limit = D_800A138C;
#endif
        do {
            fraction = func_150ADA68();
            fraction *= D_800DCD90;
            node = (EventWeightNode113D60 *)D_800DCDC4;
            while (node->weight < fraction) {
                fraction -= node->weight;
                node = node->next;
            }
            func_1514470C(node->descriptor, &child.position);
            dx = child.position.x - origin[0];
            dy = child.position.y - origin[1];
            dz = child.position.z - origin[2];
            if ((dx * dx + dy * dy) + dz * dz < limit) {
                s16 duration;

                child.parameters.field00 = first;
                child.parameters.field04 = second;
                child.parameters.field08 = 0.0f;
                duration = (u32)func_150ADA20() % 13 + 5;
                result = func_15149130(duration, -1, 0x34, -1,
                                      1, 0, 24, record[0xC], record[1]);
                if (result != NULL) {
                    memcpy((u8 *)result + 0x28, &child, 24);
                }
            }
            payload->field08 -= 1.0f;
        } while (payload->field08 > 1.0f);
    }
}
