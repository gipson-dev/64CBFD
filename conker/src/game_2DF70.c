#include <ultra64.h>

void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);

#include "functions.h"
#include "variables.h"
#include "game/triangle_box.h"

void *func_1502B5C8(s32 *size, u32 depth, ...);

#include "macros.h"

void func_15002008(s32, s32, s32, s32, u16 *);
s32 allocate_memory(s32, s32, s32, s32);
s32 func_15002248(s32, s32, s32, s32, s32 *, s32 *, u16 *, u16 **);
void func_15002560(u8 *arg0, u8 *arg1);
s32 func_150027F8(s32 arg0);
void func_1510F800(s32);

void func_15000AC0(void) {
    D_800D9E64 = (u8)0;
}

// jump table
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15000AD0.s")
// loops!
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15001460.s")

void func_15001970(void) {
    s32 pad;
    s32 tmp;

    D_800B0DE4 = 0;
    D_800DBE63 = 0;
    *D_800DBE18 = 0;
    *D_800DBE1C = 0;
    D_800DBE20 = 0;
    tmp = D_80091C04[D_800BE9F0];
    D_800DBE24 = 0;
    D_800B0DC0 = allocate_memory(tmp, 1, 0, 0);
    D_800B0DC8 = tmp + D_800B0DC0;
    D_800B0DC4 = D_800B0DC0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15001A08.s")
// NON-MATCHING: JUSTREG
// void func_15001A08(void) {
//     s32 sp24;
//     s32 tmp;
//     s32 sp1C;
//
//     tmp = D_800BE9F0;
//     sp24 = D_80091AF0[tmp];
//
//     __osPiGetAccess();
//
//     while ((IO_READ(PI_STATUS_REG) & 3)) {};
//
//     tmp = D_80000308 | 0xB0000D24 | 0xA0000000;
//     sp1C = *(s32*)tmp;
//
//     __osPiRelAccess();
//
//     if (sp1C != 0x98CCE31A) {
//         sp24 <<= 1;
//     }
//
//     D_800B0DDC = allocate_memory(sp24, 1, 0, 0);
//     D_800B0DE0 = D_800B0DDC;
//     D_800B0DCC = 0;
//     D_800B0DD0 = 0;
//     D_800DBE30 = 0;
//     D_800DBE32 = 0;
//     D_800DBE34 = 0;
//     D_800DBE36 = 0;
// }

u16* func_15001B10(void) {
    u16 *temp_v0;

    D_800B0DE0 = ALIGN4(D_800B0DE0);
    D_800B0DCC += 1;

    temp_v0 = (u16*)D_800B0DE0;
    temp_v0[6] = 0;
    temp_v0[2] = 0;

    D_800B0DE0 += 14;
    return temp_v0;
}

void func_15001B5C(u8 arg0) {
    *D_800B0DE0++ = arg0;
}

void func_15001B8C(u16 arg0) {
   D_800B0DE0[0] = (arg0 >> 8);
   D_800B0DE0[1] = arg0 & 0xFF;
   D_800B0DE0 += 2;
}

void func_15001BC8(s32 arg0, s16 *arg1, s16 *arg2) {
    u16 *tmp;
    s16 *sp20;
    s32 i;

    func_1510F800(arg0);
    D_800B0DD8 = 10;
    D_800B0DD4 = 512;
    sp20 = allocate_memory((D_800DBE4C + 1) << 1, 1, 0, 0);

    *sp20 = D_800DBE4C;
    for (i = 0; i < D_800DBE4C; i++) {
        sp20[i + 1] = i;
    }

    tmp = func_15001DE0(0, 0, 32768, 32768, 0, sp20);
    D_800DBE08[arg0] = tmp;
    func_15002560(tmp, 0);
    func_10004074(sp20);

    // regalloc fix:
    if (1) { }

    if (arg1 != 0) {
        *arg1 = D_800B0DCC;
    }
    if (arg2 != 0) {
        *arg2 = D_800B0DD0;
    }
}

void func_15001CEC(s32 arg0) {
    u16 *temp_v0;
    s16 *sp20;
    s32 i;

    func_1510F800(arg0);
    temp_v0 = func_15001B10();

    D_800DBE08[arg0] = temp_v0;

    *((s16*)temp_v0 + 0) = 32768;
    temp_v0[1] = 32767;
    temp_v0[2] = 0;
    temp_v0[3] = -32768;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    temp_v0[6] = 0;

    sp20 = allocate_memory((D_800DBE4C + 1) << 1, 1, 0, 0);

    *sp20 = D_800DBE4C;
    for (i = 0; i < D_800DBE4C; i++) {
        sp20[i + 1] = i;
    }

    func_15002008(-0x8000, 0x8000, -0x8000, 0x8000, (u16 *)sp20);
    func_10004074(sp20);
}

u16 *func_15001DE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 *temp_v0;
    u16 *temp_v0_2;
    u16 *temp_v0_3;
    u16 *temp_v0_4;

    s32 sp7C;
    s32 sp78;

    s32 tmp0;
    s32 tmp1;

    s32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 sp54;
    u16 *cellIndices;

    tmp0 = D_800B0DD8;
    tmp1 = D_800B0DD4;

    sp54 = arg0 - arg2;
    sp50 = arg0 + arg2;
    sp4C = arg1 - arg3;
    sp48 = arg1 + arg3;

    if ((func_15002248(sp54, sp50, sp4C, sp48, &sp7C, &sp78, (u16 *)arg5, &cellIndices) < tmp0) || (arg2 < tmp1)) {
        temp_v0 = func_15001B10();
        D_800B0DD0 = (D_800B0DD0 + 1);
        temp_v0[0] = sp7C;
        temp_v0[1] = sp78;
        temp_v0[3] = arg2;
        temp_v0[4] = arg0;
        temp_v0[5] = arg1;
        temp_v0[2] = 0;
        temp_v0[6] = 0;
        func_15002008(sp54, sp50, sp4C, sp48, cellIndices);
    } else {
        temp_v0 = func_15001B10();
        temp_v0[0] = sp7C;
        temp_v0[1] = sp78;
        temp_v0[3] = arg2;
        temp_v0[4] = arg0;
        temp_v0[5] = arg1;
        temp_v0[2] = 0;

        temp_v0_2 = func_15001DE0(arg0 - (arg2 >> 1), arg1 - (arg3 >> 1), arg2 >> 1, arg3 >> 1, 0, (s32)cellIndices);
        temp_v0[6] = (s32)temp_v0_2 - (s32)temp_v0;
        temp_v0_3 = func_15001DE0(arg0 - (arg2 >> 1), (arg3 >> 1) + arg1, arg2 >> 1, arg3 >> 1, 0, (s32)cellIndices);
        temp_v0_2[2] = (s32)temp_v0_3 - (s32)temp_v0_2;
        temp_v0_4 = func_15001DE0((arg2 >> 1) + arg0, arg1 - (arg3 >> 1), arg2 >> 1, arg3 >> 1, 0, (s32)cellIndices);
        temp_v0_3[2] = (s32)temp_v0_4 - (s32)temp_v0_3;
        temp_v0_4[2] = (s32)func_15001DE0((arg2 >> 1) + arg0, (arg3 >> 1) + arg1, arg2 >> 1, arg3 >> 1, 0, (s32)cellIndices) - (s32)temp_v0_4;
    }
    func_10004074(cellIndices);
    return temp_v0;
}

typedef s16 *TriangleCorners2DF70[3];

/* Encode the triangle indices accepted by the cell's box test. */
void func_15002008(s32 minX, s32 maxX, s32 minZ, s32 maxZ, u16 *indices) {
    s32 count;
    s32 previous;
    s32 i;
    s32 index;
    s32 j;
    s16 **corners;
    vertex *point;
    BoxTriangle triangle;
    s32 delta;

    previous = -1;
    count = indices[0];
    func_150492CC(maxX - minX, 32000.0f, maxZ - minZ);
    for (i = 1; i <= count; i++) {
        index = indices[i];
        corners = ((TriangleCorners2DF70 *)D_800DBE3C)[index];
        point = triangle.points;
        /* Entries at or below the KSEG0 base represent missing corners. */
        for (j = 0; j < 3; j++) {
            if ((u32)corners[j] > 0x80000000U) {
                point[j].x = corners[j][0] - (minX + maxX) / 2;
                point[j].y = corners[j][1];
                point[j].z = corners[j][2] - (minZ + maxZ) / 2;
            } else {
                point[j].x = 0.0f;
                point[j].y = 0.0f;
                point[j].z = 0.0f;
            }
        }
        if (func_15049260(triangle) == 0) {
            /* The first index and gaps of 128 or more use the marked big-endian form. */
            if (previous == -1) {
                func_15001B8C(index | 0x8000);
            } else {
                delta = index - previous;
                if (delta < 128) {
                    func_15001B5C(delta);
                } else {
                    func_15001B8C(index | 0x8000);
                }
            }
            previous = index;
        }
    }
    func_15001B5C(0);
}

typedef struct {
    s16 minY, maxY;
} TriangleHeights2DF70;

extern TriangleHeights2DF70 *D_800DBE44;

/* Build a counted list for this cell and expand the vertical range to grid boundaries. */
s32 func_15002248(s32 minX, s32 maxX, s32 minZ, s32 maxZ,
                  s32 *minY, s32 *maxY, u16 *indices, u16 **result) {
    s32 i;
    s32 j;
    s32 accepted;
    s32 length;
    s32 index;
    u16 *list;
    s32 mask;
    s32 align;
    s32 haveBounds;
    s16 **corners;
    vertex *point;
    s32 value;
    BoxTriangle triangle;

    value = 1 << (D_80082FA0 + 1);
    mask = value - 1;
    align = -value;
    func_150492CC(maxX - minX, 32000.0f, maxZ - minZ);
    length = indices[0] + 1;
    accepted = 0;
    list = (u16 *)allocate_memory(length * 2, 1, 0, 0);
    *result = list;
    *minY = 0;
    *maxY = 0;
    haveBounds = 0;
    for (i = 1; i < length; i++) {
        index = indices[i];
        corners = ((TriangleCorners2DF70 *)D_800DBE3C)[index];
        point = triangle.points;
        /* Entries at or below the KSEG0 base represent missing corners. */
        for (j = 0; j < 3; j++) {
            if ((u32)corners[j] > 0x80000000U) {
                point[j].x = corners[j][0] - ((minX + maxX) >> 1);
                point[j].y = corners[j][1];
                point[j].z = corners[j][2] - ((minZ + maxZ) >> 1);
            } else {
                point[j].x = 0.0f;
                point[j].y = 0.0f;
                point[j].z = 0.0f;
            }
        }
        if (func_15049260(triangle) == 0) {
            list[++accepted] = index;
            if (haveBounds) {
                value = (D_800DBE44[index].minY - mask) & align;
                if (value < *minY) {
                    *minY = value;
                }
                value = ((D_800DBE44[index].maxY + mask) & align) + mask;
                if (value > *maxY) {
                    *maxY = value;
                }
            } else {
                *minY = (D_800DBE44[index].minY - mask) & align;
                *maxY = ((D_800DBE44[index].maxY + mask) & align) + mask;
                haveBounds = 1;
            }
        }
    }
    list[0] = accepted;
    return accepted;
}

void func_15002008(s32, s32, s32, s32, u16 *);
void func_15002560(u8 *arg0, u8 *arg1) {
    u8 *next;
    u8 *sibling;

    while (1) {
        if (arg0 == NULL) {
            break;
        }
        if (*(s16 *)(arg0 + 4) == 0) {
            s32 offset = arg1 != NULL ? arg1 - arg0 : 0;

            *(s16 *)(arg0 + 4) = offset;
        }

        if (*(s16 *)(arg0 + 0xC) == 0) {
            return;
        }

        next = arg0 + *(s16 *)(arg0 + 0xC);
        if (*(s16 *)(next + 4) != 0) {
            do {
                sibling = next + *(s16 *)(next + 4);
                func_15002560(next, sibling);
                next = sibling;
            } while (*(s16 *)(next + 4) != 0);
        }
        arg0 = next;
    }
}

void func_150025FC(void) {
    s32 tmp0;
    s32 tmp1;
    s32 tmp2;
    s32 tmp3;

    tmp0 = D_800DBE2A;
    tmp1 = D_800DBE2C;

    D_800DBE28 = (((tmp0 + 7) / 8) + 0xF) & 0xFFF0;
    tmp2 = (s32)func_1502B5C8(0, 2, 5, D_800BE9F0 << 1);
    tmp3 = (s32)func_1502B5C8(0, 2, 5, (D_800BE9F0 << 1) + 1);
    if (tmp2 == 0) {
        D_800BE5D0 = 0;
    } else {
        func_150183D0(D_800DBE28, tmp1, tmp2, tmp3);
        func_10004074(tmp3);
    }
}

void func_150026C4(s32 arg0) {
    D_800DBE38 = 0;
    func_1510F800(arg0);
}

void func_150026E8(s32 arg0) {
    D_800DBE18[arg0] = D_800DBE38;
    D_800DBE4C = D_800DBE38;
    D_800B0DE4 += D_800DBE38;
}

void func_15002724(s32 arg0) {
    D_800DBE38 += func_150027F8(arg0);
}

/* Partition the current context's scratch arrays, then reset the count. */
void func_15002754(void) {
    u32 count;
    s32 index;

    D_800B0DC0 = (s32) (((u32) D_800B0DC0 + 3U) & ~3U);
    count = (u32) D_800DBE38;
    index = D_800DBE50;
    D_800DBDD8[index] = D_800B0DC0;
    D_800B0DC0 = (s32) ((u32) D_800B0DC0 + count * 12U);
    D_800DBDE8[index] = D_800B0DC0;
    D_800B0DC0 = (s32) ((u32) D_800B0DC0 + count * 8U);
    D_800DBDF8[index] = D_800B0DC0;
    D_800B0DC0 = (s32) ((u32) D_800B0DC0 + count * 4U);
    func_1510F800(index);
    D_800DBE38 = 0;
}


s32 func_150027F8(s32 arg0) {
    s8 value;
    s32 count;
    s32 ret;

    if (arg0 == 0) {
        return 0;
    }

    value = *(s8 *)arg0;
    ret = 0;
    count = 0;
    while (value != -0x21) {
        count++;
        if ((value >> 4) == 1) {
            ret += 4;
        } else if (value == 6) {
            ret += 2;
        } else if (value == 5) {
            ret += 1;
        }
        value = *(s8 *)(arg0 + (count << 3));
    }
    return ret;
}

s32 func_15002878(void) {
    s32 i;
    s32 tmp;
    s32 highest;

    highest = *D_800DBE18;

    for (i = 0; i < 3; i++) {
        tmp = D_800DBE1C[i];
        if (highest < tmp) {
            highest = tmp;
        }
    }

    return highest;
}


typedef struct {
    u32 address;
    s32 count;
    s32 matrix;
} VertexRun150028BC;

typedef struct {
    s32 offset[3];
} Triangle150028BC;

typedef union {
    s32 words[2];
    u8 bytes[8];
} Command150028BC;

extern Command150028BC **D_800C4488[];
extern u16 D_800C5918[], D_800C5EF8[];

#define RUNS(id) ((VertexRun150028BC *)D_800C5C08[id])
#define TRIANGLES(id) ((Triangle150028BC *)D_800C6070[id])

/* Build a sorted vertex range table and expand the first display list's triangles. */
s32 func_150028BC(s32 id) {
    s32 i;
    s32 matrix = 0;
    s32 lists = 1;
    s32 runCount, j;
    s32 triangle;
    s32 op;
    s32 count = 0;
    s32 first;
    s32 base;
    s32 vertex;
    Command150028BC *cmd, *list;
    u8 *vertices;
    s32 cache[32];
    s32 k, m, index;
    s32 corners[3];
    VertexRun150028BC tmp;

    if (D_800C5C08[id]) return 0;
    /* Count vertex loads before coalescing. A signed 0xDF ends the list. */
    j = 0;
    do {
        list = D_800C4488[id][j];
        i = 0;
        while (*(s8 *)&list[i] != -33) {
            if (*(s8 *)&list[i] == 1) count++;
            i++;
        }
    } while (++j < lists);
    D_800C5C08[id] = allocate_memory(count * sizeof(VertexRun150028BC), 1, 0, 2);
    if (!D_800C5C08[id]) return 1;
    D_800C6070[id] = allocate_memory(D_800C5918[id] * sizeof(Triangle150028BC), 1, 0, 2);
    if (!D_800C6070[id]) {
        func_10004074(RUNS(id));
        D_800C5C08[id] = 0;
        return 1;
    }

    runCount = 0;
    triangle = 0;
    /* Model vertex data starts 0x38 bytes into the relocated block. */
    vertices = ((u8 **)&D_800D19A0)[id];
    for (j = 0; j < lists; j++) {
        list = D_800C4488[id][j];
        i = 0;
        while (*(s8 *)&list[i] != -33) {
            cmd = &list[i];
            op = cmd->bytes[0];
            if (op == 1) {
                count = (cmd->words[0] >> 12) & 255;
                first = (cmd->words[0] >> 1) & 127;
                first -= count;
                base = (cmd->words[1] & 0xFFFFFFU) - 0x38;
                vertex = ((cmd->words[1] - 0x38) & 0xFFFFFFU) >> 4;
                for (k = 0; k < count; k++) {
                    cache[k + first] = (k << 4) + base;
                }
                /* Adjacent loads can share a run only under the same matrix. */
                if (runCount && (u32)(vertices + vertex * 16) ==
                    RUNS(id)[runCount - 1].address + RUNS(id)[runCount - 1].count * 16 &&
                    matrix == RUNS(id)[runCount - 1].matrix) {
                    RUNS(id)[runCount - 1].count += count;
                } else {
                    RUNS(id)[runCount].address = (u32)(vertices + vertex * 16);
                    RUNS(id)[runCount].matrix = matrix;
                    ++runCount;
                    RUNS(id)[runCount - 1].count = count;
                }
            } else if (op == 0xDA) {
                matrix = cmd->words[1];
                matrix = (u32)(matrix & 0xFFFFFF) >> 6;
            } else if (op == 5) {
                for (k = 0; k < 3; k++) {
                    index = cmd->bytes[k + 1];
                    TRIANGLES(id)[triangle].offset[k] = cache[index >> 1];
                }
                triangle++;
            } else if (op == 6) {
                for (m = 0; m < 2; m++) {
                    for (k = 0; k < 3; k++) {
                        index = cmd->bytes[m * 4 + k + 1];
                        TRIANGLES(id)[triangle].offset[k] = cache[index >> 1];
                    }
                    triangle++;
                }
            } else if ((op >> 4) == 1) {
                /* Four packed triangles share twelve 5-bit indices.
                 * The last index straddles both command words. */
                for (m = 0; m < 4; m++) {
                    if (m == 0) {
                        corners[0] = (cmd->words[1] >> 25) & 31;
                        corners[1] = (cmd->words[1] >> 20) & 31;
                        corners[2] = (cmd->words[1] >> 15) & 31;
                    } else if (m == 1) {
                        corners[0] = (cmd->words[1] >> 10) & 31;
                        corners[1] = (cmd->words[1] >> 5) & 31;
                        corners[2] = cmd->words[1] & 31;
                    } else if (m == 2) {
                        corners[0] = (cmd->words[0] >> 10) & 31;
                        corners[1] = (cmd->words[0] >> 5) & 31;
                        corners[2] = cmd->words[0] & 31;
                    } else {
                        corners[0] = (cmd->words[0] >> 23) & 31;
                        corners[1] = (cmd->words[0] >> 18) & 31;
                        corners[2] = ((cmd->words[0] >> 13) & 28) | ((cmd->words[1] >> 30) & 3);
                    }
                    for (k = 0; k < 3; k++) {
                        TRIANGLES(id)[triangle].offset[k] = cache[corners[k]];
                    }
                    triangle++;
                }
            }
            i++;
        }
    }

    D_800C5EF8[id] = runCount;
    /* Walk back one pair after a swap. Equal addresses keep input order. */
    i = 1;
    while (1) {
        if (i >= D_800C5EF8[id]) break;
        if (RUNS(id)[i].address < RUNS(id)[i - 1].address) {
            tmp = RUNS(id)[i];
            RUNS(id)[i] = RUNS(id)[i - 1];
            RUNS(id)[i - 1] = tmp;
            if (i > 1) i--;
        } else {
            i++;
        }
    }
    return 0;
}

#undef RUNS
#undef TRIANGLES


void func_15002F40(s32 arg0) {
    if (arg0 == 50 || arg0 == 51) {
        D_800DBE64 = 150.0f;
        return;
    }
    if (D_800BE616) {
        D_800DBE64 = 85.0f;
        return;
    }
    D_800DBE64 = 50.0f;
}

s32 func_15002FA0(s32 arg0) {
    return arg0 ^ 0xF0F0F0F0;
}

void func_15002FB4(s32 arg0) {
    struct00 *sp3C; // TBD
    s32 sp38;
    s32 sp34;
    struct104 *temp_v0;
    s32 sp2C;

    sp3C = func_1502B6BC(&sp34, 0, &sp38, 2, 21, arg0);
    if ((sp38 != 0) && ((sp3C->unk4 << 8) != 0)) {
        D_800B0DF0 = sp3C->unk0;
        if (sp34 == 0) {
            D_8003C8E0 = 0xC000037;
            func_150AD770();
        }
        if (D_800B0DF0 == 0) {
            D_8003C8E0 = 0xC000037;
            func_150AD770();
        }
    }
    func_151EF040(func_15002FA0(0x40F0FAAC), &sp2C);
    sp2C = func_15002FA0(sp2C);
    if (sp2C != 0xE7B00F09) {
        temp_v0 = D_800B0DF0;
        temp_v0->unk12 >>= 1;
    }

    temp_v0 = D_800B0DF0;
    if (temp_v0->unk12 != 0) {
        D_800D2F3C = temp_v0->unk12;
        D_800D2F40 = sp3C->unk8;
    } else {
        D_800D2F3C = 0U;
        D_800D2F40 = 0;
    }

    if ((D_8008FD90 >= 2) && (temp_v0->unk8 == 4)) {
        temp_v0->unk8 = 2U;
    }
}

void func_1500310C(void) {
}
