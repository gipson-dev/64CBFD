#include <ultra64.h>
extern s16 D_80087290;
extern u8 *D_800D2350;
extern u8 D_800D2358;
extern u8 D_800D237C[];
extern f32 D_800D2360[];
extern f32 D_8009D9C0;
extern f32 D_8009D9C4;
extern f32 D_8009D9C8;

/* Build category height boundaries and report overlapping adjacent ranges. */
s32 func_15085BE8(void) {
    s32 overlap = 0;
    s32 i;
    u8 category, next, current;
    f32 upper, height;
    f32 lower;
    f32 minimum[6];
    f32 maximum[6];

    /* Start each range inverted so the first sample sets both bounds. */
#if defined(__sgi) && !defined(__GNUC__)
    lower = -10000.0f;
    upper = 10000.0f;
#else
    lower = D_8009D9C0;
    upper = D_8009D9C4;
#endif
    for (i = 0; i < 6; i++) {
        minimum[i] = upper;
        maximum[i] = lower;
    }
    for (i = 0; i < D_80087290; i++) {
        category = D_800D2350[i * 16 + 6];
        height = (f32)*(s16 *)(D_800D2350 + i * 16 + 2);
        if (height < minimum[category]) {
            minimum[category] = height;
        }
        if (maximum[category] < height) {
            maximum[category] = height;
        }
    }
    D_800D2358 = 0;
    for (i = 0; i < 6; i++) {
        if (minimum[i] <= maximum[i]) {
            D_800D237C[D_800D2358] = i;
            D_800D2358++;
        }
    }
    /* The compact list can skip empty categories between adjacent ranges. */
    for (i = 0; i < D_800D2358 - 1; i++) {
        current = D_800D237C[i];
        /* Sequence both bounds before storing their midpoint. */
        next = D_800D237C[i + 1],
        lower = minimum[next],
        upper = maximum[current],
        D_800D2360[i] = (lower + upper) * 0.5f;
        if (lower < upper) {
            overlap = 1;
        }
    }
#if defined(__sgi) && !defined(__GNUC__)
    D_800D2360[i] = 100000.0f;
#else
    D_800D2360[i] = D_8009D9C8;
#endif
    return overlap;
}
