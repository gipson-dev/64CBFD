#include <ultra64.h>

/* Packed timer records from the retail CD5A0 code slice. */

typedef union {
    struct {
        u8 status;
        u8 pad1[3];
    } bytes;
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        /* Keep the status bits in byte zero on little-endian native builds. */
        u32 low:2;
        u32 kind:4;
        u32 running:1;
        u32 active:1;
        u32 reserved:24;
#else
        u32 active:1;
        u32 running:1;
        u32 kind:4;
        u32 reserved:26;
#endif
    } timer;
    u32 word;
} GeneratedCD5A0Flags;

typedef struct {
    GeneratedCD5A0Flags flags;
    u32 value;
    u32 unk8;
} GeneratedCD5A0Record;

extern GeneratedCD5A0Record D_800D3010[];

/* Clear the active bit and both counters in all ten records. */
void func_150A00F0(void) {
    s32 index;
    for (index = 0; index < 10; index++) {
        D_800D3010[index].flags.bytes.status &= (u16)~0x80;
        D_800D3010[index].value = 0;
        D_800D3010[index].unk8 = 0;
    }
}

extern u16 D_80088510[];
extern u16 D_8008851C[];
extern s32 D_800BE9E4;

/* Advance enabled timer records, consuming at most one period per update. */
void func_150A019C(void) {
    u32 limit;
    GeneratedCD5A0Record *record;
    s32 index;

    for (index = 0; index < 10; index++) {
        record = &D_800D3010[index];
        if (record->flags.timer.active && record->flags.timer.running == 1) {
            record->unk8 += (u32)D_800BE9E4;
            if (record->unk8 >= D_80088510[record->flags.timer.kind]) {
                record->unk8 -= D_80088510[record->flags.timer.kind];
                record->value++;
                if ((limit = D_8008851C[record->flags.timer.kind]) != 0) {
                    record->value %= limit;
                }
            }
        }
    }
}

/* Command 0xB claims an inactive timer and leaves it stopped. */
s32 func_150A0264(s32 index, const GeneratedCD5A0Record *request) {
    GeneratedCD5A0Record *record = &D_800D3010[index];

    if (record->flags.timer.active != 0) {
        return 0;
    }

    record->flags.timer.active = 1;
    record->flags.timer.running = 0;
    /* Read the kind before clearing the counter, even for an in-place request. */
    record->flags.timer.kind = request->value;
    record->value = 0;
    return 1;
}

/* Apply the record flag/value commands and report whether one was handled. */
s32 func_150A02D0(u32 index, s32 command, const s32 *payload) {
    extern u8 D_800D3014[];

    switch (command) {
        case 0:
            D_800D3010[index].flags.bytes.status = (D_800D3010[index].flags.bytes.status & ~0x40) | 0x40;
            return 1;
        case 1:
            D_800D3010[index].flags.bytes.status &= ~0x40;
            return 1;
        case 2:
            *(s32 *)(D_800D3014 + index * 12) = payload[2];
            return 1;
    }
    return 0;
}

s32 func_150A0374(s32 arg0, s32 arg1, s32 *arg2) {
    extern u8 D_800D3014[];

    if (arg1 == 3) {
        return *(s32 *) (D_800D3014 + arg0 * 12);
    }
    return 0;
}
