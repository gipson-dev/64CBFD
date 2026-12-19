#include <ultra64.h>

extern f32 D_800A1B70;
void *func_15134DAC(s32, s32);
typedef struct {
    u8 owner_id;
    u8 pad1[3];
    u8 *owner;
    u8 attachmentIndex;
    u8 pad9[3];
    f32 zero0;
    f32 zero1;
    f32 zero2;
    f32 zero3;
    f32 value1C;
    f32 value20;
    u8 mode;
    u8 pad25;
    s16 activeFrames;
    s16 restartDelay;
    s16 lifetime;
    s16 value2C;
    s8 startCallback;
    s8 transformCallback;
    s8 updateCallback;
    u8 pad31[3];
    f32 rate;
    u8 flags;
    s8 finishCallback;
} OwnerLifetimeDescriptor1228D0;

#include "functions.h"

/* Non-matching placeholders for the text-only asm slice asm/1228D0.s. */

void func_150F55C8(u8 *record);

void func_15179008(s32);

typedef struct {
    u8 *owner;
    u8 owner_id;
    u8 pad5[3];
    f32 value;
} Func150F5C08Payload;

extern u8 D_800917F8[], D_80091930[], D_8009193C[], D_80091948[];
void *func_15169968(void *);
typedef struct {
    u8 *asset; u32 retained04; u32 packedFirstSecond, packedThirdSum; s32 field10;
    s16 sum, field16, field18; u8 retained1A[2]; f32 field1C, field20;
    s16 field24, field26, field28, field2A, field2C, field2E;
    u8 field30, field31, field32, field33, field34, field35, field36, field37;
    u8 retained38, field39, retained3A[2];
} ModeDescriptor150F5420;
/* Construct a mode-specific descriptor and submit it for allocation. */
void *func_150F5420(u32 first, u32 second, u32 third, s32 mode) {
    ModeDescriptor150F5420 descriptor;
    u32 sum;
    if (mode != 0) {
        if (mode == 2) {
            descriptor.field2C = 240;
            descriptor.field2E = 186;
            descriptor.asset = D_80091948;
        } else {
            descriptor.field2C = 270;
            descriptor.field2E = 124;
            if (mode == 1) descriptor.asset = D_80091930;
            else descriptor.asset = D_8009193C;
        }
        descriptor.field30 = 9;
        descriptor.field39 = 16;
        descriptor.field28 = 0;
        descriptor.field2A = 0;
        descriptor.field36 = 8;
    } else {
        descriptor.asset = D_800917F8;
        descriptor.field30 = 10;
        descriptor.field2C = 160;
        descriptor.field2E = 192;
        descriptor.field39 = 32;
        descriptor.field28 = 0x1000;
        descriptor.field2A = 0x1000;
        descriptor.field36 = 24;
    }
    descriptor.packedFirstSecond = (first << 16) | second;
    sum = first + second + third;
    descriptor.packedThirdSum = (third << 16) | sum;
    descriptor.field10 = 10000;
    descriptor.sum = sum;
    descriptor.field18 = 0;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field31 = 1;
    descriptor.field32 = 255;
    descriptor.field33 = 255;
    descriptor.field34 = 255;
    descriptor.field37 = 17;
    descriptor.field35 = 0;
    descriptor.field16 = 0;
    descriptor.field1C = 146.0f;
    descriptor.field20 = 100.0f;
    return func_15169968(&descriptor);
}

void func_150F5590(u8 *arg0) {
    s32 val = 0x1000 - (*(s16 *) (arg0 + 0x24) << 2);

    *(s16 *) (arg0 + 0x38) = val;
    *(s16 *) (arg0 + 0x3A) = *(s16 *) (arg0 + 0x38);
    func_150F55C8(arg0);
}

/* Apply the record opacity envelope to its remaining lifetime. */
void func_150F55C8(u8 *record) {
    s32 duration = *(s32 *)(record + 0x1C) & 0xFFFF;
    s32 fadeIn = *(s32 *)(record + 0x18) >> 16;
    s32 hold = *(s32 *)(record + 0x18) & 0xFFFF;
    s32 fadeOut = *(s32 *)(record + 0x1C) >> 16;
    s32 boundary = duration - fadeIn;
    s32 remaining = *(s16 *)(record + 0x24);

    if (boundary < remaining) {
        record[0x45] = ((duration - remaining) * 255) / fadeIn;
    } else if (boundary - hold < remaining) {
        record[0x45] = 255;
    } else {
        record[0x45] = (remaining * 255) / fadeOut;
    }
}

void func_150F568C(s32 arg0) {
    func_15179008(0);
}

extern s32 D_80090274[];
extern f32 D_800A1B3C, D_800A1B40, D_800A1B44, D_800A1B48, D_800A1B4C;

typedef struct {
    u8 pad[8];
    f32 frame;
} NodeFrameSource;

/* Select the node value from the actor's animation frame. */
s32 func_150F56B0(u8 *node, u8 *actor) {
    NodeFrameSource *source;
    s32 index;
    f32 t;

    source = *(NodeFrameSource **)(actor + 0x2D0);
    if (source == NULL) {
        return 0;
    }
    index = 6;
    if (*(u16 *)(actor + 0x84) == 0xAE) {
        if ((source->frame >= 36.0f) && (source->frame <= 51.0f)) {
            t = source->frame - 36.0f;
            t *= 0.0625f;
            t = 1.0f - t;
            index = (s32) (6.0f * t);
        } else if ((source->frame > 51.0f) && (source->frame <= 54.0f)) {
            index = 0;
        } else if ((source->frame > 54.0f) && (source->frame <= 60.0f)) {
            t = source->frame - 54.0f;
            t *= D_800A1B3C;
            index = (s32) (6.0f * t);
        } else if ((source->frame > 60.0f) && (source->frame <= 65.0f)) {
            t = source->frame - 60.0f;
            t *= D_800A1B40;
            index = (s32) (2 * t) + 7;
        } else if ((source->frame > 65.0f) && (source->frame <= 67.0f)) {
            t = source->frame - 65.0f;
            t *= D_800A1B44;
            t = 1.0f - t;
            index = (s32) (2 * t) + 7;
        } else if ((source->frame > 67.0f) && (source->frame <= 70.0f)) {
            t = source->frame - 67.0f;
            t *= 0.25f;
            t = 1.0f - t;
            index = (s32) (2 * t) + 4;
        } else if ((source->frame > 70.0f) && (source->frame <= 74.0f)) {
            t = source->frame - 70.0f;
            t *= D_800A1B48;
            index = (s32) (2 * t) + 4;
        } else if ((source->frame > 74.0f) && (source->frame <= 119.0f)) {
            t = source->frame - 74.0f;
            t *= D_800A1B4C;
            index = (s32) (2 * t) + 7;
        } else if ((source->frame > 119.0f) && (source->frame <= 150.0f)) {
            t = source->frame - 119.0f;
            t *= 0.03125f;
            t = 1.0f - t;
            index = (s32) (2 * t) + 7;
        }
    }
    *(s16 *)(node + 0x18) = D_80090274[index];
    return 0;
}

/* Update the first tile-size command from the record's transition state.
 * The constructor initializes state 0; this callback writes states 1 and 2.
 * Other states retain retail's uninitialized-factor behavior.
 */
s32 func_150F5A54(u8 *node, u8 *actor) {
    u8 *source;
    Gfx *commands;
    s32 index;
    s32 remaining;
    f32 factor;
    s32 fixed;
    s32 coordinate;

    source = *(u8 **)(actor + 0x2D0);
    if (source == NULL) {
        return 0;
    }
    commands = *(Gfx **)*(u8 **)(node + 0x24);
    fixed = 0;
    switch (*(s32 *)(node + 0x38)) {
        case 0:
            if (*(u16 *)(actor + 0x84) == 5) {
                *(s32 *)(node + 0x38) = 1;
                factor = 1.0f;
            } else {
                fixed = 1;
            }
            break;
        case 1:
            factor = 1.0f;
            break;
        case 2:
            factor = 0.0f;
            break;
    }
    if (*(u16 *)(actor + 0x84) == 5) {
        if (*(f32 *)(source + 8) < 69.0f) {
            factor = 1.0f;
        } else if (84.0f < *(f32 *)(source + 8)) {
            factor = 0.0f;
            *(s32 *)(node + 0x38) = 2;
        } else {
            factor = (*(f32 *)(source + 8) - 69.0f) / 15.0f;
            factor = 1.0f - factor;
        }
    }
    index = 0;
    remaining = 1;
    do {
        remaining--;
        while (*(s8 *)&commands[index] != (s8)G_SETTILESIZE) {
            index++;
        }
        if (remaining != 0) {
            index++;
        }
    } while (remaining != 0);
    if (fixed != 0) {
        coordinate = 2;
    } else {
        coordinate = (s32)(58.0f * factor + 44.0f);
    }
    commands[index].words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8) | _SHIFTL(2, 12, 12) |
        (coordinate & 0xFFF);
    return 0;
}

void func_150F5C08(u8 *arg0, s16 arg1, u8 arg2, s32 arg3) {
    Func150F5C08Payload payload;
    struct260 *object;

    payload.owner = arg0;
    payload.owner_id = arg0[0x3B];
    payload.value = 0.0f;

    object = func_15149130(arg1, -1, 0x51, -1, 1, 0x3E,
                           (struct37 *)sizeof(payload), arg2, arg3);
    if (object != NULL) {
        memcpy((u8 *)object + 0x28, &payload, sizeof(payload));
    }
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
    struct17 position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    s32 field5C;
    s8 startCallback, transformCallback, updateCallback, callback63;
    s8 callback64, callback65;
    u8 callback66, retained67;
    s16 field68;
    u8 retained6A[2];
    f32 field6C;
} AttachmentParticle;

extern struct17 D_800A1B00, D_800A1B0C, D_800A5480;
extern f32 D_800BE9A4;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Transform the two attachment points once for each burst. */
void func_150F5C98(struct260 *record) {
    Func150F5C08Payload *state;
    u8 *owner;
    AttachmentParticle particle;
    f32 extra;
    struct17 start, end;
    f32 dx, dy, dz;
    struct17 *inputs[2], *outputs[2];
    f32 scale, time;
    u32 flip, combined;
    u8 *created;

    state = (Func150F5C08Payload *)((u8 *)record + 0x28);
    owner = state->owner;
    if (*(u32 *)owner == 0 || state->owner_id != owner[0x3B]) {
        record->unkE = -1;
        return;
    }
    if (*(u8 **)(owner + 0x1D4) == NULL) {
        return;
    }
    state->value += (0.2600000203f + func_150ADA68() * 0.1950000077f) * D_800BE9A4;
    if (state->value > 1.0f) {
        particle.color14 = 255;
        particle.color15 = 255;
        particle.color16 = 255;
        particle.color18 = 180;
        particle.color19 = 180;
        particle.color1A = 180;
        inputs[0] = &D_800A1B00;
        inputs[1] = &D_800A1B0C;
        outputs[0] = &start;
        outputs[1] = &end;
        func_15145EA4(inputs, outputs, *(u8 **)(owner + 0x1D4) + 0x140, 2);
        particle.mode1D = 0x6C;
        particle.mode08 = 0x5103;
        particle.flags = 0x200005;
        particle.field04 = 0x9F0600;
        particle.field0C = 0;
        particle.field10 = 0;
        particle.color17 = 255;
        particle.color1C = 255;
        dx = end.unk0 - start.unk0;
        dy = end.unk4 - start.unk4;
        dz = end.unk8 - start.unk8;
        particle.velocity = D_800A5480;
        particle.renderFlags = 0x84CE07;
        particle.startCallback = 8;
        particle.transformCallback = 6;
        particle.updateCallback = 16;
        particle.callback63 = -1;
        particle.callback64 = -1;
        particle.callback65 = 0;
        particle.field5C = 0;
        particle.callback66 = 255;
        particle.field68 = 1000;
        particle.field6C = 1000.0f;
        extra = 0.9730340242f;
        particle.scale = 1.022472024f;
        do {
            particle.lifetime = func_150ADA20() % 21U + 20;
            particle.enabled22 = particle.lifetime;
            particle.enabled1E = particle.enabled22;
            particle.opacity20 = 255 / particle.lifetime;
            particle.color1B = func_150ADA20() % 26U + 8;
            particle.width = particle.height = func_150ADA68() * 70.0f + 148.0f;
            particle.field54 = func_150ADA68() * 0.2190000117f + 0.0860000029f;
            scale = func_150ADA68() * 0.0410000011f + 0.0780000016f;
            particle.acceleration.unk0 = dx * scale;
            particle.acceleration.unk4 = dy * scale;
            particle.acceleration.unk8 = dz * scale;
            time = func_150ADA68() * D_800BE9A4;
            particle.position.unk0 = particle.acceleration.unk0 * time + start.unk0;
            particle.position.unk4 = particle.acceleration.unk4 * time + start.unk4;
            particle.position.unk8 = particle.acceleration.unk8 * time + start.unk8;
            particle.renderFlags &= ~0xC0U;
            flip = (func_150ADA20() & 1U) ? 0x80 : 0;
            combined = ((func_150ADA20() & 1U) ? 0x40 : 0) | flip;
            particle.renderFlags |= combined;
            created = func_15130280(&particle, 1, NULL, sizeof(extra), record->pad0[12], record->pad0[1]);
            if (created != NULL) {
                memcpy(created + 0xA8, &extra, sizeof(extra));
            }
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}

void func_150F6138(u8 *arg0, s32 arg1, u8 arg2) {
    func_15149514(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

typedef struct {
    u8 retained00[0x48];
    f32 value48;
    f32 value4C;
    u8 retained50[8];
    u8 flags;
} AttachmentState1228D0;

typedef struct {
    u8 *owner;
    u8 ownerId;
    u8 retained05[3];
    u8 *first;
    u8 *second;
} LinkedAttachments1228D0;

extern struct17 D_800A1B18, D_800A1B24;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);

/* Update the linked objects from their owner's current transformed points. */
typedef struct {
    struct260 header;
    u8 retained24[4];
    LinkedAttachments1228D0 attachments;
} LinkedRecord1228D0;

void func_150F6178(struct260 *record) {
    struct17 *positionCopy;
    struct17 *directionCopy;
    struct17 position;
    struct17 direction;
    struct17 *inputs[2];
    struct17 *outputs[2];
    LinkedAttachments1228D0 *data = &((LinkedRecord1228D0 *)record)->attachments;
    u8 *owner = data->owner;
    u8 *first;
    u8 *second;
    AttachmentState1228D0 *state;
    AttachmentState1228D0 *parameters;
    struct226 *renderer;

    if (*(s32 *)owner == 0 || data->ownerId != owner[0x3B]) {
        record->unkE = -1;
        return;
    }
    if (*(u8 **)(owner + 0x1D4) != NULL && (*(u32 *)(owner + 0x94) & 2) == 0) {
        inputs[0] = &D_800A1B18;
        inputs[1] = &D_800A1B24;
        outputs[0] = &position;
        outputs[1] = &direction;
        func_15145EA4(inputs, outputs, *(u8 **)(owner + 0x1D4), 2);
        first = data->first;
        if (first != NULL) {
            first[0x168] |= 1;
            positionCopy = (struct17 *)(first + 0x34);
            *positionCopy = position;
            directionCopy = (struct17 *)(first + 0x40);
            *directionCopy = direction;
        }
        second = data->second;
        if (second != NULL) {
            renderer = *(struct226 **)(second + 0x14);
            renderer->unk9 = 0;
            renderer->unkE = (s32)position.unk0;
            renderer->unk10 = (s32)position.unk4;
            renderer->unk12 = (s32)position.unk8;
        }
    } else {
        first = data->first;
        if (first != NULL) {
            state = (AttachmentState1228D0 *)(first + 0x110);
            state->flags &= ~1;
        }
        second = data->second;
        if (second != NULL) {
            renderer = *(struct226 **)(second + 0x14);
            renderer->unk9 = 1;
        }
    }
    first = data->first;
    if (first != NULL) {
        parameters = (AttachmentState1228D0 *)(first + 0x110);
        parameters->value48 = 4.0f;
        parameters->value4C = 8.0f;
    }
}

void func_150F631C(u8 *arg0) {
    u8 *owner = arg0;

    if (*(struct102 * volatile *) (owner + 0x30) != NULL) {
        func_1516972C(*(struct102 * volatile *) (owner + 0x30));
    }
    if (*(struct102 **) (owner + 0x34) != NULL) {
        func_1516972C(*(struct102 **) (owner + 0x34));
    }
}

s32 func_150F6368(s32 arg0) {
    func_150F631C(arg0);
    func_1514933C(arg0);
}

s32 func_150F6394(s32 arg0) {
    func_150F631C(arg0);
    func_15149368(arg0);
}

void func_150F63C0(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

void func_150F6400(u8 *arg0) {
    u8 *temp_v0;

    if (*(u8 * volatile *)(arg0 + 0x160) != NULL) {
        temp_v0 = *(u8 * volatile *)(arg0 + 0x160) + 0x28;
        *(s32 *)(temp_v0 + 8) = 0;
    }
}

s32 func_150F6420(s32 arg0) {
    func_150F6400(arg0);
    func_1513CA6C(arg0);
}

s32 func_150F644C(s32 arg0) {
    func_150F6400(arg0);
    func_1513CAA0(arg0);
}

void func_150F6478(s32 arg0) {
}

s32 func_150F6484(s32 arg0) {
    func_150F6478(arg0);
    func_151411A4(arg0);
}

s32 func_150F64B0(s32 arg0) {
    func_150F6478(arg0);
    func_151411C4(arg0);
}

#include "game/map_trail.h"
extern MapTrailPoint D_800A1B30;
extern s32 D_800BE9E4;
void func_15143134(f32 *, f32 *, u8 *);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void *func_15107C1C(struct127 *, u8, MapTrailPoint *, s16, s16, s16, s32,
                    f32, f32, s16, s16, u8 *, u8, s32);

/* Trigger a timed sound and a short burst of trails at the owner's attachment. */
void func_150F64DC(struct260 *record) {
    s8 count;
    struct127 *owner;
    u32 heading;
    f32 point[3];
    Header header;
    Header2 position;
    u8 color[4];
    u32 pitch;
    struct182 *state;
    u32 duration;

    state = (struct182 *)((u8 *)record + 0x28);
    owner = state->unk0;
    if (owner->interaction_state == 0 || owner->unique_id != state->unk4) {
        record->unkE = -1;
        return;
    }
    if (owner->unk1D4 == NULL || (owner->unk94 & 2)) {
        return;
    }
    state->unk6 -= D_800BE9E4;
    if (state->unk6 < 0) {
        func_10010F88(0x679, 0x18CE, 0, 0, 0, (s32)owner->x_position, (s32)owner->y_position,
                      (s32)owner->z_position, 31000, 32000);
        count = (func_150ADA20() & 1) + 2;
        func_15143134(&D_800A1B30.x, point, (u8 *)owner->unk1D4);
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = func_150ADA20() % 9U + 10;
        header.unk4 = 0;
        position.unk0 = point[0];
        position.unk4 = point[1];
        position.unk8 = point[2];
        func_151602C0(&header, &position, func_150ADA20() % 61U + 60, 255, 255, 255, 255,
                      0, 0, record->pad0[12], record->pad0[1]);
        do {
            color[0] = 160;
            color[1] = 160;
            color[2] = 255;
            color[3] = func_150ADA20() % 101U + 155;
            heading = func_150ADA20();
            pitch = func_150ADA20();
            duration = func_150ADA20();
            func_15107C1C(owner, 0, &D_800A1B30, heading & 255, pitch % 43U - 50,
                          duration % 18U + 5, 4, 27.0f, func_150ADA68() * 16.0f + 20.0f, 0, 2,
                          color, record->pad0[12], record->pad0[1]);
            count--;
        } while (count > 0);
        state->unk6 = func_150ADA20() % 91U + 90;
    }
}

void func_150F6850(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

/* Construct an owner-attached effect with a signed lifetime.
 * The two -1 callback indices disable those optional callbacks.
 * The original four-argument ABI retains the unused selector and context. */
void *func_150F6890(u8 *owner, s16 lifetime, s32 unusedSelector, s32 unusedContext) {
    OwnerLifetimeDescriptor1228D0 packet;
    packet.owner_id = owner[0x3B];
    packet.owner = owner;
    packet.attachmentIndex = 3;
    packet.zero0 = 0.0f;
    packet.zero1 = 0.0f;
    packet.zero2 = 0.0f;
    packet.zero3 = 0.0f;
    packet.value1C = D_800A1B70;
    packet.value20 = 8.5f;
    packet.mode = 2;
    packet.activeFrames = 40;
    packet.restartDelay = 16;
    packet.lifetime = lifetime;
    packet.startCallback = 5;
    packet.transformCallback = 8;
    packet.updateCallback = -1;
    packet.rate = 1.0f;
    packet.flags = 0;
    packet.finishCallback = -1;
    packet.value2C = 0;
    return func_15134DAC((s32)&packet, 0);
}

typedef struct HeightActor71820 HeightActor71820;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;

typedef struct {
    u8 retained00;
    u8 context;
    u8 retained02[10];
    u8 group;
    u8 retained0D[15];
    HeightActor71820 *actor;
    u8 retained20[0x54];
    f32 derivativeScale;
} Emitter1228D0;

extern f32 D_800A1B74, D_800A1B78, D_800A1B7C;
void func_15137F30(f32 *, f32 *, f32 *, f32 *, f32, void *,
    f32 *, f32 *, f32 *, f32 *, s16 *, u8 *, f32 *);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
/* Assembly API: argument 12 carries a surface address as an O32 word. */
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
    f32, f32, u8, s32, u8, u8, u8, s32);

/* Interpolate an emitter sample and submit a randomized surface-aware effect. */
void func_150F695C(f32 *position, f32 *direction, f32 *positionStep,
                  f32 *directionStep, f32 time, Emitter1228D0 *emitter) {
    f32 interpolatedPosition[3];
    f32 interpolatedDirection[3];
    f32 velocity[3];
    f32 angle;
    s16 lifetime;
    u8 alpha;
    f32 scale;
    HeightResult71820 surface;
    u8 useSurface;
    s32 alternate;

    func_15137F30(position, direction, positionStep, directionStep, time,
        emitter, interpolatedPosition, interpolatedDirection, velocity,
        &angle, &lifetime, &alpha, &scale);
    scale *= 1.0f + func_150ADA68() * 2.0f;
    useSurface = func_150ADA68() < D_800A1B74;
    if (useSurface) {
        func_1504715C(&surface, emitter->actor);
    } else {
        surface.metadata = 0;
        surface.flags = 0;
        surface.state = 0;
        surface.value = 0;
        surface.height = D_800A1B78;
    }
    if (useSurface) alternate = func_150ADA68() < 0.5f ? 1 : 0;
    else alternate = 0;
    func_151D9014(interpolatedPosition, velocity, 1, angle, lifetime, alpha,
        scale, useSurface, D_800A1B7C, D_800A1B7C, 1, (s32)&surface, 1,
        alternate, emitter->group, emitter->context);
}
