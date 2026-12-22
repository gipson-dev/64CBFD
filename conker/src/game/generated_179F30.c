#include <ultra64.h>
#include <string.h>
#include "structs.h"
typedef struct { f32 x, y, z; } GameEffectVector;
extern GameEffectVector D_800A5970, D_800A597C;
extern GameEffectVector D_800A5958, D_800A5964;
extern u8 D_800BE616;
extern f32 D_800A5E58;
void *func_15160CDC(u8 *, u8, GameEffectVector *, GameEffectVector *, f32,
                   u8, s16, s32, s32, s32, s32, u8, u8, u8, u8, s32);
extern GameEffectVector D_800A58AC, D_800A58B8, D_800A58C4;
extern f32 D_800A5E04;
extern u8 D_800BE9B4;

extern void (*D_8008AB58[])();
extern s16 *D_8008ABE8[];
void func_1516972C();

s32 func_151ACA60(u8 *, f32, s32);
extern u8 *D_800D2E4C;
u8 *func_15083568(u8 *, s32, f32, s32);
extern s32 D_800BE9F0;

/* Non-matching placeholders for the text-only asm slice asm/179F30.s. */

void func_1500EE18();

void func_1514F194(u8 *);
void func_1514DCAC();
void func_1515F10C(void *);
s32 func_1514E920();
s32 func_1514E89C();
void *func_15158BD0(u8 *, u8, s32);
void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_1514EC1C(s32 arg0, s32 arg1, s16 arg2);
s32 func_1515BE50(void *arg0, s32 arg1, u8 arg2, s32 arg3);
struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);
void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);
extern u8 D_800A5920[];
extern u8 D_800A5988[];
extern u8 D_800A58A0[];
extern f32 D_800A5E5C;

typedef struct {
    u8 *object;
    u8 unique_id;
    u8 pad5;
    u16 size;
} GameObjectRequest;

typedef struct {
    s32 unk0;
    f32 unk4;
    u8 *object;
    u8 unique_id;
    u8 padD[3];
    f32 parameter;
    s16 count;
    s16 size;
    u8 mode;
    u8 pad19[3];
} GameObjectSpawnRequest;

typedef struct GameListNode {
    u8 pad0[0x10];
    s32 unk10;
    struct GameListNode *next;
    struct GameListNode *prev;
    s16 unk1C;
} GameListNode;

typedef struct {
    u8 pad0[9];
    u8 enabled;
} GameObjectState;

typedef struct {
    u8 pad0[0x14];
    GameObjectState *state;
} GameObjectWithState;

typedef struct {
    u8 *owner;
    u8 unique_id;
    u8 pad5[3];
    f32 parameter;
} GameObjectOwnerPayload;

/* Classify owner and level action routes; leave unselected outputs untouched. */
u8 func_1514CA80(u8 *owner, s32 *first, s32 *second, s32 *third) {
    u8 flags = 0;

    switch (owner[4]) {
        case 94:
            *third = 25;
            flags = 4;
            break;
        case 154:
            *third = 24;
            flags = 4;
            break;
        case 16:
        case 46:
            *third = 23;
            flags = 4;
            break;
        case 127:
            *third = 22;
            flags = 4;
            break;
        case 153:
            *third = 21;
            flags = 4;
            break;
        case 137:
        case 186:
            *third = 20;
            flags = 4;
            break;
        case 173:
            *third = 17;
            flags = 4;
            break;
        case 134:
            *third = 18;
            flags = 4;
            break;
        case 82:
            *third = 19;
            flags = 4;
            break;
        case 95:
            *third = 27;
            flags = 4;
            break;
        case 107:
            *third = 16;
            flags = 4;
            break;
        case 148:
            *third = 14;
            flags = 4;
            break;
        case 37:
            *third = 26;
            flags = 4;
            break;
        case 146:
            *third = 15;
            flags = 4;
            break;
        case 159:
        case 160:
            *third = 13;
            flags = 4;
            break;
        case 147:
            *third = 12;
            flags = 4;
            break;
        case 141:
            *third = 11;
            flags = 4;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 150:
            *third = 0;
            flags = 4;
            break;
        case 8:
            *third = 2;
            flags = 4;
            break;
        case 10:
            *third = 3;
            flags = 4;
            break;
        case 41:
        case 42:
            *third = 4;
            flags = 4;
            break;
        case 83:
            *third = 5;
            flags = 4;
            break;
        case 119:
            *third = 6;
            flags = 4;
            break;
        case 71:
            *third = 7;
            flags = 4;
            break;
        case 40:
            *third = 8;
            flags = 4;
            break;
        case 123:
            *third = 9;
            flags = 4;
            break;
        case 18:
            *third = 10;
            flags = 4;
            break;
    }
    switch (D_800BE9F0) {
        case 43:
            *second = 21;
            flags |= 2;
            if (owner[4] == 156 || owner[4] == 157) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 29:
            *second = 20;
            flags |= 2;
            if (owner[0x3B] == 9) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 0:
            *second = 16;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 44:
            *second = 17;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 35:
            *second = 15;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 47:
            *second = 18;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 53:
            *second = 19;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 40:
            *second = 14;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 27:
            *second = 10;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 30:
            *second = 11;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 38:
            *second = 12;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 28:
            *second = 13;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 14:
            *second = 7;
            flags |= 2;
            switch (owner[0x3B]) {
                case 8:
                    *first = 0;
                    flags |= 1;
                    break;
                case 1:
                    *first = 1;
                    flags |= 1;
                    break;
            }
            break;
        case 4:
            *second = 6;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 7:
            *second = 5;
            flags |= 2;
            if (owner[0x3B] == 16) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 12:
            *second = 3;
            flags |= 2;
            break;
        case 2:
            *second = 0;
            flags |= 2;
            switch (owner[0x3B]) {
                case 9:
                    *first = 0;
                    flags |= 1;
                    break;
                case 7:
                    *first = 1;
                    flags |= 1;
                    break;
                case 14:
                case 15:
                case 23:
                case 25:
                    *first = 2;
                    flags |= 1;
                    break;
                case 13:
                    *first = 3;
                    flags |= 1;
                    break;
            }
            break;
        case 10:
            *second = 1;
            flags |= 2;
            switch (owner[0x3B]) {
                case 6:
                    *first = 0;
                    flags |= 1;
                    break;
                case 7:
                    *first = 1;
                    flags |= 1;
                    break;
                case 8:
                    *first = 2;
                    flags |= 1;
                    break;
                case 9:
                    *first = 3;
                    flags |= 1;
                    break;
                case 10:
                    *first = 4;
                    flags |= 1;
                    break;
                case 11:
                    *first = 5;
                    flags |= 1;
                    break;
                case 12:
                    *first = 6;
                    flags |= 1;
                    break;
                case 13:
                    *first = 7;
                    flags |= 1;
                    break;
                case 15:
                    *first = 8;
                    flags |= 1;
                    break;
            }
            break;
        case 6:
            *second = 2;
            flags |= 2;
            break;
        case 16:
            *second = 4;
            flags |= 2;
            if (owner[0x3B] == 6) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 20:
            *second = 8;
            flags |= 2;
            if (owner[0x3B] == 16) {
                *first = 0;
                flags |= 1;
            }
            break;
        case 23:
            *second = 9;
            flags |= 2;
            if (owner[0x3B] == 1) {
                *first = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}


extern u8 D_800CC2D0[];
extern void (*D_8008AACC)(u8 *);
extern void (*D_8008AA70[])(u8 *);
extern u8 *D_8008AB90[];
extern u8 D_800A5EC0[], D_800A5ED8[];
void *func_15155FD4(s32);
void func_15155780(s32, u8);

/* Remove prior effects, classify the owner and run its selected action callbacks. */
s32 func_1514D15C(u8 *owner) {
    s32 first = -1;
    s32 second = -1;
    s32 third = -1;
    u8 flags;
    s32 index = (s32)((u32)owner - (u32)D_800CC2D0);
    void *effect;
    u8 selector;
    void (*callback)(u8 *);

    if (*(void **)(owner + 0x2F4) != 0) return 0;
    index /= 0x32C;
    do {
        effect = func_15155FD4(index);
        if (effect != 0) func_1516972C(effect);
    } while (effect != 0);
    if (index == 0 && D_800BE616 == 0) func_15155780(index, 0xFF);
    D_8008AACC(owner);
    flags = func_1514CA80(owner, &first, &second, &third);
    if (flags == 0) return 0;
    if (flags & 4) {
        selector = D_800A5ED8[third];
        if (selector != 0) D_8008AA70[selector](owner);
    }
    if (flags & 2) {
        selector = D_800A5EC0[second];
        if (selector != 0) D_8008AA70[selector](owner);
    }
    if ((flags & 2) && (flags & 1)) {
        callback = D_8008AA70[D_8008AB90[second][first]];
        if (callback != 0) callback(owner);
    }
    return 1;
}


/* Run each list node's optional payload callback, then remove the node. */
s32 func_1514D310(u8 *owner) {
    GameListNode *next;
    GameListNode *node = *(GameListNode **)(owner + 0x2F4);
    s16 callback;

    while (node != NULL) {
        next = node->next;
        callback = D_8008ABE8[node->unk1C][1];
        if (callback != -1) {
            D_8008AB58[callback](node->unk10);
        }
        func_1516972C(node);
        node = next;
    }
    return 1;
}

typedef s32 (*GamePayloadCallback179F30)(s32, s32, s32);
extern GamePayloadCallback179F30 D_8008AB64[];
s32 func_1514D4B8(s16, s16);

/* Dispatch matching nodes and return the last invoked callback's boolean result. */
s32 func_1514D3B0(u8 *owner, s16 root, s32 first, s32 second) {
    GameListNode *node = *(GameListNode **)(owner + 0x2F4);
    s32 result = 0;
    s16 callback;

    while (node != NULL) {
        if (node->unk1C == root ||
            func_1514D4B8(D_8008ABE8[root][2], node->unk1C)) {
            callback = D_8008ABE8[node->unk1C][0];
            if ((u32)-1 != (u32)callback) {
                if (D_8008AB64[callback](node->unk10, first, second)) {
                    result = 1;
                } else {
                    result = 0;
                }
            }
        }
        node = node->next;
    }
    return result;
}

/* Search both ordered node links for the requested signed identifier. */
s32 func_1514D4B8(s16 index, s16 wanted) {
    if (index == -1) return 0;
    if (index == wanted) return 1;
    if (func_1514D4B8(D_8008ABE8[index][3], wanted)) return 1;
    if (func_1514D4B8(D_8008ABE8[index][2], wanted)) return 1;
    return 0;
}

typedef struct {
    f32 first[3];
    f32 second[3];
    u8 attributes[12];
} Type46DistancePayload;

typedef struct {
    u8 header[0x10];
    s32 active;
    s32 state;
    Type46DistancePayload payload;
    u8 pad3C[0x84];
    f32 distance;
    u32 tail;
} Type46DistanceRecord;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
f32 func_15143E64(f32 *);

typedef struct {
    u8 *owner;
    u8 unique_id;
    u8 command;
    u8 pad6[2];
    f32 zero;
    f32 lower;
    f32 upper;
} OwnerEffectPayload;
typedef struct {
    f32 first[3];
    f32 second[3];
    u8 enabled;
    u8 pad19[3];
    f32 scale;
    u8 mode;
    u8 tail[3];
} OwnerEffectDescriptor;
extern f32 D_800A5DE4, D_800A5DE8, D_800A5DEC, D_800A5DF0;
Type46DistanceRecord *func_150C5370(const Type46DistancePayload *, u32);
s32 func_1514EC1C(s32, s32, s16);

/* Create a type-0x46 effect, copy captured owner data and submit command 0x15. */
void func_1514D564(u8 *owner) {
    OwnerEffectDescriptor descriptor;
    Type46DistanceRecord *record;
    OwnerEffectPayload payload;

    payload.owner = owner;
    payload.unique_id = owner[0x3B];
    payload.command = 6;
    payload.zero = 0.0f;
    payload.lower = -180.0f;
    payload.upper = 77.0f;
    descriptor.enabled = 1;
    descriptor.first[0] = D_800A5DE4;
    descriptor.first[1] = D_800A5DE8;
    descriptor.first[2] = D_800A5DEC;
    descriptor.second[0] = *(f32 *)(owner + 0x14);
    descriptor.second[1] = *(f32 *)(owner + 0x18);
    descriptor.second[2] = *(f32 *)(owner + 0x1C);
    descriptor.scale = D_800A5DF0;
    descriptor.mode = 1;
    record = func_150C5370((const Type46DistancePayload *)&descriptor, 0x14);
    if (record != NULL) {
        memcpy((u8 *)record + 0xC8, &payload, 0x14);
        func_1514EC1C((s32)record, (s32)owner, 0x15);
    }
}

typedef struct { f32 v[6]; u8 *owner; u8 kind, identity; s8 mode; u8 pad; } PacketRuntime1514;
typedef struct {
    u8 type, pad01; s16 flags02, flags04; u8 pad06[2];
    u32 zero08, zero0c; u8 color[4], pad14[8]; f32 vector[6];
    u8 pad34[12]; u32 flags40; u8 pad44, strength, pad46[18];
} PacketDescriptor1514;
typedef struct {
    f32 size[4], zero10, zero14, half18, half1c, scalar20;
    u8 pad24[36]; f32 one48; u8 pad4c[8], tail[4], pad58[4];
} PacketSource1514;
typedef struct { PacketRuntime1514 runtime; PacketDescriptor1514 desc; PacketSource1514 source; } Packet1514;
extern f32 D_800A5E08, D_800A5E0C, D_800A5E10, D_800A5E14;
u8 *func_15189FF0(u8 *, u8 *, const void *, u8, u8, u8, u8);
extern f32 D_800A5DF4, D_800A5DF8, D_800A5DFC, D_800A5E00;

/* Create two owner packets, attach keys 9/10, then spawn the final kind-5 effect. */
void func_1514D64C(u8 *owner) {
    u8 *effect;
    f32 value;
    PacketSource1514 source;
    PacketDescriptor1514 desc;
    PacketRuntime1514 runtime;

    desc.type = 3; desc.zero08 = 0; desc.zero0c = 0;
    desc.flags40 = 0x12012; desc.flags04 = 0; desc.strength = 255;
    desc.color[0] = 255; desc.color[1] = 0; desc.color[2] = 0; desc.color[3] = 255;
    desc.flags02 = 0x401;
    desc.vector[0] = 0.0f; desc.vector[1] = 0.0f; desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f; desc.vector[4] = 0.0f; desc.vector[5] = 0.0f;
    value = 28.0f; source.size[0] = value; source.size[1] = value;
    source.zero10 = 0.5f; source.zero14 = 0.5f;
    source.size[2] = 4.0f; source.size[3] = 17.0f;
    source.half18 = 0.75f; source.half1c = 0.25f; source.scalar20 = D_800A5DF4;
    runtime.identity = owner[0x3B];
    runtime.owner = owner;
    runtime.v[0] = 0.0f; runtime.v[1] = 0.0f;
    runtime.v[3] = 0.0f; runtime.v[4] = 0.0f;
    runtime.kind = 43;
    source.tail[0] = 0; source.tail[1] = 0; source.tail[2] = 0; source.tail[3] = 0;
    runtime.mode = 1;
    runtime.v[2] = 25.0f; runtime.v[5] = 75.0f; source.one48 = 1.0f;
    effect = func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0);
    func_1514EC1C((s32)effect, (s32)owner, 9);

    desc.type = 3; desc.zero08 = 0; desc.zero0c = 0;
    desc.flags40 = 0x12012; desc.flags04 = 0; desc.strength = 255;
    desc.color[0] = 255; desc.color[1] = 0; desc.color[2] = 0; desc.color[3] = 255;
    desc.flags02 = 0x401;
    value = 30.0f; source.size[0] = value; source.size[1] = value;
    source.size[2] = 10.0f;
    source.zero10 = D_800A5DF8; source.zero14 = D_800A5DF8;
    desc.vector[0] = 0.0f; desc.vector[1] = 0.0f; desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f; desc.vector[4] = 0.0f; desc.vector[5] = 0.0f;
    source.half18 = D_800A5DFC; source.half1c = D_800A5DFC;
    source.size[3] = 16.0f; source.scalar20 = D_800A5E00;
    runtime.identity = owner[0x3B];
    runtime.owner = owner; runtime.kind = 5;
    source.tail[0] = 0; source.tail[1] = 0; source.tail[2] = 0; source.tail[3] = 0;
    runtime.mode = 0;
    runtime.v[1] = 10.0f; runtime.v[0] = 0.0f; runtime.v[3] = 0.0f;
    runtime.v[2] = -70.0f; runtime.v[4] = 20.0f; runtime.v[5] = -140.0f;
    source.one48 = 1.0f;
    effect = func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0);
    func_1514EC1C((s32)effect, (s32)owner, 10);
    func_15160A58(owner, 5, runtime.v, 2, 300, 40, 255, 0, 0, 255, 0, 1, 0, 0, 255, 1);
}


void func_1514D96C(s32 arg0) {
}

void func_1514D978(u8 *arg0) {
    s32 payload[8];
    u8 *result;

    payload[0] = 0;
    payload[1] = 0;
    payload[2] = 0;
    payload[3] = 0;
    *(f32 *)&payload[4] = 12.0f;
    payload[5] = 0;
    payload[6] = 0;
    payload[7] = 0;

    result = (u8 *)func_15158BD0(arg0, 1, sizeof(payload));
    if (result != NULL) {
        memcpy(result + 0x58, payload, sizeof(payload));
        func_1514EC1C((s32)result, (s32)arg0, 0x13);
    }
}

void func_1514D9F4(u8 *arg0) {
    u8 *temp;

    func_1514D978(arg0);
    temp = (u8 *) func_151ACA60(arg0, 20.0f, 0);
    func_1514EC1C(temp, arg0, 0x14);
}

void func_1514DA38(u8 *arg0) {
    u8 *result;
    s32 payload[7];

    payload[5] = 0;
    payload[6] = 0;
    payload[0] = 0;
    payload[1] = 0;
    payload[2] = 0;
    payload[3] = 0;
    result = (u8 *) func_15158BD0(arg0, 1, sizeof(payload));
    if (result != 0) {
        memcpy(result + 0x58, payload, sizeof(payload));
        func_1514EC1C((s32) result, (s32) arg0, 0x13);
    }
}

void func_1514DAA4(u8 *arg0) {
    u8 *result;
    s32 payload[2];

    *(u32 *) (arg0 + 0x94) |= 2;
    payload[0] = 0;
    payload[1] = 0;
    result = (u8 *) func_15158BD0(arg0, 1, sizeof(payload));
    if (result != NULL) {
        memcpy(result + 0x58, payload, sizeof(payload));
        func_1514EC1C((s32) result, (s32) arg0, 0x13);
    }
}

void func_1514DB18(u8 *arg0) {
    u8 *temp_v0 = (u8 *) func_15158BD0(arg0, 1, 0);

    if (temp_v0 != 0) {
        func_1514EC1C(temp_v0, arg0, 0x13);
    }
}

void func_1514DB58(s32 arg0) {
}

void func_1514DB64(u8 *arg0) {
    if (D_800BE9F0 == 0x14) {
        func_151B2060(arg0);
    }
}

void func_1514DB98(u8 *arg0) {
    func_1514F194(arg0);
}

/* Note 530: fixed resource-constructor call and complete argument schedule. */
s32 func_1514DBB8(s32 arg0) {
    return (s32)func_15160A58(
        (u8 *)arg0, 2, D_800A58A0, 2,
        0x12C, 0x28, 0xFF, 0xFF,
        0xFF, 0xFF, 0, -1,
        0, 0, 0xFF, 1);
}

void func_1514DC38(s32 arg0) {
    func_1500EE18(arg0, 0xFF, 1);
}

s32 func_1514DC5C(s32 arg0) {
    func_151D0F60(arg0, 0, 0xFF, 1);
}

void func_1514DC84(u8 *arg0) {
    *(u32 *)(arg0 + 0x94) |= 2;
}

void func_1514DC98(u8 *arg0) {
    *(u32 *)(arg0 + 0x94) |= 0x710;
}

void func_1514DCAC(arg0)
u8 *arg0;
{
    *(s32 *) (arg0 + 0x9C) = 0x6000;
    func_15083568(arg0, 0x23, 1.0f, 0);
    func_15083568(arg0, 0x44, 1.0f, 0);
}

void func_1514DCF4(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x31C);

    if (temp_v0 != 0) {
        *(temp_v0 + 0x94) = 1;
    }
    func_15083568(arg0, 0x17, 1.0f, 0);
}

void func_1514DD2C(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DD4C(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DD6C(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DD8C(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DDAC(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DDCC(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DDEC(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DE0C(u8 *arg0) {
    func_1514DCAC(arg0);
}

void func_1514DE2C(s32 arg0) {
}

void func_1514DE38(s32 arg0) {
}

void func_1514DE44(s32 arg0) {
}

void func_1514DE50(u8 *arg0) {
    if (*(D_800D2E4C + 0x11) & 8) {
        func_1514DCAC(arg0);
    }
}

void func_1514DE88(s32 arg0) {
}

/* Spawn the owner's paired effects, then link the final record under key 0x19. */
void func_1514DE94(u8 *owner) {
    u8 *effect;
    struct225 *created;

    func_15160CDC(owner, 12, &D_800A58AC, &D_800A58B8, D_800A5E04,
                  2, 300, 255, 255, 255, 255, 0, 1, 1, 255, 1);
    effect = func_15083568(owner, 60, 1.0f, 0);
    if (D_800BE9B4 == 0) {
        *(s32 *)(effect + 0x38) = 2400;
    }
    created = func_15160A58(owner, 0, &D_800A58C4, 2, 300, 11,
                          255, 255, 255, 2, 0, -1, 0, 0, 255, 1);
    func_1514EC1C((s32)created, (s32)owner, 0x19);
}

void func_1514DFD0(u8 *arg0) {
    s32 ret = func_15083FB0(9);

    *(arg0 + 0x65) = ret + 1;
    *(arg0 + 0x101) |= 0x34;
}





/* Construct the fixed packet and attach it to the owning object. */
void func_1514E00C(u8 *owner) {
    PacketSource1514 source; PacketDescriptor1514 desc; PacketRuntime1514 runtime;
    desc.type = 3; desc.zero08 = 0; desc.zero0c = 0;
    desc.flags40 = 0x12002; desc.flags04 = 0; desc.strength = 255;
    desc.color[0] = 255; desc.color[1] = 0x8E; desc.color[2] = 0x19; desc.color[3] = 255;
    desc.flags02 = 0x401;
    desc.vector[0] = 0.0f; desc.vector[1] = 0.0f; desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f; desc.vector[4] = 0.0f; desc.vector[5] = 0.0f;
    source.size[0] = 20.0f; source.size[1] = 20.0f;
    source.size[2] = 20.0f; source.size[3] = 20.0f;
    source.zero10 = 0.0f; source.zero14 = 0.0f;
    source.half18 = 0.5f; source.half1c = 0.5f; source.scalar20 = D_800A5E08;
    runtime.identity = owner[0x3B];
    runtime.v[0] = 35.0f; runtime.v[1] = 27.0f; runtime.v[2] = 59.0f;
    runtime.v[3] = 35.0f; runtime.v[4] = 27.0f; runtime.v[5] = D_800A5E0C;
    runtime.owner = owner; runtime.kind = 6;
    source.one48 = 1.0f;
    source.tail[3] = 0; source.tail[2] = 0; source.tail[1] = 0; source.tail[0] = 0;
    runtime.mode = -1;
    func_1514EC1C((s32)func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0), (s32)owner, 6);
    func_151D74B0(owner, 5, -1, 255, 1);
}


/* Construct the fixed packet and attach it to the owning object. */
void func_1514E194(u8 *owner) {
    PacketSource1514 source; PacketDescriptor1514 desc; PacketRuntime1514 runtime;
    desc.type = 3; desc.zero08 = 0; desc.zero0c = 0;
    desc.flags40 = 0x12002; desc.flags04 = 0; desc.strength = 255;
    desc.color[0] = 255; desc.color[1] = 0x8E; desc.color[2] = 0x19; desc.color[3] = 255;
    desc.flags02 = 0x401;
    desc.vector[0] = 0.0f; desc.vector[1] = 0.0f; desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f; desc.vector[4] = 0.0f; desc.vector[5] = 0.0f;
    source.size[0] = 16.0f; source.size[1] = 16.0f;
    source.size[2] = 16.0f; source.size[3] = 16.0f;
    source.zero10 = 0.0f; source.zero14 = 0.0f;
    source.half18 = 0.5f; source.half1c = 0.5f; source.scalar20 = D_800A5E10;
    runtime.identity = owner[0x3B];
    runtime.v[0] = 35.0f; runtime.v[1] = 27.0f; runtime.v[2] = 59.0f;
    runtime.v[3] = 35.0f; runtime.v[4] = 27.0f; runtime.v[5] = D_800A5E14;
    runtime.owner = owner; runtime.kind = 6;
    source.one48 = 1.0f;
    source.tail[3] = 0; source.tail[2] = 0; source.tail[1] = 0; source.tail[0] = 0;
    runtime.mode = -1;
    func_1514EC1C((s32)func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0), (s32)owner, 6);
    func_151D74B0(owner, 5, -1, 255, 1);
}

extern f32 D_800A5E18, D_800A5E1C;

/* Construct the owner packet, attach key 7, then submit a separate kind-12 vector. */
void func_1514E31C(u8 *owner) {
    PacketSource1514 source;
    PacketDescriptor1514 desc;
    PacketRuntime1514 runtime;
    GameEffectVector finalVector;
    u8 *effect;

    desc.type = 3; desc.zero08 = 0; desc.zero0c = 0;
    desc.flags40 = 0x2012; desc.flags04 = 0; desc.strength = 255;
    desc.color[0] = 255; desc.color[1] = 230; desc.color[2] = 0; desc.color[3] = 255;
    desc.flags02 = 0x401;
    desc.vector[0] = 0.0f; desc.vector[1] = 0.0f; desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f; desc.vector[4] = 0.0f; desc.vector[5] = 0.0f;
    source.size[0] = 45.0f; source.size[3] = 45.0f;
    source.zero10 = 0.5f; source.zero14 = 0.5f; source.half1c = 0.0f;
    source.size[1] = 55.0f; source.size[2] = 25.0f;
    source.half18 = D_800A5E18; source.scalar20 = D_800A5E1C;
    runtime.identity = owner[0x3B];
    runtime.v[0] = 0.0f; runtime.v[1] = 0.0f;
    runtime.v[3] = 0.0f; runtime.v[4] = 0.0f;
    runtime.owner = owner;
    runtime.kind = 12;
    source.tail[0] = 0; source.tail[1] = 0; source.tail[2] = 0; source.tail[3] = 0;
    runtime.mode = 2;
    runtime.v[2] = 100.0f; runtime.v[5] = 600.0f;
    source.one48 = 1.0f;
    effect = func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 3, 0, 0);
    func_1514EC1C((s32)effect, (s32)owner, 7);
    finalVector.x = 0.0f; finalVector.y = 0.0f; finalVector.z = 150.0f;
    func_15160A58(owner, 12, &finalVector, 2, 300, 40, 255, 181, 0, 255, 0, 2, 0, 0, 255, 1);
}


extern u8 D_800A58D0[];
extern u8 D_800A58E4[];
extern u8 D_800A58F8[];
extern u8 D_800A590C[];
s32 func_1518D1C0(void *, s16, s16, u8, u8, u8, void *);
s32 func_1515D5F8(s32, s32, s32, s32, u8, u8, u8, u8, s32, s32);

/* Create the character effect and attach its owner-address companion. */
void func_1514E508(u8 *owner) {
    s32 result;
    s32 address;

    result = func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, D_800A58D0);
    func_1514EC1C(result, (s32)owner, 0xD);
    address = (s32)(owner + 0x14);
    result = func_1515D5F8(-0x8000, address >> 16, address & 0xFFFF,
                          5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
    func_1514EC1C(result, (s32)owner, 0x18);
}

/* Create the character effect and attach its owner-address companion. */
void func_1514E5B8(u8 *owner) {
    s32 result;
    s32 address;

    result = func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, D_800A58E4);
    func_1514EC1C(result, (s32)owner, 0xD);
    address = (s32)(owner + 0x14);
    result = func_1515D5F8(-0x8000, address >> 16, address & 0xFFFF,
                          5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
    func_1514EC1C(result, (s32)owner, 0x18);
}

/* Create the character effect and attach its owner-address companion. */
void func_1514E668(u8 *owner) {
    s32 result;
    s32 address;

    result = func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, D_800A58F8);
    func_1514EC1C(result, (s32)owner, 0xD);
    address = (s32)(owner + 0x14);
    result = func_1515D5F8(-0x8000, address >> 16, address & 0xFFFF,
                          5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
    func_1514EC1C(result, (s32)owner, 0x18);
}

/* Create the character effect and attach its owner-address companion. */
void func_1514E718(u8 *owner) {
    s32 result;
    s32 address;

    result = func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, D_800A590C);
    func_1514EC1C(result, (s32)owner, 0xE);
    address = (s32)(owner + 0x14);
    result = func_1515D5F8(-0x8000, address >> 16, address & 0xFFFF,
                          5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
    func_1514EC1C(result, (s32)owner, 0x18);
}

void func_1514E7C8(s32 arg0) {
    s32 temp_v0 = func_1518D1C0((void *)arg0, 7, 0, 1, 0xFF, 1, D_800A5920);

    func_1514EC1C(temp_v0, arg0, 0xF);
}

void func_1514E824(s32 arg0) {
}

void func_1514E830(u8 *arg0) {
    func_1516972C(arg0);
}

s32 func_1514E850(s32 arg0) {
    func_1518E308(arg0);
    func_1516972C(arg0);
}

void func_1514E87C(u8 *arg0) {
    func_1515F10C(arg0);
}

s32 func_1514E89C(arg0, arg1, arg2)
u8 *arg0;
s32 arg1;
u8 arg2;
{
    switch (arg1) {
        case 0:
            if ((*(s32 *) (arg0 + 0x10) & 1) != 0) {
                *(s32 *) (arg0 + 0x10) &= ~1;
            } else {
                *(s32 *) (arg0 + 0x10) |= 1;
            }
            break;
        case 2:
            *(s32 *) (arg0 + 0x10) &= ~1;
            break;
        case 1:
            *(s32 *) (arg0 + 0x10) |= 1;
            break;
        default:
            return 0;
    }
    return 1;
}

/* Toggle, enable, or disable an owner and clear its attached enable byte. */
s32 func_1514E920(u8 *owner, s32 mode, s32 context) {
    u8 *extension;
    u8 *attached;

    extension = owner + 0x110;
    switch (mode) {
        case 0:
            if ((*(s32 *)(owner + 0x10) & 1) != 0) {
                *(s32 *)(owner + 0x10) &= ~1;
                attached = *(u8 **)(extension + 0x44);
                if (attached != NULL) {
                    attached[0x30] = 0;
                }
            } else {
                *(s32 *)(owner + 0x10) |= 1;
            }
            break;
        case 2:
            *(s32 *)(owner + 0x10) &= ~1;
            attached = *(u8 **)(extension + 0x44);
            if (attached != NULL) {
                attached[0x30] = 0;
            }
            break;
        case 1:
            *(s32 *)(owner + 0x10) |= 1;
            break;
        default:
            return func_1514E89C(owner, mode, context);
    }
    return 1;
}

/* Forward the complete operation callback context to the enable gate. */
void func_1514E9DC(u8 *owner, s32 mode, s32 context) {
    func_1514E920(owner, mode, context);
}

void func_1514E9FC(u8 *arg0, s32 arg1, s32 arg2) {
    func_1514E89C(arg0, arg1, arg2);
}

void func_1518E37C(u8 *owner, u8 value);

/* Dispatch owner mode changes and delegate other modes to the enable gate. */
s32 func_1514EA1C(u8 *owner, s32 mode, s32 context) {
    switch (mode) {
        case 3:
            if (owner[0x22] == 2) func_1518E37C(owner, 3);
            else func_1518E37C(owner, 2);
            break;
        case 4: func_1518E37C(owner, 3); break;
        case 5: func_1518E37C(owner, 2); break;
        case 6:
            if (owner[0x22] == 2) func_1518E37C(owner, 5);
            else func_1518E37C(owner, 2);
            break;
        case 7: func_1518E37C(owner, 5); break;
        case 8: func_1518E37C(owner, 2); break;
        case 9:
            if (owner[0x22] == 2) func_1518E37C(owner, 6);
            else func_1518E37C(owner, 2);
            break;
        case 10: func_1518E37C(owner, 6); break;
        case 11: func_1518E37C(owner, 2); break;
        case 12: func_1518E37C(owner, 2); break;
        default: return func_1514E89C(owner, mode, context);
    }
    return 1;
}

void func_1514EB6C(u8 *arg0, s32 arg1, s32 arg2) {
    func_1514E89C(arg0, arg1, arg2);
}

s32 func_1514EB8C(s32 arg0, s32 arg1, s32 arg2) {
    return 1;
}

GameListNode *func_1514EBA4(s32 arg0, s16 arg1, s32 arg2) {
    GameListNode *node = func_15167A68(0x24, 1, arg2 + 0x20, 1, 0xFF, 1);

    if (node == NULL) {
        return NULL;
    }

    node->next = NULL;
    node->prev = NULL;
    node->unk10 = arg0;
    node->unk1C = arg1;
    return node;
}

/* Attach an object to the owner's list, or dispose of it if the node cannot be allocated. */
s32 func_1514EC1C(s32 object, s32 ownerAddress, s16 key) {
    GameListNode *node = NULL;
    u8 *owner = (u8 *)ownerAddress;
    s16 callback;

    if (object != 0) {
        node = func_1514EBA4(object, key, 0);
        if (node != NULL) {
            node->next = *(GameListNode **)(owner + 0x2F4);
            *(GameListNode **)(owner + 0x2F4) = node;
            node->prev = NULL;
            if (node->next != NULL) {
                node->next->prev = node;
            }
        } else {
            callback = D_8008ABE8[key][1];
            if (callback != -1) {
                D_8008AB58[callback](object);
            } else {
                func_1516972C(object);
            }
        }
    }
    return (s32)node;
}

s32 func_1514ECE0(GameListNode *node, s16 key, GameListNode **result) {
    s32 found = 0;
    GameListNode *current = node;

    while ((current != NULL) && (found == 0)) {
        node = current->next;
        if (current->unk1C == key) {
            found = 1;
        } else {
            current = node;
        }
    }

    if (result != NULL) {
        *result = current;
    }

    return found;
}

s32 func_1514ED3C(GameListNode *node, s32 key, GameListNode **result) {
    s32 found = 0;
    GameListNode *current = node;

    while ((current != NULL) && (found == 0)) {
        node = current->next;
        if (current->unk10 == key) {
            found = 1;
        } else {
            current = node;
        }
    }

    if (result != NULL) {
        *result = current;
    }

    return found;
}

s32 func_1514ED8C(GameListNode *node, u8 *owner) {
    s32 object;

    if (node == *(GameListNode **)(owner + 0x2F4)) {
        *(GameListNode **)(owner + 0x2F4) = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }

    object = node->unk10;
    func_1516972C(node);
    return object;
}

void func_1514EDF0(s32 key, u8 *owner) {
    GameListNode *current;
    GameListNode *found;
    s32 result;
    u8 removed;

    current = *(GameListNode **)(owner + 0x2F4);
    found = NULL;
    do {
        result = func_1514ED3C(current, key, &found);
        removed = result;
        if (result != 0) {
            current = found->next;
            func_1514ED8C(found, owner);
        }
    } while (removed != 0);
}

void func_1514EE70(u8 *arg0) {
    GameObjectRequest request;

    request.object = arg0;
    request.unique_id = arg0[0x3B];
    request.pad5 = 0;
    request.size = 0x12C;
    func_1514EC1C(func_1515BE50(&request, 0, 0xFF, 1), (s32) arg0, 0x16);
}


/* Extended descriptor fields used by the owner effect packet. */
typedef struct {
    u8 type, mode;
    s16 flags02, duration;
    u8 pad06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 size[2], vector[6], scale[3];
    u32 flags40;
    u8 alpha, strength, zero46, subtype;
    s32 zero48;
    u8 count, pad4D[3];
    s32 zero50;
    s16 kind;
    u16 extra;
} PacketDescriptor1514EECC;
extern GameEffectVector D_800A5934, D_800A5940, D_800A594C;
extern f32 D_800A5E48, D_800A5E4C, D_800A5E50, D_800A5E54;

typedef struct {
    GameEffectVector first, second;
    u8 *owner;
    u8 kind, identity;
    s8 mode;
    u8 pad1F;
} PacketRuntime1514EECC;

/* Attach the initial effect, then construct its extended owner packet. */
/* The allocator copies 128 bytes: the source and the first 36 descriptor bytes. */
typedef struct {
    PacketSource1514 source;
    PacketDescriptor1514EECC desc;
} PacketDefinition1514EECC;
typedef struct {
    PacketRuntime1514EECC runtime;
    PacketDefinition1514EECC definition;
} ExtendedPacket1514EECC;

void func_1514EECC(u8 *owner) {
    {
        struct225 *created;
        created = func_15160A58(owner, 1, &D_800A5934, 2, 300,
        2, 255, 0, 0, 255, 0, 3, 0, 0, 255, 1);
        func_1514EC1C((s32)created, (s32)owner, 0x19);
    }
    {
        ExtendedPacket1514EECC packet;
        packet.definition.desc.type = 105; packet.definition.desc.flags40 = 0x04ED200A; packet.definition.desc.duration = 300;
        packet.definition.desc.zero08 = 0; packet.definition.desc.zero0C = 0; packet.definition.desc.strength = 255;
        packet.definition.desc.color[0] = 255; packet.definition.desc.color[1] = 0; packet.definition.desc.color[2] = 0; packet.definition.desc.color[3] = 255;
        packet.definition.desc.flags02 = 0x4403;
        packet.definition.desc.vector[0] = 0.0f; packet.definition.desc.vector[1] = 0.0f; packet.definition.desc.vector[2] = 0.0f;
        packet.definition.desc.vector[3] = 0.0f; packet.definition.desc.vector[4] = 0.0f; packet.definition.desc.vector[5] = 0.0f;
        packet.definition.desc.mode = 3; packet.definition.desc.size[1] = 100.0f; packet.definition.desc.size[0] = 100.0f;
        packet.definition.desc.scale[0] = 1.0f; packet.definition.desc.scale[1] = 1.0f; packet.definition.desc.scale[2] = 1.0f;
        packet.definition.desc.alpha = 255; packet.definition.desc.zero46 = 0; packet.definition.desc.subtype = 6; packet.definition.desc.zero48 = 0;
        packet.definition.desc.count = 255; packet.definition.desc.zero50 = 0; packet.definition.desc.kind = 1; packet.definition.desc.extra = 255;
        packet.definition.source.size[1] = 95.0f; packet.definition.source.size[0] = 95.0f;
        packet.definition.source.size[3] = 65.0f; packet.definition.source.size[2] = 65.0f;
        packet.definition.source.zero10 = D_800A5E48; packet.definition.source.zero14 = D_800A5E48;
        packet.definition.source.half18 = D_800A5E4C; packet.definition.source.half1c = D_800A5E50; packet.definition.source.scalar20 = D_800A5E54;
        packet.runtime.identity = owner[0x3B]; packet.runtime.owner = owner;
        packet.runtime.first = D_800A5940;
        packet.runtime.second = D_800A594C;
        packet.runtime.kind = 1;
        packet.definition.source.tail[0] = 0; packet.definition.source.tail[1] = 0; packet.definition.source.tail[2] = 0; packet.definition.source.tail[3] = 0;
        packet.definition.source.one48 = 1.0f; packet.runtime.mode = 3;
        func_15189FF0((u8 *)&packet.definition.desc, (u8 *)&packet.definition, &packet.runtime, 2, 0, 0, 0);
    }
}

void func_1514F110(u8 *arg0) {
    func_1514F194(arg0);
}

s32 func_1514F130(GameObjectWithState *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xD:
            arg0->state->enabled = 0;
            break;
        case 0xE:
            arg0->state->enabled = 1;
            break;
        default:
            return func_1514E89C(arg0, arg1, arg2);
    }

    return 1;
}

/* Initialize owner render state and submit its two configured effects. */
void func_1514F194(u8 *owner) {
    struct225 *created;
    func_151D0F60(owner, 1, 255, 1);
    func_151D0F60(owner, 2, 255, 1);
    func_151BB044(owner);
    if (D_800BE616 == 0) {
        func_151BC074(owner);
    }
    func_151BD2F8(owner, 255, 1);
    func_151B9F00(owner, 255, 1);
    func_15160A58(owner, 1, &D_800A5958, 2, 300, 12,
                 255, 255, 255, 2, 0, -1, 0, 0, 255, 1);
    created = func_15160A58(owner, 1, &D_800A5964, 2, 300, 15,
                          255, 0, 0, 255, 1, -1, 0, 0, 255, 1);
    if (created != NULL) {
        func_1514EC1C((s32)created, (s32)owner, 0x19);
    }
}


/* Submit a type-five effect using the two stored vector presets. */
void func_1514F308(u8 *owner) {
    GameEffectVector first = D_800A5970;
    GameEffectVector second = D_800A597C;
    func_15160CDC(owner, 5, &first, &second, D_800A5E58, 2, 300,
                 255, 255, 255, 255, 1, 0, 0, 255, 1);
}

/* Note 531: owner payload allocation and conditional copy. */
void func_1514F3CC(u8 *arg0) {
    GameObjectOwnerPayload payload;
    u8 *result;

    payload.owner = arg0;
    payload.unique_id = arg0[0x3B];
    payload.parameter = 0.0f;
    result = func_15149130(0x12C, -1, 0x3A, -1, 0, 0x2B,
                           sizeof(payload), 0xFF, 1);
    if (result != NULL) {
        memcpy(result + 0x28, &payload, sizeof(payload));
    }
}

void func_1514F44C(s32 arg0) {
    s32 temp_v0 = func_1518D1C0((void *)arg0, 5, 0, 1, 0xFF, 1, D_800A5988);

    func_1514EC1C(temp_v0, arg0, 0xD);
}

s32 func_1514F4A8(s32 arg0) {
    func_151D74B0(arg0, 1, -1, 0xFF, 1);
}

s32 func_1514F4D8(s32 arg0) {
    func_151D74B0(arg0, 2, 1, 0xFF, 1);
}

void func_1514F508(s32 arg0) {
    func_151D74B0(arg0, 3, 0, 0xFF, 1);
}

s32 func_1514F538(s32 arg0) {
    func_151D74B0(arg0, 4, -1, 0xFF, 1);
}

s32 func_1514F568(s32 arg0) {
    func_150C4120(arg0, -1, 0xFF, 1);
}

void func_1514F590(u8 *arg0) {
    func_1501175C(arg0, 0xFF, 1);
    func_15011A78(arg0, 0xFF, 1);
}

s32 func_1514F5CC(u8 *arg0) {
    GameObjectSpawnRequest request;

    request.unk0 = 0;
    request.unk4 = 0.0f;
    request.object = arg0;
    request.unique_id = arg0[0x3B];
    request.parameter = D_800A5E5C;
    request.count = 20;
    request.size = 0x12C;
    request.mode = 4;
    func_150C0AC0(&request, 0xFF, 1);
}
