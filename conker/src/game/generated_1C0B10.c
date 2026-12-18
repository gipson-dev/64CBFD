#include <ultra64.h>

/* Effect callbacks for asm/1C0B10.s. */

extern f32 D_800A81E8;

typedef struct {
 s32 baseCount, countRange;
 f32 position[3];
 s16 field14,field16,field18,field1A;
 f32 parameters[5];
 s16 field30,field32;
 s32 field34,field38,field3C;
 f32 values[10];
 u8 colors[8];
 u8 field70,field71;
 s16 field72,field74;
 u8 padding76[2];
} PointEffectPayload;
void func_15142314(u8 *,s32,f32 *);
void func_15152520(PointEffectPayload *,u8,s32);
extern f32 D_800A81C0;
extern f32 D_800A81C4;
extern f32 D_800A81C8;
extern f32 D_800A81CC;
extern f32 D_800A81D0;
extern f32 D_800A81D4;
extern f32 D_800A81D8;
extern f32 D_800A81DC;
extern f32 D_800A81E0;
/* Resolve attached point 10 and submit its live particle parameters after validating the owner. */
void func_15193660(u8 *owner, s32 mode, s32 extra) {
    PointEffectPayload payload;
    u8 *attached;
    if (owner != 0 && *(u32 *)owner != 0) {
        attached = *(u8 **)(owner + 0x1D4);
        if (attached != 0) {
            func_15142314(attached, 10, payload.position);
            payload.baseCount = 8;
            payload.countRange = 7;
            payload.values[6] = D_800A81C0;
            payload.values[4] = D_800A81C0;
            payload.values[9] = D_800A81C4;
            payload.values[7] = D_800A81C4;
            payload.parameters[0] = D_800A81C8;
            payload.field14 = 0;
            payload.field16 = 255;
            payload.field18 = -33;
            payload.field1A = 24;
            payload.field30 = 40;
            payload.field32 = 35;
            payload.field34 = 160;
            payload.field38 = 19;
            payload.field3C = 0;
            payload.field70 = 33;
            payload.colors[0] = 255;
            payload.colors[1] = 255;
            payload.colors[2] = 255;
            payload.colors[3] = 255;
            payload.colors[4] = 255;
            payload.colors[5] = 255;
            payload.colors[6] = 255;
            payload.colors[7] = 255;
            payload.field71 = 15;
            payload.field72 = 25;
            payload.field74 = 10;
            payload.parameters[1] = D_800A81CC;
            payload.parameters[2] = D_800A81D0;
            payload.parameters[3] = D_800A81D4;
            payload.parameters[4] = D_800A81D8;
            payload.values[1] = D_800A81DC;
            payload.values[0] = 0;
            payload.values[3] = 0;
            payload.values[5] = 0.0f;
            payload.values[8] = 0.0f;
            payload.values[2] = D_800A81E0;
            func_15152520(&payload, (u8)mode, extra);
        }
    }
}

typedef struct {
    u8 ownerTag;
    u8 padding1[3];
    u8 *owner;
    u8 field8;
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
} GatedEffectPayload;
extern f32 D_800A81E4;
void *func_15134DAC(GatedEffectPayload *, s32);
/* Submit the sparse effect payload when its owner is present and enabled; retain guest padding. */
void func_151937F4(u8 *owner, s32 unused1, s32 unused2) {
    GatedEffectPayload payload;
    if (owner != 0 && *(u32 *)owner != 0) {
        payload.ownerTag = owner[0x3B];
        payload.owner = owner;
        payload.field8 = 0;
        payload.parameters[0] = -28.0f;
        payload.parameters[1] = 6.0f;
        payload.parameters[2] = 1.0f;
        payload.parameters[3] = -58.0f;
        payload.parameters[4] = -3.0f;
        payload.parameters[5] = -31.0f;
        payload.kind = 2;
        payload.field26 = 30;
        payload.field28 = 25;
        payload.field2A = 750;
        payload.field2E = 3;
        payload.field2F = 3;
        payload.field30 = -1;
        payload.field38 = 4;
        payload.field39 = -1;
        payload.coefficient = D_800A81E4;
        func_15134DAC(&payload, 0);
    }
}

s32 func_151938E4(u8 *arg0) {
    *(f32 *)(arg0 + 0x74) = D_800A81E8;
    return 1;
}

typedef struct { f32 x, y, z; } Point151938FC;
typedef struct {
    u8 kind, flags, enabled;
    s8 first, second, pad05;
    s16 lifetime;
    s32 field08, field0C, field10, flags14, flags18, field1C, field20, field24, field28;
    u8 zero, type, pad2E[2], color[8], mode, pad39[3];
    u8 *parent;
    u8 id, active, pad42[2];
    Point151938FC position;
    s32 pad50;
    s16 count, range;
} Request151938FC;
typedef struct {
    Point151938FC angles;
    f32 size;
    Point151938FC delta, spread;
    f32 gravity, damping;
    u8 flags, pad31[3];
} Payload151938FC;
typedef struct {
    u8 pad00, context, pad02[10], channel, pad0D[15];
    u8 *parent;
    u8 pad20[84];
    f32 factor;
} Owner151938FC;
extern f32 D_800A81EC, D_800A81F0, D_800A81F4, D_800A81F8, D_800A81FC, D_800A8200, D_800A8204, D_800A8208;
s32 func_1515C0F8(void *, f32 **);
s32 func_15157898(s32, void *, s32, f32, s32, s32, u8 *, u8, s32);
u32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
/* Emit along the segment only when the parent passes the speed threshold. */
void func_151938FC(Point151938FC *from, Point151938FC *to,
                   Point151938FC *unusedStepA, Point151938FC *unusedStepB,
                   f32 step, Owner151938FC *owner) {
    /* The helper copies 0x38 bytes, including the first four request bytes. */
    struct { Payload151938FC payload; Request151938FC request; } block;
    f32 *v;
    f32 x, y, z, speed;

    if (!func_1515C0F8(owner->parent, &v) || owner->parent[0xAD]) {
        return;
    }
    x = v[0];
    y = v[1];
    z = v[2];
    speed = sqrtf(x * x + y * y + z * z);
    if (speed < D_800A81EC) {
        return;
    }
    block.request.mode = 0;
    block.request.kind = 39;
    block.request.flags = 0;
    block.request.enabled = 1;
    block.request.first = -1;
    block.request.second = -1;
    block.request.lifetime = func_150ADA20() % 41 + 90;
    block.request.field08 = 160;
    block.request.field0C = 19;
    block.request.field10 = 0;
    block.request.flags14 = 0x220405;
    block.request.flags18 = 0x40200;
    block.request.zero = 0;
    block.request.type = 8;
    block.request.field1C = 1;
    block.request.field20 = 56;
    block.request.field24 = 128;
    block.request.field28 = 32;
    block.request.color[0] = 255;
    block.request.color[1] = 255;
    block.request.color[2] = 255;
    block.request.color[3] = 255;
    block.request.color[4] = 255;
    block.request.color[5] = 255;
    block.request.color[6] = 255;
    block.request.color[7] = 255;
    block.request.parent = owner->parent;
    block.request.id = owner->parent[0x3B];
    block.request.active = 1;
    block.request.position = *from;
    block.payload.delta.x = (to->x - from->x) * owner->factor;
    block.payload.delta.y = (to->y - from->y) * owner->factor;
    block.payload.delta.z = (to->z - from->z) * owner->factor;
    block.request.position.x += block.payload.delta.x * step;
    block.request.position.y += block.payload.delta.y * step;
    block.request.position.z += block.payload.delta.z * step;
    block.payload.angles.x = func_150ADA68() * 360.0f;
    block.payload.angles.y = func_150ADA68() * 360.0f;
    block.payload.angles.z = func_150ADA68() * 360.0f;
    /* Retail advances the random stream even though the size is fixed. */
    func_150ADA68();
    block.payload.size = 340.0f * D_800A81F0;
    block.payload.spread.x = (func_150ADA68() * 1000.0f + (-500.0f)) * D_800A81F4;
    block.payload.spread.y = 0.0f;
    block.payload.spread.z = (func_150ADA68() * 1000.0f + (-500.0f)) * D_800A81F8;
    block.payload.gravity = (func_150ADA68() * 121.0f + (-135.0f)) * D_800A81FC;
    block.request.count = 25;
    block.request.range = 10;
    block.payload.flags = 15;
    block.payload.damping = D_800A8200;
    func_15157898((s32)&block.request, &block, 0,
                  func_150ADA68() * D_800A8204 * D_800A8208, 0, 0, NULL,
                  owner->channel, owner->context);
}
