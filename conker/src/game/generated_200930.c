#include <ultra64.h>
#include "game/effect_preset.h"
#include "game/projectile_impact.h"
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void func_151D5514(f32 *, u8, s32);
void func_151D3FF4(f32 *, u8, s32);
f32 func_150ADA68(void);
s32 func_150ADA20(void);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);

typedef struct { f32 x,y,z; } BobVector200930;
typedef struct { s16 remaining; u16 reserved; f32 phase,rate,amplitude; } BobState200930;
typedef struct {
    u8 pad0[0x20]; BobVector200930 position;
    u8 pad2C[0x24]; BobVector200930 base;
    u8 pad5C[0x114]; BobState200930 bob;
} BobActor200930;
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
f32 func_15144B68(f32);
f32 sinf(f32);


/* Non-matching placeholders for the text-only asm slice asm/200930.s. */

s32 func_15131828();
s32 func_15131958();

/* Advance the vertical oscillation, or restore the base position. */
s32 func_151D3D50(BobActor200930 *actor) {
    BobState200930 *bob = &actor->bob;

    if (bob->remaining > 0) {
        bob->phase += bob->rate * D_800BE9A4;
        bob->phase = func_15144B68(bob->phase);
        actor->position.y = sinf(bob->phase) * bob->amplitude + actor->base.y;
        bob->remaining -= D_800BE9E4;
    } else {
        actor->position = actor->base;
    }
    return 1;
}


void func_15143134(f32 *, f32 *, u8 *);

/* Without a matrix palette, use the actor position plus the vertical offset. */
void func_151D3E04(u8 *actor, f32 *out, f32 *point, u8 index, f32 height) {
    u8 (*matrices)[0x40] = *(u8 (**)[0x40])(actor + 0x1D4);

    if (matrices != NULL) {
        func_15143134(point, out, matrices[index]);
    } else {
        out[0] = *(f32 *)(actor + 0x14);
        out[1] = *(f32 *)(actor + 0x18) + height;
        out[2] = *(f32 *)(actor + 0x1C);
    }
}


extern struct127 D_800CC2D0[];
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Submit the midpoint and the actor's movement heading relative to its state. */
s32 func_151D3E6C(struct127 *actor, vertex *first, vertex *second, s32 command) {
    f32 x = (first->x + second->x) * 0.5f;
    f32 y = (first->y + second->y) * 0.5f;
    f32 z = (first->z + second->z) * 0.5f;

    {
        u16 heading;
        if (actor->unk31C != NULL) {
            heading = actor->unk76 - actor->unk31C->unk12;
        } else {
            heading = actor->unk76;
        }
        return func_1505D1C4(x, y, z, command, actor - D_800CC2D0, heading, 0, 0);
    }
}

struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Gold effect. Draw the frame before truncating the world position. */
void func_151D3F14(f32 *position, u8 channel, s32 context) {
    Header header;
    Header2 point;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 3 + 4;
    header.unk4 = 0;
    point.unk0 = position[0];
    point.unk4 = position[1];
    point.unk8 = position[2];
    func_151602C0(&header, &point, (u32)func_150ADA20() % 13 + 20, 255, 232, 171, 255, 0, 0, channel, context);
}

/* Pink effect. Draw the frame before truncating the world position. */
void func_151D3FF4(f32 *position, u8 channel, s32 context) {
    Header header;
    Header2 point;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 11 + 20;
    header.unk4 = 0;
    point.unk0 = position[0];
    point.unk4 = position[1];
    point.unk8 = position[2];
    func_151602C0(&header, &point, (u32)func_150ADA20() % 24 + 34, 255, 161, 162, 255, 0, 0, channel, context);
}

extern f32 D_800AB1D0;
f32 func_150484A0(f32, f32);
extern f32 D_800AB1CC;
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);

/* Both effects share a point behind the impact or halfway up the hit actor. */
void func_151D40D4(struct17 *point, struct17 *direction, void *source, void *hit,
                   struct17 *extra, s32 first, s32 second, s32 detail) {
    u16 heading;
    struct17 origin;
    u16 height;

    if (direction != NULL) {
#if defined(__sgi) && !defined(__GNUC__)
        heading = ((u16)(func_150484A0(direction->unk0, direction->unk8) * D_800AB1CC) - 0x4000) | 1;
#else
        heading = ((u16)(u32)(func_150484A0(direction->unk0, direction->unk8) * D_800AB1CC) - 0x4000) | 1;
#endif
        origin.unk0 = point->unk0 + direction->unk0 * -90.0f;
        origin.unk4 = point->unk4 + direction->unk4 * -90.0f;
        origin.unk8 = point->unk8 + direction->unk8 * -90.0f;
    } else {
        origin = *point;
        if (hit != NULL) {
            func_1507C3E0(hit, &height, NULL, NULL);
            origin.unk4 += (s16)height >> 1;
        }
        heading = 0;
    }
    /* The final argument carries a guest pointer in a 32-bit ABI word. */
    func_1505D1C4(point->unk0, point->unk4, point->unk8, first,
                  (struct127 *)source - D_800CC2D0, heading, detail, (s32)&origin);
    func_1505D1C4(point->unk0, point->unk4, point->unk8, second,
                  (struct127 *)source - D_800CC2D0, heading, detail, (s32)&origin);
}

/* Offset the impact heading by a quarter turn when a direction is supplied. */
void func_151D42E8(struct17 *point, struct17 *direction, void *source, struct17 *extra, s32 command) {
    f32 angle;
    u16 heading;

    if (direction != NULL) {
        angle = func_150484A0(direction->unk0, direction->unk8);
#if defined(__sgi) && !defined(__GNUC__)
        heading = ((u16)(angle * D_800AB1D0) - 0x4000) | 1;
#else
        /* Truncate before wrapping a full turn to 16 bits. */
        heading = ((u16)(u32)(angle * D_800AB1D0) - 0x4000) | 1;
#endif
    } else {
        heading = 0;
    }
    func_1505D1C4(point->unk0, point->unk4, point->unk8, command,
                  (struct127 *)source - D_800CC2D0, heading, 0, 0);
}

typedef struct {
    f32 start, end, width, height;
    struct17 rotation, scale, position, velocity, spin;
    f32 angle;
    s32 flags;
    s16 lifetime, id;
    u8 mode;
    s32 data;
    u8 bytes[12];
    u8 *owner;
    u8 group;
    s16 first, last;
} PointEffect200930;

extern f32 D_800AB1D4, D_800AB1D8, D_800AB1DC, D_800AB1E0, D_800AB1E4;
extern f32 D_800AB1E8, D_800AB1EC, D_800AB1F0, D_800AB1F4, D_800AB1F8;
void func_1503F404(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Rotate the effect 180 degrees about X and scale its velocity by the first draw. */
void func_151D4408(struct17 *origin, struct17 *direction, void *matrix, u8 *owner,
                   f32 scale, u8 slot, s32 context) {
    f32 speed;
    PointEffect200930 effect;
    s32 lifetime;
    struct17 translation;
    struct17 stretch;

    func_1503F404(matrix, &translation.unk0, &translation.unk4, &translation.unk8,
                  &effect.rotation.unk0, &effect.rotation.unk4, &effect.rotation.unk8,
                  &stretch.unk0, &stretch.unk4, &stretch.unk8);
    effect.rotation.unk0 += 180.0f;
    {
        f32 sample = func_150ADA68();

        effect.start = 1.0f;
        effect.end = 1.0f;
        effect.width = effect.height = D_800AB1D4 * scale;
        effect.scale.unk0 = 1.0f;
        effect.scale.unk4 = 1.0f;
        effect.scale.unk8 = 1.0f;
        effect.position = *origin;
        speed = (sample * 105.0f + 199.0f) * D_800AB1D8;
        effect.velocity.unk0 = direction->unk0 * speed;
        effect.velocity.unk4 = direction->unk4 * speed;
        effect.velocity.unk8 = direction->unk8 * speed;
        effect.spin.unk0 = (func_150ADA68() * D_800AB1DC + D_800AB1E0) * D_800AB1E4;
        effect.spin.unk4 = 0.0f;
        effect.spin.unk8 = (func_150ADA68() * D_800AB1E8 + D_800AB1EC) * D_800AB1F0;
        effect.angle = (func_150ADA68() * 320.0f + D_800AB1F4) * D_800AB1F8;
        effect.flags = 0x29E8;
        lifetime = (func_150ADA20() & 7) + 28;
        effect.lifetime = lifetime;
        effect.id = 37;
        effect.mode = 0;
        effect.data = 0;
        effect.bytes[0] = 255;
        effect.bytes[1] = 8;
        effect.bytes[2] = 0;
        effect.bytes[3] = 0;
        effect.bytes[4] = 0;
        effect.bytes[5] = 0;
        effect.bytes[6] = 0;
        effect.bytes[7] = 0;
        effect.bytes[8] = 2;
        /* The emitter leaves bytes 9 and 11 untouched. */
        effect.bytes[10] = 1;
        effect.owner = owner;
        effect.group = owner[0x3B];
        effect.first = 6;
        effect.last = 42;
        func_15132A4C(&effect, 3, 255, 0, slot, context);
    }
}

s32 func_151D4668(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151494E0(&temp, 0x3C);
}


typedef struct {
    u8 *actor;
    u8 actorId;
    s16 parameter;
    u8 kind;
    f32 value;
    u8 flags;
    struct17 position;
} ActorEffect151D469C;

extern void (*D_8008FC70[])(u8 *, s16, struct17 *);
void *memcpy(void *, const void *, size_t);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Attach an effect and capture its initial position when the actor is ready. */
void func_151D469C(u8 *actor, u8 kind, s16 lifetime, u8 view, s32 mode) {
    ActorEffect151D469C packet;
    struct260 *effect;

    packet.actor = actor;
    packet.actorId = actor[0x3B];
    packet.kind = kind;
    packet.parameter = -1;
    packet.value = 0.0f;
    packet.flags = 0;
    if (kind == 6) {
        packet.parameter = 0x82;
    }
    if (*(void **)(actor + 0x1D4) && (actor[0x74] & 0xF) != 0xF) {
        D_8008FC70[kind](actor, packet.parameter, &packet.position);
        packet.flags |= 1;
    }
    /* The allocator's pointer-typed seventh argument carries the payload size. */
    effect = func_15149130(lifetime, -1, 0x41, -1, 1, 0x35, (struct37 *)sizeof(packet), view, mode);
    if (effect) {
        /* Retail leaves position unspecified until flag bit 0 is set. */
        memcpy((u8 *)effect + 0x28, &packet, sizeof(packet));
    }
}



typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    struct17 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[10];
} TrailParticle;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} TrailExtra;

extern f32 D_800AB1FC, D_800AB200, D_800AB204, D_800AB208, D_800AB210, D_800AB214;
extern f32 D_800BE9A8;
f32 func_15143E64(f32 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Callback 65 samples the actor attachment and emits particles along short moves. */
void func_151D4794(struct260 *record) {
    ActorEffect151D469C *packet;
    u8 *actor;
    struct17 previous;
    u8 ready;
    f32 delta[3];
    TrailParticle definition;
    TrailExtra extra;
    u8 *effect;

    packet = (ActorEffect151D469C *)((u8 *)record + 0x28);
    actor = packet->actor;
    /* The constructor can leave the first position unspecified. */
#if defined(__sgi) && !defined(__GNUC__)
    previous = packet->position;
#else
    memcpy(&previous, &packet->position, sizeof(previous));
#endif
    ready = packet->flags & 1;
    if (!*(u32 *)actor || actor[0x3B] != packet->actorId) {
        record->unkE = -1;
        return;
    }
    if (*(void **)(actor + 0x1D4) && (actor[0x74] & 0xF) != 0xF) {
        D_8008FC70[packet->kind](actor, packet->parameter, &packet->position);
        packet->flags |= 1;
    }
    /* A newly sampled point only seeds the next segment. */
    if (!ready) {
        return;
    }
    delta[0] = packet->position.unk0 - previous.unk0;
    delta[1] = packet->position.unk4 - previous.unk4;
    delta[2] = packet->position.unk8 - previous.unk8;
    if (func_15143E64(delta) > 5.0f) {
        return;
    }
    packet->value += (D_800AB1FC + func_150ADA68() * D_800AB200) * D_800BE9A4;
    if (packet->value > 1.0f) {
        f32 sample = 0.0f;
        extra.depth = D_800AB204;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.value1E = 70;
        definition.value20 = 3;
        definition.flags58 = 0x90DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value62 = 32;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 70;
        definition.rgba14[0] = 221;
        definition.rgba14[1] = 211;
        definition.rgba14[2] = 205;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 87;
        definition.rgba18[1] = 85;
        definition.rgba18[2] = 90;
        definition.value1C = 255;
        definition.velocity.unk0 = sample;
        definition.velocity.unk4 = sample;
        definition.velocity.unk8 = sample;
        definition.scale = D_800AB208;
        do {
            sample = func_150ADA68();
            definition.position.unk0 = delta[0] * sample + previous.unk0;
            definition.position.unk4 = delta[1] * sample + previous.unk4;
            definition.position.unk8 = delta[2] * sample + previous.unk8;
            {
                f32 speed = D_800BE9A8;
                s32 secondFlag, firstFlag;

                definition.acceleration.unk0 = delta[0] * speed * 0.298f;
                definition.acceleration.unk4 = delta[1] * speed * 0.298f;
                definition.acceleration.unk8 = delta[2] * speed * 0.298f;
                extra.first = func_150ADA20() & 255;
                extra.second = func_150ADA20() & 255;
                extra.width = func_150ADA20() % 5U + 4;
                extra.height = func_150ADA20() % 5U + 4;
                extra.offsetX = func_150ADA68() * 6.0f;
                extra.offsetY = func_150ADA68() * 6.0f;
                definition.parameter = func_150ADA68() * D_800AB210 + D_800AB214;
                definition.flags58 &= ~0xC0U;
                firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
                secondFlag = (func_150ADA20() & 1U) ? 0x40 : 0;
                definition.flags58 |= secondFlag | firstFlag;
                definition.rgba18[3] = func_150ADA20() % 61U + 60;
                definition.lifetime = func_150ADA20() % 11U + 70;
                definition.extentX = definition.extentY = func_150ADA68() * 40.0f + 40.0f;
                effect = func_15130280(&definition, 1, NULL, sizeof(extra), record->pad0[12], record->pad0[1]);
                if (effect) {
                    memcpy(effect + 0xA8, &extra, sizeof(extra));
                }
                packet->value -= 1.0f;
            }
        } while (packet->value > 1.0f);
    }
}


void func_1516972C(struct102 *);
void func_15149514(s32, u8, s32, s32, s32);

/* Release or deactivate matching owner links, otherwise dispatch the pair event. */
void func_151D4C38(struct260 *owner, s32 eventAddress, u8 command) {
    u8 *link = (u8 *)owner + 0x28;
    u8 *event = (u8 *)eventAddress;

    if (command == 60) {
        if (*(s32 *)link == *(s32 *)event || link[4] == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 4) {
        if (*(s32 *)link == *(s32 *)event || link[4] == event[4]) {
            u8 *flags = &link[0x10];
            *flags &= ~1;
        }
    } else {
        func_15149514(eventAddress, command, (s32)link, (s32)(link + 4), (s32)owner);
    }
}

s32 func_151D4D04(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0 + 0xA8;

    func_15131828(arg0, arg0 + 0xAC, temp_a2, arg0 + 0xAA);
    func_15131958(arg0 + 0x58, *(s32 *) (temp_a2 + 0xC));
    return 1;
}

void func_151D4D58(u8 *arg0) {
    func_151D469C(arg0, 0, 0x50, 0xFF, 1);
    func_151D469C(arg0, 1, 0x50, 0xFF, 1);
}

extern f32 D_800AB218;
void func_151C2050(struct127 *, struct17 *, struct17 *, u32, f32);
void func_1507DE4C(struct127 *);
void func_15138C80(u8 *, u8, s32);
void func_15137610(u8 *, f32 *, f32 *, f32 *, u8, s32);
s32 func_1505D024(struct127 *, s32, u16, s32);

/* Apply a projectile impact. Targets already dead still receive the impact effect. */
void func_151D4DAC(struct127 *target, struct127 *owner, struct17 *point, struct17 *normal,
                   ProjectileContact *hit, s32 damage, struct17 *direction, u8 view, s32 detail) {
    s32 dead;
    u32 health;
#if defined(__sgi) && !defined(__GNUC__)
    s32 initialHealth;
#endif
    u16 heading;

    if (target->id == 9 || target->id == 15 || target->id == 16 || target->id == 18 ||
        target->id == 23 || target->id == 27 || target->id == 30 || target->id == 40 ||
        target->id == 41 || target->id == 42 || target->id == 43 || target->id == 44 ||
        target->id == 46 || target->id == 56 || target->id == 65 || target->id == 66 ||
        target->id == 75 || target->id == 70 || target->id == 71 || target->id == 73 ||
        target->id == 74 || target->id == 76 || target->id == 77 || target->id == 78 ||
        target->id == 79 || target->id == 82 || target->id == 93 || target->id == 96 ||
        target->id == 97 || target->id == 102 || target->id == 103 || target->id == 112 ||
        target->id == 115 || target->id == 119 || target->id == 123 || target->id == 137 ||
        target->id == 140 || target->id == 142 || target->id == 143 || target->id == 145 ||
        target->id == 158 || target->id == 166 || target->id == 171 || target->id == 172 ||
        target->id == 178 || target->id == 180 || target->id == 91) {
        func_151C2050(owner, point, direction, 9, hit ? hit->distance : 0.0f);
    }
    /* Snapshot health before the priority hit can change it. */
#if defined(__sgi) && !defined(__GNUC__)
    /* IDO folds these expressions into one byte load. Preserve the signed
     * promotion and copy so the threshold and decrement use retail registers. */
    health = (s32)target->health;
    initialHealth = target->health;
    if (!(health = initialHealth)) {
#else
    health = target->health;
    if (!health) {
#endif
        dead = 1;
    } else {
        dead = 0;
    }
    damage |= 0x60000;
    if (hit && hit->kind == 3 && hit->priority == 10) {
        if ((s32)health >= 3) {
            target->health--;
        } else {
            target->health = 0;
            func_1507DE4C(target);
            func_15138C80((u8 *)target, 255, 1);
            damage = 0x100020;
        }
    }
    func_15137610((u8 *)target, (f32 *)point, (f32 *)normal, (f32 *)direction, view, detail);
    if (!dead) {
#if defined(__sgi) && !defined(__GNUC__)
        heading = (u16)(func_150484A0(direction->unk0, direction->unk8) * D_800AB218);
#else
        f32 angle = func_150484A0(direction->unk0, direction->unk8) * D_800AB218;
        heading = angle > -1.0f && angle < 4294967296.0f ? (u16)(u32)angle : 0xFFFF;
#endif
        func_1505D024(target, damage | 0x80000, (heading - 0x4000) | 1, owner ? owner - D_800CC2D0 : -1);
    }
}

void func_151D5148(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x31C);
    s16 value = *(s16 *) (temp_v0 + 0x24);

    if (value > 0) {
        *(s16 *) (temp_v0 + 0x24) = value - 1;
        temp_v0 = *(u8 **) (arg0 + 0x31C);
    }
    (*(s16 *) (temp_v0 + 0x1AA))++;
}

void func_151450B4(struct17 *, struct17 *, struct17 *);

typedef struct {
    u8 pad[0x130];
    struct17 axis, start;
} AttachmentRay200930;

/* Intersect the control ray with the plane through the selected origin.
 * Retail divides directly even when the ray is parallel to the plane. */
void func_151D5174(struct127 *actor, struct17 *origin, struct17 *axis, struct17 *second,
                   struct17 *third, struct17 *hit, struct17 *direction, struct17 **hitOut,
                   struct17 **directionOut, struct17 *other) {
    struct17 *start;
    struct17 cross;
    struct17 plane;
    f32 dx, dy, dz;

#define RAY ((AttachmentRay200930 *)actor->unk31C)
    if (actor->unk1D4 && actor->unk31C) {
        start = &RAY->start;
        if (actor->unk31C->unk198 == 2 || actor->unk31C->unk84) {
            func_151450B4(axis, second, &cross);
            func_151450B4(&cross, third, &plane);
            {
                f32 distance;
                if (other) {
                    dx = other->unk0 - start->unk0;
                    dy = other->unk4 - start->unk4;
                    dz = other->unk8 - start->unk8;
                } else {
                    dx = origin->unk0 - start->unk0;
                    dy = origin->unk4 - start->unk4;
                    dz = origin->unk8 - start->unk8;
                }
                distance = (plane.unk0 * dx + plane.unk4 * dy + plane.unk8 * dz) /
                           (plane.unk0 * RAY->axis.unk0 +
                            plane.unk4 * RAY->axis.unk4 +
                            plane.unk8 * RAY->axis.unk8);
                hit->unk0 = start->unk0 + distance * RAY->axis.unk0;
                hit->unk4 = start->unk4 + distance * RAY->axis.unk4;
                hit->unk8 = start->unk8 + distance * RAY->axis.unk8;
                direction->unk0 = RAY->axis.unk0;
                direction->unk4 = RAY->axis.unk4;
                direction->unk8 = RAY->axis.unk8;
                *hitOut = hit;
                *directionOut = direction;
            }
            return;
        }
    }
#undef RAY
    *hitOut = NULL;
    *directionOut = NULL;
}

extern s32 D_80082FA0;

/* Submit the same world-space range to each active player. */
void func_151D5334(struct17 *position, f32 inner, f32 outer, f32 scale, u8 kind, u8 slot, s32 context) {
    s32 player;
    EffectRange range;

    range.position = *position;
    range.inner = inner;
    range.outer = outer;
    range.scale = scale;
    for (player = 0; player < D_80082FA0 + 1; player++) {
        /* Keep the stack address conversion that IDO uses for this loop. */
        func_15164F0C(kind, player, (const EffectRange *)(size_t)&range, slot, context);
    }
}

typedef struct {
    u8 kind, pad;
    s16 duration;
    u8 flags, mask, mode, reserved;
} RangeOwner200930;
typedef struct {
    EffectRange range;
    u8 player, reserved[3];
} PlayerPayload200930;
u8 *func_151D8868(u8 *, s32, u8, s32);
void *memcpy(void *, const void *, size_t);

/* Draw once for the group, then allocate a masked record for each player. */
void func_151D5404(struct17 *position, f32 inner, f32 outer, f32 scale, s16 base, s16 spread, u8 slot, s32 context) {
    u32 pad; /* Preserve the retail payload offset at sp + 0x38. */
    PlayerPayload200930 payload;
    RangeOwner200930 owner;
    s32 player;
    u8 *record;

    payload.range.position = *position;
    payload.range.inner = inner;
    payload.range.outer = outer;
    payload.range.scale = scale;
    owner.kind = 1;
    owner.duration = (u32)func_150ADA20() % (spread + 1) + base;
    owner.flags = 0;
    owner.mode = 0;
    for (player = 0; player < D_80082FA0 + 1; player++) {
        owner.mask = 1U << player;
        payload.player = player;
        record = func_151D8868((u8 *)&owner, sizeof(payload), 255, 0);
        if (record != NULL) {
            memcpy(record + 0x18, &payload, sizeof(payload));
        }
    }
}

typedef struct {
    s16 f00, f02, f04, f06;
    s32 f08, f0C;
    struct17 position;
    f32 f1C, f20, f24, f28, f2C, f30;
    s32 f34, f38;
    f32 f3C, f40, f44, f48;
    s16 f4C, f4E, f50, f52, f54, f56;
    s8 f58;
    u8 retained59[3];
} Emitter200930;
extern f32 D_800AB21C, D_800AB220, D_800AB224, D_800AB228;
extern f32 D_800AB22C, D_800AB230, D_800AB234;
void func_1514FCE8(Emitter200930 *, u8, s32);

/* Build the emitter descriptor at the supplied world position. */
void func_151D5514(f32 *position, u8 slot, s32 context) {
    Emitter200930 emitter;

    emitter.f00 = 0;
    emitter.f02 = 255;
    emitter.f04 = -64;
    emitter.f06 = 74;
    emitter.f08 = 9;
    emitter.f0C = 3;
    emitter.position = *(struct17 *)position;
    emitter.f1C = D_800AB21C;
    emitter.f20 = 214.0f;
    emitter.f24 = 203.0f;
    emitter.f28 = D_800AB220;
    emitter.f2C = D_800AB224;
    emitter.f30 = D_800AB228;
    emitter.f34 = 7;
    emitter.f38 = 3;
    emitter.f3C = 45.0f;
    emitter.f40 = D_800AB22C;
    emitter.f44 = D_800AB230;
    emitter.f48 = D_800AB234;
    emitter.f4C = 15;
    emitter.f4E = 15;
    emitter.f50 = 100;
    emitter.f52 = 100;
    emitter.f54 = 12;
    emitter.f56 = 20;
    emitter.f58 = 0;
    func_1514FCE8(&emitter, slot, context);
}

/* Submit the paired position effects, then the randomized burst. */
void func_151D5648(f32 *position, u8 kind, s32 mode) {
    u32 randomValue;
    f32 randomScale;

    func_151D5514(position, kind, mode);
    func_151D3FF4(position, kind, mode);
    randomScale = func_150ADA68();
    randomValue = (u32)func_150ADA20();
    func_151541B8(position, randomScale * 4.0f + 12.0f, 1.6409999f,
                 (randomValue % 56U) + 200U, 0.0f, kind, mode);
}

/* Transform both points, then submit their origin and displacement. */
void func_151D5714(struct127 *actor, f32 *first, f32 *second, s32 joint,
                   f32 scale, u8 kind, s32 mode) {
    struct17 origin;
    struct17 direction;
    u8 *matrix;

    if (actor->unk1D4 != NULL && (actor->unk74 & 0xF) != 0xF) {
        {
            struct17 *inputs[2];
            struct17 *outputs[2];
            matrix = (u8 *)actor->unk1D4 + ((u8)joint << 6);
            inputs[0] = (struct17 *)first;
            inputs[1] = (struct17 *)second;
            outputs[0] = &origin;
            outputs[1] = &direction;
            func_15145EA4(inputs, outputs, matrix, 2);
            direction.unk0 -= origin.unk0;
            direction.unk4 -= origin.unk4;
            direction.unk8 -= origin.unk8;
        }
        func_151D4408(&origin, &direction, matrix, (u8 *)actor, scale, kind, mode);
    }
}

extern struct17 *D_8008FC8C[2];
extern u8 *D_8008FC94[2];
extern const f32 D_800AB238;
void func_151D5A18(struct127 *, vertex *, struct17 *, struct17 *, struct17 *, struct17 *, u8);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);
void func_150636A4(u8 *);

typedef struct {
    u8 pad[0xB0];
    struct127 *target;
    f32 distance;
    struct17 end;
    u8 reserved[0x45];
    u8 collided;
} AttachmentTrace200930;

/* Trace from the attachment toward the projected endpoint, then update the target. */
void func_151D57F8(struct127 *actor, u8 side) {
    union { vertex position; struct17 point; } origin;
    struct17 direction, up, right;
    struct17 hit, normal;
    struct17 *start;
    struct17 *axis;
    struct17 delta;
    f32 length;
    f32 reach;

    func_151D5A18(actor, &origin.position, &direction, &up, &right, D_8008FC8C[side], *D_8008FC94[side]);
    func_151D5174(actor, &origin.point, &direction, &up, &right, &hit, &normal, &start, &axis, NULL);
#define TRACE ((AttachmentTrace200930 *)actor->unk31C)
    TRACE->collided = 1;
    if (start == NULL) {
        start = &origin.point;
    }
    if (axis == NULL) {
        axis = &direction;
    }
    reach = D_800AB238;
    TRACE->end.unk0 = start->unk0 + axis->unk0 * reach;
    TRACE->end.unk4 = start->unk4 + axis->unk4 * reach;
    TRACE->end.unk8 = start->unk8 + axis->unk8 * reach;
    if (TRACE->collided) {
        extern const f32 D_800AB23C;

        delta.unk0 = TRACE->end.unk0 - origin.point.unk0;
        delta.unk4 = TRACE->end.unk4 - origin.point.unk4;
        delta.unk8 = TRACE->end.unk8 - origin.point.unk8;
        if (func_15145128(&delta, &delta, &length, NULL)) {
            func_15081690((u8 *)actor, origin.point.unk0, origin.point.unk4, origin.point.unk8,
                          delta.unk0, delta.unk4, delta.unk8, &TRACE->target,
                          length * D_800AB23C, 0, 0, 0, -1, 0, 0);
        }
    }
#undef TRACE
    func_150636A4((u8 *)actor);
}

extern const f32 D_800AB240;
extern const f32 D_800AB244;
void func_15145740(struct127 *, struct17 *, struct17 *, struct17 *, f32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Transform the attachment point, or offset the actor along the reflected XZ axis. */
void func_151D5A18(struct127 *actor, vertex *position, struct17 *direction, struct17 *up,
                   struct17 *right, struct17 *attachment, u8 joint) {
    struct17 *input;
    struct17 *output;
    f32 inverse;
    f32 z;
    f32 x;

    func_15145740(actor, direction, up, right, D_800AB240);
    if (actor->unk1D4 != NULL) {
        output = (struct17 *)position;
        input = attachment;
        func_15145EA4(&input, &output, (u8 *)actor->unk1D4 + joint * 0x40, 1);
    } else {
        if (fabsf(direction->unk0) > D_800AB244 || fabsf(direction->unk8) > D_800AB244) {
            inverse = 1.0f / sqrtf(direction->unk0 * direction->unk0 + direction->unk8 * direction->unk8);
            z = direction->unk8 * inverse;
            x = -direction->unk0 * inverse;
        } else {
            z = 1.0f;
            x = 0.0f;
        }
        position->x = actor->x_position + 34.0f * x;
        position->y = actor->y_position + 49.0f;
        position->z = actor->z_position + 34.0f * z;
    }
}

extern s32 D_800BE9F0;
extern s32 (*D_80086C90[])(u8 *, s32, s32);
s32 func_151452C4(struct17 *, struct17 *, struct17 *, f32, struct17 *, struct17 *, f32 *, f32 *);

/* Clear the bit of each eligible actor intersected by the projectile ray. */
s32 func_151D5B6C(void *origin, vertex *direction, s32 owner, s8 filter, s32 context) {
    s32 mask;
    u8 i;
    struct127 *actor;
    struct17 center;
    struct17 first;
    struct17 second;
    f32 nearDistance;
    f32 farDistance;

    mask = -1;
    for (i = 0; i < 25; i++) {
        actor = &D_800CC2D0[i];
        if (actor->interaction_state != 0 && actor->unk5 != 3 &&
            (D_800BE9F0 == 0x23 || actor->id != 0xFF) &&
            (s32)actor != owner && (actor->unkF8 & 0x40)) {
            if (filter != -1 && !D_80086C90[filter]((u8 *)actor, owner, context)) {
                continue;
            }
            {
                f32 radius = actor->unkD2 < actor->unkD4 ? actor->unkD4 : actor->unkD2;

                center.unk0 = actor->x_position;
                center.unk4 = actor->y_position + actor->unkD6;
                center.unk8 = actor->z_position;
                if (func_151452C4(origin, (struct17 *)direction, &center, radius + radius,
                                  &first, &second, &nearDistance, &farDistance)) {
                    mask &= ~(1 << i);
                }
            }
        }
    }
    return mask;
}

extern u8 D_800BE9C0;
s32 allocate_memory(s32, s32, s32, s32);

/* Allocate both halves once and select the active buffer for this frame. */
void func_151D5D60(void *buffers, s16 index, s32 size, Vtx **output, u8 *created) {
    u8 fallback;

    if (created == NULL) {
        created = &fallback;
    }
    *created = 0;
    if (((Vtx **)buffers)[index] == NULL) {
        ((Vtx **)buffers)[index] = (Vtx *)allocate_memory(size * 2, 1, 2, 1);
        if (((Vtx **)buffers)[index] == NULL) {
            *output = NULL;
            return;
        }
        *created = 1;
    }
    *output = (Vtx *)((u8 *)((Vtx **)buffers)[index] + (D_800BE9C0 ? 0 : size));
}

void func_100043B4(s32 *, u32);

/* Set the allocation header tag to 3 for each occupied buffer slot. */
void func_151D5E30(s32 *handles) {
    s32 entry;
    u8 i;

    for (i = 0; i < 4; i++) {
        if (handles[i]) {
            entry = handles[i];
            func_100043B4((s32 *)entry, 3);
        }
    }
}

typedef struct {
    s32 baseCount;
    s32 countRange;
    struct17 position;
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

typedef struct { s16 vertices[9]; } ImpactSurface200930;
typedef struct { s16 duration; f32 x, y, z; } ImpactMotion200930;

extern u8 D_800DCA20;
extern f32 D_800DCA24, D_800AB188, D_800AB18C;
extern f32 D_800AB190, D_800AB194, D_800AB198, D_800AB19C, D_800AB1A0, D_800AB1A4;
extern f32 D_800AB1A8, D_800AB1AC, D_800AB1B0, D_800AB1B4, D_800AB1B8;
extern f32 D_800AB1BC, D_800AB1C0, D_800AB1C4, D_800AB1C8;
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, void *, f32 *, f32 *, f32 *, f32 *, s32 *, u32 *, f32);
u8 func_15145C90(s32);
s32 func_1000EC24();
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
u16 func_10010E78(u16, s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_15152B38(CompositeEffectInput *, u8, s32);
void func_15145974(struct17 *, f32 *, f32 *);
void *func_15102920(f32, u8, void *, struct17 *, s16, u8, u8, u32, u8, s32);

/* Resolve the impact surface, then emit the material sound, particles and mark. */
void func_151D3480(f32 *origin, f32 *vector, void *surface, u8 material, u8 slot, s32 context) {
    struct17 point;
    ImpactSurface200930 triangle;
    u8 hit;
    s32 surfaceId;
    u8 mark;
    s32 id, scatter;
    void *record;
    f32 distance;
    s32 sound;
    CompositeEffectInput packet;
    u8 *result;
    PointEffect200930 effect;
    struct17 normal;
    f32 length, inverse, speed;
    ImpactMotion200930 motion;
    s32 pad;

    if (material >= 6) return;
    switch (material) {
        case 4: id = 12; break;
        case 2: id = 87; break;
        case 3: id = 88; break;
        case 0: id = 52; break;
        case 1: id = 77; break;
        case 5:
        default: id = 0; break;
    }
    /* With no supplied triangle, start the trace one vector before the impact. */
    if (!surface) {
        if (func_150AC9C0(origin[0] - vector[0], origin[1] - vector[1], origin[2] - vector[2],
                          vector[0], vector[1], vector[2], &record, &triangle,
                          &point.unk0, &point.unk4, &point.unk8, &distance, &surfaceId, NULL, 0.0f)) {
            hit = 1;
        } else {
            hit = 0;
            surfaceId = -1;
        }
    } else {
        surfaceId = -1;
        point = *(struct17 *)origin;
        triangle = *(ImpactSurface200930 *)surface;
        hit = 1;
    }
    mark = func_15145C90(surfaceId);
    if ((func_150ADA20() & 1) || !mark) scatter = 1;
    else scatter = 0;
    if (material == 1) {
        if (scatter) {
            sound = (u32)func_150ADA20() % 3 + 0x459;
            if (!D_80082FA0) {
                func_1000FA64(sound, origin[0], origin[1], origin[2], 0x4000, 1200, 800,
                              (s32)(u32)func_1000EC24, (void *)40, 0, 0, 0);
                sound = 0x106;
            }
        } else {
            sound = 0xB0;
        }
        func_10010E78(0, sound, 26000, (u32)func_150ADA20() % 500 - 250, 0, 0,
                      origin[0], origin[1], origin[2], 500, 800);
    }
    if (func_150ADA68() < D_800DCA24) {
        packet.baseCount = 5 >> D_800DCA20;
        packet.countRange = 4 >> D_800DCA20;
        packet.position = *(struct17 *)origin;
        packet.field14Base = 8.25f;
        packet.field18Range = D_800AB188;
        packet.field1CBase = 0;
        packet.field20Range = 0;
        packet.radiusBase = 7.0f;
        packet.radiusRange = 16.0f;
        packet.firstBase = 0;
        packet.firstRange = 255;
        packet.secondBase = -61;
        packet.secondRange = 80;
        packet.headerByteBase = 3;
        packet.headerByteRange = 1;
        packet.headerShortBase = 12;
        packet.headerShortRange = 10;
        packet.field40 = 1;
        packet.fixed42 = 4;
        packet.fixed43 = 2;
        packet.fixed44 = 3;
        packet.byteBase45 = 255;
        packet.byteBase46 = 255;
        packet.byteBase47 = 255;
        packet.byteBase48 = 255;
        packet.byteRange49 = 0;
        packet.byteRange4A = 0;
        packet.byteRange4B = 0;
        packet.byteRange4C = 0;
        packet.byteBase4D = 255;
        packet.byteBase4E = 255;
        packet.byteBase4F = 255;
        packet.byteBase50 = 255;
        packet.byteRange51 = 0;
        packet.byteRange52 = 0;
        packet.byteRange53 = 0;
        packet.byteRange54 = 0;
        packet.byteBase55 = 255;
        packet.byteRange56 = 0;
        packet.fixed57 = 1;
        packet.fixed58 = 36;
        packet.field5C = 0x200005;
        packet.field60 = 0x60600;
        packet.field64 = 10;
        packet.field66 = 25;
        packet.field68 = 1;
        packet.field6A = 0;
        packet.field6C = 1.0f;
        packet.field70 = -1;
        packet.field71 = 0;
        ((s8 *)packet.privateTail72)[0] = -1;
        ((s8 *)packet.privateTail72)[1] = -1;
        func_15152B38(&packet, slot, context);
    }
    if (id && D_80082FA0 < 2) {
        effect.position = *(struct17 *)origin;
        func_15145974((struct17 *)vector, &effect.rotation.unk4, &effect.rotation.unk0);
        effect.start = 1.0f;
        effect.end = 1.0f;
        effect.height = effect.width = D_800AB18C;
        effect.rotation.unk8 = 0.0f;
        effect.scale.unk0 = 1.0f;
        effect.scale.unk4 = 1.0f;
        effect.scale.unk8 = 1.0f;
        effect.id = id;
        effect.mode = 0;
        effect.data = 0;
        effect.bytes[0] = 255;
        effect.bytes[2] = 0;
        effect.bytes[3] = 0;
        effect.bytes[4] = 0;
        effect.bytes[5] = 0;
        effect.bytes[6] = 0;
        effect.bytes[7] = 0;
        effect.bytes[8] = 2;
        effect.bytes[10] = 0;
        effect.owner = NULL;
        effect.group = 0;
        effect.first = 12;
        effect.last = 21;
        if (scatter) {
            if (func_15145128((struct17 *)vector, &normal, &length, &inverse)) {
                speed = func_150ADA68() * 12.0f + 3.0f;
                effect.lifetime = (u32)func_150ADA20() % 11 + 30;
                effect.velocity.unk0 = -normal.unk0 * speed;
                effect.velocity.unk4 = -normal.unk4 * speed;
                effect.velocity.unk8 = -normal.unk8 * speed;
                effect.spin.unk0 = (func_150ADA68() * D_800AB190 + D_800AB194) * D_800AB198;
                effect.spin.unk4 = (func_150ADA68() * D_800AB19C + D_800AB1A0) * D_800AB1A4;
                effect.spin.unk8 = (func_150ADA68() * D_800AB1A8 + D_800AB1AC) * D_800AB1B0;
                effect.angle = (func_150ADA68() * D_800AB1B4 + (-744.0f)) * D_800AB1B8;
                effect.flags = 0x39E8;
                effect.bytes[1] = 8;
                func_15132A4C(&effect, 3, 255, 0, slot, context);
            }
        } else {
            /* The 16-byte payload keeps two bytes of alignment after duration. */
            motion.duration = (func_150ADA20() & 15) + 20;
            motion.x = 0.0f;
            motion.y = (func_150ADA68() * D_800AB1BC + D_800AB1BC) * D_800AB1C0;
            motion.z = (func_150ADA68() * D_800AB1C4 + 4000.0f) * D_800AB1C8;
            effect.lifetime = 300;
            effect.velocity.unk0 = 0;
            effect.velocity.unk4 = 0;
            effect.velocity.unk8 = 0;
            effect.spin = effect.rotation;
            effect.angle = 0;
            effect.flags = 0x3980;
            effect.bytes[1] = 12;
            result = func_15132A4C(&effect, 3, 255, 16, slot, context);
            if (result) memcpy(result + 0x170, &motion, sizeof(motion));
        }
    }
    if (hit && mark) {
        func_15102920(func_150ADA68() * 20.0f + 15.0f, 255, &triangle, &point, 300, 1, 1, 0, slot, context);
    }
}
