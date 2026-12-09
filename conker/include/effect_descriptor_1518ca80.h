#ifndef EFFECT_DESCRIPTOR_1518CA80_H
#define EFFECT_DESCRIPTOR_1518CA80_H

#include <ultra64.h>

typedef struct {
    f32 x, y, z;
} EffectPosition1518CA80;

/* Both coordinate forms share the remaining effect parameters. */
typedef struct {
    EffectPosition1518CA80 position;
    s16 fixedPosition[3];
    u8 fraction12, fraction13, fraction14, retained15;
    s16 value16, value18, value1A, value1C, value1E, value20;
    s16 value22, value24, value26;
    u8 firstRGB[3], secondRGB[3], alpha, value2F;
    s8 value30;
    u8 flags;
} EffectDescriptor1518CA80;

u8 *func_1518CA80(EffectDescriptor1518CA80 *, u8);

#endif
