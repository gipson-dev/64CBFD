#include <ultra64.h>

/* Non-matching placeholders for the text-only asm slice asm/130B40.s. */

s32 func_15103828();

void func_15103690(s32 arg0) {
    func_15103828();
}

typedef struct { f32 x, y, z; } Position130B40;
typedef struct {
    s32 count;
    s32 countRange;
    Position130B40 position;
    s16 angle;
    s16 angleRange;
    s16 pitch;
    s16 pitchRange;
    f32 speed;
    f32 speedRange;
    f32 vertical;
    f32 verticalRange;
    s16 lifetime;
    s16 lifetimeRange;
    f32 scale;
    f32 scaleRange;
    f32 spread;
} Configuration130B40;
typedef struct { s32 id; } Resource130B40;
typedef struct { f32 value; } Scale130B40;
extern Resource130B40 D_800A2350;
extern Scale130B40 D_800A2354;
extern f32 D_800A2358, D_800A235C, D_800A2360, D_800A2364, D_800A2368;
void func_15152190(Configuration130B40 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Submit a burst using local copies of the resource ID and scale. */
void func_151036B4(Position130B40 *position, u8 channel, s32 context) {
    Configuration130B40 packet;
    Resource130B40 resource = D_800A2350;
    Scale130B40 scale = D_800A2354;

    packet.count = 8;
    packet.countRange = 4;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -64;
    packet.pitchRange = 93;
    packet.speed = 8.0f;
    packet.speedRange = 4.0f;
    packet.vertical = D_800A2358;
    packet.verticalRange = D_800A235C;
    packet.lifetime = 20;
    packet.lifetimeRange = 10;
    packet.scale = D_800A2360;
    packet.scaleRange = D_800A2364;
    packet.spread = D_800A2368;
    func_15152190(&packet, &resource.id, &scale.value, 1, 0.0f, 1, channel, context);
}

s32 func_151037DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 0;
}
