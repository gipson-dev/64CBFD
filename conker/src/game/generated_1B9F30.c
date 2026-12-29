#include <ultra64.h>
#include "effect_descriptor_1518ca80.h"

/* Recovered particle request and position update for asm/1B9F30.s. */

typedef struct {
    u8 pad0[0x14];
    s32 packedOffset;
    u8 pad18[0x1C];
    s16 x;
    s16 y;
    s16 z;
    u8 pad3A;
    u8 callback;
} Generated1B9F30Record;

extern void (*D_8008D5D0[])(Generated1B9F30Record *);

typedef EffectDescriptor1518CA80 EffectDescriptor1B9F30;

typedef struct {
    void *texture;
    u32 packed;
    s32 zero8;
    s16 zeroC, scale;
    s16 position[3], value16, value18, zero1A;
    u8 fractionX, fractionZ, fractionY, kind;
    s16 value20, value22, value24, value26, value28;
    s8 value2A;
    u8 flags;
    u8 firstRGB[3], value2F, secondRGB[3];
    s16 state;
} EffectPacket1B9F30;

extern void *D_8008CA4C;
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

/* Build the full copied packet and return its allocated particle. */
u8 *func_1518CA80(EffectDescriptor1B9F30 *input, u8 useFloatPosition) {
    EffectPacket1B9F30 packet;
    u8 alpha;

    alpha = input->alpha;
    packet.firstRGB[0] = (input->firstRGB[0] * alpha) >> 8;
    packet.firstRGB[1] = (input->firstRGB[1] * alpha) >> 8;
    packet.firstRGB[2] = (input->firstRGB[2] * alpha) >> 8;
    packet.secondRGB[0] = (input->secondRGB[0] * alpha) >> 8;
    packet.secondRGB[1] = (input->secondRGB[1] * alpha) >> 8;
    packet.secondRGB[2] = (input->secondRGB[2] * alpha) >> 8;
    packet.value28 = input->value26;
    packet.value2F = input->value2F;
    packet.value2A = input->value30;
    packet.texture = D_8008CA4C;
    packet.zeroC = 0;
    packet.scale = 0x100;
    if (useFloatPosition == 1) {
        packet.position[0] = (s32)input->position.x;
        packet.position[1] = (s32)input->position.y;
        packet.position[2] = (s32)input->position.z;
        /* Truncate to fixed point, then keep only the fractional byte. */
        packet.fractionX = (u16)(s32)(input->position.x * 256.0f);
        packet.fractionY = (u16)(s32)(input->position.y * 256.0f);
        packet.fractionZ = (u16)(s32)(input->position.z * 256.0f);
    } else {
        packet.position[0] = input->fixedPosition[0];
        packet.position[1] = input->fixedPosition[1];
        packet.position[2] = input->fixedPosition[2];
        packet.fractionX = input->fraction12;
        packet.fractionY = input->fraction14;
        packet.fractionZ = input->fraction13;
    }
    packet.value16 = input->value1E;
    packet.value18 = input->value20;
    packet.value20 = input->value22;
    packet.value22 = input->value24;
    packet.kind = 9;
    packet.state = 1;
    packet.value24 = input->value16;
    packet.value26 = input->value18;
    packet.packed = (u32)(s32)input->value1A << 16;
    packet.packed += input->value1C;
    packet.flags = input->flags;
    packet.zero1A = 0;
    packet.zero8 = 0;
    return func_15167D84(&packet, 0, 0, -1, 255, 1);
}

void func_1518CCA8(Generated1B9F30Record *record) {
    u32 packedOffset = record->packedOffset;
    s32 callback;

    /* Apply the two halfwords independently so Y cannot carry into X. */
    record->x = (s16)(record->x + ((u32)(packedOffset & 0xFFFF0000) >> 16));
    record->y = (s16)(record->y + (u16)packedOffset);
    if (record->z == 0) {
        callback = record->callback & 0xF;
        if (callback != 0) {
            D_8008D5D0[callback](record);
        }
    }
}
