#include <ultra64.h>


typedef struct { void *allocation; u8 age; u8 unused[3]; } CacheEntry1517;
typedef struct { u8 countIndex; u8 slots; u16 counts[3]; } CacheDescriptor1517;
extern s32 D_800DD460[2];
extern CacheDescriptor1517 D_800A7230[2];
extern u16 D_800C4310[];
void func_10004074(void *allocation);

/* Age or release cached allocations in both active groups. */
#define CACHE_SLOT_1517(group, row, col) \
    ((CacheEntry1517 *)((u8 *)((CacheEntry1517 **)(u32)D_800DD460[group])[row] + \
                        (col) * sizeof(CacheEntry1517)))

void func_1517ABB0(void) {
    s32 group, row;
    u32 col;
    s32 slots;
    u16 count;
    CacheDescriptor1517 *descriptor;
    CacheEntry1517 *entry;

    for (group = 0; group < 2; group++) {
        descriptor = &D_800A7230[group];
        if (D_800DD460[group] != 0) {
            row = 0;
            while ((count = D_800C4310[descriptor->countIndex]), row < count) {
                slots = descriptor->slots;
                if (slots > 0) {
                    col = 0;
                    do {
                        entry = CACHE_SLOT_1517(group, row, col);
                        if (entry->allocation != NULL) {
                            if (entry->age != 0) {
                                entry->age--;
                                slots = descriptor->slots;
                                goto next_slot;
                            }
                            func_10004074(entry->allocation);
                            /* The release can replace the row. Resolve it again before clearing. */
                            CACHE_SLOT_1517(group, row, col)->allocation = NULL;
                            slots = descriptor->slots;
                        }
next_slot:
                        col++;
                    } while ((s32)col < slots);
                }
                row++;
            }
        }
    }
}

#undef CACHE_SLOT_1517

typedef struct {
    f32 weight, rate;
    u8 previous, current, remaining;
} MorphState1517;

typedef struct {
    u8 pad00[4], type, pad05[0x1C3], alternate, pad1C9[0x97];
    MorphState1517 *state;
    u8 pad264[0x28];
    Vtx *buffers[20][2];
} MorphActor1517;
typedef struct { s16 x, y, z; } MorphPoint1517;

extern MorphActor1517 D_800CC2D0[];
extern s32 D_800D19A0[];
extern u8 D_800BE9C0, D_800BEAC0;
extern s32 D_800BE9E4;
extern s32 *D_800C4020[];
s32 func_150849A0(u8 *);
s32 allocate_memory(s32, s32, s32, s32);
void *func_1502B5C8(s32 *, u32, ...);

/* Blend two cached shapes into the active vertex buffer for this actor. */
s32 func_1517AD00(s32 shape, s32 duration, s32 slot) {
    s32 type = D_800CC2D0[slot].type;
    s32 modelOrRow = func_150849A0((u8 *)&D_800CC2D0[slot]);
    s32 bank = D_800CC2D0[slot].alternate;
    CacheDescriptor1517 *desc = NULL;
    MorphState1517 *state;
    CacheEntry1517 ***cache;
    s32 i, group, failed;
    s32 size;
    Vtx *vertices, *dst;
    MorphPoint1517 *from, *to;

    for (i = 0; i < 2; i++) {
        if (modelOrRow == D_800A7230[i].countIndex) {
            desc = &D_800A7230[i];
            group = i;
            break;
        }
    }
    if (desc == NULL) return -1;
    state = D_800CC2D0[slot].state;
    if (bank != 0) {
        bank = 0;
        type = modelOrRow;
        if (D_800CC2D0[slot].buffers[0][D_800BE9C0] == NULL || !D_800D19A0[type]) {
            if (shape == state->current) {
                if (!D_800BEAC0) state->weight += state->rate * D_800BE9E4;
                if (state->weight > 1.0f) state->weight = 1.0f;
            } else {
                if (state->current != 255) state->previous = state->current;
                state->current = shape;
                state->weight = 0.0f;
                if (duration <= 0) duration = 1;
                state->rate = 1.0f / duration;
            }
            state->remaining = 3;
            return -1;
        }
    }
    if (!D_800D19A0[type]) return -1;
    if (D_800CC2D0[slot].buffers[bank][D_800BE9C0] == NULL) return -1;
    if (shape == state->current && !state->remaining) {
        state->previous = state->current;
        return 0;
    }
    if (shape != state->current) {
        if (state->current != 255) state->previous = state->current;
        state->current = shape;
        state->weight = 0.0f;
        if (duration <= 0) duration = 1;
        state->rate = 1.0f / duration;
        state->remaining = 3;
    }

    /* Allocate one row of shape entries per vertex group. */
    cache = (CacheEntry1517 ***)&D_800DD460[group];
    if (*cache == NULL) {
        *cache = (CacheEntry1517 **)allocate_memory(D_800C4310[desc->countIndex] * 4, 1, 0, 2);
        if (*cache == NULL) return -1;
        failed = 0;
        for (i = 0; i < D_800C4310[desc->countIndex]; i++) {
            (*cache)[i] = (CacheEntry1517 *)allocate_memory(desc->slots * 8, 1, 0, 2);
            if ((*cache)[i] != NULL) bzero((*cache)[i], desc->slots * 8);
            else failed = 1;
        }
        if (failed) {
            for (i = 0; i < D_800C4310[desc->countIndex]; i++) {
                if ((*cache)[i]) func_10004074((*cache)[i]);
            }
            return -1;
        }
    }
    if (!D_800BEAC0) state->weight += state->rate * D_800BE9E4;
    if (state->weight > 1.0f) state->weight = 1.0f;
    vertices = D_800CC2D0[slot].buffers[bank][D_800BE9C0];
    /* The model lookup is complete. Reuse its index for the cache rows. */
    for (modelOrRow = 0; modelOrRow < D_800C4310[desc->countIndex]; modelOrRow++) {
        if (!(*cache)[modelOrRow][state->current].allocation) {
            (*cache)[modelOrRow][state->current].allocation = func_1502B5C8(&size, 4, 19, group, modelOrRow, state->current);
            if (!(*cache)[modelOrRow][state->current].allocation) return -1;
        }
        if (!(*cache)[modelOrRow][state->previous].allocation) {
            (*cache)[modelOrRow][state->previous].allocation = func_1502B5C8(&size, 4, 19, group, modelOrRow, state->previous);
            if (!(*cache)[modelOrRow][state->previous].allocation) {
                func_10004074((*cache)[modelOrRow][state->current].allocation);
                (*cache)[modelOrRow][state->current].allocation = NULL;
                return -1;
            }
        }
        (*cache)[modelOrRow][state->current].age = 3;
        (*cache)[modelOrRow][state->previous].age = 3;
        from = (*cache)[modelOrRow][state->previous].allocation;
        to = (*cache)[modelOrRow][state->current].allocation;
        dst = &vertices[D_800C4020[type][modelOrRow]];
        for (i = 0; i < desc->counts[modelOrRow]; i++) {
            dst[i].v.ob[0] = ((f32)to[i].x - from[i].x) * state->weight + from[i].x;
            dst[i].v.ob[1] = ((f32)to[i].y - from[i].y) * state->weight + from[i].y;
            dst[i].v.ob[2] = ((f32)to[i].z - from[i].z) * state->weight + from[i].z;
        }
        osWritebackDCache(dst, desc->counts[modelOrRow] * sizeof(Vtx));
    }
    if (state->weight == 1.0f) state->remaining--;
    else state->remaining = 3;
    return 0;
}
