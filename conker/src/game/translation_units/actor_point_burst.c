#include <ultra64.h>
#include "game/actor_parts.h"
extern f32 D_800A4954, D_800A4958, D_800A495C;
extern s32 D_800A4260;
extern f32 D_800A4264;

/* Submit a copied position and fixed effect parameters for this channel. */
void func_1513A48C(Position161520 *position, u8 channel, s32 context) {
    Configuration161520 packet;
    f32 scale = 0.07f;

    packet.count = 8;
    packet.countRange = 4;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -55;
    packet.pitchRange = 32;
    packet.speed = 10.0f;
    packet.speedRange = 9.0f;
    packet.vertical = D_800A4954;
    packet.verticalRange = D_800A4958;
    packet.lifetime = 40;
    packet.lifetimeRange = 20;
    packet.scale = scale;
    packet.scaleRange = scale;
    packet.spread = D_800A495C;
    func_15152190(&packet, &D_800A4260, &D_800A4264, 1, 0.0f, 1, channel, context);
}
