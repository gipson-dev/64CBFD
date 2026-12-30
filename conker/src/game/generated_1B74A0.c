#include <ultra64.h>

typedef s32 (*SubtypeCallback1B74A0)(u8 *, u8 *, s32);
extern SubtypeCallback1B74A0 D_8008D5A0[];
u8 *func_15083E90(s32);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);

extern f32 D_800A73C0,D_800A73C4,D_800A73C8;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
void *memcpy(void *, const void *, size_t);


/* Non-matching placeholders for the text-only asm slice asm/1B74A0.s. */

/* Set source subtype 0x0B, create the object, and copy its runtime block. */
u8 *func_15189FF0(u8 *descriptor, u8 *source, const void *runtime,
                  u8 kind, u8 mode, u8 first, u8 variant) {
    u8 *result;

    source[0x58] = 0x0B;
    result = func_151407D0(source, 0x80, descriptor, kind, mode, first, variant, -1, 0xFF, 1);
    if (result != NULL) {
        memcpy(result + 0x170, runtime, 0x20);
        goto return_created;
    }
    goto return_null;
return_created:
    return result;
return_null:
    return NULL;
}

/* Update attached points and honor the selected subtype callback. */
s32 func_1518A094(u8 *object) {
    u8 *resource;
    u8 enabled;
    f32 *matrix;
    u8 *context = object + 0x170;
    s8 subtype;
    if (*(u8 **)(object + 0x188) == 0) {
        resource = func_15083E90(context[0x1D]);
        *(u8 **)(context + 0x18) = resource;
        if (resource == 0) return 0;
    }
    resource = *(u8 **)(context + 0x18);
    if (*(u32 *)resource == 0 || context[0x1D] != resource[0x3B]) goto invalid;
    subtype = *(s8 *)(context + 0x1E);
    if (subtype != -1) {
        if (D_8008D5A0[subtype](object, &enabled, subtype)) {
            if (!enabled) return 1;
        } else {
            return 0;
        }
        /* The subtype callback may replace the attachment resource. */
        resource = *(u8 **)(context + 0x18);
    }
    if (*(u8 **)(resource + 0x1D4) != NULL) {
        matrix = (f32 *)(context[0x1C] * 64 + *(u8 **)(resource + 0x1D4));
        func_150A7960(matrix, *(f32 *)(context + 0), *(f32 *)(context + 4), *(f32 *)(context + 8), (f32 *)(object + 0x34), (f32 *)(object + 0x38), (f32 *)(object + 0x3C));
        func_150A7960(matrix, *(f32 *)(context + 0xC), *(f32 *)(context + 0x10), *(f32 *)(context + 0x14), (f32 *)(object + 0x40), (f32 *)(object + 0x44), (f32 *)(object + 0x48));
        *(u32 *)(object + 0x58) |= 2;
        *(u32 *)(object + 0x58) &= ~4;
        /* IDO folds this boundary into the successful return. */
        goto pointsUpdated;
pointsUpdated:
        return 1;
    } else {
        *(u32 *)(object + 0x58) &= ~2;
    }
    goto success;
invalid:
    return 0;
success:
    return 1;
}

/* Apply the descriptor subtype's scale/color and report its active gate. */
s32 func_1518A214(u8 *object, u8 *enabled) {
    f32 *attributes = (f32 *)object;
    f32 scale;
    s32 subtype = *(u8 *)(*(u8 **)(object + 0x188) + 0x68);

    switch (subtype - 15) {
    default:
        scale = D_800A73C0;
        attributes += 0x110 / sizeof(f32);
        attributes[6] = scale;
        attributes[7] = scale;
        object[0x2A] = 0;
        object[0x29] = 0;
        object[0x28] = 255;
        *enabled = 1;
        break;
    case 0:
        *(u32 *)(object + 0x58) &= ~2;
        *enabled = 0;
        break;
    case 1:
        scale = D_800A73C4;
        attributes += 0x110 / sizeof(f32);
        attributes[6] = scale;
        attributes[7] = scale;
        object[0x28] = 128;
        object[0x29] = 0;
        object[0x2A] = 0;
        *enabled = 1;
        break;
    case 2:
        scale = D_800A73C8;
        attributes += 0x110 / sizeof(f32);
        attributes[6] = scale;
        attributes[7] = scale;
        object[0x28] = 255;
        object[0x29] = 0;
        object[0x2A] = 0;
        *enabled = 1;
        break;
    }
    return 1;
}

s32 func_1518A2E8(u8 *arg0, u8 *arg1) {
    if (*(*(u8 **) (arg0 + 0x188) + 0x6A) != 0) {
        *(u32 *) (arg0 + 0x58) &= ~2;
        *arg1 = 0;
    } else {
        *arg1 = 1;
    }
    return 1;
}

s32 func_1518A324(u8 *arg0, u8 *arg1) {
    if (*(*(u8 **) (arg0 + 0x188) + 0x6F) == 0) {
        *(u32 *) (arg0 + 0x58) &= ~2;
        *arg1 = 0;
    } else {
        *arg1 = 1;
    }
    return 1;
}

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ s32 first, second; u8 firstId, secondId; } OwnerSwapEvent;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ u8 pad0[0x18]; s32 current; u8 pad1C; u8 identity; } OwnerSwapLink;

/* Event 0x2D swaps the linked owner and its identity byte. */
void func_1518A360(u8 *record, u8 *payload, u8 event) {
    OwnerSwapLink *link = (OwnerSwapLink *)(record + 0x170);

    if (event == 0x2D) {
        const OwnerSwapEvent *swap = (const OwnerSwapEvent *)payload;
        s32 first = swap->first;

        if (first == link->current) {
            link->current = swap->second;
            link->identity = swap->secondId;
        } else if (link->current == swap->second) {
            link->current = first;
            link->identity = swap->firstId;
        }
    }
}
