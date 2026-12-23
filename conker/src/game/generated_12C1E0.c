#include <ultra64.h>
#include "structs.h"
extern s32 D_800A2130;
extern u8 D_80088BB0;
void func_15145EA4(void *, void *, s32, s32);
void func_15145740(struct127 *, struct17 *, struct17 *, struct17 *, f32);
s32 func_15081E0C(u8 *, u16, u8);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Actor attachments, trails and burst effects from asm/12C1E0.s. */

s32 func_1503195C(u8 *, s32, u32);
s32 func_150ADA20(void);
s32 func_151D3E6C(struct127 *, vertex *, vertex *, s32);
void func_151D5A18(struct127 *, vertex *, struct17 *, struct17 *, struct17 *, struct17 *, u8);
void func_151D8868(void *, s32, s32, s32);
extern struct17 *D_8008FC8C[2];
extern u8 *D_8008FC94[2];
extern f32 D_800A211C;
extern u8 D_800CC2D0[];

u8 *func_150FF288(u8 *);
void func_151D5148(u8 *);
void func_150FF2AC(struct127 *, struct17 *, struct17 *, struct17 *);
void func_150FF2D4(u8 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 *,
                   struct17 *, struct17 *, struct17 *, struct17 **, struct17 **, struct17 *, struct127 *, u8 *);
void func_150F7470(struct17 *, struct17 *, struct17 *, struct17 *, s32, void *, f32, f32, f32,
                   struct127 *, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void func_151D3F14(vertex *, u8, s32);
void func_151D4408(struct17 *, struct17 *, void *, u8 *, f32, u8, s32);
void func_150FF474(struct17 *, struct17 *, u8, s32);

extern u8 D_800BE616;
extern const f32 D_800A2110;
f32 func_150ADA68(void);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);

/* Submit the effect from the alternate origin even when the transform fails.
 * State 15 disables the descriptor points but keeps the fallback effect. */
void func_150FED30(struct127 *actor, u8 slot, s32 context) {
    struct17 origin, other;
    struct17 axis, second, third;
    struct17 direction, velocity;
    struct17 hit, normal;
    struct17 points[6];
    struct17 *hitOut, *normalOut;
    u8 *descriptor;
    u8 enabled;
    s32 variant, sign;
    u32 opacityRoll;
    f32 secondRoll, firstRoll;

    descriptor = func_150FF288((u8 *)actor);
    if (descriptor != NULL) {
        func_151D5148((u8 *)actor);
        func_150FF2AC(actor, &axis, &second, &third);
        if (actor->unk1D4 && (actor->unk74 & 15) != 15) {
            enabled = 1;
        } else {
            enabled = 0;
        }
        func_150FF2D4(&enabled, points, &origin, &direction, &velocity, &axis, &second, &third,
                      &hit, &normal, &hitOut, &normalOut, &other, actor, descriptor);
        firstRoll = func_150ADA68();
        secondRoll = func_150ADA68();
        opacityRoll = func_150ADA20();
        variant = D_800BE616 ? 53 : 26;
        sign = actor->id == 0x98 ? 1 : -1;
        func_151C229C(&other, (vertex *)&axis, hitOut, (vertex *)normalOut, 1, NULL,
                      300.0f, D_800A2110, firstRoll * 10.0f + 25.0f,
                      secondRoll * 200.0f + 600.0f, 50.0f, opacityRoll % 156 + 100,
                      (s32)actor, 99, 1, 1, 1, 0, 1, 0, variant, 0.0f, 255,
                      sign, 0, slot, context);
        if (enabled) {
            func_151D3F14((vertex *)&origin, slot, context);
            /* The descriptor selects a 64-byte matrix in the current bank. */
            func_151D4408(&direction, &velocity,
                          (void *)((descriptor[2] << 6) + (u32)*(struct255 **)((u8 *)actor + 0x1D4)),
                          (u8 *)actor, 1.0f, slot, context);
            func_150FF474(&origin, points, slot, context);
        }
    }
}

extern struct17 D_800A2050;
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);

/* Fall back to the actor position when the attachment is absent. */
void func_150FEFD0(struct127 *actor, s16 key, struct17 *point) {
    struct17 *input;
    struct17 *output;
    u8 *descriptor;

    if (key == -1) {
        point->unk0 = actor->x_position;
        point->unk4 = actor->y_position;
        point->unk8 = actor->z_position;
        return;
    }
    descriptor = (u8 *)func_1503195C((u8 *)actor, key, 0);
    if (descriptor == NULL) {
        point->unk0 = actor->x_position;
        point->unk4 = actor->y_position;
        point->unk8 = actor->z_position;
        return;
    }
    input = &D_800A2050;
    output = point;
    func_1514654C(actor, descriptor, 0, &input, &output, 1);
}


extern const f32 D_800A2114, D_800A2118;
/* Submit the trail even when the descriptor transform falls back to the actor.
 * Only a successful transform supplies the six points for the extra effects. */
void func_150FF084(struct127 *actor, u8 slot, s32 context) {
    struct17 origin, other;
    struct17 axis, second, third;
    struct17 direction, velocity;
    struct17 hit, normal;
    struct17 points[6];
    struct17 *hitOut, *normalOut;
    u8 *descriptor;
    u8 enabled;

    descriptor = func_150FF288((u8 *)actor);
    if (descriptor != NULL) {
        func_151D5148((u8 *)actor);
        func_150FF2AC(actor, &axis, &second, &third);
        if (actor->unk1D4) {
            enabled = 1;
        } else {
            enabled = 0;
        }
        func_150FF2D4(&enabled, points, &origin, &direction, &velocity, &axis, &second, &third,
                      &hit, &normal, &hitOut, &normalOut, &other, actor, descriptor);
        func_150F7470(&origin, &axis, hitOut, normalOut, normalOut == NULL ? 0 : 1, NULL, D_800A2114, D_800A2118,
                      300.0f, actor, 1, 1, 1, 0, 26, 1, (u32)func_150ADA20() % 5 + 0x327, 0, slot, context);
        if (enabled) {
            func_151D3F14((vertex *)&origin, slot, context);
            /* The descriptor selects a 64-byte matrix in the current bank. */
            func_151D4408(&direction, &velocity,
                          (void *)((descriptor[2] << 6) + (u32)*(struct255 **)((u8 *)actor + 0x1D4)),
                          (u8 *)actor, 1.0f, slot, context);
            func_150FF474(&origin, points, slot, context);
        }
    }
}

u8 *func_150FF288(u8 *actor) {
    return (u8 *)func_1503195C(actor, 0x82, 0);
}

void func_150FF2AC(struct127 *actor, struct17 *axis, struct17 *second, struct17 *third) {
    func_15145740(actor, axis, second, third, D_800A211C);
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern const f32 D_800A2120;
s32 func_150FF6E0(struct17 *, struct17 *, struct17 *, struct17 *, struct17 *, u8 *, u8 *);
void func_151D5174(struct127 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 *,
                   struct17 *, struct17 **, struct17 **, struct17 *);

/* Use descriptor geometry when available. Otherwise offset both origins
 * from the actor using the normalized XZ axis with X reflected. */
void func_150FF2D4(u8 *enabled, struct17 *points, struct17 *origin, struct17 *direction,
                   struct17 *velocity, struct17 *axis, struct17 *second, struct17 *third,
                   struct17 *hit, struct17 *normal, struct17 **hitOut, struct17 **normalOut,
                   struct17 *other, struct127 *actor, u8 *descriptor) {
    f32 inverse;
    f32 z;
    f32 x;

    if (*enabled) {
        *enabled = func_150FF6E0(points, origin, direction, velocity, other, (u8 *)actor, descriptor);
    }
    if (!*enabled) {
        if (fabsf(axis->unk0) > D_800A2120 || fabsf(axis->unk8) > D_800A2120) {
            inverse = 1.0f / sqrtf(axis->unk0 * axis->unk0 + axis->unk8 * axis->unk8);
            z = axis->unk8 * inverse;
            x = -axis->unk0 * inverse;
        } else {
            z = 1.0f;
            x = 0.0f;
        }
        origin->unk0 = actor->x_position + 34.0f * x;
        origin->unk4 = actor->y_position + 49.0f;
        origin->unk8 = actor->z_position + 34.0f * z;
        *other = *origin;
    }
    func_151D5174(actor, origin, axis, second, third, hit, normal, hitOut, normalOut, other);
}

extern u8 D_800A4AA0[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    u8 kind, mode;
    s16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 width, height;
    struct17 position, reference, scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 value4C, pad4D[11];
} TrailPointRequest;

/* Share one lifetime across the six trail points. Each point gets its own
 * dimensions, opacity and variant, even if an earlier allocation failed. */
void func_150FF474(struct17 *origin, struct17 *points, u8 slot, s32 context) {
    u8 i;
    u8 variant;
    TrailPointRequest request;

    request.kind = 0x5F;
    request.mode = 5;
    request.type = 0x2203;
    request.user = 0;
    request.phase = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.position = *origin;
    request.scale.unk0 = 0.0f;
    request.scale.unk4 = 0.0f;
    request.scale.unk8 = 0.0f;
    request.flags = 0x40CC0009;
    request.alpha = 255;
    request.zero46 = 0;
    request.mask = 7;
    request.value4C = 255;
    request.zero48 = 0;
    request.life = (func_150ADA20() & 3) + 3;
    for (i = 0; i < 6; i++) {
        request.width = func_150ADA68() * 11.1f + 5.0f;
        request.height = func_150ADA68() * 0.99900007f + 2.483f;
        request.reference = points[i];
        request.opacity = (u32)func_150ADA20() % 156 + 100;
        variant = (func_150ADA20() & 1) ? 2 : 0;
        func_1513D2F0(&request, (s32)D_800A4AA0, 0, 0, 0, 27,
                      variant + 1, 0, 0, 0, slot, context);
    }
}

s32 func_150FF6B4(u8 *arg0, s32 owner, s32 context) {
    if (*(arg0 + 4) == 0x98) {
        return 0;
    }
    return 1;
}

extern struct17 D_800A205C, D_800A2068, D_800A2074;
extern struct17 D_800A2080[][6];

/* Transform four reference points and one randomly selected six-point bank.
 * The third result is relative to the second only on successful transforms. */
s32 func_150FF6E0(struct17 *points, struct17 *origin, struct17 *direction, struct17 *velocity,
                  struct17 *other, u8 *actor, u8 *descriptor) {
    u8 bank;
    struct17 *inputs[10];
    struct17 *outputs[10];
    u8 i;

    bank = func_150ADA20() & 1;
    inputs[0] = &D_800A2050;
    inputs[1] = &D_800A2068;
    inputs[2] = &D_800A2074;
    inputs[3] = &D_800A205C;
    for (i = 0; i < 6; i++) {
        inputs[i + 4] = &D_800A2080[bank][i];
        outputs[i + 4] = &points[i];
    }
    outputs[0] = origin;
    outputs[1] = direction;
    outputs[2] = velocity;
    outputs[3] = other;
    if (func_1514654C((struct127 *)actor, descriptor, 0, inputs, outputs, 10)) {
        velocity->unk0 -= direction->unk0;
        velocity->unk4 -= direction->unk4;
        velocity->unk8 -= direction->unk8;
    } else {
        return 0;
    }
    return 1;
}

extern s32 D_800A213C;
s32 func_150FFCC8(struct127 *, vertex *, struct17 *, struct17 *, struct17 *);
void *func_15102B38(u8 *, u8, void *, void *, f32 *, s32, s32, f32, vertex *, s32, s32, s32, u8, s32);
void func_150FFD84(vertex *, struct17 *, u8, s32);
void func_150FFB6C(f32 *, vertex *, u8 *, s32);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);
void func_15081E78(u8 *, void *, s32);
void func_150FFC3C(u8 *);

/* Burst scale factors in retail order: 3400.0f, 0.001f and 0.1f. */
extern const f32 D_800A2170, D_800A2174, D_800A2178;

/* Sample the actor frame, submit the optional burst and trace, then submit the follow-up effect. */
void func_150FF840(u8 *actor, u8 emit, u8 trace, u8 slot, s32 context) {
    vertex pos;
    struct17 dir, up, right;
    f32 scale[2];
    vertex point[3];
    u32 scratch[25];
    u8 *hit;

    func_150FFCC8((struct127 *)actor, &pos, &dir, &up, &right);
    func_151D5148(actor);
    if (*(s32 *)(actor + 0x1D4) && (actor[0x74] & 15) != 15) {
        f32 speed;
        u32 intensityRoll;
        u32 variantRoll;
        func_151D3F14(&pos, slot, context);
        scale[1] = (func_150ADA68() * D_800A2170 + 4800.0f) * D_800A2174;
        scale[0] = (func_150ADA68() * 220.0f + 320.0f) * D_800A2178;
        /* Draw both integers before the speed so evaluation order is explicit. */
        variantRoll = func_150ADA20();
        intensityRoll = func_150ADA20();
        speed = func_150ADA68() * 450.0f + 780.0f;
        func_15102B38(actor, D_80088BB0, &D_800A2130, &D_800A213C, scale,
                      variantRoll % 3 + 4, (intensityRoll & 127) + 128,
                      speed, &pos, 255, 0, -1, slot, context);
        func_150FFD84(&pos, &dir, slot, context);
    }
    /* The three samples and the trace are independent of the burst gate. */
    if (emit) {
        f32 nearFactor = 0.08800001f;
        point[0].x = dir.unk0 * nearFactor + pos.x;
        point[0].y = dir.unk4 * nearFactor + pos.y;
        point[0].z = dir.unk8 * nearFactor + pos.z;
        point[1].x = dir.unk0 * 0.38300002f + pos.x;
        point[1].y = dir.unk4 * 0.38300002f + pos.y;
        point[1].z = dir.unk8 * 0.38300002f + pos.z;
        point[2].x = dir.unk0 * 0.81000006f + pos.x;
        point[2].y = dir.unk4 * 0.81000006f + pos.y;
        point[2].z = dir.unk8 * 0.81000006f + pos.z;
        func_150FFB6C(&point[0].x, &pos, actor, 50);
        func_150FFB6C(&point[1].x, &pos, actor, 48);
        func_150FFB6C(&point[2].x, &pos, actor, 49);
    }
    if (trace) {
        hit = *(u8 **)(actor + 0x31C) ? *(u8 **)(actor + 0x31C) + 0xB0 : (u8 *)scratch;
        func_15081690(actor, pos.x, pos.y, pos.z, dir.unk0 * 0.001f, dir.unk4 * 0.001f, dir.unk8 * 0.001f,
                      hit, 2000.0f, 0, 0, 0, -1, 0, 0);
        func_15081E78(actor, hit, 16);
    }
    func_150FFC3C(actor);
}

void func_150FFB6C(f32 *arg0, vertex *arg1, u8 *arg2, s32 arg3) {
    s32 actorIndex = (arg2 - D_800CC2D0) / 0x32C;
    u16 value = *(u16 *) (arg2 + 0x7A);

    func_1505D1C4(arg0[0], arg0[1], arg0[2], arg3 | 0x60000,
                  actorIndex, value, 0, (s32)arg1);
}


/* Submit the descriptor and index using the actor offset and global row. */
void func_150FFBDC(void *arg0, void * arg1, s32 arg2) {
    void * *sp1C;
    s32 sp18;

    sp1C = (void **)&D_800A2130;
    sp18 = arg2;
    func_15145EA4(&sp1C, &sp18, (*(s32 *)((char *)(arg0) + 0x1D4)) + (D_80088BB0 << 6), 1);
}


void func_150FFC3C(u8 *arg0) {
    s8 sp18[7];

    if (*(s32 *)(arg0 + 0x318) != 0) {
        sp18[0] = 1;
        *(s16 *)&sp18[2] = (func_150ADA20() % 11U) + 20;
        sp18[5] = 1 << *(u8 *)(*(s32 *)(arg0 + 0x318) + 0x23D);
        sp18[4] = (func_150ADA20() & 1) + 7;
        sp18[6] = -1;
        func_151D8868(sp18, 0, 0xFF, 1);
    }
}

/* Build the actor frame, then submit a zero-length segment at its origin. */
s32 func_150FFCC8(struct127 *actor, vertex *position, struct17 *direction, struct17 *up, struct17 *right) {
    func_151D5A18(actor, position, direction, up, right, D_8008FC8C[0], *D_8008FC94[0]);
    return func_151D3E6C(actor, position, position, 0x8003A);
}

void func_150FFD2C(s32 arg0, u8 *arg1, s32 arg2) {
    u8 type = arg1[4];

    if ((type == 0x9F || type == 0xA0) &&
        ((*(u32 *)(arg1 + 0x94) & 0x80) == 0)) {
        func_15081E0C(arg1, 4, 0);
    }
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    vertex position, velocity, acceleration;
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 field66;
    u8 reserved67[9];
} Burst150FFD84;

typedef struct { s32 style[4]; } Styles150FFD84;
extern Styles150FFD84 D_800A2160;
extern vertex D_800A5480;

void func_15145974(struct17 *, f32 *, f32 *);
void func_15143794(s16, s16, f32, vertex *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Emit 10 to 18 particles using the direction's yaw and a fixed pitch. */
void func_150FFD84(vertex *position, struct17 *direction, u8 slot, s32 context) {
    Burst150FFD84 p;
    s32 count;
    s32 first;
    s16 yawBase, pitchBase;
    f32 yaw, pitch;
    Styles150FFD84 styles;
    s32 second;

    count = (u32)func_150ADA20() % 9 + 10;
    p.mode = 0x2203;
    p.flags = 0x200005;
    p.field04 = 0;
    p.field0C = 0;
    p.field10 = 0;
    p.color[0] = 255;
    p.color[1] = 255;
    p.color[2] = 255;
    p.color[3] = 255;
    p.color[4] = 255;
    p.color[5] = 255;
    p.color[6] = 255;
    p.color[8] = 255;
    p.position = *position;
    p.velocity = D_800A5480;
    p.field1E = 7;
    p.field20 = 36;
    p.field22 = 1;
    p.renderFlags = 0x4C207;
    p.callbacks[0] = 0;
    p.callbacks[1] = 7;
    p.callbacks[2] = -1;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.field66 = 255;
    p.scale = 1.0f;
    func_15145974(direction, &yaw, &pitch);
    pitch = 0.0f;
    /* Convert degrees to a signed turn byte, then center the 21-step spread. */
    yawBase = ((s16)(s32)(yaw * 182.04445f) >> 8) - 128;
    pitchBase = ((s16)(s32)(pitch * 182.04445f) >> 8) - 128;
    yawBase -= 10;
    pitchBase -= 10;
    do {
        styles = D_800A2160;
        p.style = styles.style[func_150ADA20() & 3];
        p.lifetime = (u32)func_150ADA20() % 13 + 10;
        p.color[7] = (u32)func_150ADA20() % 101 + 155;
        p.width = p.height = func_150ADA68() * 155.0f + 75.0f;
        first = func_150ADA20();
        second = func_150ADA20();
        func_15143794((u32)first % 21 + yawBase, (u32)second % 21 + pitchBase,
                      func_150ADA68() * 20.0f + 20.0f, &p.acceleration);
        p.field54 = func_150ADA68() * 0.62100005f + (-0.657f);
        p.renderFlags &= ~0xC0;
        first = (func_150ADA20() & 1) ? 0x80 : 0;
        second = (func_150ADA20() & 1) ? 0x40 : 0;
        p.renderFlags |= second | first;
        func_15130280(&p, 1, NULL, 0, slot, context);
    } while (--count > 0);
}
