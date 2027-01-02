#include <ultra64.h>
#include "structs.h"
void *memcpy(void *, const void *, unsigned int);
typedef void (*LinkedEventCallback15F680)(u8 *, u8 *, u8);
extern LinkedEventCallback15F680 D_800899F8[];
void func_151B9660(u8 *);

extern void (*D_800899D4[])();
extern void (*D_800899B0[])();
extern s32 D_80082FA0;
void func_15169260(void *, s32, s32, u8);
void func_100043B4(s32 *, u32);
extern u8 D_800A3860[];
extern f32 D_800A3868;
extern s32 D_800A3880[];
extern s32 D_800DC63C;
extern s16 D_800DC468[];
extern s32 D_800DC640[];
extern s32 D_800BE9F0;
extern u8 D_800BE616;
extern u8 D_800C3E90;
extern u8 D_800BE9C0;
typedef s32 (*ActorMatrixCallback15F680)(Mtx *, u8 *);
extern ActorMatrixCallback15F680 D_8008998C[];
s32 func_151464B8(void *);
void func_1516972C(u8 *);

typedef struct {
    u8 retained00[0x60];
    u32 flags;
    u8 retained64[8];
    void *gate;
    u8 retained70[8];
    u8 matrixCallback;
} ActorMatrixDispatch15F680;

typedef struct {
    f32 matrix[4][4];
    u8 reserved40[8];
} MatrixWorkspace15F680;

typedef struct ExtendedResource15F680 {
    void *data;
} ExtendedResource15F680;

typedef struct ExtendedResourceNode15F680 {
    ExtendedResource15F680 *resource;
    struct ExtendedResourceNode15F680 *next;
    struct ExtendedResourceNode15F680 *previous;
    u16 id;
    u8 retained;
    u8 reserved0F;
} ExtendedResourceNode15F680;

typedef struct ExtendedState15F680 {
    u32 words[9];
} ExtendedState15F680;

extern ExtendedResourceNode15F680 *D_800DC460;
extern ExtendedResourceNode15F680 *D_800DC464;
void *allocate_memory(s32, s32, s32, s32);
void func_10004074(void *);
void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_15168A9C(void *);
u8 *func_1515D480(s32);
u8 *func_1515D440(void);
void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(void *, s32, s32, s32, s32 *);
void func_15168E54(void *, void *);
s32 func_151336A8(s32, ExtendedResourceNode15F680 *, void *);
typedef struct { s32 a, b; } TwoWord15F680;
typedef struct {
    u8 pad0[0x66];
    u16 resourceId;
    u8 pad68[0x24];
    ExtendedResourceNode15F680 *resourceNode;
    u8 pad90[0xC4];
    s32 entries[4];
    s32 trailing;
} ResourceOwner15F680;

/* Non-matching placeholders for the text-only asm slice asm/15F680.s. */


typedef struct {
    s32 *resource;
    u8 reserved[6];
    u8 segments;
    u8 layout;
} TextureSegmentRecord15F680;
extern TextureSegmentRecord15F680 D_80090B60[];
u32 func_1510D0EC(s32, s32 *, s32, s32);
Gfx *func_15133EEC(Gfx *, u16, u8, s32);
void func_151424F4(Mtx *output, f32 row0, f32 row1, f32 rx, f32 ry, f32 rz,
    f32 cx, f32 cy, f32 cz, f32 tx, f32 ty, f32 tz);
void func_15142838(Mtx *output, f32 row0, f32 row1, f32 rx, f32 ry, f32 rz,
    f32 tx, f32 ty, f32 tz);

typedef s32 (*ActorLifetimeCallback15F680)(u8 *);
extern ActorLifetimeCallback15F680 D_80089988[];
extern ActorLifetimeCallback15F680 D_800898B0[];
extern ActorLifetimeCallback15F680 D_80089914[];
typedef void (*ActorRemovalCallback15F680)(u8 *);
extern ActorRemovalCallback15F680 D_8008997C[];
extern s32 D_800BE9E4;
s32 func_1514672C(u8 *);

/* Run active callbacks, update lifetime limits, and dispatch actor removal. */
void func_151321D0(u8 *actor) {
    u8 *activeActor = actor;
    u8 expired = 0;
    u32 expiredBeforePositionTest;
    s32 adjusted;

    *(u32 *)(actor + 0x60) &= ~0x200000;
    if ((*(u32 *)(actor + 0x60) & 0x10) && (actor[0x148] & 0x18)) {
        if (D_80089988[activeActor[0x77]](activeActor) == 0) {
            expired = 1;
        }
    } else if (activeActor[0x71] != 0) {
        if (D_800898B0[activeActor[0x71]](activeActor) == 0) {
            expired = 1;
        }
    }
    if (activeActor[0x72] != 0 && expired == 0) {
        if (D_80089914[activeActor[0x72]](activeActor) == 0) {
            expired = 1;
        }
    }
    if ((*(u32 *)(activeActor + 0x60) & 0x80) && expired == 0) {
        *(s16 *)(activeActor + 0x64) = (u32)*(s16 *)(activeActor + 0x64) - (u32)D_800BE9E4;
        if (*(s16 *)(activeActor + 0x64) < 0) {
            expired = 1;
        }
    }
    if ((*(u32 *)(activeActor + 0x60) & 0x2000) && expired == 0 &&
        *(s16 *)(activeActor + 0x64) < *(s16 *)(activeActor + 0x82)) {
        adjusted = *(s16 *)(activeActor + 0x84) * *(s16 *)(activeActor + 0x64);
        if (adjusted < activeActor[0x70]) {
            activeActor[0x70] = adjusted;
        }
    }
    /* Keep the pre-check expiry value separate for IDO register allocation. */
    expiredBeforePositionTest = expired;
    if (expiredBeforePositionTest == 0 && !(*(u32 *)(activeActor + 0x60) & 0x80000)) {
        expired = func_1514672C(activeActor + 0x38) == 0;
    }
    if (expired != 0) {
        if (activeActor[0x76] != 0) {
            D_8008997C[activeActor[0x76]](activeActor);
        }
        func_1516972C(activeActor);
    }
}

s32 func_151323AC(u8 *arg0) {
    s32 idx = (*(u32 *) (arg0 + 0x60) & 0x100) ? *(arg0 + 0x68) : 0;

    D_800899B0[idx]();
}

s32 func_151323F8(u8 *arg0) {
    s32 idx = (*(u32 *) (arg0 + 0x60) & 0x100) ? *(arg0 + 0x68) : 0;

    D_800899D4[idx]();
}

void func_1510D630(s16 *);
void func_151325C8(ResourceOwner15F680 *);
/* Release one resource reference and unlink its unretained last node. */
void func_15132444(ResourceOwner15F680 *owner) {
    ExtendedResourceNode15F680 *node, *next;
    D_800DC63C = (s32)((u32)D_800DC63C - 1);
    D_800DC468[owner->resourceId]--;
    if (D_800DC468[owner->resourceId] == 0) {
        node = owner->resourceNode;
        if (node->retained != 0) {
            D_800DC468[owner->resourceId] = 1;
        } else {
            func_1510D630((s16 *)D_800DC640[owner->resourceId]);
            node = owner->resourceNode;
            if (node->previous == NULL) {
                next = node->next;
                D_800DC460 = next;
                if (next != NULL) next->previous = NULL;
                else D_800DC464 = NULL;
            } else {
                node->previous->next = node->next;
                node = owner->resourceNode;
                if (node->next != NULL) node->next->previous = node->previous;
                else D_800DC464 = node->previous;
            }
            func_100043B4((s32 *)owner->resourceNode->resource, 4);
            func_100043B4((s32 *)owner->resourceNode, 4);
        }
    }
    func_151325C8(owner);
}

s32 func_15132570(s32 arg0) {
    func_15132444((ResourceOwner15F680 *)arg0);
    func_15169804(arg0);
}

s32 func_1513259C(s32 arg0) {
    func_15132444((ResourceOwner15F680 *)arg0);
    func_15169824(arg0);
}

void func_151325C8(ResourceOwner15F680 *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (arg0->entries[i]) {
            func_100043B4(arg0->entries[i], 4);
        }
    }
    if (arg0->trailing != NULL) {
        func_100043B4(arg0->trailing, 4);
    }
}

/* Acquire a shared resource and initialize its extended actor state. */
void *func_1513264C(u8 *descriptor, s32 resource, s32 value,
                    ExtendedState15F680 *state, s32 payloadBytes, u8 slot, s32 context) {
    u8 *result;
    ExtendedResourceNode15F680 *node;
    s32 i;
    s32 kind;
    s32 pool;

    if (D_800DC63C > 300) {
        return NULL;
    }
    kind = (*(u32 *)(descriptor + 0x50) & 0x4000) ? 0x48 : 0x19;
    pool = (*(u32 *)(descriptor + 0x50) & 0x400000) ? 2 : 1;
    result = func_15167A68(kind, context, payloadBytes + 0x170, 1, slot, pool);
    if (result == NULL) {
        return NULL;
    }

    if (D_800DC468[*(u16 *)(descriptor + 0x56)] == 0) {
        /* Keep these on one line for IDO's allocation argument order. */
        pool = (*(u32 *)(descriptor + 0x50) & 0x400000) ? 2 : 1; node = allocate_memory(0x10, 1, 2, pool);
        if (node == NULL) {
            func_15168A9C(result);
            func_10004074(result);
            return NULL;
        }
        if (func_151336A8(*(u16 *)(descriptor + 0x56), node, result)) {
            node->next = D_800DC460;
            if (node->next != NULL) {
                node->next->previous = node;
            } else {
                D_800DC464 = node;
            }
            D_800DC460 = node;
            node->previous = NULL;
            node->id = *(u16 *)(descriptor + 0x56);
            if (*(u32 *)(descriptor + 0x50) & 0x100000) {
                if (D_800BE9F0 == 0x3B || D_800BE9F0 == 6 || D_800BE9F0 == 0x13 ||
                    D_800BE616 != 0 || D_800BE9F0 == 2) {
                    node->retained = 0;
                } else {
                    node->retained = 1;
                }
            } else {
                node->retained = 0;
            }
        } else {
            func_15168A9C(result);
            func_10004074(result);
            func_10004074(node);
            return NULL;
        }
    } else {
        /* Stop after 100 links even if the resource list cycles. */
        s32 remaining = 100;
        /* After allocation, reuse context for the unsigned 16-bit resource ID. */
        context = *(u16 *)(descriptor + 0x56);
        node = D_800DC460;
        if (context != node->id) {
            do {
                remaining--;
                node = node->next;
                if (remaining <= 0) {
                    break;
                }
                /* Reuse the later slot index for the ID difference to keep IDO's branch order. */
            } while ((i = context - node->id) != 0);
        }
        if (remaining <= 0) {
            func_15168A9C(result);
            func_10004074(result);
            return NULL;
        }
    }

    D_800DC468[*(u16 *)(descriptor + 0x56)]++;
    *(ExtendedResourceNode15F680 **)(result + 0x8C) = node;
    memcpy(result + 0x10, descriptor, 0x7C);
    result[0x149] = 0;
    *(f32 *)(result + 0x134) = 0.0f;
    *(f32 *)(result + 0x138) = 0.0f;
    *(f32 *)(result + 0x13C) = 0.0f;
    *(f32 *)(result + 0x140) = sqrtf(
        (((struct17 *)(descriptor + 0x34))->unk0 * ((struct17 *)(descriptor + 0x34))->unk0 +
         ((struct17 *)(descriptor + 0x34))->unk4 * ((struct17 *)(descriptor + 0x34))->unk4) +
        ((struct17 *)(descriptor + 0x34))->unk8 * ((struct17 *)(descriptor + 0x34))->unk8);
    result[0x148] = 0;
    *(f32 *)(result + 0x144) = 1.0f;
    if (state != NULL) {
        *(ExtendedState15F680 *)(result + 0x110) = *state;
    } else {
        /* Retail initializes only these default-state fields. */
        *(f32 *)(result + 0x110) = D_800A3868;
        *(u32 *)(result + 0x130) = 0;
        result[0x12D] = 0;
        result[0x12C] = 0;
        *(u32 *)(result + 0x128) = 0;
    }
    D_800DC63C++;
    result[0x150] = 0;
    *(s32 *)(result + 0x14C) = resource;
    *(s32 *)(result + 0x168) = value;
    for (i = 0; i < 4; i++) {
        *(void **)(result + 0x154 + i * 4) = NULL;
    }
    /* IDO folds the boundary between the four slots and their trailing pointer. */
    goto clearResourceTail;
clearResourceTail:
    *(void **)(result + 0x164) = NULL;
    if (resource != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            *(void **)(result + 0x154 + i * 4) = func_1515D480(resource);
        }
        *(void **)(result + 0x164) = func_1515D440();
    }
    *(u32 *)(result + 0x60) &= ~0x200000;
    return result;
}

void *func_15132A4C(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    return func_1513264C(arg0, arg1, arg2, 0, arg3, arg4, arg5);
}

/* Run the selected matrix callback and publish its actor status. */
void func_15132A88(ActorMatrixDispatch15F680 *actor) {
    s32 flags;
    s32 result;

    actor->flags &= ~0x200000;
    flags = actor->flags;
    if (flags & 0x20000) {
        return;
    }
    if ((flags & 0x400) && actor->gate != NULL &&
        func_151464B8(actor->gate) != 0) {
        return;
    }
    flags = actor->flags;
    if (flags & 0x80000) {
        actor->flags = flags | 0x200000;
        return;
    }
    result = D_8008998C[actor->matrixCallback](
        (Mtx *)((u8 *)actor + (D_800BE9C0 << 6) + 0x90), (u8 *)actor);
    if (result == -1) {
        func_1516972C((u8 *)actor);
        return;
    }
    if (result == 0) {
        actor->flags &= ~0x40000;
    } else {
        actor->flags |= 0x240000;
    }
}

typedef Gfx *(*ActorDrawCallback15132B80)(Gfx *, u8 *, s32);
extern ActorDrawCallback15132B80 D_800899A4[];
extern Gfx D_80083740[], D_800838C0[];
typedef struct {
    s32 capacity;
    u8 count, pad5[3];
    u8 *lights[4];
    u8 *ambient;
    s32 channels;
} GameLightingDescriptor;
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_151462C8(Gfx *, GameLightingDescriptor *, u8, u8 *, u8, s16, struct17 *, u8, s32);

typedef struct {
    u8 retained00[0x38];
    struct17 position;
    u8 retained44[0x1C];
    u32 flags;
    u8 retained64[12];
    u8 alpha, retained71[8];
    s8 callback;
    u8 lightingMode, retained7B;
    u8 *lightingActor;
    u8 lightingSlot, retained81[11];
    ExtendedResourceNode15F680 *resourceNode;
    Mtx matrices[2];
    u8 retained110[0x18];
    s32 extra;
    u8 retained12C[0x20];
    GameLightingDescriptor lighting;
    u8 retained16C[0x14];
} ActorRender15132B80;

/* Append the active actor's callback, graphics state, matrix and display list. */
Gfx *func_15132B80(Gfx *commands, void *inputActor, s16 view) {
    ActorRender15132B80 *actor = (ActorRender15132B80 *)inputActor;
    u8 sync;
    u32 flags;

    if (!(actor->flags & 0x200000)) return commands;
    if (actor->flags & 0x20000) return commands;
    if (!(actor->flags & 0x40000)) return commands;
    sync = 1;
    if (actor->alpha < 255) {
        gSPSegment(commands++, 8, D_80083740);
    } else {
        gSPSegment(commands++, 8, D_800838C0);
    }
    if ((actor->flags & 0x10000) && actor->callback != -1) {
        commands = D_800899A4[actor->callback](commands, (u8 *)actor, view);
    }
    commands = func_15142C10(commands, 0, 0, 0, actor->alpha, &sync);

    /* Re-read the actor after the callback and keep the two fixed bits separate. */
    commands = func_15142B7C(commands,
        ((actor->flags & 0x800) ? 0x20000 : 0) | ((actor->flags & 0x1000) ? 0x400000 : 0) | 1 | 4 | 0x200000,
        ((actor->flags & 0x800) ? 0 : 0x20000) | ((actor->flags & 0x1000) ? 0 : 0x400000) | 0x600 | 0x10000 | 0x40000 | 0x80000);
    flags = actor->flags;
    if (flags & 0x800) {
        commands = func_151462C8(commands, &actor->lighting,
            actor->lightingMode, actor->lightingActor, actor->lightingSlot, view,
            &actor->position, (flags & 0x1000) ? 1 : 0,
            actor->extra);
    }
    gSPMatrix(commands++, &actor->matrices[D_800BE9C0],
        G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(commands++, actor->resourceNode->resource->data);
    return commands;
}

typedef struct {
    s16 values[9];
} ContactVertices;

typedef struct Motion15F680 {
    u8 pad00[16];
    f32 radius;
    f32 bounceScale;
    u8 pad18[8];
    f32 angles[3];
    u8 pad2C[12];
    f32 position[3], velocity[3], spin[3], gravity;
    u32 flags;
    u8 pad64[15];
    u8 floorCallback, type3Callback, wallCallback;
    u8 pad76[154];
    f32 height;
    ContactVertices vertices;
    u8 pad126[6];
    u8 surfaceFlags, surfaceType;
    u8 pad12E[6];
    f32 contact[3], speed, inverseSpeed;
    u8 hits, pad149, heading;
} Motion15F680;

typedef struct {
    s32 mode;
    u8 pad04[16];
    f32 position[3];
    u8 pad20[8];
    f32 scale;
    u8 pad2C[184];
    s16 width, height;
    u8 padE8[16];
    s32 flags;
    u8 padFC[80];
    f32 xzScale, yScale;
    u8 pad154[44];
    f32 floorHeight;
    u8 pad184[4];
    s32 field188;
    ContactVertices vertices;
    u8 pad19E[398];
} Probe15F680;

extern f32 D_800BE9A4, D_800A386C, D_800A3870;
extern s32 (*D_80089934[])(Motion15F680 *, f32, f32, f32, f32, ContactVertices *);
extern s32 (*D_80089970[])(Motion15F680 *, f32, f32, f32, f32);
extern s32 (*D_80089974[])(Motion15F680 *, Probe15F680 *, f32, f32, f32);
struct HeightResult71820;
struct ContextActor71820;
s32 func_15046C80(f32 *, u16, f32, struct HeightResult71820 *);
s32 func_15044380(f32, f32, f32, struct ContextActor71820 *, s32, s32);
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);

/* Integrate motion and let contact handlers cancel further processing. */
s32 func_15132DDC(Motion15F680 *actor) {
    f32 old[3];
    f32 query[3];
    f32 pad; /* Keep the probe at the retail stack offset. */
    Probe15F680 probe;
    f32 speed;

    if (actor->flags & 7) memcpy(old, actor->position, 12);
    if (actor->flags & 8) actor->velocity[1] += actor->gravity * D_800BE9A4;
    if (actor->flags & 0x20) {
        actor->position[0] += actor->velocity[0] * D_800BE9A4;
        actor->position[1] += actor->velocity[1] * D_800BE9A4;
        actor->position[2] += actor->velocity[2] * D_800BE9A4;
    }
    if (actor->flags & 0x40) {
        actor->angles[0] += actor->spin[0] * D_800BE9A4;
        actor->angles[1] += actor->spin[1] * D_800BE9A4;
        actor->angles[2] += actor->spin[2] * D_800BE9A4;
    }
    if (actor->flags & 7) {
        query[0] = actor->position[0];
        query[1] = old[1];
        query[2] = actor->position[2];
        if (func_15046C80(query, 0, actor->position[1] - actor->radius,
                          (struct HeightResult71820 *)&actor->height)) {
            if (actor->surfaceType == 1 || (actor->surfaceType == 2 && (actor->surfaceFlags & 1))) {
                actor->hits |= 1;
                if (actor->flags & 0x10) {
                    speed = sqrtf(actor->velocity[2] * actor->velocity[2] +
                                  (actor->velocity[1] * actor->velocity[1] +
                                   actor->velocity[0] * actor->velocity[0]));
                    if (speed > 1.0f) {
                        actor->hits |= 8;
                        actor->speed = speed;
                        actor->inverseSpeed = 1.0f / speed;
                    }
                }
                if (actor->floorCallback && !D_80089934[actor->floorCallback](
                        actor, old[0], old[1], old[2], actor->height, &actor->vertices)) return 0;
                if (actor->flags & 0x10) memcpy(actor->contact, actor->position, 12);
            }
            if (actor->surfaceType == 3) {
                actor->hits |= 2;
                if (actor->type3Callback && !D_80089970[actor->type3Callback](
                        actor, old[0], old[1], old[2], actor->height)) return 0;
            }
        }
        if (actor->flags & 4) {
            probe.mode = 4;
            probe.position[0] = actor->position[0];
            probe.position[1] = actor->position[1];
            probe.position[2] = actor->position[2];
            probe.field188 = 0;
            probe.vertices = actor->vertices;
            probe.scale = 1.0f;
            probe.xzScale = 1.0f;
            probe.width = actor->radius;
            probe.yScale = 1.0f;
            probe.height = actor->radius;
            probe.floorHeight = (actor->surfaceFlags & 2) ? actor->height : D_800A386C;
            probe.flags = 0;
            if (func_15044380(old[0], old[1], old[2], (struct ContextActor71820 *)&probe, 0, 0)) {
                actor->hits |= 4;
                if (actor->flags & 0x10) {
                    speed = sqrtf(actor->velocity[2] * actor->velocity[2] +
                                  (actor->velocity[1] * actor->velocity[1] +
                                   actor->velocity[0] * actor->velocity[0]));
                    if (speed > 1.0f) {
                        actor->hits |= 0x10;
                        actor->speed = speed;
                        actor->inverseSpeed = 1.0f / speed;
                        actor->heading = (s32)(func_150484A0(probe.position[0] - actor->position[0],
                                                              probe.position[2] - actor->position[2]) * D_800A3870);
                    }
                }
                if (actor->wallCallback && !D_80089974[actor->wallCallback](
                        actor, &probe, old[0], old[1], old[2])) return 0;
                if (actor->flags & 0x10) memcpy(actor->contact, actor->position, 12);
            }
        }
    }
    return 1;
}


typedef struct {
    u8 retained00[0x10];
    f32 displacementScale, field14;
    u8 retained18[8];
    f32 xRotation, yRotation, zRotation;
    f32 xScale, yScale, zScale;
    f32 xPosition, yPosition, zPosition;
    u8 retained44[12];
    f32 xAngularVelocity, yAngularVelocity, zAngularVelocity;
    u8 retained5C[4];
    u32 flags;
    u8 retained64[0xD0];
    f32 baseX, baseY, baseZ;
    u8 retained140[4];
    f32 field144;
    u8 pulseFlags, phase;
    s8 heading;
} ActorPulse151332DC;
extern f32 D_800BE9A4;
f32 func_151423D8(u8);

/* Advance the actor's pulse scale/offset and optional angular motion. */
s32 func_151332DC(u8 *actor) {
    ActorPulse151332DC *state = (ActorPulse151332DC *)actor;
    f32 wave;
    f32 plus;
    f32 minus;
    f32 quarter;
    f32 sample;
    f32 displacement;
    u8 phase;

    state->xScale = 1.0f;
    state->yScale = 1.0f;
    state->zScale = 1.0f;
    if (state->flags & 0x40) {
        state->xRotation += state->xAngularVelocity * D_800BE9A4;
        state->yRotation += state->yAngularVelocity * D_800BE9A4;
        state->zRotation += state->zAngularVelocity * D_800BE9A4;
    }
    phase = state->phase += (u32)(s32)(576.0f * state->field144) *
        (u32)D_800BE9E4;
    if (phase < 0x80) {
        sample = func_151423D8((u8)(phase - 0x40));
        wave = (1.0f - state->field14) * (1.0f - state->field144) * sample;
        if (state->pulseFlags & 8) {
            plus = 1.0f + wave;
            minus = 1.0f - wave;
            state->xScale *= plus;
            state->yScale *= minus;
            state->zScale *= plus;
            state->yPosition = state->baseY - wave * state->displacementScale;
        }
        if (state->pulseFlags & 0x10) {
            plus = 1.0f + wave;
            minus = 1.0f - wave;
            quarter = func_151423D8((u8)(state->heading - 0x40));
            sample = func_151423D8((u8)state->heading);
            state->xScale *= minus;
            state->yScale *= plus;
            state->zScale *= minus;
            displacement = wave * state->displacementScale;
            state->xPosition = state->baseX - displacement * sample;
            state->zPosition = state->baseZ + displacement * quarter;
        }
    } else {
        memcpy(&state->xPosition, &state->baseX, 12);
        state->phase = 0;
        state->pulseFlags &= ~0x18;
    }
    return 1;
}


s32 func_15133510(Mtx *output, u8 *source) {
    func_151424F4(output,
                  *(f32 *)(source + 0x18),
                  *(f32 *)(source + 0x1C),
                  *(f32 *)(source + 0x20),
                  *(f32 *)(source + 0x24),
                  *(f32 *)(source + 0x28),
                  *(f32 *)(source + 0x2C),
                  *(f32 *)(source + 0x30),
                  *(f32 *)(source + 0x34),
                  *(f32 *)(source + 0x38),
                  *(f32 *)(source + 0x3C),
                  *(f32 *)(source + 0x40));
    return 1;
}

/* Update linked event keys and dispatch the owner's optional callback. */
void func_15133588(u8 *owner, u8 *pair, u8 event) {
    u32 first;
    s32 selector = event;
    s32 index;
    LinkedEventCallback15F680 callback;

    if ((event == 0x1B) && (*(u16 *)(owner + 0x66) == 0x22)) {
        func_151B9660(owner);
    }
    if (selector == 0x2D) {
        const u32 *keys = (const u32 *)pair;
        first = keys[0];
        if (first == *(u32 *)(owner + 0x7C)) {
            *(u32 *)(owner + 0x7C) = keys[1];
            owner[0x80] = pair[9];
        } else if (keys[1] == *(u32 *)(owner + 0x7C)) {
            *(u32 *)(owner + 0x7C) = first;
            owner[0x80] = pair[8];
        }
    } else if (selector == 0) {
        first = *(u32 *)pair;
        if ((first == *(u32 *)(owner + 0x7C)) || (owner[0x80] == pair[4])) {
            *(u32 *)(owner + 0x7C) = 0;
            owner[0x80] = 0;
        }
    }
    index = (*(u32 *)(owner + 0x60) & 0x100) ? owner[0x68] : 0;
    callback = D_800899F8[index];
    if (callback != NULL) {
        callback(owner, pair, event);
    }
}

s32 func_151336A8(s32 index, ExtendedResourceNode15F680 *node, void *record) {
    s32 output0;
    s32 output1;

    (void)record;
    node->resource = func_1502B6BC(&output0, 0, &output1, 2, 9, D_800A3880[index]);
    if (node->resource == NULL) {
        return 0;
    }
    func_1510CE60(node->resource->data, 0, 1, 0x3E, &D_800DC640[index]);
    /* Retail passes the resource address through a 32-bit word. */
    func_15168E54(node->resource->data, (void *)(u32)node->resource);
    return 1;
}

s32 func_15133760(u8 *arg0, u8 *arg1) {
    func_15142838(
        (Mtx *)arg0,
        *(f32 *)(arg1 + 0x18),
        *(f32 *)(arg1 + 0x1C),
        *(f32 *)(arg1 + 0x20),
        *(f32 *)(arg1 + 0x24),
        *(f32 *)(arg1 + 0x28),
        *(f32 *)(arg1 + 0x38),
        *(f32 *)(arg1 + 0x3C),
        *(f32 *)(arg1 + 0x40)
    );
    return 1;
}

/* Integrate the vertical acceleration over the frame before updating velocity. */
s32 func_151337C0(Motion15F680 *actor) {
    actor->position[0] += actor->velocity[0] * D_800BE9A4;
    actor->position[1] += actor->velocity[1] * D_800BE9A4 +
                          actor->gravity * D_800BE9A4 * D_800BE9A4 * 0.5f;
    actor->position[2] += actor->velocity[2] * D_800BE9A4;
    actor->velocity[1] += actor->gravity * D_800BE9A4;
    actor->angles[0] += actor->spin[0] * D_800BE9A4;
    actor->angles[1] += actor->spin[1] * D_800BE9A4;
    actor->angles[2] += actor->spin[2] * D_800BE9A4;
    return 1;
}

/* Advance motion and dispatch eligible floor contacts with the pre-step position. */
s32 func_15133894(u8 *object) {
    typedef struct { f32 x, y, z; } Position;
    s8 result = 1;
    Position old;
    f32 query[3];
    Motion15F680 *actor = (Motion15F680 *)object;
    s32 contact;
    u8 *surface;

    old = *(Position *)actor->position;
    func_151337C0(actor);
    if ((actor->flags & 1) && actor->floorCallback && actor->position[1] < old.y) {
        query[0] = actor->position[0];
        query[1] = actor->radius + old.y;
        query[2] = actor->position[2];
        contact = func_15046C80(query, 0, actor->position[1] - actor->radius,
                          (struct HeightResult71820 *)&actor->height);
        if (contact) {
            surface = *(u8 **)(object + 0x130);
            /* Reuse the hit result as the suppression flag. Multiplying by
             * zero keeps it live through the surface load in IDO. */
            contact *= 0;
            if (surface && (surface[0x4F] & 0x60) == 0x40) {
                contact = 1;
            }
            if (!contact) {
                result = D_80089934[actor->floorCallback](
                    actor, old.x, old.y, old.z, actor->height, &actor->vertices);
            }
        }
    }
    return result;
}

s32 func_151339D4(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 scale;

    *(f32 *)(arg0 + 0x3C) = *(f32 *)(arg0 + 0x10) + arg4;
    scale = *(f32 *)(arg0 + 0x14);
    *(f32 *)(arg0 + 0x44) *= scale;
    *(f32 *)(arg0 + 0x48) *= -scale;
    *(f32 *)(arg0 + 0x4C) *= scale;
    *(f32 *)(arg0 + 0x50) *= scale;
    *(f32 *)(arg0 + 0x54) *= scale;
    *(f32 *)(arg0 + 0x58) *= scale;
    return 1;
}

s32 func_15133A50(u8 *record, s32 unused1, s32 unused2, s32 unused3, f32 offset) {
    *(f32 *) (record + 0x3C) = *(f32 *) (record + 0x10) + offset;
    *(f32 *) (record + 0x44) = 0.0f;
    *(f32 *) (record + 0x48) = 0.0f;
    *(f32 *) (record + 0x4C) = 0.0f;
    *(f32 *) (record + 0x50) = 0.0f;
    *(f32 *) (record + 0x54) = 0.0f;
    *(f32 *) (record + 0x58) = 0.0f;
    return 1;
}

typedef u8 TableBytes15F680[];

/* Copy the selected attached-actor matrix in the active representation. */
s32 func_15133A94(Mtx *output, u8 *actor) {
    MatrixWorkspace15F680 workspace;
    u8 *attached;
    u8 *matrices;

    attached = *(u8 **)(actor + 0x7C);
    if (attached == NULL || *(u32 *)attached == 0 || attached[4] == 0xFF ||
        actor[0x80] != attached[0x3B]) {
        return -1;
    }
    matrices = *(u8 **)(attached + 0x1D4);
    if (matrices == NULL) {
        return 0;
    }
    if ((attached[0x74] & 0xF) == 0xF) {
        return 0;
    }
    if (D_800C3E90 != 0) {
        memcpy(output, &(*(TableBytes15F680 *)matrices)[actor[0x170] << 6], 0x40);
    } else {
        memcpy(workspace.matrix, &(*(TableBytes15F680 *)matrices)[actor[0x170] << 6], 0x40);
        workspace.matrix[0][3] = 0.0f;
        workspace.matrix[1][3] = 0.0f;
        workspace.matrix[2][3] = 0.0f;
        workspace.matrix[3][3] = 1.0f;
        guMtxF2L(workspace.matrix, output);
    }
    return 1;
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Reflect vertical velocity on impact and stop motion below the bounce threshold. */
s32 func_15133B98(u8 *object, f32 x, f32 y, f32 z, f32 height, void *contact) {
    Motion15F680 *actor = (Motion15F680 *)object;
    f32 scale;

    actor->position[1] = actor->radius + height;
    scale = actor->bounceScale;
    actor->velocity[0] *= scale;
    actor->velocity[1] *= -scale;
    actor->velocity[2] *= scale;
    actor->spin[0] *= scale;
    actor->spin[1] *= scale;
    actor->spin[2] *= scale;
    if (fabsf(actor->velocity[1]) < 4.0f) {
        actor->flags &= ~0x69;
        actor->velocity[0] = 0.0f;
        actor->velocity[1] = 0.0f;
        actor->velocity[2] = 0.0f;
        actor->spin[0] = 0.0f;
        actor->spin[1] = 0.0f;
        actor->spin[2] = 0.0f;
        actor->gravity = 0.0f;
    }
    return 1;
}

s32 func_150ADA20(void);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Apply the bounce response, then sometimes play a positional impact sound. */
s32 func_15133C58(u8 *actor, f32 x, f32 y, f32 z, f32 height, void *contact) {
    func_15133B98(actor, x, y, z, height, contact);
    if (func_150ADA20() & 1) {
        func_10010F88((u32)func_150ADA20() % 9 + 0x2DE,
                     0x2EE0, 0, 0, 0, (s32)x, (s32)y, (s32)z, 500, 1000);
    }
    return 1;
}

/* Apply the bounce response and choose one of ten impact sounds on odd draws. */
s32 func_15133D20(Motion15F680 *actor, f32 x, f32 y, f32 z, f32 height, ContactVertices *contact) {
    func_15133B98((u8 *)actor, x, y, z, height, contact);
    if (func_150ADA20() & 1) {
        func_10010F88((u32)func_150ADA20() % 10 + 440,
                     24000, 0, 0, 0, (s32)x, (s32)y, (s32)z, 500, 1000);
    }
    return 1;
}

void func_15133DE8(u8 *arg0, u8 *arg1, u8 arg2) {
    u32 id;

    if (arg2 == 0) {
        id = *(u32 *)arg1;
        if ((id == *(u32 *)(arg0 + 0x7C)) ||
            (*(arg1 + 4) == *(arg0 + 0x80))) {
            func_1516972C(arg0);
        }
    }
}

void func_15133E3C(s32 arg0, u8 arg1) {
    TwoWord15F680 tmp = *(TwoWord15F680 *)D_800A3860;

    func_15169260(&tmp, 2, arg0, arg1);
}

Gfx *func_15133E84(Gfx *arg0, u8 *arg1, s32 arg2) {
    return func_15133EEC(arg0, *(u16 *)(arg1 + 0x170), *(u8 *)(arg1 + 0x172), *(s32 *)(arg1 + 0x174));
}

Gfx *func_15133EB8(Gfx *arg0, u8 *arg1, s32 arg2) {
    return func_15133EEC(arg0, *(u16 *)(arg1 + 0x174), *(u8 *)(arg1 + 0x176), *(s32 *)(arg1 + 0x178));
}

/* Load a texture resource and append its one or two segment bindings. */
Gfx *func_15133EEC(Gfx *cursor, u16 index, u8 segment, s32 priority) {
    s32 resource;
    u8 segments;
    u8 layout;
    u32 address;
    s32 extent;

    resource = *D_80090B60[index].resource;
    segments = D_80090B60[index].segments;
    layout = D_80090B60[index].layout;
    address = func_1510D0EC(resource, &extent, priority, 0);
    gSPSegment(cursor++, segment, address);
    if (segments == 2) {
        gSPSegment(cursor++, segment + 1,
                   address + extent - (layout == 1 ? 0x200 : 0x20));
    }
    return cursor;
}

/* Slot 2 of D_800899A4. Each texture binding can advance the display list
 * by one or two commands. Recheck the descriptor count after each call. */
Gfx *func_15133FD8(Gfx *cursor, u8 *actor, s32 unused) {
    u8 *entries = actor + 0x170;
    s32 index;
    Gfx *next;

    index = 0;
    while (index < entries[0]) {
        next = func_15133EEC(cursor, *(u16 *)(4 + entries + index * 8),
                             entries[index * 8 + 6],
                             *(s32 *)(entries + index * 8 + 8));
        index = (u8)(index + 1);
        cursor = next;
    }
    return cursor;
}
