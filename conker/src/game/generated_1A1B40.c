#include <ultra64.h>

#include "structs.h"

extern s32 D_800BE9E4;

typedef struct {
    u32 texture;
    s32 phaseStep, fadeRate;
    s16 phase, speed, x, y, z, velocityX, velocityZ;
    s16 zero1A;
    u8 retained1C[3];
    s8 callbackIndex;
    s16 velocityY, accelerationY, width, height, remaining;
    u8 fadeStep, zero2B, red, green, blue, alpha;
    u8 retained30[4];
    s16 flags;
    u8 retained36[2];
} PlayerEffect15174690;
extern struct127 D_800CC2D0[26];
extern u32 D_8008CA4C;
extern f32 D_800A7160, D_800A7164;
f32 sinf(f32);
f32 cosf(f32);
s32 func_150ADA20(void);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

/* Spawn a sprite behind a dry player. Callback 5 advances its phase and fades it. */
void func_15174690(s32 player, s32 spread, s32 phaseStep, s32 phaseRange, s32 size,
                   s32 fadeRate, s32 verticalSpeed, s32 mode, s32 owner) {
    f32 angle, x, y, z;
    /* Keep the first signed draw separate from the reused stack slot. */
    s32 drawSlot[1];
    s32 firstDraw;
    PlayerEffect15174690 packet;
    struct127 *state = &D_800CC2D0[player];

    if (!state->in_water && D_800A7160 == state->unk118) {
        x = state->x_position;
        y = state->y_position + 5.0f;
        z = state->z_position;
        angle = state->unk40 * D_800A7164;
        x -= 10.0f * sinf(angle);
        z -= 10.0f * cosf(angle);
        if (spread) {
            drawSlot[0] = func_150ADA20();
            firstDraw = drawSlot[0];
            x += firstDraw % spread;
            drawSlot[0] = func_150ADA20();
            z += drawSlot[0] % spread;
        }
        if (phaseRange) {
            phaseStep += (u32)func_150ADA20() % (u32)phaseRange;
        }
        /* The factory copies 0x38 bytes. The original leaves the reserved fields untouched. */
        packet.texture = D_8008CA4C;
        packet.phaseStep = phaseStep;
        packet.fadeRate = fadeRate;
        packet.phase = 0;
        packet.speed = 256;
        packet.x = (s16)x;
        packet.y = (s16)y;
        packet.z = (s16)z;
        packet.velocityX = 0;
        packet.velocityZ = 0;
        packet.zero1A = 0;
        packet.callbackIndex = 5;
        packet.velocityY = verticalSpeed;
        packet.accelerationY = 0;
        packet.width = size;
        packet.height = size;
        packet.remaining = 512;
        packet.fadeStep = 0;
        packet.zero2B = 0;
        packet.red = 255;
        packet.green = 255;
        packet.blue = 255;
        packet.alpha = 255;
        packet.flags = 0;
        /* The caller passes a word. Retail reads its low byte from the argument slot. */
#if defined(__sgi) && !defined(__GNUC__)
        func_15167D84(&packet, 0, 0, -1, ((u8 *)&mode)[3], owner);
#else
        func_15167D84(&packet, 0, 0, -1, (u8)mode, owner);
#endif
    }
}

void func_15174920(u8 *arg0) {
    s32 remaining = arg0[0x3F];
    s32 motion;

    if (remaining >= 201) {
        remaining = 200;
    }
    remaining -= (u32)D_800BE9E4 * *(u32 *)(arg0 + 0x18);
    if (remaining < 0) {
        *(s16 *)(arg0 + 0x38) = 0;
        return;
    }

    motion = *(s32 *)(arg0 + 0x14);
    arg0[0x3F] = remaining;
    *(s16 *)(arg0 + 0x34) += motion;
    *(s16 *)(arg0 + 0x36) += (motion << 3) / 7;
}
