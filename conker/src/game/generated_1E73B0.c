#include <ultra64.h>
#include "structs.h"
#include <string.h>

void func_151494E0(s32, u8);


typedef struct {
    u32 active;
    u8 retained04[0x37];
    u8 identity;
    u8 retained3C[0x38];
    u8 state;
    u8 retained75[0x15F];
    u8 *matrices;
    u8 retained1D8[0x154];
} MaskEffectOwner1E73B0;
typedef struct {
    u8 field0;
    s8 field1;
    u8 field2, padding3;
    s16 lifetime;
    u8 padding6[2];
    s32 field8;
    u32 fieldC, field10;
    s32 field14, field18, field1C, field20;
    u8 field24, field25, retained26[0xA];
    s32 field30, field34;
    u8 field38, mask, retained3A[2];
} MaskEffectDescriptor;
typedef struct {
    MaskEffectOwner1E73B0 *owner;
    u8 identity, retained5[3];
    MaskEffectDescriptor descriptor;
} MaskEffectScratch;
extern MaskEffectOwner1E73B0 D_800CC2D0[];
extern s8 D_800E0BCE[];
extern s8 D_8008FD90;
s32 func_1513B5E0(MaskEffectDescriptor *, u8, s32, u8, s32);


typedef struct {
    u8 retained00[0x54];
    f32 x, y, z;
    u8 retained60[0x1C];
    f32 matrices[2][4][4];
    u8 retainedFC[0x24];
    f32 angle;
} BufferedMatrixOwner1E73B0;
extern u8 D_800BE9C0;
extern f32 D_800AA8E0;
void func_150A8050(f32 [4][4], f32, f32, f32);


/* Non-matching placeholders for the text-only asm slice asm/1E73B0.s. */

extern s32 D_800BE9E4;
extern f32 D_800AA860;
extern f32 D_800AA864;
extern f32 D_800AA82C;
typedef struct { f32 x, y, z; } GameEffectVector15160CDC;
extern GameEffectVector15160CDC D_800AA760, D_800AA76C;

void *func_15160CDC(u8 *, u8, GameEffectVector15160CDC *, GameEffectVector15160CDC *, f32,
                    u8, s16, s32, s32, s32, s32, u8, u8, u8, u8, s32);
void func_1516972C(struct102 *arg0);

/* Create an owner effect and select its player-state render mask. */
void *func_151B9F00(MaskEffectOwner1E73B0 *owner, u8 priority, s32 context) {
    u8 *created;
    MaskEffectScratch scratch;
    s32 index;

    if (owner == NULL) {
        return NULL;
    }
    scratch.owner = owner;
    scratch.identity = owner->identity;
    scratch.descriptor.field0 = 2;
    scratch.descriptor.field1 = -1;
    scratch.descriptor.field2 = 3;
    scratch.descriptor.lifetime = 300;
    scratch.descriptor.field30 = 9;
    scratch.descriptor.field34 = 429;
    scratch.descriptor.mask = 255;
    index = owner - D_800CC2D0;
    if (index < 2 && D_800E0BCE[index] != 0) {
        if (D_8008FD90 == 2) {
            scratch.descriptor.mask = 253;
        } else if (D_8008FD90 == 4) {
            scratch.descriptor.mask = index == 0 ? 251 : 247;
        }
    }
    scratch.descriptor.field8 = 1;
    scratch.descriptor.fieldC = 0x200205;
    scratch.descriptor.field10 = 0x60600;
    scratch.descriptor.field24 = 0;
    scratch.descriptor.field25 = 0;
    scratch.descriptor.field14 = 1;
    scratch.descriptor.field18 = 54;
    scratch.descriptor.field1C = 128;
    scratch.descriptor.field20 = 32;
    scratch.descriptor.field38 = 2;
    created = (u8 *)(u32)func_1513B5E0(&scratch.descriptor, 1, 8, priority, context);
    if (created != NULL) {
        memcpy(created + *(s32 *)(created + 0x50) + 0xF8, &scratch, 8);
    }
    return created;
}

extern u8 D_800BE616, D_800C3E90;
extern u8 *D_800CC5E8, *D_800CC5EC;
extern f32 D_800D9D10[][4][4], D_800AA7B8;
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Project the attached mesh into view space and wrap the texture origin. */
s32 func_151BA084(u8 *effect, s16 view) {
    u8 *owner, *matrix, *player;
    f32 model[4][4];
    f32 x;
    f32 transform[4][4];
    Vtx *vertex;
    u8 *link;
    f32 anchor[3], world[3];
    f32 tileX, tileY;
    s32 i;
    f32 scale;
    f32 point[3], projected[3];

    /* Removing a stale effect does not skip the owner checks below. */
    link = effect;
    link += *(s32 *)(effect + 0x50) + 0xF8;
    owner = *(u8 **)link;
    if (*(s32 *)owner == 0 || link[4] != owner[0x3B]) {
        func_1516972C((struct102 *)effect);
    }

    matrix = *(u8 **)(owner + 0x1D4);
    if (!matrix) return 0;
    if ((owner[0x74] & 15) == 15) return 0;

    /* Suppress this mesh in the matching player view. */
    if (D_800BE616) {
        player = *(u8 **)(owner + 0x318);
        if (player && (*(u8 **)(owner + 0x31C)) &&
            (*(u8 **)(owner + 0x31C))[0x197] && view == player[0x23D]) {
            return 0;
        }
    } else {
        u8 *globalPlayer = D_800CC5E8;
        if (globalPlayer && D_800CC5EC && D_800CC5EC[0x197] &&
            view == globalPlayer[0x23D]) {
            return 0;
        }
    }

    if (D_800C3E90) {
        guMtxL2F(model, (Mtx *)(matrix + 64));
    } else {
        memcpy(model, matrix + 64, 64);
    }
    model[0][3] = 0.0f;
    model[1][3] = 0.0f;
    model[2][3] = 0.0f;
    model[3][3] = 1.0f;
    guMtxF2L(model, (Mtx *)(effect + 0x78 + D_800BE9C0 * 64));
    memcpy(transform, D_800D9D10[view], 64);
    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;
    transform[3][3] = 1.0f;

    /* Truncate the projected anchor toward zero to select a 1024-unit tile. */
    func_150A7960(model, 0.0f, 67.0f, 159.0f, &world[0], &world[1], &world[2]);
    func_150A7960(transform, world[0], world[1], world[2], &anchor[0], &anchor[1], &anchor[2]);
    scale = D_800AA7B8;
    anchor[0] *= scale;
    anchor[1] *= scale;
    tileX = (s32)(anchor[0] / 1024.0f) * 1024.0f;
    tileY = (s32)(anchor[1] / 1024.0f) * 1024.0f;

    for (i = 0; i < 20; ++i) {
        f32 y, z;

        vertex = *(Vtx **)(effect + D_800BE9C0 * 16 + view * 4 + 0x58) + i;
        x = vertex->v.ob[0];
        y = vertex->v.ob[1];
        z = vertex->v.ob[2];
        func_150A7960(model, x, y, z, &point[0], &point[1], &point[2]);
        func_150A7960(transform, point[0], point[1], point[2], &projected[0], &projected[1], &projected[2]);
        projected[0] *= scale;
        projected[1] *= scale;
        vertex->v.tc[0] = (s16)(s32)(projected[0] - tileX);
        vertex->v.tc[1] = (s16)(s32)(projected[1] - tileY);
    }
    return 1;
}

typedef struct {
    s32 value;
    u8 tag;
} OffsetReference1E73B0;


/* Handle removal and ordered pair swaps through the owner's variable tail. */
void func_151BA468(struct132 *owner, s32 pairAddress, u8 command) {
    u8 *packet = (u8 *)pairAddress;
    OffsetReference1E73B0 *link;
    s32 first, current;
    u8 *reference;

    link = (OffsetReference1E73B0 *)((u8 *)owner + *(s32 *)((u8 *)owner + 0x50) + 0xF8);
    reference = (u8 *)link->value;
    current = link->value;
    if (command == 0) {
        first = *(s32 *)packet;
        if (reference == (u8 *)first || reference[0x3B] == packet[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else {
        if (command == 0x2D) {
            first = *(s32 *)packet;
            if (first == current) {
                link->value = *(s32 *)(packet + 4);
                link->tag = packet[9];
            } else if (*(s32 *)(packet + 4) == current) {
                link->value = first;
                link->tag = packet[8];
            }
        }
    }
}

typedef struct { f32 x, y, z; } ImpactVector;
typedef struct { s16 m[9]; } ImpactRotation;

extern s32 D_80082FA0;
extern s8 D_8008FD8C;
typedef struct {
    s16 yaw, yawRange, pitch, pitchRange;
    s32 repetitions, repetitionRange;
    ImpactVector position;
    f32 length, lengthRange, base, baseRange, slope, slopeRange;
    s32 count, countRange;
    f32 spread, field24, field28Base, field28Range;
    s16 firstBase, firstRange, secondBase, secondRange, limitA, limitB;
    s8 mode;
} MidpointBurst;

typedef struct {
    f32 height;
    ImpactRotation rotation;
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} ImpactGround;

void func_1514FCE8(MidpointBurst *, u8, s32);
void func_1504715C(ImpactGround *, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1503F404(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15143134(ImpactVector *, ImpactVector *, u8 *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);

typedef struct {
    f32 factor, parameter04, scaleX, scaleY;
    ImpactVector rotation, base, position, velocity;
    f32 rateX, rateY, rateZ, gravity;
    u32 flags;
    s16 lifetime, resource;
    u8 mode, reserved59[3];
    s32 value5C;
    u8 alpha, kind, layer, selector;
    u8 fields64[4], field68, reserved69, field6A, reserved6B;
    struct127 *owner;
    u8 ownerId, reserved71;
    s16 field72, field74;
    u8 tail[6];
} DebrisPiece151BA518;

extern ImpactVector D_800AA590, D_800AA59C, D_800AA5A8, D_800AA5B4[2];
extern ImpactVector D_800AA5CC[4], D_800AA5FC[4], D_800AA63C, D_800AA648[2], D_800AA660[2];
extern ImpactVector D_800AA678[4], D_800AA6A8[4], D_800AA6D8[4];
extern f32 D_800AA62C[4], D_800AA708[4];
extern const f32 D_800AA7BC, D_800AA7C0, D_800AA7C4, D_800AA7C8;
extern const f32 D_800AA7CC, D_800AA7D0, D_800AA7D4, D_800AA7D8, D_800AA7DC;

/* Emit the burst even when the actor has no usable matrix for debris. */
void func_151BA518(struct127 *actor, u8 slot, s32 context) {
    MidpointBurst burst;
    ImpactGround ground;
    ImpactVector rotation;
    s32 pad;
    /* The factory copies 0x7C bytes, leaving a word before rotation. */
    DebrisPiece151BA518 piece;
    ImpactVector translation, scales;
    u8 *matrix;
    f32 speed;
    s32 i, j, k;
    f32 step, spin, low;

    burst.yaw = 0;
    burst.yawRange = 255;
    burst.pitch = -63;
    burst.pitchRange = 52;
    burst.repetitions = 6;
    burst.repetitionRange = 5 >> (D_80082FA0 >= 2 ? 1 : 0);
    burst.position.x = actor->x_position;
    burst.position.y = actor->y_position + 25.0f;
    burst.position.z = actor->z_position;
    burst.length = 50.0f;
    burst.lengthRange = 42.0f;
    burst.base = 98.0f;
    burst.baseRange = 68.0f;
    burst.slope = D_800AA7BC;
    burst.slopeRange = D_800AA7C0;
    burst.count = 6;
    burst.countRange = 3 >> (D_80082FA0 >= 2 || D_8008FD8C >= 8 ? 1 : 0);
    burst.spread = 18.0f;
    burst.field24 = D_800AA7C4;
    burst.field28Base = D_800AA7C8;
    burst.field28Range = 0.0;
    burst.firstBase = 25;
    burst.firstRange = 15;
    burst.secondBase = 100;
    burst.secondRange = 100;
    burst.limitA = 12;
    burst.limitB = 20;
    if (D_80082FA0 >= 2 || D_8008FD8C >= 8) burst.mode = -1;
    else burst.mode = 0;
    func_1514FCE8(&burst, slot, context);

    if (actor->unk1D4 && (actor->unk74 & 15) != 15) {
        func_1504715C(&ground, (s32)actor);
        matrix = (u8 *)actor->unk1D4 + 0x40;
        func_1503F404(matrix, &translation.x, &translation.y, &translation.z,
                      &rotation.x, &rotation.y, &rotation.z, &scales.x, &scales.y, &scales.z);
        piece.factor = 1.0f;
        piece.parameter04 = D_800AA7CC;
        piece.base.x = 1.0f;
        piece.base.y = 1.0f;
        piece.base.z = 1.0f;
        piece.rateY = 0.0f;
        piece.flags = 0x39E9;
        piece.mode = 0;
        piece.value5C = 0;
        piece.alpha = 255;
        piece.kind = 13;
        piece.layer = 0;
        piece.selector = 12;
        piece.fields64[0] = 0;
        piece.fields64[1] = 0;
        piece.fields64[2] = 0;
        piece.fields64[3] = 0;
        piece.field68 = 2;
        piece.field6A = 0;
        piece.owner = actor;
        piece.ownerId = actor->unique_id;
        piece.field72 = 12;
        piece.field74 = 21;

        /* Each piece consumes a draw before gravity, even though the
         * acceleration itself is constant. Keep the shared random stream in sync. */
        speed = func_150ADA68();
        step = D_800AA7D0;
        speed = (speed * 200.0f + 83.0f) * step;
        piece.lifetime = (u32)func_150ADA20() % 36U + 30;
        piece.resource = 39;
        piece.scaleX = piece.scaleY = 0.75f;
        (void)func_150ADA68();
        piece.gravity = -488.0f * step;
        func_15143134(&D_800AA590, &piece.position, matrix);
        func_15143134(&D_800AA59C, &piece.velocity, matrix);
        piece.velocity.x -= piece.position.x;
        piece.velocity.y -= piece.position.y;
        piece.velocity.z -= piece.position.z;
        piece.velocity.x *= speed;
        piece.velocity.y *= speed;
        piece.velocity.z *= speed;
        piece.rotation = rotation;
        piece.rotation.x += 109.0f;
        speed = func_150ADA68();
        spin = D_800AA7D4;
        low = D_800AA7D8;
        piece.rateX = (speed * spin + low) * step;
        piece.rateZ = (func_150ADA68() * spin + low) * step;
        func_1513264C(&piece, 3, 255, &ground, 0, slot, context);

        speed = (func_150ADA68() * 200.0f + 83.0f) * step;
        piece.lifetime = (u32)func_150ADA20() % 36U + 30;
        piece.resource = 40;
        piece.scaleX = piece.scaleY = 0.5f;
        (void)func_150ADA68();
        piece.gravity = -488.0f * step;
        func_15143134(&D_800AA5A8, &piece.position, matrix);
        func_15143134(&D_800AA5B4[func_150ADA20() & 1], &piece.velocity, matrix);
        piece.velocity.x -= piece.position.x;
        piece.velocity.y -= piece.position.y;
        piece.velocity.z -= piece.position.z;
        piece.velocity.x *= speed;
        piece.velocity.y *= speed;
        piece.velocity.z *= speed;
        piece.rotation = rotation;
        piece.rateX = (func_150ADA68() * spin + low) * step;
        piece.rateZ = (func_150ADA68() * spin + low) * step;
        func_1513264C(&piece, 3, 255, &ground, 0, slot, context);

        piece.resource = 41;
        for (i = 0; i != 4; i++) {
            if (func_150ADA20() & 1) {
                speed = (func_150ADA68() * 200.0f + 83.0f) * step;
                piece.lifetime = (u32)func_150ADA20() % 36U + 30;
                piece.scaleX = piece.scaleY = D_800AA62C[i];
                (void)func_150ADA68();
                piece.gravity = -488.0f * step;
                func_15143134(&D_800AA5CC[i], &piece.position, matrix);
                func_15143134(&D_800AA5FC[i], &piece.velocity, matrix);
                piece.velocity.x -= piece.position.x;
                piece.velocity.y -= piece.position.y;
                piece.velocity.z -= piece.position.z;
                piece.velocity.x *= speed;
                piece.velocity.y *= speed;
                piece.velocity.z *= speed;
                piece.rotation = rotation;
                piece.rateX = (func_150ADA68() * spin + low) * step;
                piece.rateZ = (func_150ADA68() * spin + low) * step;
                func_1513264C(&piece, 3, 255, &ground, 0, slot, context);
            }
        }

        /* Both pieces use one transformed origin but different rotations. */
        piece.resource = 43;
        func_15143134(&D_800AA63C, &piece.position, matrix);
        piece.scaleX = piece.scaleY = D_800AA7DC;
        for (j = 0; j != 2; j++) {
            if (func_150ADA20() & 1) {
                speed = (func_150ADA68() * 200.0f + 83.0f) * step;
                piece.lifetime = (u32)func_150ADA20() % 36U + 30;
                (void)func_150ADA68();
                piece.gravity = -488.0f * step;
                func_15143134(&D_800AA648[j], &piece.velocity, matrix);
                piece.velocity.x -= piece.position.x;
                piece.velocity.y -= piece.position.y;
                piece.velocity.z -= piece.position.z;
                piece.velocity.x *= speed;
                piece.velocity.y *= speed;
                piece.velocity.z *= speed;
                piece.rotation = rotation;
                piece.rotation.x += D_800AA660[j].x;
                piece.rotation.y += D_800AA660[j].y;
                piece.rotation.z += D_800AA660[j].z;
                piece.rateX = (func_150ADA68() * spin + low) * step;
                piece.rateZ = (func_150ADA68() * spin + low) * step;
                func_1513264C(&piece, 3, 255, &ground, 0, slot, context);
            }
        }

        piece.resource = 44;
        for (k = 0; k != 4; k++) {
            if (func_150ADA20() & 1) {
                speed = (func_150ADA68() * 200.0f + 83.0f) * step;
                piece.lifetime = (u32)func_150ADA20() % 36U + 30;
                piece.scaleX = piece.scaleY = D_800AA708[k];
                (void)func_150ADA68();
                piece.gravity = -488.0f * step;
                func_15143134(&D_800AA678[k], &piece.position, matrix);
                func_15143134(&D_800AA6A8[k], &piece.velocity, matrix);
                piece.velocity.x -= piece.position.x;
                piece.velocity.y -= piece.position.y;
                piece.velocity.z -= piece.position.z;
                piece.velocity.x *= speed;
                piece.velocity.y *= speed;
                piece.velocity.z *= speed;
                piece.rotation = rotation;
                piece.rotation.x += D_800AA6D8[k].x;
                piece.rotation.y += D_800AA6D8[k].y;
                piece.rotation.z += D_800AA6D8[k].z;
                piece.rateX = (func_150ADA68() * spin + low) * step;
                piece.rateZ = (func_150ADA68() * spin + low) * step;
                func_1513264C(&piece, 3, 255, &ground, 0, slot, context);
            }
        }
    }
}

u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_151BB0E0();

/* Register the actor's sound callback and return the sound-entry handle. */
u16 func_151BB044(struct127 *actor) {
    return func_1000FA64(0x4A7, (s16)(s32)actor->x_position,
        (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
        0x2000, 800, 200, (s32)func_151BB0E0, actor, 0, 8, 0);
}

s32 func_1000F568(s32, u32);
s32 func_10010894(struct127 *);
s32 func_10010154(u16, void *, u16, s16, u16);
void func_100111C8(u16);
s32 func_150ADA20(void);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Track actor motion for the positional sound dispatcher. Returning 1 retires
 * this record, including when a new loop has taken its place. The state word
 * holds mode (0..6), fade direction (7), gain (8..15) and delay (16..27). */
s32 func_151BB0E0(struct15 *record, s32 *value, s32 *volume, s32 *pan,
                 s32 *cents, s32 *fx, u16 *soundId) {
    struct127 *actor;
    s32 mode;
    s32 previous;
    s32 next;
    s32 level;
    s32 gain;
    s32 timer;
    s32 rising;

    actor = (struct127 *)record->unk18;
    if (actor && actor->health) {
        next = 0;
        mode = 0;
        previous = (u32)record->unk1C & 0x7F;
        gain = ((u32)record->unk1C >> 8) & 0xFF;
        timer = ((u32)record->unk1C >> 16) & 0xFFF;
        rising = ((u32)record->unk1C >> 7) & 1;
        /* The three signed position halves follow the sound ID. */
        ((s16 *)record)[1] = (s16)(s32)actor->x_position;
        ((s16 *)record)[2] = (s16)(s32)actor->y_position;
        ((s16 *)record)[3] = (s16)(s32)actor->z_position;
        if ((actor->xz_velocity > 1.0f && actor->unk44 > 0.0f) ||
            (actor->xz_velocity < -1.0f && actor->unk44 < 0.0f)) {
            mode = 1;
        } else if ((actor->xz_velocity > 5.0f && actor->unk44 <= 0.0f) ||
                   (actor->xz_velocity < -5.0f && actor->unk44 >= 0.0f)) {
            mode = 2;
        }
        {
            s32 changed = (mode ^ previous) & 0x7F;
            if (changed) {
                if ((changed & 2) && (mode & 2)) next = 0x4A5;
                else next = func_1000F568(0x4A3, 4);
                if (!func_10010894(actor)) func_10010154(next, actor, 28000, 300, 1800);
                next = 0;
            }
        }
        if (mode && *soundId == 0x4A7) {
            next = 0x4A8;
            level = 12000;
        } else if (!mode && (*soundId == 0x4A9 || *soundId == 0x4A8)) {
            next = 0x4A7;
            if (*soundId == 0x4A9) return 1;
            level = 0x2000;
        }
        if (next) {
            func_1000FA64(next, (s16)(s32)actor->x_position, (s16)(s32)actor->y_position,
                (s16)(s32)actor->z_position, level, 800, 200, (s32)func_151BB0E0,
                actor, mode | 0x12CFF00, 8, 0);
            goto retire;
        }
        if (*soundId != 0x4A7) {
            if (timer == 0) {
                *volume = ((u32)*volume * gain) >> 8;
                if (rising) {
                    gain += 8;
                    if (gain >= 256) {
                        gain = 255;
                        timer = (func_150ADA20() & 0x200) + 300;
                        rising = 0;
                    }
                } else {
                    gain -= 8;
                    if (gain <= 0) return 1;
                }
            } else {
                timer -= D_800BE9E4;
                if (timer <= 0) {
                    timer = 0;
                    if (*soundId == 0x4A8) {
                        func_1000FA64(0x4A9, (s16)(s32)actor->x_position, (s16)(s32)actor->y_position,
                            (s16)(s32)actor->z_position, 12000, 800, 200, (s32)func_151BB0E0,
                            actor, mode | 0x880, 8, 0);
                        timer = (func_150ADA20() & 0x200) + 900;
                    }
                }
            }
            *cents = (s32)(fabsf(actor->xz_velocity) * actor->unkB8 * 0.5f);
        }
        record->unk1C = (rising << 7) | mode | (gain << 8) | ((u32)timer << 16);
        if (*volume == 0 || (record->unk10 & 0x80)) {
            if (record->unk24) {
                func_100111C8(record->unk24);
                record->unk24 = 0;
            }
            *soundId = 0;
            record->unk10 &= ~0x80;
            *volume = 0;
        }
        return 0;
    }
retire:
    return 1;
}

typedef struct { s32 values[9]; } ImpactTable;

/* The hit rotation is nine signed halfwords. The next float is word aligned. */
typedef struct {
    ImpactVector direction;
    ImpactRotation rotation;
    f32 radius;
    s32 kind, count;
    ImpactVector position;
    f32 field38, field3C, field40, field44, field48, field4C;
    s32 field50, field54;
    f32 field58, field5C, field60, field64;
    s16 field68, field6A, field6C, field6E, field70, field72;
    s8 flag;
} ImpactBurst;

typedef struct {
    s32 kind, count;
    ImpactVector position, direction;
    ImpactRotation rotation;
    f32 radius, field38, field3C, field40, field44;
    s16 field48, field4A;
    f32 field4C, field50, field54;
} ImpactSpread;

extern ImpactTable D_800AA718, D_800AA73C;
extern f32 D_800AA7E0, D_800AA7E4, D_800AA7E8, D_800AA7EC, D_800AA7F0;
extern f32 D_800AA7F8, D_800AA7FC, D_800AA800, D_800AA804, D_800AA808;
void func_15055A2C(s32, f32, f32, f32, s32);
void func_151C05A4(ImpactVector *, u8, s32);
void func_151C05F0(ImpactVector *, u8, s32);
void func_151C04F8(ImpactVector *, u8, s32);
void func_151BBEE4(ImpactVector *, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);
void func_151BBFBC(ImpactRotation *, ImpactVector *, u8, s32);
s32 func_15144E80(s16 *, f32 *, f32 *, f32 *);
void func_151C0644(ImpactVector *, u8, s32);
void func_1514FBFC(ImpactBurst *, u8, s32);
void func_15151D6C(ImpactSpread *, ImpactTable *, ImpactTable *, s32, u8, s32);

/* Submit the start effects, then orient both emitters at the surface hit. */
void func_151BB61C(s32 active, ImpactVector *start, ImpactVector *end, u8 slot, s32 context) {
    ImpactRotation rotation;
    ImpactVector point, delta;
    s32 surface;
    ImpactVector right, up, normal;
    ImpactBurst burst;

    if (active) {
        func_15055A2C(0, start->x, start->y, start->z, 0);
        delta.x = end->x - start->x;
        delta.y = end->y - start->y;
        delta.z = end->z - start->z;
        func_151C05A4(start, slot, context);
        func_151C05F0(start, slot, context);
        func_151C04F8(start, slot, context);
        func_151BBEE4(start, slot, context);
        if (func_150AC9C0(start->x, start->y, start->z, delta.x, delta.y, delta.z,
                          0, &rotation, &point.x, &point.y, &point.z, 0, &surface, 0, 0.0f)) {
            if (func_15145C90(surface)) func_151BBFBC(&rotation, &point, slot, context);
            if (func_15144E80(rotation.m, &right.x, &up.x, &normal.x) && normal.y < 0.0f)
                func_151C0644(&point, slot, context);
            burst.direction.x = -delta.x;
            burst.direction.y = -delta.y;
            burst.direction.z = -delta.z;
            burst.rotation = rotation;
            burst.radius = 494.0f;
            burst.position = point;
            burst.kind = 3;
            burst.count = 4;
            burst.field38 = D_800AA7E0;
            burst.field3C = D_800AA7E4;
            burst.field40 = 45.0f;
            burst.field44 = 53.0f;
            burst.field48 = 203.0f;
            burst.field4C = 414.0f;
            burst.field50 = 7;
            burst.field54 = 3;
            burst.field58 = 15.0f;
            burst.field5C = D_800AA7E8;
            burst.field60 = D_800AA7EC;
            burst.field64 = D_800AA7F0;
            burst.field68 = 25;
            burst.field6A = 15;
            burst.field6C = 100;
            burst.field6E = 100;
            burst.field70 = 12;
            burst.field72 = 20;
            burst.flag = 0;
            func_1514FBFC(&burst, slot, context);

            {
                ImpactTable first = D_800AA718;
                ImpactTable second = D_800AA73C;
                ImpactSpread spread;
                spread.kind = 6;
                spread.count = 6;
                spread.position = point;
                spread.direction.x = -delta.x;
                spread.direction.y = -delta.y;
                spread.direction.z = -delta.z;
                spread.rotation = rotation;
                spread.radius = 456.0f;
                spread.field38 = spread.field3C = 0.0200000014f;
                spread.field40 = D_800AA7F8;
                spread.field44 = D_800AA7FC;
                spread.field48 = 50;
                spread.field4A = 20;
                spread.field4C = D_800AA800;
                spread.field50 = D_800AA804;
                spread.field54 = D_800AA808;
                func_15151D6C(&spread, &first, &second, 9, slot, context);
            }
        }
    }
}


typedef struct {
    s32 count, countRange;
    ImpactVector position;
    s16 yaw, yawRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} MidpointSpread;

typedef struct { s32 values[3]; } ImpactResources;
typedef struct { f32 values[3]; } ImpactScales;
extern ImpactResources D_8008FBA0;
extern ImpactScales D_8008FBAC;
extern f32 D_800AA80C, D_800AA810, D_800AA814, D_800AA818;
extern f32 D_800AA81C, D_800AA820, D_800AA824, D_800AA828;
s32 func_15046C80(ImpactVector *, u16, f32, ImpactGround *);
void func_15152190(MidpointSpread *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Emit at the segment midpoint and project the contact effect onto the ground. */
void func_151BBA9C(s32 actor, ImpactVector *start, ImpactVector *end, u8 slot, s32 context) {
    ImpactVector midpoint;
    MidpointBurst burst;
    ImpactGround ground;
    ImpactVector probe, point, right, up, normal;
    MidpointSpread spread;


    if (actor) {
        midpoint.x = (start->x + end->x) * 0.5f;
        midpoint.y = (start->y + end->y) * 0.5f;
        midpoint.z = (start->z + end->z) * 0.5f;
        func_151C04F8(&midpoint, slot, context);
        func_151C05A4(&midpoint, slot, context);
        func_151C05F0(&midpoint, slot, context);
        func_15055A2C(1, midpoint.x, midpoint.y, midpoint.z, 0);
        func_151BBEE4(&midpoint, slot, context);
        burst.yaw = 0;
        burst.yawRange = 255;
        burst.pitch = -64;
        burst.pitchRange = 71;
        burst.repetitions = 6;
        burst.repetitionRange = 4 >> (D_80082FA0 >= 2 ? 1 : 0);
        burst.position = midpoint;
        burst.length = 23.0f;
        burst.lengthRange = 30.0f;
        burst.base = 45.0f;
        burst.baseRange = 53.0f;
        burst.slope = 203.0f;
        burst.slopeRange = 414.0f;
        burst.count = 7;
        burst.countRange = 3 >> (D_80082FA0 >= 2 || D_8008FD8C >= 8 ? 1 : 0);
        burst.spread = 15.0f;
        burst.field24 = D_800AA80C;
        burst.field28Base = D_800AA810;
        burst.field28Range = D_800AA814;
        burst.firstBase = 25;
        burst.firstRange = 15;
        burst.secondBase = 100;
        burst.secondRange = 100;
        burst.limitA = 12;
        burst.limitB = 20;
        if (D_80082FA0 >= 2 || D_8008FD8C >= 8) burst.mode = -1;
        else burst.mode = 0;
        func_1514FCE8(&burst, slot, context);
        func_1504715C(&ground, actor);
        probe.x = midpoint.x;
        probe.y = midpoint.y + 100.0f;
        probe.z = midpoint.z;
        if (func_15046C80(&probe, 0, midpoint.y - 1000.0f, &ground)) {
            point.x = probe.x;
            point.y = ground.height;
            point.z = probe.z;
            func_151BBFBC(&ground.rotation, &point, slot, context);
            if (func_15144E80(ground.rotation.m, &right.x, &up.x, &normal.x) && normal.y < 0.0f)
                func_151C0644(&point, slot, context);
        }
        {
            ImpactResources resources = D_8008FBA0;
            ImpactScales scales = D_8008FBAC;
            spread.count = 4;
            spread.countRange = 8;
            spread.position = midpoint;
            spread.yaw = 0;
            spread.yawRange = 255;
            spread.pitch = -63;
            spread.pitchRange = 87;
            spread.speed = 12.0f;
            spread.speedRange = 6.0f;
            spread.vertical = D_800AA818;
            spread.verticalRange = D_800AA81C;
            spread.lifetime = 50;
            spread.lifetimeRange = 10;
            spread.scale = D_800AA820;
            spread.scaleRange = D_800AA824;
            spread.spread = D_800AA828;
            func_15152190(&spread, resources.values, scales.values, 3, 0.0f, 1, slot, context);
        }
    }
}

struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Capture the impact point between the two random draws. */
void func_151BBEE4(ImpactVector *point, u8 slot, s32 context) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (func_150ADA20() & 15) + 5;
    header.unk4 = 0;
    position.unk0 = point->x;
    position.unk4 = point->y;
    position.unk8 = point->z;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 21 + 30,
                  255, 97, 54, 255, 0, 0, slot, context);
}

f32 func_150ADA68(void);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);

/* This effect always uses context zero, regardless of the caller's context. */
void func_151BBFBC(ImpactRotation *rotation, ImpactVector *point, u8 slot, s32 context) {
    u32 variation;
    u32 shade;
    f32 sample = func_150ADA68();

    shade = (u32)func_150ADA20();
    variation = (u32)func_150ADA20();
    func_150E7FEC(sample * 75.0f + 75.0f, shade % 56 + 200, rotation->m, point,
                  variation % 205 + 299, 1, 1, 0, 0, 0, slot, 0);
}

s32 func_151BC074(s32 arg0) {
    if (arg0 != 0) {
        return (s32)func_15160CDC((u8 *)arg0, 1, &D_800AA760, &D_800AA76C, D_800AA82C, 2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
    }
}


extern f32 D_800AA830, D_800DCA24;
void *func_15134908(void *, s32, u8, s32);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
struct225 *func_15163414(Header *, f32 *, f32 *, f32 *, s8, u8, u8, u8, u8, u8, u8, u8, s32, u8, s32);
typedef struct {
    f32 *x, *y, *z;
    f32 radius, scale;
    s16 lifetime;
    u8 field16, field17, field18, field19, retained1A[2];
} LinkedPositionRequest151BC104;
typedef struct { u8 *owner; u8 identity, retained5[3]; } OwnerIdentity151BC104;
typedef struct { f32 x, y, z; } EffectPosition151BC104;
typedef struct {
    EffectPosition151BC104 position;
    s16 lifetime;
    u16 mode;
    u32 flags;
    u8 retained14, capacity, retained16[6];
} TrailRequest151BC104;
typedef struct {
    u8 *owner;
    u8 identity, retained5[3];
    EffectPosition151BC104 position;
    f32 first, second, minimum, maximum;
} TrailState151BC104;

/* Submit the gated position effect, a trail, and a linked sprite in order.
 * Keep descriptor, identity and header padding untouched for the retail copies.
 * Preserve the request/pointer-local order used by the retail scratch layout. */
void func_151BC104(u8 *owner, u8 priority, s32 context) {
    u8 *created;
    LinkedPositionRequest151BC104 linked;
    OwnerIdentity151BC104 linkedOwner;
    TrailRequest151BC104 trail;
    f32 *positionX;
    TrailState151BC104 trailState;
    OwnerIdentity151BC104 childOwner;
    f32 *positionY;
    Header childHeader;
    f32 *positionZ;

    if (D_80082FA0 < 2 && D_8008FD8C < 5) {
        linked.x = (f32 *)(owner + 0x14);
        linked.y = (f32 *)(owner + 0x18);
        linked.z = (f32 *)(owner + 0x1C);
        linked.radius = 15.0f;
        linked.lifetime = 300;
        linked.scale = D_800AA830 * D_800DCA24;
        linked.field16 = 4;
        linked.field17 = 4;
        linked.field18 = 1;
        linked.field19 = 0;
        linkedOwner.owner = owner;
        linkedOwner.identity = owner[0x3B];
        created = (u8 *)func_15134908(&linked, 8, priority, context);
        if (created != NULL) {
            memcpy(created + 0x40, &linkedOwner, sizeof(linkedOwner));
        }
    }
    trailState.minimum = -16384.0f;
    trailState.maximum = -16384.0f;
    trailState.first = 0.0f;
    trailState.second = 0.0f;
    trail.capacity = 40;
    trail.position.x = *(f32 *)(owner + 0x14);
    trail.position.y = *(f32 *)(owner + 0x18);
    trail.position.z = *(f32 *)(owner + 0x1C);
    trail.lifetime = 300;
    trail.mode = 6;
    trail.flags = 12;
    trailState.owner = owner;
    trailState.identity = owner[0x3B];
    trailState.position = trail.position;
    positionZ = (f32 *)(owner + 0x1C);
    positionY = (f32 *)(owner + 0x18);
    positionX = (f32 *)(owner + 0x14);
    created = func_15147A80(&trail, 40, 20, 10, 10, 10, 0, 0, NULL, priority, context);
    if (created != NULL) {
        memcpy(*(u8 **)(created + 0x98), &trailState, sizeof(trailState));
    }
    childOwner.owner = owner;
    childOwner.identity = owner[0x3B];
    childHeader.unk0 = 2;
    childHeader.unk1 = 14;
    childHeader.unk2 = 300;
    childHeader.unk4 = 31;
    created = (u8 *)func_15163414(&childHeader, positionX, positionY, positionZ,
        0, 0, 40, 255, 255, 255, 255, 0, 8, priority, context);
    if (created != NULL) {
        memcpy(created + 0x28, &childOwner, sizeof(childOwner));
    }
}


s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, vertex *);
s32 func_151A26EC(vertex *, vertex *, vertex *, f32, f32, f32, s16, u8, s16, s16,
                  s16, s8, u8, u8, u8, u8, s32);
extern f32 D_800AA834, D_800AA838, D_800AA83C, D_800AA840, D_800AA844;
extern f32 D_800BE9A8;

/* Emit a random radial vector adjusted by the supplied motion delta. */
s32 func_151BC370(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u8 *state) {
    vertex position;
    vertex direction;
    vertex zeroVelocity;
    f32 velocityScale;
    f32 secondNoise;
    u32 second;
    u32 first;
    f32 firstNoise;

    position.x = x;
    position.y = y;
    position.z = z;
    first = (u32)func_150ADA20();
    second = (u32)func_150ADA20();
    func_15143794((s16)(first & 255U), (s16)((s32)(second % 65U) - 32),
        (func_150ADA68() * 1680.0f) * D_800AA834, &direction);
    velocityScale = (func_150ADA68() * 202.0f + 208.0f) * D_800AA838;
    zeroVelocity.x = 0.0f;
    zeroVelocity.y = 0.0f;
    zeroVelocity.z = 0.0f;
    direction.x += (-dx * D_800BE9A8) * velocityScale;
    direction.y += (-dy * D_800BE9A8) * velocityScale;
    direction.z += (-dz * D_800BE9A8) * velocityScale;
    firstNoise = func_150ADA68();
    secondNoise = func_150ADA68();
    first = (u32)func_150ADA20();
    second = (u32)func_150ADA20();
    return func_151A26EC(&position, &zeroVelocity, &direction, 1.0f,
        (firstNoise * D_800AA83C + D_800AA840) * D_800AA844,
        secondNoise * 124.0f + 202.0f,
        (first & 15U) + 20U, second % 201U + 55U,
        15, 15, 0, -1, 203, 0, 0, state[0xC], state[1]);
}


s32 func_151BC580(u8 *arg0) {
    s32 *temp_v0 = *(s32 **) (arg0 + 0x40);

    if (*temp_v0 == 0) {
        return 0;
    }
    return 1;
}

/* Handle release notifications and update the inline descriptor pair. */
void func_151BC5A4(struct102 *object, s32 eventAddress, u8 command) {
    u8 *owner = (u8 *)object;
    u8 *state = owner + 0x40;
    s32 first = *(s32 *)state;
    u8 *event = (u8 *)eventAddress;
    s32 code = command;

    if (command == 0) {
        if (first == *(s32 *)event || event[4] == owner[0x44]) {
            func_1516972C(object);
        }
    } else if (code == 0x2D) {
        if (*(s32 *)event == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)event;
            state[4] = event[8];
        }
    }
}

typedef struct { f32 first, second, third; } RingValues151BC64C;
typedef struct { RingValues151BC64C values; s16 timer; u8 fade, retained0F; u32 retained10; } RingEntry151BC64C;
typedef struct {
    u8 retained00[0x1E]; u16 flags;
    u8 retained20[5]; u8 capacity; u8 retained26[6];
    s8 count, current, end; u8 retained2F[0x25];
    RingValues151BC64C output; u8 retained60[0x34]; RingEntry151BC64C *entries;
} RingOwner151BC64C;

/* Age ring entries, discard expired entries, and publish the current values. */
s32 func_151BC64C(RingOwner151BC64C *owner) {
    RingEntry151BC64C *entries = owner->entries;
    s32 count = owner->count;
    s32 index, current;
    RingEntry151BC64C *entry;
    s32 timer, shade;
    if (count < 2 && (owner->flags & 8)) return 0;
    index = owner->end;
    current = owner->current;
    while (index != current) {
        index--;
        if (index < 0) index = owner->capacity - 1;
        entry = &entries[index];
        entry->timer = (s16)((u32)(s32)entry->timer - (u32)D_800BE9E4);
        timer = entry->timer;
        if (timer < 0) {
            while (index != current) {
                owner->current = current + 1;
                current = owner->current;
                if (current == owner->capacity) {
                    owner->current = 0;
                    current = owner->current;
                }
                owner->count = owner->count - 1;
            }
        } else if (timer < 10) {
            shade = timer * 25;
            if (shade < entry->fade) entry->fade = shade;
        }
        current = owner->current;
    }
    if (owner->count > 0) {
        owner->output = entries[current].values;
    } else {
        owner->output.first = 0.0f;
        owner->output.second = 0.0f;
        owner->output.third = 0.0f;
    }
    return 1;
}

typedef struct {
    u8 *owner;
    u8 identity, pad05[3];
    EffectPosition151BC104 previous;
    f32 pending, age, distance, phase;
} TrailState151BC794;

typedef struct {
    EffectPosition151BC104 position;
    s16 timer;
    u8 fade, pad0F;
    f32 phase;
} TrailEntry151BC794;

extern f32 D_800AA848, D_800AA84C, D_800BE9A4;
f32 func_15143E64(f32 *);

/* Sample the owner's motion into the trail ring. The aging pass drains an orphaned trail. */
s32 func_151BC794(u8 *actor) {
    TrailState151BC794 *state;
    TrailEntry151BC794 *entries;
    /* The owner is no longer needed when we begin writing ring entries. */
    union { u8 *owner; TrailEntry151BC794 *entry; } cursor;
    EffectPosition151BC104 delta, step;
    f32 distance;
    EffectPosition151BC104 position;
    f32 age, phase, ageStep, phaseStep, reciprocal;
    volatile f32 pending;

    state = *(TrailState151BC794 **)(actor + 0x98);
    entries = *(TrailEntry151BC794 **)(actor + 0x94);
    cursor.owner = state->owner;
    if (*(s32 *)cursor.owner == 0 || state->identity != cursor.owner[0x3B]) {
        *(u16 *)(actor + 0x1E) |= 8;
        return 1;
    }
    *(f32 *)(actor + 0x10) = *(f32 *)(cursor.owner + 0x14);
    *(f32 *)(actor + 0x14) = *(f32 *)(cursor.owner + 0x18);
    *(f32 *)(actor + 0x18) = *(f32 *)(cursor.owner + 0x1C);
    delta.x = *(f32 *)(actor + 0x10) - state->previous.x;
    delta.y = *(f32 *)(actor + 0x14) - state->previous.y;
    delta.z = *(f32 *)(actor + 0x18) - state->previous.z;
    distance = func_15143E64(&delta.x);
    state->pending += distance * D_800AA848 * D_800BE9A4;
    state->distance += distance * D_800AA84C;
    if ((pending = state->pending) > 1.0f) {
        reciprocal = 1.0f / pending;
        age = state->age + D_800BE9A4;
        position = state->previous;
        distance = state->phase;
        phase = distance;
        distance = state->distance - distance;
        ageStep = -(age * reciprocal);
        step.x = delta.x * reciprocal;
        step.y = delta.y * reciprocal;
        step.z = delta.z * reciprocal;
        phaseStep = distance * reciprocal;
        do {
            cursor.entry = &entries[*(s8 *)(actor + 0x2E)];
            cursor.entry->position = position;
            cursor.entry->timer = 12;
            cursor.entry->fade = 100;
            cursor.entry->phase = phase;
            while (cursor.entry->phase > 16384.0f) cursor.entry->phase -= 32768.0f;
            ++*(s8 *)(actor + 0x2E);
            if (actor[0x25] == *(s8 *)(actor + 0x2E)) actor[0x2E] = 0;
            ++*(s8 *)(actor + 0x2C);
            if (*(s8 *)(actor + 0x2D) == *(s8 *)(actor + 0x2E)) {
                ++*(s8 *)(actor + 0x2D);
                if (actor[0x25] == *(s8 *)(actor + 0x2D)) actor[0x2D] = 0;
                --*(s8 *)(actor + 0x2C);
            }
            phase += phaseStep;
            position.x += step.x;
            position.y += step.y;
            position.z += step.z;
            age += ageStep;
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
        state->previous = position;
        state->phase = phase;
        state->age = age;
    }
    return 1;
}

typedef struct {
    ImpactVector position;
    u8 unused[2];
    u8 alpha;
    u8 pad;
    f32 tex;
} TrailSample1E73B0;
extern u8 D_80090CD4[];
extern u32 D_800A4AC8[], D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
f32 sqrtf(f32);

/* Advance the byte cursor by one SDK packet. Each GBI macro below
 * evaluates its packet expression once. */
#define NEXT_TRAIL_PACKET() (packet = (Gfx *)commands, commands += sizeof(Gfx), packet)

/* Render the sample ring as camera-facing pairs of trail vertices. */
u8 *func_151BCA90(u8 *actor, u8 *commands, s16 index) {
    Vtx *v;
    TrailSample1E73B0 *samples;
    f32 *eye;
    u8 dirty;
    ImpactVector current, previous, tangent, view, side;
    s32 i, last;
    f32 length;
    Gfx *packet;
    f32 tex, prevTex;
    s32 alpha, prevAlpha;

    if ((s8)actor[0x2C] >= 2) {
        func_151D5D60(actor + 0x84, index, (actor[0x25] << 5) + 160, &v, NULL);
        if (v) {
            samples = *(TrailSample1E73B0 **)(actor + 0x94);
            eye = func_15144B34(index);
            dirty = 1;
            commands = (u8 *)func_15142E24((Gfx *)commands, D_80090CD4, 0, 0, 0, 0, 31, 0, NULL, &dirty, 3);
            commands = (u8 *)func_15142C10((Gfx *)commands, 255, 255, 255, 255, &dirty);
            commands = (u8 *)func_1513F4E4((Gfx *)commands, 78, &dirty);
            commands = (u8 *)func_15142B7C((Gfx *)commands, 0x200005, 0x1F0600);
            commands = (u8 *)func_15142FBC((Gfx *)commands, (D_800D2C9C | 0x80000) | 0x2CA0, D_800A4AC8[6] | D_800A4AC8[7], &dirty);

            /* A live head starts at the actor. Otherwise use the newest saved sample. */
            if (*(u16 *)(actor + 0x1E) & 2) {
                i = (s8)actor[0x2E] - 1;
                if (i < 0) i = actor[0x25] - 1;
                previous = *(ImpactVector *)(actor + 0x10);
                prevTex = 0.0f;
                prevAlpha = 128;
            } else {
                last = (s8)actor[0x2E] - 1;
                if (last < 0) last = actor[0x25] - 1;
                i = last - 1;
                if (i < 0) i = actor[0x25] - 1;
                previous = samples[last].position;
                prevAlpha = samples[last].alpha;
                prevTex = samples[last].tex;
            }
            current = samples[i].position;
            alpha = samples[i].alpha;
            tex = samples[i].tex;
            tangent.x = previous.x - current.x;
            tangent.y = previous.y - current.y;
            tangent.z = previous.z - current.z;
            view.x = previous.x - eye[0];
            view.y = previous.y - eye[1];
            view.z = previous.z - eye[2];
            side.x = tangent.y * view.z - view.y * tangent.z;
            side.y = tangent.z * view.x - view.z * tangent.x;
            side.z = tangent.x * view.y - view.x * tangent.y;
            length = side.x * side.x + side.y * side.y + side.z * side.z;
            if (length == 0.0f) {
                side.z = side.y = side.x = 0.0f;
            } else {
                length = 35.0f / sqrtf(length);
                side.x *= length;
                side.y *= length;
                side.z *= length;
            }

            v->v.ob[0] = (s16)(s32)(previous.x + side.x);
            v->v.ob[1] = (s16)(s32)(previous.y + side.y);
            v->v.ob[2] = (s16)(s32)(previous.z + side.z);
            v->v.tc[0] = (s16)(s32)prevTex;
            v->v.tc[1] = 0;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = prevAlpha;
            v->v.flag = 0;
            v++;
            v->v.ob[0] = (s16)(s32)(previous.x - side.x);
            v->v.ob[1] = (s16)(s32)(previous.y - side.y);
            v->v.ob[2] = (s16)(s32)(previous.z - side.z);
            v->v.tc[0] = (s16)(s32)prevTex;
            v->v.tc[1] = 2047;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = prevAlpha;
            v->v.flag = 0;
            v++;

            /* Reuse the preceding pair for the next two triangles. */
            do {
                tangent.x = previous.x - current.x;
                tangent.y = previous.y - current.y;
                tangent.z = previous.z - current.z;
                view.x = current.x - eye[0];
                view.y = current.y - eye[1];
                view.z = current.z - eye[2];
                side.x = tangent.y * view.z - view.y * tangent.z;
                side.y = tangent.z * view.x - view.z * tangent.x;
                side.z = tangent.x * view.y - view.x * tangent.y;
                length = side.x * side.x + side.y * side.y + side.z * side.z;
                if (length == 0.0f) {
                    side.z = side.y = side.x = 0.0f;
                } else {
                    length = 35.0f / sqrtf(length);
                    side.x *= length;
                    side.y *= length;
                    side.z *= length;
                }
                v->v.ob[0] = (s16)(s32)(current.x + side.x);
                v->v.ob[1] = (s16)(s32)(current.y + side.y);
                v->v.ob[2] = (s16)(s32)(current.z + side.z);
                v->v.tc[0] = (s16)(s32)tex;
                v->v.tc[1] = 0;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = alpha;
                v->v.flag = 0;
                v++;
                v->v.ob[0] = (s16)(s32)(current.x - side.x);
                v->v.ob[1] = (s16)(s32)(current.y - side.y);
                v->v.ob[2] = (s16)(s32)(current.z - side.z);
                v->v.tc[0] = (s16)(s32)tex;
                v->v.tc[1] = 2047;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = alpha;
                v->v.flag = 0;
                v++;
                gSPVertex(NEXT_TRAIL_PACKET(), v - 4, 4, 0);
                gSP1Triangle(NEXT_TRAIL_PACKET(), 0, 1, 2, 0);
                gSP1Triangle(NEXT_TRAIL_PACKET(), 1, 3, 2, 0);
                last = i;
                if (--i < 0) i = actor[0x25] - 1;
                if (last != (s8)actor[0x2D]) {
                    previous = current;
                    current = samples[i].position;
                    alpha = samples[i].alpha;
                    tex = samples[i].tex;
                }
            } while (last != (s8)actor[0x2D]);
        }
    }
    return commands;
}
#undef NEXT_TRAIL_PACKET

void func_151BD21C(u8 *record, u8 *event, u8 command) {
    u8 *target = *(u8 **)(record + 0x98);
    s32 owner = *(s32 *)target;
    s32 eventOwner;

    if (command == 0) {
        if (owner != *(s32 *)event && target[4] != event[4]) {
            goto releaseDone;
        }
        record[0x30] = 0;
        *(u16 *)(record + 0x1E) |= 8;
    releaseDone:
        return;
    } else if (command == 0x2D) {
        eventOwner = *(s32 *)event;
        if (eventOwner == *(s32 *)target) {
            *(s32 *)target = *(s32 *)(event + 4);
            target[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)target) {
            *(s32 *)target = eventOwner;
            target[4] = event[8];
        }
    }
}

s32 func_151BD2BC(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x28);

    if (*(s32 *) temp_v0 == 0) {
        return 0;
    }
    if (*(arg0 + 0x2C) != *(temp_v0 + 0x3B)) {
        return 0;
    }
    return 1;
}

typedef struct {
    u8 ownerTag;
    u8 padding1[3];
    u8 *owner;
    u8 enabled;
    u8 padding9[3];
    f32 parameters[6];
    u8 kind;
    u8 padding25;
    s16 field26;
    s16 field28;
    s16 field2A;
    u8 padding2C[2];
    u8 field2E;
    u8 field2F;
    s8 field30;
    u8 padding31[3];
    f32 coefficient;
    u8 field38;
    s8 field39;
    u8 padding3A[2];
} MirroredEffectPacket;
extern f32 D_800AA850;
void *func_15134DAC(MirroredEffectPacket *, s32);

/* Submit both sides using the packet fields left live by the first submission. */
void func_151BD2F8(u8 *owner, s32 unused1, s32 unused2) {
    MirroredEffectPacket packet;
    u16 zero[1];
    u8 *result;

    if (owner != 0) {
        packet.ownerTag = owner[0x3B];
        packet.owner = owner;
        packet.enabled = 1;
        packet.parameters[0] = 31.0f;
        packet.parameters[1] = -34.0f;
        packet.parameters[2] = -117.0f;
        packet.parameters[3] = 35.0f;
        packet.parameters[4] = -24.0f;
        packet.parameters[5] = -182.0f;
        packet.kind = 0;
        packet.field26 = 50;
        packet.field28 = 100;
        packet.field2A = 300;
        packet.field2E = 4;
        packet.field2F = 4;
        packet.field30 = 3;
        packet.field38 = 5;
        packet.field39 = -1;
        packet.coefficient = D_800AA850;
        zero[0] = 0;
        result = func_15134DAC(&packet, 2);
        if (result != 0) {
            memcpy(result + 0x80, zero, 2);
        }
        packet.parameters[0] = -packet.parameters[0];
        packet.parameters[3] = -packet.parameters[3];
        result = func_15134DAC(&packet, 2);
        if (result != 0) {
            memcpy(result + 0x80, zero, 2);
        }
    }
}

s32 func_151BD42C(u8 *arg0) {
    *(s16 *)(arg0 + 0x80) = 0;
    return 1;
}

typedef struct { u8 id, kind, pad02[10], slot, pad0D[15]; u8 *owner; u8 pad20[84]; f32 speed; } Segment151BD43C;
typedef struct {
    u32 mode, extra;
    s16 type, lifetime;
    u32 field0C, field10;
    u8 start[4], end[4], opacity, preset;
    s16 width, height, speed;
    f32 fall, sizeX, sizeY;
    EffectPosition151BC104 offset, origin, velocity;
    f32 angle;
    u32 flags, pad5C;
    u8 first, second, action;
    s8 x, y;
    u8 count, pad66[10];
} TrailParticle151BD43C;

extern f32 D_800AA854, D_800AA858, D_800AA85C;
void *func_15130374(void *, u8, s32, u8, s32);

/* Emit a particle along the segment, retaining the owner and its identity. */
void func_151BD43C(f32 *start, f32 *end, f32 *startStep, f32 *endStep,
                   f32 fraction, Segment151BD43C *effect) {
    TrailParticle151BD43C p;
    f32 payload;
    u32 pad40;
    OwnerIdentity151BC104 link;
    u8 *created;
    u8 *parent;
    s32 flag;

    parent = effect->owner;
    if ((parent[0x74] & 15) == 15) return;
    p.preset = 41;
    p.type = 0xE03;
    p.mode = 0x200005;
    p.extra = 0;
    p.field0C = 0;
    p.field10 = 0;
    p.angle = (func_150ADA68() * 251.0f + 44.0f) * D_800AA854;
    p.width = 20;
    p.height = 12;
    flag = ((u32)func_150ADA20() & 1) ? 0x40 : 0;
    /* Keep the six independent mode bits visible to IDO. */
    p.flags = (((u32)func_150ADA20() & 1) ? 0x80 : 0) | 7 | flag |
        0x200 | 0x400 | 0x800 | 0x1000 | 0x4000 | 0x8000;
    payload = D_800AA858;
    p.first = 3;
    p.second = 3;
    p.x = -1;
    p.y = -1;
    p.count = 7;
    p.speed = 34;
    p.start[0] = 221;
    p.start[1] = 211;
    p.start[2] = 205;
    p.start[3] = 255;
    p.end[0] = 87;
    p.end[1] = 85;
    p.end[2] = 90;
    p.fall = D_800AA85C;
    p.end[3] = (u32)func_150ADA20() % 156 + 100;
    p.opacity = 255;
    p.lifetime = (u32)func_150ADA20() % 18 + 25;
    p.sizeX = p.sizeY = func_150ADA68() * 53.0f + 49.0f;
    p.velocity.x = (end[0] - start[0]) * effect->speed;
    p.velocity.y = (end[1] - start[1]) * effect->speed;
    p.velocity.z = (end[2] - start[2]) * effect->speed;
    p.offset.x = start[0] - *(f32 *)(effect->owner + 0x14);
    p.offset.y = start[1] - *(f32 *)(effect->owner + 0x18);
    p.offset.z = start[2] - *(f32 *)(effect->owner + 0x1C);
    p.offset.x += p.velocity.x * fraction;
    p.offset.y += p.velocity.y * fraction;
    p.offset.z += p.velocity.z * fraction;
    link.owner = effect->owner;
    link.identity = (effect->owner)[0x3B];
    p.action = 19;
    p.origin.x = *(f32 *)(effect->owner + 0x14);
    p.origin.y = *(f32 *)(effect->owner + 0x18);
    p.origin.z = *(f32 *)(effect->owner + 0x1C);
    created = func_15130374(&p, 1, 16, effect->slot, effect->kind);
    if (created != NULL) {
        memcpy(created + 0xA8, &payload, 4);
        memcpy(created + 0xB0, &link, 8);
    }
}

f32 func_151BD750(u8 *arg0) {
    s16 temp_v0 = *(s16 *)(arg0 + 0x80);
    f32 result = (f32) temp_v0 * 2.0f * D_800AA860 + D_800AA864;

    *(s16 *)(arg0 + 0x80) = temp_v0 + D_800BE9E4;
    return result;
}

s32 func_151BD79C(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0xB0);

    if (*(s32 *) temp_v0 != 0 && *(u8 *)(temp_v0 + 4) != 0xFF) {
        *(f32 *)(arg0 + 0x4C) = *(f32 *)(temp_v0 + 0x14);
        *(f32 *)(arg0 + 0x50) = *(f32 *)(temp_v0 + 0x18);
        *(f32 *)(arg0 + 0x54) = *(f32 *)(temp_v0 + 0x1C);
    }
    return func_1513170C(arg0);
}

s32 func_151BD7F4(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151494E0((s32)&temp, 0x3B);
}

typedef struct {
    u8 *owner;
    u8 identity;
    u8 *first[2], *second[2];
} PairedCreation;

typedef struct {
    u8 mode, kind;
    u16 flags;
    s16 life, pad;
    s32 event, extra;
    u8 color[4];
    f32 width, height;
    struct17 start, end;
    f32 axes[3];
    u32 optionsMask;
    u8 parameters[4];
    s32 options;
    u8 tail[12];
} AttachmentDescriptorD828;

typedef struct {
    u8 *owner;
    u8 identity, index, pad06[2];
    f32 baseX, baseY, rangeX, rangeY;
    f32 targetX, targetY, alternateRangeY;
    f32 timerX, timerY;
    f32 alphaBase, alphaRange, alphaTarget, alphaTimer, alpha;
    f32 width, height, targetWidth, targetHeight;
    u8 *record;
    f32 scale;
    u8 flags;
} BoundQuad1E73B0;

typedef struct {
    s16 timer, pad;
    f32 scale;
    u8 *record;
    u8 index, padD[3];
    u8 *owner;
    u8 identity, pad15[3];
} SecondaryStateD828;

typedef struct {
    f32 values[9];
    s32 colors[8];
    s32 flags;
    f32 rate;
    s16 limits[4];
    s8 bytes[8];
    /* The 120-byte copy includes the first 28 bytes of this descriptor. */
    AttachmentDescriptorD828 first;
} AttachmentSettingsD828;

extern struct17 D_800A5480;
extern u8 D_800A4AA0[];
u8 *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
extern const f32 D_800AA868, D_800AA86C, D_800AA870, D_800AA874, D_800AA878;
extern const f32 D_800AA87C, D_800AA880, D_800AA884, D_800AA888, D_800AA88C;
extern const f32 D_800AA890, D_800AA894, D_800AA898;

/* Slot 64 follows two pairs of attachments until the owner identity changes. */
void func_151BD828(u8 *owner, u8 channel, s32 context) {
    struct {
        PairedCreation init;
        u8 *record;
    } creation;
    PairedCreation *payload;
    BoundQuad1E73B0 primary;
    AttachmentSettingsD828 settings;
    AttachmentDescriptorD828 second;
    SecondaryStateD828 secondary;

    creation.init.owner = owner;
    creation.init.identity = ((struct127 *)owner)->unique_id;
    creation.init.first[0] = creation.init.first[1] = creation.init.second[0] = creation.init.second[1] = NULL;
    creation.record = func_15149130(300, -1, 64, -1, 0, 51, 24, channel, context);
    if (creation.record != NULL) {
        payload = (PairedCreation *)((u8 *)creation.record + 0x28);
        memcpy(payload, &creation.init, 24);
        settings.first.width = 0.0f;
        settings.first.height = 0.0f;
        primary.flags = 0;
        primary.scale = (((struct127 *)owner)->xz_scale + ((struct127 *)owner)->y_scale) * 0.5f;
        primary.owner = owner;
        primary.identity = ((struct127 *)owner)->unique_id;
        primary.baseX = D_800AA868;
        primary.rangeX = D_800AA86C;
        primary.targetX = D_800AA870;
        primary.baseY = D_800AA874;
        primary.rangeY = D_800AA878;
        primary.alternateRangeY = D_800AA87C;
        primary.targetY = D_800AA880;
        primary.timerX = 0.0f;
        primary.timerY = 0.0f;
        primary.alphaBase = 160.0f;
        primary.alphaRange = 95.0f;
        primary.alphaTarget = D_800AA884;
        primary.alphaTimer = 0.0f;
        primary.alpha = 0.0f;
        primary.targetWidth = 1.0f;
        primary.width = 1.0f;
        primary.targetHeight = 1.0f;
        primary.height = 1.0f;
        primary.record = creation.record;
        settings.first.mode = 95;
        settings.first.kind = 8;
        settings.first.flags = 0x2203;
        settings.first.life = 300;
        settings.first.event = 0;
        settings.first.extra = 0;
        settings.first.color[0] = 255;
        settings.first.color[1] = 255;
        settings.first.color[2] = 255;
        settings.first.color[3] = 255;
        settings.first.start = D_800A5480;
        settings.first.end = D_800A5480;
        settings.first.axes[0] = 1.0f;
        settings.first.axes[1] = 1.0f;
        settings.first.axes[2] = 1.0f;
        settings.first.optionsMask = 0x40EC0000;
        settings.first.parameters[0] = 0;
        settings.first.parameters[1] = 255;
        settings.first.parameters[2] = 0;
        settings.first.parameters[3] = 7;
        settings.first.options = 0;
        for (primary.index = 0; primary.index < 2; primary.index++) {
            payload->first[primary.index] = func_1513D2F0(&settings.first, (s32)D_800A4AA0, 0, 37, 0, 29,
                ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0, 92, channel, context);
            if (payload->first[primary.index] != NULL) {
                memcpy(payload->first[primary.index] + 0x110, &primary, 92);
            }
        }

        secondary.timer = 0;
        secondary.scale = 1.0f;
        secondary.record = creation.record;
        secondary.owner = owner;
        secondary.identity = ((struct127 *)owner)->unique_id;
        settings.values[0] = D_800AA888;
        settings.values[1] = D_800AA888;
        settings.values[2] = D_800AA88C;
        settings.values[3] = D_800AA88C;
        settings.values[4] = D_800AA890;
        settings.values[5] = D_800AA890;
        settings.values[6] = 1.0f;
        settings.values[7] = D_800AA894;
        settings.values[8] = D_800AA898;
        settings.colors[0] = -1;
        settings.colors[4] = -1;
        settings.colors[1] = -1;
        settings.colors[5] = -1;
        settings.colors[2] = -1;
        settings.colors[6] = -1;
        settings.colors[3] = -1;
        settings.colors[7] = -1;
        settings.flags = 0;
        settings.rate = 1.0f;
        settings.limits[0] = 0;
        settings.limits[1] = 0;
        settings.limits[2] = 0;
        settings.limits[3] = 0;
        settings.bytes[0] = 0;
        settings.bytes[1] = 0;
        settings.bytes[2] = 0;
        settings.bytes[3] = 0;
        settings.bytes[4] = 15;
        settings.bytes[5] = -1;
        second.mode = 96;
        second.kind = 3;
        second.flags = 0x2203;
        second.life = 300;
        second.event = 0;
        second.extra = 0;
        second.color[0] = 255;
        second.color[1] = 255;
        second.color[2] = 255;
        second.color[3] = 255;
        second.width = 100.0f;
        second.height = 100.0f;
        second.start = D_800A5480;
        second.end = D_800A5480;
        second.axes[0] = 1.0f;
        second.axes[1] = 1.0f;
        second.axes[2] = 1.0f;
        second.optionsMask = 0xCD2002;
        second.parameters[0] = 255;
        second.parameters[1] = 255;
        second.parameters[2] = 0;
        second.parameters[3] = 7;
        second.options = 0;
        second.tail[0] = 255;
        for (secondary.index = 0; secondary.index < 2; secondary.index++) {
            payload->second[secondary.index] = func_151407D0(&settings, 120,
                (u8 *)&second, 0, 42, 0, 0, -1, channel, context);
            if (payload->second[secondary.index] != NULL) {
                memcpy((u8 *)payload->second[secondary.index] + 0x170, &secondary, 24);
            }
        }
    }
}

typedef struct {
    u8 reserved00[0x34];
    struct17 start, end;
    u8 reserved4C[0xC];
    u32 flags;
} PairedEffect;

typedef struct {
    u8 reserved00[0x48];
    f32 size, length;
    u8 reserved50[8];
    u8 flags;
} PairedPrimary;

typedef struct {
    u32 reserved00;
    f32 scale;
} PairedSecondary;

typedef struct {
    MaskEffectOwner1E73B0 *owner;
    u8 identity;
    PairedEffect *primary[2], *secondary[2];
} PairedAttachments;

extern struct17 D_800AA778, D_800AA784, D_800AA790, D_800AA79C;
extern u16 **D_800BE728;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);

/* Callback 64 tracks both attachment pairs. Expire the record if its owner slot was reused. */
void func_151BDD8C(struct260 *record) {
    PairedEffect *effect;
    MaskEffectOwner1E73B0 *owner;
    struct17 starts[2], ends[2];
    u8 *matrix;
    struct17 *inputs[4], *outputs[4];
    u8 i, j, k;
    PairedSecondary *secondary;
    s32 index;
    PairedAttachments *pair;

    pair = (PairedAttachments *)((u8 *)record + 0x28);
    owner = pair->owner;
    if (!owner->active || owner->identity != pair->identity) {
        record->unkE = -1;
        return;
    }
    if (owner->matrices && (owner->state & 15) != 15) {
        inputs[0] = &D_800AA778;
        inputs[1] = &D_800AA784;
        inputs[2] = &D_800AA790;
        inputs[3] = &D_800AA79C;
        outputs[0] = &starts[0];
        outputs[1] = &starts[1];
        outputs[2] = &ends[0];
        outputs[3] = &ends[1];
        matrix = owner->matrices + 0x40;
        func_15145EA4(inputs, outputs, matrix, 4);
        for (i = 0; i < 2; i++) {
            if (pair->primary[i]) {
                PairedPrimary *active;
                effect = pair->primary[i];
                active = (PairedPrimary *)((u8 *)effect + 0x110);
                active->flags |= 1;
                effect->start = starts[i];
                effect->end = ends[i];
            }
            if (pair->secondary[i]) {
                PairedEffect *child = pair->secondary[i];
                child->flags |= 2;
                child->flags &= ~4;
                child->start = starts[i];
                child->end = ends[i];
            }
        }
    } else {
        for (j = 0; j < 2; j++) {
            if (pair->primary[j]) {
                PairedPrimary *inactive = (PairedPrimary *)((u8 *)pair->primary[j] + 0x110);
                inactive->flags &= ~1;
            }
            if (pair->secondary[j]) {
                pair->secondary[j]->flags &= ~2;
            }
        }
    }
    index = owner - D_800CC2D0;
    if (index < 4) {
        for (k = 0; k < 2; k++) {
            if (pair->primary[k]) {
                PairedPrimary *primary = (PairedPrimary *)((u8 *)pair->primary[k] + 0x110);
                if (*D_800BE728[(u8)index] & 0x8000) {
                    primary->size = 6.0f;
                    primary->length = 21.0f;
                } else {
                    primary->size = 3.0f;
                    primary->length = 8.0f;
                }
            }
            if (pair->secondary[k]) {
                secondary = (PairedSecondary *)((u8 *)pair->secondary[k] + 0x170);
                if (*D_800BE728[(u8)index] & 0x8000) {
                    secondary->scale = 1.5f;
                } else {
                    secondary->scale = 1.0f;
                }
            }
        }
    }
}

typedef struct {
    s32 value;
    u8 tag;
} EffectBinding1E73B0;

void func_15169850(s32, u8, s32, s32, s32);

/* Command 0x3B releases an effect when either part of its binding matches. */
void func_151BE0AC(struct260 *effect, s32 source, u8 command) {
    EffectBinding1E73B0 *binding = (EffectBinding1E73B0 *)((u8 *)effect + 0x28);

    if (command == 0x3B) {
        u8 *incoming = (u8 *)source;
        if (binding->value == *(s32 *)source ||
            binding->tag == incoming[4]) {
            func_1516972C((struct102 *)effect);
        }
    } else {
        func_15169850(source, command, (s32)binding, (s32)&binding->tag, (s32)effect);
    }
}

typedef struct {
    u8 reserved[0x08];
    struct102 *objects[4];
} LinkedObjects151BE138;

/* Release each linked object before the owner is removed. */
void func_151BE138(u8 *owner) {
    LinkedObjects151BE138 *links = (LinkedObjects151BE138 *)(owner + 0x28);

    if (links->objects[0] != NULL) {
        func_1516972C(links->objects[0]);
    }
    if (links->objects[1] != NULL) {
        func_1516972C(links->objects[1]);
    }
    if (links->objects[2] != NULL) {
        func_1516972C(links->objects[2]);
    }
    if (links->objects[3] != NULL) {
        func_1516972C(links->objects[3]);
    }
}

s32 func_151BE1B8(s32 arg0) {
    func_151BE138((u8 *)arg0);
    func_1514933C(arg0);
}

s32 func_151BE1E4(s32 arg0) {
    func_151BE138((u8 *)arg0);
    func_15149368(arg0);
}

extern f32 D_800AA89C, D_800AA8A0, D_800AA8A8;

/* Refresh the two axes and opacity independently, then ease toward the
 * dimensions supplied by the paired effect. */
s32 func_151BE210(u8 *effect) {
    BoundQuad1E73B0 *quad = (BoundQuad1E73B0 *)(effect + 0x110);

    quad->timerX -= D_800BE9A4;
    if (quad->timerX < 0.0f) {
        quad->timerX = func_150ADA68() * 4.0f;
        quad->targetX = func_150ADA68() * quad->rangeX + quad->baseX;
    }
    *(f32 *)(effect + 0x2C) += (quad->targetX - *(f32 *)(effect + 0x2C)) * D_800AA89C;
    quad->timerY -= D_800BE9A4;
    if (quad->timerY < 0.0f) {
        quad->timerY = func_150ADA68() * 9.0f;
        if (func_150ADA20() & 1) {
            quad->targetY = func_150ADA68() * quad->rangeY + quad->baseY;
        } else {
            quad->targetY = func_150ADA68() * quad->alternateRangeY + quad->baseY;
        }
    }
    *(f32 *)(effect + 0x30) += (quad->targetY - *(f32 *)(effect + 0x30)) * D_800AA8A0;
    quad->alphaTimer -= D_800BE9A4;
    if (quad->alphaTimer < 0.0f) {
        quad->alphaTimer = func_150ADA68() * 10.0f;
        quad->alphaTarget = func_150ADA68() * quad->alphaRange + quad->alphaBase;
    }
    quad->alpha += (quad->alphaTarget - quad->alpha) * D_800AA8A8;
    effect[0x5C] = (u32)quad->alpha;
    quad->width += (quad->targetWidth - quad->width) * 0.650000036f;
    quad->height += (quad->targetHeight - quad->height) * 0.650000036f;
    return 1;
}

Vtx *func_1513FAB4(u8 *, u8, f32 *, s16);
/* Discard stale bindings and only submit enabled quads. */
Vtx *func_151BE4B8(u8 *effect, s16 view) {
    BoundQuad1E73B0 *quad = (BoundQuad1E73B0 *)(effect + 0x110);
    u8 *owner = quad->owner;
    f32 size[2];

    if (quad->identity != owner[0x3B] || *(s32 *)owner == 0) {
        func_1516972C((struct102 *)effect);
        return NULL;
    }
    if (!(quad->flags & 1)) {
        return NULL;
    }
    size[0] = quad->width * quad->scale;
    size[1] = quad->height * quad->scale;
    return func_1513FAB4(effect, 0, size, view);
}

/* Exchange the bound owner and tag, or release a matching effect. */
void func_151BE558(u8 *effect, s32 source, u8 command) {
    EffectBinding1E73B0 *binding = (EffectBinding1E73B0 *)(effect + 0xB0);

    if (command == 0x2D) {
        s32 *pair = (s32 *)source;
        if (pair[0] == *(s32 *)binding) {
            *(s32 *)binding = ((s32 *)source)[1];
            binding->tag = ((u8 *)source)[9];
        } else if (((s32 *)source)[1] == *(s32 *)binding) {
            *(s32 *)binding = pair[0];
            binding->tag = ((u8 *)source)[8];
        }
    } else if (command == 0) {
        s32 first = *(s32 *)source;
        if (first == *(s32 *)binding || binding->tag == ((u8 *)source)[4]) {
            func_1516972C((struct102 *)effect);
        }
    }
}

void func_151BE604(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x110), (s32) (arg0 + 0x114), (s32) arg0);
}

void func_151BE644(u8 *arg0) {
    u8 *temp_v0 = arg0 + 0x110;

    if (*(s32 *)(arg0 + 0x160) != 0) {
        u8 *temp_v1 = *(u8 **)(temp_v0 + 0x50) + 0x28;
        *(s32 *)(temp_v1 + (*(u8 *)(temp_v0 + 5) * 4) + 8) = 0;
    }
}

s32 func_151BE674(s32 arg0) {
    func_151BE644(arg0);
    func_1513CA6C(arg0);
}

s32 func_151BE6A0(s32 arg0) {
    func_151BE644(arg0);
    func_1513CAA0(arg0);
}

typedef struct {
    u8 reserved00[0x48];
    f32 value;
    u8 reserved4C[0x14];
    s16 timer;
    u8 reserved62[2];
    f32 target;
} State151BE6CC;

typedef struct {
    u8 reserved00[0x18], entry, reserved19[0xF7];
    State151BE6CC state;
} Actor151BE6CC;

typedef struct { s32 values[4]; } Selectors1E73B0;
extern Selectors1E73B0 D_800AA7A8;
extern f32 D_800AA8AC;

/* Refresh the selector on expiry and approach the target each tick. */
s32 func_151BE6CC(u8 *record) {
    State151BE6CC *state;
    Selectors1E73B0 choices = D_800AA7A8;
    Actor151BE6CC *actor = (Actor151BE6CC *)record;

    actor->state.timer -= D_800BE9E4;
    if (actor->state.timer < 0) {
        actor->entry = choices.values[func_150ADA20() & 3];
        actor->state.timer = (func_150ADA20() & 7) + 3;
    }
    /* Preserve the separate payload base in the N64 address calculation. */
    state = (State151BE6CC *)((u32)actor - (u32)-0x110);
    state->value += (actor->state.target - state->value) * D_800AA8AC;
    return 1;
}

void func_151BE788(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x180), (s32) (arg0 + 0x184), (s32) arg0);
}

void func_151BE7C8(u8 *arg0) {
    u8 *temp_v0 = arg0 + 0x170;

    if (*(s32 *)(arg0 + 0x178) != 0) {
        u8 *temp_v1 = *(u8 **)(temp_v0 + 8) + 0x28;
        *(s32 *)(temp_v1 + (*(u8 *)(temp_v0 + 0xC) * 4) + 0x10) = 0;
    }
}

s32 func_151BE7F8(s32 arg0) {
    func_151BE7C8(arg0);
    func_151411A4(arg0);
}

s32 func_151BE824(s32 arg0) {
    func_151BE7C8(arg0);
    func_151411C4(arg0);
}

typedef struct { u8 entries[3]; } EffectKinds151BE850;
typedef struct {
    u8 flags, callback, kind, material;
    s8 field04;
    u8 retained05;
    s16 lifetime;
    s32 resource, field0C, zero10, flags14, flags18;
    s32 mode, width, alpha, count;
    u8 field2C, field2D, retained2E[2];
    u8 colors[8];
    u8 effectKind, retained39[3];
    s32 zero3C;
    u8 zero40, zero41, retained42[2];
    struct17 position;
    u8 *surface;
    u32 retained54;
} EffectResourceDescriptor151BE850;
typedef struct {
    f32 angle;
    struct17 launchPosition;
    u8 field10, retained11[3];
    EffectResourceDescriptor151BE850 descriptor;
} EffectConstruction151BE850;
extern EffectKinds151BE850 D_800AA8B0;
extern f32 D_800AA8DC;
extern u8 *D_800D2E4C;
extern s32 D_800BE9F0;
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void func_151436B4(f32, f32, f32, struct17 *);
s32 func_15157010(s32, s32, f32, s32, s32, s32, u8, s32);
void *func_151BEEE0(f32, struct17 *, s32, u8, u8, u8, s32, u8, s32);


/* Select the surface effect and preserve its overlapping construction payload. */
void *func_151BE850(struct17 *position, f32 angle, u8 field64, u8 flag, u8 mode, u8 unused5, u8 unused6) {
    u8 *created;
    u8 *surface;
    EffectConstruction151BE850 context;

    func_1510F800(0);
    surface = func_1510FD20((s32)position->unk0, (s32)position->unk8);
    if (mode >= 3) return NULL;
    if ((D_800D2E4C[0x19] & 4) || mode == 2) {
        EffectKinds151BE850 kinds = D_800AA8B0;
        struct17 offset;
        context.angle = angle;
        context.descriptor.zero3C = 0;
        context.descriptor.zero40 = 0;
        context.descriptor.zero41 = 0;
        context.descriptor.position = *position;
        context.field10 = field64;
        func_151436B4(angle * D_800AA8DC, 0.0f, 39.0f, &offset);
        context.launchPosition.unk0 = position->unk0 + offset.unk0;
        context.launchPosition.unk4 = (position->unk4 + offset.unk4) - 40.0f;
        context.launchPosition.unk8 = position->unk8 + offset.unk8;
        context.descriptor.effectKind = kinds.entries[mode];
        context.descriptor.flags = (flag ? 0x10 : 0) | 0xE;
        context.descriptor.callback = 1;
        context.descriptor.kind = D_800BE9F0 == 7 ? 6 : 2;
        context.descriptor.material = 0;
        context.descriptor.field04 = -1;
        context.descriptor.lifetime = 300;
        context.descriptor.resource = 162;
        context.descriptor.field0C = 8;
        context.descriptor.flags14 = 0x620405;
        context.descriptor.flags18 = 0x40200;
        context.descriptor.mode = 20;
        context.descriptor.width = 55;
        context.descriptor.alpha = 128;
        context.descriptor.count = 32;
        context.descriptor.field2D = 8;
        context.descriptor.colors[0] = 255;
        context.descriptor.colors[2] = 255;
        context.descriptor.zero10 = 0;
        context.descriptor.field2C = 0;
        context.descriptor.colors[1] = 255;
        context.descriptor.colors[3] = 255;
        context.descriptor.colors[4] = 255;
        context.descriptor.colors[5] = 255;
        context.descriptor.colors[6] = 255;
        context.descriptor.colors[7] = 255;
        context.descriptor.surface = surface;
        created = (u8 *)func_15157010((s32)&context.descriptor, 0, 1.0f, 3, 255, 24, 255, 1);
        if (created != NULL) memcpy(created + 0x120, &context, 24);
    } else {
        created = func_151BEEE0(angle, position, 3, 255, mode, flag, (s32)surface, 255, 1);
    }
    return created;
}

/* Rebuild the selected matrix, copy translation, and scale its rotation. */
s32 func_151BEB20(BufferedMatrixOwner1E73B0 *owner) {
    f32 scale;

    func_150A8050(owner->matrices[D_800BE9C0], 0.0f, owner->angle, 0.0f);
    scale = D_800AA8E0;
    owner->matrices[D_800BE9C0][3][0] = owner->x;
    owner->matrices[D_800BE9C0][3][1] = owner->y;
    owner->matrices[D_800BE9C0][3][2] = owner->z;
    owner->matrices[D_800BE9C0][0][0] *= scale;
    owner->matrices[D_800BE9C0][0][1] *= scale;
    owner->matrices[D_800BE9C0][0][2] *= scale;
    owner->matrices[D_800BE9C0][1][0] *= scale;
    owner->matrices[D_800BE9C0][1][1] *= scale;
    owner->matrices[D_800BE9C0][1][2] *= scale;
    owner->matrices[D_800BE9C0][2][0] *= scale;
    owner->matrices[D_800BE9C0][2][1] *= scale;
    owner->matrices[D_800BE9C0][2][2] *= scale;
    return 1;
}

s32 func_151BEC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    *arg4 = 1;
    return arg0;
}

typedef struct {
    f32 value;
    struct17 position;
    u8 tag;
} ResourceHitVolume151BECB8;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 field00, field01;
    u8 retained02[0xA];
    u8 field0C;
    u8 retained0D[3];
    u8 flags;
    u8 retained11[0x37];
    u8 mode;
    u8 retained49[0xB];
    struct17 position;
    s32 field60;
    u8 retained64[0x98];
    s32 fieldFC;
    u8 retained100[0x1B];
    u8 field11B;
    u8 retained11C[4];
    ResourceHitVolume151BECB8 volume;
} ResourceHitOwner151BECB8;
extern MaskEffectOwner1E73B0 D_800D1548[];
s32 func_151BEE94(u8 *);
void func_1515C1A0(struct127 *, struct17 *, f32 *, f32 *);
void func_15085710(s16, s16, s32);
u16 func_10010F30(s32, u16, u8, s16, u8);
void func_151BF340(u8, s32);
void func_151BF0C8(struct17 *);
void *func_151BEEE0(f32, struct17 *, s32, u8, u8, u8, s32, u8, s32);

/* Return zero after any actor hit, retaining all ordered hit effects. */
s32 func_151BECB8(u8 *object) {
    ResourceHitOwner151BECB8 *owner = (ResourceHitOwner151BECB8 *)object;
    MaskEffectOwner1E73B0 *actor;
    ResourceHitVolume151BECB8 *volume;
    struct17 *hitPosition;
    f32 radius;
    f32 height;
    struct17 position;
    f32 delta[3];
    s32 noHit = 1;
    s32 mode;
    struct17 *effectPosition;

    /* The volume address is fixed; its fields remain callback-live. */
    volume = &owner->volume;
    actor = D_800CC2D0;
    do {
        if (func_151BEE94((u8 *)actor)) {
            func_1515C1A0((struct127 *)actor, &position, &radius, &height);
            delta[0] = position.unk0 - volume->position.unk0;
            delta[1] = position.unk4 - volume->position.unk4;
            delta[2] = position.unk8 - volume->position.unk8;
            if (func_15143E64(delta) - radius < 43.0f) {
                hitPosition = &volume->position;
                effectPosition = &owner->position;
                noHit = 0;
                func_15085710(((u8 *)actor)[0x127], 3, volume->tag);
                func_10010F30(0x511, 32000, 64, 0, 0);
                func_151BF340(owner->field0C, owner->field01);
                func_151BF0C8(hitPosition);
                switch (owner->mode) {
                    case 1: mode = 1; break;
                    case 2: mode = 2; break;
                    case 0:
                    case 3: mode = 0; break;
                    default: mode = 0; break;
                }
                func_151BEEE0(volume->value, effectPosition, owner->fieldFC,
                    owner->field11B, mode, owner->flags & 0x10, owner->field60,
                    owner->field0C, owner->field01);
            }
        }
        actor++;
    } while (actor != D_800D1548);
    return noHit;
}

s32 func_151BEE94(u8 *arg0) {
    s32 temp_v0 = 0xFF;

    if (temp_v0 == *(arg0 + 0x127)) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (temp_v0 == *(arg0 + 4)) {
        return 0;
    }
    return 1;
}

typedef struct { u8 entries[3]; } ActorHitKinds151BEEE0;
typedef struct {
    f32 scaleX, scaleY, shape0, shape1;
    struct17 angle, scale, position;
    f32 field34, field38, field3C, field40, field44, field48, field4C;
    u32 flags;
    s16 lifetime, type;
    u8 resource, retained59[3];
    s32 value;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, retained69, field6A, retained6B;
    s32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 retained78;
} ActorHitDescriptor151BEEE0;
extern ActorHitKinds151BEEE0 D_8008FBC0;
extern f32 D_800AA8E4;
extern s32 D_800BE9F0;
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_15133760(u8 *, u8 *);

/* Create the selected actor-hit effect and initialize both matrix buffers. */
void *func_151BEEE0(f32 value, struct17 *position, s32 fieldFC, u8 field11B, u8 mode, u8 flag, s32 field60, u8 field0C, s32 field01) {
    u8 *created;
    ActorHitKinds151BEEE0 kinds = D_8008FBC0;
    ActorHitDescriptor151BEEE0 descriptor;
    u8 *matrix;
    s32 offset;

    if (mode >= 3) return NULL;
    descriptor.scaleX = 1.0f;
    descriptor.scaleY = 1.0f;
    descriptor.shape1 = D_800AA8E4;
    descriptor.shape0 = D_800AA8E4;
    descriptor.angle.unk0 = 0.0f;
    descriptor.angle.unk4 = value;
    descriptor.angle.unk8 = 0.0f;
    descriptor.scale.unk0 = 1.0f;
    descriptor.scale.unk4 = 1.0f;
    descriptor.scale.unk8 = 1.0f;
    descriptor.position = *position;
    descriptor.field34 = 0.0f;
    descriptor.field38 = 0.0f;
    descriptor.field3C = 0.0f;
    descriptor.field40 = 0.0f;
    descriptor.field44 = 0.0f;
    descriptor.field48 = 0.0f;
    descriptor.field4C = 0.0f;
    descriptor.flags = (flag ? 0x4000 : 0) | 0x1D00 | 0x80000 | 0x40000;
    descriptor.lifetime = 300;
    descriptor.type = 0x26;
    descriptor.resource = kinds.entries[mode];
    descriptor.value = field60;
    descriptor.field60 = 255;
    descriptor.field61 = D_800BE9F0 == 7 ? 24 : 0;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 255;
    created = func_15132A4C(&descriptor, fieldFC, field11B, 0, field0C, field01);
    if (created != NULL) {
        offset = 0;
        matrix = created + 0x90;
        do {
            func_15133760(matrix, created);
            offset += 0x40;
            matrix += 0x40;
        } while (offset != 0x80);
    }
    return created;
}

typedef struct {
    s32 countBase, countRange;
    struct17 position;
    f32 field14, field18;
    s16 minimum1C, range1E, minimum20, range22;
    f32 field24, field28, field2C, field30, field34, field38;
    u8 mode, retained3D;
    s16 value3E, value40;
    u8 retained42[2];
} PositionPointEffect151BF0C8;
typedef struct {
    s16 count, countRange;
    u8 kind, retained05;
    u16 field06;
    u32 header, field0C;
    s16 field10, field12;
    u32 field14, field18;
    u8 field1C, field1D, field1E, field1F;
    u8 field20, field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    struct17 position;
    s16 field44, field46, field48, field4A;
    f32 field4C, field50, field54, field58;
    u32 flags;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 retained65[3];
    f32 payloadValue;
} PositionEmission151BF0C8;
extern f32 D_800AA8E8, D_800AA8EC, D_800AA8F0, D_800AA8F4, D_800AA8F8, D_800AA8FC;
extern f32 D_800AA900, D_800AA904, D_800AA908, D_800AA90C;
void func_15150F90(PositionPointEffect151BF0C8 *, u8, u8, s32);
void func_15153634(PositionEmission151BF0C8 *, u8, u8, s32);

/* Submit the point effect, then reread the position for the emission preset. */
void func_151BF0C8(struct17 *position) {
    PositionPointEffect151BF0C8 point;
    PositionEmission151BF0C8 emission;

    point.countBase = 24;
    point.countRange = 10;
    point.position = *position;
    point.field14 = D_800AA8E8;
    point.field18 = D_800AA8EC;
    point.minimum1C = 0;
    point.range1E = 255;
    point.minimum20 = -50;
    point.range22 = 60;
    point.field24 = 13.0f;
    point.field28 = 13.0f;
    point.mode = 3;
    point.value3E = 65;
    point.value40 = 30;
    point.field2C = D_800AA8F0;
    point.field30 = D_800AA8F4;
    point.field34 = D_800AA8F8;
    point.field38 = D_800AA8FC;
    func_15150F90(&point, 1, 255, 1);

    emission.field2C = D_800AA900;
    emission.count = 20;
    emission.countRange = 8;
    emission.kind = 108;
    emission.field06 = 0x5103;
    emission.header = 0x200005;
    emission.field10 = 40;
    emission.field12 = 40;
    emission.field1F = 255;
    emission.field1C = 255;
    emission.field0C = 0;
    emission.field14 = 0;
    emission.field18 = 0;
    emission.field1D = 145;
    emission.field1E = 6;
    emission.field20 = 255;
    emission.field21 = 255;
    emission.field22 = 0;
    emission.field23 = 20;
    emission.field24 = 200;
    emission.field25 = 255;
    emission.field26 = 50;
    emission.field28 = 5;
    emission.field2A = 50;
    emission.field30 = 175.0f;
    emission.field34 = 160.0f;
    emission.position = *position;
    emission.field44 = 0;
    emission.field46 = -51;
    emission.field48 = 255;
    emission.field4A = 80;
    emission.flags = 0x840E07;
    emission.field60 = 16;
    emission.field61 = -1;
    emission.field62 = 8;
    emission.field63 = 6;
    emission.field64 = 1;
    emission.field4C = 4.0f;
    emission.field50 = 13.0f;
    emission.field54 = D_800AA904;
    emission.field58 = D_800AA908;
    emission.payloadValue = D_800AA90C;
    func_15153634(&emission, 255, 255, 1);
}

typedef struct {
    void *model;
    void *digits[2];
    f32 height, wobble;
    u8 flags;
} NumberPopupState151BF340;

typedef struct {
    u8 flags;
    s8 callback;
    u8 kind, material, field04;
    u8 retained05;
    s16 lifetime;
    s32 resource, field0C, flags10, flags14, flags18;
    s32 mode, width, alpha, count;
    u8 field2C, field2D;
    u8 retained2E[2];
    u8 firstColor[4], secondColor[4];
    u8 field38, retained39[3];
    s32 field3C;
    u8 field40, field41, retained42[2];
    struct17 position;
    f32 retained50;
    s16 field54, field56;
} NumberPopupModel151BF340;

typedef struct {
    f32 x, y, width, height;
    u8 resource, retained11;
    s16 lifetime;
    u16 flags;
    s16 field16, field18;
    u8 enabled, field1B, field1C, field1D;
    u8 color1E, color1F, color20, color21, color22, color23;
    s32 field24, flags28, flags2C, field30, field34, field38, field3C;
    u8 field40, field41, retained42[2];
    u8 field44, retained45[3];
    f32 scaleX, scaleY, velocityX, velocityY;
} NumberPopupGlyph151BF340;

typedef struct { s32 digits[10]; } NumberPopupDigitTable151BF340;
typedef struct { struct17 position; f32 first, second; } NumberPopupTransform151BF340;
extern NumberPopupDigitTable151BF340 D_800AA8B4;
extern f32 D_800AA910, D_800AA914;
extern u8 D_800D2458;
s32 func_150859AC(s16, s16);
f32 sinf(f32);
s32 func_15157010(s32, s32, f32, s32, s32, s32, u8, s32);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);

/* Create the model and one or two decimal digits for the status popup. */
void func_151BF340(u8 selector, s32 owner) {
    NumberPopupState151BF340 initial;
    u8 *created;
    u8 *child;
    s32 digits[2];
    s32 value;
    NumberPopupModel151BF340 model;
    NumberPopupTransform151BF340 transform;
    u8 index;
    NumberPopupGlyph151BF340 glyph;
    NumberPopupDigitTable151BF340 table;
    NumberPopupState151BF340 *state;

    func_151494E0(0, 0x57);
    value = func_150859AC(0, 3);
    if (value != 0) value = (s32)((u32)value - 1);
    if (value >= 100) value = 99;
    digits[0] = value / 10;
    digits[1] = value % 10;
    initial.model = NULL;
    bzero(initial.digits, 8);
    initial.height = 110.0f;
    initial.wobble = sinf(D_800AA910);
    initial.flags = 0;
    created = func_15149130(300, -1, 0x60, -1, 0, 0x49, 24, selector, owner);
    if (created != NULL) {
        state = (NumberPopupState151BF340 *)(created + 0x28);
        memcpy(state, &initial, 24);
        /* Preserve retail descriptor writes and its untouched padding. */
        model.resource = 0xA3;
        model.flags = 0xC0;
        model.callback = -1;
        model.kind = 5;
        model.material = 3;
        model.firstColor[1] = 255;
        model.lifetime = 300;
        model.field0C = 8;
        model.flags10 = 0x100000;
        model.flags18 = 0x60601;
        model.field2D = 8;
        model.mode = 1;
        model.width = 0x38;
        model.alpha = 0x80;
        model.count = 0x20;
        model.field38 = 0;
        model.field04 = 0;
        model.flags14 = 0x200004;
        model.field2C = 0;
        model.firstColor[0] = 255;
        model.firstColor[2] = 255;
        model.firstColor[3] = 255;
        model.secondColor[0] = 255;
        model.secondColor[1] = 255;
        model.secondColor[2] = 255;
        model.secondColor[3] = 255;
        model.field3C = 0;
        model.field40 = 0;
        model.field41 = 1;
        model.field54 = 1;
        model.field56 = 255;
        model.position.unk0 = 300.0f;
        model.position.unk4 = D_800D2458 ? 32.0f : 79.0f;
        model.position.unk8 = 0.0f;
        /* Capture the scale before the three shared vector reads. */
        transform.first = D_800AA914;
        transform.position = D_800A5480;
        transform.second = D_800AA914;
        child = (u8 *)func_15157010((s32)&model, 0, 1.0f, 0, 0, 20, selector, owner);
        state->model = child;
        if (child != NULL) memcpy(child + 0x120, &transform, 20);
        /* Keep this local table snapshot across both digit callbacks. */
        table = D_800AA8B4;
        glyph.x = -500.0f;
        /* Reload the viewport byte after model creation. */
        glyph.y = D_800D2458 ? -15.0f : -62.0f;
        glyph.width = glyph.height = 16.0f;
        glyph.lifetime = 300;
        glyph.flags = 0x20;
        glyph.field16 = 1;
        glyph.field18 = 255;
        glyph.enabled = 0;
        glyph.field1B = 255;
        glyph.field1C = 255;
        glyph.field1D = 255;
        glyph.color1E = 255;
        glyph.color1F = 255;
        glyph.color20 = 255;
        glyph.color21 = 255;
        glyph.color22 = 255;
        glyph.color23 = 255;
        glyph.field24 = 0;
        glyph.flags28 = 0x200004;
        glyph.flags2C = 0x9F0601;
        glyph.field30 = 0x19;
        glyph.field34 = 0x13;
        glyph.field38 = 0x80;
        glyph.field3C = 0x20;
        glyph.field40 = 0;
        glyph.field41 = 0;
        glyph.field44 = 0;
        glyph.scaleX = glyph.scaleY = 1.0f;
        glyph.velocityX = glyph.velocityY = 0.0f;
        if (digits[0] == 0) {
            glyph.resource = table.digits[digits[1]];
            state->digits[0] = func_1515548C((u8 *)&glyph, 0, NULL, 0, 0, selector, owner);
            state->digits[1] = NULL;
        } else {
            index = 0;
            do {
                glyph.resource = table.digits[digits[index]];
                state->digits[index] = func_1515548C((u8 *)&glyph, 0, NULL, 0, 0, selector, owner);
                index++;
            } while (index < 2);
        }
    }
}

typedef struct {
    u8 retained00[0x0D];
    u8 flags;
    s16 lifetime;
    u8 retained10[0x18];
    NumberPopupState151BF340 popup;
} NumberPopupOwner151BF81C;

typedef struct {
    u8 retained00[0x54];
    f32 x, y;
} NumberPopupModelObject151BF81C;

typedef struct {
    u8 retained00[0x10];
    f32 x, y;
} NumberPopupGlyphObject151BF81C;

extern u8 D_800BEAC1, D_800BEAC0, D_800C35EA, D_800BE9B4;
extern f32 D_800AA918, D_800AA91C, D_800AA920;
extern f32 D_800AA924, D_800AA928, D_800AA92C, D_800BE9A4;
s32 func_15181CC8(s32);
s32 func_1517EF00(s32);

/* Animate the popup after its gates open, then expire its resource. */
void func_151BF81C(NumberPopupOwner151BF81C *owner) {
    NumberPopupState151BF340 *state = &owner->popup;
    f32 wave;

    if (D_800BEAC1 || D_800BEAC0) {
        owner->lifetime = -1;
        owner->flags |= 1;
    } else {
        if (!(state->flags & 1)) {
            if (D_800C35EA == 1) return;
            if (!func_15181CC8(0)) return;
            if (func_1517EF00(0)) return;
            if (D_800BE9B4) return;
            state->flags |= 1;
        }
        if (state->height < D_800AA918) {
            wave = sinf((state->height * D_800AA91C) * D_800AA920);
        } else if (D_800AA924 < state->height) {
            wave = sinf(((110.0f - state->height) * D_800AA928) * D_800AA92C);
        } else {
            wave = state->wobble;
        }
        if (state->model != NULL) {
            ((NumberPopupModelObject151BF81C *)state->model)->x = wave * -85.0f + 150.0f;
            ((NumberPopupModelObject151BF81C *)state->model)->y = D_800D2458 ? 32.0f : 79.0f;
        }
        /* Preserve the retail coordinate normalization and its unit divisor. */
        if (state->digits[0] != NULL) {
            ((NumberPopupGlyphObject151BF81C *)state->digits[0])->x = (((wave * -85.0f + 150.0f) / 1.0f) + 48.0f) - 12.0f;
            ((NumberPopupGlyphObject151BF81C *)state->digits[0])->y = D_800D2458 ? -15.0f : -62.0f;
        }
        if (state->digits[1] != NULL) {
            ((NumberPopupGlyphObject151BF81C *)state->digits[1])->x = (((wave * -85.0f + 150.0f) / 1.0f) + 48.0f) + 12.0f;
            ((NumberPopupGlyphObject151BF81C *)state->digits[1])->y = D_800D2458 ? -15.0f : -62.0f;
        }
        state->height -= D_800BE9A4;
        if (state->height < 0.0f) {
            owner->lifetime = -1;
            owner->flags |= 1;
        }
    }
}

void func_151BFB2C(u8 *arg0) {
    u8 *base = arg0 + 0x28;
    s32 i;

    if (*(void **)base != NULL) {
        func_1516972C(*(void **)base);
    }
    i = 0;
    do {
        void *entry = *(void **)(base + 4 + i * 4);

        if (entry != NULL) {
            func_1516972C(entry);
        }
        i++;
    } while ((i = (u8)i) < 2);
}

s32 func_151BFBA4(s32 arg0) {
    func_151BFB2C(arg0);
    func_1514933C(arg0);
}

s32 func_151BFBD0(s32 arg0) {
    func_151BFB2C(arg0);
    func_15149368(arg0);
}

void func_151BFBFC(u8 *arg0, u8 arg1, u8 arg2) {
    if (arg2 == 0x57) {
        func_1516972C((struct102 *)arg0);
    }
}
