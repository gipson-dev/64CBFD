#include <ultra64.h>

extern u8 D_800CBD4C;

void func_15015910(void) {
    D_800CBD4C = 0;
}

typedef struct AssetRange15015920 { s32 start, end; } AssetRange15015920;
extern AssetRange15015920 D_80082F80[];
s32 func_10003C6C(s32, s32, s32, s32, s32);
s32 func_10004514(s32, void *, u32, s32);
void func_10004074(void *);
void func_15015A38(u8 *, s32, s32);

/* Load the selected asset range, consume its blocks, and free the temporary copy. */
void func_15015920(s16 selector) {
    u8 *base;
    u32 cursor;
    s32 index;

    base = (u8 *)func_10003C6C(0x2800, 1, 2, 1, 0);
    func_10004514(D_80082F80[selector].start, base,
                 (u32)D_80082F80[selector].end - (u32)D_80082F80[selector].start, 1);
    cursor = (u32)base;
    index = 0;
    if (cursor + 15 < (u32)base + D_80082F80[selector].end - D_80082F80[selector].start) {
        do {
            func_15015A38((u8 *)cursor, index, selector);
            /* Read the live big-endian size after the consumer; unsigned sums wrap. */
            cursor += ((u32)((u8 *)cursor)[4] << 24) +
                      ((u32)((u8 *)cursor)[5] << 16) +
                      ((u32)((u8 *)cursor)[6] << 8) + ((u8 *)cursor)[7];
            index++;
        } while (cursor + 15 < (u32)base + D_80082F80[selector].end - D_80082F80[selector].start);
    }
    func_10004074(base);
}

typedef struct {
    u8 width, height, x, y;
} BlockInfo42DC0;
extern BlockInfo42DC0 *D_80085994[];
extern u8 (*D_80085990[])[224];

/* Expand each run into one 224-byte record. The first row clears only
 * the declared width. The final row clears the full aligned stride. */
void func_15015A38(u8 *src, s32 index, s32 selector) {
    s32 x, y, k;
    s32 stride;
    s32 pos;
    s32 swap;
    s32 run;
    s32 color;

    D_80085994[selector][index].width = src[0] + 1;
    D_80085994[selector][index].height = src[1] + 1;
    D_80085994[selector][index].x = src[2];
    D_80085994[selector][index].y = src[3];
    stride = (D_80085994[selector][index].width + 7) & 0xFFF8;
    pos = 8;
    for (x = 0; x < D_80085994[selector][index].width; x++) {
        D_80085990[selector][index][x] = 0;
    }
    for (y = 1; y < D_80085994[selector][index].height + 1; y++) {
        /* Odd rows swap the two four-byte halves of each eight-byte group. */
        if ((y & 1) == 0) {
            swap = 0;
        } else {
            swap = 4;
        }
        for (x = 0; x < D_80085994[selector][index].width; x++) {
            if (x == 0) {
                D_80085990[selector][index][(x ^ swap) + y * stride] = 0;
            } else {
                /* Low nibble counts extra pixels. High nibble holds the value. */
                run = (src[pos] & 15) + 1;
                color = src[pos++] & 0xF0;
                for (k = 0; k < run; k++) {
                    D_80085990[selector][index][((x + k) ^ swap) + y * stride] = color;
                }
                x += run - 1;
            }
        }
        for (; x < stride; x++) {
            D_80085990[selector][index][(x ^ swap) + y * stride] = 0;
        }
    }
    for (x = 0; x < stride; x++) {
        D_80085990[selector][index][x + y * stride] = 0;
    }
}
