#include <ultra64.h>

typedef struct { u8 red, green, blue; } EnvironmentColorBytes;

typedef struct {
    u8 retained0[0x21];
    u8 flags;
} VertexColorControl150127B0;
typedef struct {
    u8 retained0[0x16];
    u16 vertexCount;
    u8 retained18[0x10];
    const Vtx *vertices;
    u8 retained2C[0x74];
} VertexColorSource150127B0;
typedef struct {
    u32 retained0;
    u16 *indices;
    s32 count;
} VertexColorRemap150127B0;

extern VertexColorControl150127B0 *D_800B0DF0;
extern u32 *D_800B0E00;
extern const Vtx *D_800B0E10[4];
extern VertexColorRemap150127B0 **D_800B0E30;
extern u8 *D_800B0E34;
extern u8 D_800B0E38[];
extern u32 D_800B0E40[];
extern u32 D_800B0E44, D_800B0E48, D_800B0E4C;
extern s32 D_800DBEF0;
extern VertexColorSource150127B0 *D_800DBEF4;
extern EnvironmentColorBytes ***D_800BE520;
extern u16 *D_800BE524;

s32 allocate_memory(s32, s32, s32, s32);
void func_15012C84(const Vtx *, u32);
s32 func_15012ED8(u32 *);

extern EnvironmentColorBytes D_800BE530[];
extern EnvironmentColorBytes *D_800BE510[];
extern u16 D_800BE528;

extern s16 D_800BE550[];
extern u8 D_800BE564;

extern u8 D_800DF9B3[];
extern u8 D_800DF7D3[];
extern u8 D_800DF7D0[];


/* Build the shared RGB stream and per-record indexed color copies. */
void func_150127B0(void) {
    u32 total;
    s32 flags;
    s32 i, j, k;
    s32 groupCount;
    VertexColorRemap150127B0 *record;
    const Vtx *vertices;

    D_800BE520 = NULL;
    flags = D_800B0DF0->flags;
    if (flags != 0) {
        total = 0;
        if (flags & 1) {
            total = D_800B0E40[0];
            total += D_800B0E44;
            total += D_800B0E48;
            total += D_800B0E4C;
        }
        if (flags & 2) {
            for (i = 0; i < D_800DBEF0; i++) {
                total += D_800DBEF4[i].vertexCount;
            }
        }
        D_800BE510[0] = (EnvironmentColorBytes *)(u32)allocate_memory((s32)(total * 3u), 1, 0, 0);
        if (D_800BE510[0] == NULL) {
            D_800BE510[1] = NULL;
        } else {
            D_800BE528 = 0;
            D_800BE564 = 0;
            flags = D_800B0DF0->flags;
            if (flags & 1) {
                for (i = 0; i < 4; i++) {
                    if (D_800B0E10[i] != NULL) {
                        D_800BE510[i] = (EnvironmentColorBytes *)((u8 *)D_800BE510[0] + D_800BE528 * 3);
                        func_15012C84(D_800B0E10[i], D_800B0E40[i]);
                    } else {
                        D_800BE510[i] = NULL;
                    }
                }
                flags = D_800B0DF0->flags;
            }
            if (flags & 2) {
                D_800BE524 = (u16 *)(u32)allocate_memory((s32)((u32)D_800DBEF0 * 2u), 1, 0, 0);
                for (i = 0; i < D_800DBEF0; i++) {
                    if (D_800DBEF4[i].vertexCount != 0) {
                        D_800BE524[i] = D_800BE528;
                        func_15012C84(D_800DBEF4[i].vertices, D_800DBEF4[i].vertexCount);
                    } else {
                        D_800BE524[i] = 0xFFFF;
                    }
                }
            }
            if (D_800B0DF0->flags & 4) {
                D_800BE520 = (EnvironmentColorBytes ***)(u32)allocate_memory(D_800B0E38[0] * 4, 1, 0, 0);
                bzero(D_800BE520, D_800B0E38[0] * 4);
                for (i = 0, groupCount = D_800B0E38[0]; i < groupCount; i++) {
                    if (D_800B0E34[i] != 0) {
                        D_800BE520[i] = (EnvironmentColorBytes **)(u32)allocate_memory(D_800B0E34[i] * 4, 1, 0, 0);
                        record = D_800B0E30[i];
                        for (j = 0; j < D_800B0E34[i]; j++, record++) {
                            D_800BE520[i][j] = (EnvironmentColorBytes *)(u32)allocate_memory((s32)((u32)record->count * 3u), 1, 0, 0);
                            if (i < 4) {
                                vertices = D_800B0E10[i];
                            } else {
                                vertices = D_800DBEF4[i - 4].vertices;
                            }
                            for (k = 0; k < record->count; k++) {
                                D_800BE520[i][j][k].red = vertices[record->indices[k]].v.cn[0];
                                D_800BE520[i][j][k].green = vertices[record->indices[k]].v.cn[1];
                                D_800BE520[i][j][k].blue = vertices[record->indices[k]].v.cn[2];
                            }
                        }
                        groupCount = D_800B0E38[0];
                    }
                }
            }
            func_15012ED8(D_800B0E00);
        }
    }
}


/* Append each vertex RGB triplet; keep the destination and cursor reads fresh. */
void func_15012C84(const Vtx *vertices, u32 count) {
    u32 index;
    for (index = 0; index < count; index++) {
        D_800BE510[0][D_800BE528].red = vertices[index].v.cn[0];
        D_800BE510[0][D_800BE528].green = vertices[index].v.cn[1];
        D_800BE510[0][D_800BE528].blue = vertices[index].v.cn[2];
        D_800BE528++;
    }
}

/* Collect environment RGB values and command indices up to the end-list opcode. */
s32 func_15012ED8(u32 *displayList) {
    s32 index = 0;
    s32 opcode = (s8)(displayList[0] >> 24);
    u32 *cursor = displayList;
    s32 slot;
    u32 payload;

    while (opcode != -33) {
        if (opcode == -5) {
            slot = D_800BE564;
            D_800BE550[slot] = index;
            D_800BE530[slot].red = cursor[1] >> 24;
            D_800BE530[slot].green = cursor[1] >> 16;
            payload = cursor[1];
            D_800BE564 = slot + 1;
            D_800BE530[slot].blue = (payload >> 8) & 0xFF;
        }
        index++;
        cursor += 2;
        opcode = (s8)(cursor[0] >> 24);
    }
    return index;
}

void func_15012F90(void) {
    s32 i;

    for (i = 0; i < 0x1E3; i++) {
        D_800DF7D0[i] = 0;
    }
}
