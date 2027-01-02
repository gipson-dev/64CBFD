#include <ultra64.h>
extern u8 D_80088980;
extern f32 D_800A0FB0;
typedef struct {
    u8 unk0[0x14];
    u8 active;
    u8 unk15[0x1F];
} struct_150DF8C0_record;
typedef struct {
    u8 values[3];
} struct_150DF8C0_indices;
extern struct_150DF8C0_record *D_800D3098;
extern struct_150DF8C0_indices D_80088984;

/* Non-matching placeholders for the text-only asm slice asm/10CD70.s. */

s32 func_150DF8C0(s32 arg0) {
    struct_150DF8C0_indices indices = D_80088984;

    if (D_800D3098[indices.values[arg0]].active != 0) {
        return 1;
    }
    return 0;
}

#include "structs.h"
extern s32 D_800B0E00[2];
extern u8 D_800D9950[];
extern s32 D_800BE9E4;
void func_151749A0(s32 timerLimit, s32 counterLimit);
u8 *func_15083E90(u8 selector);
void func_150A2864(u32 effectSlot, s32 disabled);
void func_150A3444(s32 effectSlot, s16 x, s16 y, s16 z);

/* Update linked effect origins and the three activity-controlled tile origins. */
void func_150DF920(s32 view) {
    u32 upper, word;
    s32 i, selector, effectSlot, cursor;
    struct127 *actor;
    u32 active;
    s32 opcodeOrLower;
    Gfx *commands;
    f32 x, y, z;
    u8 *fade;
    s32 ix, iy, iz;
    s8 endList = (s8)G_ENDDL;
    s8 setTextureImage = (s8)G_SETTIMG;

    if (view != 0) return;
    func_151749A0(5, 4);
    selector = 6;
    effectSlot = 3;
    for (i = 0; i < 2; i++) {
        actor = (struct127 *)func_15083E90((u8)selector);
        selector = 7;
        if (actor != NULL) {
            func_150A2864(effectSlot, 0);
            x = actor->x_position;
            y = actor->y_position + 200.0f;
            z = actor->z_position;
            ix = (s32)x;
            iy = (s32)y;
            iz = (s32)z;
            func_150A3444(effectSlot, (s16)ix, (s16)iy, (s16)iz);
            effectSlot = 4;
        } else {
            func_150A2864(effectSlot, 1);
            effectSlot = 4;
        }
    }
    /* Keep the list selected after the two actor updates for all three slots. */
    commands = (Gfx *)D_800B0E00[0];
    for (fade = D_800D9950, i = 0; i < 3; i++, fade++) {
        active = func_150DF8C0(i);
        if (active) {
            if (*fade < 96) {
                /* The retail fade narrows to a byte before its upper clamp. */
                *fade = (u32)*fade + (u32)D_800BE9E4;
                if (*fade > 96) *fade = 96;
            }
        } else {
            *fade = 0;
        }
        /* SDK command bytes use the original signed, big-endian layout. */
        cursor = -1;
        do {
            cursor++;
            opcodeOrLower = (commands + cursor)->dma.cmd;
            /* The actor selector is dead. Reuse it to keep the signed end opcode
             * first in both IDO comparisons without changing the scan order. */
            while (opcodeOrLower != setTextureImage && opcodeOrLower != (selector = endList)) {
                cursor++;
                opcodeOrLower = (commands + cursor)->dma.cmd;
            }
            if (opcodeOrLower == endList) {
                cursor = -1;
                break;
            }
        } while (commands[cursor].words.w1 !=
                 0x02000000U + ((u32)i << 24));
        if (cursor != -1) {
            while ((opcodeOrLower = (commands + cursor)->dma.cmd) != (s8)G_SETTILESIZE) cursor++;
            if (cursor != -1) {
                /* After finding the tile, reuse the command byte register for its lower coordinate. */
                if (active) {
                    word = commands[cursor].words.w0;
                    opcodeOrLower = commands[cursor].words.w0 & 0xFFF;
                    upper = (word >> 12) & 0xFFF;
                    opcodeOrLower += (*fade / 16) * (u32)D_800BE9E4;
                } else {
                    upper = opcodeOrLower = 2;
                }
                commands[cursor].words.w0 = 0xF2000000U |
                    ((upper & 0xFFF) << 12) | (opcodeOrLower & 0xFFF);
            }
        }
    }
}


extern u8 D_800DD405;
extern s32 D_80090324[];
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Load the three resource segments selected by the live activity and variant. */
Gfx *func_150DFBD0(Gfx *cursor) {
    s32 index;
    /* The loader writes one word; preserve the retail aligned output cell. */
    union {
        s64 alignment;
        s32 value;
    } extent;
    s32 resource;
    u32 address;

    for (index = 0; index < 3; index++) {
        address = func_150DF8C0(index);
        if (address) {
            address = D_800DD405;
            resource = D_80090324[address + 9];
        } else {
            resource = D_80090324[8];
        }
        address = func_1510D0EC(resource, &extent.value, 3, 0);
        gSPSegment(cursor++, index + 2, address);
    }
    return cursor;
}

#ifdef RETAIL_FUNC_150DFCA8
extern f32 D_800A0FA0, D_800A0FA4, D_800A0FA8, D_800A0FAC;
extern s32 D_800BE9E4;
typedef struct MotionTargetState150DFCA8 {
    f32 field0;
    f32 position;
    u8 reserved08[0x5C];
    f32 velocity;
    u8 reserved68[0x14];
    f32 targetVelocity;
} MotionTargetState150DFCA8;

/* Integrate vertical motion and approach the region-selected velocity. */
void func_150DFCA8(MotionTargetState150DFCA8 *state) {
    f32 displacement;
    f32 target;

    displacement = state->velocity * (f32)D_800BE9E4;
    state->position += displacement;
    if (state->position < 11.0f) {
        target = D_800A0FA0;
        state->targetVelocity = target;
    } else if (55.0f < state->position) {
        target = -D_800A0FA4;
        state->targetVelocity = target;
    } else {
        target = state->targetVelocity;
    }

    if (state->velocity < target) {
        state->velocity += D_800A0FA8;
        if (target < state->velocity) {
            state->velocity = target;
        }
    } else if (target < state->velocity) {
        state->velocity -= D_800A0FAC;
        if (state->velocity < target) {
            state->velocity = target;
        }
    }
}
#else
s32 func_150DFCA8() {
    return 0;
}
#endif

void func_150DFDA4(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x1D4) + 0x40;

    *(f32 *) (temp_v0 + 0x30) = *(f32 *) (arg0 + 0x14);
    *(f32 *) (temp_v0 + 0x34) = D_800A0FB0;
    *(f32 *) (temp_v0 + 0x38) = *(f32 *) (arg0 + 0x1C);
}

typedef struct { u32 word0, word1; } TileCommand150DFDD0;
typedef struct { TileCommand150DFDD0 *commands; } TileModel150DFDD0;
typedef struct {
    u8 reserved00[0x13]; u8 state; u8 reserved14[0x10];
    TileModel150DFDD0 *model;
} TileOwner150DFDD0;
typedef struct {
    u8 reserved00[0x2D8]; f32 remaining, scale; u8 reserved2E0[0xC]; s32 active;
} TileFade150DFDD0;
extern f32 D_800BE9A4;

/* Advance the fade and update the first tile-size command. */
s32 func_150DFDD0(TileOwner150DFDD0 *owner, TileFade150DFDD0 *fade) {
    TileCommand150DFDD0 *command;
    f32 progress;
    s32 tileOffset;
    s32 position;
    u32 word;
    s32 index;

    if (fade->active != 0) {
        owner->state = 2;
        fade->remaining -= D_800BE9A4;
        if (fade->remaining < 0.0f) {
            fade->active = 0;
            return 1;
        }
        progress = 1.0f - fade->scale * fade->remaining;
    } else {
        owner->state = 0;
        progress = 0.0f;
    }
    command = owner->model->commands;
    if (command != NULL) {
        /* Find the first G_SETTILESIZE. On N64 the opcode is the leading byte. */
        index = 0;
#if defined(__sgi) && !defined(__GNUC__)
        while (*(s8 *)&command[index] != (s8)0xF2) index++;
#else
        while ((command[index].word0 >> 24) != 0xF2) index++;
#endif
        word = command[index].word0;
        tileOffset = 2 - (s32)((word >> 12) & 0xFFF) / 3;
        while (tileOffset < 0) tileOffset += 64;
        position = (s32)(500.0f * progress + 2.0f);
        command[index].word0 = 0xF2000000 | ((position & 0xFFF) << 12) | (tileOffset & 0xFFF);
    }
    return 0;
}

typedef struct {
    struct127 *actor;
    u8 selector;
    u8 reserved05;
    s16 firstDelay;
    s16 burstDelay;
    s16 lastDelay;
} LinkedEffectState150DFEFC;

typedef struct {
    struct260 header;
    u8 reserved24[4];
    LinkedEffectState150DFEFC state;
} LinkedEffect150DFEFC;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32,
                       u8, u8, s32, u8, s32);
void *func_15107700(struct127 *, s16, s16, s16, s32, f32, f32,
                    s16, s16, u8 *, u8, s32);
void func_15107B78(struct127 *, s16, s16, u8, s32);

/* Update three effect countdowns while the attached actor/selector is valid. */
void func_150DFEFC(struct260 *base) {
    LinkedEffectState150DFEFC *state = &((LinkedEffect150DFEFC *)base)->state;
    struct127 *actor = state->actor;
    Header header;
    Header2 position;
    u32 random0;
    u8 color[4];
    u32 random1, random2;
    f32 sample;

    if (actor->interaction_state == 0 || actor->unique_id != state->selector) {
        base->unkE = -1;
        return;
    }
    state->firstDelay = (u32)state->firstDelay - (u32)D_800BE9E4;
    if (state->firstDelay < 0) {
        position.unk0 = (s32)actor->x_position;
        position.unk4 = (s32)actor->y_position;
        position.unk8 = (s32)actor->z_position;
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (u32)func_150ADA20() % 11U + 5;
        header.unk4 = 0;
        random2 = func_150ADA20();
        /* Record header bytes 1 and C carry this record's context and priority. */
        func_151602C0(&header, &position, random2 % 121U + 50,
                      255, 255, 255, 255, 0, 0,
                      base->pad0[0xC], base->pad0[1]);
        state->firstDelay = (u32)func_150ADA20() % 81U + 69;
    }
    state->burstDelay = (u32)state->burstDelay - (u32)D_800BE9E4;
    if (state->burstDelay < 0) {
        s8 count = (u32)func_150ADA20() % 3U + 2;
        do {
            color[0] = 174;
            color[1] = 210;
            color[2] = 255;
            color[3] = (u32)func_150ADA20() % 61U + 150;
            random0 = func_150ADA20();
            random1 = func_150ADA20();
            random2 = func_150ADA20();
            sample = func_150ADA68();
            func_15107700(actor, (s16)(random0 & 255),
                          (s16)(random1 % 129U - 63),
                          (s16)(random2 % 21U + 10), 4, 40.0f,
                          sample * 20.0f + 25.0f, 0, 2, color,
                          base->pad0[0xC], base->pad0[1]);
            count--;
        } while (count > 0);
        state->burstDelay = (u32)func_150ADA20() % 141U + 25;
    }
    state->lastDelay = (u32)state->lastDelay - (u32)D_800BE9E4;
    if (state->lastDelay < 0) {
        random1 = func_150ADA20();
        random2 = func_150ADA20();
        func_15107B78(actor, (s16)(random1 & 255),
                      (s16)((random2 & 127) - 64),
                      base->pad0[0xC], base->pad0[1]);
        state->lastDelay = (u32)func_150ADA20() % 26U + 15;
    }
}


void func_150E02C0(u8 *arg0, s32 arg1, u8 arg2) {
    func_15149514(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

void func_150E0300(void) {
    if (D_80088980 == 0) {
        func_1515F170(6, 0);
        func_1513BAE8();
        D_80088980 = 1;
    }
}

typedef struct {
    f32 x, y, z;
} OwnerVector10CD70;

typedef struct {
    u32 zero0, zero4;
    u8 ownerIdentity, reserved09[3];
    u8 *owner;
    u8 attachment, reserved11[3];
    OwnerVector10CD70 vector;
    f32 value20, value24;
    s16 duration;
    u8 flags, kind;
    s8 callback;
    u8 mode;
} OwnerVectorDescriptor10CD70;

/* Retail reads the complete 12-byte vector preset at this symbol. */
extern OwnerVector10CD70 D_800A5480;
extern f32 D_800A0FB4, D_800A0FB8;
void *func_1513418C(void *, s32, u8, s32);

/* Submit the owner-linked descriptor with the shared vector preset. */
void *func_150E0348(u8 *owner, u8 selector, s32 category) {
    OwnerVectorDescriptor10CD70 descriptor;

    descriptor.zero0 = 0;
    descriptor.zero4 = 0;
    descriptor.ownerIdentity = owner[0x3B];
    descriptor.owner = owner;
    descriptor.attachment = 0;
    descriptor.vector = D_800A5480;
    descriptor.value20 = D_800A0FB4;
    descriptor.value24 = D_800A0FB8;
    descriptor.duration = 300;
    descriptor.flags = 0x1B;
    descriptor.kind = 0x0B;
    descriptor.callback = -1;
    descriptor.mode = 0;
    return func_1513418C(&descriptor, 0, selector, category);
}

#include "structs.h"
extern f32 D_800BE9A8;
extern f32 D_800A0FBC, D_800A0FC0, D_800A0FC4, D_800A0FC8, D_800A0FCC;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, vertex *);
s32 func_151A26EC(vertex *, vertex *, vertex *, f32, f32, f32, s16, u8, s16, s16,
                  s16, s8, u8, u8, u8, u8, s32);

/* Add a randomized velocity offset and submit the directional particle. */
void func_150E03F8(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u8 *owner) {
    vertex position, velocity, zero;
    f32 speed;
    f32 second;
    u32 integer1;
    u32 integer0;
    f32 first;
    f32 speedDraw;

    position.x = x;
    position.y = y;
    position.z = z;
    integer0 = (u32)func_150ADA20();
    integer1 = (u32)func_150ADA20();
    first = func_150ADA68();
    func_15143794(integer0 & 0xFF, integer1 % 65 - 32,
                  first * D_800A0FBC, &velocity);
    speedDraw = func_150ADA68();
    /* Position already owns x. Reuse its argument register for the motion multiplier. */
    x = D_800BE9A8;
    speed = speedDraw * D_800A0FC0 + D_800A0FC4;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    velocity.x += -dx * x * speed;
    velocity.y += -dy * x * speed;
    velocity.z += -dz * x * speed;
    first = func_150ADA68();
    second = func_150ADA68();
    integer0 = (u32)func_150ADA20();
    integer1 = (u32)func_150ADA20();
    func_151A26EC(&position, &zero, &velocity, 0.986890971660614f,
                  first * D_800A0FC8 + D_800A0FCC,
                  second * 200.0f + 150.0f,
                  integer0 % 26 + 40, integer1 % 201 + 55,
                  30, 20, 0, -1, 0x34, 0x35, 0x34, owner[0xC], owner[1]);
}


extern u8 *D_800DBFF0;

/* Fade the record byte between the near and far player-distance thresholds. */
void func_150E05F8(u8 *record) {
    f32 z;
    f32 x;
    f32 y;
    f32 nearDistance;
    f32 distance;
    s32 result;

    nearDistance = 2570.0f;
    z = *(f32 *)(D_800DBFF0 + 0x300) - *(s16 *)(record + 0x14);
    x = *(f32 *)(D_800DBFF0 + 0x2F8) - *(s16 *)(record + 0x10);
    y = *(f32 *)(D_800DBFF0 + 0x2FC) - *(s16 *)(record + 0x12);
    distance = sqrtf(z * z + (x * x + y * y));

    if (distance <= nearDistance) {
        result = 255;
    } else {
        f32 farDistance = 3850.0f;
        if (farDistance <= distance) {
            result = 0;
        } else {
            result = (s32)(255 - (distance - nearDistance) *
                           (1.0f / (farDistance - nearDistance)) * 255.0f);
        }
    }
    record[0x8A] = result;
}

#include "structs.h"
extern struct17 D_800A0F70[], D_800A0F88[];
extern u8 D_80088988;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_15102B38(struct127 *, u8, struct17 *, struct17 *, f32 *, s16, u8,
                   f32, struct17 *, u8, s32, s16, u8, s32);

#define ATTACHED_RANDOM_RANGE(lo, hi) ((lo) + func_150ADA68() * ((hi) - (lo)))

/* Transform an attachment point and submit the selected randomized effect. */
void func_150E06D8(struct127 *owner, u8 variant, u8 selector, s32 context) {
    struct17 point;
    s32 currentVariant;
    f32 parameters[2];
    struct17 *input;
    struct17 *output;
    f32 randomRange;
    u32 second, first;

    if (owner->unk1D4 == NULL) {
        return;
    }

    input = &D_800A0F70[variant];
    output = &point;
    func_15145EA4(&input, &output,
                 (u8 *)owner->unk1D4 + D_80088988 * 64, 1);
    parameters[1] = ATTACHED_RANDOM_RANGE(2.0f, 3.0f);
    parameters[0] = ATTACHED_RANDOM_RANGE(28.0f, 42.0f);
    first = func_150ADA20();
    second = func_150ADA20();
    currentVariant = variant;
    randomRange = ATTACHED_RANDOM_RANGE(400.0f, 700.0f);
    func_15102B38(owner, D_80088988, &D_800A0F70[currentVariant],
                 &D_800A0F88[currentVariant], parameters, first % 3 + 4,
                 second % 156 + 100, randomRange,
                 &point, 255, 0, -1, selector, context);
}
