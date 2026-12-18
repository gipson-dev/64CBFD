#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Set up the strip descriptors and spawn records for this scene. */

void func_1500F9D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct04 *record = (struct04 *)func_151491F4(
        (s16)((func_150ADA20() & 0x7F) + 10), 1, -1, 1, 0, 10, 255, 0);

    if (record != NULL) {
        record->unk28 = arg0;
        record->unk2A = arg1;
        record->unk2C = arg2;
        record->unk2E = arg3;
        record->unk30 = arg4;
    }
}

typedef struct { f32 x1, y1, z1, x2, y2, z2; } StripEnds3CE80;
typedef struct {
    u8 id;
    StripEnds3CE80 ends;
    f32 scale;
    u8 flags;
} StripDescriptor3CE80;
extern StripEnds3CE80 D_80096320, D_80096338, D_80096350, D_80096368, D_80096380;
extern f32 D_800DCDA4, D_800DCDA8, D_800DCDAC, D_800DCDB0;
extern f32 D_800DCDB4, D_800DCDB8, D_800DCDBC, D_800DCDC0;
s32 func_151ACBD4(void *, s32);

void func_1500FA64(void) {
    StripDescriptor3CE80 desc;

    desc.flags = 0;
    desc.ends = D_80096320;
    desc.id = 1;
    desc.scale = fabsf(desc.ends.y1 - desc.ends.y2);
    func_151ACBD4(&desc, 0);

    desc.ends = D_80096338;
    desc.id = 2;
    desc.scale = fabsf(desc.ends.y1 - desc.ends.y2);
    func_151ACBD4(&desc, 0);

    desc.ends = D_80096350;
    desc.id = 3;
    desc.scale = fabsf(desc.ends.y1 - desc.ends.y2);
    func_151ACBD4(&desc, 0);

    /* Retail overwrites strip 4 with strip 5 before submitting the descriptor. */
    desc.ends = D_80096368;
    desc.id = 4;
    desc.scale = fabsf(desc.ends.y1 - desc.ends.y2);
    desc.ends = D_80096380;
    desc.id = 5;
    desc.scale = fabsf(desc.ends.y1 - desc.ends.y2);
    func_151ACBD4(&desc, 0);

    func_1500F9D0(-0x6E7, -0x46A, 0x421, -0x648, 1);
    func_1500F9D0(-0xA71, 0x71B, 0x82B, -0x602, 2);
    func_1500F9D0(-0x870, 0x36E, 0x4E1, -0x602, 2);
    func_1500F9D0(-0xBD5, 0x3F1, 0x659, -0x602, 2);
    func_1500F9D0(-0xE6B, -0x263, -0x427, -0x647, 1);

    /* Read the three color bytes at the symbol itself. */
    D_800DCDA4 = ((u8 *)&D_800DCD20)[0];
    D_800DCDA8 = ((u8 *)&D_800DCD20)[1];
    D_800DCDAC = ((u8 *)&D_800DCD20)[2];
    D_800DCDB0 = D_800DCD28[0];
    D_800DCDB4 = D_800DCD28[1];
    D_800DCDB8 = D_800DCD28[2];
    D_800DCDBC = D_800DCD3C;
    D_800DCDC0 = D_800DCD3D;
}
