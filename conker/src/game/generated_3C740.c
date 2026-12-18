#include <ultra64.h>
#include "structs.h"
typedef struct {
    u32 flags;
    s16 count;
    u8 category;
    u8 pad7;
    s32 zero;
    s32 phase;
    u8 color[6];
    u8 pad16[2];
    u32 mode;
    u8 pad1C[12];
} RandomEffectDescriptor;
s32 func_151EF610(void);
struct210 *func_1513C5B0(s32, s32, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

#include "functions.h"
#include "variables.h"

/* Non-matching placeholders for the text-only asm slice asm/3C740.s. */

/* Spawn an effect with a signed random phase and fixed dimensions. */
struct210 *func_1500F290(f32 x, f32 y, f32 z) {
    RandomEffectDescriptor descriptor;
    s32 random;

    descriptor.category = 0x38;
    descriptor.zero = 0;
    random = func_151EF610();
    descriptor.phase = random % 0x1000 + 0x4000;
    descriptor.flags = 0x20014;
    descriptor.count = 1;
    descriptor.color[0] = 255;
    descriptor.color[1] = 255;
    descriptor.color[2] = 0;
    descriptor.color[3] = 0;
    descriptor.color[4] = 0;
    descriptor.color[5] = 255;
    descriptor.mode = 0x30001;
    return func_1513C5B0((s32)&descriptor, 0, 0, 0, x, y, z, 110.0f, 110.0f, 0, 0, 0, 255, 0);
}

void func_1500F378(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct04 *record = (struct04 *)func_151491F4(
        (s16)((func_150ADA20() & 0x7F) + 10), 1, -1, 1, 0, 10, 255, 0);

    if (record != NULL) {
        record->unk28 = arg0;
        record->unk2A = arg1;
        record->unk2C = arg2;
        record->unk2E = arg3;
        record->unk30 = 1;
    }
}


extern void *D_800D98D0[4];
typedef struct {
    s16 heading, unk02, unk04, unk06;
    f32 positionX, positionY, positionZ;
    f32 velocityX, velocityY, velocityZ;
    f32 unk20, unk24, unk28, unk2C, unk30, unk34;
    s16 unk38, unk3A;
    f32 unk3C, unk40;
    s16 unk44, unk46;
    s32 unk48, unk4C;
} MotionSetup1500F40C;
f32 func_150484A0(f32, f32);
void func_15189900(MotionSetup1500F40C *, u8);

/* Scene setup slot 8 retains four objects for cleanup. Each of the nine
 * effects uses an endpoint difference and a quarter-turn heading offset. */
void func_1500F40C(void) {
    MotionSetup1500F40C effect;

    func_1500F378(0x1612, -0x553, -0x2DC, -0x69F);
    func_1500F378(0x1633, -0x553, -0x3C2, -0x69F);
    D_800D98D0[0] = func_1500F290(4054.0f, -1692.0f, 0.0f);
    D_800D98D0[1] = func_1500F290(3890.0f, -1692.0f, -78.0f);
    D_800D98D0[2] = func_1500F290(4380.0f, -1692.0f, -664.0f);
    D_800D98D0[3] = func_1500F290(4218.0f, -1692.0f, -740.0f);

    /* The effect allocator copies all 0x50 bytes on each submission. */
    effect.unk48 = 3;
    effect.unk4C = 2;
    effect.unk02 = 18;
    effect.unk04 = -21;
    effect.unk06 = 15;
    effect.unk28 = 0;
    effect.unk2C = 0.240000024f;
    effect.unk30 = 2.0f;
    effect.unk34 = 6.0f;
    effect.unk20 = 7.0f;
    effect.unk24 = 10.0f;
    effect.unk38 = 155;
    effect.unk3A = 100;
    effect.unk3C = 0.497000009f;
    effect.unk40 = 0.315000027f;
    effect.unk44 = 41;
    effect.unk46 = 41;

    effect.positionX = 2686.0f;
    effect.positionZ = 2063.0f;
    effect.positionY = -1667.0f;
    effect.velocityX = 2810.0f - effect.positionX;
    effect.velocityY = 0.0f;
    effect.velocityZ = 1637.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionY = -1667.0f;
    effect.positionX = 2810.0f;
    effect.positionZ = 1637.0f;
    effect.velocityX = 2667.0f - effect.positionX;
    effect.velocityY = -1668.0f - effect.positionY;
    effect.velocityZ = 1236.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 2667.0f;
    effect.positionY = -1668.0f;
    effect.positionZ = 1236.0f;
    effect.velocityX = 2220.0f - effect.positionX;
    effect.velocityY = -1676.0f - effect.positionY;
    effect.velocityZ = 1025.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 1894.0f;
    effect.positionY = -1674.0f;
    effect.positionZ = 788.0f;
    effect.velocityX = 1841.0f - effect.positionX;
    effect.velocityY = -1677.0f - effect.positionY;
    effect.velocityZ = 557.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 1841.0f;
    effect.positionY = -1677.0f;
    effect.positionZ = 557.0f;
    effect.velocityX = 1594.0f - effect.positionX;
    effect.velocityY = -1678.0f - effect.positionY;
    effect.velocityZ = 455.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 1594.0f;
    effect.positionZ = 455.0f;
    effect.positionY = -1678.0f;
    effect.velocityX = 1400.0f - effect.positionX;
    effect.velocityY = 0.0f;
    effect.velocityZ = 613.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 1253.0f;
    effect.positionY = -1673.0f;
    effect.positionZ = 668.0f;
    effect.velocityX = 1075.0f - effect.positionX;
    effect.velocityY = -1682.0f - effect.positionY;
    effect.velocityZ = 572.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 1075.0f;
    effect.positionY = -1682.0f;
    effect.positionZ = 572.0f;
    effect.velocityX = 872.0f - effect.positionX;
    effect.velocityY = -1680.0f - effect.positionY;
    effect.velocityZ = 687.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);

    effect.positionX = 872.0f;
    effect.positionY = -1680.0f;
    effect.positionZ = 687.0f;
    effect.velocityX = 772.0f - effect.positionX;
    effect.velocityY = -1676.0f - effect.positionY;
    effect.velocityZ = 931.0f - effect.positionZ;
    effect.heading = (s16)(func_150484A0(effect.velocityX, effect.velocityZ) * 40.7436638f) - 64;
    func_15189900(&effect, 1);
}
