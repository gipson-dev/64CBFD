#include <ultra64.h>

#include "functions.h"
#include "variables.h"

s32 allocate_memory(s32 size, s32 color, s32 side, s32 flags);

/* Convert the loaded 24-byte float records to 20-byte integer records. */
s32 func_15004FE0(s32 level) {
    struct161 *records = NULL;
    s32 remaining;
    s32 i = 0;

    remaining = func_1502B7F0((void **)&records, 3, 12, level, 3) / sizeof(struct161);
    D_800C6650 = (struct160 *)allocate_memory(remaining * sizeof(struct160), 1, 1, 0);
    D_800C6654 = remaining;
    while (remaining > 0) {
        D_800C6650[i].unk0 = records[i].unk0;
        D_800C6650[i].unk2 = records[i].unk4;
        D_800C6650[i].unk4 = records[i].unk8;
        D_800C6650[i].unk6 = 0;
        D_800C6650[i].unk8 = records[i].unkC * records[i].unkC;
        D_800C6650[i].unkC = records[i].unk10;
        D_800C6650[i].unkE = records[i].unk0 + records[i].unkC;
        D_800C6650[i].unk10 = records[i].unk0 - records[i].unkC;
        D_800C6650[i].unk12 = records[i].unk14;
        remaining--;
        i++;
    }
    if (records != NULL) {
        func_10004074(records);
    }
    return i;
}
