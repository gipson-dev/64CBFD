#include <ultra64.h>
#include "structs.h"
extern u8 D_800BE9C0;
extern u8 D_80089470[];
extern u8 D_800DCC10[];
extern u8 *D_800BE628;
extern u8 *D_800DC2A0[];
extern s32 D_80082FA0;
void func_100043B4(s32 *, u32);

typedef struct {
    u8 pad0[0x104];
    s32 entries[4];
    s32 trailing;
} ResourceOwner183640;


typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad0[0x10];
    u8 flags;
    s8 first, second;
    u8 pad13[3];
    s16 remaining;
    u8 pad18[0x2B];
    u8 alpha;
    u8 pad44[0x20];
    s16 fadeStart, fadeRate;
    u8 *linked;
} ResourceCallback151572D0;
extern s32 (*D_8008AD90[])(u8 *);
extern s32 (*D_8008ADA0[])(u8 *);
void func_1503F4B0(u8 *);


void func_150A8050(f32 matrix[4][4], f32, f32, f32);
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad0[0x54]; f32 position[3]; u8 pad60[0x1c];
    f32 matrix[2][4][4]; u8 padfc[0x24]; f32 params[4];
} ResourceMatrixView;


extern f32 D_800BE9A8;
typedef struct { f32 x, y, z; } ResourceMotionVector;
typedef struct {
    ResourceMotionVector angle; f32 scale;
    ResourceMotionVector velocity; ResourceMotionVector angularVelocity;
    f32 accelerationY, damping; u8 flags;
} ResourceMotionParameters;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 pad0[0x54]; ResourceMotionVector position; u8 pad60[0xC0];
    ResourceMotionParameters parameters;
} ResourceMotionView;

/* Non-matching placeholders for the text-only asm slice asm/183640.s. */

s32 func_151D5E30();
void func_15157DEC(u8 *, void *);
void func_15169260(s32, s32, s32, u8);
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    ResourceMotionVector position, direction;
    f32 startSpeed, endSpeed;
    u8 startColor[4], endColor[4], flags, retained29;
    s16 remaining;
    u16 material, retained2E;
    f32 width;
    u8 alpha, retained35;
    s16 fadeStart, fadeRate;
    u8 retained3A[2];
} TaperedResourcePacket15156190;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 prefix[0x10];
    ResourceMotionVector start, startVelocity, end, endVelocity;
    u8 flags, retained41;
    s16 remaining;
    u16 material, retained46;
    f32 width;
    u8 alpha, retained4D;
    s16 fadeStart, fadeRate;
    u8 retained52[6];
    Vtx vertexTemplate[3];
    Vtx *buffers[4];
} TaperedResource15156190;
void *func_15167A68(s32, s32, s32, s32, u8, u8);


extern u8 D_800A6060[];

/* Create a type 44/83 tapered resource, preserving uninitialized template bytes. */
void *func_15156190(void *packet, u8 kind,
                   s32 extraBytes, u8 slot, s32 context) {
    TaperedResource15156190 *resource;
    Vtx *vertices;
    s32 type;
    ResourceMotionVector position;

#define TAPERED_PACKET ((const TaperedResourcePacket15156190 *)packet)
    switch (kind) {
    case 0: type = 44; break;
    case 1: type = 83; break;
    default: type = 44; break;
    }
    resource = func_15167A68(type, context, (u32)extraBytes + 0x98, 1, slot, 1);
    if (resource == NULL) return NULL;

    /* The tip takes the end color. The two base vertices share the start color. */
    vertices = resource->vertexTemplate;
    vertices[0].v.flag = 0;
    vertices[0].v.cn[0] = TAPERED_PACKET->endColor[0];
    vertices[0].v.cn[1] = TAPERED_PACKET->endColor[1];
    vertices[0].v.cn[2] = TAPERED_PACKET->endColor[2];
    vertices[0].v.cn[3] = TAPERED_PACKET->endColor[3];
    vertices[0].v.tc[0] = 0;
    vertices[0].v.tc[1] = 0;
    vertices[1].v.flag = 0;
    vertices[1].v.cn[0] = TAPERED_PACKET->startColor[0];
    vertices[1].v.cn[1] = TAPERED_PACKET->startColor[1];
    vertices[1].v.cn[2] = TAPERED_PACKET->startColor[2];
    vertices[1].v.cn[3] = TAPERED_PACKET->startColor[3];
    vertices[2].v.flag = 0;
    vertices[2].v.cn[0] = TAPERED_PACKET->startColor[0];
    vertices[2].v.cn[1] = TAPERED_PACKET->startColor[1];
    vertices[2].v.cn[2] = TAPERED_PACKET->startColor[2];
    vertices[2].v.cn[3] = TAPERED_PACKET->startColor[3];

    position = TAPERED_PACKET->position;
    resource->end = position;
    resource->start = position;
    resource->startVelocity.x = TAPERED_PACKET->direction.x * TAPERED_PACKET->startSpeed;
    resource->startVelocity.y = TAPERED_PACKET->direction.y * TAPERED_PACKET->startSpeed;
    resource->startVelocity.z = TAPERED_PACKET->direction.z * TAPERED_PACKET->startSpeed;
    resource->endVelocity.x = TAPERED_PACKET->direction.x * TAPERED_PACKET->endSpeed;
    resource->endVelocity.y = TAPERED_PACKET->direction.y * TAPERED_PACKET->endSpeed;
    resource->endVelocity.z = TAPERED_PACKET->direction.z * TAPERED_PACKET->endSpeed;
    resource->flags = TAPERED_PACKET->flags;
    resource->remaining = TAPERED_PACKET->remaining;
    resource->material = TAPERED_PACKET->material;
    resource->width = TAPERED_PACKET->width;
    resource->alpha = TAPERED_PACKET->alpha;
    resource->fadeStart = TAPERED_PACKET->fadeStart;
    resource->fadeRate = TAPERED_PACKET->fadeRate;
#undef TAPERED_PACKET

    bzero(resource->buffers, 16);
    return resource;
}

void func_15156388(void *arg0, u8 arg1, s32 arg2) {
    func_15156190(arg0, arg1, arg2, 0xFF, 0);
}

extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
void func_1516972C(struct102 *);
/* Partial view of the type 44/83 resource initialized by func_15156190. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 prefix[0x10];
    f32 x,y,z,dx,dy,dz;
    f32 u,v,w,du,dv,dw;
    u8 flags,pad41;
    s16 remaining;
    u8 pad44[8];
    u8 alpha,pad4D;
    s16 fadeStart,fadeRate;
} ResourceMotion183640;

/* Update wrapped lifetime, six motion components and optional alpha fade. */
void func_151563B8(struct102 *object) {
    ResourceMotion183640 *state = (ResourceMotion183640 *)object;
    s32 expired = 0;
    if (state->flags & 1) {
        /* Match SUBU and the original signed-halfword store/reload. */
        state->remaining = (s16)((u32)state->remaining - (u32)D_800BE9E4);
        if (state->remaining < 0) expired = 1;
    }
    if (!expired) {
        state->x += state->dx*D_800BE9A4;
        state->y += state->dy*D_800BE9A4;
        state->z += state->dz*D_800BE9A4;
        state->u += state->du*D_800BE9A4;
        state->v += state->dv*D_800BE9A4;
        state->w += state->dw*D_800BE9A4;
        if (state->flags & 8) {
            if (state->remaining < state->fadeStart) {
                /* Narrow before comparing; negative results wrap into the byte. */
                s16 alpha = state->remaining*state->fadeRate;
                if (alpha < state->alpha) state->alpha = (u8)alpha;
            }
        }
    }
    if (expired) func_1516972C(object);
}


typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 prefix[0x10];
    ResourceMotionVector start, startVelocity;
    ResourceMotionVector end, endVelocity;
    u8 flags, retained41;
    s16 remaining;
    u16 material;
    u8 retained46[2];
    f32 width;
    u8 alpha, retained4D[11];
    Vtx vertexTemplate[3];
    Vtx *buffers[4];
} TaperedTriangleOwner151564F8;
extern u32 D_800A4AC8[];
extern struct108 *D_800DBFF0;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
void *memcpy(void *, const void *, size_t);
f32 sqrtf(f32);

Gfx *func_151564F8(Gfx *output, TaperedTriangleOwner151564F8 *owner, s16 view) {
    f32 length;
    struct17 delta, ray, offset;
    struct17 *camera;
    f32 magnitude;
    u8 sync;
    s16 flags;
    u32 renderFlags;
    Vtx *cursor;
    u8 materialLow, materialHigh, fresh;
    f32 scale;

    func_151D5D60(owner->buffers, view, 0x30, &cursor, &fresh);
    if (fresh) {
        memcpy(owner->buffers[view], owner->vertexTemplate, 0x30);
        memcpy((u8 *)owner->buffers[view] + 0x30, owner->vertexTemplate, 0x30);
    }
    camera = (struct17 *)&D_800DBFF0[view].unk2F8;
    sync = 1;
    flags = owner->flags & 6;
    materialHigh = (owner->material & 0xFF00) >> 8;
    materialLow = owner->material;
    renderFlags = 0;
    if (flags & 2) renderFlags = 0x200;
    if (flags & 4) renderFlags |= 0x400;
    output = func_15142B7C(output, (renderFlags | 5) | 0x200000, 0x1F0600);
    output = func_15142C10(output, 0, 0, 0, owner->alpha, &sync);
    output = func_15142CF0(output, 0, 0, 0, 0, 0, 0, &sync);
    output = func_1513F4E4(output, materialHigh, &sync);
    output = func_15142FBC(output, 0x82CA0,
        D_800A4AC8[materialLow * 2] | D_800A4AC8[materialLow * 2 + 1], &sync);

    delta.unk0 = owner->start.x - owner->end.x;
    delta.unk4 = owner->start.y - owner->end.y;
    delta.unk8 = owner->start.z - owner->end.z;
    ray.unk0 = owner->start.x - camera->unk0;
    ray.unk4 = owner->start.y - camera->unk4;
    ray.unk8 = owner->start.z - camera->unk8;
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        length = sqrtf(magnitude);
        scale = owner->width / length;
        offset.unk0 = offset.unk0 * scale;
        offset.unk4 = offset.unk4 * scale;
        offset.unk8 = offset.unk8 * scale;
    }
    cursor[0].v.ob[0] = (s32)owner->end.x;
    cursor[0].v.ob[1] = (s32)owner->end.y;
    cursor[0].v.ob[2] = (s32)owner->end.z;
    cursor[1].v.ob[0] = (s32)(owner->start.x + offset.unk0);
    cursor[1].v.ob[1] = (s32)(owner->start.y + offset.unk4);
    cursor[1].v.ob[2] = (s32)(owner->start.z + offset.unk8);
    cursor[2].v.ob[0] = (s32)(owner->start.x - offset.unk0);
    cursor[2].v.ob[1] = (s32)(owner->start.y - offset.unk4);
    cursor[2].v.ob[2] = (s32)(owner->start.z - offset.unk8);
    gSPVertex(output++, cursor, 3, 0);
    gSP1Triangle(output++, 0, 1, 2, 0);
    return output;
}

typedef struct {
    ResourceMotionVector position;
    s16 countBase, countRange;
    s16 firstAngleBase, secondAngleBase, firstAngleRange, secondAngleRange;
    f32 firstValueBase, firstValueRange, secondValueBase, secondValueRange;
    u8 copiedBytes[9];
    u8 retained31;
    s16 shortBase, shortRange;
    u16 fixed36;
    f32 floatBase, floatRange;
    u8 byteBase, byteRange;
    s16 fixed42, fixed44;
    u8 wideKind, radialKind;
    u16 radialModel;
    u8 retained4A[2];
    u32 command, zero50;
    s16 duration;
    u8 retained56[2];
    u32 zero58, zero5C;
    u8 colorBytes[9];
    u8 retained69[3];
    f32 value6C, value70;
    s16 fixed74, fixed76, fixed78;
    u8 retained7A[2];
    f32 value7C;
    u32 flags;
    u8 field84, field85;
    s8 field86, field87;
    u8 mode, field89, field8A, field8B, field8C;
} PointEffectDescriptor15156D24;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    f32 first, second;
} PointValuePair151568F8;

typedef struct {
    s16 countBase;
    s16 countRange;
    ResourceMotionVector origin;
    s16 firstAngleBase;
    s16 secondAngleBase;
    s16 firstAngleRange;
    s16 secondAngleRange;
    f32 firstValueBase;
    f32 firstValueRange;
    f32 secondValueBase;
    f32 secondValueRange;
    u8 copiedBytes[9];
    u8 private31;
    s16 shortBase;
    s16 shortRange;
    u16 fixed36;
    f32 floatBase;
    f32 floatRange;
    u8 byteBase;
    u8 byteRange;
    s16 fixed42;
    s16 fixed44;
    u8 kind;
    u8 privateTail47;
} WidePacket151568F8;

typedef struct {
    u32 command, zero04;
    u16 model;
    s16 duration;
    u32 zero0C, zero10;
    u8 colorBytes[9], kind;
    s16 fixed1E, fixed20, fixed22;
    f32 value24;
    PointValuePair151568F8 values;
    ResourceMotionVector position;
    u8 retained3C[12];
    ResourceMotionVector direction;
    f32 zero54;
    u32 flags;
    u8 retained5C[4];
    u8 field60, field61;
    s8 field62, field63;
    u8 retained64[12];
} RadialPacket151568F8;
void func_151539B4(WidePacket151568F8 *, u8);
void *func_15130374(void *, u8, s32, u8, s32);

/* Emit the wide packet before reading and submitting the radial fields. */
void *func_151568F8(PointEffectDescriptor15156D24 *input, u8 slot) {
    WidePacket151568F8 wide;
    RadialPacket151568F8 radial;

    wide.countBase = input->countBase;
    wide.countRange = input->countRange;
    wide.origin = input->position;
    wide.firstAngleBase = input->firstAngleBase;
    wide.firstAngleRange = input->firstAngleRange;
    wide.secondAngleBase = input->secondAngleBase;
    wide.secondAngleRange = input->secondAngleRange;
    wide.firstValueBase = input->firstValueBase;
    wide.firstValueRange = input->firstValueRange;
    wide.secondValueBase = input->secondValueBase;
    wide.secondValueRange = input->secondValueRange;
    wide.copiedBytes[0] = input->copiedBytes[0];
    wide.copiedBytes[1] = input->copiedBytes[1];
    wide.copiedBytes[2] = input->copiedBytes[2];
    wide.copiedBytes[3] = input->copiedBytes[3];
    wide.copiedBytes[4] = input->copiedBytes[4];
    wide.copiedBytes[5] = input->copiedBytes[5];
    wide.copiedBytes[6] = input->copiedBytes[6];
    wide.copiedBytes[7] = input->copiedBytes[7];
    wide.copiedBytes[8] = input->copiedBytes[8];
    wide.shortBase = input->shortBase;
    wide.shortRange = input->shortRange;
    wide.fixed36 = input->fixed36;
    wide.floatBase = input->floatBase;
    wide.floatRange = input->floatRange;
    wide.byteBase = input->byteBase;
    wide.byteRange = input->byteRange;
    wide.fixed42 = input->fixed42;
    wide.fixed44 = input->fixed44;
    wide.kind = input->wideKind;
    func_151539B4(&wide, slot);

    radial.kind = input->radialKind;
    radial.model = input->radialModel;
    radial.zero04 = input->zero50;
    radial.command = input->command;
    radial.zero0C = input->zero58;
    radial.zero10 = input->zero5C;
    radial.colorBytes[0] = input->colorBytes[0];
    radial.colorBytes[1] = input->colorBytes[1];
    radial.colorBytes[2] = input->colorBytes[2];
    radial.colorBytes[3] = input->colorBytes[3];
    radial.colorBytes[4] = input->colorBytes[4];
    radial.colorBytes[5] = input->colorBytes[5];
    radial.colorBytes[6] = input->colorBytes[6];
    radial.position = input->position;
    radial.flags = input->flags;
    radial.colorBytes[7] = input->colorBytes[7];
    radial.colorBytes[8] = input->colorBytes[8];
    radial.field62 = input->field86;
    radial.field63 = input->field87;
    radial.fixed1E = input->fixed74;
    radial.fixed20 = input->fixed76;
    radial.field60 = input->field84;
    radial.field61 = input->field85;
    radial.fixed22 = input->fixed78;
    radial.value24 = input->value7C;
    radial.duration = input->duration;
    /* The original copies these adjacent float payloads with integer words. */
    radial.values = *(PointValuePair151568F8 *)&input->value6C;
    radial.direction.x = radial.direction.y = radial.direction.z = radial.zero54 = 0.0f;
    return func_15130374(&radial, input->mode, 0, slot, 0);
}

typedef struct {
    f32 x, y, z;
    u32 retained0C;
} ResourceEffectPoint15156B54;
extern ResourceEffectPoint15156B54 D_800DCA30[3][10];
s32 func_150ADA20(void);
void func_15156D24(ResourceEffectPoint15156B54 *, u8);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Submit an effect at a registered point when the wrapped timer expires. */
void func_15156B54(u8 *owner) {
    s32 group;
    s32 index;
    ResourceEffectPoint15156B54 *row;
    Header header;
    Header2 position;
    ResourceEffectPoint15156B54 *point;
    s16 *range;
    f32 x, y, z;
    u32 random;

    *(s16 *)(owner + 0x2C) =
        (s16)((u32)*(s16 *)(owner + 0x2C) - (u32)D_800BE9E4);
    if (*(s16 *)(owner + 0x2C) < 0) {
        group = (u32)func_150ADA20() % 3;
        index = (u32)func_150ADA20() % 10;
        row = D_800DCA30[group];
        if (row[index].x != 0.0f && row[index].y != 0.0f && row[index].z != 0.0f) {
            point = &row[index];
            func_15156D24(point, owner[0xC]);
            header.unk0 = 3;
            header.unk1 = -1;
            header.unk2 = (u32)func_150ADA20() % 11 + 5;
            header.unk4 = 0;
            /* pad5 is left untouched: the consumer copies all six header bytes. */
            /* Providers may change the public point and owner fields. */
            x = point->x;
            y = point->y;
            z = point->z;
            position.unk0 = (s32)x;
            position.unk4 = (s32)y;
            position.unk8 = (s32)z;
            random = (u32)func_150ADA20();
            func_151602C0(&header, &position, random % 156 + 100,
                         255, 255, 255, 255, 0, 0, owner[0xC], owner[1]);
        }
        range = (s16 *)(owner + 0x28);
        random = (u32)func_150ADA20();
        range[2] = random % (range[1] + 1) + range[0];
    }
}

extern f32 D_800A6040, D_800A6044, D_800A6048, D_800A604C, D_800A6050;
f32 func_150ADA68(void);
void *memcpy(void *, const void *, size_t);

/* Build the paired wide/radial descriptor for the registered point. */
void func_15156D24(ResourceEffectPoint15156B54 *point, u8 slot) {
    PointEffectDescriptor15156D24 descriptor;

    memcpy(&descriptor.position, point, sizeof(descriptor.position));
    descriptor.secondValueBase = descriptor.secondValueRange = D_800A6040;
    descriptor.firstValueBase = D_800A6044;
    descriptor.firstValueRange = D_800A6048;
    descriptor.copiedBytes[1] = 255;
    descriptor.countBase = 10;
    descriptor.countRange = 30;
    descriptor.secondAngleBase = -63;
    descriptor.secondAngleRange = 128;
    descriptor.firstAngleRange = 255;
    descriptor.colorBytes[4] = 255;
    descriptor.field8A = 255;
    descriptor.copiedBytes[0] = 255;
    descriptor.field8B = 255;
    descriptor.colorBytes[5] = 255;
    descriptor.colorBytes[6] = 255;
    descriptor.copiedBytes[2] = 255;
    descriptor.field8C = 255;
    descriptor.copiedBytes[3] = 255;
    descriptor.copiedBytes[4] = 255;
    descriptor.copiedBytes[5] = 255;
    descriptor.copiedBytes[6] = 255;
    descriptor.copiedBytes[7] = 255;
    descriptor.copiedBytes[8] = 9;
    descriptor.firstAngleBase = 0;
    descriptor.shortBase = 5;
    descriptor.shortRange = 10;
    descriptor.fixed36 = 0x1601;
    descriptor.floatBase = D_800A604C;
    descriptor.floatRange = D_800A6050;
    descriptor.byteBase = 100;
    descriptor.byteRange = 155;
    descriptor.fixed42 = 4;
    descriptor.fixed44 = 63;
    descriptor.wideKind = 0;
    descriptor.radialKind = 43;
    descriptor.radialModel = 0x1A01;
    descriptor.command = 0x200005;
    descriptor.zero50 = 0;
    descriptor.duration = (u32)func_150ADA20() % 3 + 7;
    descriptor.zero58 = 0;
    descriptor.zero5C = 0;
    descriptor.colorBytes[0] = 255;
    descriptor.colorBytes[1] = 255;
    descriptor.colorBytes[2] = 255;
    descriptor.colorBytes[3] = 255;
    /* Retail consumes this RNG result without using its value. */
    func_150ADA20();
    descriptor.colorBytes[7] = 255;
    descriptor.colorBytes[8] = 255;
    descriptor.value6C = descriptor.value70 = func_150ADA68() * 150.0f + 196.0f;
    descriptor.fixed74 = 4;
    descriptor.fixed76 = 63;
    descriptor.fixed78 = 22;
    descriptor.value7C = 1.25f;
    descriptor.flags = 0xE01;
    if (func_150ADA20() & 1) descriptor.flags |= 0x40;
    if (func_150ADA20() & 1) descriptor.flags |= 0x80;
    descriptor.field84 = 4;
    descriptor.field85 = 4;
    descriptor.field86 = -1;
    descriptor.field87 = -1;
    descriptor.mode = 1;
    descriptor.field89 = 1;
    func_151568F8(&descriptor, slot);
}

void func_15156F94(u8 *arg0) {
    func_151D5E30(arg0 + 0x88, arg0);
}

s32 func_15156FB8(s32 arg0) {
    func_15156F94(arg0);
    func_15169804(arg0);
}

s32 func_15156FE4(s32 arg0) {
    func_15156F94(arg0);
    func_15169824(arg0);
}

void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_1503F62C(s32, s32, u8 **, u8 *, u8 **, u8 **, u8 **);
void func_1503F5B8(u8 *, s32, s32, f32, f32, s32);
u8 *func_1515D480(s32);
u8 *func_1515D440(void);

/* Allocate the descriptor resource, attach its matrices and optional buffers. */
s32 func_15157010(s32 descriptorWord, s32 selector, f32 scale, s32 bufferRecords,
                   s32 value118, s32 extraBytes, u8 mode, s32 owner) {
    u8 *node;
    u8 *cursor;
    f32 (*firstMatrix)[4];
    f32 (*secondMatrix)[4];
    s32 kind = 0x36;
    s32 index;
    s32 flags = *(u8 *)descriptorWord;

    if (flags & 0x80) {
        kind = 0x5B;
    } else if (flags & 0x10) {
        kind = 0x4C;
    }
    node = func_15167A68(kind, owner, extraBytes + 0x120, 1, mode, 1);
    if (node == NULL) return 0;
    memcpy(node + 0x10, (void *)descriptorWord, 0x58);
    func_1503F62C(*(s32 *)(node + 0x18), *(s32 *)(node + 0x1C),
        (u8 **)(node + 0x6C), node + 0x70, (u8 **)(node + 0x74),
        (u8 **)(node + 0x78), (u8 **)(node + 0x68));
    firstMatrix = (f32 (*)[4])(node + 0x7C);
    guMtxIdentF(firstMatrix);
    secondMatrix = (f32 (*)[4])(node + 0xBC);
    guMtxIdentF(secondMatrix);
    *(f32 (**)[4])(*(u8 **)(node + 0x68) + 0x3E0) = firstMatrix;
    *(f32 (**)[4])(*(u8 **)(node + 0x68) + 0x3E4) = secondMatrix;
    func_1503F5B8(*(u8 **)(node + 0x68), 1, selector, scale, 0.0f, 0);
    *(s32 *)(node + 0xFC) = bufferRecords;
    *(s32 *)(node + 0x118) = value118;
    node[0x100] = 0;
    cursor = node;
    index = 0;
    do {
        index++;
        cursor += 4;
        *(s32 *)(cursor + 0x100) = 0;
    } while (index < 4);
    *(s32 *)(node + 0x114) = 0;
    if (bufferRecords != 0) {
        cursor = node;
        index = 0;
        if (D_80082FA0 >= 0) {
            do {
                *(u8 **)(cursor + 0x104) = func_1515D480(bufferRecords);
                index++;
                cursor += 4;
            } while (index <= D_80082FA0);
        }
        *(u8 **)(node + 0x114) = func_1515D440();
    }
    return (s32)node;
}

void func_151571C4(ResourceOwner183640 *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (arg0->entries[i]) {
            func_100043B4(arg0->entries[i], 4);
        }
    }
    if (arg0->trailing != NULL) {
        func_100043B4(arg0->trailing, 4);
    }
}

void func_15157248(u8 *arg0) {
    func_151571C4(arg0);
    func_1518CA04(*(s32 *) (arg0 + 0x18));
    func_1503F7B8(*(s32 *) (arg0 + 0x68));
    func_15169804(arg0);
}

void func_1515728C(u8 *arg0) {
    func_151571C4(arg0);
    func_1518CA04(*(s32 *) (arg0 + 0x18));
    func_1503F7B8(*(s32 *) (arg0 + 0x68));
    func_15169824(arg0);
}

/* Update resource lifetime and callbacks; release expired records. */
void func_151572D0(struct102 *object) {
    ResourceCallback151572D0 *state = (ResourceCallback151572D0 *)object;
    u8 expired = 0;
    if (state->flags & 1) {
        state->remaining = (s16)((u32)state->remaining - (u32)D_800BE9E4);
        if (state->remaining < 0) expired = 1;
    }
    if (!expired) {
        if (state->first != -1) {
            if (!D_8008AD90[state->first]((u8 *)object)) expired = 1;
        }
        if (state->second != -1) {
            if (!D_8008ADA0[state->second]((u8 *)object)) expired = 1;
        }
    }
    if (!expired) func_1503F4B0(state->linked);
    if (!expired && (state->flags & 0x20)) {
        if (state->remaining < state->fadeStart) {
            s32 alpha = state->remaining * state->fadeRate;
            if (alpha < state->alpha) state->alpha = (u8)alpha;
        }
    }
    if (expired) func_1516972C(object);
}

typedef struct {
    u8 retained00[2];
    s16 viewMask;
} ModelVisibility15157420;
typedef struct {
    u8 retained00[0x3E8];
    void *pages[4];
} ModelAttachment15157420;
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 retained00[0x10];
    u8 flags, retained11[2];
    s8 beforeDraw, afterDraw;
    u8 retained15[11];
    u32 textureFlags, renderFlags0, renderFlags1, textureIndex;
    u8 retained30[3], material;
    u32 textureFlags0, textureFlags1;
    s8 environmentMode, primitiveMode;
    u8 retained3E[2], colors[8], retained48[4];
    u8 *lightingActor;
    u8 lightingSlot, lightingMode, retained52[2];
    struct17 lightingPosition;
    ModelVisibility15157420 *visibility;
    u8 retained64[4];
    ModelAttachment15157420 *attachment;
    Gfx **displayLists;
    u8 displayListCount, retained71[3];
    void *vertexSegment;
    u8 retained78[0x84];
    u8 lightingDescriptor[0x24];
} ModelResource15157420;
extern Gfx *(*D_8008ADBC[])(Gfx *, void *, s16, u8 *, u8 *);
extern Gfx *(*D_8008ADCC[])(Gfx *, void *, s16, u8 *);
extern Gfx D_80083740[], D_800838C0[], D_80083A40[], D_80083BC0[];
/* The retail caller passes each signed mode as a full o32 argument word. */
void func_151441A4(s16 *, s16 *, s16 *, s16 *,
                  u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
void func_151442FC(s16 *, s16 *, s16 *, s16 *,
                  u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
Gfx *func_151462C8(Gfx *, void *, u8, u8 *, u8, s16, struct17 *, u8, s32);

/* Run optional callbacks around the resource's state and display lists. */
Gfx *func_15157420(Gfx *output, ModelResource15157420 *owner, s16 view) {
    s32 index;
    u8 sync = 1;
    s16 environmentR, environmentG, environmentB, environmentA;
    s16 primitiveR, primitiveG, primitiveB, primitiveA;
    u8 accepted;

    if (owner->beforeDraw != -1) {
        output = D_8008ADBC[owner->beforeDraw](output, owner, view, &sync, &accepted);
        if (accepted == 0) return output;
    }
    if ((owner->flags & 8) && owner->visibility != NULL) {
        if (!(owner->visibility->viewMask & (1 << view))) return output;
    }
    output = func_15142B7C(output, owner->renderFlags0, owner->renderFlags1);
    func_151441A4(&environmentR, &environmentG, &environmentB, &environmentA,
        owner->colors[0], owner->colors[1], owner->colors[2], owner->colors[3],
        owner->colors[4], owner->colors[5], owner->colors[6], owner->colors[7],
        255, owner->environmentMode);
    func_151442FC(&primitiveR, &primitiveG, &primitiveB, &primitiveA,
        owner->colors[0], owner->colors[1], owner->colors[2], owner->colors[3],
        owner->colors[4], owner->colors[5], owner->colors[6], owner->colors[7],
        255, owner->primitiveMode);
    output = func_15142C10(output, primitiveR, primitiveG, primitiveB, primitiveA, &sync);
    output = func_15142CF0(output, 0, 0, environmentR, environmentG, environmentB, environmentA, &sync);
    output = func_1513F4E4(output, owner->material, &sync);
    output = func_15142FBC(output, owner->textureFlags | 0x82C00 | owner->textureFlags0 | owner->textureFlags1,
        D_800A4AC8[owner->textureIndex * 2 + 1] | D_800A4AC8[owner->textureIndex * 2], &sync);
    if (owner->flags & 2) {
        output = func_151462C8(output, owner->lightingDescriptor,
            owner->lightingMode, owner->lightingActor, owner->lightingSlot, view,
            &owner->lightingPosition, (owner->flags & 4) ? 1 : 0, 0);
    }
    gDPPipeSync(output++);
    gDPSetFogColor(output++, 0, 0, 0, 255);
    gSPSegment(output++, 3, owner->attachment->pages[D_800BE9C0]);
    gSPSegment(output++, 1, owner->vertexSegment);
    if (owner->colors[3] < 255 || owner->colors[7] < 255) {
        gSPSegment(output++, 8, (owner->flags & 0x40) ? D_80083A40 : D_80083740);
    } else {
        gSPSegment(output++, 8, (owner->flags & 0x40) ? D_80083BC0 : D_800838C0);
    }
    for (index = 0; index < owner->displayListCount; index++) {
        gSPDisplayList(output++, owner->displayLists[index]);
    }
    if (owner->afterDraw != -1) {
        output = D_8008ADCC[owner->afterDraw](output, owner, view, &sync);
    }
    return output;
}

s32 func_15157860(u8 *arg0) {
    struct {
        u8 pad[0x7C];
        f32 matrices[1][4][4];
    } *ptr = (void *) arg0;

    guMtxIdentF(ptr->matrices[D_800BE9C0]);
    return 1;
}

/* Note 533: descriptor-copy allocation wrapper. */
s32 func_15157898(s32 arg0, void *arg1, s32 arg2, f32 arg3, s32 arg4,
                   s32 arg5, u8 *arg6, u8 arg7, s32 arg8) {
    s32 result;

    result = func_15157010(arg0, arg2, arg3, arg4, arg5,
                           (s32) (arg6 + 0x38), arg7, arg8);
    if (result == 0) {
        return 0;
    }
    memcpy((void *) (result + 0x120), arg1, 0x38);
    return result;
}

/* Build the selected resource matrix and apply position and scale. */
s32 func_15157918(u8 *object) {
    ResourceMatrixView *view = (void *)object;
    f32 *params = view->params;
    func_150A8050(view->matrix[D_800BE9C0], view->params[0], view->params[1], view->params[2]);
    view->matrix[D_800BE9C0][3][0] = view->position[0];
    view->matrix[D_800BE9C0][3][1] = view->position[1];
    view->matrix[D_800BE9C0][3][2] = view->position[2];
    view->matrix[D_800BE9C0][0][0] *= params[3];
    view->matrix[D_800BE9C0][0][1] *= params[3];
    view->matrix[D_800BE9C0][0][2] *= params[3];
    view->matrix[D_800BE9C0][1][0] *= params[3];
    view->matrix[D_800BE9C0][1][1] *= params[3];
    view->matrix[D_800BE9C0][1][2] *= params[3];
    view->matrix[D_800BE9C0][2][0] *= params[3];
    view->matrix[D_800BE9C0][2][1] *= params[3];
    view->matrix[D_800BE9C0][2][2] *= params[3];
    return 1;
}

/* Integrate resource motion, damping, and angular velocity. */
s32 func_15157AA8(u8 *object) {
    ResourceMotionParameters *state = (void *)(object + 0x120);
    ResourceMotionVector previous;
    u32 ticks;
    f32 accelerationX, accelerationY, accelerationZ;
    /* Snapshot velocity before per-tick damping and vertical acceleration. */
    if (state->flags & 1) {
        previous = state->velocity;
        if (state->flags & 8) {
            ticks = (u32)D_800BE9E4;
            while (ticks != 0) {
                state->velocity.x *= state->damping;
                state->velocity.z *= state->damping;
                ticks--;
            }
        }
        if (state->flags & 4) {
            state->velocity.y += state->accelerationY * D_800BE9A4;
            accelerationY = state->accelerationY;
        } else {
            accelerationY = 0.0f;
        }
        accelerationX = (state->velocity.x - previous.x) * D_800BE9A8;
        accelerationZ = (state->velocity.z - previous.z) * D_800BE9A8;
        ((ResourceMotionView *)object)->position.x +=
            (previous.x + (0.5f * accelerationX) * D_800BE9A4) * D_800BE9A4;
        ((ResourceMotionView *)object)->position.y +=
            (previous.y + (0.5f * accelerationY) * D_800BE9A4) * D_800BE9A4;
        ((ResourceMotionView *)object)->position.z +=
            (previous.z + (0.5f * accelerationZ) * D_800BE9A4) * D_800BE9A4;
    }
    if (state->flags & 2) {
        state->angle.x += state->angularVelocity.x * D_800BE9A4;
        state->angle.y += state->angularVelocity.y * D_800BE9A4;
        state->angle.z += state->angularVelocity.z * D_800BE9A4;
    }
    return 1;
}

void func_15157D88(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x4C), (s32) (arg0 + 0x50), (s32) arg0);
}

s32 func_15157DC8(u8 *arg0) {
    func_15157DEC(arg0, arg0 + 0x120);
    return 1;
}

void func_150A8050(f32 [4][4], f32, f32, f32);
/* Five scalar parameters: both a caller-local structure and embedded storage. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    f32 angleX, angleY, angleZ;
    f32 scaleXZ, scaleY;
} ResourceTransform183640;

/* Partial resource view with its two 64-byte matrix pages. */
typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 prefix[0x54];
    f32 x, y, z;
    u8 pad60[0x1C];
    f32 matrices[2][4][4];
} ResourceMatrix183640;

/* Rebuild the selected page; keep page and scale reloads after each store. */
void func_15157DEC(u8 *object, void *parameters) {
    ResourceMatrix183640 *state = (ResourceMatrix183640 *)object;
    ResourceTransform183640 *transform = (ResourceTransform183640 *)parameters;
    func_150A8050(state->matrices[D_800BE9C0], transform->angleX, transform->angleY, transform->angleZ);
    state->matrices[D_800BE9C0][3][0] = state->x;
    state->matrices[D_800BE9C0][3][1] = state->y;
    state->matrices[D_800BE9C0][3][2] = state->z;
    state->matrices[D_800BE9C0][0][0] *= transform->scaleXZ;
    state->matrices[D_800BE9C0][0][1] *= transform->scaleXZ;
    state->matrices[D_800BE9C0][0][2] *= transform->scaleXZ;
    state->matrices[D_800BE9C0][1][0] *= transform->scaleY;
    state->matrices[D_800BE9C0][1][1] *= transform->scaleY;
    state->matrices[D_800BE9C0][1][2] *= transform->scaleY;
    state->matrices[D_800BE9C0][2][0] *= transform->scaleXZ;
    state->matrices[D_800BE9C0][2][1] *= transform->scaleXZ;
    state->matrices[D_800BE9C0][2][2] *= transform->scaleXZ;
}


Gfx *func_15157F80(Gfx *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    gSPMatrix(arg0++, D_80089470, 2);
    gSPMatrix(arg0++, D_800DCC10 + arg2 * 0x40, 6);
    *arg4 = 1;
    return arg0;
}

Gfx *func_15157FE8(Gfx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    gSPMatrix(arg0++, (u32)D_800BE628 + arg2 * 0x180 + D_800BE9C0 * 0x40 + 0x100,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(arg0++, D_800DC2A0[D_800BE9C0] + arg2 * 0x40,
              G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
    return arg0;
}

void func_15158078(s32 arg0, u8 arg1) {
    func_15169260((s32) D_800A6060, 3, arg0, arg1);
}
