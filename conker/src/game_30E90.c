#include <ultra64.h>

#include "functions.h"
#include "variables.h"

typedef struct { s16 x,y,z; u8 pad[10]; } BoundsVertex;
typedef struct { u8 pad0[0x16]; u16 count; u8 pad18[0x10]; BoundsVertex *vertices; f32 sx,sy,sz; u8 pad38[0x18]; u16 radius, maximum; } BoundsRecord;
extern u16 D_800BE2A0,D_800BE2A2,D_800BE2A4;

typedef struct { u8 reserved[0x72]; u8 id; u8 tail[0x2D]; } ByteIdRecordView;


/* Generated placeholder declarations. */
void func_150039E0(s32 scene, s32 unused);
void func_150045C4(s32);
void func_150049A4(s8 *, u32, u32);
void func_15004AAC(BoundsRecord *, s32);
s32 func_15004BF0(s32 descending);
/* End generated placeholder declarations. */

typedef struct {
    s16 rotation[3], position[3];
    u32 kind, model, action, parameter, reserved;
    f32 scale[3];
    u8 group, layer;
    u16 radius, maximum;
    u8 attributes, id, disabled, pad35[3];
    s32 variant;
    u8 transform, pad3D;
    u16 flags, range, pad42;
} ScenePlacement;

typedef struct {
    s8 *commands;
    u32 pad04, end, pad0C, material;
    u8 pad14[0x14];
} SceneGeometry;

typedef struct {
    f32 position[3];
    SceneGeometry *asset;
    s16 rotation[3];
    u16 count;
    f32 phase;
    s8 *commands;
    Vtx *current, *other, *original;
    f32 scale[3];
    u32 update, parameter, variant, material, pad48;
    u8 group, layer, state, attributes;
    u16 radius, maximum, model, pad56[2];
    s16 delta[3];
    f32 velocity[3];
    u16 flags;
    u8 disabled, status, transform, index, id, mode;
    u16 timer, pad76;
    u32 handler, data, surface, height;
    u16 frame;
    u8 owner, links[4], pad8F;
    u16 range;
    u8 category, pad93;
    u32 extra, next, end;
} LoadedSceneRecord;

typedef struct {
    u8 group, layer;
    s16 maximum, radius;
    u16 range;
    u8 attributes, transform;
    u16 flags;
} SceneModelInfo;

typedef struct { u32 update, handler, category; } SceneAction;
typedef struct { SceneGeometry *geometry; u32 pad; } ResidentModel;
extern SceneModelInfo D_800A26C0[];
extern SceneAction D_80088C90[];
extern ResidentModel *D_800B0E50;
extern s32 D_800DBF98, *D_800DBF94, *D_800DBED0[];
extern Mtx *D_800DBEE0, *D_800DBEE4;
s32 allocate_memory(s32, s32, s32, s32);
void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(void *, s32, s32, s32, s32 *);
void func_15004CE0(s8 *, s32);

#define SCENE_ACTION(index) ((SceneAction *)((u32)D_80088C90 + (index) * sizeof(SceneAction)))
#define SCENE_RECORDS ((LoadedSceneRecord *)D_800DBEF4)

/* Combine scene placements and supplemental models, sharing geometry between instances. */
void func_150039E0(s32 scene, s32 unused) {
    s32 i, j;
    s32 model;
    s32 bytes;
    ScenePlacement *placements;
    ScenePlacement *primary = NULL;
    ScenePlacement *supplement = NULL;
    /* Resident geometry can reach relocation before a load. Retail reads
     * the previous contents of the geometry slot at entry SP - 0x20. */
    SceneGeometry *asset;
    ScenePlacement *active;
    LoadedSceneRecord *record;
    s32 shared;
    s8 forceTransform = 0;
    volatile s32 special;
    u32 vertexCount;
    f32 zero;
    s16 delta;
    SceneGeometry *resident;

#ifdef __GNUC__
    asset = NULL;
#endif
    D_800DBF88 = 255;
    D_800BE2A0 = D_800BE2A2 = D_800BE2A4 = 0;
    D_800DBEF0 = D_800DBF00 = func_1502B7F0((void **)&primary, 2, 11, scene) / sizeof(ScenePlacement);
    D_800DBF98 = func_1502B7F0((void **)&supplement, 3, 12, scene, 2) / sizeof(ScenePlacement);
    D_800DBEF0 += D_800DBF98;
    D_800DBEF4 = (struct131 *)allocate_memory(D_800DBEF0 * sizeof(LoadedSceneRecord), 1, 2, 0);
    if (!D_800DBEF4) {
        D_800DBEF0 = 0;
        D_800DBF98 = 0;
#if defined(__sgi) && !defined(__GNUC__)
        /* Reset the primary count after the combined and supplemental counts. */
clearPrimaryCount: ;
#endif
        D_800DBF00 = 0;
        return;
    }
    placements = primary;
    for (i = 0; i < D_800DBEF0; i++) {
        ScenePlacement *src;
        s32 isSpecial;
        ScenePlacement *volatile boundsPlacement;
        special = 0;
        shared = 0;
        /* Supplemental indices continue from the end of the primary list. */
        if (i == D_800DBF00) placements = (ScenePlacement *)((-i * (s32)sizeof(*supplement)) + (u32)supplement);
        active = placements;
        src = &active[i];
        record = &SCENE_RECORDS[i];
        record->rotation[0] = src->rotation[0];
        record->rotation[1] = src->rotation[1];
        record->rotation[2] = src->rotation[2];
        record->position[0] = src->position[0];
        record->position[1] = src->position[1];
        record->position[2] = src->position[2];
        record->scale[0] = src->scale[0];
        boundsPlacement = src;
        record->scale[1] = src->scale[1];
        record->scale[2] = src->scale[2];
        record->commands = (s8 *)src->kind;
        record->transform = src->transform & ~8;
        record->frame = 0;
        record->disabled = src->disabled;
        record->parameter = src->parameter;
        if (src->action < 0xFFFF) {
            /* This flag persists across subsequent supplemental models. */
            if (src->action == 40 || src->action == 66) {
                record->transform |= 4;
                forceTransform = 1;
            }
            record->update = SCENE_ACTION(src->action)->update;
            record->handler = SCENE_ACTION(src->action)->handler;
            record->category = SCENE_ACTION(src->action)->category;
            if (src->action == 22) special = 1;
        } else {
            record->update = src->action;
            record->handler = 0;
        }
        zero = 0.0f;
        delta = zero;
        record->delta[2] = record->delta[1] = record->delta[0] = delta;
        record->data = 0;
        record->surface = 0;
        record->height = 0;
        record->timer = 0;
        record->state = 0;
        record->flags = 0;
        record->mode = 4;
        record->velocity[0] = 0.0f;
        record->velocity[1] = 0;
        record->velocity[2] = 0.0;
        record->phase = zero;
        record->owner = 255;
        record->links[0] = record->links[1] = record->links[2] = record->links[3] = 255;
        record->index = i;
        record->extra = 0;
        record->next = 0;
        record->variant = src->variant;
        /* A zero kind requests a model load. Reuse the first matching
         * supplemental instance and relocate its commands only once. */
        if (!record->commands) {
            model = src->model;
            for (j = D_800DBF00; j < i; j++) {
                if (placements[j].kind == src->kind && placements[j].model == (u32)model && SCENE_RECORDS[j].commands) {
                    shared = j + 1;
                    break;
                }
            }
            if (!shared) {
                asset = func_1502B6BC(&bytes, 0, NULL, 2, 3, model);
                record->asset = asset;
            }
            if (shared != 0) {
                record->original = SCENE_RECORDS[shared - 1].original;
                record->commands = SCENE_RECORDS[shared - 1].commands;
                record->end = SCENE_RECORDS[shared - 1].end;
                record->count = SCENE_RECORDS[shared - 1].count;
                record->material = SCENE_RECORDS[shared - 1].material;
            } else {
                record->original = (Vtx *)(asset + 1);
                record->commands = asset->commands;
                record->end = asset->end;
                vertexCount = (Vtx *)record->commands - record->original;
                record->count = vertexCount;
                record->material = asset->material;
            }
            if (i >= D_800DBF00) {
                record->group = D_800A26C0[model].group;
                record->layer = D_800A26C0[model].layer;
                record->radius = D_800A26C0[model].radius;
                record->maximum = D_800A26C0[model].maximum;
                record->attributes = D_800A26C0[model].attributes;
                record->transform = D_800A26C0[model].transform & ~8;
                record->flags = D_800A26C0[model].flags;
                if (forceTransform) record->transform |= 4;
                record->range = D_800A26C0[model].range;
                record->id = src->id;
            } else {
                record->radius = src->radius;
                record->maximum = src->maximum;
                record->attributes = src->attributes;
                record->group = src->group;
                record->layer = src->layer;
                record->range = src->range;
                record->id = src->id ? src->id : func_15004BF0(1);
            }
            if (model == 113) record->variant = 14;
            if (record->update || special) {
                if (!record->disabled) record->status = 15;
                else record->status = 0;
            } else record->status = 128;
            record->model = model;
        } else {
            record->model = src->model | 0x8000;
            if ((u32)record->commands == 1 || (u32)record->commands == 2) {
                for (j = 0; j < i; j++) {
                    if (placements[j].kind == src->kind && placements[j].model == src->model && SCENE_RECORDS[j].commands) {
                        shared = j + 1;
                        break;
                    }
                }
                if (!shared) {
                    model = src->model;
                    resident = D_800B0E50[model].geometry;
                    record->original = (Vtx *)(resident + 1);
                    record->count = ((u32)resident->commands - (u32)record->original) / sizeof(Vtx);
                    record->material = resident->material;
                    record->end = resident->end;
                } else {
                    record->count = SCENE_RECORDS[shared - 1].count;
                    record->original = SCENE_RECORDS[shared - 1].original;
                    record->material = SCENE_RECORDS[shared - 1].material;
                    record->end = SCENE_RECORDS[shared - 1].end;
                }
                record->status = (u32)record->commands == 2 ? 0 : 128;
                record->commands = !shared ? resident->commands : SCENE_RECORDS[shared - 1].commands;
                record->flags = src->flags;
                record->asset = NULL;
            }
            record->radius = src->radius;
            record->maximum = src->maximum;
            record->attributes = src->attributes;
            record->group = src->group;
            record->layer = src->layer;
            record->range = src->range;
            record->id = src->id ? src->id : func_15004BF0(1);
        }
        func_15004AAC((BoundsRecord *)record, (s32)boundsPlacement);
        isSpecial = special;
        if (!record->update && !isSpecial) record->status |= 0x20;
        if (!shared) {
            func_1510CE60(record->commands, 0, 1, 63, NULL);
            func_15004CE0(record->commands, (s32)asset);
        }
    }
    for (i = 0; i < D_800DBEF0; i++) {
        record = &SCENE_RECORDS[i];
        /* Transformed geometry needs two independent vertex buffers. */
        if (!record->original) {
            continue;
        }
        {
            /* Keep the flag comparison explicit for IDO temporary allocation. */
            if (((record->transform & 1) == 1) != 0) {
                record->current = (Vtx *)allocate_memory(record->count * sizeof(Vtx), 1, 2, 0);
                record->other = (Vtx *)allocate_memory(record->count * sizeof(Vtx), 1, 2, 0);
            } else record->current = record->other = record->original;
            if (record->current != record->original) {
                for (j = 0; j < record->count; j++) record->current[j] = record->original[j];
                if (record->other != record->current) {
                    for (j = 0; j < record->count; j++) record->other[j] = record->original[j];
                }
            }
        }
    }
    D_800DBEE0 = (Mtx *)allocate_memory(D_800DBEF0 * sizeof(Mtx), 1, 2, 0);
    D_800DBEE4 = (Mtx *)allocate_memory(D_800DBEF0 * sizeof(Mtx), 1, 2, 0);
    D_800DBEF8 = (s32 *)allocate_memory(D_800DBEF0 * 4, 1, 0, 0);
    D_800DBEFC = (s8 *)allocate_memory(D_800DBEF0, 1, 0, 0);
    for (i = 0; i < 4; i++) D_800DBED0[i] = (s32 *)allocate_memory(D_800DBEF0 * 4, 1, 0, 0);
    D_800DBF94 = (s32 *)allocate_memory(D_800DBEF0 * 4, 1, 0, 0);
    for (i = 0; i < D_800DBEF0; i++) D_800DBF94[i] = 0;
    for (i = D_800DBF00; i < D_800DBEF0; i++) {
        if (!SCENE_RECORDS[i].id) SCENE_RECORDS[i].id = func_15004BF0(0);
    }
}
#undef SCENE_ACTION
#undef SCENE_RECORDS




// FIXME: matches but something isnt right
void func_15004574(void) {
    if (D_800DBF88 != 0xFF) {
        D_800DBF8C = D_800DBEF4[D_800DBF88].unk1C;
        D_800DBF90 = D_800DBEF4[D_800DBF88].unk28;
    }
}

void func_150045BC(void) {
}

typedef struct {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    BoundsVertex *current, *other, *original;
    u8 pad2C[12];
    void (*update)(void);
    u8 pad3C[0x12];
    u8 state, attributes;
    u8 pad50[0x1E];
    u8 disabled, flags, transform;
    u8 pad71[15];
    s32 surface;
    f32 height;
    u8 pad88[24];
} SceneRecord150045C4;

extern f32 D_800DBF08[4][4], D_800DBF48[4][4];
extern Mtx **D_80089250[];
extern s16 D_800D37E0[];
void func_15004A4C(void);
void func_15116058(void *);
void func_15116110(u8 *);
void func_151150B0(s32);
void func_1511490C(f32 [4][4], u8 *);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
void func_1510F800(s32);
void func_150A44F0(s32, s16 *, s32);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

/* Synchronize both buffers before querying the newly positioned records. */
void func_150045C4(s32 unused) {
    s32 i, j;
    f32 matrix[4][4];
    SceneRecord150045C4 *record;
    s32 extra;
    f32 height;
    s32 surface;
    f32 x, y, z;

    func_15004A4C();
    guMtxIdentF(D_800DBF08);
    guMtxIdentF(D_800DBF48);
    for (i = 0; i < D_800DBEF0; i++) {
        record = (SceneRecord150045C4 *)&D_800DBEF4[i];
        if (!record->update || record->update == (void (*)(void))func_15116058 ||
            record->update == (void (*)(void))func_15116110) {
            record->state = 3;
        }
        if (!(record->transform & 1)) {
            func_1511490C(matrix, (u8 *)record);
            guMtxF2L(matrix, &(*D_80089250[D_800BE9C0])[i]);
            bcopy(&(*D_80089250[D_800BE9C0])[i], &(*D_80089250[!D_800BE9C0])[i], sizeof(Mtx));
        }
        if (record->update == (void (*)(void))func_151150B0) {
            record->update = NULL;
        }
        if ((record->transform & 1) == 1) {
            func_1511490C(matrix, (u8 *)record);
            for (j = 0; j < record->count; j++) {
                func_150A7960(matrix, record->original[j].x, record->original[j].y,
                              record->original[j].z, &x, &y, &z);
                record->current[j].x = x;
                record->current[j].y = y;
                record->current[j].z = z;
            }
            bcopy(record->current, record->other, record->count * sizeof(BoundsVertex));
        }
        func_1510F800(2);
        if ((record->flags & 0x80) == 0x80 && (record->attributes & 0x60) != 0x20) {
            D_800D37E0[0] = i;
            func_150A44F0(1, D_800D37E0, 1);
        }
    }
    for (i = 0; i < D_800DBEF0; i++) {
        record = (SceneRecord150045C4 *)&D_800DBEF4[i];
        if (record->disabled == 1) {
            continue;
        }
        if ((record->flags & 0x20) == 0x20) {
            func_1510E7A4((s32)&surface, 0, (s32)&height, 0, (s32)&extra, 0,
                          record->x, record->y, record->z, record->y,
                          i + 1, 0, -10000.0f, 20000.0f);
            record->surface = surface;
            record->height = height;
        }
    }
}

/* Relocate vertex/data and matrix command addresses in place. */
void func_150049A4(s8 *commands, u32 dataOffset, u32 matrixOffset) {
    s32 index;
    s32 opcode;

    for (index = 0; commands[index << 3] != (s8)G_ENDDL; index++) {
        opcode = commands[index << 3];
        switch (opcode) {
            /* Retail keeps this positive comparison after the signed load. */
            case G_DL:
                *(u32 *)(commands + (index << 3) + 4) += dataOffset;
                break;
            case G_VTX:
                *(u32 *)(commands + (index << 3) + 4) += dataOffset;
                break;
            case (s8)G_MOVEMEM:
                if ((u8)commands[(index << 3) + 3] == G_MV_MATRIX) {
                    *(u32 *)(commands + (index << 3) + 4) += matrixOffset;
                }
                break;
        }
    }
}
// NON-MATCHING: not this...
void func_15004A4C(void) {
    s32 i;

    for (i = 0; i < D_800DBEF0; i++) {
        D_800DBEF8[i] = 0;
        D_800DBEFC[i] = 0;
    }
}

#define BOUNDS_SQUARE(value) ((value) * (value))

/* Track the largest truncated squared distance, then take one square root. */
void func_15004AAC(BoundsRecord *record, s32 unused) {
    s32 i;
    s32 maximum = 0;

    for (i = 0; i < record->count; i++) {
        s32 distance = BOUNDS_SQUARE(record->vertices[i].x * record->sx) +
                       BOUNDS_SQUARE(record->vertices[i].y * record->sy) +
                       BOUNDS_SQUARE(record->vertices[i].z * record->sz);

        if (maximum < distance) {
            maximum = distance;
        }
    }

    if (maximum != 0) {
        maximum = sqrtf((f32)maximum);
        if (record->radius == 0) {
            record->radius = maximum;
            record->maximum = maximum;
            D_800BE2A2++;
        } else if (record->radius < maximum || record->maximum < maximum) {
            D_800BE2A0++;
        } else {
            D_800BE2A4++;
        }
    }
}

#undef BOUNDS_SQUARE

/* Search record byte IDs in either direction, retaining saturation fallbacks. */
s32 func_15004BF0(s32 descending) {
    s32 id;
    s32 index;
    /* After choosing direction, retain the scan boundary in the argument. */
    if (descending == 0) {
        id = 1;
        for (index = descending = D_800DBF00; index < D_800DBEF0; index++) {
            if (id == ((ByteIdRecordView *)D_800DBEF4)[index].id) {
                id++;
                index = descending - 1;
            }
            if (id >= 256) { id = 255; break; }
        }
    } else {
        descending = 255 - D_800DBF00;
        id = descending;
        for (index = 0; index < D_800DBEF0; index++) {
            if (id == ((ByteIdRecordView *)D_800DBEF4)[index].id) {
                id--;
                index = -1;
            }
            if (id <= 0) { id = descending; break; }
        }
    }
    return id;
}
typedef struct {
    s8 opcode;
    u8 reserved[2];
    u8 selector;
    u32 address;
} SceneDisplayCommand;

void func_15004CE0(s8 *commands, s32 assetBase) {
    SceneDisplayCommand *command;
    u32 index = 0;

    /* Retail reads the opening opcode twice for a nonempty list. */
    if (*commands != -0x21) {
        do {
            command = (SceneDisplayCommand *)((index << 3) + commands);
            if (command->opcode == -0x24 && command->selector == 0xE &&
                command->address < 0x80000000U) {
                command->address += (u32)assetBase;
            }
            index++;
        } while (((SceneDisplayCommand *)((index << 3) + commands))->opcode != -0x21);
    }
}
