#include <ultra64.h>
#include "functions.h"
#include "variables.h"

void func_15008E00(void) {
    D_800DDE50 = (u8)0;
}

typedef struct {
    f32 x, y, z;
} SampleVector;

typedef struct {
    u8 pad[0x14];
    s16 initialValue;
    u8 pad16;
    u8 state;
} SampleSource;

extern u8 D_800DDE54[];
extern SampleVector *D_800DDE60[];
extern SampleSource D_8008D050[];
s32 allocate_memory(s32, s32, s32, s32);

/* Register the source in the next slot and seed the last of forty vectors. */
void func_15008E10(s32 source) {
    s32 i;

    D_800DDE54[D_800DDE50] = source;
    D_800DDE60[D_800DDE50] = (SampleVector *)allocate_memory(40 * sizeof(SampleVector), 1, 0, 0);
    for (i = 0; i < 40; i++) {
        D_800DDE60[D_800DDE50][i].x = 0.0f;
        D_800DDE60[D_800DDE50][i].z = D_800DDE60[D_800DDE50][i].y = D_800DDE60[D_800DDE50][i].x;
    }
    D_800DDE60[D_800DDE50][39].z = D_8008D050[source].initialValue;
    D_8008D050[source].state = 0;
    D_800DDE50++;
}
