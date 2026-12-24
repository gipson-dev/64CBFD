#include <ultra64.h>
#include "structs.h"

typedef struct {
    f32 x, y, z;
} EffectRayVector;

typedef EffectRayVector CompositeEffectPosition;
/* Array transforms and the composite packet share this actual position object. */
typedef union {
    CompositeEffectPosition vector;
    f32 array[3];
} CompositePositionStorage150F0A24;

typedef struct {
    s32 baseCount;
    s32 countRange;
    CompositeEffectPosition position;
    f32 field14Base;
    f32 field18Range;
    f32 field1CBase;
    f32 field20Range;
    f32 radiusBase;
    f32 radiusRange;
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 headerByteBase;
    s32 headerByteRange;
    s16 headerShortBase;
    s16 headerShortRange;
    u16 field40;
    u8 fixed42;
    u8 fixed43;
    u8 fixed44;
    u8 byteBase45;
    u8 byteBase46;
    u8 byteBase47;
    u8 byteBase48;
    u8 byteRange49;
    u8 byteRange4A;
    u8 byteRange4B;
    u8 byteRange4C;
    u8 byteBase4D;
    u8 byteBase4E;
    u8 byteBase4F;
    u8 byteBase50;
    u8 byteRange51;
    u8 byteRange52;
    u8 byteRange53;
    u8 byteRange54;
    u8 byteBase55;
    u8 byteRange56;
    u8 fixed57;
    u8 fixed58;
    u8 padding59[3];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    u8 padding6B;
    f32 field6C;
    s8 field70;
    s8 field71;
    u8 privateTail72[2];
} CompositeEffectInput;

extern f32 D_800A1854, D_800A1858, D_800A185C;
void func_15152B38(CompositeEffectInput *, u8, s32);

typedef struct {
    u8 opaque0[0x18];
    u8 active;
    u8 opaque19[0x17];
    EffectRayVector direction;
} EffectRayMotion;

typedef struct {
    u8 opaque0[0x34];
    EffectRayVector position;
    u8 opaque40[0xD0];
    EffectRayMotion motion;
} EffectRayOwner;

typedef struct {
    u8 opaque0[0x34];
    EffectRayVector position;
    EffectRayVector endPoint;
    u8 opaque4C[0xC];
    u32 flags;
    u8 opaque5C[0x11C];
    EffectRayOwner *owner;
} OwnerRayEffect;

void func_1516972C(struct102 *);

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } EmbeddedOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } OwnerLinkEvent;
s32 func_150ADA20(void);
void func_15143874(s16, f32, f32 *, f32 *);
void func_15143134(f32 *, f32 *, u8 *);
void func_151C329C(struct17 *, s32, s32);

extern s32 D_800A1674;
extern s32 D_800A1680;
struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);

/* Non-matching placeholders for the text-only asm slice asm/11C2B0.s. */

void func_150F0318();
void func_150F0380();
void func_150F03E8();

void func_150F02A0(u8 *arg0);

extern u8 D_800A163C[4];
extern u8 D_800A1638[4];
extern f32 D_800A15F0[12];
s32 func_150EEF80(u8 *, u8, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void func_150F0A24(CompositePositionStorage150F0A24 *position);
/* Submit an effect at the selected attachment when its owner mask permits it. */
/* Retail indexes the four-entry tables without a bounds check. */
void func_150EEE00(u8 *owner, u8 selector) {
    CompositePositionStorage150F0A24 position;
    Header header;
    Header2 coordinates;
    if (!(*(u32 *)(owner + 0x94) & D_800A163C[selector])) {
        func_150EEF80(owner, selector, 0xFF, 1);
        if (*(u8 **)(owner + 0x1D4) != NULL) {
            func_15143134((f32 *)((u8 *)D_800A15F0 + selector * 12), position.array,
                *(u8 **)(owner + 0x1D4) + (D_800A1638[selector] << 6));
            header.unk0 = 3;
            header.unk1 = -1;
            header.unk2 = (u32)func_150ADA20() % 3 + 4;
            header.unk4 = 0;
            coordinates.unk0 = position.array[0];
            coordinates.unk4 = position.array[1];
            coordinates.unk8 = position.array[2];
            func_151602C0(&header, &coordinates, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
            func_150F0A24(&position);
        }
    }
}

void func_150EEF40(u8 *arg0, u8 arg1) {
    struct {
        u8 *target;
        u8 code;
        u8 value;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    rec.value = arg1;
    func_151403A8(&rec, 0x43);
}

typedef struct {
    u8 kind, mode;
    s16 type, lifetime;
    s32 user, phase;
    u8 color[4];
    f32 width, height;
    EffectRayVector position, velocity, scale;
    u32 renderFlags;
    u8 shade[4];
    s32 extra;
    u8 alpha;
    s32 offset;
    s16 state, blend;
} TwinTrailRequest;

typedef struct {
    u8 *owner;
    u8 identity;
    u8 *source;
    u8 sourceIdentity, selector;
    f32 angleA, angleB;
    u8 active;
    u8 *trails[2], *callback, *ray;
    struct225 *light;
    EffectRayVector direction;
    f32 length, inverseLength;
} TwinTrailPayload;

typedef struct {
    s16 duration, count;
    f32 width, height;
    u8 mode;
    f32 rate;
    u8 color[4];
    f32 length;
    u8 state;
    s8 direction;
    f32 values[11];
    u8 enabled;
} TwinTrailDescriptor;

typedef struct {
    u8 *owner;
    u8 identity;
    u8 *parent;
    u8 index;
} TwinTrailLink;

typedef struct {
    u8 *parent;
    f32 time;
} TwinTrailTimer;

extern EffectRayVector D_800A5480;
extern u8 D_800A4AA0[];
extern f32 D_800A1814, D_800A1818;
f32 func_150ADA68(void);
u8 *func_15083E90(u8);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
s32 func_151A7950(u8 *, s32, u8, s32);
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
u8 *func_150EFEC8(u8 *, u8, u8, u8, u8, s32, u8, s32);
struct225 *func_150F0198(u8, u8, u8, u8, void *, u8, s32);

/* The allocator copies the full descriptor. The payload reserves five handles
 * populated after the parent is created. Trail and callback failures are independent. */
s32 func_150EEF80(u8 *owner, u8 selector, u8 value, s32 flags) {
    u8 *parent;
    TwinTrailRequest request;
    TwinTrailPayload payload;
    TwinTrailPayload *attached;
    TwinTrailDescriptor descriptor;
    TwinTrailLink link;
    TwinTrailTimer timer;
    f32 scale;

    if (owner == NULL) return 0;
    if (selector >= 2) return 0;

    payload.angleA = func_150ADA68();
    scale = D_800A1814;
    payload.angleA *= scale;
    payload.angleB = func_150ADA68() * scale;
    payload.owner = owner;
    payload.identity = owner[0x3B];
    payload.source = func_15083E90(0x12);
    payload.sourceIdentity = 0x12;
    payload.selector = selector;
    payload.direction = D_800A5480;
    payload.active = 0;
    payload.length = 0.0f;
    payload.inverseLength = 1.0f;

    request.kind = 0x94;
    request.mode = 7;
    request.type = 0x2203;
    request.lifetime = 300;
    request.user = 0;
    request.phase = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.width = 100.0f;
    request.height = 1.0f;
    request.scale.x = 0.0f;
    request.scale.y = 0.0f;
    request.scale.z = 0.0f;
    request.position = D_800A5480;
    request.velocity = D_800A5480;
    request.renderFlags = 0x046C0008;
    request.shade[0] = 255;
    request.shade[1] = 255;
    request.shade[2] = 0;
    request.shade[3] = 7;
    request.extra = 0;
    request.alpha = 255;
    request.offset = 0;
    request.state = 1;
    request.blend = 255;
    parent = func_1513D2F0(&request, (s32)D_800A4AA0, 29, 0, 0, 28, 0, 0, 0, sizeof(payload), value, flags);
    if (parent != NULL) {
        attached = (TwinTrailPayload *)(parent + 0x110);
        memcpy(attached, &payload, sizeof(payload));
        descriptor.duration = 300;
        descriptor.count = 9;
        descriptor.width = 1.0f;
        descriptor.height = 1.0f;
        descriptor.mode = 0;
        descriptor.rate = D_800A1818;
        descriptor.color[0] = 255;
        descriptor.color[1] = 220;
        descriptor.color[2] = 160;
        descriptor.color[3] = 200;
        descriptor.length = 40.0f;
        descriptor.state = 0;
        descriptor.direction = -1;
        descriptor.values[0] = 0.0f;
        descriptor.values[1] = 0.0f;
        descriptor.values[2] = 0.0f;
        descriptor.values[3] = 0.0f;
        descriptor.values[4] = 0.0f;
        descriptor.values[5] = 0.0f;
        descriptor.values[6] = 0.0f;
        descriptor.values[7] = 0.0f;
        descriptor.values[8] = 0.0f;
        descriptor.values[9] = 0.0f;
        descriptor.values[10] = 1.0f;
        link.owner = owner;
        link.identity = owner[0x3B];
        link.parent = parent;
        descriptor.enabled = 1;
        for (link.index = 0; link.index < 2; link.index++) {
            attached->trails[link.index] = (u8 *)func_151A7950((u8 *)&descriptor, sizeof(link), value, flags);
            if (attached->trails[link.index] != NULL) {
                memcpy(*(void **)(attached->trails[link.index] + 0x60), &link, sizeof(link));
            }
        }
        timer.parent = parent;
        timer.time = 0.0f;
        attached->callback = func_15149130(300, -1, 34, -1, 0, 32, sizeof(timer), value, flags);
        if (attached->callback != NULL) {
            memcpy(attached->callback + 0x28, &timer, sizeof(timer));
        }
        attached->ray = func_150EFEC8(owner, selector, 255, 217, 160, (s32)parent, value, flags);
        attached->light = func_150F0198(70, 255, 130, 0, parent, value, flags);
    }
    return (s32)parent;
}

typedef struct {
    u8 pad00[0x2C];
    f32 width;
    u8 pad30[4];
    EffectRayVector start, end;
    u8 pad4C[0x10];
    u8 alpha;
    u8 pad5D[0xB3];
    TwinTrailPayload payload;
} TwinTrailEffect;

typedef struct {
    struct127 *target;
    u8 pad04[0x55];
    u8 hit;
    u8 pad5A[10];
} TwinTrailTrace;

extern f32 D_800A181C, D_800A1820, D_800BE9A4;
extern struct127 D_800CC2D0[26];
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
f32 func_15144B68(f32);
f32 sinf(f32);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, TwinTrailTrace *,
                   f32, s32, s32, s32, s32, s32, s32);
void func_1502EA98(u8 *, u32, u32, u32, u32, s32, s32);
s32 func_1505D024(struct127 *, s32, u16, s32);

/* Update the animated trail, its attached light and the hit response. */
s32 func_150EF38C(TwinTrailEffect *effect) {
    TwinTrailPayload *trail;
    struct127 *owner;
    struct127 *source;
    u32 pad; /* Preserve the trace result at sp + 0x64. */
    TwinTrailTrace trace;
    struct { s16 x, y, z; } *position;
    struct127 *target;

    trail = &effect->payload;
    owner = (struct127 *)trail->owner;
    source = (struct127 *)trail->source;
    if (owner->unique_id != trail->identity || !owner->interaction_state || owner->id == 255) {
        return 0;
    }
    if (source->unique_id != trail->sourceIdentity || !source->interaction_state) {
        return 0;
    }
    if (owner->unk94 & D_800A163C[trail->selector]) {
        return 0;
    }

    /* Only bit zero belongs to this frame. Keep other trail flags intact. */
    trail->active &= ~1;
    if (owner->unk1D4) {
        func_15143134((f32 *)((u8 *)D_800A15F0 + trail->selector * 12), &effect->start.x,
                      (u8 *)owner->unk1D4 + (D_800A1638[trail->selector] << 6));
        effect->end.x = source->x_position;
        effect->end.y = source->y_position;
        effect->end.z = source->z_position;
        trail->direction.x = effect->end.x - effect->start.x;
        trail->direction.y = effect->end.y - effect->start.y;
        trail->direction.z = effect->end.z - effect->start.z;
        if (func_15145128((struct17 *)&trail->direction, (struct17 *)&trail->direction,
                          &trail->length, &trail->inverseLength)) {
            trail->active |= 1;
        }
    }
    trail->angleA += D_800A181C * D_800BE9A4;
    trail->angleA = func_15144B68(trail->angleA);
    effect->width = sinf(trail->angleA) * 5.0f + 16.0f;
    trail->angleB += D_800A1820 * D_800BE9A4;
    trail->angleB = func_15144B68(trail->angleB);
    effect->alpha = sinf(trail->angleB) * 25.0f + 230.0f;

    if (trail->active & 1) {
        if (trail->light) {
            trail->light->unk14->unk9 = 0;
            position = (void *)&trail->light->unk14->unkE;
            position->x = effect->start.x;
            position->y = effect->start.y;
            position->z = effect->start.z;
        }
        func_15081690((u8 *)owner, effect->start.x, effect->start.y, effect->start.z,
                      trail->direction.x, trail->direction.y, trail->direction.z,
                      &trace, trail->length, 1, 0, 1, 4, 0, 0);
        if (trace.hit >= 2) {
            target = trace.target;
            func_1502EA98((u8 *)target, 255, 0, 0, 0x90, 0, 1);
            func_1505D024(target, 0xA0038, 0, owner - D_800CC2D0);
        }
    } else if (trail->light) {
        trail->light->unk14->unk9 = 1;
    }
    return 1;
}

s32 func_150EF784(u8 *arg0, s32 owner, s32 context) {
    if (*(arg0 + 4) == 0x28) {
        return 1;
    }
    return 0;
}

typedef struct {
    u8 opaque0[0x1C];
    struct102 *children[5];
} ChildReleaseState11C2B0;

void func_1516972C(struct102 *);
void func_1516979C(struct102 *);
void func_1513CA6C(struct210 *);
void func_1513CAA0(struct210 *);

/* Release the five attached children, then run the actor's base teardown. */
void func_150EF7B0(struct210 *owner) {
    ChildReleaseState11C2B0 *state = (ChildReleaseState11C2B0 *)((u8 *)owner + 0x110);
    s32 index;

    for (index = 0; index < 2; index++) {
        if (state->children[index] != NULL) {
            func_1516972C(state->children[index]);
        }
    }
    if (state->children[2] != NULL) {
        func_1516972C(state->children[2]);
    }
    if (state->children[3] != NULL) {
        func_1516972C(state->children[3]);
    }
    if (state->children[4] != NULL) {
        func_1516972C(state->children[4]);
    }
    func_1513CA6C(owner);
}

/* Release the five attached children, then run the actor's base teardown. */
void func_150EF860(struct210 *owner) {
    ChildReleaseState11C2B0 *state = (ChildReleaseState11C2B0 *)((u8 *)owner + 0x110);
    s32 index;

    for (index = 0; index < 2; index++) {
        if (state->children[index] != NULL) {
            func_1516979C(state->children[index]);
        }
    }
    if (state->children[2] != NULL) {
        func_1516979C(state->children[2]);
    }
    if (state->children[3] != NULL) {
        func_1516979C(state->children[3]);
    }
    if (state->children[4] != NULL) {
        func_1516979C(state->children[4]);
    }
    func_1513CAA0(owner);
}

/* Retarget the two endpoint links, or release a matching endpoint event. */
void func_150EF910(u8 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *links = (EmbeddedOwnerLink *)(owner + 0x110);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0) {
        u8 *current = links[0].owner;
        u8 *first = event->before;
        s32 currentIdentity = links[0].identity;
        s32 firstIdentity = ((u8 *)event)[4];
        if (current == first || firstIdentity == currentIdentity) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        u8 *current = links[0].owner;
        u8 *first = event->before;
        if (first == current) {
            links[0].owner = event->after;
            links[0].identity = event->after_identity;
        } else if (event->after == current) {
            links[0].owner = event->before;
            links[0].identity = event->before_identity;
        }
        if (event->before == links[1].owner) {
            links[1].owner = event->after;
            links[1].identity = event->after_identity;
        } else if (event->after == links[1].owner) {
            links[1].owner = event->before;
            links[1].identity = event->before_identity;
        }
    } else if (command == 0x43) {
        if ((event->before == links[0].owner || ((u8 *)event)[4] == links[0].identity)
            && ((u8 *)event)[5] == ((u8 *)links)[0xD]) {
            func_1516972C((struct102 *)owner);
        }
    }
}

typedef struct {
    f32 x, y, z;
} AttachmentVector11C2B0;

extern AttachmentVector11C2B0 D_800A1620[];
extern u8 D_800A1638[];
void func_15143134(f32 *, f32 *, u8 *);

/* Refresh the attachment vector and keep the callback active on every path. */
s32 func_150EFA4C(u8 *effect) {
    u8 *link = *(u8 **)(effect + 0x60);
    u8 *source = *(u8 **)(link + 8);
    u8 *attachment = source + 0x110;
    u8 *owner;
    s32 index;

    if (source[0x128] & 1) {
        owner = *(u8 **)attachment;
        if (*(u8 **)(owner + 0x1D4) != NULL) {
            index = attachment[0xD];
            *(AttachmentVector11C2B0 *)(effect + 0x30) =
                *(AttachmentVector11C2B0 *)(source + 0x34);
            *(AttachmentVector11C2B0 *)(effect + 0x3C) =
                *(AttachmentVector11C2B0 *)(source + 0x40);
            *(f32 *)(effect + 0x54) = *(f32 *)(attachment + 0x3C);
            *(f32 *)(effect + 0x58) = *(f32 *)(attachment + 0x40);
            func_15143134((f32 *)&D_800A1620[index], (f32 *)(effect + 0x48),
                *(u8 **)(owner + 0x1D4) + (D_800A1638[index] << 6));
            *(f32 *)(effect + 0x48) -= *(f32 *)(effect + 0x30);
            *(f32 *)(effect + 0x4C) -= *(f32 *)(effect + 0x34);
            *(f32 *)(effect + 0x50) -= *(f32 *)(effect + 0x38);
            effect[0x1C] |= 2;
            return 1;
        } else {
            effect[0x1C] &= ~2;
            return 1;
        }
    } else {
        effect[0x1C] &= ~2;
        return 1;
    }
}

void func_150EFB80(struct260 *record);


typedef struct {
    u8 *owner;
    u8 identity;
    u8 selector;
    u8 reserved6[2];
    s32 value;
} OwnerRayPayload11C2B0;

typedef struct {
    u8 preset;
    u8 kind;
    s16 flags;
    s16 duration;
    u8 reserved6[2];
    s32 zero8;
    s32 zeroC;
    u8 component10;
    u8 component11;
    u8 component12;
    u8 alpha;
    f32 sizeX;
    f32 sizeY;
    f32 zero1C;
    f32 zero20;
    f32 zero24;
    f32 zero28;
    f32 zero2C;
    f32 zero30;
    f32 one34;
    f32 one38;
    f32 one3C;
    u32 flags40;
    u8 byte44;
    u8 byte45;
    u8 byte46;
    u8 byte47;
    s32 zero48;
    u8 reserved4C[12];
} OwnerRayDescriptor11C2B0;

typedef struct {
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 half10;
    f32 half14;
    f32 one18;
    f32 factor1C;
    f32 factor20;
    s32 absent24;
    s32 absent28;
    s32 absent2C;
    s32 absent30;
    s32 absent34;
    s32 absent38;
    s32 absent3C;
    s32 absent40;
    s32 zero44;
    f32 one48;
    s16 zero4C;
    s16 zero4E;
    s16 zero50;
    s16 zero52;
    u8 byte54;
    u8 byte55;
    u8 byte56;
    u8 byte57;
    u8 byte58;
    s8 selector59;
    u8 reserved5A[2];
    s32 reserved5C;
    OwnerRayPayload11C2B0 ownerLink;
} OwnerRayParameters11C2B0;

extern u8 (*D_8008FD00)(void);
extern f32 D_800A1830, D_800A1834;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
void *memcpy(void *, const void *, u32);

/* Create the ray effect and attach the snapshotted owner identity and selector.
 * The allocator copies the full 0x58-byte descriptor and 0x6C-byte payload.
 * Reserved descriptor bytes are unspecified. The payload tail holds the owner
 * snapshot until its final copy to the created effect. */
u8 *func_150EFEC8(u8 *owner, u8 selector, u8 component10, u8 component11, u8 component12,
                  s32 value, u8 channel, s32 context) {
    OwnerRayParameters11C2B0 parameters;
    OwnerRayDescriptor11C2B0 descriptor;
    u8 *created;

    parameters.ownerLink.owner = owner;
    parameters.ownerLink.identity = owner[0x3B];
    parameters.ownerLink.selector = selector;
    parameters.ownerLink.value = value;
    descriptor.preset = D_8008FD00();
    descriptor.kind = 3;
    descriptor.flags = 0x2203;
    descriptor.duration = 300;
    descriptor.zero8 = 0;
    descriptor.zeroC = 0;
    descriptor.component10 = component10;
    descriptor.component11 = component11;
    descriptor.component12 = component12;
    descriptor.alpha = 255;
    descriptor.sizeX = 100.0f;
    descriptor.sizeY = 100.0f;
    descriptor.zero1C = 0.0f;
    descriptor.zero20 = 0.0f;
    descriptor.zero24 = 0.0f;
    descriptor.zero28 = 0.0f;
    descriptor.zero2C = 0.0f;
    descriptor.zero30 = 0.0f;
    descriptor.one34 = 1.0f;
    descriptor.one38 = 1.0f;
    descriptor.one3C = 1.0f;
    descriptor.flags40 = 0xCD2002;
    descriptor.byte44 = 255;
    descriptor.byte45 = 255;
    descriptor.byte46 = 0;
    descriptor.byte47 = 6;
    descriptor.zero48 = 0;
    parameters.first = 160.0f;
    parameters.second = 160.0f;
    parameters.third = 80.0f;
    parameters.fourth = 80.0f;
    parameters.half10 = 0.5f;
    parameters.half14 = 0.5f;
    parameters.one18 = 1.0f;
    parameters.factor1C = D_800A1830;
    parameters.factor20 = D_800A1834;
    parameters.absent24 = -1;
    parameters.absent28 = -1;
    parameters.absent2C = -1;
    parameters.absent30 = -1;
    parameters.absent34 = -1;
    parameters.absent38 = -1;
    parameters.absent3C = -1;
    parameters.absent40 = -1;
    parameters.zero44 = 0;
    parameters.one48 = 1.0f;
    parameters.zero4C = 0;
    parameters.zero4E = 0;
    parameters.zero50 = 0;
    parameters.zero52 = 0;
    parameters.byte54 = 255;
    parameters.byte55 = 255;
    parameters.byte56 = 255;
    parameters.byte57 = 255;
    parameters.byte58 = 10;
    parameters.selector59 = -1;
    created = func_151407D0(&parameters, 0x6C, (u8 *)&descriptor, 30,
                           0, 0, 0, -1, channel, context);
    if (created != NULL) {
        memcpy(created + 0x170, &parameters.ownerLink, sizeof(parameters.ownerLink));
    }
    return created;
}


/* Follow the active owner's position and project its direction by 500 units. */
s32 func_150F00EC(OwnerRayEffect *effect) {
    EffectRayOwner *owner = effect->owner;
    EffectRayMotion *motion = &owner->motion;

    if (owner->motion.active & 1) {
        effect->position = owner->position;
        effect->endPoint.x = owner->position.x + motion->direction.x * 500.0f;
        effect->endPoint.y = owner->position.y + motion->direction.y * 500.0f;
        effect->endPoint.z = owner->position.z + motion->direction.z * 500.0f;
        effect->flags |= 6;
    } else {
        effect->flags &= ~4;
        effect->flags &= ~2;
    }
    return 1;
}

struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Create the type-0x21 effect and attach its four-byte owner payload. */
struct225 *func_150F0198(u8 arg0, u8 arg1, u8 arg2, u8 arg3, void *owner, u8 arg5, s32 arg6) {
    struct225 *created;
    Header header;
    Header2 position;
    void *payload;

    payload = owner;
    header.unk0 = 2;
    header.unk1 = -1;
    header.unk2 = 300;
    header.unk4 = 0x21;
    position.unk0 = 0;
    position.unk4 = 0;
    position.unk8 = 0;
    created = func_151602C0(&header, &position, arg0, arg1, arg2, arg3, 0xFF, 0, 4, arg5, arg6);
    if (created != NULL) {
        memcpy((u8 *)created + 0x18, &payload, 4);
    }
    return created;
}

void func_150F0260(register u8 *arg0) {
    func_150F02A0(arg0);
}

void func_150F0280(register u8 *arg0) {
    func_150F02A0(arg0);
}

// Matched with a base-pointer lifetime and guarded index-register normalization.
void func_150F02A0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x60);
    u8 *base = *(u8 **)(temp_v0 + 8);
    u8 index = *(u8 *)(temp_v0 + 0xC);

    *(s32 *)(base + (index * 4) + 0x12C) = 0;
}

s32 func_150F02C0(s32 arg0) {
    func_150F0318(arg0);
    func_1514933C(arg0);
}

s32 func_150F02EC(s32 arg0) {
    func_150F0318(arg0);
    func_15149368(arg0);
}

void func_150F0318(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x28);
    *(s32 *)(temp_v0 + 0x134) = 0;
}

s32 func_150F0328(s32 arg0) {
    func_150F0380(arg0);
    func_151411A4(arg0);
}

s32 func_150F0354(s32 arg0) {
    func_150F0380(arg0);
    func_151411C4(arg0);
}

void func_150F0380(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x178);
    *(s32 *)(temp_v0 + 0x138) = 0;
}

s32 func_150F0390(s32 arg0) {
    func_150F03E8(arg0);
    func_151617C4(arg0);
}

s32 func_150F03BC(s32 arg0) {
    func_150F03E8(arg0);
    func_151617E4(arg0);
}

void func_150F03E8(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x18);
    *(s32 *)(temp_v0 + 0x13C) = 0;
}

extern struct17 D_800A1640[], D_800A1658[];
extern u8 D_800A1670[];
extern f32 D_800A1838, D_800A183C, D_800A1840, D_800A1844, D_800A1848, D_800A184C, D_800A1850;
f32 func_150ADA68(void);
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void *func_15102B38(struct127 *, u8, struct17 *, struct17 *, f32 *, s16, u8,
                   f32, struct17 *, u8, s32, s16, u8, s32);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);

/* Transform the selected attachment and return the first effect handle. */
void *func_150F03F8(struct127 *owner, u8 side, u8 slot, s32 context) {
    void *effect;
    struct17 start, direction;
    struct17 *input[2], *output[2];
    Header header;
    Header2 position;
    f32 scale[2];

    if (!owner) return NULL;
    if (side >= 2) return NULL;
    if (!owner->unk1D4) return NULL;
    if (*(s32 *)((u8 *)owner + 0x2EC) < 90) return NULL;
    input[0] = &D_800A1640[side];
    input[1] = &D_800A1658[side];
    output[0] = &start;
    output[1] = &direction;
    func_15145EA4(input, output, D_800A1670[side] * 64 + (u8 *)owner->unk1D4, 2);
    direction.unk0 -= start.unk0;
    direction.unk4 -= start.unk4;
    direction.unk8 -= start.unk8;
    {
        /* The two phases reuse scratch storage for their random draws. */
        union { f32 size; u32 count; } draw;
        f32 lengthRoll;

        draw.size = func_150ADA68();
        lengthRoll = func_150ADA68();
        /* Advance the RNG even though the submitted intensity is fixed. */
        func_150ADA20();
        effect = func_151C229C(&start, (vertex *)&direction, NULL, NULL, 0, NULL,
            150.0f, D_800A1838, draw.size * 19.0f + 38.0f,
            lengthRoll * D_800A183C + 149.0f, 50.0f, 255,
            (s32)owner, 1, 1, 0, 8, 0, 1, 0, 0xA0038, 0.0f, 255, -1, 0, slot, context);
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (u32)func_150ADA20() % 5 + 4;
        header.unk4 = 0;
        position.unk0 = start.unk0;
        position.unk4 = start.unk4;
        position.unk8 = start.unk8;
        func_151602C0(&header, &position, (u32)func_150ADA20() % 51 + 80,
            255, 255, 255, 255, 0, 0, slot, context);
        scale[1] = (func_150ADA68() * D_800A1840 + D_800A1844) * D_800A1848;
        scale[0] = (func_150ADA68() * D_800A184C + 628.0f) * D_800A1850;
        draw.count = func_150ADA20();
        /* Advance the RNG even though the submitted intensity is fixed. */
        func_150ADA20();
        func_15102B38(owner, D_800A1670[side], &D_800A1640[side], &D_800A1658[side], scale,
            draw.count % 3 + 8, 255, func_150ADA68() * 2000.0f + 2000.0f,
            &start, 255, 0, -1, slot, context);
    }
    return effect;
}

/* Handle release notifications and swap the selected descriptor pair. */
void func_150F07E4(u8 *owner, s32 eventAddress, u8 command) {
    u8 *state = *(u8 **)(owner + 0x60);
    u8 *event = (u8 *)eventAddress;
    s32 value = command;

    if (command == 0) {
        value = *(s32 *)event;
        if (value == *(s32 *)state || state[4] == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (value == 0x2D) {
        if (*(s32 *)event == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)event;
            state[4] = event[8];
        }
    }
}

/* Retarget the embedded owner link or release its matching actor. */
void func_150F088C(u8 *owner, u8 *eventBytes, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)(owner + 0x170);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventBytes;

    if (command == 0) {
        u8 *first = event->before;
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        u8 *before;

        if (link->owner == (before = event->before)) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = before;
            link->identity = event->before_identity;
        }
    }
}

/* Submit the two preset descriptors through the common 16-argument helper. */
void func_150F0938(s32 context) {
    func_15160A58((u8 *)context, 0x25, &D_800A1674, 2, 0x12C, 4, 0, 0xFF, 0, 0xFF, 0, -1, 0, 0, 0xFF, 1);
    func_15160A58((u8 *)context, 2, &D_800A1680, 2, 0x12C, 0xD, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

/* Submit the fixed nine-plus-random composite effect at the attachment position. */
void func_150F0A24(CompositePositionStorage150F0A24 *position) {
    CompositeEffectInput packet;
    f32 coefficient = D_800A1854;
    packet.baseCount=9;
    packet.countRange=6;
    packet.position=position->vector;
    packet.field14Base=coefficient;
    packet.secondBase=-31;
    packet.headerByteRange=4;
    packet.secondRange=80;
    packet.headerByteBase=3;
    packet.headerShortBase=20;
    packet.headerShortRange=30;
    packet.field40=1;
    packet.fixed42=4;
    packet.fixed43=2;
    packet.byteBase46=255;
    packet.byteBase47=255;
    packet.firstRange=255;
    packet.fixed44=3;
    packet.byteBase45=255;
    packet.byteBase48=255;
    packet.byteBase4D=255;
    packet.byteBase4E=255;
    packet.byteBase4F=255;
    packet.byteBase50=255;
    packet.byteBase55=255;
    packet.firstBase=0;
    packet.byteRange49=0;
    packet.byteRange4A=0;
    packet.byteRange4B=0;
    packet.byteRange4C=0;
    packet.byteRange51=0;
    packet.byteRange52=0;
    packet.byteRange53=0;
    packet.byteRange54=0;
    packet.byteRange56=0;
    packet.fixed57=3;
    packet.fixed58=36;
    packet.field5C=0x200005;
    packet.field60=0x60600;
    packet.field64=8;
    packet.field66=31;
    packet.field68=1;
    packet.field6A=0;
    packet.field70=-1;
    packet.field71=0;
    ((s8 *)packet.privateTail72)[0]=-1;
    ((s8 *)packet.privateTail72)[1]=-1;
    packet.field18Range=coefficient;
    packet.field1CBase=D_800A1858;
    packet.field20Range=D_800A185C;
    packet.radiusBase=39.0f;
    packet.radiusRange=35.0f;
    packet.field6C=1.0f;
    func_15152B38(&packet,255,1);
}


typedef struct {
    u32 flags;
    s32 field04;
    s16 mode08, lifetime;
    s32 field0C, field10;
    u8 color14, color15, color16, color17, color18;
    u8 color19, color1A, color1B, color1C, mode1D;
    s16 enabled1E, opacity20, enabled22;
    f32 scale, width, height;
    EffectRayVector position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    s32 field5C;
    s8 startCallback, transformCallback, updateCallback, callback63;
    s8 callback64, callback65;
    u8 callback66;
    u8 retained67;
    s16 field68;
    u8 retained6A[2];
    f32 field6C;
} AttachedEffectDescriptor150F0BEC;

typedef struct {
    struct127 *owner;
    u8 identity;
    u8 retained05[3];
    f32 first, second, third;
} AttachedEffectPayload150F0BEC;
extern EffectRayVector D_800A5480;
extern f32 D_800A1860, D_800A1864, D_800A1868, D_800A186C;
f32 func_150ADA68(void);
void *func_15130280(void *, u8, void *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Create the attached effect and keep the owner's identity with its random parameters. */
void func_150F0BEC(struct127 *owner) {
    AttachedEffectDescriptor150F0BEC descriptor;
    AttachedEffectPayload150F0BEC payload;
    void *created;

    descriptor.mode1D = 43;
    descriptor.mode08 = 0x4403;
    descriptor.flags = 0x200005;
    descriptor.field04 = 0x70600;
    descriptor.lifetime = 300;
    descriptor.field0C = 0;
    descriptor.field10 = 0;
    descriptor.color14 = 255;
    descriptor.color15 = 255;
    descriptor.color16 = 255;
    descriptor.color17 = 255;
    descriptor.color18 = 255;
    descriptor.color19 = 217;
    descriptor.color1A = 160;
    descriptor.color1B = 255;
    descriptor.color1C = 255;
    descriptor.height = 250.0f;
    descriptor.width = 250.0f;
    descriptor.position.x = owner->x_position;
    descriptor.position.y = owner->y_position;
    descriptor.position.z = owner->z_position;
    descriptor.velocity = D_800A5480;
    descriptor.acceleration = D_800A5480;
    descriptor.enabled1E = 1;
    descriptor.opacity20 = 255;
    descriptor.enabled22 = 1;
    descriptor.field54 = 0.0f;
    descriptor.scale = 1.0f;
    descriptor.renderFlags = ((((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0)) | 0xC000) | 0x40000;
    descriptor.startCallback = 6;
    descriptor.transformCallback = 6;
    descriptor.updateCallback = 37;
    descriptor.callback63 = -1;
    descriptor.callback64 = -1;
    descriptor.callback65 = 10;
    descriptor.field5C = 0;
    descriptor.callback66 = 255;
    descriptor.field68 = 0;
    payload.owner = owner;
    descriptor.field6C = D_800A1860;
    payload.identity = owner->unique_id;
    payload.first = (func_150ADA68() * 2.0f) * D_800A1864;
    payload.second = (func_150ADA68() * 2.0f) * D_800A1868;
    payload.third = (func_150ADA68() * 2.0f) * D_800A186C;
    created = func_15130280(&descriptor, 1, NULL, 20, 255, 1);
    if (created != NULL) {
        memcpy((u8 *)created + 0xA8, &payload, 20);
    }
}

typedef struct {
    u8 reserved0[0x14];
    EffectRayVector position;
    u8 reserved20[0x1B];
    u8 identity;
} SineEffectSource150F0E48;

typedef struct {
    SineEffectSource150F0E48 *source;
    u8 identity;
    u8 reserved5[3];
    f32 phase[3];
} SineEffectState150F0E48;

typedef struct {
    u8 reserved0[0x2B];
    u8 alpha;
    u8 reserved2C[0xC];
    f32 first;
    f32 second;
    EffectRayVector position;
    u8 reserved4C[0x5C];
    SineEffectState150F0E48 state;
} SineEffect150F0E48;

extern f32 D_800BE9A4, D_800A1870, D_800A1874;
f32 sinf(f32);
f32 func_15144B68(f32);

/* Follow the same owner instance while cycling the effect's sine outputs. */
s32 func_150F0E48(SineEffect150F0E48 *effect, void *unused) {
    SineEffectSource150F0E48 *source = effect->state.source;
    SineEffectState150F0E48 *state = &effect->state;

    if (source->identity != effect->state.identity) {
        return 0;
    }
    effect->position.x = source->position.x;
    effect->position.y = source->position.y;
    effect->position.z = source->position.z;
    state->phase[0] += D_800A1870 * D_800BE9A4;
    state->phase[1] += D_800A1874 * D_800BE9A4;
    state->phase[2] += 0.25f * D_800BE9A4;
    state->phase[0] = func_15144B68(state->phase[0]);
    state->phase[1] = func_15144B68(state->phase[1]);
    state->phase[2] = func_15144B68(state->phase[2]);
    effect->first = sinf(state->phase[0]) * 243.0f + 780.0f;
    effect->second = sinf(state->phase[1]) * 243.0f + 780.0f;
    effect->alpha = (u32)(sinf(state->phase[2]) * 50.0f + 200.0f);
    return 1;
}

/* Only the payload's identity word and saved key are exposed. */
typedef struct {
    s32 value;
    u8 key;
} IdentityEvent11C2B0;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    s32 first, second;
    u8 firstKey, secondKey;
} IdentitySwap;

/* Retarget an embedded identity, or release its owner for a matching event. */
void func_150F1020(u8 *owner, s32 eventAddress, u8 command) {
    IdentityEvent11C2B0 *state = (IdentityEvent11C2B0 *)(owner + 0xA8);
    u8 *event = (u8 *)eventAddress;
    s32 code = command;

    if (command == 0x2D) {
        const IdentitySwap *swap = (const IdentitySwap *)event;
        s32 first;

        if (state->value == (first = swap->first)) {
            state->value = swap->second;
            state->key = swap->secondKey;
        } else if (state->value == swap->second) {
            state->value = first;
            state->key = swap->firstKey;
        }
    } else if (code == 0 || code == 0x43) {
        s32 source = *(s32 *)event;
        if (source == state->value || state->key == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}

typedef struct {
    void *source;
    u8 sourceByte;
    u8 reserved[3];
    f32 value;
    EffectRayVector position;
} EffectPositionPayload;
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);

/* Capture the source position and attach the complete payload to an effect. */
void func_150F10D4(void *source) {
    EffectPositionPayload payload;
    u8 *effect;
    payload.source = source;
    payload.sourceByte = ((u8 *)source)[0x3B];
    payload.value = 0.0f;
    payload.position.x = *(f32 *)((u8 *)source + 0x14);
    payload.position.y = *(f32 *)((u8 *)source + 0x18);
    payload.position.z = *(f32 *)((u8 *)source + 0x1C);
    effect = func_15149130(0x12C, -1, 0x4C, -1, 0, 0x3A, 24, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x28, &payload, 24);
    }
}

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} TrailExtra150F1170;

extern f32 D_800BE9A8;

/* Sample the segment traced by the source since the last callback. */
void func_150F1170(struct260 *record) {
    EffectPositionPayload *state;
    u8 *source;
    EffectRayVector previous;
    f32 dx, dy, dz;
    AttachedEffectDescriptor150F0BEC particle;
    TrailExtra150F1170 extra;
    u8 *created;
    u32 firstFlag;
    f32 t;

    state = (EffectPositionPayload *)((u8 *)record + 0x28);
    source = state->source;
    previous = state->position;
    if (*(u32 *)source == 0 || state->sourceByte != source[0x3B]) {
        record->unkE = -1;
        return;
    }
    state->position.x = *(f32 *)(source + 0x14);
    state->position.y = *(f32 *)(source + 0x18);
    state->position.z = *(f32 *)(source + 0x1C);
    dx = state->position.x - previous.x;
    dy = state->position.y - previous.y;
    dz = state->position.z - previous.z;
    state->value += (0.1090000048f + func_150ADA68() * 0.2840000093f) * D_800BE9A4;
    if (state->value > 1.0f) {
        f32 zero = 0.0f;
        extra.depth = 0.986371994f;
        particle.mode1D = 0x6C;
        particle.mode08 = 0x5103;
        particle.flags = 0x200005;
        particle.enabled1E = 35;
        particle.opacity20 = 7;
        particle.renderFlags = 0x90DE07;
        particle.startCallback = 8;
        particle.transformCallback = 6;
        particle.updateCallback = 32;
        particle.callback63 = -1;
        particle.field04 = 0;
        particle.field0C = 0;
        particle.field10 = 0;
        particle.callback64 = -1;
        particle.callback65 = 0;
        particle.enabled22 = 35;
        particle.color14 = 221;
        particle.color15 = 211;
        particle.color16 = 205;
        particle.color17 = 255;
        particle.color18 = 87;
        particle.color19 = 85;
        particle.color1A = 90;
        particle.color1C = 255;
        particle.velocity.x = zero;
        particle.velocity.y = zero;
        particle.velocity.z = zero;
        particle.scale = 1.029834032f;
        do {
            t = func_150ADA68();
            particle.position.x = dx * t + previous.x;
            particle.position.y = dy * t + previous.y;
            particle.position.z = dz * t + previous.z;
            particle.acceleration.x = dx * D_800BE9A8 * 0.3330000043f;
            particle.acceleration.y = dy * D_800BE9A8 * 0.3330000043f;
            particle.acceleration.z = dz * D_800BE9A8 * 0.3330000043f;
            extra.first = func_150ADA20() & 255;
            extra.second = func_150ADA20() & 255;
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 39.0f;
            extra.offsetY = func_150ADA68() * 39.0f;
            particle.field54 = func_150ADA68() * 0.5139999986f + 0.6560000181f;
            particle.renderFlags &= ~0xC0U;
            firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
            particle.renderFlags |= ((func_150ADA20() & 1U) ? 0x40 : 0) | firstFlag;
            particle.color1B = func_150ADA20() % 71U + 80;
            particle.lifetime = func_150ADA20() % 31U + 60;
            particle.width = particle.height = func_150ADA68() * 514.0f + 404.0f;
            created = func_15130280(&particle, 1, NULL, sizeof(extra), record->pad0[12], record->pad0[1]);
            if (created != NULL) {
                memcpy(created + 0xA8, &extra, sizeof(extra));
            }
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}

void func_150F15F8(u8 *arg0, u8 *volatile arg1, volatile u8 arg2) {
    u8 *target = arg0 + 0x28;

    if (arg2 == 0x43) {
        u8 *word_owner = arg1;
        u8 *byte_owner = arg1;

        if ((*(s32 *)word_owner == *(s32 *)target) ||
            (target[4] == byte_owner[4])) {
            func_1516972C((struct102 *)arg0);
        }
    } else {
        func_15149514((s32)arg1, arg2, (s32)target,
                      (s32)(target + 4), (s32)arg0);
    }
}

// Matched with guarded identity-comparison register normalization.
void func_150F1684(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *target = arg0 + 0x18;

    if (arg2 == 0x43) {
        if ((*(s32 *)arg1 == *(s32 *)target) || (target[4] == arg1[4])) {
            func_1516972C((struct102 *)arg0);
        }
    }
}

typedef union { u16 pair; u8 masks[2]; } SideMasks150F16DC;
extern struct17 D_800A168C[2][4][2], D_800A174C[2][4][2];
extern u8 D_800A180C[2][2];
extern SideMasks150F16DC D_800A1810;
extern f32 D_800A1898, D_800A189C, D_800A18A0, D_800A18A4, D_800A18A8, D_800A18AC, D_800A18B0, D_800A18B4;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void *func_15102B38(struct127 *, u8, struct17 *, struct17 *, f32 *, s16, u8,
                   f32, struct17 *, u8, s32, s16, u8, s32);

/* Transform the selected side offset, then submit both effects. The joint
 * selector is read again after the first submission. Keep the RNG sequence
 * intact even though the second integer draw at the end is discarded. */
void func_150F16DC(struct127 *owner, u8 side, u8 variant, u8 channel, s32 context) {
    struct17 point;
    u8 special;
    SideMasks150F16DC masks;

    struct17 *input;
    struct17 *output;
    Header header;
    Header2 position;
    f32 parameters[2];
    volatile u32 discarded;
    u8 *joint;
    u32 first;

    /* Address both arguments through their home slots for IDO. */
    joint = (u8 *)&owner;
    if (*(struct127 **)joint == NULL || variant >= 4) return;
    joint = &side;
    if (*joint >= 2) return;
    if (owner->id == 0x23) {
        special = 1;
    } else {
        masks = D_800A1810;
        if (owner->unk94 & masks.masks[side]) return;
        special = 0;
    }
    if (owner->unk1D4 == NULL) return;
    input = &D_800A168C[special][variant][side];
    output = &point;
    joint = &D_800A180C[special][side];
    func_15145EA4(&input, &output, (u8 *)owner->unk1D4 + *joint * 64, 1);
    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 5 + 4;
    header.unk4 = 0;
    position.unk0 = point.unk0;
    position.unk4 = point.unk4;
    position.unk8 = point.unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 51 + 80, 255, 255, 255, 255, 0, 0, channel, context);
    parameters[1] = (func_150ADA68() * D_800A1898 + D_800A189C) * D_800A18A0;
    parameters[0] = (func_150ADA68() * D_800A18A4 + D_800A18A8) * D_800A18AC;
    first = func_150ADA20();
    discarded = func_150ADA20();
    func_15102B38(owner, *joint, &D_800A168C[special][variant][side],
                  &D_800A174C[special][variant][side], parameters, first % 6 + 8, 255,
                  func_150ADA68() * D_800A18B0 + D_800A18B4, &point, 255, 0, -1, channel, context);
}

typedef struct { u16 values[3]; } PhaseRates;
extern PhaseRates D_80088B00;
extern s16 D_800CC298[];
extern s32 D_800BE9E4;
extern f32 D_800A18E8, D_800A18EC, D_800A18F0;
f32 cosf(f32);
/* Advance the shared phase and scale the actor's three matrix axes. */
void func_150F1A00(u8 *actor) {
    PhaseRates rates = D_80088B00;
    s32 kind = 0;
    u32 flags = *(u32 *)(actor + 0x2e4);
    f32 *matrix;
    f32 scale;
    u32 row, col;
    if ((flags & 3) == 3) kind = 1;
    if ((flags & 12) == 12) kind = 2;
    D_800CC298[10] = (s16)((u32)(s32)D_800CC298[10] + (u32)rates.values[kind] * (u32)D_800BE9E4);
    scale = ((cosf((f32)D_800CC298[10] * D_800A18E8) + 1.0f) * 0.5f * D_800A18EC) + D_800A18F0;
    matrix = (f32 *)(*(u32 *)(actor + 0x1d4) + 0xf80);
    for (row = 0; row < 3; row++) { for (col = 0; col < 3; col++) matrix[col] *= scale; matrix += 4; }
}

extern u16 D_800CC354[];
extern s16 D_800CC298[];
extern s32 D_800BE9E4;
extern f32 D_800A18F4, D_800A18F8;
/* Update the shared coordinate and emit six (x, y) halfword pairs. */
u8 *func_150F1B48(u8 *output, s32 slot) {
    s16 *packet = (s16 *)output;
    s32 delta, next, i;
    s32 active;
    if (*(u16 *)((u8 *)D_800CC354 + (u32)slot * 0x32c) == 0x21) active = 1;
    else active = 0;
    delta = (s32)((u32)D_800BE9E4 * 0x222u);
    if (active != 0) {
        next = (s32)((u32)(s32)D_800CC298[9] - (u32)delta);
        if (D_800A18F4 < (f32)next) D_800CC298[9] = (s16)next;
        else D_800CC298[9] = -0x1999;
    } else {
        next = (s32)((u32)(s32)D_800CC298[9] + (u32)delta);
        if ((f32)next < D_800A18F8) D_800CC298[9] = (s16)next;
        else D_800CC298[9] = 0x1555;
    }
    /* The output may overlap the shared coordinate: snapshot before each next x. */
    packet[0] = 0xb2;
    next = D_800CC298[9];
    packet[2] = 0xb8;
    packet[1] = (s16)next;
    for (i = 2; i < 6; i++) {
        next = D_800CC298[9];
        packet[i * 2] = (s16)(0xb2 + i * 6);
        packet[i * 2 - 1] = (s16)next;
    }
    packet[11] = D_800CC298[9];
    return output + 24;
}

void func_150F1CB0(u8 *arg0) {
    if (*(u16 *) (arg0 + 0x84) == 0x14) {
        arg0[0x68] = 0x1B;
    } else {
        arg0[0x68] = 0xC;
    }

    arg0[0x69] = 0x13;
    if ((*(u32 *) (arg0 + 0x2E4) & 3) == 3) {
        arg0[0x69] = 0x14;
    }
    if ((*(u32 *) (arg0 + 0x2E4) & 0xC) == 0xC) {
        arg0[0x69] = 0x17;
    }
}

typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread, alternateChance;
    u8 identity;
} ExtendedPointConfiguration161520;
typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfiguration15152190;
typedef struct { s32 kind; u16 value; u8 command; s32 count; } PointModifier161520;
extern s32 D_800A18C0[], D_800A18D8[];
extern f32 D_800A18CC[], D_800A18E0[];
extern f32 D_800A18FC, D_800A1900, D_800A1904, D_800A1908;
extern f32 D_800A190C, D_800A1910, D_800A1914, D_800A1918;
void func_151D5404(f32 *, f32, f32, f32, s32, s32, u8, s32);
void func_151D5334(f32 *, f32, f32, f32, s32, u8, s32);
void func_151D5514(f32 *, u8, s32);
void func_151D3FF4(f32 *, u8, s32);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1515080C(ExtendedPointConfiguration161520 *, s32 *, f32 *, s32,
    PointModifier161520 *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(BurstConfiguration15152190 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Raise the effect origin before submitting the position, sound and burst requests. */
void func_150F1D10(struct127 *actor, u8 channel, s32 context) {
    union { struct17 point; f32 v[3]; } origin;
    f32 scale;
    ExtendedPointConfiguration161520 points;
    BurstConfiguration15152190 models;

    if (actor == NULL) return;
    origin.v[0] = actor->x_position;
    origin.v[1] = actor->y_position + 20.0f;
    origin.v[2] = actor->z_position;
    scale = (actor->xz_scale + actor->y_scale) * 0.5f;
    func_151D5404(origin.v, 506.0f, 1013.0f, 0.00098716683f, 15, 20, channel, context);
    func_151D5334(origin.v, 506.0f, 1013.0f, 0.00098716683f, 5, channel, context);
    func_151D5514(origin.v, channel, context);
    func_10010F88((func_150ADA20() & 8) + 0x2B6, 0x7FFF, 0, 0, 0,
                  (s32)origin.v[0], (s32)origin.v[1], (s32)origin.v[2], 4000, 6000);
    func_151D3FF4(origin.v, channel, context);
    {
        /* Sample the scale before drawing the unsigned radius. */
        f32 randomScale = func_150ADA68();
        func_151541B8(origin.v, randomScale * 4.0f + 12.0f, 1.6409999f,
                      ((u32)func_150ADA20() % 56U) + 200U, 0.0f, channel, context);
    }

    points.count = 3;
    points.countRange = 0;
    points.position = origin.point;
    points.angle = 0;
    points.angleRange = 255;
    points.pitch = -64;
    points.pitchRange = 44;
    points.speed = 30.0f;
    points.speedRange = 20.0f;
    points.vertical = D_800A18FC;
    points.verticalRange = D_800A1900;
    points.lifetime = 60;
    points.lifetimeRange = 20;
    points.scale = (f32)1 * scale;
    points.scaleRange = (f32)0 * scale;
    points.spread = D_800A1904;
    points.alternateChance = 0.0f;
    points.identity = 12;
    func_1515080C(&points, D_800A18C0, D_800A18CC, 3, NULL, 0, 0, 1, -1,
                  NULL, 0.0f, 0, 0, channel, context);

    models.count = 5;
    models.countRange = 3;
    models.position = origin.point;
    models.angle = 0;
    models.angleRange = 255;
    models.pitch = -64;
    models.pitchRange = 30;
    models.speed = 25.0f;
    models.speedRange = 15.0f;
    models.vertical = D_800A1908;
    models.verticalRange = D_800A190C;
    models.lifetime = 70;
    models.lifetimeRange = 20;
    models.scale = D_800A1910;
    models.scaleRange = D_800A1914;
    models.spread = D_800A1918;
    func_15152190(&models, D_800A18D8, D_800A18E0, 2, 0.0f, 0, channel, context);
}

extern struct127 D_800CC2D0[26];
extern u8 D_800D98F0;
extern s32 D_800BE9E4;
extern f32 D_800A191C;
void func_100114D0(s32,s32,s32,s32,s32,s32,s32*,s32*,s32*);
u16 func_10010F30(s32,u16,u8,s16,u8);
/* Preserve the quartic position threshold and the shared byte cooldown. */
void func_150F20F0(s32 index) {
    f32 x;
    f32 z;
    s32 output0;
    s32 output1;
    s32 output2;
    s32 soundId;
    x = D_800CC2D0[index].x_position;
    z = D_800CC2D0[index].z_position;
    x *= x;
    z *= z;
    x = x*x + z*z;
    if (D_800D98F0 != 0) {
        if (D_800BE9E4 < D_800D98F0) {
            D_800D98F0 = (u8)((u32)D_800D98F0 - (u32)D_800BE9E4);
        } else {
            D_800D98F0 = 0;
        }
    } else if (x > D_800A191C) {
        func_100114D0(0,(s32)D_800CC2D0[index].y_position,0,32767,20000,19000,&output0,&output1,&output2);
        output0 = (s32)((u32)output0 + 128);
        D_800D98F0 = (func_150ADA20() & 127) + 128;
        /* Read the retained output only after the final random draw. */
        soundId = (u32)func_150ADA20()%3 + 108;
        func_10010F30(soundId,24000,(u8)output0,0,0);
    }
}

/* Transform a random horizontal offset through the actor's matrix and submit it. */
void func_150F2230(struct127 *actor, u8 kind, s32 flags) {
    struct17 offset;
    struct17 point;

    if (actor->unk1D4 != 0 && (actor->unk74 & 0xF) != 0xF) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
        func_15143874((u8)func_150ADA20(), 100.0f, &offset.unk0, &offset.unk8);
        func_15143134((f32 *)&offset, (f32 *)&point, (u8 *)((u32)actor->unk1D4 + 0x4C0));
        func_151C329C(&point, kind, flags);
    }
}

/* Keep the existing literal pool offsets stable for the other callbacks. */
typedef struct {
    u8 *source;
    f32 accumulator;
} RingEmitterState;

typedef struct {
    vertex position;
    s16 life, type;
    s32 kind;
    u8 reserved14, count;
    u8 tail[6];
} RingEmitterHeader;

typedef struct {
    f32 decayValue;
    vertex velocity;
    f32 accelerationY;
    u8 flags, mode, rate, red, green, blue, alpha, reserved1B;
    u8 fields1C[6], reserved22[2];
    s32 field24, field28;
    s16 limitBefore, lifetimeScale, decayBefore;
    u8 decayStopped, reserved33;
    f32 decayFactor;
    s8 callback, decayCallback;
    u8 reserved3A[2];
} RingEmitterParameters;
extern f32 D_800A1824;
void func_15143794(s16, s16, f32, vertex *);
void *func_1515C2F0(u8 *, u8 *, void *, s32, u8, s32);

/* Accumulate ring emissions even when the source suppresses their creation. */
void func_150EFB80(struct260 *record) {
    f32 draw;
    u32 heading, pitch;
    RingEmitterHeader header;
    RingEmitterParameters parameters;
    RingEmitterState *state;

    state = (RingEmitterState *)((u8 *)record + 0x28);
    draw = func_150ADA68();
    state->accumulator += (364.0f + draw * 300.0f) * D_800A1824;
    if (state->accumulator > 1.0f) {
        if (state->source[0x128] & 1) {
            header.position = *(vertex *)(state->source + 0x40);
            header.type = 5;
            header.kind = 10;
            parameters.flags = 4;
            parameters.mode = 2;
            parameters.rate = 3;
            parameters.red = 157;
            parameters.green = 114;
            parameters.blue = 46;
            parameters.reserved1B = 0;
            parameters.fields1C[0] = 0;
            parameters.fields1C[1] = 0;
            parameters.fields1C[2] = 0;
            parameters.fields1C[3] = 255;
            parameters.fields1C[4] = 3;
            parameters.fields1C[5] = 36;
            parameters.field24 = 0x200005;
            parameters.field28 = 0x60600;
            parameters.limitBefore = 12;
            parameters.lifetimeScale = 21;
            parameters.decayBefore = 1;
            parameters.decayStopped = 0;
            parameters.decayFactor = 1.0f;
            parameters.callback = -1;
            parameters.decayCallback = 0;
            do {
                header.count = func_150ADA20() % 3U + 3;
                header.life = (func_150ADA20() & 15) + 40;
                parameters.decayValue = func_150ADA68() * 10.0f + 22.0f;
                heading = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794(heading & 255, pitch % 31U - 55, func_150ADA68() * 15.0f + 25.0f,
                              &parameters.velocity);
                parameters.accelerationY = (func_150ADA68() * 740.0f + (-1761.0f)) * 0.001f;
                parameters.alpha = func_150ADA20() % 101U + 155;
                func_1515C2F0((u8 *)&header, NULL, &parameters, 0, record->pad0[12], record->pad0[1]);
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        } else {
            do {
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
