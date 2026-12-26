#include <ultra64.h>
#include "structs.h"
#include <PR/sched.h>

void func_15020878(s32, s32, s32);

extern u8 D_800C35C3, D_800C3683;
void func_15169040(s32, u8);
void func_150235DC(struct127 *);
void func_150233E4(void);
void func_1501EA18(s32);
void func_1510B32C(s32, f32, f32, f32);

/* Inline camera-command storage; the unused tail retains the other command views. */
typedef struct {
    s32 active;
    s32 group;
    f32 adjustment08;
    f32 commandValue;
    s32 commandMode;
    f32 x, y, z;
    f32 zero20;
    f32 angle24;
    f32 heading28;
    f32 adjustment2C, adjustment30, adjustment34;
    u8 retained38[0x28];
} SequenceCameraSetup49D30;
extern SequenceCameraSetup49D30 D_800C3600;
extern struct108 *D_800DBFF0;
extern u8 D_800C3671;
extern f32 D_800969C4, D_800969C8;
void func_1512D560(u8 *, s32, void *);
void func_150227BC(s32);
void func_150228E4(s32);


extern f32 D_800969D0, D_800969D4, D_800969D8, D_800969DC;
f32 func_150484A0(f32, f32);
s32 func_1501FFE8(f32 (*)[3], u8 *, s32, s32);
typedef struct {
    s16 x, y, z;
    u16 flag;
} SequenceFrameKey49D30;


extern u8 D_800BE9C0, D_800BE617, D_800BEBA0;
extern s16 D_800BEAA8;
extern s32 D_80082FA0;
extern Gfx *D_800BE9C8[], *D_800BE9D0, *D_800BE9D8[];
extern OSScTask *D_800BEAD4, D_800BEAD8[];
extern u64 D_100290D0[], D_100291A0[], D_800C1060[], D_800BEBB0[], D_800CBE10[], D_8003A5E8[];
extern u64 *D_800BEAD0, *D_800BEB9C, *D_80038090, *D_80038094;
extern void *D_8002AAE8[];
extern OSMesgQueue D_8003B1E8, D_800BEA10;
extern OSScMsg D_800BEA68[];
void func_1501A39C(void);
/* Each row is text start/end, then data start/end, relative to the ROM base. */
extern s32 D_80084078[];
extern struct104 *D_800B0DF0;
extern s32 D_800BEB98;
extern s8 D_80084070, D_80084074;
extern u8 D_2D4B0[];
s32 func_10004514(s32 devAddr, void *dramAddr, u32 size, s32 block);

void func_1501CC3C(void);

extern u16 *D_800C35C8[];
extern u8 *D_800C35F0[];
u8 *func_15083E90(u8);
void func_1507E7E4(u8 *, u8, u8, u16, s32);

extern void (*D_80086014[])(s32);
extern f32 D_800C3594;
extern f32 D_800C35A0;
extern s16 D_800C358C[];
extern s16 D_800C3598[];
extern u8 D_800C3663;
extern u16 *D_800C35D8[];
extern u8 D_800C363A[];
extern u8 *D_800C3960[][30];

typedef struct {
    u8 pad00[0xA];
    s16 maximum;
    u8 pad0C[6];
    s16 overrideValue;
} RecordMaximum49D30;
extern s32 D_800C3640[];
extern RecordMaximum49D30 *D_800C3688[][30];
extern u16 *D_800C35D0[];
extern u8 *D_800C3778[][30];

extern s32 D_800C35B8[], D_800C35B0[];
extern u8 D_800C35C0[], D_800C35EA[];
extern u8 D_800C3654[], D_800C3656[], D_800C3658[], D_800C365A[];
extern u8 D_800C365C[], D_800C365E[], D_800C3660[];
extern u8 D_800C35F8, D_800C3638, D_800C3662, D_800C3C8C, D_800C3C8D;
extern u8 D_800C35C2, D_800C3A58, D_800C3C8B, D_800C3680, D_800C3672, D_800C3C9D, D_8008FD84;
extern s8 D_800C3C8A;
extern s16 D_800C3C8E, D_800C3C9E;
extern s32 D_800C367C;
extern void *D_800C3D50;
extern f32 D_800C3648, D_800C364C, D_800C3650, D_800C35A4, D_800C3674, D_800C3678;
extern f32 D_800969C0;
void func_150233BC(void);

typedef struct {
    u16 activeCount;
    u16 fallbackCount;
    u16 preferredCount;
    u16 auxiliaryCount;
} SequenceHeader49D30;
typedef struct {
    u8 *data;
    u32 bytes;
} SequenceDescriptor49D30;
typedef struct {
    f32 duration;
    u32 *items;
    f32 coefficients[4][3];
    u8 *scratch;
    u8 cachedFrame;
    u8 pad3D[3];
} SequenceRuntime49D30;
extern u8 D_800C35C4, D_800C35C5, D_800C35E8[], D_800C3C90, D_800C3C98;
extern s8 D_800C35A8;
extern s32 D_800BE9F0, D_800C3C94;
extern u8 **D_800C35E0[];
extern SequenceRuntime49D30 *D_800C3A50[];
extern u8 *D_800C3958[], *D_800C3868[][30];
extern s16 D_800C3C9A;
#include "actor_commands.h"
extern void (*D_800840FC[])(s32, s32, s32, s32);
s32 allocate_memory(s32, s32, s32, s32);
void func_1501C730(s32, s32, s32, s32, s32);
void func_15022BA4(s32);
void func_15020388(s32, s32);
s32 func_150238D0();
void func_15022234(s32);
void func_15022248(s32);
void func_1501E81C(s32, s32);
void func_150242F8(s32, s32);
void func_1501EC38(s32);
void func_15022848(s32 index);
void func_15022754(s32);
void func_15022528(s32);
void func_15020EC4(s32);
void func_1501DAAC(s32 slot);
typedef struct {
    u8 pad00[5];
    s8 colorIndex;
    s16 mode;
} SequenceEvent49D30;
extern u8 D_800C3C99, D_800C3C9C, D_800C35A9, D_800C35AA;
extern u8 D_80084110[][3];
s32 func_15023BB0(u8 *, s32, s32, SequenceEvent49D30 **,
    s32, s32, s32, s32, s32, s32, s32);
void func_1517EE40(s32, s32, s32, s32, s8, s32);





/* Retail C recoveries and remaining placeholders for asm/49D30.s. */

extern struct163 D_800C3CA0[3];
extern struct163 D_800C3D48;
extern void func_1516D2E0(u8 *arg0);
extern void func_1516D328(u8 *arg0);

extern u8 D_800C3510[];
extern u8 D_800C3518[][25];
extern struct127 D_800CC2D0[];
void func_15060F28(struct127 *, s32);
extern u8 D_800C354A[];
extern u8 D_800C3550[][30];
extern u8 D_800C3670;
extern s64 D_800C3A60[];
extern s32 D_800C3668[];
extern void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
u8 *func_151149AC(u8);

/* Submit the current graphics task, repairing an out-of-range command cursor. */
void func_1501C880(s32 unused, s32 swapBuffers) {
    s32 capacity;
    Gfx *start;
    s32 used;
    s32 available;

    capacity = (s32)((u32)D_800BE9C8[1] - (u32)D_800BE9C8[0]) >> 3;
    D_800BEAD4 = &D_800BEAD8[D_800BE9C0];
    D_800BEAD4->next = 0;
    start = D_800BE9C8[D_800BE9C0];
    used = (s32)((u32)D_800BE9D0 - (u32)start) >> 3;
    if (used < 0 || capacity < used) {
        func_1501A39C();
        D_800BE9D0 = D_800BE9D8[D_800BE9C0];
        gDPFullSync(D_800BE9D0++);
        gSPEndDisplayList(D_800BE9D0++);
        start = D_800BE9C8[D_800BE9C0];
        used = (s32)((u32)D_800BE9D0 - (u32)start) >> 3;
    }
    available = capacity - 400;
    if (used < 0 || available < used) {
        D_800BE9D0 = (Gfx *)((u32)start + ((u32)available << 3));
        gDPFullSync(D_800BE9D0++);
        gSPEndDisplayList(D_800BE9D0++);
        start = D_800BE9C8[D_800BE9C0];
    }
    D_800BEAD4->list.t.data_ptr = (u64 *)start;
    D_800BEAD4->list.t.data_size = (u32)((s32)((u32)D_800BE9D0 - (u32)D_800BE9C8[D_800BE9C0]) >> 3) << 3;
    func_1501CC3C();
    D_800BEAD4->list.t.type = M_GFXTASK;
    D_800BEAD4->list.t.flags = OS_TASK_LOADABLE;
    D_800BEAD4->list.t.ucode_boot = D_100290D0;
    D_800BEAD4->list.t.ucode_boot_size = (u32)D_100291A0 - (u32)D_100290D0;
    if (D_800BEBA0 != 0) {
        D_800BEAD4->list.t.ucode = D_800C1060;
        D_800BEAD4->list.t.ucode_data = D_800BEB9C;
    } else {
        D_800BEAD4->list.t.ucode = D_800BEBB0;
        D_800BEAD4->list.t.ucode_data = D_800BEAD0;
    }
    D_800BEAD4->list.t.ucode_data_size = SP_UCODE_DATA_SIZE;
    D_800BEAD4->list.t.dram_stack = D_800CBE10;
    D_800BEAD4->list.t.dram_stack_size = 0x400;
    D_800BEAD4->list.t.output_buff = D_80038090;
    D_800BEAD4->list.t.output_buff_size = D_80038094;
    D_800BEAD4->list.t.yield_data_ptr = D_8003A5E8;
    D_800BEAD4->list.t.yield_data_size = OS_YIELD_DATA_SIZE;
    D_800BEAD4->flags = OS_SC_NEEDS_RDP | OS_SC_NEEDS_RSP | OS_SC_LAST_TASK;
    if (swapBuffers != 0) {
        D_800BEAD4->flags |= OS_SC_SWAPBUFFER;
    }
    if (D_800BE617 != 0) {
        D_800BEAD4->flags |= ((u32)D_80082FA0 + 1U) << 16;
        D_800BE617 = 0;
    }
    D_800BEAD4->msgQ = &D_800BEA10;
    D_800BEAD4->msg = &D_800BEA68[D_800BE9C0];
    D_800BEAD4->framebuffer = D_8002AAE8[D_800BE9C0];
    osWritebackDCacheAll();
    osSendMesg(&D_8003B1E8, D_800BEAD4, OS_MESG_BLOCK);
    if (swapBuffers != 0) {
        D_800BE9C0 ^= 1;
    }
    D_800BEAA8++;
}

/* Load both selected microcode pairs when their signed cache bytes differ. */
void func_1501CC3C(void) {
    s32 variant;
    s32 pairedOffset;
    s32 *range;

    variant = D_800B0DF0->pad2B[0];
    if ((s32)variant >= 2) {
        variant -= 2;
        pairedOffset = 0;
    } else {
        pairedOffset = 4;
    }
    if (D_800BEB98 == 1) {
        variant += 2;
    }
    range = &D_80084078[variant * 4];
    if (variant != D_80084070 || pairedOffset != D_80084074) {
        func_10004514((s32)(range[0] + (u32)D_2D4B0), D_800C1060, range[1] - range[0], 1);
        D_800BEB9C = (u64 *)((u32)D_800C1060 + (s32)(range[1] - range[0]));
        func_10004514((s32)(range[2] + (u32)D_2D4B0), D_800BEB9C, range[3] - range[2], 1);
        D_80084070 = variant;
        range = &D_80084078[(variant + pairedOffset) * 4];
        D_80084074 = pairedOffset;
        func_10004514((s32)(range[0] + (u32)D_2D4B0), D_800BEBB0, range[1] - range[0], 1);
        D_800BEAD0 = (u64 *)((u32)D_800BEBB0 + (s32)(range[1] - range[0]));
        func_10004514((s32)(range[2] + (u32)D_2D4B0), D_800BEAD0, range[3] - range[2], 1);
    }
}

void func_1501CDC0(s32 index) {
    s32 count = 0;
    s32 offset;
    u8 **slot;

    if (D_800C363A[index] > 0) {
        slot = D_800C3960[index];
        do {
            offset = 0;
            do {
                (*slot)[offset] = 0xFF;
                (*slot)[offset + 1] = 0xFF;
                (*slot)[offset + 2] = 0xFF;
                (*slot)[offset + 3] = 0xFF;
                offset += 4;
            } while (offset != 16);
            count++;
            slot++;
        } while (count < D_800C363A[index]);
    }
}

/* Prefer an explicit override or primary maximum before scanning fallback tails. */
void func_1501CE54(s32 slot) {
    s32 *maximum;
    s32 count;
    u16 *primary;
    s32 i;
    s32 offset;
    u16 *enabled;
    s32 primaryValue;
    s32 value;
    u16 active;
    u16 entries;

    maximum = &D_800C3640[slot];
    *maximum = 0;
    count = D_800C363A[slot];
    if (count != 0) {
        primary = D_800C35D8[slot];
        if (primary[0] >= 4) {
            value = D_800C3688[slot][0]->overrideValue;
            if (value != -9999) {
                *maximum = value;
                return;
            }
        }
        /* In the preferred pass, value records whether the output was updated. */
        value = 0;
        i = 0;
        if (count > 0) {
            enabled = D_800C35C8[slot];
            offset = 0;
            do {
                active = *enabled++;
                if (active != 0 && *(u16 *)((u8 *)primary + offset) != 0) {
                    primaryValue = D_800C3688[slot][i]->maximum;
                    if (*maximum < primaryValue) {
                        *maximum = primaryValue;
                        value = 1;
                    }
                }
                i++;
                offset += 2;
            } while ((s32)(i < count) != 0);
        }
        if (!value) {
            i = 0;
            if (count > 0) {
                enabled = D_800C35C8[slot];
                offset = 0;
                do {
                    active = *enabled++;
                    if (active != 0) {
                        entries = *(u16 *)((u8 *)D_800C35D0[slot] + offset);
                        if (entries != 0) {
                            value = *(s16 *)(D_800C3778[slot][i] + entries * 8 - 2);
                            if (*maximum < value) {
                                *maximum = value;
                            }
                        }
                    }
                    i++;
                    offset += 2;
                } while ((s32)(i < count) != 0);
            }
        }
    }
}

s32 func_1501CFF8(s32 arg0) {
    s32 sum = 0;
    s32 i = 0;

    if (D_800C363A[arg0] > 0) {
        u16 *ptr = D_800C35D8[arg0];

        do {
            sum += *ptr;
            i += 1;
            ptr += 1;
        } while (i < D_800C363A[arg0]);
    }
    return sum;
}

/* Reset the selected slot and shared sequence state before clearing actor records. */
void func_1501D044(s32 slot) {
    /* Capture the shared limit before resetting indexed state. */
    f32 limit = D_800969C0;

    D_800C35B8[slot] = -100;
    D_800C35B0[slot] = 0;
    D_800C35C0[slot] = 0;
    D_800C3C8E = 0;
    D_800C363A[slot] = 0;
    D_800C35EA[slot] = 0;
    D_800C3D50 = NULL;
    D_800C35F8 = 255;
    D_800C3648 = 0.0f;
    D_800C364C = 0.0f;
    D_800C3650 = 0.0f;
    D_800C3654[slot] = 0;
    D_800C3656[slot] = 0;
    D_800C3658[slot] = 1;
    D_800C365A[slot] = 0;
    D_800C365C[slot] = 0;
    D_800C365E[slot] = 0;
    D_800C3660[slot] = 0;
    D_800C3638 = 0;
    D_800C3662 = 0;
    D_800C3C8C = 0;
    D_800C3C8D = 0;
    D_800C35C2 = 0;
    D_800C3A58 = 0;
    D_800C35A4 = 0.0f;
    D_800C3C8A = -1;
    D_800C3C8B = 0;
    D_800C3674 = limit;
    D_800C3678 = limit;
    D_800C367C = 0;
    D_800C3680 = 0;
    D_800C3672 = 0;
    D_800C3C9D = 100;
    D_800C3C9E = -1;
    func_150233BC();
    /* These flags are cleared only after the actor-table helper returns. */
    D_8008FD84 = 0;
    D_800C3670 = 0;
}

s32 func_1501D1D4(s32 arg0, s32 arg1, s32 index) {
    s32 result1;
    s32 result0;
    s32 result;

    result = (s32)func_1502B6BC(&result0, 0, &result1, 3, 6, arg0, arg1);
    if (result != 0) {
        D_800C3668[index] = result;
    } else {
        D_800C3668[index] = 0;
    }
    return result;
}

void func_1501D258(s32 index, s32 bit) {
    if (D_800C3670 == 0) {
        D_800C3A60[index] |= 1LL << bit;
    }
}

s32 func_1501D2C4(s32 index, s32 bit) {
    if (D_800C3670 != 0) {
        return 1;
    }
    if (D_800C3A60[index] & (1LL << bit)) {
        return 1;
    }
    return 0;
}

/* Allocate and publish a slot's record groups, then run its setup providers. */
void func_1501D348(s32 scene, s32 sequence, s32 slot, s32 hook, s32 parameter) {
    s32 value;
    SequenceDescriptor49D30 *bundle;
    SequenceHeader49D30 *header;
    s32 i;
    s32 cursor;
    s32 bytes;

    /* Retail reuses this word for status, sizes, allocation results and flags. */
    value = D_800C35EA[slot];
    if (value == 1 || D_800C35C4 != 0) return;
    D_800C3C90 = hook;
    D_800C3C94 = parameter;
    if (scene != D_800BE9F0) {
        D_800C35C4 = (u32)sequence + 1U;
        func_1501C730(1, scene, 0, 0, 0);
        value = 1;
        if (D_800C35EA[slot] != 0) D_800C35C5 = 0;
        else D_800C35C5 = value;
        return;
    }
    D_800C35E8[slot] = sequence;
    if (value != 2) {
        D_800C35A8 = D_800BE9F0;
        D_800C3C98 = sequence;
    }
    func_1501D044(slot);
    if (func_1501D1D4(scene, sequence, slot) == 0) return;
    bundle = (SequenceDescriptor49D30 *)D_800C3668[slot];
    header = (SequenceHeader49D30 *)bundle[0].data;
    D_800C35C8[slot] = (void *)allocate_memory(header->activeCount * 2, 1, 0, 0);
    cursor = 1;
    for (i = 0; i < header->activeCount; i++, cursor++) {
            (D_800C35C8[slot])[i] = bundle[cursor].bytes >> 3;
    }
    cursor = 1;
    value = header->fallbackCount;
    if (value < header->activeCount) value = header->activeCount;
    bytes = value * 2;
    D_800C35D0[slot] = (void *)allocate_memory(bytes, 1, 0, 0);
    bzero(D_800C35D0[slot], bytes);
    value = header->preferredCount;
    if (value < header->activeCount) value = header->activeCount;
    bytes = value * 2;
    D_800C35D8[slot] = (void *)allocate_memory(bytes, 1, 0, 0);
    bzero(D_800C35D8[slot], bytes);
    D_800C35E0[slot] = (void *)allocate_memory(header->auxiliaryCount * 4, 1, 0, 0);
    D_800C3A50[slot] = (void *)allocate_memory(header->activeCount * 0x40, 1, 0, 0);
    for (i = 0; i < header->activeCount; i++) {
            if ((D_800C35C8[slot])[i] != 0) {
                value = allocate_memory((D_800C35C8[slot])[i] * 4, 1, 0, 0);
                (D_800C3A50[slot])[i].items = (void *)value;
                value = allocate_memory(0x194, 1, 0, 0);
                (D_800C3A50[slot])[i].scratch = (void *)value;
            }
    }
    D_800C3958[slot] = (void *)allocate_memory(header->activeCount * 0x44, 1, 0, 0);
    for (i = 0; i < header->activeCount; i++) {
            D_800C3960[slot][i] = (void *)allocate_memory(0x10, 1, 0, 0);
    }
    for (i = 0; i < header->activeCount; i++) {
            (D_800C35D8[slot])[i] = 0;
            (D_800C35D0[slot])[i] = 0;
            (D_800C35C8[slot])[i] = 0;
    }
    D_800C363A[slot] = header->activeCount;
    for (i = 0; i < header->activeCount; i++) {
            (D_800C35C8[slot])[i] = bundle[cursor].bytes >> 3;
            D_800C3868[slot][i] = bundle[cursor].data;
            cursor++;
    }
    D_800C35F0[slot] = bundle[cursor].data;
    /* Retail skips another activeCount descriptors before the fallback group. */
    cursor += header->activeCount;
    for (i = 0; i < header->fallbackCount; i++) {
            (D_800C35D0[slot])[i] = bundle[cursor].bytes >> 3;
            D_800C3778[slot][i] = bundle[cursor].data;
            cursor++;
    }
    for (i = 0; i < header->preferredCount; i++) {
            (D_800C35D8[slot])[i] = bundle[cursor].bytes >> 3;
            D_800C3688[slot][i] = (RecordMaximum49D30 *)bundle[cursor].data;
            cursor++;
    }
    for (i = 0; i < header->auxiliaryCount; i++) {
            (D_800C35E0[slot])[i] = bundle[cursor + i].data;
    }
    if (hook != 0) D_800840FC[hook](scene, sequence, slot, parameter);
    D_800C3C9A = func_1501CFF8(slot);
    D_800C3D50 = (void *)allocate_memory((u16)D_800C3C9A * 12, 1, 0, 0);
    D_800C35B0[slot] = 0;
    func_1501CDC0(slot);
    func_1501CE54(slot);
    func_15022BA4(slot);
    for (i = 0; i < D_800C363A[slot]; i++) {
        func_15020388(i, slot);
    }
    func_150238D0();
    value = 1;
    D_800C35EA[slot] = value;
    D_800C3638 = value;
    func_15022234(slot);
    func_15022248(slot);
    if (D_800C363A[slot] == 0) func_1501E81C(0, slot);
    func_150242F8(1, slot);
    func_1501EC38(slot);
    func_15022848(slot);
    func_15022754(slot);
    func_15022528(slot);
    func_15020EC4(slot);
    D_800DBFF4.bytes[0] = 4;
    func_1501DAAC(slot);
}

/* Collect live sequence flags and submit each improving color selection. */
void func_1501DAAC(s32 slot) {
    s32 best;
    s32 value;
    SequenceEvent49D30 *event;
    RecordMaximum49D30 **record;
    u8 *commands;
    u8 *count;
    s32 index;

    D_800C3C99 = 0;
    D_800C35A9 = 0;
    D_800C3C9C = 0;
    D_800C35AA = 0;
    count = &D_800C363A[slot];
    D_800C3C8E = 0;
    best = -1;
    index = 0;
    if (*count > 0) {
        record = D_800C3688[slot];
        do {
            commands = (u8 *)*record + 0x18;
            if (*record != NULL) {
                event = NULL;
                func_15023BB0(commands, 5, index, &event, 1, 0x1E, 0, 0, 0, 0, slot);
                if (event != NULL) D_800C3C99 = 1;
                event = NULL;
                func_15023BB0(commands, 5, index, &event, 1, 0x0E, 0, 0, 0, 0, slot);
                if (event != NULL) D_800C3C9C = 1;
                event = NULL;
                func_15023BB0(commands, 5, index, &event, 1, 0x68, 0, 0, 0, 0, slot);
                if (event != NULL) D_800C35AA = 1;
                event = NULL;
                func_15023BB0(commands, 5, index, &event, 1, 0x44, 0, 0, 0, 0, slot);
                if (event != NULL) D_800C35A9 = 1;
                event = NULL;
                value = func_15023BB0(commands, 5, index, &event, 1, 0x77, 0, 0, 0, 0, slot);
                if (event != NULL) D_800C3C8E = value;
                event = NULL;
                value = func_15023BB0(commands, 5, index, &event, 1, 1, 1, 0, 0, 0, slot);
                if (event != NULL && (best == -1 || value < best)) {
                    best = value;
                    if (event->mode == 1) {
                        func_1517EE40(D_80084110[event->colorIndex][0], D_80084110[event->colorIndex][1], D_80084110[event->colorIndex][2], 0, 1, 0);
                    } else {
                        func_1517EE40(D_80084110[event->colorIndex][0], D_80084110[event->colorIndex][1], D_80084110[event->colorIndex][2], 0, 0, 0);
                    }
                }
            }
            index++;
            record++;
        } while (index < *count);
    }
    D_800C35B0[slot] = (u16)D_800C3C8E;
}

extern s32 D_800C3640[], D_800C35B0[], D_800BEA08;
extern struct127 D_800CC2D0[];
extern u8 D_800C3E78;
void func_150242F8(s32, s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
s32 func_150229E4(struct127 *actor);
void func_1502178C(void *, s32, s32);
void func_1501E81C(s32, s32);
/* Advance the slot timestamp and refresh the 25 active actor records. */
void func_1501DE18(s32 slot) {
    struct127 *actor;
    s32 index;
    u8 limit;

    D_800C35B0[slot] = (u32)D_800C3640[slot] + (u32)D_800BEA08;
    func_150242F8(1, 0);
    func_1501EC38(0);
    func_150242F8(0, 0);
    func_15020EC4(0);
    for (actor = D_800CC2D0, index = 0, limit = 25; index != limit; index++, actor++) {
        if (actor->interaction_state != 0) {
            D_800C3E78 = index;
            if (func_150229E4(actor) != 0) {
                func_1502178C(actor, slot, -1);
            }
        }
    }
    func_1501E81C(1, slot);
}

extern s32 D_800D121C;
s32 func_100127D0(void);
void func_151F2BA8(void);
void func_1000E17C(void);
struct127 *func_15072208(struct127 *, s32);
/* Complete the sequence transition and clear active actor flags. */
void func_1501DF04(s32 slot) {
    struct127 *actor;
    struct127 *found;
    u8 pending;

    if (func_100127D0() != 0) func_151F2BA8();
    found = func_15072208(D_800CC2D0, 0);
    if (found != NULL) func_15060F28(found, 0);
    pending = D_800C3C99;
    func_1501DE18(slot);
    if (pending != 0 && D_800C35C4 == 0) {
        do {
            pending = D_800C3C99;
            func_1501DE18(slot);
        } while (pending != 0 && D_800C35C4 == 0);
    }
    if (D_800C35A9 == 0 && D_800C3C8A != 1 && D_800C3C8D == 0) {
        func_1517EE40(0, 0, 0, 30, 0, 0);
    }
    /* Keep the cursor and loop on one line for IDO range setup. */
    actor = D_800CC2D0; do {
        if (actor->interaction_state != 0) *(u8 *)&actor->padA4 = 0;
        actor++;
    } while (actor != (struct127 *)&D_800D121C);
    D_800C3663 = 0;
    func_1000E17C();
    D_800DBFF4.bytes[0] = 4;
    D_800C3672 = 1;
}

extern u16 D_800BE710[];
extern s32 D_8000030C;
extern u8 D_800D2E40;
/* Check whether the current sequence requests a transition. */
s32 func_1501E05C(s32 slot) {
    if (D_800BE9F0 == 0x1D) {
        if (*(s8 *)&D_8008FD84 != 0) {
            D_8008FD84 = 0;
            return 1;
        }
        if (D_800C35E8[0] != 5) return 0;
    }
    if (D_800BE9F0 == 0x21) {
        if ((D_800BE710[0] & 0x1000) && D_8000030C == 1 && D_800C35B0[0] >= 301) return 1;
        return 0;
    }
    if ((D_800BE710[0] & 0x20) && D_800C3C9C == 0) {
        if (D_800D2E40 != 0) return 1;
        if (func_1501D2C4(D_800BE9F0, D_800C35E8[slot]) != 0 &&
            (D_800C3C99 != 0 || (s32)((u32)D_800C35B0[slot] + 30U) < D_800C3640[slot])) return 1;
    }
    return 0;
}

extern u8 D_800C3C88, D_800C3C89;
extern s32 D_800BEA08;
s32 func_151F2CDC(void);
void func_1000E17C(void);
void func_151F2D6C(s32, s32);
/* Advance the sequence transition and initiate its timed fade. */
void func_1501E1B4(s32 slot) {
    if (D_800C3C88 == 0) {
        if (D_800C35EA[slot] == 1 && func_1501E05C(slot) != 0) {
            D_8008FD84 = 0;
            if ((s32)((u32)D_800C3640[slot] - (u32)D_800C35B0[slot]) >= 91) {
                D_800C3C88 = 1;
                D_800C3C89 = 30;
                func_1517EE40(0, 0, 0, 30, 1, 0);
                func_1000E17C();
                if (func_151F2CDC() == 1 || func_151F2CDC() == 2) {
                    func_151F2D6C(0, 0x2B02);
                }
            }
        }
    } else if (D_800C3C88 == 1) {
        if (D_800BEA08 < D_800C3C89) {
            D_800C3C89 = (u32)D_800C3C89 - (u32)D_800BEA08;
        } else {
            D_800C3C89 = 0;
            D_800C3C88 = 2;
            func_1501DF04(slot);
            D_800C3C88 = 0;
        }
    }
}

void func_1501E400(s32);

/* Catch up an active sequence, rechecking slot zero after each full pass. */
void func_1501E2F8(s32 slot) {
    for (;;) {
        if (D_800C35EA[slot] != 1) break;
        if (D_800C35B0[slot] < D_800C3640[slot]) break;
        if (D_800C3C8C == 0) {
            func_1501E81C(0, slot);
            if (D_800C35EA[slot] != 1) break;
            func_1501E400(0);
            slot = 0;
            func_150242F8(1, 0);
            func_1501EC38(0);
            func_150242F8(0, 0);
            func_15020EC4(0);
        } else {
            D_800C3C8C = 2;
            break;
        }
    }
}

extern u8 D_800BEAC0;
extern s32 D_800BEA08;
s32 func_151F2CDC(void);
void func_15080228(void);
/* Preserve the previous sequence time, advance it and clamp at the limit. */
void func_1501E400(s32 slot) {
    if (D_800C3A58 != 0) D_800C3A58--;
    D_800C35B8[slot] = D_800C35B0[slot];
    if (D_800C35EA[slot] == 1) {
        func_1501E1B4(slot);
        if (slot != 0 || D_800BEAC0 == 0) {
            D_800C35B0[slot] = (u32)D_800C35B0[slot] + (u32)D_800BEA08;
        }
        if (D_800C35C0[slot] == 0 &&
            (u16)D_800C3C8E == D_800C35B8[slot] &&
            (u16)D_800C3C8E != D_800C35B0[slot]) {
            D_800C35B8[slot] = -1;
        }
        if (func_151F2CDC() == 1) func_15080228();
        if (D_800C35B0[slot] >= D_800C3640[slot]) {
            D_800C35B0[slot] = D_800C3640[slot];
        }
    }
}

void func_10004074(void *);
/* Release a slot's runtime groups, row buffers and descriptor bundle.
 * The first loop refreshes the cached count only after the paired releases.
 * Keep the four auxiliary tables published until all four are released. */
void func_1501E540(s32 slot) {
    SequenceHeader49D30 *header;
    s32 i;
    s32 count;

    if (D_800C3668[slot] != 0) {
        header = (SequenceHeader49D30 *)((SequenceDescriptor49D30 *)D_800C3668[slot])[0].data;
        count = header->activeCount;
        for (i = 0; i < count; i++) {
            if (D_800C35C8[slot][i] != 0) {
                func_10004074(D_800C3A50[slot][i].items);
                func_10004074(D_800C3A50[slot][i].scratch);
                count = header->activeCount;
            }
        }
        func_10004074(D_800C3A50[slot]);
        D_800C3A50[slot] = NULL;
        func_10004074(D_800C3958[slot]);
        D_800C3958[slot] = NULL;
        for (i = 0; i < header->activeCount; i++) {
            func_10004074(D_800C3960[slot][i]);
            D_800C3960[slot][i] = NULL;
        }
        func_10004074(D_800C35C8[slot]);
        func_10004074(D_800C35D0[slot]);
        func_10004074(D_800C35D8[slot]);
        func_10004074(D_800C35E0[slot]);
        D_800C35C8[slot] = NULL;
        D_800C35D0[slot] = NULL;
        D_800C35D8[slot] = NULL;
        D_800C35E0[slot] = NULL;
        func_10004074(D_800C3D50);
        D_800C3D50 = NULL;
        func_10004074((void *)D_800C3668[slot]);
        D_800C3668[slot] = 0;
    }
}

void func_1507EABC(u8 *);

/* Normalize channel values of at least 10 on type-2 group actors. */
void func_1501E73C(s32 group) {
    s32 offset;
    u8 **records;
    u8 *actor;
    u8 *record;

    if (D_800C363A[group] > 0) {
        records = &D_800C35F0[group];
        offset = 0;
        do {
            record = *records + offset;
            if (*(u16 *)record == 2) {
                actor = func_15083E90(record[2]);
                if (actor == NULL) goto advance;
                {
                    if (actor[0x6C] >= 10) {
                        actor[0x6C] = 0;
                        actor[0x6A] = 0;
                    }
                    if (actor[0x6D] >= 10) {
                        actor[0x6D] = 0;
                        actor[0x6B] = 0;
                    }
                    func_1507EABC(actor);
                }
            }
advance:
            offset += 8;
        } while (offset < D_800C363A[group] * 8);
    }
}

/* Finish a sequence slot and optionally start its requested successor. */
void func_1501E81C(s32 mode, s32 group) {
    struct108 *camera = D_800DBFF0;
    u8 event[4];
    s32 command;
    s32 savedScene;
    s32 requestedScene;

    if (D_800C35EA[group] != 0) {
        event[0] = D_800C35E8[group];
        command = mode != 0 ? 15 : 16;
        func_15169040((s32)event, command);
        D_800C35B8[group] = -100;
        D_800C35B0[group] = (u16)D_800C3C8E;
        func_1501D258(D_800BE9F0, D_800C35E8[group]);
        D_800C35EA[group] = 0;
        D_800C3638 = 0;
        func_1501E73C(group);
        func_150233E4();
        D_800C3662 = 0;
        D_800C3683 = 0;
        func_150235DC((struct127 *)(u32)group);
        func_1501EA18(group);
        func_1501E540(group);
        D_800C3648 = 0.0f;
        D_800C364C = 0.0f;
        D_800C3650 = 0.0f;
        func_1510B32C(0, camera->unk19C, camera->unk1A0, 1.0f);
        if (D_800C35C2 != 0) {
            D_800C35EA[group] = 2;
            requestedScene = D_800C35C3;
            if (requestedScene == 0x25) {
                savedScene = D_800BE9F0;
                D_800BE9F0 = 0x25;
                requestedScene = 0x25;
            }
            D_800C3671 = 0;
            func_1501D348(requestedScene, D_800C35C2 - 1, group,
                D_800C3C90, D_800C3C94);
            /* Retail defines this value only on the matching pre-call scene. */
            if (D_800C35C3 == 0x25) D_800BE9F0 = savedScene;
        } else {
            if (D_800C3C8B != 0) func_1517EE40(0, 0, 0, 30, 0, 0);
            D_8008FD84 = 0;
            D_800C3670 = 0;
            D_800C3671 = 0;
        }
    }
}

/* Queue the sequence camera setup, then reset matching actors and group state. */
void func_1501EA18(s32 group) {
    struct108 *camera = D_800DBFF0;
    struct127 *actor;

    D_800C3600.active = 1;
    D_800C3600.group = group;
    D_800C3600.x = camera->unk2F8;
    D_800C3600.y = camera->unk2FC;
    D_800C3600.z = camera->unk300;
    D_800C3600.zero20 = 0.0f;
    D_800C3600.angle24 = camera->unk388;
    D_800C3600.heading28 = camera->unk37C;
    if (D_800C3671 == 0) {
        func_1512D560((u8 *)camera, 7, &D_800C3600);
        if (D_800C3674 != D_800969C4) {
            D_800C3600.commandValue = D_800C3674;
            func_1512D560((u8 *)camera, 8, &D_800C3600);
        }
        if (D_800C3678 != D_800969C8) {
            D_800C3600.commandValue = D_800C3678;
            D_800C3600.commandMode = D_800C367C;
            func_1512D560((u8 *)camera, 10, &D_800C3600);
        }
    }
    if (D_800C35C2 == 0 && D_800C3671 == 0) {
        if (D_800C3680 == 0) {
            func_1512D560((u8 *)camera, 6, (void *)(u32)group);
        } else {
            D_800C3680 = 0;
        }
    }
    if (D_800C365A[group] == 0) {
        func_150228E4(group);
    }
    func_150227BC(group);
    /* Keep the cursor and loop on one line for IDO range setup. */
    actor = D_800CC2D0; do {
        if (actor->interaction_state != 0 && func_150229E4(actor) != 0) {
            /* A4 is an individual byte inside the SDK's retained word. */
            *((u8 *)actor + 0xA4) = 0;
            actor->unkB8 = 0.0f;
            actor->unkC4 = 0.0f;
        }
        actor++;
    } while (actor != (struct127 *)&D_800D121C);
    if (D_800C35C2 == 0) {
        D_800C3A58 = 2;
        D_800C3663 = 0;
        D_800C3594 = D_800C35A0;
        D_800C358C[0] = D_800C3598[0];
        D_800C358C[1] = D_800C3598[1];
        D_800C358C[2] = D_800C3598[2];
    }
}



/* Locate a sequence key and produce the two interpolation sample points. */
s32 func_1501F72C(s32 index, f32 time, f32 (*points)[3], s32 group, s32 *frame) {
    s32 selected;
    u8 output;
    s32 step;
    s32 interval;
    f32 matrix[4][3];
    s32 low;
    s32 high;
    f32 span;
    s32 flag;
    f32 *times;

    high = D_800C35C8[group][index] - 1;
    low = 0;
    if (high >= 0) {
        times = (f32 *)D_800C3A50[group][index].items;
        do {
            selected = (low + high) / 2;
            if (time < times[selected]) high = selected - 1;
            else low = selected + 1;
            if (times[selected] <= time && time <= times[selected + 1]) break;
        } while (high >= low);
    }
    *frame = selected;
    if (selected != D_800C3A50[group][index].cachedFrame) {
        func_15020878(index, selected, group);
    }
    flag = ((SequenceFrameKey49D30 *)D_800C3868[group][index])[selected].flag;
    func_1501FFE8(matrix, D_800C3868[group][index], selected, D_800C35C8[group][index]);
    if (flag == 0) {
        high = 100;
        low = 0;
        times = (f32 *)D_800C3A50[group][index].scratch;
        do {
            interval = (low + high) / 2;
            if (time < times[interval]) high = interval - 1;
            else low = interval + 1;
            if (times[interval] <= time && time <= times[interval + 1]) break;
        } while (high >= low);
        time = D_800969D0;
        for (output = 0, step = 0; step < 2; step++, output ^= 1) {
            span = (f32)(interval + step) * time;
            points[output][0] = ((D_800C3A50[group][index].coefficients[3][0] * span
                + D_800C3A50[group][index].coefficients[2][0]) * span
                + D_800C3A50[group][index].coefficients[1][0]) * span
                + D_800C3A50[group][index].coefficients[0][0];
            points[output][1] = ((D_800C3A50[group][index].coefficients[3][1] * span
                + D_800C3A50[group][index].coefficients[2][1]) * span
                + D_800C3A50[group][index].coefficients[1][1]) * span
                + D_800C3A50[group][index].coefficients[0][1];
            points[output][2] = ((D_800C3A50[group][index].coefficients[3][2] * span
                + D_800C3A50[group][index].coefficients[2][2]) * span
                + D_800C3A50[group][index].coefficients[1][2]) * span
                + D_800C3A50[group][index].coefficients[0][2];
        }
    } else {
        times = (f32 *)D_800C3A50[group][index].items;
        span = times[selected + 1] - times[selected];
        time -= times[selected];
        if (span != 0.0f) {
            time /= span;
        } else {
            time = 0.0f;
        }
        for (output = 0, step = 0; step < 2; step++, output ^= 1) {
            points[output][0] = (matrix[2][0] - matrix[1][0]) * time + matrix[1][0];
            points[output][1] = (matrix[2][1] - matrix[1][1]) * time + matrix[1][1];
            points[output][2] = (matrix[2][2] - matrix[1][2]) * time + matrix[1][2];
        }
    }
    /* Retail does not define this return on the linear branch. */
    return interval;
}

/* Write the sequence position at a clamped percentage when two keys exist. */
void func_1501FC8C(s32 index, f32 percentage, f32 *outX, f32 *outY,
    f32 *outZ, s32 group) {
    f32 time;
    s32 frame;
    f32 points[2][3];
    s32 interval;
    f32 *times;
    f32 span;
    f32 fraction;

    if (D_800C35C8[group][index] >= 2) {
        if (percentage > 100.0f) {
            percentage = 100.0f;
        }
        if (percentage < 0.0f) {
            percentage = 0.0f;
        }
        time = D_800C3A50[group][index].duration * percentage * D_800969D4;
        interval = func_1501F72C(index, time, points, group, &frame);
        if (((SequenceFrameKey49D30 *)D_800C3868[group][index])[frame].flag == 0) {
            times = (f32 *)D_800C3A50[group][index].scratch;
            span = times[interval + 1] - times[interval];
            fraction = span != 0.0f ? (time - times[interval]) / span : 0.0f;
            *outX = (points[1][0] - points[0][0]) * fraction + points[0][0];
            *outY = (points[1][1] - points[0][1]) * fraction + points[0][1];
            *outZ = (points[1][2] - points[0][2]) * fraction + points[0][2];
        } else {
            *outX = points[0][0];
            *outY = points[0][1];
            *outZ = points[0][2];
        }
    }
}

/* Write the sequence direction at a clamped percentage, when two keys exist. */
void func_1501FE68(s32 index, f32 percentage, f32 *output, s32 group) {
    f32 time;
    f32 points[2][3];
    f32 z;
    f32 x;
    s32 frame;
    f32 matrix[4][3];

    if (D_800C35C8[group][index] >= 2) {
        if (percentage > 100.0f) {
            percentage = 100.0f;
        }
        if (percentage < 0.0f) {
            percentage = 0.0f;
        }
        time = D_800C3A50[group][index].duration * percentage * D_800969D8;
        func_1501F72C(index, time, points, group, &frame);
        if (((SequenceFrameKey49D30 *)D_800C3868[group][index])[frame].flag == 0) {
            x = points[0][0] - points[1][0];
            z = points[0][2] - points[1][2];
        } else {
            func_1501FFE8(matrix, D_800C3868[group][index], frame, D_800C35C8[group][index]);
            x = matrix[2][0] - matrix[1][0];
            z = matrix[2][2] - matrix[1][2];
        }
        *output = func_150484A0(x, z) * D_800969DC;
    }
}

/* Gather neighboring signed-coordinate keys and duplicate missing endpoints. */
/* Gather signed XYZ keys for interpolation, repeating missing endpoints. */
s32 func_1501FFE8(f32 (*matrix)[3], u8 *keys, s32 frame, s32 count) {
    s32 flags = 6;
    s32 first;
    s32 previous = frame - 1;
    s32 length;
    s32 destination;
    s32 current;

    if (previous >= 0) {
        flags = 7;
        first = previous;
        length = 3;
        destination = 0;
    } else {
        first = frame;
        length = 2;
        destination = 1;
    }
    if (frame + 2 < count) {
        flags |= 8;
        length++;
    }
    for (current = first; current < first + length; current++, destination++) {
        matrix[destination][0] = ((SequenceFrameKey49D30 *)keys)[current].x;
        matrix[destination][1] = ((SequenceFrameKey49D30 *)keys)[current].y;
        matrix[destination][2] = ((SequenceFrameKey49D30 *)keys)[current].z;
    }
    if (!(flags & 1)) {
        matrix[0][0] = matrix[1][0];
        matrix[0][1] = matrix[1][1];
        matrix[0][2] = matrix[1][2];
    }
    if (!(flags & 8)) {
        matrix[3][0] = matrix[2][0];
        matrix[3][1] = matrix[2][1];
        matrix[3][2] = matrix[2][2];
    }
    return flags;
}

/* Build the cumulative length table for one group's signed-coordinate key path.
 * A nonzero key flag selects a straight segment; zero selects the cubic curve.
 * Accumulate the parameter as float: integer sample/100 changes the distances.
 * Keep the two ordered sums below: curved X+(Y+Z), straight Z+(X+Y).
 */
void func_15020388(s32 index, s32 group) {
    s32 frame;
    u8 sample;
    f32 points[4][3];
    f32 positions[2][3];
    s32 axis;
    f32 base[3];
    f32 tangent[3];
    f32 quadratic[3];
    f32 cubic[3];
    f32 total;
    f32 parameter;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 squared;
    u16 count;
    u16 flag;

    if (D_800C35C8[group][index] >= 2) {
        D_800C3A50[group][index].cachedFrame = 255;
        total = 0.0f;
        sample = 0;
        frame = 0;
        count = D_800C35C8[group][index];
        if (count - 1 > 0) {
            do {
                flag = ((SequenceFrameKey49D30 *)D_800C3868[group][index])[frame].flag;
                func_1501FFE8(points, D_800C3868[group][index], frame, count);
                ((f32 *)D_800C3A50[group][index].items)[frame] = total;
                if (flag == 0) {
                    for (axis = 0; axis < 3; axis++) {
                        cubic[axis] = points[3][axis] * 0.5f +
                            ((points[0][axis] * -0.5f + points[1][axis] * 1.5f) +
                             points[2][axis] * -1.5f);
                        quadratic[axis] = points[3][axis] * -0.5f +
                            ((points[0][axis] + points[1][axis] * -2.5f) +
                             (points[2][axis] + points[2][axis]));
                        tangent[axis] = points[2][axis] * 0.5f + points[0][axis] * -0.5f;
                        base[axis] = points[1][axis];
                    }
                    for (axis = 0; axis < 3; axis++) {
                        positions[!sample][axis] = base[axis];
                    }
                    for (parameter = 0.01f; parameter <= 1.0f; parameter += 0.01f) {
                            positions[sample][0] = base[0] +
                                ((cubic[0] * parameter + quadratic[0]) * parameter + tangent[0]) * parameter;
                            positions[sample][1] = base[1] +
                                ((cubic[1] * parameter + quadratic[1]) * parameter + tangent[1]) * parameter;
                            positions[sample][2] = base[2] +
                                ((cubic[2] * parameter + quadratic[2]) * parameter + tangent[2]) * parameter;
                            dx = positions[sample][0] - positions[!sample][0];
                            dy = positions[sample][1] - positions[!sample][1];
                            dz = positions[sample][2] - positions[!sample][2];
                            dx *= dx;
                            dy *= dy;
                            dz *= dz;
                            squared = dx + (dy + dz);
                            if (squared != 0.0f) {
                                total += sqrtf(squared);
                            }
                            sample ^= 1;
                    }
                } else {
                    dz = points[2][2] - points[1][2];
                    dx = points[2][0] - points[1][0];
                    dy = points[2][1] - points[1][1];
                    total += sqrtf(dz * dz + (dx * dx + dy * dy));
                }
                frame++;
                count = D_800C35C8[group][index];
            } while (frame < count - 1);
        }
        ((f32 *)D_800C3A50[group][index].items)[frame] = total;
        D_800C3A50[group][index].duration = total;
        D_800C3A50[group][index].cachedFrame = 255;
    }
}

/* Cache the selected segment's coefficients and per-sample distance table. */
void func_15020878(s32 index, s32 frame, s32 group) {
    f32 total;
    u8 sample;
    f32 points[4][3];
    f32 positions[2][3];
    s32 axis;
    f32 base[3];
    f32 tangent[3];
    f32 quadratic[3];
    f32 cubic[3];
    f32 parameter;
    s32 flag;

    if (frame < D_800C35C8[group][index] - 1) {
        total = ((f32 *)D_800C3A50[group][index].items)[frame];
        flag = ((SequenceFrameKey49D30 *)D_800C3868[group][index])[frame].flag;
        sample = 0;
        func_1501FFE8(points, D_800C3868[group][index], frame, D_800C35C8[group][index]);
        if (flag == 0) {
            for (axis = 0; axis < 3; axis++) {
                cubic[axis] = points[3][axis] * 0.5f +
                    ((-0.5f * points[0][axis] + 1.5f * points[1][axis]) +
                     -1.5f * points[2][axis]);
                quadratic[axis] = points[3][axis] * -0.5f +
                    ((points[0][axis] + -2.5f * points[1][axis]) +
                     (points[2][axis] + points[2][axis]));
                tangent[axis] = points[2][axis] * 0.5f + -0.5f * points[0][axis];
                base[axis] = points[1][axis];
                D_800C3A50[group][index].coefficients[0][axis] = base[axis];
                D_800C3A50[group][index].coefficients[1][axis] = tangent[axis];
                D_800C3A50[group][index].coefficients[2][axis] = quadratic[axis];
                D_800C3A50[group][index].coefficients[3][axis] = cubic[axis];
            }
            ((f32 *)D_800C3A50[group][index].scratch)[0] = total;
            for (axis = 0; axis < 3; axis++) positions[1][axis] = base[axis];
            axis = 1;
            for (parameter = 0.01f; parameter <= 1.0f; parameter += 0.01f) {
                f32 dx, dy, dz, squared;
                positions[sample][0] = base[0] +
                    ((cubic[0] * parameter + quadratic[0]) * parameter + tangent[0]) * parameter;
                positions[sample][1] = base[1] +
                    ((cubic[1] * parameter + quadratic[1]) * parameter + tangent[1]) * parameter;
                positions[sample][2] = base[2] +
                    ((cubic[2] * parameter + quadratic[2]) * parameter + tangent[2]) * parameter;
                dx = positions[sample][0] - positions[!sample][0];
                dx *= dx;
                dy = positions[sample][1] - positions[!sample][1];
                dy *= dy;
                dz = positions[sample][2] - positions[!sample][2];
                dz *= dz;
                squared = dx + (dy + dz);
                if (squared != 0.0f) total += sqrtf(squared);
                sample ^= 1;
                ((f32 *)D_800C3A50[group][index].scratch)[axis++] = total;
            }
        } else {
            /* Retail uses a relative ramp with the original divisor of 101. */
            total = ((f32 *)D_800C3A50[group][index].items)[frame + 1] - total;
            for (axis = 0; axis < 101; axis++) {
                ((f32 *)D_800C3A50[group][index].scratch)[axis] = (f32)axis * total / 101.0f;
            }
        }
        D_800C3A50[group][index].cachedFrame = frame;
    }
}

/* Applied channel values have the original 0x44-byte stride. */
typedef struct {
    f32 x, y, z;
    f32 rotationX, rotationY, rotationZ;
    f32 scaleX, scaleY, scaleZ;
    f32 directSecond, directFirst, directThird;
    u8 retained30[4];
    f32 parameter34;
    f32 verticalOffset;
    f32 parameter3C, parameter40;
} SequenceAppliedValues49D30;
typedef struct {
    u16 kind;
    u8 argument;
    s8 reference;
    s16 verticalOffset;
    u8 retained06[2];
} SequenceApplyDescriptor49D30;
/* Minimum accessed view of the linked-object lookup result. */
typedef struct {
    f32 rotationX, rotationY, rotationZ;
    u8 retained0C[4];
    s16 x, y, z;
    u8 retained16[0x16];
    f32 scaleX, scaleY, scaleZ;
    u8 retained38[0x16];
    u8 status4E;
    u8 retained4F[0x20];
    u8 flags6F;
    u8 retained70[0x1A];
    u8 intensity;
    u8 retained8B;
} SequenceLinkedObject49D30;
extern f32 D_800C3620, D_800C3624, D_800C3628;
void func_15128CB0(struct108 *camera);
void func_1517D5FC(s16, s16, s16, s32, s32, s32);

s32 func_15023264(s32, s32);

/* Apply live object channels first, then update the selected camera channel. */
void func_15020EC4(s32 group) {
    s32 pass;
    s32 index;
    s32 limit;
    s32 intensity;
    s32 retainedTriplet[3];
    f32 parameter3C;
    f32 parameter40;
    u8 *count;
    SequenceApplyDescriptor49D30 *descriptor;
    SequenceAppliedValues49D30 *value;
    struct108 *camera;
    struct127 *actor;
    SequenceLinkedObject49D30 *linked;

    (void)retainedTriplet;
    if (D_800C35EA[group] != 1) return;
    D_800C3638 = 0;
    if (D_800C35F8 == 255) {
        D_800C35F8 = func_15023264(group, D_800C35B0[group]);
    }
    count = &D_800C363A[group];
    limit = *count;
    pass = 0;
    do {
        index = 0;
        if (limit > 0) {
            do {
                if (D_800C35D0[group][index] == 0 || D_800C35C8[group][index] == 0) goto nextRecord;

                descriptor = &((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index];
                if (pass == 0) {
                    if (descriptor->kind == 1) goto nextRecord;
                } else {
                    if (descriptor->kind != 1) goto nextRecord;
                }
                if (descriptor->kind == 1) {
                    camera = D_800DBFF0;
                    if (index != D_800C35F8) goto nextRecord;

                    if (!(camera->unk2C & 0x40000)) {
                        if (D_800C3671 == 0) func_1512D560((u8 *)camera, 5, (void *)(u32)group);
                        func_15128CB0(camera);
                    }
                    value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    if (value->parameter34 == -9999.0f) {
                        D_800C3600.adjustment08 = 0.0f;
                    } else {
                        if (value->parameter34 < -20.0f) value->parameter34 = -20.0f;
                        else value->parameter34 = value->parameter34 > 40.0f ? 40.0f : value->parameter34;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                        D_800C3600.adjustment08 = value->parameter34;
                    }
                    if (value->parameter3C == -9999.0f) {
                        parameter3C = 0.0f;
                    } else {
                        if (value->parameter3C < -20.0f) value->parameter3C = -20.0f;
                        else value->parameter3C = value->parameter3C > 40.0f ? 40.0f : value->parameter3C;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                        parameter3C = value->parameter3C;
                    }
                    if (value->parameter40 == -9999.0f) {
                        parameter40 = 0.0f;
                    } else {
                        if (value->parameter40 < -20.0f) value->parameter40 = -20.0f;
                        else value->parameter40 = value->parameter40 > 40.0f ? 40.0f : value->parameter40;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                        parameter40 = value->parameter40;
                    }
                    D_800C3600.group = group;
                    descriptor = &((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index];
                    D_800C3600.x = value->x;
                    D_800C3600.y = value->y;
                    D_800C3600.z = value->z;
                    if (descriptor->argument == 1) {
                        D_800C3600.active = 0;
                        D_800C3600.zero20 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[descriptor->reference].x;
                        D_800C3600.angle24 = value->verticalOffset +
                            (((SequenceAppliedValues49D30 *)D_800C3958[group])[descriptor->reference].y + (f32)descriptor->verticalOffset);
                        D_800C3600.heading28 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[descriptor->reference].z;
                        D_800C3600.adjustment30 = parameter3C;
                        D_800C3600.adjustment34 = parameter40;
                        D_800C3600.adjustment2C = -value->rotationZ;
                    } else if (descriptor->argument == 2) {
                        actor = (struct127 *)func_15083E90((u8)descriptor->reference);
                        if (actor == NULL) goto reloadCount;
                        D_800C3600.active = 0;
                        D_800C3620 = actor->x_position;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                        D_800C3624 = value->verticalOffset + (actor->y_position +
                            (f32)((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index].verticalOffset);
                        D_800C3628 = actor->z_position;
                        D_800C3600.adjustment30 = parameter3C;
                        D_800C3600.adjustment34 = parameter40;
                        D_800C3600.adjustment2C = -value->rotationZ;
                    } else if (descriptor->argument == 3) {
                        linked = (SequenceLinkedObject49D30 *)func_151149AC((u8)descriptor->reference);
                        if (linked == NULL) goto reloadCount;
                        D_800C3600.active = 0;
                        D_800C3620 = (f32)linked->x;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                        D_800C3624 = value->verticalOffset + (f32)(linked->y +
                            ((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index].verticalOffset);
                        D_800C3628 = (f32)linked->z;
                        D_800C3600.adjustment30 = parameter3C;
                        D_800C3600.adjustment34 = parameter40;
                        D_800C3600.adjustment2C = -value->rotationZ;
                    } else if (descriptor->argument == 0) {
                        D_800C3600.active = 1;
                        D_800C3600.zero20 = -value->rotationZ;
                        D_800C3600.angle24 = value->rotationX;
                        D_800C3600.heading28 = value->rotationY;
                        D_800C3600.adjustment2C = parameter3C;
                        D_800C3600.adjustment30 = parameter40;
                        D_800C3600.y += value->verticalOffset;
                    }
                    if (D_800C3671 == 0) func_1512D560((u8 *)camera, 7, &D_800C3600);
                } else if (descriptor->kind == 3) {
                    linked = (SequenceLinkedObject49D30 *)func_151149AC(descriptor->argument);
                    if (linked == NULL) goto reloadCount;
                    linked->status4E = 0;
                    /* Retail performs this byte-mask store twice. */
                    linked->flags6F &= 0x7F;
                    linked->flags6F &= 0x7F;

                    linked->x = (s16)(s32)((SequenceAppliedValues49D30 *)D_800C3958[group])[index].x;
                    value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    linked->y = (s16)(s32)(value->verticalOffset + value->y);
                    linked->z = (s16)(s32)((SequenceAppliedValues49D30 *)D_800C3958[group])[index].z;
                    linked->rotationX = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].rotationX;
                    linked->rotationY = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].rotationY;
                    linked->rotationZ = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].rotationZ;
                    value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    if (value->scaleX != -9999.0f) {
                        linked->scaleX = value->scaleX * 0.01f;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    }
                    if (value->scaleY != -9999.0f) {
                        linked->scaleY = value->scaleY * 0.01f;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    }
                    if (value->scaleZ != -9999.0f) {
                        linked->scaleZ = value->scaleZ * 0.01f;
                        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    }
                    intensity = (s32)value->parameter34;
                    if (intensity >= 256) linked->intensity = 255;
                    else if (intensity < 0) linked->intensity = 0;
                    else linked->intensity = intensity;
                } else if (descriptor->kind == 2) {
                    func_1502178C((struct127 *)func_15083E90(descriptor->argument), group, index);
                } else if (descriptor->kind == 4) {
                    /* Preserve the local triplet that retail does not publish. */
                    retainedTriplet[0] = descriptor->argument;
                    retainedTriplet[1] = descriptor->argument;
                    retainedTriplet[2] = descriptor->argument;
                    goto nextRecord;
                } else if (descriptor->kind == 5) {
                    value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[index];
                    if (!(value->parameter34 >= 1.0f)) goto nextRecord;
                    func_1517D5FC((s16)(s32)value->x, (s16)(s32)value->y, (s16)(s32)value->z,
                        0, (s32)value->scaleX, (s32)value->scaleY);
                }
reloadCount:
                limit = *count;
nextRecord:
                index++;
            } while (index < limit);
        }
        pass++;
    } while (pass != 2);
    D_800C3638 = 1;
}

typedef struct { f32 doubledSpeed; } SequenceMotionFeedback49D30;
/* The SDK names a word; this query reads and writes only its first byte. */
extern s32 D_800D35DC;
#define ACTOR_PROBE_SLOT_49D30 (*(u8 *)&D_800D35DC)
void func_1510E7A4(s32,s32,s32,s32,s32,s32,f32,f32,f32,f32,u16,s32,f32,f32);
void func_15062BDC(struct127 *, f32, f32);
void func_1506160C(struct127 *, u8, u8, u8, u8);

/* Apply enabled type-two channels to one actor, then refresh its motion state. */
void func_1502178C(void *expectedActor, s32 group, s32 index) {
    s32 cursor;
    f32 probeHeight;
    f32 probeY;
    s32 limit;
    struct127 *actor;
    f32 previousPosition[3];
    s32 scaleChanged;
    SequenceAppliedValues49D30 *value;
    f32 angle;
    u8 probeSlot;
    u16 **activeCounts;
    f32 distance;

    if (D_800C35EA[group] != 1) return;
    D_800C3638 = 0;
    if (index != -1) {
        cursor = index;
        limit = (s32)((u32)index + 1U);
    } else {
        cursor = 0;
        limit = D_800C363A[group];
    }
    activeCounts = &D_800C35C8[group];
    for (; cursor < limit; cursor++) {
        if ((*activeCounts)[cursor] == 0) continue;
        if (((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[cursor].kind != 2) continue;
        actor = (struct127 *)func_15083E90(((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[cursor].argument);
        if (actor == NULL || actor != expectedActor) continue;
        probeSlot = ((struct127 *)expectedActor - D_800CC2D0) + 1;
        /* Capture XYZ before applying the channel position. */
        previousPosition[0] = actor->x_position;
        previousPosition[1] = actor->y_position;
        previousPosition[2] = actor->z_position;
        actor->x_position = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].x;
        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor];
        actor->y_position = value->verticalOffset + value->y;
        actor->unk1CC = actor->y_position;
        actor->z_position = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].z;
        scaleChanged = 0;
        if (D_800C3C88 == 0) {
            actor->xz_velocity =
                (actor->z_position - previousPosition[2]) * (actor->z_position - previousPosition[2]) +
                (actor->x_position - previousPosition[0]) * (actor->x_position - previousPosition[0]);
            if (actor->xz_velocity != 0.0f) {
                distance = sqrtf(actor->xz_velocity);
                actor->xz_velocity = distance + distance;
            }
        } else {
            actor->xz_velocity = 0.0f;
        }
        if (actor->unk31C != NULL) {
            ((SequenceMotionFeedback49D30 *)actor->unk31C)->doubledSpeed =
                actor->xz_velocity + actor->xz_velocity;
        }
        actor->pad54 = 0.0f;
        actor->unkCC = 0;
        ACTOR_PROBE_SLOT_49D30 = probeSlot;
        probeY = actor->y_position;
        func_1510E7A4((s32)&actor->pad188, (s32)&actor->unk18C,
            (s32)&probeHeight, (s32)&actor->unk118, (s32)&actor->unk184,
            (s32)((u8 *)actor + 0x1A2), actor->x_position, probeY,
            actor->z_position, probeY, 0, (s32)actor, -10000.0f,
            ((struct127 *)expectedActor)->y_position);
        ACTOR_PROBE_SLOT_49D30 = 0;
        actor->unk180 = probeHeight;
        probeY = actor->y_position;
        actor->unkD0 = 0;
        actor->unk28 = probeY - actor->unk180;
        if (actor->interaction_state == 1) {
            if (actor->unk118 != -10000.0f && probeY < actor->unk118) {
                actor->in_water = 1;
            } else {
                actor->in_water = 0;
                actor->unkB2 = 0;
            }
        }
        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor];
        if (value->scaleX != -9999.0f) {
            actor->xz_scale = value->scaleX * 0.01f;
            actor->unk154 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].scaleX * 0.01f;
            scaleChanged = 1;
            value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor];
        }
        if (value->scaleY != -9999.0f) {
            actor->y_scale = value->scaleY * 0.01f;
            actor->unk158 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].scaleY * 0.01f;
            scaleChanged = 1;
        }
        if (scaleChanged != 0) func_15062BDC(actor, actor->xz_scale, actor->y_scale);
        actor->unkB8 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].rotationX;
        angle = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].rotationY + 180.0f;
        if (angle >= 360.0f) {
            do { angle -= 360.0f; } while (angle >= 360.0f);
        }
        if (angle < 0.0f) {
            do { angle += 360.0f; } while (angle < 0.0f);
        }
        /* Retail converts through unsigned word before the quarter-turn bias. */
        actor->unk78 = (u16)((u32)(angle * 182.04445f) - 0x4000U);
        actor->unk7A = actor->unk78;
        actor->unk76 = actor->unk78;
        actor->unk40 = angle;
        actor->unkC4 = ((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].rotationZ;
        value = &((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor];
        if (value->parameter34 < 0.0f) value->parameter34 = 0.0f;
        else value->parameter34 = value->parameter34 > 255.0f ? 255.0f : value->parameter34;
        func_1506160C(actor, 1,
            (u8)(u32)((SequenceAppliedValues49D30 *)D_800C3958[group])[cursor].parameter34, 0, 0);
        actor->old_x_position = actor->x_position;
        actor->old_y_position = actor->y_position;
        actor->old_z_position = actor->z_position;
    }
    D_800C3638 = 1;
}

typedef struct {
    u8 retained00[5];
    s8 reference;
    s16 verticalOffset;
} SequenceFocusKey49D30;

/* Return direct outputs when selected; otherwise fill the channel focus point. */
s32 func_15021DB8(f32 *first, f32 *second, f32 *third,
        f32 *focus, s32 actorIndex, s32 group) {
    s32 index;
    s32 count;
    u16 *active;
    SequenceApplyDescriptor49D30 *descriptor;
    u8 *header;
    SequenceFocusKey49D30 *key;
    s32 reference;
    struct108 *camera;
    s32 rowOffset;
    s32 columnOffset;

    if (D_800C35EA[group] != 1) return 0;
    count = D_800C363A[group];
    index = 0;
    if (count > 0) {
        active = D_800C35C8[group];
        for (; index < count; index++, active++) {
            if (*active != 0) {
                descriptor = &((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index];
                if (descriptor->kind == 2 && D_800CC2D0[actorIndex].unique_id == descriptor->argument) {
                    rowOffset = group * 120;
                    columnOffset = index * 4;
                    header = *(u8 **)((u8 *)D_800C3960 + rowOffset + columnOffset);
                    if (header[2] != 255) {
                        key = &((SequenceFocusKey49D30 *)*(RecordMaximum49D30 **)((u8 *)D_800C3688 + rowOffset + columnOffset))[header[2]];
                        reference = key->reference;
                        focus[0] = ((SequenceAppliedValues49D30 *)D_800C3958[group])[reference].x;
                        focus[1] = ((SequenceAppliedValues49D30 *)D_800C3958[group])[reference].y + (f32)key->verticalOffset;
                        focus[2] = ((SequenceAppliedValues49D30 *)D_800C3958[group])[reference].z;
                        return 0;
                    }
                    if (header[1] != 255) {
                        key = &((SequenceFocusKey49D30 *)D_800C3688[group][index])[header[1]];
                        if (key->reference == 0) {
                            *first = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].directFirst;
                            *second = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].directSecond;
                            *third = ((SequenceAppliedValues49D30 *)D_800C3958[group])[index].directThird;
                            return 1;
                        }
                        camera = D_800DBFF0;
                        focus[0] = camera->unk2F8;
                        focus[1] = camera->unk2FC + (f32)key->verticalOffset;
                        focus[2] = camera->unk300;
                        return 0;
                    }
                    focus[0] = -99999.0f;
                    focus[1] = -99999.0f;
                    focus[2] = -99999.0f;
                    return 0;
                }
            }
        }
    }
    return 0;
}

extern f32 D_80096A14;
#define PAIR_GATE_49D30 D_800C35EA
#define PAIR_COUNT_49D30 D_800C363A
#define PAIR_ACTIVE_49D30 D_800C35C8
#define PAIR_TAGS_49D30 D_800C35F0
#define PAIR_RECORDS_49D30 D_800C3958
#define PAIR_RECORD_RELOAD_49D30(group) (((u8 *volatile *)D_800C3958)[group])
#define PAIR_ACTORS_49D30 ((u8 *)D_800CC2D0)

/* Find the actor's active group record and fill its two optional float pairs. */
s32 func_15022024(f32 *first, f32 *second, s32 actorIndex, s32 group) {
    s32 count;
    s32 index;
    u16 *active;
    u8 *tag;
    u8 *record;
    f32 missing;

    if (PAIR_GATE_49D30[group] != 1) {
        return 0;
    }
    count = PAIR_COUNT_49D30[group];
    index = 0;
    if (count <= 0) {
        return 0;
    }
    active = PAIR_ACTIVE_49D30[group];
    do {
        if (*active != 0) {
            tag = PAIR_TAGS_49D30[group] + index * 8;
            if (*(u16 *)tag == 2 &&
                PAIR_ACTORS_49D30[actorIndex * 0x32C + 0x3B] == tag[2]) {
                missing = D_80096A14;
                first[1] = 0.0f;
                second[1] = 0.0f;
                first[0] = 0.0f;
                second[0] = 0.0f;
                record = PAIR_RECORDS_49D30[group] + index * 0x44;
                if (*(f32 *)(record + 0x3C) != missing) {
                    second[0] = *(f32 *)(record + 0x3C);
                    second[1] = second[0];
                    /* Retail reloads the table only after the output stores. */
                    record = PAIR_RECORD_RELOAD_49D30(group) + index * 0x44;
                }
                if (*(f32 *)(record + 0x40) != missing) {
                    first[0] = *(f32 *)(record + 0x40);
                    first[1] = first[0];
                }
                return 1;
            }
        }
        index++;
        active++;
    } while (index < count);
    return 0;
}


void func_15022190(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C3594 = arg3;
    D_800C358C[0] = arg0;
    D_800C358C[1] = arg1;
    D_800C358C[2] = arg2;
    D_800C3663 = 1;
}

void func_150221E8(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C35A0 = arg3;
    D_800C3598[0] = arg0;
    D_800C3598[1] = arg1;
    D_800C3598[2] = arg2;
}

void func_15022234(s32 arg0) {
    D_800C3510[arg0] = 0;
}

void func_15022248(s32 arg0) {
    D_800C354A[arg0] = 0;
}

void func_1502225C(s32 value, s32 group) {
    s32 i = 0;
    u8 *count = &D_800C3510[group];
    s32 count_value = *count;
    s32 limit = count_value;

    if (count_value > 0) {
        do {
            if (value == D_800C3518[group][i]) {
                return;
            }
            i++;
        } while (i < limit);
    }

    D_800C3518[group][count_value] = value;
    *count = count_value + 1;
}

/* Reset the actor referenced by a live type-2 group record. */
void func_150222E0(s32 index, s32 group) {
    u8 *actor;
    u8 *record;
    if (D_800C35C8[group][index] == 0) {
        return;
    }
    record = D_800C35F0[group] + (u32)index * 8;
    if (*(u16 *)record != 2) {
        return;
    }
    actor = func_15083E90(record[2]);
    if (actor != NULL) {
        actor[0x6C] = 0;
        actor[0x6D] = 0;
        actor[0x6A] = 0;
        actor[0x6B] = 0;
        *(u16 *)(actor + 0x282) = 0;
        *(u16 *)(actor + 0x27A) = 0;
        *(u16 *)(actor + 0x27C) = 0;
        *(u16 *)(actor + 0x27E) = 0;
        *(u16 *)(actor + 0x280) = 0;
        func_1507E7E4(actor, 0, 3, 0xFFFF, 10);
        actor[0x71] = 0;
    }
}

typedef struct {u8 bytes[0x30];} GroupSpawnDescriptor15022398;
extern GroupSpawnDescriptor15022398 *D_800D20FC;
extern u8 D_800D2100;
s32 func_15083E0C(u8);
struct127 *func_1505EEF4(s32);
s32 func_15082A44(u8 *, s32, s32, s32, s32);
void func_1505E650(struct127 *, u16, f32, f32, f32, f32, s32);

/* Restore the actor referenced by an enabled type-two group record. */
/* Group zero restores state 0. Other groups promote state 3 to 4. */
void func_15022398(s32 index, s32 group) {
    struct127 *actor;
    s32 key;
    s32 identity;

    if (D_800C35C8[group][index] == 0) return;
    if (*(u16 *)(D_800C35F0[group] + (u32)index * 8) != 2) return;
    identity = D_800C35F0[group][(u32)index * 8 + 2];
    key = func_15083E0C((u8)identity);
    if (key == -1) return;
    actor = func_1505EEF4(key);
    if (actor != NULL) {
        if (actor->unk5 == 3) {
            if (D_800C35F0 != &D_800C35F0[group]) actor->unk5 = 4;
            else actor->unk5 = 0;
        }
        if (identity == 1) actor->unkF4 &= ~0x2A;
    } else if (key < D_800D2100) {
        func_15082A44((u8 *)&D_800D20FC[key], key, 0, group, 0);
        actor = func_1505EEF4(key);
        if (actor != NULL) {
            func_1505E650(actor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1);
            func_1502225C((s32)((u32)actor - (u32)D_800CC2D0) /
                (s32)sizeof(struct127), group);
        }
    }
}


typedef struct GroupActorRecord15022528 {
    u16 kind;
    u8 actorId;
    u8 reserved03[5];
} GroupActorRecord15022528;
/* Dispatch enabled type-two records; refresh the count after processing a descriptor. */
void func_15022528(s32 group) {
    s32 index;
    s32 count;
    u8 *actor;
    count = D_800C363A[group];
    for (index = 0; index < count; index++) {
        if (D_800C35D0[group][index] && D_800C35C8[group][index]) {
            if (((GroupActorRecord15022528 *)D_800C35F0[group])[index].kind != 2) {
                /* Other record kinds only refresh the group count below. */
            } else {
                actor = func_15083E90(((GroupActorRecord15022528 *)D_800C35F0[group])[index].actorId);
                if (actor != NULL) {
                    func_1502178C((struct127 *)actor, group, index);
                }
            }
            count = D_800C363A[group];
        }
    }
}


void func_15022640(s32 value, s32 group) {
    s32 i = 0;
    u8 *count = &D_800C354A[group];
    s32 count_value = *count;
    s32 limit = count_value;

    if (count_value > 0) {
        do {
            if (value == D_800C3550[group][i]) {
                return;
            }
            i++;
        } while (i < limit);
    }

    D_800C3550[group][count_value] = value;
    *count = count_value + 1;
}

void func_150226BC(s32 index, s32 group) {
    u8 *actor;
    u8 *record;

    if (D_800C35C8[group][index] == 0) {
        return;
    }
    record = D_800C35F0[group] + (u32)index * 8;
    if (*(u16 *)record != 3) {
        return;
    }
    actor = func_151149AC(record[2]);
    if (actor != NULL) {
        if (actor[0x6E] == 1) {
            func_15022640(actor[0x72], group);
            actor[0x6E] = 0;
        }
    }
}

void func_15022754(s32 index) {
    s32 i = 0;
    u8 *count = &D_800C363A[index];

    if (*count > 0) {
        do {
            func_150226BC(i, index);
            i++;
        } while (i < *count);
    }
}

void func_150227BC(s32 group) {
    s32 i;
    u8 *count = &D_800C354A[group];
    s32 row_offset = group * 30;
    u8 *entry;

    if (*count > 0) {
        /* IDO schedules the row offset before the index when these start together. */
        i = 0; entry = (u8 *)D_800C3550 + row_offset;
        do {
            func_151149AC(*entry)[0x6E] = 1;
            i++;
            entry++;
        } while (i < *count);
    }
}

/* Run both callbacks per active entry, reloading the count after each pair. */
void func_15022848(s32 index) {
    s32 i;
    u8 *count;

    if (D_800C35EA[index] == 1) {
        D_800C3638 = 0;
        count = &D_800C363A[index];
        for (i = 0; i < *count; i++) {
            func_15022398(i, index);
            func_150222E0(i, index);
        }
        D_800C3638 = 1;
    }
}

/* Process live group actors; the helper may change the remaining entries. */
void func_150228E4(s32 group) {
    s32 index;
    u8 *cursor;

    index = 0;
    if (D_800C3510[group] > 0) {
        cursor = D_800C3518[group];
        do {
            if (D_800CC2D0[*cursor].interaction_state != 0) {
                func_15060F28(&D_800CC2D0[*cursor], 0);
            }
            index++;
            cursor++;
        } while (index < D_800C3510[group]);
    }
}

/* Both state callbacks receive the actor that retail keeps live in a0. */
void func_15022998(s32 *actor) {
    s32 state = *actor;

    if (state == 0x1B || state == 4) {
        void (*update)(s32) = D_80086014[state];

        if (update != NULL) {
            update((s32)actor);
        }
    }
}

extern u8 D_800CBFDF[];
/* Find an enabled type-two descriptor for the actor or its linked identity. */
s32 func_150229E4(struct127 *actor) {
    s32 group = 0;
    s32 index;
    s32 ownerSlot;
    u8 identity;
    u16 *enabled;
    GroupActorRecord15022528 *record;

    if (actor == NULL) return 0;
    if (actor->interaction_state == 0) return 0;
    if (D_800C35C8[0] == NULL) return 0;
    if (actor->unk5 == 4) group = 1;
    ownerSlot = actor->unk65;
    if (ownerSlot != 0) identity = D_800CBFDF[ownerSlot * sizeof(struct127)];
    else identity = actor->unique_id;
    index = 0;
    if (D_800C363A[group] > 0) {
        enabled = D_800C35C8[group];
        do {
            if (*enabled != 0) {
                record = (GroupActorRecord15022528 *)(D_800C35F0[group] + index * 8);
                if (record->kind == 2 && record->actorId == identity) {
                    if (ownerSlot == 0) return 1;
                    return 2;
                }
            }
            index++;
            enabled++;
        } while (index < D_800C363A[group]);
    }
    return 0;
}

/* Find an enabled descriptor whose tag matches the selected record. */
s32 func_15022B08(s32 recordIndex, s32 category) {
    extern u8 *D_800DBEF4;
    s32 i = 0;
    u16 *enabled;

    if (D_800C363A[category] > 0) {
        enabled = D_800C35C8[category];
        do {
            if (*enabled != 0) {
                if (D_800C35F0[category][i * 8 + 2] ==
                    ((u8 (*)[0xA0])D_800DBEF4)[recordIndex][0x72]) {
                    return 1;
                }
            }
            i++;
            enabled++;
        } while (i < D_800C363A[category]);
    }
    return 0;
}

/* Angle directives are eight-byte events with a float value and byte kind. */
typedef struct {
    f32 angle;
    u8 retained04;
    u8 kind;
    u8 retained06[2];
} SequenceAngleEvent49D30;
extern f32 D_80096A18;
f32 cosf(f32);
f32 sinf(f32);

/* Apply the first translation/rotation directive to every live point track. */
void func_15022BA4(s32 group) {
    s32 index;
    s32 channel;
    s32 point;
    s32 count;
    s32 skipAngles;
    u16 **preferredCounts;
    u16 *searchCount;
    u8 **pointRow;
    u8 **pointCell;
    u8 **eventCell;
    SequenceApplyDescriptor49D30 *directive;
    SequenceFrameKey49D30 *key;
    SequenceAngleEvent49D30 *angleEvent;
    struct127 *actor;
    SequenceLinkedObject49D30 *linked;
    f32 x, y, z;
    f32 deltaAngle;
    f32 cosine;
    f32 sine;
    f32 dx, dy, dz;
    s16 originX;

    count = D_800C363A[group];
    if (count <= 0) return;
    searchCount = D_800C35C8[group];
    index = 0;
    do {
        if (*searchCount == 0) goto nextDirective;
        directive = &((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index];
        if (directive->kind == 6) {
            if (D_800C3663 == 0) {
                key = (SequenceFrameKey49D30 *)D_800C3868[group][index];
                func_15022190(key->x, key->y, key->z, 0.0f);
                directive = &((SequenceApplyDescriptor49D30 *)D_800C35F0[group])[index];
            }
            if (directive->argument == 0) {
                actor = (struct127 *)func_15083E90((u8)directive->reference);
                if (actor == NULL) return;
                x = actor->x_position;
                y = actor->y_position;
                z = actor->z_position;
                pointRow = D_800C3868[group];
                goto translate;
            } else if (directive->argument == 1) {
                linked = (SequenceLinkedObject49D30 *)func_151149AC(directive->reference & 0xFF);
                if (linked == NULL) return;
                x = (f32)linked->x;
                y = (f32)linked->y;
                z = (f32)linked->z;
                pointRow = D_800C3868[group];
            } else return;
translate:
            key = (SequenceFrameKey49D30 *)pointRow[index];
            dx = x - (f32)key->x;
            dy = y - (f32)key->y;
            dz = z - (f32)key->z;
            for (channel = 0; channel < D_800C363A[group]; channel++) {
                pointCell = &pointRow[channel];
                for (point = 0; point < D_800C35C8[group][channel]; point++) {
                    key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                    key->x = (s16)(s32)((f32)key->x + dx);
                    key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                    key->y = (s16)(s32)((f32)key->y + dy);
                    key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                    key->z = (s16)(s32)((f32)key->z + dz);
                }
            }
            return;
        }
        if (directive->kind != 7) goto nextDirective;
        /* Capture the first starting angle before the optional origin call. */
        deltaAngle = 0.0f;
        count = D_800C35D0[group][index];
        angleEvent = (SequenceAngleEvent49D30 *)D_800C3778[group][index];
        channel = 0;
        if (count > 0) {
angleSearch:
            angleEvent = &((SequenceAngleEvent49D30 *)D_800C3778[group][index])[channel];
            channel++;
            if (angleEvent->kind == 7) {
                deltaAngle = angleEvent->angle;
            } else if (channel < count) goto angleSearch;
            channel = 0;
        }
        if (D_800C3663 == 0) {
            key = (SequenceFrameKey49D30 *)D_800C3868[group][index];
            func_15022190(key->x, key->y, key->z, deltaAngle);
        }
        /* The same work value now retains the requested angular change. */
        deltaAngle = D_800C3594 - deltaAngle;
        pointRow = D_800C3868[group];
        D_800C35A4 = deltaAngle;
        key = (SequenceFrameKey49D30 *)pointRow[index];
        y = (f32)key->y;
        x = (f32)key->x;
        z = (f32)key->z;
        /* Keep one radians snapshot across both opaque math calls. */
        dy = deltaAngle * D_80096A18;
        cosine = cosf(dy);
        sine = sinf(dy);
        /* Radians is dead; retain the vertical translation for all points. */
        dy = (f32)D_800C358C[1] - y;
        preferredCounts = &D_800C35D8[group];
        for (; channel < D_800C363A[group]; channel++) {
            pointCell = &pointRow[channel];
            skipAngles = 0;
            for (point = 0; point < D_800C35C8[group][channel]; point++) {
                originX = D_800C358C[0];
                key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                dx = (f32)key->x - x;
                dz = (f32)key->z - z;
                y = (dx * cosine) + (dz * sine);
                dz = (-dx * sine) + (dz * cosine);
                key->x = (s16)(s32)((f32)originX + y);
                key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                key->y = (s16)(s32)((f32)key->y + dy);
                key = &((SequenceFrameKey49D30 *)*pointCell)[point];
                key->z = (s16)(s32)((f32)D_800C358C[2] + dz);
            }
            if (((*preferredCounts)[channel] != 0) &&
                (((s8 *)D_800C3688[group][channel])[0x20] == 7)) skipAngles = 1;
            if (skipAngles == 0) {
                count = D_800C35D0[group][channel];
                eventCell = &D_800C3778[group][channel];
                for (point = 0; point < count; point++) {
                    angleEvent = &((SequenceAngleEvent49D30 *)*eventCell)[point];
                    if (angleEvent->kind == 7) {
                        angleEvent->angle += deltaAngle;
                        count = D_800C35D0[group][channel];
                    }
                }
            }
        }
        return;
nextDirective:
        index++;
        searchCount++;
    } while (index < count);
}

/* Select the closest command event, or the first default group entry. */
s32 func_15023264(s32 group, s32 unused) {
    RecordMaximum49D30 **record;
    u8 *commands;
    s32 best;
    s32 selected;
    SequenceEvent49D30 *event;
    s32 index;
    s32 score;
    s32 liveCount;
    liveCount = D_800C363A[group];
    selected = -1;
    best = 99999;
    index = 0;
    if (liveCount > 0) {
        record = D_800C3688[group];
        do {
            commands = (u8 *)*record;
            if (commands != NULL) {
                event = NULL;
                score = func_15023BB0(commands + 0x18, 3, index, &event, 0, 0, 0, 0, 0, 0, group);
                if (event != NULL && score < best) {
                    best = score;
                    selected = *(s16 *)((u8 *)event + 2);
                }
            }
            index++;
            record++;
            liveCount = D_800C363A[group];
        } while (index < liveCount);
    }
    if (selected == -1) {
        selected = 0;
        index = 0;
        if (liveCount > 0) {
            commands = D_800C35F0[group];
            do {
                if (*(u16 *)commands == 1) {
                    selected = index;
                    break;
                }
                index++;
                commands += 8;
            } while (index <= liveCount - 1);
        }
    }
    return selected;
}

void func_150233BC(void) {
    bzero(D_800C3CA0, 0xA8);
}

void func_150233E4(void) {
    /* IDO schedules the cursor with the loop bounds on this line. */
    struct163 *entry = D_800C3CA0; do {
        if (entry->unk0 != 0) {
            func_1516D2E0(entry->unk34);
            entry->unk34 = NULL;
            entry->unk0 = 0;
        }
        entry++;
    } while (entry != &D_800C3D48);
}

void func_15023440(struct163 *arg0, s32 arg1) {
    if (arg1 != 0) {
        func_1516D2E0(arg0->unk34);
        arg0->unk34 = NULL;
    } else if (arg0->unkC != 0) {
        func_1516D328(arg0->unk34);
    } else {
        arg0->unk34 = NULL;
    }
    arg0->unk0 = 0;
}

/* Find an existing key or reset and claim a reusable table entry. */
struct163 *func_150234A4(u32 key, s32 reset) {
    struct163 *end = &D_800C3D48;
    struct163 *existing = NULL;
    struct163 *selected = NULL;
    struct163 *entry;

    key++;
    entry = D_800C3CA0;
    do {
        if ((u32)(s32)entry->unk0 == key) {
            if (reset && entry->unkC != 0) {
                selected = D_800C3CA0;
                func_15023440(selected, 1);
            } else {
                existing = entry;
            }
            break;
        }
        if (entry->unk0 == 0) {
            selected = entry;
            if (reset && entry->unkC != 0) {
                func_15023440(entry, 1);
            }
            break;
        }
        entry++;
    } while (entry != end);

    if (entry == &D_800C3D48) {
        selected = D_800C3CA0;
        func_15023440(selected, 1);
    }
    if (existing != NULL) {
        return existing;
    }
    if (selected != NULL) {
        selected->unk0 = key;
    }
    return selected;
}

extern f32 D_80096A1C;
extern struct127 *D_800D154C;
void func_1508F060(void);
void func_1507F640(void);

/* Reset the selected actor's movement, water state and transient flags. */
void func_150235DC(struct127 *unused_actor) {
    struct127 *actor;
    s32 cleared;

    D_800CC2D0[0].unk25C &= ~0x200;
    if (D_800C35AA == 0) {
        actor = (struct127 *)func_15083E90(1);
        if (actor != NULL) {
            D_800C3E78 = actor - D_800CC2D0;
            actor->xz_velocity = 0.0f;
            if (actor->unk31C != NULL) {
                *(f32 *)actor->unk31C = 0.0f;
            }
            actor->pad54 = 0.0f;
            actor->unkCC = 0;
            actor->unkD0 = 0;
            if (D_80096A1C != actor->unk118 && actor->y_position < actor->unk118) {
                actor->in_water = 1;
                actor->y_velocity = 0.0f;
                actor->gravity = 0.0f;
                if (actor->unk118 - 50.0f < actor->unk1A6 ||
                    (((u8 *)actor->unk31C)[0x20] & 1)) {
                    actor->unkB2 = 0;
                    func_1508F060();
                }
            } else {
                actor->in_water = 0;
                actor->unkB2 = 0;
                actor->y_velocity = -4.0f;
                actor->y_position = actor->unk180;
                actor->unk1CC = actor->unk180;
                actor->gravity = 5.0f;
            }
            actor->unk28 = actor->y_position - actor->unk180;
            actor->unk81 = 0;
            actor->unk83 = 0;
            actor->disable_run = 0;
            actor->disable_jump = 0;
            actor->stunned = 0;
            D_800D154C = actor;
            func_1507F640();
            ((u8 *)actor->unk31C)[0x23] = 0;
            actor->unk287 = 0;
            cleared = (s8)actor->unk287;
            actor->unk276 = 0;
            actor->unk282 = 0;
            actor->unk278 = 0;
            actor->unk286 = cleared;
            actor->unk285 = cleared;
            actor->unk284 = cleared;
        }
    }
}

extern u8 D_800C3E78;
void func_1504A730(void);
void func_1507E73C(struct127 *);
void func_150627D4(struct127 *);
void func_1507FEA0(struct127 *);
void func_15061B4C(void);

/* Update the 25 active actor slots, or dispatch the alternate update mode. */
void func_1502378C(void) {
    struct127 *actor = D_800CC2D0;
    s32 index = 0;

    if (D_800C3654[0] != 0) {
        func_1504A730();
    } else {
        u8 limit = 25;
        do {
            if (actor->interaction_state != 0) {
                D_800C3E78 = index;
                func_15022998((s32 *)actor);
                func_1507E73C(actor);
                if (func_150229E4(actor) != 0) {
                    func_1502178C(actor, 0, -1);
                    func_150627D4(actor);
                    func_1507FEA0(actor);
                    actor->unk2FF = 1;
                }
            }
            index++;
            actor++;
        } while (index != limit);
        func_15061B4C();
    }
}

typedef struct {
    f32 value;
    u8 linear, channel;
    s16 frame;
} SequenceKey49D30;

f32 func_150497E0(f32 *, s32, f32);
void func_1501FC8C(s32, f32, f32 *, f32 *, f32 *, s32);
void func_1501FE68(s32, f32, f32 *, s32);

#define TRACK ((f32 (*)[17])D_800C3958[group])[i]
#define KEYS ((SequenceKey49D30 *)D_800C3778[group][i])
#define SEQUENCE_KEY(n) (*(SequenceKey49D30 *)(D_800C3778[group][i] + ((n) << 3)))
#define KIND (*(u16 *)(D_800C35F0[group] + i * 8))
#define UNSET -9999.0f

/* Sample the active sequence's keyed channels, then apply its path and heading. */
void func_1501EC38(s32 group) {
    s32 previous[15], next[15], pivot[15], linear[15];
    f32 first[15], last[15];
    s32 count[15];
    f32 value[15];
    s32 j, k, i, ch, prior, scan;
    SequenceKey49D30 *key;
    f32 points[4];
    s32 flags, need, skip, left, seen, right, dst;
    f32 fraction;

    if (1 != D_800C35EA[group]) return;
    D_800C3638 = 0;
    for (i = 0; i < D_800C363A[group]; i++) {
        if (D_800C35C8[group][i]) {
            TRACK[0] = ((s16 *)D_800C3868[group][i])[0];
            TRACK[1] = ((s16 *)D_800C3868[group][i])[1];
            TRACK[2] = ((s16 *)D_800C3868[group][i])[2];
        } else {
            TRACK[0] = 0.0f;
            TRACK[1] = 0.0f;
            TRACK[2] = 0.0f;
        }
        if (KIND == 4) {
            TRACK[3] = 64.0f;
            TRACK[4] = 0.0f;
            TRACK[5] = 20.0f;
            TRACK[6] = 255.0f;
            TRACK[7] = 62.5f;
            TRACK[8] = 50.0f;
            TRACK[9] = 0.0f;
            TRACK[10] = 0.0f;
            TRACK[11] = 0.0f;
            TRACK[13] = 0.0f;
        } else {
            TRACK[3] = 0.0f;
            TRACK[4] = D_800C35A4;
            TRACK[5] = 0.0f;
            TRACK[6] = UNSET;
            TRACK[7] = UNSET;
            TRACK[8] = UNSET;
            TRACK[9] = 0.0f;
            TRACK[10] = 0.0f;
            TRACK[11] = 0.0f;
            TRACK[15] = UNSET;
            TRACK[16] = UNSET;
            TRACK[12] = UNSET;
        }
        TRACK[14] = 0.0f;
        if (KIND == 1) {
            TRACK[13] = UNSET;
        } else if (KIND == 2) {
            TRACK[13] = 255.0f;
        } else if (KIND == 5) {
            TRACK[6] = 32.0f;
            TRACK[7] = 32.0f;
            TRACK[13] = 1.0f;
        } else if (KIND == 3) {
            TRACK[6] = UNSET;
            TRACK[7] = UNSET;
            TRACK[8] = UNSET;
            TRACK[13] = 255.0f;
        }
        if (KEYS) {
            for (j = 0; j < 15; j++) {
                next[j] = -9999;
                previous[j] = -9999;
                pivot[j] = -9999;
                linear[j] = 1;
                count[j] = 0;
                first[j] = UNSET;
                last[j] = UNSET;
            }
            /* Keys are interleaved. Locate the first key at or after this frame. */
            for (j = 0; j < D_800C35D0[group][i]; j++) {
                key = (SequenceKey49D30 *)(D_800C3778[group][i] + (j << 3));
                ch = key->channel;
                if (pivot[ch] == -9999) {
                    if (key->frame >= D_800C35B0[group]) {
                        pivot[ch] = count[ch];
                        next[ch] = key->frame;
                    } else {
                        linear[ch] = key->linear;
                        previous[ch] = key->frame;
                    }
                }
                last[ch] = key->value;
                if (first[ch] == UNSET) first[ch] = key->value;
                count[ch]++;
            }
            for (j = 0; j < 15; j++) {
                value[j] = UNSET;
                if (previous[j] == -9999 && next[j] == -9999) continue;
                if (previous[j] == -9999) {
                    value[j] = first[j];
                } else if (next[j] == -9999) {
                    value[j] = last[j];
                } else {
                    fraction = (f32)(D_800C35B0[group] - previous[j]) / (next[j] - previous[j]);
                    flags = 6;
                    left = -1;
                    if (linear[j] == 0) {
                        /* Clamp missing outer spline samples to the nearest key. */
                        if (pivot[j] - 2 >= 0) {
                            flags |= 1;
                            skip = pivot[j] - 2;
                            need = 3;
                            dst = 0;
                        } else {
                            skip = pivot[j] - 1;
                            need = 2;
                            dst = 1;
                        }
                        if (pivot[j] + 1 < count[j]) {
                            flags |= 8;
                            need++;
                        }
                        seen = 0;
                        for (k = 0; k < D_800C35D0[group][i]; k++) {
                            if (!need) break;
                            if (SEQUENCE_KEY(k).channel == j) {
                                if (seen == skip) {
                                    points[dst++] = SEQUENCE_KEY(k).value;
                                    need--;
                                } else seen++;
                            }
                        }
                        if (!(flags & 1)) points[0] = points[1];
                        if (!(flags & 8)) points[3] = points[2];
                        value[j] = func_150497E0(points, 0, fraction);
                    } else {
                        /* Both bracketing keys were found in the first scan. */
#ifdef __GNUC__
                        /* GCC cannot infer the upper key from the earlier pivot scan. */
                        right = 0;
#endif
                        prior = 0;
                        for (scan = 0; scan < D_800C35D0[group][i]; scan++) {
                            if (SEQUENCE_KEY(scan).channel == j) {
                                if (left == -1) {
                                    if (1 + prior == pivot[j]) left = scan;
                                    else prior++;
                                } else {
                                    right = scan;
                                    break;
                                }
                            }
                        }
                        value[j] = KEYS[right].value - KEYS[left].value;
                        value[j] *= fraction;
                        value[j] += KEYS[left].value;
                    }
                }
            }
            if (value[10] == UNSET) value[10] = 0.0f;
            if (*D_800C3960[group][i] != 255) {
                func_1501FE68(i, value[10], &TRACK[4], group);
            } else if (value[7] != UNSET) {
                TRACK[4] = value[7];
            }
            if (value[8] != UNSET) TRACK[3] = value[8];
            if (value[6] != UNSET) TRACK[5] = value[6];
            if (value[5] != UNSET) TRACK[6] = value[5];
            if (value[4] != UNSET) TRACK[7] = value[4];
            if (value[3] != UNSET) TRACK[8] = value[3];
            if (value[1] != UNSET) TRACK[9] = value[1];
            if (value[2] != UNSET) TRACK[10] = value[2];
            if (value[0] != UNSET) TRACK[11] = value[0];
            if (value[14] != UNSET) TRACK[12] = value[14];
            if (value[9] != UNSET) TRACK[13] = value[9];
            if (value[11] != UNSET) TRACK[14] = value[11];
            if (value[13] != UNSET) TRACK[15] = value[13];
            if (value[12] != UNSET) TRACK[16] = value[12];
            func_1501FC8C(i, value[10], &TRACK[0], &TRACK[1], &TRACK[2], group);
        }
    }
    D_800C3638 = 1;
}

#undef TRACK
#undef KEYS
#undef SEQUENCE_KEY
#undef KIND
#undef UNSET
