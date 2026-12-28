#include <ultra64.h>
#include "libc/string.h"
#include "game/owner_position_effect.h"

/* Capture a source record, submit its descriptor, then retain its owner/position. */
void func_150F802C(OwnerEffectRecord150F802C *source, s16 parameter, u8 slot, s32 context) {
    OwnerEffectTail150F802C tail;
    OwnerEffectDescriptor150F802C descriptor;
    void *result;
    /* Retail stores 0x3CA3D70B, one float above 0.02f. */
    f32 extent = 0.0200000014f;

    tail.owner = source;
    tail.position[0] = source->position[0];
    tail.position[1] = source->position[1];
    tail.position[2] = source->position[2];
    tail.zero10 = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.extent[0] = extent;
    descriptor.extent[1] = extent;
    descriptor.direction[0] = source->direction[0];
    descriptor.direction[1] = source->direction[1];
    descriptor.direction[2] = source->direction[2];
    descriptor.unitScale[0] = 1.0f;
    descriptor.unitScale[1] = 1.0f;
    descriptor.unitScale[2] = 1.0f;
    descriptor.position[0] = source->position[0];
    descriptor.position[1] = source->position[1];
    descriptor.position[2] = source->position[2];
    descriptor.zeroVelocity[0] = 0.0f;
    descriptor.zeroVelocity[1] = 0.0f;
    descriptor.zeroVelocity[2] = 0.0f;
    descriptor.reference = D_800A5480;
    descriptor.zero4C = 0.0f;
    descriptor.flags = 0x980;
    descriptor.parameter = parameter;
    descriptor.resourceId = 47;
    descriptor.zero58 = 0;
    descriptor.zero5C = 0;
    descriptor.value60 = 255;
    descriptor.value61 = 20;
    descriptor.zero62 = 0;
    descriptor.zero63 = 0;
    descriptor.zero64 = 0;
    descriptor.zero65 = 0;
    descriptor.zero66 = 0;
    descriptor.zero67 = 0;
    descriptor.zero68 = 0;
    descriptor.zero6A = 0;
    descriptor.zero6C = 0;
    descriptor.zero70 = 0;
    descriptor.value72 = 1;
    descriptor.value74 = 255;
    descriptor.zero78 = 0;
    result = func_1513264C((u8 *)&descriptor, 3, 255, 0, 180, slot, context);
    if (result != 0) {
        memcpy((u8 *)result + 0x170, &tail, 20);
    }
}
