#include <ultra64.h>
#include "stdarg.h"

#include "functions.h"
#include "variables.h"

#include "macros.h"

/* Generated placeholder declarations. */
void func_1502AB04(s32 count, u32 *pairs, u32 generation, u32 address);
s32 func_1502AC88(u32 address, s32 index, u32 *descriptorOut);
u32 *func_1502AF04(u32 base, void *buffer, u32 component, u32 count);
u32 func_1502B020(u32 *size, u32 depth, ...);
u32 *func_1502B110(u32 base, u32 count, void *buffer, u32 depth, ...);
u32 func_1502B224(u32 address, void *buffer, u32 descriptor, u32 cap);
void *func_1502B350(u32 arg0, u32 arg1, s32 *arg2);
s32 func_1502B4A8(u32 *entries, s32 count);
void *func_1502B5C8(s32 *size, u32 depth, ...);
void *func_1502B6BC(s32 *size, s32 count, s32 *relocated, s32 depth, ...);
u32 func_1502B8E0(void *buffer, u32 cap, u32 depth, ...);
u32 func_1502B9B4(u32 depth, ...);
/* End generated placeholder declarations. */

extern u8 D_AB1950[];

typedef struct AssetTableCache57FA0 {
    u32 address;
    u32 generation;
    u32 offset;
    u32 descriptor;
} AssetTableCache57FA0;

extern u32 D_800C3D60;
extern AssetTableCache57FA0 D_800C3D68[16];
void *allocate_memory(s32, s32, s32, s32);
s32 func_10006240(void *, void *, u32);

void func_1502AAF0(void) {
}

void func_1502AAF8(s32 arg0) {
}

void func_1502AB04(s32 arg0, u32 *pairs, u32 generation, u32 address) {
#if defined(__sgi) && !defined(__GNUC__)
    typedef struct AssetTablePair57FA0 {
        u32 offset, descriptor;
    } AssetTablePair57FA0;
#endif
    s32 count;
    u32 i;

    count = arg0;
    if (count != 0) {
        bcopy(&D_800C3D68[count], D_800C3D68, (16 - count) * 16);
    }
    for (i = 16 - (u32)count; i < 16; i++) {
#if defined(__sgi) && !defined(__GNUC__)
        /* IDO copies the offset before loading the descriptor, including in the unrolled loop. */
        *(AssetTablePair57FA0 *)&D_800C3D68[i].offset = *(AssetTablePair57FA0 *)pairs;
#else
        /* Preserve that order for overlapping input on native builds. */
        D_800C3D68[i].offset = pairs[0];
        D_800C3D68[i].descriptor = pairs[1];
#endif
        D_800C3D68[i].generation = generation;
        D_800C3D68[i].address = address;
        pairs += 2;
        address += 8;
    }
}
s32 func_1502AC88(u32 address, s32 index, u32 *descriptorOut) {
#ifdef __GNUC__
    __attribute__((aligned(8)))
#endif
    union { double align; u8 bytes[0x40]; } storage;
    u8 *aligned;
    u32 offset;
    u32 i;
    u32 j;
    u32 *pairs;
    AssetTableCache57FA0 saved;

    address += (u32)index * 8;
    address |= 0x80000000;
    for (i = 0; i < 16; i++) {
        if (D_800C3D68[i].address == address) {
            saved = D_800C3D68[i];
            for (j = i; j < 15; j++) {
                D_800C3D68[j] = D_800C3D68[j + 1];
            }
            D_800C3D68[15] = saved;
            D_800C3D68[15].generation = D_800C3D60;
            *descriptorOut = D_800C3D68[15].descriptor;
            return D_800C3D68[15].offset;
        }
    }
    D_800C3D60++;
    /* The DMA buffer starts on an eight-byte boundary. Round up to sixteen. */
    aligned = (u8 *)((unsigned long)(storage.bytes + 8) & ~0xFUL);
    func_10004514(address & 0x7FFFFFF0, aligned, ((address & 0xE) + 0x1F) & ~0xF, 1);
    pairs = (u32 *)((unsigned long)aligned + (address & 0xF));
    offset = pairs[0];
    *descriptorOut = pairs[1];
    func_1502AB04(2, pairs, D_800C3D60, address);
    return offset;
}
u32 *func_1502AF04(u32 base, void *buffer, u32 component, u32 count) {
    typedef struct TableRangePair57FA0 { u32 offset; u32 descriptor; } Entry;
    u32 address;
    u8 *aligned;
    u32 i;

    component *= 8;
    aligned = (u8 *)(((u32)buffer + 8) & ~0xF);
    /* Keep the saved-address assignment independent of the length argument. */
    func_10004514((address = base + component) & ~0xF, aligned, (((base + component) & 0xE) + count * 8 + 15) & ~0xF, 1);
    for (i = 0; i < count; i++) {
        ((Entry *)((u32)aligned + (address & 0xF)))[i].offset += base;
    }
    return (u32 *)((u32)aligned + (address & 0xF));
}
u32 func_1502B020(u32 *size, u32 depth, ...) {
    va_list path;
    s32 component;
    u32 base;
    u32 descriptor;

    descriptor = 1;
    base = (u32)D_AB1950;
    va_start(path, depth);
    for (; depth != 0; depth--) {
        component = va_arg(path, s32);
        if (descriptor != 0) {
            base += func_1502AC88(base, component, &descriptor);
        }
        descriptor &= 0x0FFFFFFF;
    }
    if (size != NULL) {
        *size = descriptor & 0x0FFFFFFF;
    }
    va_end(path);
    if (descriptor == 0) {
        return 0;
    }
    return base;
}
u32 *func_1502B110(u32 base, u32 count, void *buffer, u32 depth, ...) {
    va_list path;
    s32 component;
    u32 descriptor;
    u32 *result;

    descriptor = 1;
    result = NULL;
    if (base == 0) {
        base = (u32)D_AB1950;
    }
    va_start(path, depth);
    for (; depth >= 2; depth--) {
        component = va_arg(path, s32);
        if (descriptor != 0) {
            base += func_1502AC88(base, component, &descriptor);
        }
        descriptor &= 0x0FFFFFFF;
    }
    component = va_arg(path, s32);
    if (descriptor != 0) {
        result = func_1502AF04(base, buffer, (u32)component, count);
    }
    va_end(path);
    return result;
}
u32 func_1502B224(u32 address, void *buffer, u32 descriptor, u32 cap) {
    u32 amount;
    void *compressed;
    u32 expanded;

    amount = ((descriptor & 0x0FFFFFFF) + 1) & ~1;
    if (cap != 0 && cap < amount) {
        amount = cap;
    }
    if ((descriptor & 0x70000000) == 0x10000000) {
        compressed = allocate_memory(amount, 1, 2, 2);
        if (compressed == NULL) {
            return 0;
        }
        func_10004514(address, compressed, (amount + 15) & ~0xF, 1);
        expanded = *(u32 *)compressed & 0x7FFFFFFF;
        amount = func_10006240(compressed, buffer, D_8003809C);
        if (amount != expanded) {
            D_8003C8E0 = 0x0C000036;
            func_150AD770();
        }
        func_10004074(compressed);
    } else {
        func_10004514(address, buffer, (amount + 15) & ~0xF, 1);
    }
    return amount;
}
void *func_1502B350(u32 arg0, u32 arg1, s32 *arg2) {
    u32 amount;
    void *compressed;
    void *result;

    amount = ((arg1 & 0x0FFFFFFF) + 1) & ~1;
    compressed = allocate_memory(amount, 1, 2, 2);
    result = compressed;
    if (compressed == NULL) {
        return NULL;
    }
    func_10004514(arg0, compressed, (amount + 15) & ~0xF, 1);
    if ((arg1 & 0x70000000) == 0x10000000) {
        *arg2 = *(u32 *)compressed & 0x7FFFFFFF;
        if ((u32)*arg2 != 0) {
            result = NULL;
            if ((u32)*arg2 < 1000000) {
                result = allocate_memory((u32)*arg2, 1, 2, 2);
                if (result != NULL) {
                    amount = func_10006240(compressed, result, D_8003809C);
                } else {
                    amount = 0;
                }
            } else {
                amount = 0;
            }
        } else {
            result = NULL;
            amount = 0;
        }
        func_10004074(compressed);
    }
    *arg2 = amount;
    return result;
}
s32 func_1502B4A8(u32 *entries, s32 count) {
    typedef struct ResourceRelocationEntry57FA0 { u32 offset; u32 length; } Entry;
    u32 base;
    s32 i;

    /* A zero count selects the high-bit terminator. Include that entry. */
    if (count == 0) {
        while ((((Entry *)entries)[count++].length & 0x80000000) == 0) {
        }
    }
    base = (u32)entries;
    for (i = 0; i < count; i++) {
        ((Entry *)entries)[i].length &= 0x0FFFFFFF;
        if (((Entry *)entries)[i].offset == 0xFFFFFFFF || ((Entry *)entries)[i].length == 0) {
            ((Entry *)entries)[i].offset = 0;
        } else {
            ((Entry *)entries)[i].offset += base;
        }
    }
    return count;
}
/* Retail leaves the descriptor unwritten on the zero-depth path. */
void *func_1502B5C8(s32 *size, u32 depth, ...) {
    s32 *target;
    va_list path;
    s32 component;
    s32 fallbackSize;
    u32 base;
    u32 descriptor;
    void *result;

    target = &fallbackSize;
    if (size != NULL) {
        target = size;
    }
    *target = 1;
    base = (u32)D_AB1950;
    va_start(path, depth);
    if (depth != 0) {
        do {
            component = va_arg(path, s32);
            if (*target != 0) {
                base += func_1502AC88(base, component, &descriptor);
            }
            *target = descriptor & 0x0FFFFFFF;
        } while (--depth != 0);
    }
    va_end(path);
    if (*target != 0) {
        result = func_1502B350(base, descriptor, target);
    } else {
        result = NULL;
    }
    return result;
}
void *func_1502B6BC(s32 *size, s32 count, s32 *relocated, s32 depth, ...) {
    s32 *target;
    va_list path;
    s32 fallbackSize;
    s32 component;
    u32 offset;
    /* Retail leaves this undefined for zero depth or an unwritten lookup result. */
    u32 descriptor;
    void *result;

    target = &fallbackSize;
    if (size != NULL) {
        target = size;
    }
    *target = 1;
    offset = (u32)D_AB1950;
    va_start(path, depth);
    if (depth != 0) {
        do {
            component = va_arg(path, s32);
            if (*target != 0) {
                offset += func_1502AC88(offset, component, &descriptor);
            }
            *target = descriptor & 0x0FFFFFFF;
        } while (--depth != 0);
    }
    va_end(path);
    if (*target != 0) {
        result = func_1502B350(offset, descriptor, target);
        if (*target != 0 && result != NULL) {
            count = func_1502B4A8(result, count);
        } else {
            count = 0;
        }
        if (relocated != NULL) {
            *relocated = count;
        }
    } else {
        result = NULL;
    }
    return result;
}
/* Retail leaves the descriptor unwritten on the zero-depth path. */
u32 func_1502B7F0(void **output, u32 depth, ...) {
    va_list path;
    s32 component;
    u32 base;
    s32 size;
    u32 descriptor;

    size = 1;
    base = (u32)D_AB1950;
    va_start(path, depth);
    for (; depth != 0; depth--) {
        component = va_arg(path, s32);
        if (size != 0) {
            base += func_1502AC88(base, component, &descriptor);
        }
        size = descriptor & 0x0FFFFFFF;
    }
    if (size != 0) {
        *output = func_1502B350(base, descriptor, &size);
    } else {
        *output = NULL;
    }
    va_end(path);
    return (u32)size;
}

/* Retail leaves the descriptor unwritten on the zero-depth path. */
u32 func_1502B8E0(void *buffer, u32 cap, u32 depth, ...) {
    va_list path;
    s32 component;
    u32 base;
    u32 gate;
    u32 descriptor;

    gate = 1;
    base = (u32)D_AB1950;
    va_start(path, depth);
    while (depth != 0) {
        component = va_arg(path, s32);
        if (gate != 0) {
            base += func_1502AC88(base, component, &descriptor);
        }
        depth--;
        gate = descriptor & 0x0FFFFFFF;
    }
    if (gate != 0) {
        gate = func_1502B224(base, buffer, descriptor, cap);
    }
    va_end(path);
    return gate;
}

/* Retail leaves the descriptor unwritten on the zero-depth path. */
u32 func_1502B9B4(u32 depth, ...) {
    va_list path;
    s32 component;
    u32 base;
    u32 size;
    u32 descriptor;
    u64 storage[3];
    u32 *header;

    size = 1;
    base = (u32)D_AB1950;
    va_start(path, depth);
    while (depth != 0) {
        component = va_arg(path, s32);
        if (size != 0) {
            base += func_1502AC88(base, component, &descriptor);
        }
        depth--;
        size = descriptor & 0x0FFFFFFF;
    }
    if (size != 0) {
        size = ((descriptor & 0x0FFFFFFF) + 1) & ~1U;
        if ((descriptor & 0x70000000) == 0x10000000) {
            header = (u32 *)storage;
            if ((u32)header & 8) {
                header = (u32 *)((u8 *)storage + 8);
            }
            func_10004514(base, header, 16, 1);
            size = header[0];
        }
    }
    va_end(path);
    return size;
}
