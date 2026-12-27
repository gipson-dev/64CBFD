#include <ultra64.h>
#include "functions.h"
#include "variables.h"

extern f32 D_8009962C, D_80099630;
/* Clear the object and initialize defaults around the original helpers. */
void func_1505F188(struct127 *object) {
    u32 *cursor = (u32 *)object;
    u32 *end = (u32 *)((u8 *)object + 0x32C);
    f32 unit;
    f32 base;
    while ((u32)cursor < (u32)end) {
        *cursor++ = 0;
    }
    unit = 1.0f;
#ifdef __sgi
    base = -10000.0f;
#else
    base = D_8009962C;
#endif
    ((u8 *)object)[0x2FD] = 2;
    *(s16 *)((u8 *)object + 0x38) = -10000;
    object->xz_scale = unit;
    object->y_scale = unit;
    object->unk118 = base;
    object->unk180 = base;
    object->gravity = D_80099630;
    ((u8 *)object)[0x1DC] = 255;
    object->unk127 = 255;
    object->unk84.uh = 65535;
    object->unk13F = 255;
    *(u8 **)((u8 *)object + 0x2C4) = (u8 *)object + 4;
    ((u8 *)object)[0x2C8] = 1;
    object->unk2C9 = 1;
    object->id = 255;
    object->unk2CB = 50;
    object->unk48 = unit;
    object->unk6E = (u32)func_150ADA20() % 50U + 50;
    func_150615DC(object);
    ((u8 *)object)[0x1DD] = 255;
    ((u8 *)object)[0x1DE] = 255;
    ((u8 *)object)[0x1DF] = 255;
    *(s16 *)((u8 *)object + 0x18C) = 0;
    *(s16 *)((u8 *)object + 0x18E) = 0;
    *(s16 *)((u8 *)object + 0x190) = 0;
    *(s16 *)((u8 *)object + 0x192) = 0;
    *(s16 *)((u8 *)object + 0x194) = 0;
    *(s16 *)((u8 *)object + 0x196) = 10;
    *(s16 *)((u8 *)object + 0x198) = 10;
    *(s16 *)((u8 *)object + 0x19A) = 0;
    *(s16 *)((u8 *)object + 0x19C) = 0;
}
