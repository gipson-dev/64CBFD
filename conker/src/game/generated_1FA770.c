#include <ultra64.h>
#include "structs.h"
void func_1516972C(struct102 *);
typedef struct { s32 a, b, c; } ThreeWord1FA770;

extern f32 D_800AAF9C[][3];
extern f32 D_800BE9A4;

/* Recovered effect callbacks from asm/1FA770.s. */

s32 func_151D10E4(u8 *, void *, u8);
void func_151D13E0(u8 *);

typedef struct {
    void *source;
    s32 value;
    s32 zero;
    u8 selector;
    u8 reserved[3];
} EffectRecordPayload;
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    u8 *source;
    s32 identity;
    u8 *effect;
    u8 variant;
    u8 reservedD[3];
} EffectLinkRecord151CD3CC;
typedef struct {
    u8 reserved0;
    u8 sourceKind;
    u8 reserved2[10];
    u8 ownerMode;
    u8 reservedD[27];
    EffectLinkRecord151CD3CC link;
} EffectLinkOwner151CD3CC;
extern f32 D_800AAFB4, D_800AAFB8, D_800AAFBC;
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);

typedef struct { s16 x, y, z, width, height; } EffectSource151CD4C0;
typedef struct {
    f32 width0, width1, zero08, zero0C, parameter10, parameter14;
    f32 x, z, zero20, width24, width28, zero2C, parameter30;
    f32 width34, lower38, lower3C, zero40, y;
    s32 identity;
    u8 variant, reserved4D[3];
} EffectPayload151CD4C0;
typedef struct {
    struct17 position;
    s16 lifetime, parameter;
    s32 kind;
    u8 mode, selector, reserved16[2];
    s32 zero18;
} EffectRequest151CD4C0;
u8 *func_151CD4C0(u8 *, u8, s32, u8, s32);

void func_151CE47C(u8 *);

/* Capture record state, attach the payload and return the allocated effect. */
void *func_151CD2C0(void *source, u8 variant, s32 parameter) {
    u8 *effect;
    EffectRecordPayload payload;
    payload.source = source;
    payload.value = *(s32 *)((u8 *)source + 0x18);
    payload.zero = 0;
    payload.selector = *(s32 *)((u8 *)source + 0x1C);
    effect = func_15149130(300, -1, -1, -1, 0, 30, 16, variant, parameter);
    if (effect != 0) {
        memcpy(effect + 0x28, &payload, 16);
    }
    return effect;
}

void func_151CD35C(s32 arg0) {
    s32 value;

    if ((arg0 >= 0) && (arg0 < 4)) {
        value = arg0;
        func_151494E0(&value, 0x17);
    }
}

void func_151CD394(s32 arg0) {
    s32 value;

    if ((arg0 >= 0) && (arg0 < 4)) {
        value = arg0;
        func_151494E0(&value, 0x18);
    }
}

/* Create, retire or detach the linked effect selected by an event command. */
void func_151CD3CC(EffectLinkOwner151CD3CC *owner, s32 *identity, u8 command) {
    EffectLinkRecord151CD3CC *link = &owner->link;

    if (command == 0x17) {
        if (link->identity == *identity && link->effect == 0) {
            link->effect = func_151CD4C0(
                link->source, link->variant, link->identity,
                owner->ownerMode, owner->sourceKind);
            link->source[0x14] = 0;
        }
    } else if (command == 0x18) {
        if (link->identity == *identity && link->effect != 0) {
            func_151CE47C(link->effect);
        }
    } else if (command == 0x23 && link->identity == *identity) {
        link->effect = 0;
        link->source[0x14] = 1;
    }
}

/* Create the linked effect and copy its eighty-byte payload on success. */
u8 *func_151CD4C0(u8 *sourceBytes, u8 variant, s32 identity, u8 channel, s32 context) {
    u8 *effect;
    EffectRequest151CD4C0 request;
    EffectPayload151CD4C0 payload;
    EffectSource151CD4C0 *source = (EffectSource151CD4C0 *)sourceBytes;

    f32 width = source->width;

    request.selector = 35;
    request.position.unk0 = source->x;
    request.position.unk4 = source->y + source->height;
    request.position.unk8 = source->z;
    request.lifetime = 300;
    request.parameter = 52;
    request.kind = 11;
    payload.width0 = width * 0.125f;
    payload.width1 = width * 0.125f;
    payload.parameter10 = D_800AAFB4;
    payload.parameter14 = D_800AAFB8;
    payload.zero08 = 0.0f;
    payload.zero0C = 0.0f;
    payload.x = request.position.unk0;
    payload.z = request.position.unk8;
    payload.width24 = width * 0.875f;
    payload.width34 = payload.width24;
    payload.width28 = width * 0.0625f;
    payload.zero2C = 0.0f;
    payload.parameter30 = D_800AAFBC;
    payload.zero40 = 0.0f;
    payload.identity = identity;
    payload.lower38 = -16384.0f;
    payload.lower3C = -16384.0f;
    payload.zero20 = 0.0f;
    payload.y = source->y;
    payload.variant = variant;
    request.zero18 = 0;
    request.mode = 7;
    effect = func_15147A80(&request, 80, 28, 9, 9, 9, 0, 0, NULL, channel, context);
    if (effect != NULL) {
        memcpy(*(void **)(effect + 0x98), &payload, 80);
    }
    return effect;
}


extern f32 D_800AAFC0, D_800AAFC4;
typedef struct { f32 retained00, position, retained08, velocity; u8 retained10[12]; } MotionRingEntry151CD674;
typedef struct { u8 retained00[0x44]; f32 threshold; } MotionRingLimit151CD674;
typedef struct {
    u8 retained00[0x10]; ThreeWord1FA770 source; u8 retained1C[2]; u16 flags;
    u8 retained20[5]; u8 capacity; u8 retained26[6]; s8 count, current, end;
    u8 retained2F[0x25]; ThreeWord1FA770 output; u8 retained60[0x34];
    MotionRingEntry151CD674 *entries; MotionRingLimit151CD674 *limit;
} MotionRingOwner151CD674;

/* Integrate ring entries, retire those below the limit, and publish position. */
s32 func_151CD674(MotionRingOwner151CD674 *owner) {
    MotionRingEntry151CD674 *entries = owner->entries, *entry;
    MotionRingLimit151CD674 *limit = owner->limit;
    s32 index, current;
    f32 step, velocity, threshold;
    if (owner->count < 2 && (owner->flags & 8)) return 0;
    index = owner->end;
    current = owner->current;
    while (index != current) {
        index--;
        if (index < 0) index = owner->capacity - 1;
        entry = &entries[index];
        step = D_800BE9A4;
        velocity = entry->velocity;
        entry->position += velocity * step + D_800AAFC4 * (step * step);
        entry->velocity = velocity + D_800AAFC0 * D_800BE9A4;
        threshold = limit->threshold;
        if (entry->position < threshold) {
            while (index != current) {
                owner->current = current + 1;
                current = owner->current;
                if (current == owner->capacity) {
                    owner->current = 0;
                    current = owner->current;
                }
                owner->count = owner->count - 1;
            }
            entries[current].position = limit->threshold;
        }
        current = owner->current;
    }
    owner->output = owner->source;
    return 1;
}

void func_151CE47C(u8 *arg0) {
    *(u8 *)(arg0 + 0x30) = 0;
    *(u16 *)(arg0 + 0x1E) &= ~2;
    *(u16 *)(arg0 + 0x1E) |= 8;
}

void func_151CE49C(u8 *arg0) {
    s32 value;
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    value = *(s32 *) (temp_v0 + 0x48);
    func_151494E0(&value, 0x23);
    func_151478F4(arg0);
}

void func_151CE4DC(u8 *arg0) {
    s32 value;
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    value = *(s32 *) (temp_v0 + 0x48);
    func_151494E0(&value, 0x23);
    func_15147928(arg0);
}

typedef struct HeightEntry151CE51C { u8 prefix[4]; f32 height; u8 rest[20]; } HeightEntry151CE51C;
typedef struct HeightOwner151CE51C {
    u8 prefix[0x1E]; u16 flags; u8 pad20[5]; u8 count25; u8 pad26[6];
    s8 count, current, previous; u8 pad2F[0x65]; HeightEntry151CE51C *entries;
} HeightOwner151CE51C;
void *func_151CE634(void *);
void func_1515C1A0(struct127 *, struct17 *, f32 *, f32 *);
s32 func_1505D024(struct127 *, s32, u16, s32);
/* Dispatch the event when the actor reaches the selected height boundary. */
void func_151CE51C(struct127 *actor, u8 *event) {
    struct17 position;
    f32 radius;
    f32 height;
    HeightOwner151CE51C *owner;
    s32 index;
    HeightEntry151CE51C *entries;
    f32 boundary;
    f32 limit;
    f32 centerY;
    f32 extent;
    s32 command;
    owner = func_151CE634(*(void **)(event + 0x18));
    if (owner != NULL) {
        func_1515C1A0(actor, &position, &radius, &height);
        if (owner->flags & 8) {
            if (owner->count > 0) {
                index = owner->previous - 1;
                if (index < 0) index = owner->count25 - 1;
                centerY = position.unk4;
                extent = height;
                boundary = centerY - extent;
                entries = owner->entries;
                limit = entries[index].height;
                command = 0x60019;
                if (boundary <= limit) {
                    func_1505D024(actor, command, 0, -1);
                }
            }
        } else {
            if (owner->count > 0) {
                centerY = position.unk4;
                extent = height;
                boundary = centerY + extent;
                entries = owner->entries;
                limit = entries[owner->current].height;
                command = 0x60019;
                if (limit <= boundary) {
                    func_1505D024(actor, command, 0, -1);
                }
            }
        }
    }
}


extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern s32 D_800A5760[2];

/* Find the first type-11 node whose associated payload names this context. */
void *func_151CE634(void *context) {
    u8 phase;
    u8 *row;
    void **column;
    void *node;

    for (phase = 0; phase < 2; phase++) {
        row = D_800DCE50;
        column = (void **)(row + D_800A5760[phase] * 4);
        do {
            node = *column;
            while (node != 0) {
                if (*(s32 *)((u8 *)node + 0x20) == 11 &&
                    *(void **)((u8 *)*(void **)((u8 *)node + 0x98) + 0x48) == context) {
                    return node;
                }
                node = *(void **)((u8 *)node + 8);
            }
            row += 0x1A0;
            column = (void **)((u32)column + 0x1A0);
        } while (row != (u8 *)&D_800DD190);
    }
    return 0;
}

s32 func_151CEA20(f32 *arg0) {
    f32 acceleration = arg0[0x40 / 4];
    f32 velocity = arg0[0x44 / 4];

    arg0[0x44 / 4] = velocity + acceleration * D_800BE9A4;
    arg0[0x38 / 4] += (velocity + acceleration * 0.5f * D_800BE9A4) * D_800BE9A4;
    arg0[0x50 / 4] += arg0[0x4C / 4] * D_800BE9A4;
    if (arg0[0x50 / 4] > 1.0f) {
        arg0[0x50 / 4] = 1.0f;
    }
    return 1;
}

typedef struct {
    u8 *owner; u8 identity; u8 pad05[3]; u8 *attachment;
    f32 first, second, third, fourth; u8 flags; u8 pad1D[3]; f32 extent, velocity;
} LinkedEffectPayload151CEAAC;
/* The helper copies 28 bytes, including the untouched request tail. */
typedef struct {
    f32 position[3]; s16 lifetime, mode; s32 active; u8 kind, count; u8 untouched16[2]; u8 untouched18[4];
} LinkedEffectRequest151CEAAC;
extern f32 D_800AB008;
f32 func_150ADA68(void);
s32 func_151CEC10(f32 *, u8 *, u8 *);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
/* Construct a linked effect and copy its captured payload on success. */
u8 *func_151CEAAC(u8 *owner, u8 *attachment, u8 mode, u8 channel, s32 context) {
    LinkedEffectRequest151CEAAC request;
    LinkedEffectPayload151CEAAC payload;
    u8 *effect;
    s32 effectFlags;
    request.count = 25;
    request.lifetime = 300;
    request.mode = 16;
    request.active = 17;
    request.kind = 3;
    payload.owner = owner;
    if (owner != NULL) payload.identity = owner[0x3b];
    else payload.identity = 0;
    payload.second = 1.0f;
    payload.fourth = 1.0f;
    payload.attachment = attachment;
    payload.first = 0.0f;
    payload.third = 0.0f;
    if (mode) effectFlags = 2; else effectFlags = 0;
    payload.flags = effectFlags;
    payload.extent = func_150ADA68() * 400.0f + 400.0f;
    payload.velocity = (func_150ADA68() * 2.0f) * D_800AB008;
    if (func_151CEC10(request.position, owner, attachment) == 0) {
        request.position[0] = 0.0f;
        request.position[1] = 0.0f;
        request.position[2] = 0.0f;
    }
    effect = func_15147A80(&request, 0x28, 0x28, 0, 15, 15, 0, 0, NULL, channel, context);
    if (effect != NULL) memcpy(*(void **)(effect + 0x98), &payload, 0x28);
    return effect;
}



s32 func_151CEC10(f32 *arg0, u8 *arg1, u8 *arg2) {
    if (arg2 != 0) {
        *(ThreeWord1FA770 *) arg0 = *(ThreeWord1FA770 *) (arg2 + 0x40);
    } else {
        arg0[0] = *(f32 *) (arg1 + 0x14);
        arg0[1] = *(f32 *) (arg1 + 0x18);
        arg0[2] = *(f32 *) (arg1 + 0x1C);
    }
    return 1;
}

typedef struct {
    f32 x, y, z, segmentLength;
    u8 retained10[4];
    f32 waveOffset;
    u8 retained18[16];
} PathHistoryRecord151CF120;

typedef struct {
    u8 retained00[0x20];
    f32 lengthLimit;
    f32 wavePhase;
} PathHistoryState151CF120;

typedef struct {
    u8 retained00[0x25];
    u8 capacity;
    u8 retained26[6];
    s8 activeCount, first, last;
    u8 retained2F[0x65];
    PathHistoryRecord151CF120 *records;
    PathHistoryState151CF120 *state;
} PathHistoryOwner151CF120;

extern f32 D_800AB014, D_800AB018, D_800AB01C;
f32 sinf(f32);

/* Clip old path segments, update their wave offsets and advance the phase.
 * Keep the byte-pointer dispatcher API and capture the two typed child pointers.
 * Reverse wave iteration includes the first retained record. */
s32 func_151CF120(u8 *base) {
    PathHistoryState151CF120 *state = (*(PathHistoryState151CF120 **)(base + 0x98));
    PathHistoryRecord151CF120 *records = (*(PathHistoryRecord151CF120 **)(base + 0x94));
    PathHistoryRecord151CF120 *current;
    PathHistoryRecord151CF120 *previous;
    s32 index, currentIndex, waveIndex;
    f32 accumulated, limit, length, fraction;
    f32 currentX, currentY, currentZ;
    f32 previousX, previousY, previousZ;
    f32 amplitude, phase, phaseScale, amplitudeScale;

    if ((*(s8 *)(base + 0x2C)) >= 2) {
        index = (*(s8 *)(base + 0x2E)) - 1;
        accumulated = 0.0f;
        if (index < 0) index = base[0x25] - 1;
        if (index != (*(s8 *)(base + 0x2D))) {
            limit = state->lengthLimit;
            do {
                currentIndex = index;
                index--;
                if (index < 0) index = base[0x25] - 1;
                current = &records[currentIndex];
                length = current->segmentLength;
                accumulated += length;
                if (limit < accumulated) {
                    if (0.0f != length) {
                        previous = &records[index];
                        currentX = current->x;
                        currentY = current->y;
                        currentZ = current->z;
                        previousX = previous->x;
                        previousY = previous->y;
                        previousZ = previous->z;
                        fraction = (accumulated - limit) / length;
                        previous->x = previousX - (previousX - currentX) * fraction;
                        previous->y = previousY - (previousY - currentY) * fraction;
                        previous->z = previousZ - (previousZ - currentZ) * fraction;
                        current->segmentLength *= 1.0f - fraction;
                    }
                    while (index != (*(s8 *)(base + 0x2D))) {
                        (*(s8 *)(base + 0x2D))++;
                        if ((*(s8 *)(base + 0x2D)) == base[0x25]) (*(s8 *)(base + 0x2D)) = 0;
                        (*(s8 *)(base + 0x2C))--;
                    }
                    limit = state->lengthLimit;
                    accumulated = limit;
                }
            } while (index != (*(s8 *)(base + 0x2D)));
        }
    }
    if ((*(s8 *)(base + 0x2C)) >= 2) {
        phaseScale = D_800AB014;
        amplitude = 0.0f;
        phase = state->wavePhase;
        amplitudeScale = D_800AB018;
        waveIndex = (*(s8 *)(base + 0x2E));
        do {
            waveIndex--;
            if (waveIndex < 0) waveIndex = base[0x25] - 1;
            current = &records[waveIndex];
            current->waveOffset = sinf(phase) * amplitude;
            length = current->segmentLength;
            amplitude += length * amplitudeScale;
            phase += length * phaseScale;
        } while (waveIndex != (*(s8 *)(base + 0x2D)));
    }
    state->wavePhase += D_800AB01C * D_800BE9A4;
    return 1;
}

void func_151CF844(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *target = *(u8 **) (arg0 + 0x98);

    if (*(s32 *) target != 0) {
        func_15169850(arg1, arg2, (s32) target, (s32) (target + 4), (s32) arg0);
    }
}

typedef struct { f32 coordinates[3]; } SurfaceSpawnPoint151CF898;
typedef struct { SurfaceSpawnPoint151CF898 point; f32 zero; } SurfaceSpawnPayload151CF898;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
extern f32 D_800AB020, D_800AB024;
extern HeightResult71820 D_800D9860;
f32 *func_15144B34(s32);
f32 func_15144AA8(s32);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
s32 func_150ADA20(void);

/* Sample a point around the attached actor and spawn a surface effect.
 * Sequence providers before loading the mutable values they can update. */
void func_151CF898(u8 *owner, f32 height, f32 lowerBound) {
    u8 *attachment;
    SurfaceSpawnPoint151CF898 point;
    f32 *origin;
    f32 heading;
    f32 angle;
    f32 radius;
    SurfaceSpawnPayload151CF898 packet;
    u8 *created;

    attachment = *(u8 **)(owner + 0x318);
    if (attachment != NULL) {
        heading = func_150ADA68();
        if (heading < D_800AB020) {
            origin = func_15144B34(attachment[0x23D]);
            heading = func_15144AA8(attachment[0x23D]);
            angle = func_150ADA68();
            angle = angle * 80.0f + (heading - 40.0f);
            angle *= D_800AB024;
            radius = func_150ADA68() * 2000.0f;
            heading = sinf(angle);
            point.coordinates[0] = origin[0] - heading * radius;
            point.coordinates[1] = height;
            heading = cosf(angle);
            point.coordinates[2] = origin[2] - heading * radius;
            if (func_15046C80(point.coordinates, 0, lowerBound, &D_800D9860)) {
                point.coordinates[1] = D_800D9860.height;
                packet.point = point;
                packet.zero = 0.0f;
                created = (u8 *)func_15149130((s16)((u32)func_150ADA20() % 131U + 51),
                    -1, 32, -1, 1, 0, sizeof(packet), 255, 1);
                if (created != NULL) {
                    memcpy(created + 0x28, &packet, sizeof(packet));
                }
            }
        }
    }
}

typedef struct HeightActor71820 HeightActor71820;
typedef struct {
    struct17 position;
    f32 gravityBase, gravityRange, thresholdBase, thresholdRange;
    f32 speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 entryBase, entryRange, durationBase, durationRange;
    u8 kind, mode, flags, reserved3B;
    s32 active, first, second, third, fourth, fifth;
    u8 layer, alphaBase, alphaRange, reserved57;
    s32 fadeFlag, fadeAlpha;
    s32 render[7];
    u8 renderMode, renderFlags, reserved7E[2];
    s16 field80, field82;
    u32 field84;
} ActorSpray151D22B0;

typedef union { struct17 point; f32 v[3]; } EffectOrigin151CFA4C;
typedef struct { s32 ids[7]; } EffectResources151CFA4C;
typedef struct {
    f32 factor, parameter04, scaleX, scaleY;
    struct17 rotation;
    f32 base[3], position[3];
    vertex velocity;
    f32 rateX, rateY, rateZ, parameter4C;
    u32 flags;
    s16 lifetime;
    u16 resource;
    u8 mode, reserved59[3];
    s32 value5C;
    u8 alpha, kind, layer, selector;
    u8 fields64[4], field68, reserved69, field6A, reserved6B;
    struct127 *owner;
    u8 ownerId, reserved71;
    s16 field72, field74;
    u8 tail[6];
} EffectPiece151CFA4C;
typedef struct {
    s32 countBase, countRange;
    f32 origin[3];
    s16 firstBase, firstRange, secondBase, secondRange;
    f32 limit;
    f32 scaleBase, scaleRange;
    s16 durationBase, durationRange;
    u8 kind, reserved2D[3];
} SurfaceEffect15150D1C;

extern f32 D_800AAEEC[][3];
extern EffectResources151CFA4C D_800AAF40;
void func_1503F404(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15143134(f32 *, f32 *, u8 *);
void func_15143794(s16, s16, f32, vertex *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_15151A38(void *, u8, s32);
void func_15150D1C(SurfaceEffect15150D1C *, u8, s32);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_151A9834(f32 *, f32, f32, HeightResult71820 *, s32, u8, u8 *, u8, s32);

/* Emit seven pieces in actor space before the spray and two surface requests. */
void func_151CFA4C(struct127 *actor, u8 channel, s32 context) {
    struct17 rotation;
    EffectOrigin151CFA4C origin;
    struct17 translation, scales;
    EffectPiece151CFA4C piece;

    origin.v[0] = actor->x_position;
    origin.v[1] = actor->y_position + 200.0f;
    origin.v[2] = actor->z_position;
    if (actor->unk1D4 == NULL) return;

    func_1503F404(actor->unk1D4, &translation.unk0, &translation.unk4, &translation.unk8,
                  &rotation.unk0, &rotation.unk4, &rotation.unk8, &scales.unk0, &scales.unk4, &scales.unk8);
    {
        EffectResources151CFA4C resources = D_800AAF40;
        u8 i;
        ActorSpray151D22B0 spray;
        SurfaceEffect15150D1C surface;
        HeightResult71820 ground;
        u8 tag;

        /* Only the fields initialized by the retail effect are written. */
        piece.factor = 1.0f;
        piece.parameter04 = 0.64900005f;
        piece.scaleX = piece.scaleY = (actor->xz_scale + actor->y_scale) * 0.5f;
        piece.rotation = rotation;
        piece.base[0] = 1.0f;
        piece.base[1] = 0.0f;
        piece.base[2] = 1.0f;
        piece.rateY = 0.0f;
        piece.mode = 0;
        piece.value5C = 0;
        piece.alpha = 255;
        piece.layer = 0;
        piece.fields64[0] = 0;
        piece.fields64[1] = 0;
        piece.fields64[2] = 0;
        piece.fields64[3] = 0;
        piece.field6A = 1;
        piece.owner = actor;
        piece.ownerId = actor->unique_id;
        piece.field72 = 12;
        piece.field74 = 21;
        piece.flags = 0x39E9;
        piece.kind = 13;
        piece.field68 = 2;
        piece.selector = 7;

        for (i = 0; i < 7; i++) {
            s32 yaw;
#if !defined(__sgi) || defined(__GNUC__)
            u32 pitchDraw;
#endif

            piece.resource = resources.ids[i];
            func_15143134(D_800AAEEC[i], piece.position, (u8 *)actor->unk1D4);
            yaw = func_150ADA20();
            /* Draw pitch before speed on all compilers. IDO already orders the calls. */
#if defined(__sgi) && !defined(__GNUC__)
            func_15143794(yaw & 255, (s16)((u32)func_150ADA20() % 25U - 64),
                          func_150ADA68() * 11.45f + 16.93f, &piece.velocity);
#else
            pitchDraw = (u32)func_150ADA20();
            func_15143794(yaw & 255, (s16)(pitchDraw % 25U - 64),
                          func_150ADA68() * 11.45f + 16.93f, &piece.velocity);
#endif
            piece.rateX = func_150ADA68() * 19.752f + (-9.876f);
            piece.rateZ = func_150ADA68() * 19.752f + (-9.876f);
            piece.parameter4C = func_150ADA68() * 0.518f + (-1.539f);
            piece.lifetime = (u32)func_150ADA20() % 101U + 100;
            func_15132A4C(&piece, 3, 255, 0, channel, context);
        }

        {
            ActorSpray151D22B0 *output = &spray;

            spray.position = origin.point;
            spray.gravityBase = 8.0f;
            spray.gravityRange = 13.0f;
            spray.thresholdBase = 0.8f;
            spray.thresholdRange = 0.4f;
            spray.speedBase = 23.0f;
            spray.speedRange = 7.0f;
            spray.countBase = 13;
            spray.countRange = 6;
            spray.yawBase = 0;
            spray.yawRange = 255;
            spray.pitchBase = -64;
            spray.pitchRange = 50;
            spray.entryBase = 3;
            spray.entryRange = 2;
            spray.durationBase = 40;
            spray.durationRange = 25;
            spray.kind = 9;
            spray.mode = 1;
            spray.flags = 72;
            spray.active = 1;
            spray.first = 0;
            spray.second = 0;
            spray.third = 0;
            spray.fourth = 0;
            spray.fifth = 0;
            spray.layer = 0;
            spray.alphaBase = 150;
            spray.alphaRange = 105;
            spray.fadeFlag = 3;
            spray.fadeAlpha = 255;
            spray.render[0] = 0;
            spray.render[1] = 0x220005;
            spray.render[2] = 0x1D0600;
            spray.render[3] = 3;
            spray.render[4] = 0x3B;
            spray.render[5] = 0x80;
            spray.render[6] = 0x20;
            spray.renderMode = 0;
            spray.renderFlags = 7;
            spray.field80 = 10;
            spray.field82 = 25;
            /* Retail leaves the final word at +0x84 untouched. */
            func_15151A38(output, channel, context);
        }

        surface.countBase = 15;
        surface.countRange = 6;
#if defined(__sgi) && !defined(__GNUC__)
        *(struct17 *)surface.origin = origin.point;
#else
        surface.origin[0] = origin.v[0];
        surface.origin[1] = origin.v[1];
        surface.origin[2] = origin.v[2];
#endif
        surface.firstBase = 0;
        surface.firstRange = 255;
        surface.secondBase = -29;
        surface.secondRange = 40;
        surface.limit = 375.0f;
        surface.scaleBase = 20.0f;
        surface.scaleRange = 40.0f;
        surface.durationBase = 120;
        surface.durationRange = 120;
        surface.kind = 2;
        func_15150D1C(&surface, channel, context);

        func_1504715C(&ground, (HeightActor71820 *)actor);
        tag = 2;
        func_151A9834(origin.v, origin.v[1] - 2000.0f, 200.0f, &ground,
                      (func_150ADA20() & 3) + 7, 0, &tag, channel, context);
    }
}

s32 func_151D0024(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151494E0(&temp, 0x18);
}

typedef struct {
    u8 *owner;
    u8 ownerId;
    u8 reserved0;
    u16 flags;
    f32 midpoint;
    u8 randomByte;
    u8 variant;
    u8 reserved1[2];
} OwnerRandomPacket;
s32 func_150ADA20(void);
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
/* Capture owner state and submit a randomized sixteen-byte effect packet. */
void func_151D0058(void *owner, u8 variant, u8 priority, s32 context) {
    u8 *effect;
    OwnerRandomPacket packet;

    packet.owner = owner;
    packet.ownerId = ((u8 *)owner)[0x3B];
    packet.midpoint = (*(f32 *)((u8 *)owner + 0x150) + *(f32 *)((u8 *)owner + 0x14C)) * 0.5f;
    packet.variant = variant;
    packet.randomByte = (u32)func_150ADA20() % 56U + 200;
    packet.flags = *(u16 *)((u8 *)owner + 0x84);
    effect = func_15149130(300, -1, 0x61, 4, 0, 0x31, sizeof(packet), priority, context);
    if (effect != NULL) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
}

void func_151D0128(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x28);

    if (*(u16 *)(temp_v0 + 0x84) != *(u16 *)(arg0 + 0x2E)) {
        *(s16 *)(arg0 + 0xE) = -1;
    }
}

/* Release the owner or retarget its embedded source/identity pair. */
void func_151D08F0(struct260 *record, s32 eventAddress, u8 command) {
    u8 *owner = (u8 *)record;
    u8 *event = (u8 *)eventAddress;
    u8 *state = owner + 0x28;
    s32 value = command;
    if (command == 0 || value == 0x18) {
        value = *(s32 *)event;
        if (value == *(s32 *)state || state[4] == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (value == 0x2D) {
        s32 current = *(s32 *)state;
        value = *(s32 *)event;
        if (value == current) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == current) {
            *(s32 *)state = value;
            state[4] = event[8];
        }
    }
}

typedef struct { f32 x, y, z; } PositionVector151D0F60;
extern PositionVector151D0F60 D_800A5480;
extern struct17 D_800AAF84, D_800AAF90;

typedef struct {
    u8 flags;
    u8 reserved[3];
    struct17 direction;
    struct17 tangent;
    struct17 bitangent;
    f32 radius;
} CachedVectorBasis17CAF0;

typedef struct {
    f32 position[3];
    s16 countBase, countRange;
    f32 radiusBase, radiusRange;
    s16 durationBase, durationRange;
    f32 valueBase1C, valueRange20;
    u8 alphaBase, alphaRange, reserved26[2];
    f32 valueBase28, valueRange2C;
    u8 reserved30, selector, reserved32[2];
    f32 chance34;
    u8 mode38, reserved39[3];
    f32 chance3C;
} EffectEmitterSettings1514FF44;

typedef struct {
    struct { f32 x, y, z; } position;
    f32 timeBase;
    f32 timeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 radiusBase;
    f32 radiusRange;
    s16 countBase;
    s16 countRange;
    s16 requestSelectorBase;
    s16 requestSelectorRange;
    s16 durationBase;
    s16 durationRange;
    s16 modeBase;
    s16 modeRange;
    u8 selector;
    u8 private35[3];
    f32 opaqueChance;
    s16 firstValue;
    s16 secondValue;
    s32 requestValue;
} LocalizedTrailInput;

typedef struct {
    s32 renderMode, renderValue;
    s16 material, lifetime;
    s32 first, second;
    u8 color[4], secondary[4], alpha, kind;
    s16 enabled, intensity, layer;
    f32 scale, extra28, extra2C;
    struct17 origin;
    PositionVector151D0F60 offset;
    f32 velocity[3], rate;
    u32 flags;
    s32 state;
    u8 mode, selector;
    s8 tint[3];
    u8 entry, opacity, reserved67;
    s16 field68;
    u8 reserved6A[2];
    f32 limit;
} TrailParticle151D09A8;

void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void func_1514FF44(CachedVectorBasis17CAF0 *, EffectEmitterSettings1514FF44 *, s32, u8, s32);
void func_15153CCC(void *, LocalizedTrailInput *, s32, s32, s32);
s32 func_1514F6E8(void *);
void func_1514F808(f32 *, f32, f32 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Transform two actor points to place the emitters and orient their particle trail. */
void func_151D09A8(struct127 *actor, u8 channel, s32 context) {
    struct17 origin;
    struct17 direction;
    HeightResult71820 ground;
    CachedVectorBasis17CAF0 basis;
    struct17 *source[2];
    struct17 *output[2];
    EffectEmitterSettings1514FF44 emitter;
    LocalizedTrailInput trail;
    u8 *created;
    TrailParticle151D09A8 particle;
    u32 remaining;
    HeightResult71820 *surface;

    if (actor->unk1D4 == NULL) return;
    source[0] = &D_800AAF84;
    source[1] = &D_800AAF90;
    output[0] = &origin;
    output[1] = &direction;
    func_15145EA4(source, output, (u8 *)actor->unk1D4 + 0x80, 2);
    direction.unk0 -= origin.unk0;
    direction.unk4 -= origin.unk4;
    direction.unk8 -= origin.unk8;
    surface = &ground;
    func_1504715C(surface, (HeightActor71820 *)actor);

    basis.flags = 0;
    basis.direction = direction;
    /* IDO copies each point as three words. Use byte copies across types on native builds. */
#if defined(__sgi) && !defined(__GNUC__)
    basis.tangent = basis.bitangent = *(struct17 *)&D_800A5480;
    *(struct17 *)emitter.position = origin;
#else
    __builtin_memcpy(&basis.bitangent, &D_800A5480, sizeof(basis.bitangent));
    basis.tangent = basis.bitangent;
    __builtin_memcpy(emitter.position, &origin, sizeof(origin));
#endif
    emitter.countBase = 6;
    emitter.countRange = 8;
    emitter.radiusBase = 0.04f;
    emitter.radiusRange = 0.03f;
    emitter.durationBase = 30;
    emitter.durationRange = 30;
    emitter.valueBase1C = -1.4670001f;
    emitter.valueRange20 = 0.75600004f;
    emitter.alphaBase = 155;
    emitter.alphaRange = 100;
    emitter.valueBase28 = 403.0f;
    emitter.valueRange2C = 455.0f;
    emitter.reserved30 = 1;
    emitter.selector = 2;
    emitter.chance34 = 0.0f;
    emitter.mode38 = 1;
    emitter.chance3C = 0.0f;
    basis.radius = 750.0f;
    func_1514FF44(&basis, &emitter, (s32)surface, channel, context);

#if defined(__sgi) && !defined(__GNUC__)
    *(struct17 *)&trail.position = origin;
#else
    __builtin_memcpy(&trail.position, &origin, sizeof(origin));
#endif
    trail.timeBase = 10.0f;
    trail.timeRange = 25.0f;
    trail.scaleBase = 1.253f;
    trail.scaleRange = 0.823f;
    trail.radiusBase = 0.035f;
    trail.radiusRange = 0.031999998f;
    trail.countBase = 15;
    trail.countRange = 8;
    trail.requestSelectorBase = 3;
    trail.requestSelectorRange = 2;
    trail.durationBase = 30;
    trail.durationRange = 25;
    trail.modeBase = 155;
    trail.modeRange = 100;
    trail.opaqueChance = 0.0f;
    trail.firstValue = 16;
    trail.secondValue = 15;
    trail.requestValue = 0;
    trail.selector = 2;
    basis.radius = 750.0f;
    func_15153CCC(&basis, &trail, (s32)surface, channel & 255, context);

    if (!func_1514F6E8(&basis)) return;
    basis.radius = 1000.0f;
    remaining = (u32)func_150ADA20() % 6U + 5;
    /* The allocator copies 0x70 bytes. Leave the padding gaps untouched. */
    particle.kind = 62;
    particle.material = 0x2203;
    particle.renderMode = 0x200005;
    particle.renderValue = 0;
    particle.first = 0;
    particle.second = 0;
    particle.color[0] = 0;
    particle.color[1] = 0;
    particle.color[2] = 0;
    particle.color[3] = 255;
    particle.secondary[0] = 0;
    particle.secondary[1] = 0;
    particle.secondary[2] = 0;
    particle.secondary[3] = 0;
    particle.alpha = 255;
    particle.origin = origin;
    particle.offset = D_800A5480;
    particle.layer = 1;
    particle.scale = 1.0f;
    particle.flags = 0xC007;
    particle.lifetime = (u32)func_150ADA20() % 11U + 40;
    particle.enabled = 1;
    particle.intensity = 255;
    particle.mode = 6;
    particle.selector = 8;
    particle.tint[2] = -1;
    particle.tint[0] = -1;
    particle.tint[1] = -1;
    particle.entry = 11;
    particle.state = 0;
    particle.opacity = 255;
    particle.field68 = 0;
    particle.extra28 = particle.extra2C = 0.0f;
    particle.limit = 10000.0f;

    while (remaining) {
        func_1514F808((f32 *)&basis, func_150ADA68() * 0.04f + 0.049999997f, particle.velocity);
        particle.rate = func_150ADA68() * 1.34f + (-2.329f);
        created = func_15130280(&particle, 1, NULL, 4, channel, context);
        if (created != NULL) {
            /* The four extra bytes requested above hold the attachment pointer. */
#if defined(__sgi) && !defined(__GNUC__)
            *(u8 **)(created + 0xA8) = func_151CEAAC(NULL, created, 0, channel, context);
#else
            u8 *attachment = func_151CEAAC(NULL, created, 0, channel, context);
            __builtin_memcpy(created + 0xA8, &attachment, sizeof(attachment));
#endif
        }
        remaining--;
    }
}

s32 func_151D0ED8(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0xA8) != 0) {
        func_1516972C((struct102 *)*(s32 volatile *)(temp_a1 + 0xA8));
    }
}

s32 func_151D0F08(s32 arg0) {
    func_151D0ED8(arg0);
    func_1513173C(arg0);
}

s32 func_151D0F34(s32 arg0) {
    func_151D0ED8(arg0);
    func_1513175C(arg0);
}

typedef struct {
    u8 *owner;
    u8 ownerId;
    s32 zero08;
    PositionVector151D0F60 first, second, third;
    f32 zero30;
    u8 selector;
} PositionPayload151D0F60;
extern s32 (*D_8008FC30[])(u8 *, PositionVector151D0F60 *);

/* Capture the position callback result and attach its duplicated payload. */
void func_151D0F60(u8 *owner, u8 selector, u8 priority, s32 context) {
    u8 *created;
    PositionPayload151D0F60 payload;
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    payload.zero08 = 0;
    if (!D_8008FC30[selector](owner, &payload.second)) {
        payload.second = D_800A5480;
    }
    payload.first = payload.second;
    payload.third = D_800A5480;
    payload.zero30 = 0.0f;
    payload.selector = selector;
    created = func_15149130(300, -1, 95, -1, 0, 72, 56, priority, context);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, 56);
    }
}

s32 func_151D1074(u8 *owner, PositionVector151D0F60 *output) {
    output->x = *(f32 *)(owner + 0x14);
    output->y = *(f32 *)(owner + 0x180) + 8.0f;
    output->z = *(f32 *)(owner + 0x1C);
    return 1;
}

/* Preserve the transform status returned through the position callback. */
s32 func_151D10A4(u8 *owner, PositionVector151D0F60 *output) {
    return func_151D10E4(owner, output, 0);
}

/* Query the second transform row through the same callback ABI. */
s32 func_151D10C4(u8 *owner, PositionVector151D0F60 *output) {
    return func_151D10E4(owner, output, 1);
}

s32 func_151D10E4(u8 *owner, void *output, u8 mode) {
    void *target;

    target = *(void **)(owner + 0x1D4);
    if (target == NULL) {
        return 0;
    }
    func_15143134(D_800AAF9C[mode], output, target);
    return 1;
}

typedef struct {
    u8 *actor;
    u8 identity;
    u8 *created;
    PositionVector151D0F60 previous, position;
    f32 delta[3];
    f32 distance;
    u8 selector;
} LinkedEffectState151D1138;
f32 func_15143E64(f32 *);
u32 func_1510F8CC(u32);
void func_151D1448(u8 *);

/* Track the actor callback position and attach or retire its linked effect. */
void func_151D1138(struct260 *owner) {
    LinkedEffectState151D1138 *link;
    u8 *actor;
    u8 detach = 0;
    u32 kind;

    actor = *(u8 **)((u8 *)owner + 0x28);
    link = (LinkedEffectState151D1138 *)((u8 *)owner + 0x28);
    if (*(s32 *)actor == 0 || link->identity != actor[0x3B]) {
        *(s16 *)((u8 *)owner + 0x0E) = -1;
    } else {
        link->previous = link->position;
        if (!D_8008FC30[link->selector](actor, &link->position)) {
            link->position = link->previous;
            detach = 1;
        }
        link->delta[0] = link->position.x - link->previous.x;
        link->delta[1] = link->position.y - link->previous.y;
        link->delta[2] = link->position.z - link->previous.z;
        link->distance = func_15143E64(link->delta);
        kind = func_1510F8CC(*(u32 *)(actor + 0x184));
        if (link->distance > 300.0f || link->distance <= 0.0f ||
            *(f32 *)(actor + 0x28) != 0.0f || actor[0xAD] != 0 ||
            kind == 5 || kind == 6 || kind == 9 || kind == 13 || kind == 14) {
            detach = 1;
        }
        if (detach) {
            func_151D13E0((u8 *)owner);
        } else if (link->created == NULL) {
            func_151D1448((u8 *)owner);
        }
    }
}


void func_151D1328(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

void func_151D1368(u8 *arg0) {
    func_151D13E0(arg0);
}

s32 func_151D1388(s32 arg0) {
    func_151D1368(arg0);
    func_1514933C(arg0);
}

s32 func_151D13B4(s32 arg0) {
    func_151D1368(arg0);
    func_15149368(arg0);
}

void func_151D13E0(u8 *arg0) {
    u8 *owner = arg0 + 0x28;
    u8 *linked;

    if (*(u8 **)(owner + 8) != NULL) {
        linked = *(u8 **)(*(u8 **)(owner + 8) + 0x98);
        *(u8 *)(*(u8 **)(owner + 8) + 0x30) = 0;
        *(u16 *)(*(u8 **)(owner + 8) + 0x1E) &= ~2;
        *(u16 *)(*(u8 **)(owner + 8) + 0x1E) |= 8;
        *(u16 *)(*(u8 **)(owner + 8) + 0x1E) |= 1;
        *(u16 *)(*(u8 **)(owner + 8) + 0x1C) = 0x28;
        *(s32 *)linked = 0;
        *(u8 **)(owner + 8) = NULL;
    }
}

typedef struct {
    PositionVector151D0F60 position;
    s16 lifetime, mode;
    s32 active;
    u8 kind, count;
    s32 zero;
} LinkedEffectRequest151D1448;
typedef struct {
    u8 *owner;
    f32 value04;
    u8 level;
    f32 parameters[5];
} LinkedEffectConfig151D1448;
extern s32 D_80082FA0;

/* Configure the actor/view preset and attach the effect only after construction. */
void func_151D1448(u8 *owner) {
    u8 *actor;
    LinkedEffectConfig151D1448 config;
    LinkedEffectRequest151D1448 request;
    u8 *created;
    u8 *link;

    actor = *(u8 **)(owner + 0x28);
    link = owner + 0x28;
    config.owner = owner;
    config.value04 = 0.0f;
    config.level = 255;
    if (actor[4] == 0x25) {
        config.parameters[0] = 800.0f;
        config.parameters[1] = 36.0f;
        config.parameters[2] = 50.0f;
        config.parameters[3] = 200.0f;
    } else {
        if (D_80082FA0 > 0) config.parameters[0] = 260.0f;
        else config.parameters[0] = 500.0f;
        config.parameters[1] = 40.0f;
        config.parameters[2] = 40.0f;
        config.parameters[3] = 180.0f;
    }
    config.parameters[4] = *(f32 *)(*(u8 **)link + 0x14C);
    request.count = 25;
    request.position = *(PositionVector151D0F60 *)(link + 0x18);
    request.lifetime = 300;
    request.mode = 0x36;
    request.active = 19;
    request.kind = 6;
    request.zero = 0;
    created = func_15147A80(&request, 32, 40, 0, 17, 18, 0, 0, NULL,
                          owner[0x0C], owner[1]);
    if (created != NULL) {
        memcpy(*(u8 **)(created + 0x98), &config, 32);
        *(u8 **)(link + 8) = created;
    }
}



typedef struct { f32 x, z; } TrailXZ151D15D0;

typedef struct {
    f32 x, y, z, segmentLength;
    f32 inverseLength;
    u8 level;
    u8 private15[3];
    f32 phase;
    f32 width;
    TrailXZ151D15D0 normal;
} TrailSample151D197C;

/* Clip the oldest segment to the trail limit, then grade each retained sample
 * by distance from the clipped endpoint. The oldest sample is included. */
s32 func_151D197C(u8 *base) {
    LinkedEffectConfig151D1448 *state = (*(LinkedEffectConfig151D1448 **)(base + 0x98));
    TrailSample151D197C *records = (*(TrailSample151D197C **)(base + 0x94));
    f32 accumulated, inverse;

#if !defined(__sgi) || defined(__GNUC__)
    /* Native compilers may not infer that clipping can only reduce the count. */
    accumulated = inverse = 0.0f;
#endif

    if (state->owner != NULL) {
        u8 *linked = *(u8 **)(state->owner + 0x28);
        state->parameters[4] = *(f32 *)(linked + 0x14C);
    }

    /* The ring stores its capacity at +0x25 and its signed count, oldest
     * index and next free index at +0x2C, +0x2D and +0x2E respectively. */
    if ((*(s8 *)(base + 0x2C)) >= 2) {
        s32 index, currentIndex;
        f32 length, fraction;
        TrailSample151D197C *current;

        /* Walk backward from the newest sample until the trail fits the limit. */
        accumulated = 0;
        index = (*(s8 *)(base + 0x2E)) - 1;
        if (index < 0) index = base[0x25] - 1;
        if (index != (*(s8 *)(base + 0x2D))) {
            f32 zero = 0.0f;
            do {
                currentIndex = index;
                index--;
                if (index < 0) index = base[0x25] - 1;
                current = &records[currentIndex];
                length = current->segmentLength;
                accumulated += length;
                if (state->parameters[0] < accumulated) {
                    if (zero != length) {
                        f32 dx, dy, dz, x, y, z;
                        TrailSample151D197C *previous = &records[index];
                        fraction = (accumulated - state->parameters[0]) / length;
                        x = previous->x;
                        y = previous->y;
                        z = previous->z;
                        dx = x - current->x;
                        dy = y - current->y;
                        dz = z - current->z;
                        previous->x = x - dx * fraction;
                        previous->y = y - dy * fraction;
                        previous->z = z - dz * fraction;
                        current->segmentLength *= 1.0f - fraction;
                    }
                    /* Retire samples before the clipped endpoint. */
                    while (index != (*(s8 *)(base + 0x2D))) {
                        (*(s8 *)(base + 0x2D))++;
                        if (base[0x25] == (*(s8 *)(base + 0x2D))) (*(s8 *)(base + 0x2D)) = 0;
                        (*(s8 *)(base + 0x2C))--;
                    }
                    accumulated = state->parameters[0];
                }
            } while (index != (*(s8 *)(base + 0x2D)));
        }
        if (0.0f != accumulated) inverse = 1.0f / accumulated;
        else inverse = 0;
    }

    if ((*(s8 *)(base + 0x2C)) >= 2) {
        f32 distance, widthSlope, levelSlope;
        s32 sampleIndex = (*(s8 *)(base + 0x2E));
        TrailSample151D197C *current;

        /* The linked effect parameters hold the length limit, initial width,
         * width range, intensity range and owner scale, in that order. */
        distance = accumulated;
        widthSlope = state->parameters[4] * state->parameters[2] * inverse;
        levelSlope = state->parameters[3] * inverse;
        do {
            u8 fade;
            sampleIndex--;
            if (sampleIndex < 0) sampleIndex = base[0x25] - 1;
            current = &records[sampleIndex];
            current->width = state->parameters[4] * state->parameters[1] + distance * widthSlope;
#if defined(__sgi) && !defined(__GNUC__)
            fade = (u32)(distance * levelSlope);
#else
            /* The guest unsigned conversion returns all ones on invalid input. */
            {
                f32 value = distance * levelSlope;
                fade = (value > -1.0f && value < 4294967296.0f) ? (u8)(u32)value : 255;
            }
#endif
            current->level = fade;
            distance -= current->segmentLength;
        } while (sampleIndex != (*(s8 *)(base + 0x2D)));
    }
    {
        u16 flags = *(u16 *)(base + 0x1E);

        if ((flags & 1) && (flags & 8)) {
            state->level = *(s16 *)(base + 0x1C) * 6;
        }
    }
    return 1;
}

void func_151D223C(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x98);
    u8 *temp_v1 = *(u8 **)temp_v0;

    if (temp_v1 != NULL) {
        *(s32 *)(temp_v1 + 0x30) = 0;
    }
}

s32 func_151D2258(s32 arg0) {
    func_151D223C(arg0);
    func_151478F4(arg0);
}

s32 func_151D2284(s32 arg0) {
    func_151D223C(arg0);
    func_15147928(arg0);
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
extern s32 D_800AB0B0[], D_800AB110[];
extern f32 D_800AB0E0[], D_800AB114[];
extern f32 D_800AB118, D_800AB11C, D_800AB120, D_800AB124, D_800AB128;
extern f32 D_800AB12C, D_800AB130, D_800AB134, D_800AB138, D_800AB13C;
s32 func_10010154(u16, void *, u16, s16, u16);
void func_10010A3C(struct127 *);
void func_1515C244(struct127 *, struct17 *, f32 *, f32 *);
void func_1515080C(ExtendedPointConfiguration161520 *, s32 *, f32 *, s32,
    PointModifier161520 *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(BurstConfiguration15152190 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Submit the actor sound first, then use the sampled origin for all three bursts. */
void func_151D22B0(struct127 *actor, u8 channel, s32 context) {
    struct17 origin;
    f32 width, height;
    f32 scale;
    HeightResult71820 ground;

    if (actor == NULL) return;
    func_10010154(0xAA, actor, 0x7FFF, 1000, 3000);
    func_10010A3C(actor);
    scale = (actor->xz_scale + actor->y_scale) * 0.5f;
    func_1515C244(actor, &origin, &width, &height);
    func_1504715C(&ground, (HeightActor71820 *)actor);

    {
        ExtendedPointConfiguration161520 points;

        points.count = 5;
        points.countRange = 5;
        points.position = origin;
        points.angle = 0;
        points.angleRange = 255;
        points.pitch = -60;
        points.pitchRange = 52;
        points.speed = 15.0f;
        points.speedRange = 20.0f;
        points.vertical = D_800AB118;
        points.verticalRange = D_800AB11C;
        points.lifetime = 80;
        points.lifetimeRange = 30;
        points.scale = (f32)1 * scale;
        points.scaleRange = (f32)0 * scale;
        points.spread = D_800AB120;
        points.alternateChance = 1.0f;
        points.identity = 11;
        func_1515080C(&points, D_800AB0B0, D_800AB0E0, 12, NULL, 0, 0, 1, -1,
                      &ground, 20.0f, 0, 0, channel, context);
    }

    {
        BurstConfiguration15152190 models;

        models.count = 15;
        models.countRange = 7;
        models.position = origin;
        models.angle = 0;
        models.angleRange = 255;
        models.pitch = -29;
        models.pitchRange = 20;
        models.speed = 30.0f;
        models.speedRange = 10.0f;
        models.vertical = D_800AB124;
        models.verticalRange = D_800AB128;
        models.lifetime = 32;
        models.lifetimeRange = 18;
        models.scale = D_800AB12C;
        models.scaleRange = D_800AB130;
        models.spread = D_800AB134;
        func_15152190(&models, D_800AB110, D_800AB114, 1, 0.0f, 0, channel, context);
    }

    {
        ActorSpray151D22B0 spray;

        spray.position = origin;
        spray.gravityBase = 5.0f;
        spray.gravityRange = 10.0f;
        spray.thresholdBase = D_800AB138;
        spray.thresholdRange = D_800AB13C;
        spray.speedBase = 20.0f;
        spray.speedRange = 25.0f;
        spray.countBase = 10;
        spray.countRange = 7;
        spray.yawBase = 0;
        spray.yawRange = 255;
        spray.pitchBase = -50;
        spray.pitchRange = 30;
        spray.entryBase = 3;
        spray.entryRange = 3;
        spray.durationBase = 35;
        spray.durationRange = 15;
        spray.kind = 0;
        spray.mode = 1;
        spray.flags = 72;
        spray.active = 1;
        spray.first = 0;
        spray.second = 0;
        spray.third = 0;
        spray.fourth = 0;
        spray.fifth = 0;
        spray.layer = 0;
        spray.alphaBase = 200;
        spray.alphaRange = 55;
        spray.fadeFlag = 3;
        spray.fadeAlpha = 255;
        spray.render[0] = 0;
        spray.render[1] = 0x220005;
        spray.render[2] = 0x1D0600;
        spray.render[3] = 3;
        spray.render[4] = 0x3B;
        spray.render[5] = 0x80;
        spray.render[6] = 0x20;
        spray.renderMode = 0;
        spray.renderFlags = 7;
        spray.field80 = 12;
        spray.field82 = 21;
        /* Retail leaves the final word at +0x84 untouched. */
        func_15151A38(&spray, channel, context);
    }
}

extern f32 fabsf(f32);
#if defined(__sgi) && !defined(__GNUC__)
#pragma intrinsic (fabsf)
#define FADE151CDB94(value) ((u8)(u32)(value))
#else
/* The guest unsigned conversion yields all ones on invalid input. */
static u8 fadeLevel151CDB94(f32 value) {
    return (value > -1.0f && value < 4294967296.0f) ? (u8)(u32)value : 255;
}
#define FADE151CDB94(value) fadeLevel151CDB94(value)
#endif

typedef struct {
    u8 private00[4];
    f32 height;
    u8 private08[12];
    s16 level;
    u8 private16[6];
} HeightSample151CDB94;

/* Fade the ends of the sample ring by height, leaving the interior at full intensity. */
s32 func_151CDB94(u8 *base) {
    HeightSample151CDB94 *records = *(HeightSample151CDB94 **)(base + 0x94);
    HeightSample151CDB94 *first, *sample;
    s32 index;
    f32 span, inverse, offset, endScale;

    /* +0x2D is the oldest entry. +0x2E points to the next free slot. */
    if (*(s8 *)(base + 0x2C) <= 0) return 1;
    index = *(s8 *)(base + 0x2E) - 1;
    if (index < 0) index = base[0x25] - 1;
    first = &records[*(s8 *)(base + 0x2D)];
    sample = &records[index];
    span = fabsf(sample->height - first->height);
    if (span == 0.0f) return 1;

    /* Only the span is absolute. Each offset keeps its sign. */
    inverse = 1.0f / span;
    endScale = inverse * 10.0f;
    index = *(s8 *)(base + 0x2D);
    /* Rise over the first 19.7% of the span and fall over the last 10%. */
    do {
        sample = &records[index];
        offset = sample->height - first->height;
        sample->level = 255;
        if (offset < span * 0.1970000118f) {
            sample->level = FADE151CDB94(offset * (inverse * 5.076141834f) * 255.0f);
        } else if (span - span * 0.1f < offset) {
            sample->level = FADE151CDB94((span - offset) * endScale * 255.0f);
        }
        index++;
        if (index >= base[0x25]) index = 0;
    } while (index != *(s8 *)(base + 0x2E));
    return 1;
}
#undef FADE151CDB94

extern s32 D_800BE9E4;
extern f32 func_15144528(f32, f32, f32);
extern f32 sqrtf(f32);

/* Append the linked owner's position and update the normal at the preceding joint. */
s32 func_151D15D0(u8 *base) {
    LinkedEffectConfig151D1448 *state = *(LinkedEffectConfig151D1448 **)(base + 0x98);
    TrailSample151D197C *records = *(TrailSample151D197C **)(base + 0x94);
    u8 *owner = state->owner;
    s16 index, olderIndex;
    TrailSample151D197C *current;
    f32 length;
    TrailSample151D197C *previous, *older;
    TrailXZ151D15D0 forward;
    f32 inverse;
    TrailXZ151D15D0 backward;
    PositionVector151D0F60 *position;
    f32 scale;
    TrailXZ151D15D0 normal;
    f32 lengthSquared;
#if defined(__sgi) && !defined(__GNUC__)
    u8 *link = owner + 0x28;
#else
    u8 *link = owner ? owner + 0x28 : NULL;
#endif

    if (D_800BE9E4 > 0) {
        position = (PositionVector151D0F60 *)(base + 0x10);
        *position = *(PositionVector151D0F60 *)(link + 0x18);
        /* Publish the position flag before reading the signed write cursor. */
        *(volatile u16 *)(base + 0x1E) |= 4;
        current = &records[*(volatile s8 *)(base + 0x2E)];
#if defined(__sgi) && !defined(__GNUC__)
        *(PositionVector151D0F60 *)current = *position;
#else
        __builtin_memcpy(current, position, sizeof(*position));
#endif
        current->segmentLength = *(f32 *)(link + 0x30);
        length = sqrtf(*(f32 *)(link + 0x2C) * *(f32 *)(link + 0x2C) +
                       *(f32 *)(link + 0x24) * *(f32 *)(link + 0x24));
        if (length == 0.0f) current->inverseLength = 1.0f;
        else current->inverseLength = 1.0f / length;
        current->width = 100.0f;
        current->phase = state->value04;
        current->level = 255;
        state->value04 += current->segmentLength * 21.85f;
        state->value04 = func_15144528(state->value04, 8192.0f, 0.0f);
        if (length != 0) {
            current->normal.x = -*(f32 *)(link + 0x2C) * current->inverseLength;
            current->normal.z = *(f32 *)(link + 0x24) * current->inverseLength;
        } else {
            current->normal.x = 0.0f;
            current->normal.z = 0.0f;
        }
        /* A collision with the oldest sample consumes that slot. */
        (*(s8 *)(base + 0x2E))++;
        if (base[0x25] == *(s8 *)(base + 0x2E)) *(s8 *)(base + 0x2E) = 0;
        (*(s8 *)(base + 0x2C))++;
        if (*(s8 *)(base + 0x2D) == *(s8 *)(base + 0x2E)) {
            (*(s8 *)(base + 0x2D))++;
            if (base[0x25] == *(s8 *)(base + 0x2D)) *(s8 *)(base + 0x2D) = 0;
            (*(s8 *)(base + 0x2C))--;
        }

        if (*(s8 *)(base + 0x2C) >= 3) {
            /* Walk back past the new point to smooth the joint behind it. */
            index = *(s8 *)(base + 0x2E) - 1;
            if (index < 0) index = base[0x25] - 1;
            index--;
            if (index < 0) index = base[0x25] - 1;
            olderIndex = index - 1;
            if (olderIndex < 0) olderIndex = base[0x25] - 1;
            previous = &records[index];
            if (0 != current->segmentLength && 0 != previous->segmentLength) {
                older = &records[olderIndex];
                forward.x = (current->x - previous->x) * current->inverseLength;
                forward.z = (current->z - previous->z) * current->inverseLength;
                scale = previous->inverseLength;
                backward.x = (older->x - previous->x) * scale;
                backward.z = (older->z - previous->z) * scale;
                normal.x = -(forward.z - backward.z);
                normal.z = forward.x - backward.x;
                lengthSquared = normal.x * normal.x + normal.z * normal.z;
                if (lengthSquared > 0.0001f) {
                    inverse = 1.0f / sqrtf(lengthSquared);
                    normal.x *= inverse;
                    normal.z *= inverse;
                    previous->normal = normal;
                    return 1;
                } else {
                    previous->normal.z = previous->normal.x = 0.0f;
                }
            }
        }
    }
    return 1;
}

typedef struct {
    PositionVector151D0F60 position;
    f32 length, inverseXZ, value14;
    TrailXZ151D15D0 offset, normal;
} RibbonPoint151CEC54;

/* Track the linked effect, seeding its orientation on the first horizontal
 * movement. The optional smoothing pass adjusts the preceding joint. */
s32 func_151CEC54(u8 *base) {
    LinkedEffectPayload151CEAAC *state = *(LinkedEffectPayload151CEAAC **)(base + 0x98);
    RibbonPoint151CEC54 *records = *(RibbonPoint151CEC54 **)(base + 0x94);
    u8 *owner = state->owner;
    u8 *attachment = state->attachment;
    PositionVector151D0F60 old;
    f32 delta[3];
    f32 length, horizontal, initialLength;
    s16 index, olderIndex;
    RibbonPoint151CEC54 *current;
    f32 dx, dz, inverse, nx, nz;
    RibbonPoint151CEC54 *previous, *older;
    TrailXZ151D15D0 forward, backward;
    f32 scale, jointInverse;
    TrailXZ151D15D0 normal;
    f32 lengthSquared;
    PositionVector151D0F60 *position = (PositionVector151D0F60 *)(base + 0x10);

    /* A recycled owner slot invalidates the entire effect. */
    if (owner != NULL && (*(u8 **)owner == NULL || state->identity != owner[0x3B])) {
        return 0;
    }
    if (D_800BE9E4 > 0) {
        old = *position;
        if (func_151CEC10((f32 *)position, owner, attachment)) {
            if (!(*(u16 *)(base + 0x1E) & 4)) {
                old = *position;
            } else if (!(state->flags & 1)) {
                dx = *(f32 *)(base + 0x10) - old.x;
                dz = *(f32 *)(base + 0x18) - old.z;
                initialLength = sqrtf(dx * dx + dz * dz);
                if (initialLength != 0.0f) {
                    inverse = 1.0f / initialLength;
                    nz = dx * inverse;
                    nx = -(dz * inverse);
                    state->third = nx;
                    state->first = nx * 51.0f;
                    state->fourth = nz;
                    state->second = nz * 51.0f;
                    state->flags |= 1;
                }
            }
            *(u16 *)(base + 0x1E) |= 4;
        } else {
            *(u16 *)(base + 0x1E) &= ~4;
            return 1;
        }

        delta[0] = *(f32 *)(base + 0x10) - old.x;
        delta[1] = *(f32 *)(base + 0x14) - old.y;
        delta[2] = *(f32 *)(base + 0x18) - old.z;
        length = func_15143E64(delta);
        if (length > 0.0001f) {
            current = &records[*(s8 *)(base + 0x2E)];
            current->position = *position;
            current->length = length;
            horizontal = sqrtf(delta[2] * delta[2] + delta[0] * delta[0]);
            if (horizontal == 0.0f) current->inverseXZ = 1.0f;
            else current->inverseXZ = 1.0f / horizontal;
            current->value14 = 0.0f;
#if defined(__sgi) && !defined(__GNUC__)
            current->offset = *(TrailXZ151D15D0 *)&state->first;
            current->normal = *(TrailXZ151D15D0 *)&state->third;
#else
            __builtin_memcpy(&current->offset, (u8 *)state + 0x0C, sizeof(current->offset));
            __builtin_memcpy(&current->normal, (u8 *)state + 0x14, sizeof(current->normal));
#endif
            (*(s8 *)(base + 0x2E))++;
            if (base[0x25] == *(s8 *)(base + 0x2E)) *(s8 *)(base + 0x2E) = 0;
            (*(s8 *)(base + 0x2C))++;
            if (*(s8 *)(base + 0x2D) == *(s8 *)(base + 0x2E)) {
                (*(s8 *)(base + 0x2D))++;
                if (base[0x25] == *(s8 *)(base + 0x2D)) *(s8 *)(base + 0x2D) = 0;
                (*(s8 *)(base + 0x2C))--;
            }
            /* A smoothed ribbon needs a point on either side of the joint. */
            if ((state->flags & 2) && *(s8 *)(base + 0x2C) >= 3) {
                index = *(s8 *)(base + 0x2E) - 1;
                if (index < 0) index = base[0x25] - 1;
                index--;
                if (index < 0) index = base[0x25] - 1;
                olderIndex = index - 1;
                if (olderIndex < 0) olderIndex = base[0x25] - 1;
                previous = &records[index];
                older = &records[olderIndex];
                scale = previous->inverseXZ;
                horizontal = current->inverseXZ;
                forward.x = (current->position.x - previous->position.x) * horizontal;
                forward.z = (current->position.z - previous->position.z) * horizontal;
                backward.x = (older->position.x - previous->position.x) * scale;
                backward.z = (older->position.z - previous->position.z) * scale;
                normal.x = -(forward.z - backward.z);
                normal.z = forward.x - backward.x;
                lengthSquared = normal.x * normal.x + normal.z * normal.z;
                if (lengthSquared > 0.0001f) {
                    jointInverse = 1.0f / sqrtf(lengthSquared);
                    normal.x *= jointInverse;
                    normal.z *= jointInverse;
                    previous->normal = normal;
                    previous->offset.x = normal.x * 51.0f;
                    previous->offset.z = normal.z * 51.0f;
                    return 1;
                } else {
                    previous->offset.x = 0.0f;
                    previous->offset.z = 0.0f;
                    previous->normal.x = 0.0f;
                    previous->normal.z = 0.0f;
                }
            }
        }
    }
    return 1;
}

f32 func_15144B68(f32);

typedef struct { f32 x, z; } MotionPoint151CD7BC;
typedef struct {
    f32 radiusX, radiusZ, phaseX, phaseZ, rateX, rateZ;
    MotionPoint151CD7BC position;
    f32 elapsed, baseWidth, amplitude, phase, rate;
    f32 width, previous, cycle, pending, limit;
    s32 identity;
    u8 variant, reserved4D[3];
} MotionState151CD7BC;
typedef struct {
    f32 x, y, z, velocity, width;
    s16 alpha;
    u8 reserved16[2];
    f32 cycle;
} MotionSample151CD7BC;
typedef struct {
    u8 reserved00[0x10];
    f32 x, y, z;
    u8 reserved1C[9], capacity, reserved26[6];
    s8 count, first, end;
    u8 reserved2F[0x65];
    MotionSample151CD7BC *samples;
    MotionState151CD7BC *state;
} MotionOwner151CD7BC;

/* Selector 9 interpolates new samples for the ring advanced by func_151CD674.
 * Leave one slot open and carry the fractional interval into the next update. */
s32 func_151CD7BC(u8 *actor) {
    MotionOwner151CD7BC *owner = (MotionOwner151CD7BC *)actor;
    MotionState151CD7BC *state = owner->state;
    MotionSample151CD7BC *samples = owner->samples;
    f32 elapsed, dt, dz, dx;
    MotionPoint151CD7BC point;
    f32 width, fraction, dw, cycle, pending, dc;
    MotionSample151CD7BC *sample;
    f32 step, velocity;

    state->phaseX += state->rateX * D_800BE9A4;
    state->phaseZ += state->rateZ * D_800BE9A4;
    state->phaseX = func_15144B68(state->phaseX);
    state->phaseZ = func_15144B68(state->phaseZ);
    state->phase += state->rate * D_800BE9A4;
    state->phase = func_15144B68(state->phase);
    state->pending += 0.273013f * D_800BE9A4;
    state->cycle += (10220.0f + func_150ADA68() * 9434.0f) * 0.01f * D_800BE9A4;
    while (state->cycle >= 16384.0f) {
        state->cycle -= 16384.0f;
    }
    pending = state->pending;
    if (pending > 1.0f) {
        fraction = 1.0f / pending;
        elapsed = state->elapsed + D_800BE9A4;
        dt = -(elapsed * fraction);
        point = state->position;
        dx = sinf(state->phaseX) * state->radiusX + owner->x - state->position.x;
        dz = sinf(state->phaseZ) * state->radiusZ + owner->z - state->position.z;
        dw = sinf(state->phase) * state->amplitude + state->baseWidth - state->width;
        width = state->width;
        dc = state->cycle - state->previous;
        /* Start from the wrapped cycle, then advance by its difference from the last sample. */
        cycle = state->cycle;
        while (state->pending > 1.0f) {
            sample = &samples[owner->end];
            sample->x = point.x;
            sample->y = owner->y;
            sample->z = point.z;
            velocity = -3.772f;
            sample->velocity = velocity;
            sample->width = width;
            sample->alpha = 255;
            sample->cycle = cycle;
            step = D_800BE9A4;
            sample->y += velocity * step + (-0.1275000125f) * (step * step);
            sample->velocity += (-0.255000025f) * D_800BE9A4;
            owner->end++;
            if (owner->end == owner->capacity) {
                owner->end = 0;
            }
            owner->count++;
            if (owner->end == owner->first) {
                owner->first++;
                if (owner->first == owner->capacity) {
                    owner->first = 0;
                }
                owner->count--;
            }
            point.x += dx * fraction;
            point.z += dz * fraction;
            width += dw * fraction;
            cycle += dc * fraction;
            elapsed += dt;
            state->pending -= 1.0f;
        }
        state->position = point;
        state->width = width;
        state->previous = cycle;
        state->elapsed = elapsed;
    }
    return 1;
}

extern u32 D_800D2C9C, D_800A4AC8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Draw adjacent cross-sections in reverse order. Each pair of vertices
 * uses the offset and wave displacement from the corresponding sample. */
u8 *func_151CF380(u8 *actor, u8 *commands, s16 view) {
    u8 *dirty;
    PositionVector151D0F60 previous, current;
    LinkedEffectPayload151CEAAC *state;
    Gfx *dl = (Gfx *)commands;
    RibbonPoint151CEC54 *points;
    u8 sync;
    s32 index, older;
    f32 dx, dz, nextX, nextZ;
    TrailXZ151D15D0 nextOffset, offset;
    Vtx *v;
    RibbonPoint151CEC54 *right, *left;

    if (*(s8 *)(actor + 0x2C) < 2) return commands;
    state = *(LinkedEffectPayload151CEAAC **)(actor + 0x98);
    points = *(RibbonPoint151CEC54 **)(actor + 0x94);
    if (state->owner && !*(s32 *)(state->owner + 0x1D4)) return commands;

    func_151D5D60(actor + 0x84, view, actor[0x25] * 32 + 160, &v, NULL);
    dirty = &sync;
    sync = 1;
    dl = func_15142C10(dl, 237, 210, 133, 200, dirty);
    dl = func_15142B7C(dl, 0x200005, 0x1F0600);
    dl = func_1513F4E4(dl, 0x54, dirty);
    dl = func_15142FBC(dl, D_800D2C9C | 0x80000 | 0x2CA0,
        D_800A4AC8[2] | D_800A4AC8[3], dirty);

    /* The write cursor points one sample past the newest point. */
    index = *(s8 *)(actor + 0x2E) - 1;
    if (index < 0) index = actor[0x25] - 1;
    older = index - 1;
    if (older < 0) older = actor[0x25] - 1;
    right = &points[index];
    left = &points[older];
    current = right->position;
    offset = right->offset;
    dx = right->normal.x * right->value14;
    dz = right->normal.z * right->value14;
    previous = left->position;
    nextOffset = left->offset;
    nextX = left->normal.x * left->value14;
    nextZ = left->normal.z * left->value14;

    /* Seed the strip once. Each segment then reuses the preceding pair. */
    v->v.ob[0] = current.x + offset.x + dx;
    v->v.ob[1] = current.y;
    v->v.ob[2] = current.z + offset.z + dz;
    v->v.flag = 0;
    v++;
    v->v.ob[0] = current.x - offset.x + dx;
    v->v.ob[1] = current.y;
    v->v.ob[2] = current.z - offset.z + dz;
    v->v.flag = 0;
    v++;

    do {
        v->v.ob[0] = previous.x + nextOffset.x + nextX;
        v->v.ob[1] = previous.y;
        v->v.ob[2] = previous.z + nextOffset.z + nextZ;
        v->v.flag = 0;
        v++;
        v->v.ob[0] = previous.x - nextOffset.x + nextX;
        v->v.ob[1] = previous.y;
        v->v.ob[2] = previous.z - nextOffset.z + nextZ;
        v->v.flag = 0;
        v++;

        gSPVertex(dl++, v - 4, 4, 0);
        gSP2Triangles(dl++, 0, 1, 2, 0, 1, 3, 2, 0);

        index = older;
        older--;
        if (older < 0) older = actor[0x25] - 1;
        if (index != *(s8 *)(actor + 0x2D)) {
            /* Keep both sample copies made while advancing the strip. */
            right = &points[index];
            left = &points[older];
            current = right->position;
            previous = left->position;
            nextOffset = left->offset;
            nextX = left->normal.x * left->value14;
            nextZ = left->normal.z * left->value14;
            offset = right->offset;
        }
    } while (index != *(s8 *)(actor + 0x2D));
    return (u8 *)dl;
}

typedef struct {
    u32 unk0;
    u8 unk4, pad5;
    u16 unk6, unk8;
    u8 unkA, unkB;
} GameTextureSource;
extern GameTextureSource D_80091430;
Gfx *func_15142E24(Gfx *, GameTextureSource *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);

/* The updater writes the first three floats as a single position. */
#if defined(__sgi) && !defined(__GNUC__)
#define LOAD_POSITION_151D1C98(dst, src) ((dst) = *(PositionVector151D0F60 *)(src))
#else
#define LOAD_POSITION_151D1C98(dst, src) __builtin_memcpy(&(dst), (src), sizeof(dst))
#endif

/* Draw the trail backwards. At a wrap the next segment keeps the copied
 * pair. Shift the original pair back one period for the current segment. */
u8 *func_151D1C98(u8 *actor, u8 *commands, s16 view) {
    LinkedEffectConfig151D1448 *state;
    PositionVector151D0F60 previous, current;
    TrailSample151D197C *points, *sample;
    Gfx *dl = (Gfx *)commands;
    u8 sync;
    f32 dx, dz, nextX, nextZ;
    s32 index, older;
    u8 level, nextLevel;
    Vtx *v;
    f32 phase, nextPhase;
    f32 width;

    if (*(s8 *)(actor + 0x2C) < 2) return commands;
    state = *(LinkedEffectConfig151D1448 **)(actor + 0x98);
    points = *(TrailSample151D197C **)(actor + 0x94);
    func_151D5D60(actor + 0x84, view, actor[0x25] * 32 + 160, &v, NULL);
    if (!v) return commands;
    sync = 1;
    dl = func_15142E24(dl, &D_80091430, 0, 0, 0, 0, 0xBC, 0, NULL, &sync, 3);
    dl = func_15142B7C(dl, 0x220005, 0x1D0600);
    dl = func_1513F4E4(dl, 0x4C, &sync);
    dl = func_15142FBC(dl, D_800D2C9C | 0x80000 | 0x2CA0,
                      D_800A4AC8[2] | D_800A4AC8[3], &sync);

    index = *(s8 *)(actor + 0x2E) - 1;
    if (index < 0) index = actor[0x25] - 1;
    older = index - 1;
    if (older < 0) older = actor[0x25] - 1;
    LOAD_POSITION_151D1C98(current, &points[index]);
    level = (points[index].level * state->level) >> 8;
    width = points[index].width;
    dx = points[index].normal.x * width;
    dz = points[index].normal.z * width;
    phase = points[index].phase;
    LOAD_POSITION_151D1C98(previous, &points[older]);
    nextLevel = (points[older].level * state->level) >> 8;
    width = points[older].width;
    nextX = points[older].normal.x * width;
    nextZ = points[older].normal.z * width;
    nextPhase = points[older].phase;

    v->v.ob[0] = current.x + dx;
    v->v.ob[1] = current.y;
    v->v.ob[2] = current.z + dz;
    v->v.cn[3] = level;
    v->v.tc[1] = phase;
    v->v.tc[0] = 2047;
    v->v.flag = 0;
    v++;
    v->v.ob[0] = current.x - dx;
    v->v.ob[1] = current.y;
    v->v.ob[2] = current.z - dz;
    v->v.cn[3] = level;
    v->v.tc[1] = phase;
    v->v.tc[0] = 0;
    v->v.flag = 0;
    v++;

    do {
        v->v.ob[0] = previous.x + nextX;
        v->v.ob[1] = previous.y;
        v->v.ob[2] = previous.z + nextZ;
        v->v.cn[3] = nextLevel;
        v->v.tc[1] = nextPhase;
        v->v.tc[0] = 2047;
        v->v.flag = 0;
        v++;
        v->v.ob[0] = previous.x - nextX;
        v->v.ob[1] = previous.y;
        v->v.ob[2] = previous.z - nextZ;
        v->v.cn[3] = nextLevel;
        v->v.tc[1] = nextPhase;
        v->v.tc[0] = 0;
        v->v.flag = 0;
        v++;

        gSPVertex(dl++, v - 4, 4, 0);
        gSP2Triangles(dl++, 0, 1, 2, 0, 1, 3, 2, 0);
        if (phase < nextPhase) {
            memcpy(v, v - 2, 2 * sizeof(Vtx));
            v[-2].v.tc[1] -= 8192;
            v++;
            v[-2].v.tc[1] -= 8192;
            v++;
        }
        index = older;
        older--;
        if (older < 0) older = actor[0x25] - 1;
        if (index != *(s8 *)(actor + 0x2D)) {
            sample = &points[older];
            LOAD_POSITION_151D1C98(previous, sample);
            nextLevel = (sample->level * state->level) >> 8;
            width = sample->width;
            nextX = sample->normal.x * width;
            nextZ = sample->normal.z * width;
            phase = points[index].phase;
            nextPhase = sample->phase;
        }
    } while (index != *(s8 *)(actor + 0x2D));
    return (u8 *)dl;
}
#undef LOAD_POSITION_151D1C98

extern s32 D_800AAEE0[];
extern GameTextureSource D_80090B60[];
extern f32 D_800DD1D8[], D_800DD1E8[];

/* Keep the seven-word sample stride in the address calculation. */
#define MOTION_SAMPLE_151CDE20(base, i) ((MotionSample151CD7BC *)((u8 *)(base) + (((i) * 8 - (i)) * 4)))

#if defined(__sgi) && !defined(__GNUC__)
#define LOAD_POSITION_151CDE20(dst, src) ((dst) = *(PositionVector151D0F60 *)(src))
#else
#define LOAD_POSITION_151CDE20(dst, src) __builtin_memcpy(&(dst), (src), sizeof(dst))
#endif

/* Draw selector 9 faces the trail toward the selected view. A live endpoint
 * uses the actor's position and the newest sample's texture and width. */
u8 *func_151CDE20(u8 *actor, u8 *commands, s16 view) {
    Vtx *v;
    MotionSample151CD7BC *points;
    MotionSample151CD7BC *right;
    u8 sync;
    MotionSample151CD7BC *left;
    f32 dx;
    PositionVector151D0F60 previous, current;
    f32 dz;
    s32 index, older;
    s32 wrapped;

    if (*(s8 *)(actor + 0x2C) >= 2) {
        func_151D5D60(actor + 0x84, view, actor[0x25] * 32 + 160, &v, NULL);
        if (v != NULL) {
            points = *(MotionSample151CD7BC **)(actor + 0x94);
            sync = 1;
            index = D_800AAEE0[(*(MotionState151CD7BC **)(actor + 0x98))->variant];
            commands = (u8 *)func_15142E24((Gfx *)commands, &D_80090B60[index], 0, 0, 0, 0, index, 0, NULL, &sync, 3);
            commands = (u8 *)func_1513F4E4((Gfx *)commands, 0x4E, &sync);
            commands = (u8 *)func_15142B7C((Gfx *)commands, 0x200005, 0x1F0600);
            commands = (u8 *)func_15142FBC((Gfx *)commands, D_800D2C9C | 0x80000 | 0x2CA0,
                                          D_800A4AC8[6] | D_800A4AC8[7], &sync);

            if (*(u16 *)(actor + 0x1E) & 2) {
                older = *(s8 *)(actor + 0x2E) - 1;
                if (older < 0) older = actor[0x25] - 1;
                LOAD_POSITION_151CDE20(current, actor + 0x10);
                right = &points[older];
            } else {
                index = *(s8 *)(actor + 0x2E) - 1;
                if (index < 0) index = actor[0x25] - 1;
                older = index - 1;
                if (older < 0) older = actor[0x25] - 1;
                right = MOTION_SAMPLE_151CDE20(points, index);
                LOAD_POSITION_151CDE20(current, right);
            }
            left = MOTION_SAMPLE_151CDE20(points, older);
            LOAD_POSITION_151CDE20(previous, left);
            dz = right->width * D_800DD1D8[view];
            dx = right->width * D_800DD1E8[view];
            v->v.ob[0] = current.x + dx;
            v->v.ob[1] = current.y;
            v->v.ob[2] = current.z - dz;
            v->v.tc[0] = 0;
            v->v.tc[1] = right->cycle;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = right->alpha;
            v->v.flag = 0;
            v++;
            v->v.ob[0] = current.x - dx;
            v->v.ob[1] = current.y;
            v->v.ob[2] = current.z + dz;
            v->v.tc[0] = 2047;
            v->v.tc[1] = right->cycle;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = right->alpha;
            v->v.flag = 0;
            v++;

            do {
                dz = left->width * D_800DD1D8[view];
                dx = left->width * D_800DD1E8[view];
                v->v.ob[0] = previous.x + dx;
                v->v.ob[1] = previous.y;
                v->v.ob[2] = previous.z - dz;
                v->v.tc[0] = 0;
                v->v.tc[1] = left->cycle;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = left->alpha;
                v->v.flag = 0;
                v++;
                v->v.ob[0] = previous.x - dx;
                v->v.ob[1] = previous.y;
                v->v.ob[2] = previous.z + dz;
                v->v.tc[0] = 2047;
                v->v.tc[1] = left->cycle;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = left->alpha;
                v->v.flag = 0;
                v++;

                gSPVertex(commands, v - 4, 4, 0);
                commands += sizeof(Gfx);
                gSP1Triangle(commands, 0, 1, 2, 0);
                commands += sizeof(Gfx);
                gSP1Triangle(commands, 1, 3, 2, 0);
                commands += sizeof(Gfx);
                wrapped = right->cycle < left->cycle;
                index = older;
                /* The duplicates keep their phase for the next segment. */
                if (wrapped) {
                    memcpy(v, v - 2, 2 * sizeof(Vtx));
                    v[-2].v.tc[1] -= 16384;
                    v++;
                    v[-2].v.tc[1] -= 16384;
                    v++;
                }
                older--;
                /* IDO decrements the address in the branch delay slot. The host
                 * path decrements only when the result is still inside the ring. */
#if defined(__sgi) && !defined(__GNUC__)
                left = (MotionSample151CD7BC *)((u32)left - sizeof(*left));
#endif
                if (older < 0) {
                    older = actor[0x25] - 1;
                    left = MOTION_SAMPLE_151CDE20(points, older);
                }
#if !defined(__sgi) || defined(__GNUC__)
                else {
                    left--;
                }
#endif
                right = MOTION_SAMPLE_151CDE20(points, index);
                LOAD_POSITION_151CDE20(current, right);
                LOAD_POSITION_151CDE20(previous, left);
            } while (index != *(s8 *)(actor + 0x2D));
        }
    }
    return commands;
}
#undef LOAD_POSITION_151CDE20
#undef MOTION_SAMPLE_151CDE20

extern f32 D_800AAF5C[][3], D_800AAF74[3];
extern u8 D_800AAF80[];
extern GameTextureSource D_80091154;
typedef struct {
    u8 *actor;
    u8 identity;
    u8 pad5[3];
    f32 width;
    u8 alpha;
    u8 side;
} RibbonState151D014C;

/* Draw six camera-facing quads between two transformed points on the actor. */
s32 func_151D014C(s32 commands, struct260 *record, s16 view) {
    s32 segment;
    Vtx *v;
    f32 *camera;
    u8 sync;
    Gfx *dl;
    RibbonState151D014C *state;
    u8 *actor;
    u8 *dirty;
    PositionVector151D0F60 edge;
    Vtx *second;
    union { f32 coords[3]; PositionVector151D0F60 point; } start;
    f32 end[3];
    f32 delta[3];
    f32 dx, dy, dz;
    PositionVector151D0F60 position;
    volatile f32 progress;
    f32 length;
    f32 amplitude;
    s32 nearT;
    f32 startScale;
    f32 farScale;
    f32 scale;
    f32 phase, texture, nextTexture;

    dl = (Gfx *)commands;
    actor = *(u8 **)((u8 *)record + 0x28);
    state = (RibbonState151D014C *)((u8 *)record + 0x28);

    dirty = &sync;
    if (*(s32 *)actor == 0 || state->identity != actor[0x3B]) {
        record->unkE = -1;
        return (s32)dl;
    }
    if (*(u8 **)(actor + 0x1D4) == NULL) return (s32)dl;
    func_151D5D60(&record->unk14, view, 0x1C0, &v, NULL);
    if (v == NULL) return (s32)dl;

    sync = 1;
    func_15143134(D_800AAF5C[state->side], start.coords, *(u8 **)(actor + 0x1D4) + 0x80);
    func_15143134(D_800AAF74, end, (D_800AAF80[state->side] << 6) + *(u8 **)(actor + 0x1D4));
    camera = func_15144B34(view);
    dl = func_15142B7C(dl, 0x200005, 0x60600);
    dl = func_15142E24(dl, &D_80091154, 0, 0, 0, 0, 0x7F, 0, NULL, dirty, 3);
    dl = func_1513F4E4(dl, 0x3B, dirty);
    dl = func_15142C10(dl, 255, 255, 255, state->alpha, dirty);
    dl = func_15142FBC(dl, D_800D2C9C | 0x80000 | 0x2CA0,
                       D_800A4AC8[7] | D_800A4AC8[6], dirty);
    delta[0] = end[0] - start.point.x;
    delta[1] = end[1] - start.point.y;
    delta[2] = end[2] - start.point.z;
    length = func_15143E64(delta);

    dx = (delta[0] * 0.5f + start.point.x) - camera[0];
    dy = (delta[1] * 0.5f + start.point.y) - camera[1];
    dz = (delta[2] * 0.5f + start.point.z) - camera[2];
    edge.x = delta[1] * dz - dy * delta[2];
    edge.y = delta[2] * dx - dz * delta[0];
    edge.z = delta[0] * dy - dx * delta[1];
    scale = edge.x * edge.x + edge.y * edge.y + edge.z * edge.z;
    if (scale == 0.0f) {
        edge.x = 0.0f;
        edge.y = 0.0f;
        edge.z = 0.0f;
    } else {
        scale = (35.0f * state->width) / sqrtf(scale);
        edge.x = edge.x * scale;
        edge.y = edge.y * scale;
        edge.z = edge.z * scale;
    }
    dx = delta[0] * (1.0f / 6.0f);
    dy = delta[1] * (1.0f / 6.0f);
    dz = delta[2] * (1.0f / 6.0f);
    if (length < 20.0f) {
        amplitude = 0.0f;
    } else if (length < 70.0f) {
        amplitude = (length - 20.0f) * 0.02f * 0.6f;
    } else {
        amplitude = 0.6f;
    }
    position = start.point;
    progress = 0.0f;
    phase = 0.0f;
    texture = 0.0f;
    segment = 0;
    do {
        startScale = 1.0f - sinf(phase) * amplitude;
        v->v.ob[0] = edge.x * startScale + position.x;
        v->v.ob[1] = edge.y * startScale + position.y;
        v->v.ob[2] = edge.z * startScale + position.z;
        v->v.cn[0] = 255;
        v->v.cn[1] = 255;
        v->v.cn[2] = 255;
        v->v.cn[3] = 255;
        v->v.tc[0] = 0;
        nearT = (s32)texture;
        v->v.tc[1] = nearT;
        v++;
        second = v;
        second->v.ob[0] = position.x - edge.x * startScale;
        second->v.ob[1] = position.y - edge.y * startScale;
        second->v.ob[2] = position.z - edge.z * startScale;
        second->v.cn[0] = 255;
        second->v.cn[1] = 255;
        second->v.cn[2] = 255;
        second->v.cn[3] = 255;
        second->v.tc[0] = 0x7C0;
        second->v.tc[1] = nearT;
        v++;

        phase = phase + 0.5235987902f;
        farScale = 1.0f - sinf(phase) * amplitude;
        v->v.ob[0] = position.x + dx - edge.x * farScale;
        v->v.ob[1] = position.y + dy - edge.y * farScale;
        v->v.ob[2] = position.z + dz - edge.z * farScale;
        v->v.cn[0] = 255;
        v->v.cn[1] = 255;
        v->v.cn[2] = 255;
        v->v.cn[3] = 255;
        v->v.tc[0] = 0x7C0;
        nextTexture = texture + (2048.0f / 6.0f);
        v->v.tc[1] = nextTexture;
        v++;
        v->v.ob[0] = position.x + dx + edge.x * farScale;
        v->v.ob[1] = position.y + dy + edge.y * farScale;
        v->v.ob[2] = position.z + dz + edge.z * farScale;
        v->v.cn[0] = 255;
        v->v.cn[1] = 255;
        v->v.cn[2] = 255;
        v->v.cn[3] = 255;
        v->v.tc[0] = 0;
        v->v.tc[1] = nextTexture;
        v++;

        gSPVertex(dl++, v - 4, 4, 0);
        gSP1Triangle(dl++, 0, 1, 2, 0);
        gSP1Triangle(dl++, 0, 2, 3, 0);
        texture = nextTexture;
        position.x += dx;
        position.y += dy;
        position.z += dz;
        progress += (1.0f / 6.0f);
        segment++;
    } while (segment != 6);
    return (s32)dl;
}

typedef struct {
    s16 x, y, z;
    s16 radiusX, height, radiusZ;
    u8 padding[4];
    f32 angle;
    u8 reserved;
    u8 flags;
} TrailBounds151432BC;

typedef struct {
    s16 reserved;
    s16 visibleViews;
} GroundEmitterGate151CE6D0;

typedef struct {
    TrailBounds151432BC *bounds;
    f32 rate;
    f32 accumulator;
    GroundEmitterGate151CE6D0 *gate;
    HeightResult71820 ground;
} GroundEmitter151CE6D0;

typedef struct {
    struct260 header;
    u8 pad24[4];
    GroundEmitter151CE6D0 emitter;
} GroundEmitterRecord151CE6D0;

typedef struct {
    u8 type;
    u8 variant;
    u16 settings;
    s16 lifetime;
    u8 reserved06[2];
    s32 field08, field0C;
    u8 red, green, blue, alpha;
    f32 parameter14, parameter18;
    f32 position[3];
    f32 field28, field2C, field30;
    f32 field34, field38, scale;
    u32 flags;
    u8 intensity, field45, field46, field47;
    GroundEmitterGate151CE6D0 *gate;
    u8 reserved4C[12];
} GroundEffect151CE6D0;

extern f32 D_800AAFF0, D_800AAFF4, D_800AAFF8;
extern s32 D_800A4AA0;
void func_151432BC(TrailBounds151432BC *, f32 *, f32 *, f32 *, f32 *);
s32 func_1504530C(f32 *, f32, HeightResult71820 *);
/* The effect allocator passes this address to func_151400D0. IDO keeps it
 * in pointer form. The SDK32 C declaration in functions.h takes an s32. */
#if defined(__sgi) && !defined(__GNUC__)
typedef s32 *GroundEffectTable151CE6D0;
#else
typedef s32 GroundEffectTable151CE6D0;
#endif
void *func_1513D2F0(void *, GroundEffectTable151CE6D0, u8, u8, u8, u8, u8,
                    s32, s32, s32, u8, s32);

/* Consume one accumulated unit per attempt. A hidden emitter still spends its
 * units, and a failed ground query skips only the current effect. */
void func_151CE6D0(struct260 *record) {
    GroundEmitter151CE6D0 *emitter;
    s32 view;
    s16 visible;
    GroundEffect151CE6D0 effect;

    emitter = &((GroundEmitterRecord151CE6D0 *)record)->emitter;
    emitter->accumulator += (D_800AAFF0 + func_150ADA68() * D_800AAFF4)
                          * D_800AAFF8 * D_800BE9A4 * emitter->rate;
    if (emitter->accumulator > 1.0f) {
        for (view = 0, visible = 0; view <= D_80082FA0; view++) {
            visible |= 1U << view;
        }
        if (!(emitter->gate->visibleViews & visible)) {
            do {
                emitter->accumulator -= 1.0f;
            } while (emitter->accumulator > 1.0f);
        } else {
            f32 top;

            /* The consumer copies 0x58 bytes. Keep the unused bytes untouched. */
            effect.type = 0x6A;
            effect.variant = 0;
            effect.settings = 0x2203;
            effect.lifetime = 100;
            effect.field08 = 0;
            effect.field0C = 0;
            effect.red = 255;
            effect.green = 255;
            effect.blue = 255;
            effect.alpha = 255;
            effect.field2C = 0.0f;
            effect.field30 = 0.0f;
            effect.field38 = 0.0f;
            effect.scale = 1.0f;
            effect.flags = 0x01CC0061;
            effect.field45 = 255;
            effect.field46 = 0;
            effect.field47 = 7;
            effect.gate = emitter->gate;

            do {
                effect.field28 = (func_150ADA68() * 409.0f + (-1308.0f)) * 0.001f;
                effect.field34 = (func_150ADA68() * 121.0f + 23.0f) * 0.001f;
                effect.parameter14 = func_150ADA68() * 25.0f + 10.0f;
                effect.parameter18 = func_150ADA68() * 60.0f + 60.0f;
                func_151432BC(emitter->bounds, &effect.position[0], &effect.position[2],
                              &top, &effect.position[1]);
                if (func_1504530C(effect.position, top, &emitter->ground)) {
                    effect.position[1] = emitter->ground.height;
                    effect.intensity = (u32)func_150ADA20() % 101U + 155;
                    func_1513D2F0(&effect, (GroundEffectTable151CE6D0)&D_800A4AA0,
                                  0x1C, 0, 0, 0x22, 0, 0, 0, 0,
                                  record->pad0[0xC], record->pad0[1]);
                }
                emitter->accumulator -= 1.0f;
            } while (emitter->accumulator > 1.0f);
        }
    }
}
