#include <ultra64.h>
#include "structs.h"
#include "resource_slots.h"
extern u32 D_800DDD58;


/* Non-matching placeholders for the text-only asm slice asm/1A89B0.s. */

extern s16 D_800DD470[];
extern u8 D_8008CEB0[];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
    f32 unkC;
} PositionQueueEntry;

extern PositionQueueEntry D_800DDD28[];
extern struct108 *D_800DBFF0;
extern u8 D_800DDD1C;

typedef struct {
    s16 position[3];
    u8 pad6[2];
    u8 tableIndex;
    u8 pad9[4];
    s8 unkD;
} PositionRecord1A89B0;

extern u8 D_80095CE1[];
s32 func_151EF610(void);

/* Advance the wrapped counter and perturb the record's signed byte near 41. */
s32 func_1517B500(PositionRecord1A89B0 *input, s16 *output, s32 *counter, u8 *unused) {
    s32 range;
    s32 value;
    s32 firstRandom;
    s32 secondRandom;

    *counter = (s32)((u32)*counter * 3u) / 2;
    value = *counter;
    range = D_80095CE1[input->tableIndex * 10];
    if (value >= (range << 8)) {
        *counter = value - (range << 8);
    }
    output[0] = input->position[0];
    output[1] = input->position[1];
    output[2] = input->position[2];
    range = 41 - input->unkD;
    if (range == 0) {
        firstRandom = func_151EF610();
        input->unkD = input->unkD - firstRandom % 8 + 4;
    } else if (range < 0) {
        firstRandom = func_151EF610();
        secondRandom = func_151EF610();
        input->unkD = input->unkD - ((secondRandom % -range) >> 1) - firstRandom % 8 + 4;
    } else {
        firstRandom = func_151EF610();
        secondRandom = func_151EF610();
        input->unkD = input->unkD + ((secondRandom % range) >> 1) + firstRandom % 8 - 4;
    }
    output[0] = input->position[0];
    output[1] = input->position[1];
    output[2] = input->position[2];
    return 0;
}

/* Adjust the position and attenuate vertex alpha after the counter reaches 0x600. */
s32 func_1517B6E8(s16 *input, s16 *output, s32 *counter, u8 *alpha) {
    s32 current = *counter;
    s32 scaled;

    if (current >= 0x600) {
        output[1] = (current >> 6) + input[1] - 24;
        output[0] = input[0] + (*counter >> 8) - 6;
        scaled = ((*alpha << 7) / ((*counter >> 6) - 23)) >> 4;
        if (scaled < *alpha) {
            *alpha = scaled;
        }
        *counter = 0x600;
    } else {
        output[0] = input[0];
        output[1] = input[1];
    }
    output[2] = input[2];
    return 0;
}

s32 func_1517B7A8(s16 *arg0, s16 *arg1, s32 *arg2, s32 arg3) {
    s32 temp_v0 = *arg2;

    if (temp_v0 >= 0x300) {
        if (temp_v0 >= 0x501) {
            *arg2 = temp_v0 - 0x200;
        } else {
            *arg2 = 0x300;
        }
    }
    arg1[0] = arg0[0];
    arg1[1] = arg0[1];
    arg1[2] = arg0[2];
    return 0;
}

/* Apply the quadratic Y offset and advance the position callback counter. */
s32 func_1517B7F8(s16 *input, s16 *output, s32 *counter, s32 unused) {
    s32 offset;

    if (*counter >= 0xD00) {
        return 1;
    }
    if (*counter >= 0x100) {
        offset = *counter - 0x600;
        offset = 0x190000 - offset * offset;
        output[1] = input[1] + offset / 0x1E00;
        if (*counter >= 0x200) {
            if (*counter >= 0xA01) {
                *counter -= 0x800;
            } else {
                *counter = 0x200;
            }
        }
    } else {
        output[1] = input[1];
    }
    output[0] = input[0];
    output[2] = input[2];
    return 0;
}

extern PositionRecord1A89B0 *D_800DDD18;
extern s32 D_8008CEB4;

/* Partition the channel vertices by x or z, using the last record as pivot. */
void func_1517B89C(s32 first, s32 last) {
    s32 left, right, pivot;

    if (first < last) {
        left = first;
        right = last;
        for (;;) {
            if (D_8008CEB4 == 0) {
                pivot = D_800DDD18[last].position[0];
                while (D_800DDD18[left].position[0] < pivot && left < last) left++;
                while (D_800DDD18[right].position[0] > pivot && right > first) right--;
            } else {
                pivot = D_800DDD18[last].position[2];
                while (D_800DDD18[left].position[2] < pivot && left < last) left++;
                while (D_800DDD18[right].position[2] > pivot && right > first) right--;
            }
            if (left >= right) break;
            {
                PositionRecord1A89B0 tmp = D_800DDD18[left];
                D_800DDD18[left] = D_800DDD18[right];
                D_800DDD18[right] = tmp;
            }
            left++;
            right--;
        }
        {
            PositionRecord1A89B0 swap = D_800DDD18[left];
            D_800DDD18[left] = D_800DDD18[last];
            D_800DDD18[last] = swap;
        }
        func_1517B89C(first, left - 1);
        func_1517B89C(left + 1, last);
    }
}

s32 func_1517BBAC(s32 x, s32 y, s32 z, s32 radius, f32 angle, s32 viewX, s32 viewY, s32 viewZ) {
    return 0;
}

/* Consume pending pointers from the shared resource-slot table. */
/* Destinations are the first word in fifteen records at a 0x68-byte stride. */
typedef struct {
    void *destination;
    u8 retained[100];
} ResourceDestination1A89B0;
extern ResourceDestination1A89B0 D_800DD478[15];
extern u32 D_8003809C;
s32 func_10006240(void *, void *, u32);
void func_10004074(void *);

/* Process present destinations, then consume each nonempty pending slot. */
void func_1517CFC4(void) {
    ResourceSlot *record;
    s32 index;
    void *destination;

    record = D_800DDA90;
    for (index = 0; index != 15; index++) {
        if (record->pending != NULL) {
            destination = ((void **)&D_800DD478)[index * 26];
            if (destination != NULL) {
                func_10006240(record->pending, destination, D_8003809C);
                func_10004074(record->pending);
            }
            record->pending = NULL;
        }
        record++;
    }
}

extern Vtx *D_800DDD10[];
extern u8 D_800BE9C0;
extern s32 D_800DDD0C;
extern Gfx D_8008CFA0[];
extern f32 D_800A7248;
f32 cosf(f32);
f32 sinf(f32);

/* Draw a vertical quad with RGBA16 color followed by a packed I4 alpha plane. */
Gfx *func_1517D074(Gfx *dl, s16 x, s16 y, s16 z, f32 angle,
                   s32 halfWidth, s32 halfHeight, u8 w, u8 h, u16 *pixels) {
    u32 index;
    s16 dx, dz;
    Vtx *v;

    index = D_800DDD58;
    v = &D_800DDD10[D_800BE9C0][index * 4];
    if (D_800DDD58 >= D_800DDD0C) return dl;
    gSPDisplayList(dl++, D_8008CFA0);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(dl++, G_CULL_BACK);
    gDPSetOtherMode(dl++, 0x182C3F, 0x0C184B50);

    angle *= D_800A7248;
    dx = cosf(angle) * halfWidth;
    dz = sinf(angle) * halfWidth;
    v[0].v.ob[0] = v[3].v.ob[0] = x + dx;
    v[0].v.ob[1] = v[1].v.ob[1] = y;
    v[0].v.ob[2] = v[3].v.ob[2] = z - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = x - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = y + halfHeight + halfHeight;
    v[1].v.ob[2] = v[2].v.ob[2] = z + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (w << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (h << 5) - 1;

    gSPVertex(dl++, &D_800DDD10[D_800BE9C0][index * 4], 4, 0);
    gDPLoadTextureBlock(dl++, pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
        G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    /* Tile 1 reads the alpha plane immediately after the color texels. */
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
        G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
    gDPSetTileSize(dl++, 1, 0, 0, (w - 1) << 2, (h - 1) << 2);

    D_800DDD10[D_800BE9C0][index * 4].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 1].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 2].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 3].v.flag = 0;
    gSP1Triangle(dl++, 0, 2, 1, 0);
    gSP1Triangle(dl++, 0, 3, 2, 0);
    gSPSetGeometryMode(dl++, G_SHADING_SMOOTH);
    D_800DDD58++;
    return dl;
}

void func_1517D578(s16 arg0, s16 arg1, s16 arg2, f32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    register s16 x;
    register s16 y;
    register s16 z;
    PositionQueueEntry *entry;
    u8 index;

    x = arg0;
    y = arg1;
    z = arg2;
    index = D_8008CEB0[0];
    if (index < 3) {
        entry = &D_800DDD28[index];
        entry->unk0 = x;
        entry->unk2 = y;
        entry->unk4 = z;
        entry->unkC = arg3;
        D_8008CEB0[0] = index + 1;
        entry->unk8 = arg4;
        entry->unkA = arg5;
        entry->unk6 = arg6;
    }
}

void func_1517D5FC(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_1517D578(arg0, arg1, arg2, D_800DBFF0[arg3].unk380,
                 arg4, arg5, D_800DDD1C >> 3);
}

/* Drain queued position draws in reverse order and preserve the allocation index. */
Gfx *func_1517D690(Gfx *displayList, u16 *pixels) {
    u32 savedIndex;
    PositionQueueEntry *entry;

    savedIndex = D_800DDD58;
    D_800DDD1C += 5;
    if (D_800DDD1C >= 200) D_800DDD1C -= 200;
    while (D_8008CEB0[0] != 0) {
        D_8008CEB0[0]--;
        if (pixels != NULL) {
            entry = &D_800DDD28[D_8008CEB0[0]];
            displayList = func_1517D074(displayList, entry->unk0, entry->unk2,
                                      entry->unk4, entry->unkC,
                                      (u16)entry->unk8, (u16)entry->unkA,
                                      16, 32, pixels + entry->unk6 * 640);
        }
    }
    D_800DDD58 = savedIndex;
    return displayList;
}

extern s32 D_800DDD20;
extern u16 *D_800DDD24;
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);

/* Draw matching quads in groups of four, reusing the current texture when possible. */
void func_1517D7B0(Gfx **dl, s32 pass) {
    u32 count;
    s32 base;
    u32 cursor;
    u32 i;
    u32 mask;
    s32 texture;
    s16 w, h;

    texture = 0xFFFF;
    if (D_800DDD10[D_800BE9C0] == NULL) return;
    *dl = func_1517D690(*dl, D_800DDD24);
    if (D_800DDD20 == 0) return;
    cursor = 0;
    if (D_800DDD58 == 0) return;
    gSPDisplayList((*dl)++, D_8008CFA0);
    *dl = func_1510CDB8(*dl, 255, 255, 0);
    for (base = 0; base < D_800DDD58; base += 4) {
        count = D_800DDD58 - base > 4 ? 16 : (D_800DDD58 - base) * 4;
        /* One bit per quad, indexed by its first vertex. */
        mask = 0;
        for (i = 0; i < count; i += 4) {
            if (pass != D_800DDD10[D_800BE9C0][base * 4 + i + 1].v.flag) {
                mask |= 1 << i;
            }
        }
        if (mask != 0x1111) {
            gSPVertex((*dl)++, &D_800DDD10[D_800BE9C0][base * 4], count, 0);
            for (i = 0; i < count; i += 4) {
                while (cursor < count && (texture != D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag ||
                                           (mask & (1 << cursor)))) {
                    cursor += 4;
                }
                if (cursor >= count && mask != 0x1111) {
                    cursor = 0;
                    while (mask & (1 << cursor)) cursor += 4;
                    /* Retail reads the flag before checking the partial batch limit. */
                    if (texture != D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag && cursor < count) {
                        texture = D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag;
                        w = (D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.tc[0] + 1) >> 5;
                        h = (D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.tc[1] + 1) >> 5;
                        gDPLoadTextureBlock((*dl)++, ((void **)&D_800DD478)[texture], G_IM_FMT_RGBA, G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
                            G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                        /* Tile 1 reads the alpha plane immediately after the color texels. */
                        gDPSetTile((*dl)++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
                            G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize((*dl)++, 1, 0, 0, (w - 1) << 2, (h - 1) << 2);
                    }
                }
                if (cursor < count && !(mask & (1 << cursor))) {
                    D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 1].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 3].v.flag = 0;
                    gSP1Triangle((*dl)++, cursor, cursor + 2, cursor + 1, 0);
                    gSP1Triangle((*dl)++, cursor, cursor + 3, cursor + 2, 0);
                    mask |= 1 << cursor;
                }
            }
        }
    }
    gSPSetGeometryMode((*dl)++, G_SHADING_SMOOTH);
    gDPPipeSync((*dl)++);
}

extern struct127 D_800CC2D0[];
extern u8 D_800DDB80[];

/* Clear activity before the position pass, then retire inactive slot references. */
void func_1517DE5C(void) {
    ResourceSlot *record;
    s32 index;

    if (D_800DDD20 != 0) {
        record = D_800DDA90;
        do {
            record->state = 0;
            record++;
        } while ((u32)record < (u32)D_800DDB80);
        func_1517BBAC((s32)D_800CC2D0[0].x_position,
                     (s32)D_800CC2D0[0].y_position,
                     (s32)D_800CC2D0[0].z_position, 1500,
                     D_800DBFF0->unk380,
                     (s32)D_800DBFF0->unk2F8,
                     (s32)D_800DBFF0->unk2FC,
                     (s32)D_800DBFF0->unk300);
        for (index = 0; index < 15; index++) {
            if (D_800DD478[index].destination != NULL && D_800DDA90[index].state == 0) {
                D_800DD478[index].destination = NULL;
                D_800DDA90[index].pending = NULL;
            }
        }
    }
}

void func_1517E05C(s32 arg0, s32 arg1, s32 arg2) {
    D_800DD470[0] = arg0;
    D_800DD470[1] = arg1;
    D_800DD470[2] = arg2;
}
