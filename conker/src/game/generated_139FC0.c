#include <ultra64.h>
extern u8 D_800D9ED8[];
extern u8 D_800D9B68[4][3];
extern u8 D_800D9B78[4][3];
extern u16 D_800D9E70[4][3];
extern u8 D_800D9E88[4][3];
extern u8 D_800D9E98[4][3];
extern u8 D_800D9EA8[4][3];
extern u8 D_800D9EB4[3];
extern u8 D_800D9EB8[4][3];
extern u8 *D_800DBFF0;
extern s32 D_800BE9E4;
f32 func_150489B0(u8);
extern s8 D_800BC448[];
extern u16 D_80091D20[];
extern s32 D_800D9F58;
extern s32 D_800D9F5C;
extern u8 D_800D9F68[];
extern u8 D_1A37E0;
void func_10004074(void *);
void *allocate_memory(s32, s32, s32, s32);
void *func_10003C6C(s32, s32, s32, s32, s32);
s32 func_10004514(s32, void *, u32, s32);
s32 func_10006240(void *, void *, u32);
s32 func_1510D374(s32);
u32 func_1510D0EC(s32, s32 *, s32, s32);
extern u32 D_800B0E58[];
extern u16 D_800B87A0[];
extern u8 D_800DBDBA;
extern u32 D_8003809C;
extern u8 D_800D9F60;
extern s32 D_8003C8E0;
extern s32 D_800DBDBC;
void func_150AD770(void);
void func_1510D694(s32 arg0);
void func_1510D720(s32 arg0);

/* Step the active player palette and modulate both colors with the phase table. */

void func_1510CB10(s32 slot) {
    typedef struct {
        u8 pad[0x5F0];
        u32 flags;
        u8 tail[0x3AC];
    } PalettePlayer;
    f32 sample;
    s32 channel;
    s32 step;
    s32 value;
    s32 custom;
    s32 target;
    s32 difference;
    s32 magnitude;

    if (((PalettePlayer *)D_800DBFF0)[slot].flags & 1) {
        /* A nonzero first channel selects the custom target for all three. */
        custom = D_800D9EB8[slot][0];
        step = (s32)((u32)D_800BE9E4 << 1);
        for (channel = 0; channel < 3; channel++) {
            value = D_800D9EA8[slot][channel];
            target = custom ? D_800D9EB8[slot][channel] : D_800D9EB4[channel];
            difference = target - value;
            if (difference != 0) {
                magnitude = difference < 0 ? -difference : difference;
                if (magnitude < step) {
                    value = target;
                } else if (difference < 0) {
                    value = (s32)((u32)value - (u32)step);
                } else {
                    value = (s32)((u32)value + (u32)step);
                }
                D_800D9EA8[slot][channel] = value;
            }
            /* Keep the full stepped value. Only the stored byte wraps. */
            sample = func_150489B0((u8)(D_800D9E70[slot][channel] >> 4));
            sample *= (u32)D_800D9E98[slot][channel];
            difference = (s32)sample;
            difference = (s32)((u32)difference + (u32)value - 0x7F);
            if (difference >= 0) {
                D_800D9B68[slot][channel] += (u32)difference;
            } else {
                D_800D9B78[slot][channel] -= (u32)difference;
            }
            /* Both colors wrap to bytes before either clamp. */
            if (D_800D9B68[slot][channel] >= 0x80) {
                D_800D9B68[slot][channel] = 0x7F;
            }
            if (D_800D9B78[slot][channel] >= 0x80) {
                D_800D9B78[slot][channel] = 0x7F;
            }
            D_800D9E70[slot][channel] += D_800D9E88[slot][channel];
            D_800D9E70[slot][channel] &= 0xFFF;
        }
        D_800D9EB8[slot][0] = 0;
    }
}

Gfx *func_1510CDB8(Gfx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    gDPSetPrimColor(arg0++, 0xF2, 0,
                   D_800D9B68[arg3][0], D_800D9B68[arg3][1], D_800D9B68[arg3][2], arg1);
    gDPSetEnvColor(arg0++,
                  D_800D9B78[arg3][0], D_800D9B78[arg3][1], D_800D9B78[arg3][2], arg2);
    return arg0;
}

s32 func_1510CE60(void *volatile data, s32 unresolvedOnly, s32 retain, s32 priority, s32 *volatile output) {
    s16 *list;
    s32 i;
    /* A failed lookup can leave the previous extent intact. */
    s32 extent;
    s32 adjustment;
    u32 resource;
    s32 failed = 0;
    /* Tagged commands reuse the last resolver result. */
    u32 address;
    s8 *first;
    s32 count;
    s32 listLength;
    s32 id;
    s32 byteIndex;
    u32 bit;
    u8 tracked[0x3CB];
    s8 *command;

    if (output != NULL) {
        for (i = 0; i < (s32)sizeof(tracked); i++) {
            tracked[i] = 0;
        }
        count = 0;
    }

    /* Read the first opcode before entering the indexed command scan. */
    i = 0;
    first = data;
    command = first;
    if (*first != -0x21) {
        do {
            if (*command == -3) {
                resource = *(u32 *)(command + 4);
                if ((!unresolvedOnly || (resource & 0xFF000000) == 0)
                    && (resource & 0xFF000000) < 0x06000000) {
                    adjustment = (s32)resource >> 22;
                    bit = resource & 0x0F000000;
                    resource &= 0xF03FFFFF;
                    if (bit == 0) {
                        address = func_1510D0EC(resource, &extent, priority, retain);
                        *(u32 *)(command + 4) = address;
                        if (output != NULL) {
                            bit = 1 << (resource & 7);
                            if ((tracked[(s32)resource >> 3] & bit) == 0) {
                                tracked[(s32)resource >> 3] |= bit;
                                count++;
                            }
                        }
                    } else {
                        adjustment = 0;
                    }
                    if (address == 0x80000000) {
                        failed = 1;
                    }
                    if (adjustment != 0) {
                        resource = *(u32 *)(command + 4);
                        if (adjustment & 1) {
                            resource += (u32)extent - 0x200;
                            *(u32 *)(command + 4) = resource;
                        } else if (adjustment & 2) {
                            resource += (u32)extent - 0x20;
                            *(u32 *)(command + 4) = resource;
                        }
                        *(u32 *)(command + 4) = resource | ((adjustment & 0x3C) << 22);
                    }
                }
            }
            i++;
            command = &((s8 (*)[8])data)[i][0];
        } while (*command != -0x21);
    }
    if (output != NULL) {
        /* The first halfword holds the number of distinct resource IDs. */
        listLength = count + 1;
        list = allocate_memory(listLength << 1, 1, 0, 2);
        *output = (s32)list;
        if (list != NULL) {
            *list++ = listLength - 1;
            byteIndex = 0;
            id = 0;
            bit = 1;
            i = 0;
            while (i != count) {
                if (tracked[byteIndex] & bit) {
                    list[i++] = id;
                }
                if (bit != 0x80) {
                    bit <<= 1;
                } else {
                    bit = 1;
                    byteIndex++;
                }
                id++;
            }
        }
    }
    return failed == 0;
}


/* Resolve a cached resource or load/decode it, then publish extent and usage. */
u32 func_1510D0EC(s32 id, s32 *extent, s32 priority, s32 retain) {
    u32 size;
    u32 source;
    void *expanded;
    u32 skip;
    u8 *compressed;
    u32 address;

    if (id < D_800D9F58) {
        D_800D9F58 = id;
    }
    if (id > D_800D9F5C) {
        D_800D9F5C = id;
    }
    if (id >= 0x1E52 || id < 0) {
        return 0x80000000;
    }
    size = D_80091D20[id];
    if (size == 0) {
        D_800B0E58[id] = 0x80000000;
    } else if (D_800B0E58[id] == 0xFFFFFFFF) {
        D_800DBDBA = 5;
        if (priority == 0x3F) {
            priority = 0x3E;
        }
        source = func_1510D374(id);
        if (source & 1) {
#if defined(__sgi) && !defined(__GNUC__)
            /* Keep the odd ROM address adjustment in its own IDO block. */
alignResourceSource:
#endif
            source--;
            skip = 1;
        } else {
            skip = 0;
        }
        size += skip;
        if (size & 1) {
            size++;
        }
        /* Round the allocation and DMA length to the same 16-byte boundary. */
        size += 15;
        compressed = func_10003C6C(size & ~0xF, 1, 2, 1, 2);
        if (compressed == NULL) {
            return 0x80000000;
        }
        func_10004514(source, compressed, size & ~0xF, 1);
        expanded = func_10003C6C(D_800B87A0[id], 1, 1, 0, 2);
        if (expanded == NULL) {
            func_10004074(compressed);
            return 0x80000000;
        }
        func_10006240(compressed + skip, expanded, D_8003809C);
        func_10004074(compressed);
        D_800B0E58[id] = (u32)expanded;
        D_800D9F68[id] = 0;
    }
    if (extent != NULL) {
        *extent = D_800B87A0[id];
    }
    address = D_800B0E58[id];
    if (D_800BC448[id] < priority) {
        D_800BC448[id] = priority;
    }
    if (retain != 0 && D_800D9F68[id] < 0xFF) {
        D_800D9F68[id]++;
    }
    return address;
}

s32 func_1510D374(s32 arg0) {
    s32 offset = (s32)&D_1A37E0;
    s32 i;

    for (i = 0; i < arg0; i++) {
        offset += D_80091D20[i];
    }

    return offset;
}

/* Retire expired resources and keep the range of pending entries for the next pass. */
void func_1510D404(void) {
    s32 last;
    s32 first;
    s32 i;
    s32 state;
    u32 *entry;
    u32 temporary;
    u32 offset;
    volatile s32 end;

    if ((u32)D_800D9F5C == 0xFFFFFFFF) {
        return;
    }
    if (D_800DBDBA == 0) {
        if (D_800D9F60 != 0) {
            return;
        }
    }
    if (D_800DBDBA) {
        D_800DBDBA--;
    }
    first = D_800D9F58;
    last = D_800D9F5C;
    D_800D9F58 = 0xFFFF;
    D_800D9F5C = -1;
    if (first < 0 || last >= 0x1E53) {
        D_8003C8E0 = 0x0C000046;
        func_150AD770();
    }
    D_800DBDBC = -1;
    if (first <= last) {
        i = first;
        end = last + 1;
        do {
            state = D_800BC448[i];
            if (state != 0) {
                if (state < 4) {
                    D_800BC448[i] = state - 1;
                    if (D_800BC448[i] == 0) {
                        D_800DBDBC = i;
                        func_10004074((void *)D_800B0E58[i]);
                        ((s32 *)D_800B0E58)[i] = -1;
                    } else {
                        if (i < D_800D9F58) {
                            D_800D9F58 = i;
                        }
                        if (i > D_800D9F5C) {
                            D_800D9F5C = i;
                        }
                    }
                } else if (state & 0x40) {
                    entry = (u32 *)D_800B0E58[i];
                    temporary = entry[0];
                    offset = entry[1];
                    func_10006240((void *)(temporary + offset), entry, D_8003809C);
                    func_10004074((void *)temporary);
                    D_800BC448[i] &= ~0x40;
                    if (i < D_800D9F58) {
                        D_800D9F58 = i;
                    }
                    if (i > D_800D9F5C) {
                        D_800D9F5C = i;
                    }
                }
            }
        } while (end != ++i);
    }
    D_800DBDBC = -2;
}

void func_1510D608(s32 arg0, s32 arg1) {
    s8 *temp_v0 = D_800BC448 + arg0;
    s8 temp_v1 = *temp_v0;

    if (temp_v1 != 0) {
        *temp_v0 = (temp_v1 & 0x40) | arg1;
    }
}

void func_1510D630(s16 *arg0) {
    s16 *allocation = arg0;
    s32 count = allocation[0];
    s16 *entry = allocation + 1;

    if (count > 0) {
        s16 *end = allocation + count + 1;

        do {
            func_1510D694(*entry);
            entry++;
        } while (end != entry);
    }

    func_10004074(allocation);
}

/* Decrement an indexed activity count and finalize its zero transition. */
void func_1510D694(s32 arg0) {
    u8 *entry;
    u8 value;

    if (D_800BC448[arg0] != 0) {
        entry = &D_800D9F68[arg0];
        value = *entry;
        if (value != 0) {
            *entry = value - 1;
            if (*entry == 0) {
                if (arg0 < D_800D9F58) {
                    D_800D9F58 = arg0;
                }
                if (arg0 > D_800D9F5C) {
                    D_800D9F5C = arg0;
                }
                func_1510D608(arg0, 3);
            }
        }
    }
}

/* Finalize the corresponding countdown transition into state two. */
void func_1510D720(s32 arg0) {
    u8 *entry;
    u8 value;

    if (D_800BC448[arg0] != 0) {
        entry = &D_800D9F68[arg0];
        value = *entry;
        if (value != 0) {
            *entry = value - 1;
            if (*entry == 0) {
                if (arg0 < D_800D9F58) {
                    D_800D9F58 = arg0;
                }
                if (arg0 > D_800D9F5C) {
                    D_800D9F5C = arg0;
                }
                func_1510D608(arg0, 2);
            }
        }
    }
}

void func_1510D7AC(s32 arg0) {
    s8 state = D_800BC448[arg0];

    if (state != 0) {
        if (D_800D9F68[arg0] != 0) {
            D_800D9F68[arg0] = D_800D9F68[arg0] - 1;
            if (D_800D9F68[arg0] == 0) {
                if (state & 0x40) {
                    func_10004074((void *)*(u32 *)D_800B0E58[arg0]);
                }
                func_10004074((void *)D_800B0E58[arg0]);
                D_800B0E58[arg0] = 0xFFFFFFFF;
                D_800BC448[arg0] = 0;
            }
        }
    }
}

extern u8 D_800D9ED0;

void func_1510D864(void) {
    D_800D9ED0 = 0;
}

void func_1510D874(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0 = D_800D9ED0;

    if (temp_v0 < 8) {
        u8 *slot = D_800D9ED8 + temp_v0 * 16;

        *(s32 *) slot = arg0;
        *(s32 *) (slot + 4) = arg1;
        *(s32 *) (slot + 8) = arg2;
        *(slot + 0xC) = arg3;
        *(slot + 0xD) = arg4;
        D_800D9ED0 = temp_v0 + 1;
    }
}

Gfx *func_1510D8C0(Gfx *arg0, s32 arg1) {
    s32 count = D_800D9ED0;
    u8 *slot = D_800D9ED8;
    s32 i = 0;

    if (count > 0) {
        do {
            i++;
            if (arg1 == *(s32 *)slot) {
                gSPSegment(arg0++, slot[0xC], *(u32 *)(slot + 4));
                if (*(u32 *)(slot + 8) != 0) {
                    gSPSegment(arg0++, slot[0xD], *(u32 *)(slot + 8));
                }
                count = D_800D9ED0;
            }
            slot += 16;
        } while (i < count);
    }
    return arg0;
}
