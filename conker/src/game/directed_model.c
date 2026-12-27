#include <ultra64.h>
#include <string.h>
#include "structs.h"

typedef struct {
    f32 field00, field04, field08, field0C;
    struct17 rotation, scale, position, velocity, angularVelocity;
    f32 field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 field78;
} DirectedModelDescriptor150B0094;

typedef struct { u8 *owner; u32 zero; } DirectedModelPayload150B0094;
extern f32 D_8009F7D8;
extern struct17 D_800A5480;
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
void func_15145974(struct17 *, f32 *, f32 *);
void *func_1513264C(u8 *, s32, s32, void *, s32, u8, s32);
u8 *func_151B7328(const void *, u8, s32, u8, s32);

/* Spawn a model along a nonzero direction, then attach its callback record. */
void func_150B0094(const struct17 *start, const struct17 *end, u8 priority, s32 context) {
    DirectedModelDescriptor150B0094 descriptor;
    struct17 direction;
    f32 length;
    f32 reciprocalLength;
    u8 *created;
    DirectedModelPayload150B0094 payload;
    u8 **attachment;

    payload.zero = 0;
    direction.unk0 = end->unk0 - start->unk0;
    direction.unk4 = end->unk4 - start->unk4;
    direction.unk8 = end->unk8 - start->unk8;
    if (func_15145128(&direction, &direction, &length, &reciprocalLength)) {
        descriptor.field00 = 1.0f;
        descriptor.field04 = 1.0f;
#ifdef __sgi
        descriptor.field0C = 0.7f;
        descriptor.field08 = 0.7f;
#else
        descriptor.field0C = D_8009F7D8;
        descriptor.field08 = D_8009F7D8;
#endif
        descriptor.position = *start;
        descriptor.velocity.unk0 = direction.unk0 * 80.0f;
        descriptor.velocity.unk4 = direction.unk4 * 80.0f;
        descriptor.velocity.unk8 = direction.unk8 * 80.0f;
        func_15145974(&descriptor.velocity, &descriptor.rotation.unk4, &descriptor.rotation.unk0);
        descriptor.scale.unk0 = 1.0f;
        descriptor.scale.unk4 = 1.0f;
        descriptor.scale.unk8 = 1.0f;
        descriptor.rotation.unk8 = 0.0f;
        descriptor.angularVelocity = D_800A5480;
        descriptor.field4C = 0.0f;
        descriptor.flags = 0x19A0;
        descriptor.duration = 300;
        descriptor.resource = 210;
        descriptor.field58 = 7;
        descriptor.spatialLeaf = NULL;
        descriptor.field60 = 255;
        descriptor.field61 = 8;
        descriptor.field62 = 0;
        descriptor.field63 = 0;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 2;
        descriptor.field6A = 0;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 255;
        descriptor.field78 = 0;
        created = func_1513264C((u8 *)&descriptor, 3, 255, NULL, 4, priority, context);
        if (created != NULL) {
            attachment = (u8 **)(created + 0x170);
            memcpy(attachment, &payload.zero, 4);
            payload.owner = created;
            *attachment = func_151B7328(&payload, 1, 8, priority, context);
        }
    }
}
