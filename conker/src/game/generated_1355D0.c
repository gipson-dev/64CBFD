#include <ultra64.h>
#include "structs.h"

typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfiguration15108120;
extern s32 D_800A2430;
extern f32 D_800A2434, D_800A2438, D_800A243C, D_800A2440, D_800A2444;
s32 func_150ADA20(void);
void func_150E83AC(struct17 *, s16, u8, s32);
void func_15152190(BurstConfiguration15108120 *, s32 *, f32 *, s32, f32, u8, u8, s32);
void func_15136C3C(struct127 *, u8, u8, u8, u8, u8, u8, s32);

/* Submit the captured actor position, a raised burst and the actor event. */
void func_15108120(struct127 *source, u8 channel, s32 context) {
    struct17 position;
    struct17 raised;
    BurstConfiguration15108120 packet;

    position.unk0 = source->x_position;
    position.unk4 = source->y_position;
    position.unk8 = source->z_position;
    raised.unk0 = source->x_position;
    raised.unk4 = source->y_position + 30.0f;
    raised.unk8 = source->z_position;
    func_150E83AC(&position, (u32)func_150ADA20() % 201U + 500U, channel, context);
    packet.scaleRange = packet.scale = D_800A2438;
    packet.count = 15;
    packet.countRange = 8;
    packet.position = raised;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -64;
    packet.pitchRange = 41;
    packet.speed = 8.0f;
    packet.speedRange = 10.0f;
    packet.vertical = D_800A243C;
    packet.verticalRange = D_800A2440;
    packet.lifetime = 39;
    packet.lifetimeRange = 20;
    packet.spread = D_800A2444;
    func_15152190(&packet, &D_800A2430, &D_800A2434, 1, 40.0f, 0, channel, context);
    func_15136C3C(source, 1, 1, 1, 0, 0, channel, context);
}
