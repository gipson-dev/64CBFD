#include <ultra64.h>
#include "structs.h"
extern u8 D_80089470[];
extern u8 D_8009054C[];
extern s32 D_800DD220;
extern s32 D_800DD224;
extern u8 *D_800DD228;
extern u8 D_800DD230[];

s32 func_15094F70(s32, u8 *, s32, u8 *, s32, s32, s32, s32, s32);

/* Recovered C and remaining placeholders for the text-only slice asm/193E50.s. */

void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_150ADA20(void);
void func_15043D90(Mtx *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15043E68(Mtx *, f32, f32, f32, f32, f32, f32);
void func_1517E05C(s32, s32, s32);

/* Build three randomized transforms and publish their world origin. */
void func_151669A0(s32 x, s32 y, s32 z, f32 scale, u8 selector, s32 category) {
    u8 *created;
    s32 angle;
    s32 offset;
    Mtx *matrix;
    s32 randomStep;

    created = (u8 *)func_15167A68(13, category, 0xE0, 1, selector, 1);
    if (created != NULL) {
        created[0xD0] = 10;
        *(s16 *)(created + 0xD2) = x;
        *(s16 *)(created + 0xD4) = y;
        *(s16 *)(created + 0xD6) = z;
        *(f32 *)(created + 0xD8) = scale;
        angle = func_150ADA20() & 0x7F;
        offset = 0;
        matrix = (Mtx *)(created + 0x10);
        do {
            if (scale != 1.0f) {
                func_15043D90(matrix, 0.0f, (f32)angle, 0.0f,
                              scale, scale, scale, x, y, z);
            } else {
                func_15043E68(matrix, 0.0f, (f32)angle, 0.0f, x, y, z);
            }
            randomStep = func_150ADA20() & 0x3F;
            offset += 0x40;
            angle += randomStep;
            matrix++;
            angle += 90;
        } while (offset != 0xC0);
        func_1517E05C(x, y, z);
    }
}


typedef struct {
    u8 *texture;
    u32 renderSettings;
    s32 orientation;
    s16 phase, speed;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    s16 retained1A;
    u8 fractionX, fractionZ, fractionY;
    s8 callbackIndex;
    s16 velocityY, accelerationY;
    s16 width, height, remaining;
    s8 fadeStep;
    u8 retained2B;
    u8 red, green, blue, alpha;
    u8 environmentRed, environmentGreen, environmentBlue;
    u8 unidentified33;
    u16 flags;
    u8 unidentified36[2];
} TripleTransformParticlePacket;
extern u8 *D_8008CA4C[];
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);
void func_1516972C(struct102 *);

/* Advance the countdown and emit one particle from each stored transform. */
/* Emit three compact sprite packets from the stored transforms, then expire. */
void func_15166B50(struct102 *record) {
    f32 transform[4][4];
    f32 x;
    f32 y;
    f32 z;
    s32 offset;
    Mtx *matrix;
    u8 *state;

    state = (u8 *)record;
    if ((--state[0xD0]) == 5) {
        {
            TripleTransformParticlePacket packet;
            /* Retail leaves nine packet bytes uninitialized; do not clear them. */
            packet.texture = D_8008CA4C[0];
            packet.renderSettings = 0;
            packet.orientation = 4;
            packet.phase = 0;
            packet.velocityX = 0;
            packet.velocityZ = 0;
            packet.retained1A = 0;
            packet.callbackIndex = 5;
            packet.velocityY = 0;
            packet.accelerationY = 0;
            packet.width = (s32)(*(f32 *)(state + 0xD8) * 4000.0f);
            packet.height = (s32)(*(f32 *)(state + 0xD8) * 4000.0f);
            packet.remaining = 0x200;
            packet.fadeStep = 0;
            packet.retained2B = 0;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.alpha = 0xFF;
            packet.flags = 0;
            offset = 0;
            do {
                matrix = (Mtx *)(state + 0x10 + offset);
                guMtxL2F(transform, matrix);
                func_150A7960(transform, -400.0f, 10.0f, 0.0f, &x, &y, &z);
                packet.speed = (func_150ADA20() & 0x7F) + 85;
                packet.x = (s32)x;
                packet.y = (s32)y;
                packet.z = (s32)z;
                func_15167D84(&packet, 0, 0, -1, state[0xC], state[1]);
                offset += 0x40;
            } while (offset != 0xC0);
        }
    } else if (state[0xD0] == 0) {
        func_1516972C((struct102 *)state);
    }
}


extern Vtx D_8008B3E0[];
/* Draw the three stored transforms with countdown-driven texture coordinates. */
Gfx *func_15166D68(Gfx *output, void *record, s16 view) {
    u8 *state;
    s32 offset;
    s32 coordinate;
    Mtx *matrix;
    state = (u8 *)record;
    for (offset = 0; offset != 0xC0; offset += 0x40) {
        matrix = (Mtx *)(state + 0x10 + offset);
        gSPMatrix(output++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPVertex(output++, D_8008B3E0, 6, 0);
        /* Reload after the first two commands: output may alias the record. */
        coordinate = 0x2800 - ((state[0xD0] << 12) / 10);
        gSPModifyVertex(output++, 0, G_MWO_POINT_ST, ((u32)coordinate << 16) + 0x2000);
        gSPModifyVertex(output++, 1, G_MWO_POINT_ST, ((u32)coordinate << 16) + 0x2000);
        gSPModifyVertex(output++, 2, G_MWO_POINT_ST, ((u32)coordinate << 16) + 0x2400);
        gSPModifyVertex(output++, 3, G_MWO_POINT_ST, ((u32)(coordinate + 0x800) << 16) + 0x2000);
        gSPModifyVertex(output++, 4, G_MWO_POINT_ST, ((u32)(coordinate + 0x800) << 16) + 0x2000);
        gSPModifyVertex(output++, 5, G_MWO_POINT_ST, ((u32)(coordinate + 0x800) << 16) + 0x2400);
        gSP1Triangle(output++, 5, 3, 0, 0);
        gSP1Triangle(output++, 2, 5, 0, 0);
        gSP1Triangle(output++, 1, 4, 5, 0);
        gSP1Triangle(output++, 1, 5, 2, 0);
    }
    return output;
}

void func_15166F6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800DD228 = D_8009054C;
    func_15094F70(arg0, D_800DD228, D_800DD220, D_800DD230, 0, 0, 0, D_800DD224, 3);
}

/* Note 319: guarded expansion preserves retail's display-list cursor schedule. */
Gfx *func_15166FD8(Gfx *commands, u8 unused1, u8 unused2) {
    gSPMatrix(commands++, (Mtx *)D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return commands;
}
