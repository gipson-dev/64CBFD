#include <ultra64.h>
#include "structs.h"

extern f32 D_800BE9A4;
f32 func_15144B68(f32);
f32 sinf(f32);
typedef struct {
    f32 x;
    f32 y;
    f32 baseX;
    f32 baseY;
    f32 amplitudeX;
    f32 amplitudeY;
    f32 phaseX;
    f32 phaseY;
    f32 speedX;
    f32 speedY;
    f32 timer;
    f32 opacityRate;
} OscillationFFBA0;
typedef struct {
    u8 pad00[0x5C];
    u8 opacity;
    u8 pad5D[0xB3];
    OscillationFFBA0 motion;
} OscillatingRecordFFBA0;


typedef struct ReloadRecord {
    u32 command;
    u32 base;
    u32 range;
    u32 timer;
    u8 parameters[1];
} ReloadRecord;

extern s32 D_800BE9E4;
void func_150D278C(u32, const void *, u8, s32);
s32 func_150ADA20(void);

/* Non-matching placeholders for the text-only asm slice asm/FFBA0.s. */

void func_150D26F0(u8 *object) {
    ReloadRecord *record = (ReloadRecord *) (object + 0x28);

    if (object[0x78] & 1) {
        record->timer -= (u32) D_800BE9E4;
        if ((s32) record->timer < 0) {
            func_150D278C(record->command, record->parameters, object[0xC], object[1]);
            record->timer = (u32) func_150ADA20() % (record->range + 1) + record->base;
        }
    }
}

typedef struct { u8 rgb[3][3]; } EffectPalette150D278C;
typedef struct {
    u32 command;
    f32 randomPhase, rate, inverseRate, signedSpeed;
    f32 zero14, zero18;
    u8 parameters[64];
    u8 colour[3];
    u8 retained5F;
} RandomEffectPayload150D278C;
extern EffectPalette150D278C D_800A0990;
extern f32 D_800A099C, D_800A09A0, D_800A09A4, D_800A09A8, D_800A09AC;
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Build randomized motion and palette data, retaining the original unwritten tail byte. */
void func_150D278C(u32 command, const void *parameters, u8 priority, s32 context) {
    RandomEffectPayload150D278C packet;
    struct260 *created;
    s16 lifetime;

    packet.command = command;
    packet.randomPhase = func_150ADA68();
    packet.randomPhase = (packet.randomPhase + packet.randomPhase) * D_800A099C;
    packet.rate = func_150ADA68() * D_800A09A0 + D_800A09A4;
    packet.inverseRate = 1.0f / packet.rate;
    packet.signedSpeed = func_150ADA68() * D_800A09A8 + D_800A09AC;
    if ((u32)func_150ADA20() & 1) {
        packet.signedSpeed = -packet.signedSpeed;
    }
    packet.zero14 = 0.0f;
    packet.zero18 = 0.0f;
    memcpy(packet.parameters, parameters, 0x40);
    {
        EffectPalette150D278C palette;
        u8 colour;
        palette = D_800A0990;
        colour = (u8)((u32)func_150ADA20() % 3);
        packet.colour[0] = palette.rgb[colour][0];
        packet.colour[1] = palette.rgb[colour][1];
        packet.colour[2] = palette.rgb[colour][2];
    }
    lifetime = (s16)((u32)func_150ADA20() % 101 + 100);
    created = func_15149130(lifetime,
                           -1, 50, -1, 1, 0, (struct37 *)0x60, (u8)priority, context);
    if (created != NULL) {
        memcpy((u8 *)created + 0x28, &packet, 0x60);
    }
}

typedef struct {
    u8 style, mode;
    u16 flags;
    s16 lifetime;
    u8 pad06[2];
    u32 field08, field0C;
    u8 color[4];
    f32 size, scale;
    f32 origin[3];
    f32 position[3];
    f32 factors[3];
    u32 render;
    u8 opacity, alpha, field46, field47;
    u32 field48;
    u8 field4C;
    u8 pad4D[11];
} EffectDescriptorFFBA0;
extern s32 D_800A4AA0;
extern f32 D_800A09B0, D_800A09B4;
void func_1514373C(f32, f32, f32 *, f32 *);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
#if defined(__sgi) && !defined(__GNUC__)
typedef s32 *EffectTableFFBA0;
#else
typedef s32 EffectTableFFBA0;
#endif
void *func_1513D2F0(void *, EffectTableFFBA0, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

/* Each emission consumes a unit, including expired and unallocated effects. */
void func_150D2924(u8 *record) {
    s16 *command;
    EffectDescriptorFFBA0 p;
    u8 *created;
    OscillationFFBA0 motion;
    f32 offset[3];
    RandomEffectPayload150D278C *state;

    state = (RandomEffectPayload150D278C *)(record + 0x28);
    state->zero14 += state->rate * D_800BE9A4;
    state->zero18 += D_800BE9A4;
    if (state->zero14 > 1.0f) {
        motion.phaseX = 0.0f;
        motion.phaseY = 0.0f;
        command = (s16 *)state->command;
        motion.opacityRate = 9.0f;
        p.style = 89;
        p.mode = 0;
        p.flags = 0x5A03;
        p.lifetime = 22;
        p.field08 = 0;
        p.field0C = 0;
        p.color[0] = state->colour[0];
        p.color[1] = state->colour[1];
        p.color[2] = state->colour[2];
        p.color[3] = 255;
        p.scale = 1.0f;
        p.origin[0] = command[0];
        p.origin[1] = command[1];
        p.origin[2] = command[2];
        p.factors[0] = 1.0f;
        p.factors[1] = 1.0f;
        p.factors[2] = 1.0f;
        p.render = 0x26C0000;
        p.alpha = 255;
        p.field46 = 0;
        p.field47 = 6;
        p.field48 = 0;
        p.field4C = 255;
        /* The factory initializes zero14 (accumulator) and zero18 (age) to zero.
         * Step back one emission interval for each pending particle. */
        do {
            motion.timer = 22.0f - state->zero18;
            if (motion.timer > 0.0f) {
                func_1514373C(state->randomPhase, command[3], &offset[0], &offset[2]);
                offset[1] = command[4];
                func_150A7960((f32 *)state->parameters, offset[0], offset[1], offset[2],
                              &p.position[0], &p.position[1], &p.position[2]);
                p.size = func_150ADA68() * 25.0f + 50.0f;
                motion.x = motion.baseX = func_150ADA68() * 1024.0f + -2560.0f + 2048.0f;
                motion.y = motion.baseY = func_150ADA68() * 1024.0f + 1536.0f + 2048.0f;
                motion.amplitudeX = func_150ADA68() * 768.0f + 768.0f;
                motion.amplitudeY = func_150ADA68() * 768.0f + 768.0f;
                motion.speedX = (func_150ADA68() * 80.0f + 50.0f) * D_800A09B0;
                motion.speedY = (func_150ADA68() * 80.0f + 50.0f) * D_800A09B4;
                p.opacity = (u32)(motion.opacityRate * motion.timer);
                created = func_1513D2F0(&p, (EffectTableFFBA0)&D_800A4AA0, 0, 38, 0, 31,
                                        0, 0, 0, 0x30, record[12], record[1]);
                if (created != NULL) memcpy(created + 0x110, &motion, sizeof(motion));
            }
            state->randomPhase += state->signedSpeed;
            state->zero18 -= state->inverseRate;
            state->zero14 -= 1.0f;
        } while (state->zero14 > 1.0f);
    }
}

typedef struct {
    u8 pad00[0x2C];
    f32 halfWidth;
    u8 pad30[4];
    struct17 start, end;
    u8 pad4C[0x74];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    f32 texCoord[2];
} StripOwner150D2D6C;

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
void func_150AD8B0(f32 *, f32 *, f32 *);
f32 sqrtf(f32);

/* Offset both endpoints across the view direction and update the S coordinate. */
Vtx *func_150D2D6C(StripOwner150D2D6C *owner, s16 view) {
    Vtx *cursor, *first;
    struct17 *eye;
    struct17 delta, end, midpoint, direction, side;
    f32 length;
    f32 *tex;
    u8 fresh;

    func_151D5D60(owner->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        /* Seed both vertex buffers on first use. */
        if (fresh) {
            memcpy(owner->buffers[view], owner->vertexTemplate, 0x40);
            memcpy(owner->buffers[view] + 0x40, owner->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    eye = (struct17 *)func_15144B34(view);
    delta.unk0 = owner->end.unk0 - owner->start.unk0;
    delta.unk4 = owner->end.unk4 - owner->start.unk4;
    delta.unk8 = owner->end.unk8 - owner->start.unk8;
    end.unk0 = owner->start.unk0 + delta.unk0;
    end.unk4 = owner->start.unk4 + delta.unk4;
    end.unk8 = owner->start.unk8 + delta.unk8;
    midpoint.unk0 = owner->start.unk0 + delta.unk0 * 0.5f;
    midpoint.unk4 = owner->start.unk4 + delta.unk4 * 0.5f;
    midpoint.unk8 = owner->start.unk8 + delta.unk8 * 0.5f;
    direction.unk0 = midpoint.unk0 - eye->unk0;
    direction.unk4 = midpoint.unk4 - eye->unk4;
    direction.unk8 = midpoint.unk8 - eye->unk8;
    /* The cross product gives the strip width axis in the camera plane. */
    func_150AD8B0((f32 *)&delta, (f32 *)&direction, (f32 *)&side);
    tex = owner->texCoord;
    length = side.unk0 * side.unk0 + side.unk4 * side.unk4 + side.unk8 * side.unk8;
    if (length != 0.0f) {
        f32 scale;
        length = sqrtf(length);
        scale = owner->halfWidth / length;
        side.unk0 *= scale;
        side.unk4 *= scale;
        side.unk8 *= scale;
    } else {
        side.unk0 = 0;
        side.unk4 = 0;
        side.unk8 = 0;
    }
    cursor->v.ob[0] = owner->start.unk0 - side.unk0;
    cursor->v.ob[1] = owner->start.unk4 - side.unk4;
    cursor->v.ob[2] = owner->start.unk8 - side.unk8;
    cursor->v.tc[0] = tex[1];
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = end.unk0 - side.unk0;
    cursor->v.ob[1] = end.unk4 - side.unk4;
    cursor->v.ob[2] = end.unk8 - side.unk8;
    cursor->v.tc[0] = tex[0];
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = end.unk0 + side.unk0;
    cursor->v.ob[1] = end.unk4 + side.unk4;
    cursor->v.ob[2] = end.unk8 + side.unk8;
    cursor->v.tc[0] = tex[0];
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = owner->start.unk0 + side.unk0;
    cursor->v.ob[1] = owner->start.unk4 + side.unk4;
    cursor->v.ob[2] = owner->start.unk8 + side.unk8;
    cursor->v.tc[0] = tex[1];
    cursor->v.flag = 0;
    return first;
}

/* Update the record oscillation and report whether its timer remains positive. */
s32 func_150D317C(OscillatingRecordFFBA0 *record) {
    OscillationFFBA0 *motion;

    record->motion.phaseX += record->motion.speedX * D_800BE9A4;
    record->motion.phaseY += record->motion.speedY * D_800BE9A4;
    motion = &record->motion;
    motion->phaseX = func_15144B68(motion->phaseX);
    motion->phaseY = func_15144B68(motion->phaseY);
    motion->x = sinf(motion->phaseX) * motion->amplitudeX + motion->baseX;
    motion->y = sinf(motion->phaseY) * motion->amplitudeY + motion->baseY;
    motion->timer -= D_800BE9A4;
    record->opacity = (u32)(motion->opacityRate * motion->timer);
    if (motion->timer > 0.0f) return 1;
    return 0;
}

void func_150D32FC(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *record = arg0 + 0x28;

    if (arg2 == 0x34 && *arg1 == record[0x51]) {
        func_150D278C(*(s32 *) record, record + 0x10, arg0[0xC], arg0[1]);
    }
}
