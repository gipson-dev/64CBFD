#include <ultra64.h>

extern f32 fabsf(f32);
#if defined(__sgi) && !defined(__GNUC__)
#pragma intrinsic (fabsf)
#define FADE151CDB94(value) ((u8)(u32)(value))
#else
/* The guest unsigned conversion yields all ones on invalid input. */
static u8 fadeLevel151CDB94(f32 value) {
    return (value > -1.0f && value < 4294967296.0f) ? (u8)(u32)value : 255;
}
#define FADE151CDB94(value) fadeLevel151CDB94(value)
#endif

typedef struct {
    u8 private00[4];
    f32 height;
    u8 private08[12];
    s16 level;
    u8 private16[6];
} HeightSample151CDB94;

/* Fade the ends of the sample ring by height, leaving the interior at full intensity. */
s32 func_151CDB94(u8 *base) {
    HeightSample151CDB94 *records = *(HeightSample151CDB94 **)(base + 0x94);
    HeightSample151CDB94 *first, *sample;
    s32 index;
    f32 span, inverse, offset, endScale, startScale;

    /* +0x2D is the oldest entry. +0x2E points to the next free slot. */
    if (*(s8 *)(base + 0x2C) <= 0) return 1;
    index = *(s8 *)(base + 0x2E) - 1;
    if (index < 0) index = base[0x25] - 1;
    first = &records[*(s8 *)(base + 0x2D)];
    sample = &records[index];
    span = fabsf(sample->height - first->height);
    if (span == 0.0f) return 1;

    /* Only the span is absolute. Each offset keeps its sign. */
    inverse = 1.0f / span;
    endScale = inverse * 10.0f;
    index = *(s8 *)(base + 0x2D);
    /* Rise over the first 19.7% of the span and fall over the last 10%. */
    startScale = inverse * 5.076141834f;
    do {
        sample = &records[index];
        offset = sample->height - first->height;
        sample->level = 255;
        if (offset < span * 0.1970000118f) {
            sample->level = FADE151CDB94(offset * startScale * 255.0f);
        } else if (span - span * 0.1f < offset) {
            sample->level = FADE151CDB94((span - offset) * endScale * 255.0f);
        }
        index++;
        if (index >= base[0x25]) index = 0;
    } while (index != *(s8 *)(base + 0x2E));
    return 1;
}
#undef FADE151CDB94
