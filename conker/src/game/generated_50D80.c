#include <ultra64.h>

/* Retail C recoveries and remaining placeholders for asm/50D80.s. */

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9;
    u16 unkA;
} Struct15024130;

extern Struct15024130 *D_800C3D50;
s32 func_1502A8A0();

void func_150238D0() {
}

s32 func_150238D8() {
    return 0;
}

typedef struct {
    s8 tag;
    u8 delta;
    s16 value;
    s8 filter4;
    s8 filter5;
    s16 mode;
} SequenceSearchRecord50D80;
/* Keep the existing caller's output view and eleven-word function type. */
typedef struct {
    u8 pad00[5];
    s8 colorIndex;
    s16 mode;
} SequenceEvent49D30;
extern SequenceSearchRecord50D80 *D_800C3688[][30];
extern u16 *D_800C35D8[];
extern s32 D_800C3640[];

s32 func_15023BB0(u8 *previous, s32 tag, s32 index, SequenceEvent49D30 **output,
                 s32 check_value, s32 value, s32 check4, s32 value4,
                 s32 check5, s32 value5, s32 slot) {
    SequenceSearchRecord50D80 *base;
    SequenceSearchRecord50D80 *current;
    u32 count;
    s32 time;
    s32 delta;
    s32 offset;

    base = D_800C3688[slot][index];
    if (base != NULL) {
        count = D_800C35D8[slot][index];
        current = base + 4;
        offset = (s32)((u8 *)current - (u8 *)base);
        time = base->value;
        while ((u32)(offset >> 3) < count) {
            delta = current->delta;
            if (delta == 0 && current->tag == 0) {
                time = current->value;
            } else {
                if ((u32)previous < (u32)current && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4)) &&
                    (check5 == 0 || (check5 == 1 && current->filter5 == value5))) {
                    *output = (SequenceEvent49D30 *)current;
                    return time;
                }
                while (delta == 0) {
                    if (current->tag == 0) {
                        time = current->value;
                        break;
                    }
                    offset += 8;
                    current++;
                    if ((u32)(offset >> 3) >= count) {
                        delta = current->delta;
                        break;
                    }
                    if ((u32)previous < (u32)current && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4)) &&
                        (check5 == 0 || (check5 == 1 && current->filter5 == value5))) {
                        *output = (SequenceEvent49D30 *)current;
                        return time;
                    }
                    delta = current->delta;
                }
                time += delta;
            }
            offset += 8;
            current++;
        }
    }
    *output = NULL;
    return D_800C3640[slot];
}

extern s32 D_800C35B0[];

/* Publish the last matching event at/before time and the first later event. */
void func_15023DE0(SequenceSearchRecord50D80 **before,
                  SequenceSearchRecord50D80 **after, s32 *before_time,
                  s32 *after_time, s32 index, s32 tag,
                  s32 check_value, s32 value, s32 check4, s32 value4,
                  s32 current_time, s32 slot) {
    SequenceSearchRecord50D80 *base;
    SequenceSearchRecord50D80 *current;
    u32 count;
    s32 time;
    s32 delta;
    s32 offset;
    s32 inner_time;

    if (before != NULL) {
        *before = NULL;
    }
    *after = NULL;
    if (before_time != NULL) {
        *before_time = 0;
    }
    *after_time = D_800C3640[slot];
    base = D_800C3688[slot][index];
    if (base != NULL) {
        count = D_800C35D8[slot][index];
        current = base + 4;
        offset = (s32)((u8 *)current - (u8 *)base);
        time = base->value;
        while ((u32)(offset >> 3) < count) {
            delta = current->delta;
            if (delta == 0 && current->tag == 0) {
                time = current->value;
            } else {
                if (current_time >= time && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                    if (before != NULL) {
                        *before = current;
                    }
                    if (before_time != NULL) {
                        *before_time = time;
                    }
                }
                if (current_time < time && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                    *after = current;
                    *after_time = time;
                    return;
                }
                count = D_800C35D8[slot][index];
                offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                delta = current->delta;
                while (delta == 0) {
                    if (current->tag == 0) {
                        time = current->value;
                        break;
                    }
                    offset += 8;
                    current++;
                    if ((u32)(offset >> 3) >= count) {
                        delta = current->delta;
                        break;
                    }
                    inner_time = D_800C35B0[slot];
                    if (inner_time >= time && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                        if (before != NULL) {
                            *before = current;
                        }
                        if (before_time != NULL) {
                            *before_time = time;
                        }
                        count = D_800C35D8[slot][index];
                        offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                    } else if (inner_time < time && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                        *after = current;
                        *after_time = time;
                        return;
                    }
                    delta = current->delta;
                }
                time += delta;
            }
            offset += 8;
            current++;
        }
    }
}

void func_15024130(s32 count, s32 arg1) {
    s32 i;

    for (i = 0; i < count; i++) {
        Struct15024130 *entry = &D_800C3D50[i];

        func_1502A8A0(entry->unk0, entry->unk8, entry->unkA, entry->unk4, arg1);
    }
}

extern u16 D_800C3C9A;

/* Insert a record before the first equal or greater sort key. */
void func_150241B4(Struct15024130 *entries, s32 *count, s32 value,
                   s32 tag, s32 parameter, s32 priority, s32 context) {
    s32 size = *count;
    s32 index = size;
    s32 i;
    if (size >= D_800C3C9A) {
        func_15024130(size, context);
        *count = 0;
        return;
    }
    for (i = 0; i < size; i++) {
        if (entries[i].unk4 >= priority) {
            index = i;
            break;
        }
    }
    for (i = size - 1; i >= index; i--) entries[i + 1] = entries[i];
    entries[index].unk0 = value;
    entries[index].unk8 = tag;
    entries[index].unk4 = priority;
    entries[index].unkA = parameter;
    *count = *count + 1;
}

s32 func_150242F8() {
    return 0;
}

s32 func_1502460C() {
    return 0;
}

s32 func_150265CC() {
    return 0;
}

s32 func_15029BB8() {
    return 0;
}

s32 func_1502A8A0() {
    return 0;
}
