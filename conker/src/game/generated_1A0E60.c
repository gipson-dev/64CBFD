#include <ultra64.h>
extern u8 *D_800DBEF4;

u8 *func_151149AC(u8);

/* Retail vertex-colour recoveries for asm/1A0E60.s. */

typedef struct {
    u8 *colours;
    u16 *indices;
    s32 count;
} VertexColourGroup1A0E60;

extern u8 *D_800B0DF0;
extern u8 *D_800B0E10;
extern VertexColourGroup1A0E60 **D_800B0E30;
extern u8 *D_800B0E34;
extern u8 *D_800BE510;
extern u8 ***D_800BE520;
extern u16 *D_800BE524;
extern u8 D_800BE9C0;

/* Blend grouped RGB samples into vertex colours; keep vertex alpha intact.
 * The two retail wrappers pass five words and ignore the target return. */
void func_151739B0(s32 set, s32 mode, s32 weight, s32 selector, s32 actor_index) {
    s32 count = D_800B0E34[set];
    s32 record;
    s32 first;
    s32 end;
    s32 element;
    s32 offset;
    s32 flags;
    u8 *vertices;
    u8 *current;
    u16 *indices;
    s32 index;
    u8 *base;
    u8 *vertex;
    s32 red;
    s32 green;
    s32 blue;
    VertexColourGroup1A0E60 *group;

    if (count == 0) {
        return;
    }
    flags = D_800B0DF0[0x21];
    if (!(flags & 4)) {
        if (mode == 0 && !(flags & 1)) {
            return;
        }
        if (mode == 1 && !(flags & 2)) {
            return;
        }
    }
    if (selector == 255) {
        first = 0;
        end = count;
    } else {
        if (selector >= count) {
            return;
        }
        first = selector;
        end = selector + 1;
    }
    if (mode == 0) {
        vertices = D_800B0E10;
    } else {
        vertices = *(u8 **)(D_800DBEF4 + actor_index * 0xA0 + D_800BE9C0 * 4 + 0x20);
    }
    group = D_800B0E30[set];
    record = first;
    if (first < end) {
        group += first;
        do {
            indices = group->indices;
            current = group->colours;
            element = 0;
            if (group->count > 0) {
                offset = 0;
                do {
                    index = indices[element];
                    if (!(D_800B0DF0[0x21] & 4)) {
                        if (mode == 0) {
                            /* Keep the bank first in the address addition. */
                            base = D_800BE510 - (0 - index * 3);
                        } else {
                            base = D_800BE510 + (((u32)D_800BE524[actor_index] << 2) - D_800BE524[actor_index]) + index * 3;
                        }
                    } else {
                        base = D_800BE520[set][record] + offset;
                    }
                    vertex = vertices + index * 16;
                    red = base[0];
                    vertex[12] = red + (((s32)current[offset] - red) * weight >> 8);
                    green = base[1]; vertex[13] = green + (((s32)current[offset + 1] - green) * weight >> 8);
                    blue = base[2]; vertex[14] = blue + (((s32)current[offset + 2] - blue) * weight >> 8);
                    element++;
                    offset += 3;
                } while (element < group->count);
            }
            group++;
            record++;
        } while (record != end);
    }
}

void func_15173C60(s32 arg0, s32 arg1) {
    func_151739B0(0, 0, arg0, arg1, 0);
}

void func_15173C90(s32 weight, s32 selector, s32 recordId) {
    u8 *record = func_151149AC(recordId);

    if (record != NULL) {
        s32 flags = *(u16 *)(record + 0x54) & ~0x8000;

        func_151739B0(flags, 1, weight, selector, (record - D_800DBEF4) / 0xA0);
    }
}
