#include "game/angular_trail.h"
#include <ultra64.h>
#include "structs.h"
typedef struct HeightResult71820 {
    f32 height; s16 vertices[9]; s16 pad16; u32 metadata;
    u8 flags, state; u16 pad1E; s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } ActorTrailAngles151B01B8;
typedef struct {
    f32 position[3], timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3]; f32 opaqueChance; s16 firstValue, secondValue; s32 requestValue;
} ActorTrail151B01B8;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_15143874(s16, f32, f32 *, f32 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
s32 func_1504697C(f32 *, u16, f32, HeightResult71820 *);
void *func_15136698(f32, f32, u8, u8, s16, s16 *, vertex *, s32, s32, u8, s32);
void func_151D9B8C(u8, f32, u8, s16 *, f32 *, s16, u8, u8, u8, u8, s32);
void func_151DAB58(u8, f32, u8, void *, u8, u8, s32);

extern s32 D_800BE9E4;
f32 func_151423D8(u8);

/* Particle and trail routines from asm/1DD500.s. */

typedef struct { f32 x, y, z; } TrailPoint151B0050;
extern f32 D_800AA28C, D_800AA290, D_800AA294, D_800AA298, D_800AA29C;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, TrailPoint151B0050 *);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
    f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

/* Snapshot position before the providers and submit all captured trail fields. */
s32 func_151B0050(s32 kind, s16 index, f32 x, f32 y, f32 z,
    f32 unused5, f32 unused6, f32 unused7, s16 pitch, s16 heading,
    f32 unused10, s32 unused11, f32 unused12, s32 unused13, u8 slot) {
    TrailPoint151B0050 position;
    TrailPoint151B0050 direction;
    f32 speedSample;
#if !defined(__sgi) || defined(__GNUC__)
    struct { f32 extentSample; u32 durationSample, colorSample; f32 timeSample; } captures;
#endif

    position.x = x;
    position.y = y;
    position.z = z;
    speedSample = func_150ADA68();
    func_15143794(heading, pitch,
        speedSample * D_800AA28C + D_800AA290, &direction);
    /* IDO evaluates these draws left to right. Sequence them explicitly on other compilers. */
#if defined(__sgi) && !defined(__GNUC__)
    func_151DA6F8(&position, &direction,
        func_150ADA68() * (f32)(s32)0 + D_800AA294,
        (s16)((u32)func_150ADA20() % 20U + 31), (u8)((u32)func_150ADA20() % 101U + 155),
        func_150ADA68() * D_800AA298 + D_800AA29C,
#else
    captures.extentSample = func_150ADA68();
    captures.durationSample = (u32)func_150ADA20();
    captures.colorSample = (u32)func_150ADA20();
    captures.timeSample = func_150ADA68();
    func_151DA6F8(&position, &direction,
        captures.extentSample * (f32)(s32)0 + D_800AA294, /* Retain the explicit zero multiply. */
        (s16)(captures.durationSample % 20U + 31), (u8)(captures.colorSample % 101U + 155),
        captures.timeSample * D_800AA298 + D_800AA29C,
#endif
        ((u32)func_150ADA20() & 1) + 3, 1, 1.0f, 1.0f,
        0, 0, 0, 16, 15, 0, slot, 1);
    return 1;
}

extern u8 D_800A3FD8[];
extern f32 D_800AA120[], D_800AA2A0, D_800AA2A4, D_800AA2A8, D_800AA2AC, D_800AA2B0;
s32 func_15134070(u8 *);
void func_15143134(f32 *, f32 *, u8 *);

/* Build an angular trail for the actor unless its selected type is disabled. */
void func_151B01B8(u8 *actor, u8 *source) {
    ActorTrail151B01B8 trail;
    ActorTrailAngles151B01B8 angles;
    u8 heading;
    HeightResult71820 surface;
    s32 type;

    if (actor != NULL && *(u8 **)(actor + 0x1D4) != NULL && (actor[0x74] & 15) != 15) {
        func_1504715C(&surface, (HeightActor71820 *)actor);
        type = source != NULL ?
            ((source[4] == 0x53 || source[4] == 0xA5) ? 4 : func_15134070(source)) : 4;
        if (type != 99) {
            /* The event source is no longer needed. Keep the selected record across the transform. */
            source = &D_800A3FD8[type * 16];
            if (source[14] != 2) {
                heading = (*(u16 *)(actor + 0x7A) >> 8) + 64;
                func_15143134(D_800AA120, trail.position, *(u8 **)(actor + 0x1D4) + 0x180);
                trail.timeBase = D_800AA2A0;
                trail.countBase = 10;
                trail.countRange = 20;
                angles.firstAngleBase = heading - 104;
                angles.firstAngleRange = 208;
                angles.secondAngleBase = -27;
                angles.secondAngleRange = 54;
                trail.requestSelectorBase = 3;
                trail.requestSelectorRange = 2;
                trail.durationBase = 30;
                trail.durationRange = 40;
                trail.modeBase = 155;
                trail.modeRange = 100;
                trail.timeRange = D_800AA2A4;
                trail.scaleBase = D_800AA2A8;
                trail.scaleRange = D_800AA2AC;
                trail.radiusBase = 6.0f;
                trail.radiusRange = D_800AA2B0;
                trail.opaqueChance = 0.5f;
                if (source[14] == 1) trail.selector = 1;
                else trail.selector = 0;
                trail.firstValue = 16;
                trail.secondValue = 15;
                trail.requestValue = 0;
                func_15153F18(&angles, &trail, (s32)&surface, 255, 1);
            }
        }
    }
}

/* Note 362: original ROM blood effect and dependencies. */
extern f32 D_800AA2B4, D_800AA2B8, D_800AA2BC, D_800AA2C0, D_800AA2C4;
extern f32 D_800AA2C8, D_800AA2CC, D_800AA2D0, D_800AA2D4, D_800AA2D8, D_800AA2DC;

/* Scatter impacts around the actor, stopping at the first rejected surface. */
void func_151B03B8(struct127 *actor, u8 slot, s32 context) {
    ActorTrail151B01B8 trail;
    ActorTrailAngles151B01B8 angles;
    HeightResult71820 surface, ground;
    vertex probe, point, center;
    HeightResult71820 centerGround;
    vertex centerProbe;
    s32 count;

    if (actor == NULL) return;
    func_1504715C(&surface, (HeightActor71820 *)actor);
    trail.position[0] = actor->x_position;
    trail.position[1] = actor->y_position;
    trail.position[2] = actor->z_position;
    trail.timeBase = D_800AA2B4;
    trail.timeRange = D_800AA2B8;
    trail.scaleBase = D_800AA2BC;
    trail.scaleRange = D_800AA2C0;
    trail.radiusBase = 18.0f;
    trail.radiusRange = D_800AA2C4;
    trail.countBase = 10;
    trail.countRange = 0;
    angles.firstAngleBase = 0;
    angles.firstAngleRange = 255;
    angles.secondAngleBase = -63;
    angles.secondAngleRange = 45;
    trail.requestSelectorBase = 3;
    trail.requestSelectorRange = 2;
    trail.durationBase = 40;
    trail.durationRange = 20;
    trail.modeBase = 155;
    trail.modeRange = 100;
    trail.opaqueChance = 0.5f;
    trail.selector = 0;
    trail.firstValue = 16;
    trail.secondValue = 15;
    trail.requestValue = 0;
    func_15153F18(&angles, &trail, (s32)&surface, 255, 1);

    count = (u32)func_150ADA20() % 6U + 12;
    ground.height = D_800AA2C8;
    ground.value = ground.state = ground.flags = ground.metadata = 0;
    probe.y = actor->y_position + 100.0f;
    while (count) {
        u32 angle = func_150ADA20();
        func_15143874(angle & 255, func_150ADA68() * 100.0f + 110.0f, &point.x, &point.z);
        point.x += actor->x_position;
        point.z += actor->z_position;
        probe.x = point.x;
        probe.z = point.z;
        if (!func_15046C80(&probe.x, 0, actor->y_position - 500.0f, &ground) || ground.state == 3) return;
        point.y = ground.height + 10.0f;
        if (func_150ADA20() & 1) {
            f32 draw = func_150ADA68();
            func_151D9B8C(0, draw * 4.5f + 15.0f, (u8)(func_150ADA68() * 100.0f + 155.0f),
                          ground.vertices, &point.x, 100, 0, 1, 0, slot, context);
        } else {
            f32 draw = func_150ADA68();
            func_151DAB58(0, draw * D_800AA2CC + D_800AA2D0, (u8)(func_150ADA68() * 100.0f + 155.0f),
                          &point, 1, slot, context);
        }
        count--;
    }

    /* The center uses a fresh result and the direct ground query. */
    center.x = actor->x_position;
    center.y = actor->y_position;
    center.z = actor->z_position;
    centerGround.height = D_800AA2D4;
    centerGround.metadata = centerGround.flags = centerGround.state = centerGround.value = 0;
    centerProbe.x = center.x;
    centerProbe.y = center.y + 100.0f;
    centerProbe.z = center.z;
    if (!func_1504697C(&centerProbe.x, 0, center.y - 500.0f, &centerGround) || centerGround.state == 3) return;
    center.y = centerGround.height + 10.0f;

    /* Draw size, growth, colors and lifetime in retail order. */
    {
        f32 size = func_150ADA68();
        f32 growth = func_150ADA68();
        u32 red = func_150ADA20();
        u32 green = func_150ADA20();
        u32 duration = func_150ADA20();
        func_15136698((size * 40.0f + 120.0f) * D_800AA2D8,
                      (growth * 123.0f + 123.0f) * D_800AA2DC,
                      red % 101U + 155, green % 101U + 100,
                      duration % 56U + 70, centerGround.vertices, &center, 0, 1, slot, context);
    }
}

typedef struct {
    u8 *owner;
    u8 identity, private05[3];
} OwnerBinding151B09BC;
typedef struct {
    u8 *owner;
    u8 identity, private05[3];
    u32 zeroed[10];
    u32 groups[8][3];
    f32 zero90;
    u8 selector, private95[3];
} OwnerRecord151B09BC;
extern u8 D_800A3FE6[];
void func_151494E0(void *, u8);
void *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Register the owner and create its effect record with the captured selector. */
u8 *func_151B09BC(u8 *owner, u8 *source, s16 duration, u8 channel, s32 context) {
    u8 *created;
    OwnerRecord151B09BC record;
    s32 type;
    s16 chosenDuration;
    u8 countdown;
    OwnerBinding151B09BC binding;
    s32 i;

    if (owner == NULL) return NULL;
    type = source != NULL ? ((source[4] == 0x53 || source[4] == 0xA5) ? 4 : func_15134070(source)) : 4;
    if (type == 99) return NULL;
    i = D_800A3FE6[type * 16]; /* The category is consumed before the clear loop. */
    if (i == 2) return NULL;
    if (i == 1) record.selector = 1;
    else record.selector = 0;
    binding.owner = owner;
    binding.identity = owner[0x3B];
    func_151494E0(&binding, 19);
    countdown = 0;
    if (duration == -1) chosenDuration = 300;
    else { chosenDuration = duration; countdown = 1; }
    record.owner = owner;
    record.identity = owner[0x3B];
    record.zero90 = 0.0f;
    record.zeroed[0] = 0;
#if defined(__sgi) && !defined(__GNUC__)
    /* Keep the first clear with the owner snapshot in IDO's schedule. */
clearRemainingRecordFields:
#endif
    record.zeroed[1] = 0;
    record.zeroed[2] = 0;
    record.zeroed[3] = 0;
    record.zeroed[4] = 0;
    record.zeroed[5] = 0;
    record.zeroed[6] = 0;
    record.zeroed[7] = 0;
    record.zeroed[8] = 0;
    record.zeroed[9] = 0;
    /* Bias the index by three rows to keep the IDO unrolled cursor at sp+0x68. */
    for (i = 3; i < 11; i++) {
        record.groups[i - 3][0] = 0;
        record.groups[i - 3][1] = 0;
        record.groups[i - 3][2] = 0;
    }
    created = func_151491F4(chosenDuration, -1, 19, countdown, 15, sizeof(record), channel, context);
    if (created != NULL) memcpy(created + 0x28, &record, sizeof(record));
    return created;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AttachmentMotion151B0B88;

typedef struct AttachmentSlot151B0B88 {
    u8 *child;
    s32 ticks;
    struct AttachmentSlot151B0B88 *next;
} AttachmentSlot151B0B88;

typedef struct {
    u8 *owner;
    u8 identity, pad[3];
    s32 active;
    AttachmentSlot151B0B88 slots[11];
    f32 pending;
    u8 selector;
} AttachmentState151B0B88;

typedef struct {
    u8 joint, pad[3];
    TrailPoint151B0050 offset;
} AttachmentPoint151B0B88;

typedef struct {
    TrailPoint151B0050 motion;
    f32 scale;
    u8 flags[4];
    f32 extent[4];
    u8 flip, selector, pad[2];
} AttachmentPayload151B0B88;

typedef struct {
    u8 kind, pad;
    s16 mode, lifetime, reserved;
    s32 field08, field0C;
    u8 color[4];
    f32 field14, field18;
    TrailPoint151B0050 position, previous, scale;
    u32 flags;
    u8 intensity, alpha, private46[18];
} AttachmentDescriptor151B0B88;

extern AttachmentPoint151B0B88 D_800AA12C[], D_800AA1DC[];
extern u8 D_800AB310[];
extern f32 D_800BE9A4, D_800BE9A8;
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
extern f32 D_800AA2E0, D_800AA2E4, D_800AA2E8, D_800AA2EC;
void func_151B1918(u8 *);
void func_1513F680(struct171 *, u8, u8, u8, u8);

/* Track eleven joints and recycle released child slots as emissions become due. */
void func_151B0B88(u8 *record) {
    AttachmentState151B0B88 *state;
    u8 invalid;
    AttachmentSlot151B0B88 *slot, *head, *tail;
    s32 i, count, available, skip;
    AttachmentDescriptor151B0B88 descriptor;
    AttachmentPayload151B0B88 payload;
    AttachmentPoint151B0B88 *point;
    u8 *child;
    f32 *local;
    AttachmentMotion151B0B88 *velocity;

    invalid = 0;
    state = (AttachmentState151B0B88 *)(record + 0x28);
    if (*(s32 *)((volatile AttachmentState151B0B88 *)state)->owner == 0 || state->identity != state->owner[0x3B]) invalid = 1;
    state = (AttachmentState151B0B88 *)(record + 0x28);
    if (!invalid) {
        if (*(u8 **)(state->owner + 0x1D4) != NULL && (state->owner[0x74] & 15) != 15) {
            tail = head = NULL;
            count = 0;
            for (i = 0; i < 11; ++i) {
                slot = &state->slots[i];
                if (slot->child != NULL) {
                    child = slot->child;
                    *(TrailPoint151B0050 *)(child + 0x40) = *(TrailPoint151B0050 *)(child + 0x34);
                    local = state->owner[4] == 0x36 ? &D_800AA1DC[i].offset.x : &D_800AA12C[i].offset.x;
                    child = state->owner[4] == 0x36 ? *(u8 **)(state->owner + 0x1D4) + D_800AA1DC[i].joint * 64 : *(u8 **)(state->owner + 0x1D4) + D_800AA12C[i].joint * 64;
                    func_15143134(local, (f32 *)(slot->child + 0x34), child);
                    slot->ticks -= D_800BE9E4;
                    if (slot->ticks < 0) {
                        child = slot->child;
                        velocity = (AttachmentMotion151B0B88 *)(child + 0x110);
                        velocity->x = (*(f32 *)(child + 0x34) - *(f32 *)(child + 0x40)) * D_800BE9A8;
                        velocity->y = 0.0f;
                        child = slot->child;
                        velocity->z = (*(f32 *)(child + 0x3C) - *(f32 *)(child + 0x48)) * D_800BE9A8;
                        func_1513F680((struct171 *)slot->child, 16, 27, 0, 16);
                        child = slot->child;
                        *(u32 *)(child + 0x58) |= 1;
                        slot->child = NULL;
                        --state->active;
                        available = 1;
                    } else available = 0;
                } else available = 1;
                if (available) {
                    if (tail == NULL) tail = slot;
                    slot->next = head;
                    head = slot;
                    ++count;
                }
            }
            if (count) {
                state->pending += func_150ADA68() * D_800AA2E0 * D_800AA2E4 * D_800BE9A4;
                if (state->pending > 1.0f) {
                    tail->next = head;
                    descriptor.kind = D_800AB310[state->selector];
                    descriptor.mode = 0x1001;
                    descriptor.lifetime = func_150ADA20() % 51U + 52;
                    descriptor.field08 = 0;
                    descriptor.field0C = 0;
                    descriptor.color[0] = 0;
                    descriptor.color[1] = 0;
                    descriptor.color[2] = 0;
                    descriptor.color[3] = 255;
                    descriptor.flags = 0;
                    descriptor.scale.x = 1.0f;
                    descriptor.scale.y = 1.0f;
                    descriptor.scale.z = 1.0f;
                    payload.flags[0] = 0;
                    payload.flags[1] = 0;
                    descriptor.previous.x = 0.0f;
                    descriptor.previous.y = 0.0f;
                    descriptor.previous.z = 0.0f;
                    payload.selector = state->selector;
                    payload.flip = func_150ADA20() & 1;
                    payload.extent[0] = 5.0f;
                    payload.extent[1] = 25.0f;
                    payload.extent[2] = 2.0f;
                    descriptor.field14 = 0.0f;
                    descriptor.field18 = 0.0f;
                    payload.extent[3] = 8.0f;
                    do {
                        skip = func_150ADA20() % (u32)count;
                        while (skip--) {
                            tail = head;
                            head = head->next;
                        }
                        point = &D_800AA12C[((u8 *)head - (u8 *)state - 12) / 12];
                        local = &point->offset.x;
                        descriptor.alpha = func_150ADA20() % 101U + 100;
                        descriptor.intensity = func_150ADA20() % 101U + 155;
                        payload.flags[2] = func_150ADA20() % 5U + 4;
                        payload.flags[3] = func_150ADA20() % 5U + 4;
                        payload.scale = (func_150ADA68() * 506.0f + D_800AA2E8) * D_800AA2EC;
                        func_15143134(local, &descriptor.position.x,
                                      point->joint * 64 + *(u8 **)(state->owner + 0x1D4));
                        descriptor.previous = descriptor.position;
                        func_150ADA20();
                        child = func_1513D524(&descriptor, 17, 0, 0, 16, 2, 40, record[12], record[1]);
                        head->child = child;
                        if (child != NULL) {
                            memcpy(child + 0x110, &payload, 40);
                            head->ticks = func_150ADA20() % 31U + 20;
                            head = head->next;
                            tail->next = head;
                            --count;
                            ++state->active;
                        }
                        state->pending -= 1.0f;
                    } while (state->pending > 1.0f && count);
                }
            }
        } else if (state->active) func_151B1918(record);
    }
    if (invalid) *(s16 *)(record + 14) = -1;
}

extern f32 D_800BE9A4, D_800AA2F0, D_800AA2F4, D_800AA2F8;

/* Integrate the detached effect and emit one impact when its enabled probe hits. */
s8 func_151B118C(u8 *effect) {
    union { struct { f32 height, x, z; } initial; struct { f32 height, oldVertical, acceleration; } vertical; struct { f32 x, y, z; } position; } stage;
    f32 moveZ;
    s8 active;
    f32 oldY;
    f32 oldZ;
    volatile f32 oldX;
    TrailPoint151B0050 probe;
    TrailPoint151B0050 impact;
    f32 extent;
    u8 *parameters;
    f32 moveX;
    f32 moveY;

    stage.initial.height = *(f32 *)(effect + 0x38);
    oldY = stage.initial.height;
    parameters = effect + 0x110;
    stage.initial.x = *(f32 *)(effect + 0x110);
    oldX = stage.initial.x;
    stage.initial.z = *(f32 *)(effect + 0x118);
    oldZ = stage.initial.z;
    active = 1;
    *(f32 *)(effect + 0x110) = stage.initial.x * (0.25f * D_800BE9A4);
    *(volatile f32 *)(effect + 0x118) = stage.initial.z * (0.25f * D_800BE9A4);
    extent = *(volatile f32 *)&D_800BE9A4;
    stage.vertical.height = stage.initial.height;
    stage.vertical.oldVertical = *(volatile f32 *)(effect + 0x114);
    stage.vertical.acceleration = *(volatile f32 *)(effect + 0x11C) * extent;
    moveX = (*(f32 *)(effect + 0x110) + oldX) * 0.5f * extent;
    moveY = stage.vertical.oldVertical * extent + stage.vertical.acceleration * extent * 0.5f;
    moveZ = (*(f32 *)(effect + 0x118) + oldZ) * 0.5f * extent;
    extent = *(f32 *)(effect + 0x34);
    *(f32 *)(effect + 0x114) = stage.vertical.oldVertical + stage.vertical.acceleration;
    *(f32 *)(effect + 0x38) = stage.vertical.height + moveY;
    stage.initial.height = *(f32 *)(effect + 0x40);
    *(f32 *)(effect + 0x34) = extent + moveX;
    *(volatile f32 *)(effect + 0x3C) = *(f32 *)(effect + 0x3C) + moveZ;
    extent = *(volatile f32 *)(effect + 0x48);
    *(volatile f32 *)(effect + 0x40) = stage.initial.height + moveX;
    stage.position.z = *(volatile f32 *)(effect + 0x3C);
    *(volatile f32 *)(effect + 0x44) = *(f32 *)(effect + 0x44) + moveY;
    *(f32 *)(effect + 0x48) = extent + moveZ;
    stage.position.x = *(f32 *)(effect + 0x34);
    stage.position.y = *(f32 *)(effect + 0x38);
    extent = stage.position.x + (*(f32 *)(effect + 0x40) - stage.position.x) * D_800AA2F0;
    moveY = stage.position.y + (*(f32 *)(effect + 0x44) - stage.position.y) * D_800AA2F0;
    stage.position.z = stage.position.z + (*(f32 *)(effect + 0x48) - stage.position.z) * D_800AA2F0;
    *(f32 *)(effect + 0x40) = extent;
    *(f32 *)(effect + 0x44) = moveY;
    *(f32 *)(effect + 0x48) = stage.position.z;
    if (parameters[0x24] != 0) {
        probe.x = stage.position.x;
        probe.y = oldY - *(f32 *)(effect + 0x30);
        probe.z = *(f32 *)(effect + 0x3C);
        if (func_15046C80((f32 *)&probe, 0,
            *(f32 *)(effect + 0x38) - *(f32 *)(effect + 0x30), (HeightResult71820 *)(effect + 0x78)) != 0) {
            impact.x = probe.x;
            impact.z = probe.z;
            impact.y = *(f32 *)(effect + 0x78) + 5.0f;
            extent = ((*(f32 *)(parameters + 0x18) + *(f32 *)(parameters + 0x20) * 0.5f) + (*(f32 *)(parameters + 0x1C) * 0.5f + *(f32 *)(parameters + 0x14))) * 0.5f;
            if ((u32)func_150ADA20() & 1) {
                func_151D9B8C(parameters[0x25], extent * D_800AA2F4, effect[0x5C], (s16 *)(effect + 0x7C),
                    (f32 *)&impact, 100, 0, 1, 0, effect[0xC], effect[1]);
            } else {
                func_151DAB58(parameters[0x25], extent * D_800AA2F8, effect[0x5C],
                    (f32 *)&impact, 1, effect[0xC], effect[1]);
            }
            active = 0;
        }
    }
    return active;
}

s32 func_151B1478(u8 *arg0) {
    s32 temp_v0 = *(s16 *)(arg0 + 0x1C);

    if (temp_v0 < 0x20) {
        s32 temp_v1 = temp_v0 << 3;
        if (temp_v1 < *(u8 *)(arg0 + 0x5C)) {
            *(u8 *)(arg0 + 0x5C) = temp_v1;
        }
    }
    return 1;
}

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 sqrtf(f32);
extern f32 D_800DD1E8[];
extern f32 D_800DD1D8[];
extern f32 D_800BE9A8;
extern f32 D_800AA2FC;
f32 sinf(f32);
f32 cosf(f32);

/* Slot 16 uses a fixed quarter scale for the projected tilt. */
Vtx *func_151B14AC(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 sine, limitOrCosine;
    f32 down, along, across, rise;
    f32 projection, sign;
    f32 angle;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }

    /* Clamp the angle before applying the direction of the tilt. */
    sign = -1.0f;
    projection = (D_800DD1E8[view] * (*(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34)) -
                  (*(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C)) * D_800DD1D8[view]) * D_800BE9A8;
    if (projection < 0.0f) {
        sign = 1.0f;
        projection = -projection;
    }
    limitOrCosine = D_800AA2FC;
    angle = 0.25f * sqrtf(projection);
    if (angle > limitOrCosine) {
        angle = limitOrCosine;
    }
    angle *= sign;
    sine = sinf(angle);
    limitOrCosine = cosf(angle);
    across = *(f32 *)(actor + 0x2C) * limitOrCosine;
    rise = *(f32 *)(actor + 0x2C) * sine;
    down = *(f32 *)(actor + 0x30) * limitOrCosine;
    along = *(f32 *)(actor + 0x30) * sine;

    cursor[0].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * -across);
    cursor[0].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + rise);
    cursor[0].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * -across);
    cursor[0].v.flag = 0;

    cursor[1].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * across);
    cursor[1].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - rise);
    cursor[1].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * across);
    cursor[1].v.flag = 0;

    cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * (across - along));
    cursor[2].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - rise - down);
    cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * (across - along));
    cursor[2].v.flag = 0;

    cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * -(across + along));
    cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + rise - down);
    cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * -(across + along));
    cursor[3].v.flag = 0;
    return first;
}

/* Advance two phase bytes and ease the planar position toward their sampled offsets. */
s32 func_151B1828(u8 *state) {
    f32 secondSample;
    f32 firstCurrent;
    f32 firstSample;
    f32 secondCurrent;
    u8 *parameters = state;

    state[0x120] += (s32)*(s8 *)(state + 0x122) * (u32)D_800BE9E4;
    state[0x121] += (s32)*(s8 *)(state + 0x123) * (u32)D_800BE9E4;
    firstSample = func_151423D8((u8)(state[0x120] - 0x40));
    parameters += 0x110;
    secondSample = func_151423D8((u8)(parameters[0x11] - 0x40));

    firstCurrent = *(f32 *)(state + 0x2C);
    secondCurrent = *(f32 *)(state + 0x30);
    *(f32 *)(state + 0x2C) +=
        ((*(f32 *)(parameters + 0x14) + *(f32 *)(parameters + 0x1C) * firstSample)
         - firstCurrent) * 0.5f;
    *(f32 *)(state + 0x30) +=
        ((*(f32 *)(parameters + 0x18) + *(f32 *)(parameters + 0x20) * secondSample)
         - secondCurrent) * 0.5f;
    return 1;
}

void func_1516972C(void *arg0);

typedef struct {
    void *child;
    s32 first;
    s32 second;
} CleanupSlot1DD500;

/* Release each occupied child before clearing its three-word slot. */
void func_151B1918(u8 *arg0) {
    u8 *cursor;
    CleanupSlot1DD500 *slot;
    s32 offset;

    *(s32 *)(arg0 + 0x30) = 0;
    *(f32 *)(arg0 + 0xB8) = 0.0f;
    arg0 += 0x28;
    cursor = arg0;
    slot = (CleanupSlot1DD500 *)(cursor + 0xC);
    offset = 0;
    do {
        {
            CleanupSlot1DD500 *current = slot;
            if (((CleanupSlot1DD500 *)(cursor + 0xC))->child != NULL) {
                func_1516972C(slot->child);
            }
            current->child = NULL;
            current->first = 0;
            current->second = 0;
            offset += 0xC;
        }
        cursor += 0xC;
        slot++;
    } while (offset != 0x84);
}

/* Only the owner identity word, saved key and event pair are exposed. */
typedef struct {
    void *owner;
    u8 key;
} OwnerIdentity1DD500;
typedef struct {
    void *before;
    void *after;
    u8 before_key;
    u8 after_key;
} OwnerIdentityEvent1DD500;

/* Capture the owner before dispatch, then release or retarget this record. */
void func_151B19A4(struct260 *record, s32 eventAddress, u8 command) {
    u8 *owner = (u8 *)record;
    OwnerIdentity1DD500 *state = (OwnerIdentity1DD500 *)(owner + 0x28);
    OwnerIdentityEvent1DD500 *event = (OwnerIdentityEvent1DD500 *)eventAddress;
    void *saved = state->owner;
    s32 code = command;

    if (command == 0 || command == 0x13) {
        if (saved == event->before || state->key == ((u8 *)event)[4]) {
            func_1516972C(owner);
        }
    } else if (code == 0x2D) {
        void *first;

        if (state->owner == (first = event->before)) {
            state->owner = event->after;
            state->key = event->after_key;
        } else if (state->owner == event->after) {
            state->owner = first;
            state->key = event->before_key;
        }
    }
}

s32 func_151B1A58(s32 arg0) {
    func_151B1918((u8 *)arg0);
    func_1514933C(arg0);
}

s32 func_151B1A84(s32 arg0) {
    func_151B1918((u8 *)arg0);
    func_15149368(arg0);
}

void *func_151491F4(s16 arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);

typedef struct {
    void *owner;
    u8 selector;
    u8 pad5[3];
    f32 value;
} Generated1DD500Payload;

void func_151B1AB0(u8 *owner) {
    u8 *record;
    Generated1DD500Payload payload;

    if (NULL != owner) {
        payload.owner = owner;
        payload.selector = ((u8 *)payload.owner)[0x3B];
        payload.value = 0.0f;
        record = func_151491F4(0x3C, -1, 0x15, 1, 0x11, 0xC, 0xFF, 1);
        if (record != NULL) {
            memcpy(record + 0x28, &payload, sizeof(payload));
        }
    }
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    f32 position[3], velocity[3], acceleration[3];
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[4];
    u8 reserved64[8];
} PairedParticle;
extern f32 D_800BE9A4;
extern TrailPoint151B0050 D_8008FAD0, D_8008FADC;
void *func_15130374(void *, u8, s32, u8, s32);

/* Emit around one of two attachment points, consuming pending units even without a transform. */
void func_151B1B34(u8 *record) {
    Generated1DD500Payload *state;
    TrailPoint151B0050 *origin;
    PairedParticle p;
    s16 angle;
    f32 payload;
    TrailPoint151B0050 first, second;

    state = (Generated1DD500Payload *)(record + 0x28);
    state->value += (697.0f + func_150ADA68() * 342.0f) * 0.001f * D_800BE9A4;
    if (state->value > 1.0f) {
        if (*(u8 **)((u8 *)state->owner + 0x1D4) != NULL) {
            TrailPoint151B0050 localFirst = D_8008FAD0;
            func_15143134(&localFirst.x, &first.x, *(u8 **)((u8 *)state->owner + 0x1D4) + 0x800);
            {
                TrailPoint151B0050 localSecond = D_8008FADC;
                func_15143134(&localSecond.x, &second.x, *(u8 **)((u8 *)state->owner + 0x1D4) + 0x640);
            }

            p.style = 41;
            p.mode = 0xE03;
            p.flags = 0x200005;
            p.color[4] = 176;
            p.color[5] = 160;
            p.color[6] = 42;
            p.color[0] = 64;
            p.color[1] = 11;
            p.color[2] = 106;
            p.field04 = 0;
            p.field0C = 0;
            p.field10 = 0;
            p.color[3] = 255;
            p.color[8] = 255;
            p.callbacks[0] = 3;
            p.callbacks[1] = 3;
            p.field54 = 0.0f;
            p.renderFlags = 0xE05;
            p.callbacks[2] = 10;
            p.callbacks[3] = -1;
            p.field1E = 30;
            p.field20 = 8;
            p.field22 = 50;
            p.scale = 1.02700007f;
            payload = 0.9240000248f;
            do {
                u8 *created;
                s32 heading;
                p.lifetime = func_150ADA20() % 41U + 30;
                p.color[7] = func_150ADA20() % 156U + 100;
                p.width = p.height = func_150ADA68() * 104.0f + 199.0f;
                origin = (func_150ADA20() & 1) ? &first : &second;
                heading = *(u16 *)((u8 *)state->owner + 0x7A);
                heading = ((heading >> 8) + 64) & 255;
                angle = func_150ADA20() % 100U + heading - 49;
                func_15143874(angle, 36.0f, &p.position[0], &p.position[2]);
                p.position[1] = 0.0f;
                p.position[0] += origin->x;
                p.position[1] = origin->y;
                p.position[2] += origin->z;
                func_15143874(angle, (func_150ADA68() * 1497.0f + 995.0f) * 0.01f,
                              &p.acceleration[0], &p.acceleration[2]);
                p.acceleration[1] = 0.0f;
                p.renderFlags &= ~0xC0;
                if (func_150ADA20() & 1) p.renderFlags |= 0x40;
                if (func_150ADA20() & 1) p.renderFlags |= 0x80;
                created = func_15130374(&p, 1, 4, record[12], record[1]);
                if (created != NULL) memcpy(created + 0xA8, &payload, 4);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        } else {
            while (state->value > 1.0f) state->value -= 1.0f;
        }
    }
}

/* Only the record payload's identity word and saved key are exposed. */
typedef struct {
    s32 value;
    u8 key;
} RecordIdentity1DD500;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    s32 first, second;
    u8 firstKey, secondKey;
} IdentitySwap;

/* Retarget a saved record identity, or release it for a matching event. */
void func_151B1FAC(struct260 *record, s32 eventAddress, u8 command) {
    u8 *owner = (u8 *)record;
    RecordIdentity1DD500 *state = (RecordIdentity1DD500 *)(owner + 0x28);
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
    } else if (code == 0) {
        s32 source = *(s32 *)event;
        if (source == state->value || state->key == event[4]) {
            func_1516972C(owner);
        }
    }
}
