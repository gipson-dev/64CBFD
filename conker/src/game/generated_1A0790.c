#include <ultra64.h>

/* Environment snapshots, preset selection and fixed-point blending. */

typedef struct {
    u16 fallbackValue;
    u16 selectedValue;
    u8 retained04[0x36];
    s16 firstRange;
    s16 secondRange;
    s16 thirdRange;
    s16 fourthRange;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    s8 value;
} Generated1A0790State;

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u16 firstRange;
    u16 secondRange;
    u16 thirdRange;
    u16 fourthRange;
    s16 selectedValue;
    s16 fallbackValue;
} EnvironmentSnapshot151732E0;

extern Generated1A0790State *D_800B0DF0;
extern EnvironmentSnapshot151732E0 D_8008CC70[9];
extern s8 D_800DD2E0;
void func_151733E4(s32, s32, s32, s32, s32);

/* Snapshot the live environment and select its initial provider row. */
void func_151732E0(s32 context) {
    s16 secondRange;
    s8 selection;

    secondRange = D_800B0DF0->secondRange;
    if (((u32)secondRange == (u32)D_800B0DF0->fourthRange) && (secondRange == 0)) {
        D_800B0DF0->fourthRange = 100;
    }
    D_8008CC70[0].red = D_800B0DF0->red;
    D_8008CC70[0].green = D_800B0DF0->green;
    D_8008CC70[0].blue = D_800B0DF0->blue;
    D_8008CC70[0].alpha = D_800B0DF0->alpha;
    D_8008CC70[0].firstRange = D_800B0DF0->firstRange;
    D_8008CC70[0].secondRange = D_800B0DF0->secondRange;
    D_8008CC70[0].thirdRange = D_800B0DF0->thirdRange;
    D_8008CC70[0].fourthRange = D_800B0DF0->fourthRange;
    D_8008CC70[0].selectedValue = D_800B0DF0->selectedValue;
    D_8008CC70[0].fallbackValue = D_800B0DF0->fallbackValue;
    if (D_800B0DF0->value != -1) {
        D_800DD2E0 = 1;
        selection = D_800B0DF0->value;
        func_151733E4(selection, selection, context, 0, -1);
        return;
    }
    D_800DD2E0 = 0;
    func_151733E4(0, 0, context, 0, -1);
}

s32 func_151733D8(s32 arg0, s32 arg1) {
    return arg0;
}

extern u8 D_800DD2E4[];
extern u16 D_800DD2EC, D_800DD2EE, D_800DD2E8, D_800DD2EA;
extern s16 D_800DD2F0, D_800DD2F2, D_800DD2F4;
s8 func_15173994(s32);

/* Resolve both selectors before writing. A destination of -1 updates the
 * live environment. Each signed -1 field inherits its own scene default. */
void func_151733E4(s32 first, s32 second, s32 context, s32 mix, s32 destination) {
    s32 *selection;
    s32 i;
    u8 *color;
    s16 a, b;
    s32 x, y;
    u16 *r1, *r2, *r3, *r4;
    s16 *selected, *fallback;

    D_800DD2F0 = mix;
    if (destination == -1) {
        color = D_800DD2E4;
        r1 = &D_800DD2EC;
        r2 = &D_800DD2EE;
        r3 = &D_800DD2E8;
        r4 = &D_800DD2EA;
        selected = &D_800DD2F2;
        fallback = &D_800DD2F4;
    } else {
        color = (u8 *)&D_8008CC70[destination];
        r1 = &D_8008CC70[destination].firstRange;
        r2 = &D_8008CC70[destination].secondRange;
        r3 = &D_8008CC70[destination].thirdRange;
        r4 = &D_8008CC70[destination].fourthRange;
        selected = &D_8008CC70[destination].selectedValue;
        fallback = &D_8008CC70[destination].fallbackValue;
    }
    for (i = 0; i < 2; i++) {
        selection = i == 0 ? &first : &second;
        switch (*selection) {
            case 124: *selection = 1; break;
            case 125: *selection = 2; break;
            case 126: *selection = func_15173994(context); break;
            case 127: *selection = 2; break;
        }
    }
    for (i = 0; i < 4; i++) {
        x = ((u8 *)&D_8008CC70[first])[i];
        y = ((u8 *)&D_8008CC70[second])[i];
        color[i] = (y - x) * mix / 4096 + x;
    }
    *r1 = (D_8008CC70[second].firstRange - D_8008CC70[first].firstRange) * mix / 4096 + D_8008CC70[first].firstRange;
    *r2 = (D_8008CC70[second].secondRange - D_8008CC70[first].secondRange) * mix / 4096 + D_8008CC70[first].secondRange;
    *r3 = (D_8008CC70[second].thirdRange - D_8008CC70[first].thirdRange) * mix / 4096 + D_8008CC70[first].thirdRange;
    *r4 = (D_8008CC70[second].fourthRange - D_8008CC70[first].fourthRange) * mix / 4096 + D_8008CC70[first].fourthRange;
    a = D_8008CC70[first].selectedValue == -1 ? (s16)D_800B0DF0->selectedValue : D_8008CC70[first].selectedValue;
    b = D_8008CC70[second].selectedValue == -1 ? (s16)D_800B0DF0->selectedValue : D_8008CC70[second].selectedValue;
    *selected = (b - a) * mix / 4096 + a;
    a = D_8008CC70[first].fallbackValue == -1 ? (s16)D_800B0DF0->fallbackValue : D_8008CC70[first].fallbackValue;
    b = D_8008CC70[second].fallbackValue == -1 ? (s16)D_800B0DF0->fallbackValue : D_8008CC70[second].fallbackValue;
    *fallback = (b - a) * mix / 4096 + a;
}

extern u8 *D_800DBFF0;
extern u8 D_800DBEA8[];

/* Publish the selected three-byte state after updating its provider. */
void func_151738C4(s32 context) {
    u8 *state;

    if (D_800B0DF0->value == -1) {
        if (*(u32 *)(D_800DBFF0 + 0x5F0) & 1) {
            func_151733E4(6, 6, context, 0, -1);
            D_800DBEA8[0] = D_800DD2E4[0];
            D_800DBEA8[1] = D_800DD2E4[1];
            D_800DBEA8[2] = D_800DD2E4[2];
        } else {
            func_151733E4(0, 0, context, 0, -1);
            state = (u8 *)D_800B0DF0;
            D_800DBEA8[0] = state[5];
            D_800DBEA8[1] = state[6];
            D_800DBEA8[2] = state[7];
        }
    }
}

s8 func_15173994(s32 arg0) {
    return D_800B0DF0->value;
}
