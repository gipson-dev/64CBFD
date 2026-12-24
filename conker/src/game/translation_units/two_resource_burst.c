#include <ultra64.h>
#include "game/actor_parts.h"

extern s32 D_800A4268[];
extern f32 D_800A4270[];

/* Submit a two-resource burst at the supplied position. */
void func_1513A5E0(Position161520 *position, u8 channel, s32 context) {
    Configuration161520 packet;

    packet.count = 7;
    packet.countRange = 7;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -50;
    packet.pitchRange = 27;
    packet.speed = 4.0f;
    packet.speedRange = 4.0f;
    packet.vertical = (-0.43f);
    packet.verticalRange = 0.272f;
    packet.lifetime = 25;
    packet.lifetimeRange = 40;
    packet.scale = 0.0201f;
    packet.scaleRange = 0.0201f;
    packet.spread = 20.187f;
    func_15152190(&packet, D_800A4268, D_800A4270, 2, 0.0f, 1, channel, context);
}
