#include <ultra64.h>
#include <string.h>

typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 field40, field44, field48, field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    u8 *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[6];
} TemplateDescriptor150121C0;

void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_80096550[3];
extern u8 D_80089470[64];

/* Create the template instance, attach its source word and copy both matrices.
 * Reserved descriptor bytes retain their incoming stack contents in retail. */
void func_150121C0(s32 sourceWord) {
    s32 index;
    TemplateDescriptor150121C0 descriptor;
    s32 payload;
    u8 *created;

    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    descriptor.field08 = 1.0f;
    descriptor.field0C = 1.0f;
    descriptor.rotation[0] = 0.0f;
    descriptor.rotation[1] = 0.0f;
    descriptor.rotation[2] = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.position[0] = 0.0f;
    descriptor.position[1] = 0.0f;
    descriptor.position[2] = 0.0f;
    descriptor.velocity[0] = 0.0f;
    descriptor.velocity[1] = 0.0f;
    descriptor.velocity[2] = 0.0f;
    descriptor.field40 = 0.0f;
    descriptor.field44 = 0.0f;
    descriptor.field48 = 0.0f;
    descriptor.field4C = 0.0f;
    descriptor.flags = 0xC0500;
    descriptor.duration = 300;
    descriptor.resource = 33;
    payload = sourceWord;
    descriptor.field58 = 0;
    func_1510F800(0);
    descriptor.spatialLeaf = func_1510FD20((s32)D_80096550[0], (s32)D_80096550[2]);
    descriptor.field60 = 255;
    descriptor.field61 = 0;
    descriptor.field62 = 6;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 3;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 255;
    created = func_15132A4C(&descriptor, 0, 0, 4, 255, 1);
    if (created != NULL) {
        memcpy(created + 0x170, &payload, 4);
        index = 0;
        do {
            memcpy(created + 0x90 + index * 0x40, D_80089470, 0x40);
            index++;
        } while ((index = (u8)index) < 2);
    }
}
