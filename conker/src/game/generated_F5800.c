#include <ultra64.h>
#include "game/effect_motion.h"
extern f32 D_800BE9A4;
extern s32 D_800BE4E0;
s32 func_150ADA20(void);
void func_150CDB6C(s32 value);


/* Restored functions and remaining placeholders for asm/F5800.s. */

typedef struct { u8 group, pad1; s8 direction; u8 pad3; s16 position, current, target; } MotionEntry150C8350;
extern u8 D_800BE9A0;
extern s32 D_800BE9E4;
/* Advance ten motion records and reflect positions at both limits. */
void func_150C8350(void) {
    s32 stepSign;
    s32 offset, current, target, desired, difference, magnitude, step;
    MotionEntry150C8350 *entry;
    for (offset = 0; offset < 10; offset++) {
        entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
        current = entry->current;
        target = entry->target;
        if (current != target) {
            desired = target;
            if (current < 0) desired = -target;
            difference = desired - current;
            step = (s32)((u32)D_800BE9E4 << 4);
            magnitude = difference < 0 ? -difference : difference;
            if (magnitude < step) {
                entry->current = desired;
                entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
                current = entry->current;
            } else {
                stepSign = difference < 0 ? -1 : 1;
                entry->current = (s32)((u32)current + (u32)step * stepSign);
                entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
                current = entry->current;
            }
        }
        entry->position += current * entry->direction * D_800BE9A0;
        entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
        if (entry->position >= 0x500) {
            entry->position -= 0x500;
            entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
            entry->position = 0x500 - entry->position;
            entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
            entry->direction = -entry->direction;
            entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
            if (entry->position >= 0x500) entry->position = 0x4FF;
        } else if (entry->position < 0) {
            entry->position = -entry->position;
            entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
            entry->direction = -entry->direction;
            entry = ((MotionEntry150C8350 *)D_800BE4E0 + offset);
            if (entry->position < 0) entry->position = 0;
        }
    }
}

/* Advance the motion table once for the primary frame layer. */
void func_150C84F4(s32 view) {
    if (view == 0) {
        func_150C8350();
    }
}

/* Randomize ten motion targets from the selected intensity. */
void func_150C851C(s32 intensity) {
    s32 offset;
    s32 base;
    u32 span;
    s32 target;

    if (D_800BE4E0 != 0) {
        func_150CDB6C(intensity);
        span = ((intensity * 50) >> 8) + 50;
        base = (intensity * 300) >> 8;
        for (offset = 0; offset != 100; offset += 10) {
            target = base;
            target += (u32)func_150ADA20() % span;
            *(s16 *)(D_800BE4E0 + offset + 8) = target;
        }
    }
}

typedef struct { u8 group, reserved01; s8 marker; u8 reserved03; s16 choice, previous, next; } SegmentEntry150C8600;
extern s32 *D_80088810[2];
u32 func_1510D0EC(s32 resource, s32 *extent, s32 mode, s32 flags);

/* Emit ten segment bindings for the current group and clamped resource choice. */
Gfx *func_150C8600(Gfx *cursor) {
    s32 *groups[2];
    s32 index, choice, extent;
    u32 address;
    SegmentEntry150C8600 *entry;
    groups[0] = D_80088810[0];
    groups[1] = D_80088810[1];
    for (index = 0; index < 10; index++) {
        entry = (SegmentEntry150C8600 *)D_800BE4E0 + index;
        choice = entry->choice >> 8;
        if (choice < 0) choice = 0;
        if (choice >= 5) choice = 4;
        if (entry->group >= 2) {
            entry->group = 0;
            entry = (SegmentEntry150C8600 *)D_800BE4E0 + index;
        }
        address = func_1510D0EC(groups[entry->group][choice], &extent, 3, 0);
        gSPSegment(cursor++, index + 1, address);
    }
    return cursor;
}

typedef struct { u8 reserved0[0x34]; Mtx *matrices; } MatrixContext150C8730;
typedef struct { u8 reserved0[8]; f32 height; } Attachment150C8730;
typedef struct { u8 reserved0[0x84]; u16 kind; u8 reserved86[0x24A]; Attachment150C8730 *attachment; } Actor150C8730;
typedef struct {
    u8 reserved0[0x14]; f32 position[3]; u8 reserved20[0x20]; f32 rotationY;
    u8 reserved44[0x32]; s16 angle76; u8 reserved78[2]; s16 angle7A;
    u8 reserved7C[0x3C]; f32 rotationX; u8 reservedBC[8]; f32 rotationZ;
} MatrixEffect150C8730;
extern u8 D_800BE9C0;
extern f32 D_800A04F0,D_800A04F4,D_800A04F8,D_800A04FC;
void func_1503E5F8(f32 [4][4],f32 *,f32 *,f32 *,f32 *,f32 *,f32 *,f32 *,f32 *,f32 *);
MatrixEffect150C8730 *func_15073118(Actor150C8730 *,s32,s32,f32,f32,f32,f32,f32,f32,f32,s32);

/* Construct the type-0x4E effect from the attachment transform. */
s32 func_150C8730(MatrixContext150C8730 *context,Actor150C8730 *actor) {
    MatrixEffect150C8730 *effect;
    u8 buffer;
    Mtx *selected;
    Attachment150C8730 *attachment;
    u32 kind;
    s32 matrixOffset;
    s32 effectType;
    f32 matrix[4][4];
    f32 x,y,z;
    f32 sx,sy,sz;
    f32 rx,ry,rz;
    attachment = actor->attachment;
    if (attachment == 0) return 0;
    kind = actor->kind;
    if ((kind == 20 && attachment->height > 10.0f) || kind == 35) {
        buffer = D_800BE9C0;
        selected = context->matrices;
        /* Read the opposite matrix page, with page one selected only for zero. */
        matrixOffset = (buffer == 0) * sizeof(Mtx);
        selected = (Mtx *)((u8 *)selected + matrixOffset);
        guMtxL2F(matrix, selected);
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
        func_1503E5F8(matrix,&x,&y,&z,&rx,&ry,&rz,&sx,&sy,&sz);
        effectType = 0x4E;
        effect = func_15073118(actor,-1,effectType,0.0f,0.0f,0.0f,0.0f,
                             D_800A04F0,D_800A04F4,D_800A04F8,200);
        effect->position[0] = x;
        effect->position[1] = y;
        effect->position[2] = z;
        effect->rotationX = rx;
        effect->rotationY = ry;
        effect->rotationZ = rz;

        effect->angle7A = effect->angle76 = (s32)((effect->rotationY - 90.0f) * D_800A04FC);
        return 1;
    }
    return 0;
}

#include "structs.h"
typedef struct {
    struct17 point;
    s8 active, finish;
    f32 growth;
    s32 count;
    s16 lifetime, fadeStart;
    f32 fadeIn;
    s16 fadeEnd;
    f32 fadeOut, emissionRate;
    s8 emission, update;
} RingDescriptor150C88D0;
typedef struct {
    u8 reserved0[0x10]; RingDescriptor150C88D0 descriptor;
    f32 field40,field44,angleStep; s16 lifetime; u8 reserved4E[2]; f32 field50;
    u8 *field54,*field58; u8 reserved5C[0x304]; f32 (*lookup)[2]; u8 *field364;
    u8 storage[1];
} RingEffect150C88D0;
extern f32 D_800A0528;
void *func_15167A68(s32,s32,s32,s32,u8,u8);
void *memcpy(void *,const void *,unsigned int);
f32 sinf(f32); f32 cosf(f32);

/* Allocate the ring record and initialize its sine/cosine lookup table. */
void *func_150C88D0(RingDescriptor150C88D0 *descriptor,s32 extraBytes,u8 priority,s32 group) {
    RingEffect150C88D0 *effect;
    s32 index;
    s32 bands;
    s32 offset;
    f32 angle;
    f32 value;
    /* Keep extraBytes first in the IDO addition for the eight-byte lookup entries. */
    effect = func_15167A68(0x31, group, extraBytes - (0 - descriptor->count * 8)
                           + (descriptor->count * 5 << 5) + 0x408, 1, priority, 1);
    bands = 5;
    if (effect == 0) return 0;
    memcpy(&effect->descriptor,descriptor,0x30);
    effect->lookup = (f32 (*)[2])((u8 *)effect + 0x368);
    effect->field54 = (u8 *)effect + (descriptor->count << 3) + 0x368;
    effect->field58 = (u8 *)effect + (descriptor->count << 3) + (descriptor->count * bands << 4) + 0x3B8;
    /* Read the last band count before clearing fields 0x40 and 0x44. */
    effect->field364 = (u8 *)effect + (descriptor->count << 3) + (descriptor->count * bands << 5) + 0x408;
    effect->field40 = 0.0f;
    effect->field44 = 0.0f;
    effect->angleStep = D_800A0528 / effect->descriptor.count;
    effect->field50 = 0.0f;
    effect->lifetime = effect->descriptor.lifetime;
    index = 0;
    offset = 0;
    if (effect->descriptor.count > 0) {
        angle = 0.0f;
        do {
            value = sinf(angle);
            ((f32 *)((u8 *)effect->lookup + offset))[0] = value;
            value = cosf(angle);
            ((f32 *)((u8 *)effect->lookup + offset))[1] = value;
            ++index;
            offset += 8;
            angle += effect->angleStep;
        } while (index < effect->descriptor.count);
    }
    return effect;
}

#include "structs.h"
typedef struct {
    u8 reserved00[0x10]; f32 x,y,z;
    u8 flags; s8 finish; u8 reserved1E[2];
    f32 growthRate; s32 count;
    s16 lifetime,fadeStart; f32 fadeInScale;
    s16 fadeEnd; u8 reserved32[2]; f32 fadeOutScale,emissionRate;
    s8 emission,update; u8 reserved3E[2];
    f32 amplitude,radius,angleStep; s16 initialLifetime; u8 reserved4E[2]; f32 remainder;
} RingUpdate150C8A68;
typedef struct { u8 reserved00[0x380]; f32 heading; u8 reserved384[0x61C]; } RingPlayer150C8A68;

extern s32 D_80082FA4;
extern RingPlayer150C8A68 *D_800DBFF0;
extern void (*D_80088858[])(RingUpdate150C8A68 *,f32 *,u8,f32,f32);
extern void (*D_80088864[])(RingUpdate150C8A68 *,f32);
extern s32 (*D_80088860[])(RingUpdate150C8A68 *);
f32 func_151423D8(u8);
void func_1516972C(struct102 *);

/* Age and grow a ring, emit perimeter callbacks, then update or retire it.
 * Float literals retain retail bits 40C90FDB, 4B263BD7 and 3F360B61. */
void func_150C8A68(RingUpdate150C8A68 *effect) {
    s32 heading;
    u8 expired = 0;
    f32 previousRadius;
    f32 sine,cosine;
    s16 elapsed;
    u8 angle;
    f32 point[3];
    f32 *step = &D_800BE9A4;
    if (effect->flags & 1) {
        effect->lifetime -= D_800BE9E4;
        if (effect->lifetime < 0) expired = 1;
    }
    if (!expired) {
        previousRadius = effect->radius;
        effect->radius += effect->growthRate * *step;
        if (effect->fadeStart < effect->lifetime) {
            elapsed = effect->initialLifetime - effect->lifetime;
            effect->amplitude = elapsed * effect->fadeInScale;
        }
        if (effect->lifetime < effect->fadeEnd) effect->amplitude = effect->lifetime * effect->fadeOutScale;
        if (effect->emission != -1) {
            effect->remainder += (effect->emissionRate * *step) * (6.2831854820251465f * effect->radius);
            while (effect->remainder > 1.0f) {
                heading = (s32)(D_800DBFF0[D_80082FA4].heading * 0.7111111283302307f);
                angle = (u32)func_150ADA20() % 81U + heading - 40;
                sine = func_151423D8((u8)(angle - 64));
                cosine = func_151423D8(angle);
                point[0] = effect->x + sine * effect->radius;
                point[1] = effect->y;
                point[2] = effect->z + cosine * effect->radius;
                if (point[2] * point[2] + point[0] * point[0] < 10894295.0f) D_80088858[effect->emission](effect,point,angle,sine,cosine);
                effect->remainder -= 1.0f;
            }
        }
        if (effect->update != -1) D_80088864[effect->update](effect,previousRadius);
        if (effect->finish != -1 && D_80088860[effect->finish](effect) == 0) expired = 1;
    }
    if (expired) func_1516972C((struct102 *)effect);
}


/* Kind 0x31 ring draw callback. The update prefix is followed by two
 * frame buffers and the direction table built by func_150C88D0. */
typedef struct {
    RingUpdate150C8A68 ring;
    Vtx *buffers[2];
    u8 pad5C[0x304];
    f32 (*lookup)[2];
} RingDraw150C8DB8;
typedef struct {
    s32 count;
    f32 (*profile)[2];
} RingProfile150C8DB8;
extern RingProfile150C8DB8 D_80088820;
extern u32 D_800A4AC8[];
extern s32 *D_80090E84;
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
u32 func_1510D0EC(s32, s32 *, s32, s32);
void func_150CCD90(f32, f32 *, f32 *, f32 *);

Gfx *func_150C8DB8(Gfx *dl, RingDraw150C8DB8 *effect, void *context) {
    RingDraw150C8DB8 *owner = effect;
    s32 size;
    u8 dirty = 1;
    u32 texture;
    s32 segment, i, used = 0, batch;
    Vtx *vertices;
    dl = func_15142B7C(dl, 0x200205, 0x70400);
    dl = func_15142C10(dl, 255, 255, 255, 255, &dirty);
    dl = func_15142CF0(dl, 0xf2, 0, 255, 255, 255, 255, &dirty);
    dl = func_1513F4E4(dl, 0x21, &dirty);
    dl = func_15142FBC(dl, 0x1daca0, D_800A4AC8[28] | D_800A4AC8[29], &dirty);
    texture = func_1510D0EC(*D_80090E84, &size, 3, 0);
    /* Load the indexed mip chain and the palette at the end of the resource. */
    gSPTexture(dl++, 0xffff, 0xffff, 0, 0, G_ON);
    gDPSetTextureImage(dl++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(dl++, 7, 0, 0, 1007, 0);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_4b, 2, 0, 1, 0, 0, 6, 0, 0, 5, 0);
    gDPSetTileSize(dl++, 1, 0x402, 0x402, 0x47e, 0x4fe);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 128, 2, 0, 0, 5, 1, 0, 4, 1);
    gDPSetTileSize(dl++, 2, 0x202, 0x202, 0x23e, 0x27e);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 160, 3, 0, 0, 4, 2, 0, 3, 2);
    gDPSetTileSize(dl++, 3, 0x102, 0x102, 0x11e, 0x13e);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 176, 4, 0, 0, 3, 3, 0, 2, 3);
    gDPSetTileSize(dl++, 4, 0x82, 0x82, 0x8e, 0x9e);
    gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 184, 5, 0, 0, 2, 4, 0, 1, 4);
    gDPSetTileSize(dl++, 5, 0x42, 0x42, 0x46, 0x4e);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_4b, 2, 188, 0, 0, 0, 5, 15, 0, 5, 15);
    gDPSetTileSize(dl++, 0, 0x802, 0x802, 0x87e, 0x87e);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, size + texture - 32);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_4b, 0, 256, 6, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadSync(dl++);
    gDPLoadTLUTCmd(dl++, 6, 15);
    gSPTexture(dl++, 0xffff, 0xffff, 4, 0, G_ON);
    vertices = effect->buffers[D_800BE9C0];

    /* Seed one profile before joining each pair of adjacent profiles. */
    segment = 0;
    {
        f32 dx, dz, cx, cz, offset, height, x, y, z;
        f32 distanceSquared;
        f32 red, green, blue;
        f32 projectedS, projectedT;
        f32 *point;
        s32 visible;
        Vtx *v;
        dx = effect->lookup[segment][0];
        dz = effect->lookup[segment][1];
        cx = effect->ring.x + effect->ring.radius * dx;
        cz = effect->ring.z + effect->ring.radius * dz;
        v = vertices + used;
        distanceSquared = cx * cx + cz * cz;
        if (distanceSquared < 10894295.0f)
            visible = 1;
        else
            visible = 0;
        for (i = 0; i < D_80088820.count; i++) {
            point = (f32 *)((u8 *)D_80088820.profile + (i << 3));
            offset = point[0] * effect->ring.amplitude;
            height = point[1] * effect->ring.amplitude;
            x = cx + offset * dx;
            y = (visible ? height : 0.0f) + effect->ring.y;
            z = cz + offset * dz;
            v->v.ob[0] = (s32)x;
            v->v.ob[1] = (s32)y;
            v->v.ob[2] = (s32)z;
            projectedS = -((x * 0.039886619896f + z * 0.037137370557f + 110.230064392090f) * 32.0f);
            projectedT = -((x * 0.054123952985f + z * -0.058144543320f + 50.144290924072f) * 32.0f);
            v->v.tc[0] = (s32)projectedS;
            v->v.tc[1] = (s32)projectedT;
            func_150CCD90(z, &red, &green, &blue);
            used++;
            v->v.cn[0] = (u32)red;
            v->v.cn[1] = (u32)green;
            v->v.cn[2] = (u32)blue;
            if (visible)
                (v++)->v.cn[3] = 255;
            else
                (v++)->v.cn[3] = 0;
        }
    }
    /* The last segment repeats direction zero to close the strip. */
    for (; segment < owner->ring.count; segment++) {
        s32 next;
        if (segment + 1 == effect->ring.count)
            next = 0;
        else
            next = segment + 1;
        {
            f32 dx, dz, cx, cz, offset, height, x, y, z;
            f32 distanceSquared;
            f32 red, green, blue;
            f32 projectedS, projectedT;
            f32 *point;
            s32 visible;
            Vtx *v;
            dx = effect->lookup[next][0];
            dz = effect->lookup[next][1];
            cx = effect->ring.x + effect->ring.radius * dx;
            cz = effect->ring.z + effect->ring.radius * dz;
            v = vertices + used;
            distanceSquared = cx * cx + cz * cz;
            if (distanceSquared < 10894295.0f)
                visible = 1;
            else
                visible = 0;
            for (i = 0; i < D_80088820.count; i++) {
                point = (f32 *)((u8 *)D_80088820.profile + (i << 3));
                offset = point[0] * effect->ring.amplitude;
                height = point[1] * effect->ring.amplitude;
                x = cx + offset * dx;
                y = (visible ? height : 0.0f) + effect->ring.y;
                z = cz + offset * dz;
                v->v.ob[0] = (s32)x;
                v->v.ob[1] = (s32)y;
                v->v.ob[2] = (s32)z;
                projectedS =
                    -((x * 0.039886619896f + z * 0.037137370557f + 110.230064392090f) * 32.0f);
                projectedT =
                    -((x * 0.054123952985f + z * -0.058144543320f + 50.144290924072f) * 32.0f);
                v->v.tc[0] = (s32)projectedS;
                v->v.tc[1] = (s32)projectedT;
                func_150CCD90(z, &red, &green, &blue);
                used++;
                v->v.cn[0] = (u32)red;
                v->v.cn[1] = (u32)green;
                v->v.cn[2] = (u32)blue;
                if (visible)
                    (v++)->v.cn[3] = 255;
                else
                    (v++)->v.cn[3] = 0;
            }
        }
        batch = D_80088820.count * 2;
        gSPVertex(dl++, effect->buffers[D_800BE9C0] + (used - batch), batch, 0);
        for (i = 0; i < D_80088820.count - 1; i++) {
            gSP1Triangle(dl++, i, i + 1, i + D_80088820.count + 1, 0);
            gSP1Triangle(dl++, i, i + D_80088820.count + 1, i + D_80088820.count, 0);
        }
    }
    return dl;
}



typedef struct {
    u32 field00,field04; u16 field08; s16 lifetime;
    u32 field0C,field10;
    u8 field14,field15,field16,field17;
    u8 field18,field19,field1A,field1B;
    u8 field1C,kind; s16 field1E,field20,field22;
    f32 field24,sizeStart,sizeEnd;
    vertex position;
    f32 field3C,field40,field44;
    vertex direction;
    f32 field54; u32 flags;
    u8 reserved5C[4]; u8 field60,field61; s8 field62,field63;
    u8 reserved64[12];
} RingParticle150C99B4;
extern f32 D_800A0570,D_800A0574,D_800A0578,D_800A057C;
f32 func_150ADA68(void);
void func_15143794(s16,s16,f32,vertex *);
void *func_15130374(void *,u8,s32,u8,s32);

/* Build and submit the randomized particle for one ring perimeter point. */
void func_150C99B4(RingUpdate150C8A68 *owner,vertex *point,u8 angle,f32 unusedSine,f32 unusedCosine) {
    RingParticle150C99B4 packet;
    f32 sample;
    s16 pitch;
    f32 speed;
    s32 firstFlags;
    s32 secondFlags;

    packet.kind = 0x26;
    packet.field08 = 0xC01;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.lifetime = (u32)func_150ADA20() % 81U + 25;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field60 = 5;
    packet.field61 = 5;
    packet.field14 = 0;
    packet.field15 = 0;
    packet.field16 = 0;
    packet.field17 = 255;
    packet.field18 = 0;
    packet.field19 = 0;
    packet.field1A = 0;
    packet.field1B = (u32)func_150ADA20() % 156U + 100;
    packet.field1C = 255;
    sample = func_150ADA68();
    packet.sizeStart = packet.sizeEnd = sample * 500.0f + 500.0f;
    packet.position = *point;
    packet.field3C = 0.0f;
    packet.field40 = 0.0f;
    packet.field44 = 0.0f;
    sample = func_150ADA68();
    packet.field54 = (sample * D_800A0570 + -1416.0f) * D_800A0574;
    packet.field1E = 20;
    packet.field20 = 12;
    packet.field22 = 0;
    packet.field24 = 1.0f;
    firstFlags = func_150ADA20() & 1 ? 0x40 : 0;
    secondFlags = func_150ADA20() & 1 ? 0x80 : 0;
    packet.flags = secondFlags | 7 | firstFlags | 0x200;
    packet.field62 = -1;
    packet.field63 = -1;
    pitch = (u32)func_150ADA20() % 11U - 18;
    /* IDO loads the live growth rate after the last draw. Preserve that
     * ordering explicitly on hosts with a different operand evaluation order. */
#if defined(__sgi) && !defined(__GNUC__)
    speed = func_150ADA68() * (owner->growthRate * D_800A0578) + owner->growthRate * D_800A057C;
#else
    {
        f32 base;

        sample = func_150ADA68();
        base = owner->growthRate;
        speed = sample * (base * D_800A0578) + base * D_800A057C;
    }
#endif
    func_15143794(angle,pitch,speed,&packet.direction);
    func_15130374(&packet,1,0,((u8 *)owner)[0xC],((u8 *)owner)[1]);
}


extern struct127 D_800CC2D0[26];
extern s32 D_800D121C;
f32 sqrtf(f32 value);
s32 func_1505D024(struct127 *player, s32 event, u16 angle, s32 value);

/* React to players crossed by the ring; previousRadius is unused by retail. */
void func_150C9BDC(RingUpdate150C8A68 *owner, f32 previousRadius) {
    struct127 *player;
    s32 state;
    s32 type;
    f32 x;
    f32 z;
    f32 distance;
    f32 innerRadius;
    f32 gap;

    player = D_800CC2D0;
    do {
        state = player->interaction_state;
        if (state != 0 && player->unk28 < 20.0f && player->immune == 0) {
            type = player->id;
            if (type == 0x53 || state == 1) {
                x = player->x_position - owner->x;
                z = player->z_position - owner->z;
                distance = sqrtf(x * x + z * z);
                innerRadius = distance - 100.0f;
                if (type == 0x53 && player->unk13C == 0) {
                    innerRadius -= 150.0f;
                }
                gap = owner->radius - innerRadius;
                if (gap >= 0.0f && gap < 250.0f) {
                    if (type == 0x53) {
                        player->disable_run = 10;
                        player->unk218 = 0;
                        player->unk232 = 19;
                        if (D_800CC2D0[player->unk124].unk65 != 0) {
                            player->unk232 = 20;
                        }
                    } else {
                        func_1505D024(player, 0x6000E, player->unk7A, -1);
                    }
                }
            }
        }
        player++;
    } while (player != (struct127 *)&D_800D121C);
}

typedef struct {
    f32 field00,field04,sizeStart,sizeEnd;
    vertex rotation,scale,position,direction;
    f32 field40,field44,field48,field4C;
    u32 field50; s16 lifetime,field56;
    u8 field58,reserved59[3]; u32 field5C;
    u8 field60,field61,field62,field63,field64,field65,field66,field67,field68;
    u8 reserved69,field6A,reserved6B; u32 field6C;
    u8 field70,reserved71; s16 field72,field74; u8 reserved76[6];
} RingSprite150C9DC4;
extern f32 D_800A0580,D_800A0584,D_800A0588,D_800A058C;
extern f32 D_800A0590,D_800A0594,D_800A0598,D_800A059C;
void func_150CCD90(f32,f32 *,f32 *,f32 *);
void *func_15132A4C(void *,s32,s32,s32,u8,s32);

/* Submit a rotating sprite for one point on the expanding ring. */
void func_150C9DC4(RingUpdate150C8A68 *owner,vertex *point,u8 angle,f32 unusedSine,f32 unusedCosine) {
    RingSprite150C9DC4 packet;
    f32 red,green,blue;
    f32 sample;
    s32 pitchDraw;
    func_150CCD90(point->z,&red,&green,&blue);
    {
        enum { MIN_LIFETIME = 40, LIFETIME_COUNT = 41 };

        packet.position = *point;
        packet.scale.x = packet.scale.y = packet.scale.z = 1.0f;
        packet.field50 = 0x29E8;
        packet.rotation.x = func_150ADA68() * 360.0f;
        packet.rotation.y = func_150ADA68() * 360.0f;
        packet.rotation.z = func_150ADA68() * 360.0f;
        packet.field04 = D_800A0580;
        packet.field56 = 32;
        packet.field44 = 0.0f;
        packet.field00 = 1.0f;
        pitchDraw = func_150ADA20();
        sample = func_150ADA68();
        func_15143794(angle,(u32)pitchDraw % 26U - 45,
            ((sample * 81.0f + 60.0f) * owner->growthRate) * D_800A0584,&packet.direction);
        packet.field40 = (func_150ADA68() * 260.0f + -130.0f) * D_800A0588;
        packet.field48 = (func_150ADA68() * 260.0f + -130.0f) * D_800A058C;
        packet.lifetime = (u32)func_150ADA20() % LIFETIME_COUNT + MIN_LIFETIME;
        packet.field4C = (func_150ADA68() * D_800A0590 + D_800A0594) * D_800A0598;
        sample = (func_150ADA68() * 400.0f + 199.0f) * D_800A059C;
        packet.sizeEnd = packet.sizeStart = sample;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = (u32)func_150ADA20() % 101U + 155;
        packet.field61 = 7;
        packet.field62 = 0;
        packet.field63 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 0;
        packet.field6A = 2;
        packet.field6C = 0;
        packet.field70 = 0;
        packet.field72 = 32;
        packet.field74 = 7;
        func_15132A4C(&packet,3,255,0,((u8 *)owner)[0xC],((u8 *)owner)[1]);
    }
}

/* Integrate position and angles, retaining the original single-precision grouping. */
s32 func_150CA07C(u8 *record) {
    ADVANCE_EFFECT_MOTION((EffectMotion *)record);
    return 1;
}

typedef struct HeightResult71820 HeightResult71820;
struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
};

typedef struct {
    s32 kind;
    s16 flags;
    u8 id, reserved;
    s32 field08, field0C;
    u8 color[8];
    u32 mode;
    u8 tail[12];
} GroundTile;

typedef struct {
    s16 red, green, blue, alpha, pad;
} GroundColor;

extern f32 D_800A05A0, D_800A05A4, D_800A05A8;
extern s32 D_800BE9E8;
extern u16 D_800C3E7C;
extern void func_15193CA0();
extern void func_151942B0();
void func_1504715C(HeightResult71820 *, struct127 *);
void func_1512D748(RingPlayer150C8A68 *, s32, s32);
s32 func_15046C80(struct17 *, u16, f32, HeightResult71820 *);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
void func_151D5404(struct17 *, f32, f32, f32, s32, s32, s32, s32);
struct210 *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_150CA930(struct17 *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);

/* Always emit the ring. Only place the four tiles when the surface probe succeeds. */
void func_150CA150(struct127 *actor) {
    struct17 point;
    f32 red, green, blue;
    u8 r, g, b;
    HeightResult71820 surface;
    u8 hit;
    u32 *cursor;
    u32 checksum;
    f32 ringSpan;
    u32 *end;
    RingDescriptor150C88D0 ring;
    f32 forwardZ;

    hit = 0;
    if (actor == NULL) return;
    func_1504715C(&surface, actor);
    func_1512D748(&D_800DBFF0[D_800BE9E8], 7, 1);
    point.unk0 = actor->x_position;
    point.unk4 = actor->y_position + 100.0f;
    point.unk8 = actor->z_position;
    if (func_15046C80(&point, 0, actor->y_position - 300.0f, &surface)) {
        hit = 1;
        point.unk4 = surface.height;
    } else {
        point.unk4 = actor->unk180;
    }

    /* Preserve the retail word check over the adjacent code range. */
    end = (u32 *)func_151942B0;
    checksum = 0;
    for (cursor = (u32 *)func_15193CA0; (u32)cursor < (u32)end; cursor++) {
        checksum ^= ~*cursor;
    }
    if (checksum != 0x79844C6B) D_800C3E7C = 0;
    func_150CCD90(point.unk8, &red, &green, &blue);
    r = red;
    g = green;
    b = blue;
    func_151D5404(&point, 500.0f, 5000.0f, 0.0002f, 12, 15, 255, 0);
    ringSpan = D_800A05A0;
#if defined(__sgi) && !defined(__GNUC__)
    /* Finish the span load before taking the descriptor address. */
setupGroundRing:
#endif
    {
        RingDescriptor150C88D0 *desc;

        desc = &ring;
        desc->point = point;
        desc->growth = D_800A05A4;
        desc->active = 1;
        desc->finish = -1;
        desc->count = 13;
        desc->lifetime = 101;
        desc->fadeStart = 88;
        desc->fadeIn = ringSpan / (desc->lifetime - desc->fadeStart);
        desc->fadeEnd = 19;
        desc->fadeOut = ringSpan / desc->fadeEnd;
        desc->emissionRate = D_800A05A8;
        desc->emission = 1;
        desc->update = 0;
        func_150C88D0(desc, 0, 255, 1);
    }

    if (!hit) return;
    {
        GroundTile tile;
        f32 size, forwardX, distance;
        u8 angle;
        f32 cosine, sine;
        f32 backZ, backX;
        GroundColor colors[4];
        s16 duration;
        u8 tint[3];

        angle = -64 - (actor->unk7A >> 8);
        sine = func_151423D8(angle);
        cosine = func_151423D8(angle - 64);
        size = distance = (func_150ADA68() * 96.0f + 352.0f) * 0.5f;
        tile.kind = 0x701;
        func_150ADA20();
        tile.flags = 0x408;
        tile.field08 = 0;
        tile.field0C = 0;
        tile.color[0] = (u32)func_150ADA20() % 41 + 180;
        tile.color[1] = 255;
        tile.color[2] = 255;
        tile.color[3] = 255;
        tile.color[4] = 255;
        tile.color[5] = 255;
        tile.color[6] = 0;
        tile.mode = 0x260001;
        tile.color[7] = 6;
        colors[0].red = r;
        colors[0].green = g;
        colors[0].blue = b;
        colors[0].alpha = 255;
        colors[0].pad = 0;
        colors[1].red = r;
        colors[1].green = g;
        colors[1].blue = b;
        colors[1].alpha = 255;
        colors[1].pad = 0;
        colors[2].red = r;
        colors[2].green = g;
        colors[2].blue = b;
        colors[2].alpha = 255;
        colors[2].pad = 0;
        colors[3].red = r;
        colors[3].green = g;
        colors[3].blue = b;
        colors[3].alpha = 255;
        colors[3].pad = 0;
        forwardX = distance * sine;
        forwardZ = distance * cosine;
        tile.id = 81;
        func_1513C5B0(&tile, colors, 12, 0, (forwardX + point.unk0) - forwardZ, point.unk4 + 10.0f,
                      forwardX + point.unk8 + forwardZ, size, size, angle, 0, 0, 255, 0);
        tile.id = 82;
        backZ = -1.0f * distance * cosine;
        backX = -1.0f * distance * sine;
        func_1513C5B0(&tile, colors, 12, 0, (forwardX + point.unk0) - backZ, point.unk4 + 10.0f,
                      backX + point.unk8 + forwardZ, size, size, angle, 0, 0, 255, 0);
        tile.id = 83;
        func_1513C5B0(&tile, colors, 12, 0, (backX + point.unk0) - forwardZ, point.unk4 + 10.0f,
                      forwardX + point.unk8 + backZ, size, size, angle, 0, 0, 255, 0);
        tile.id = 84;
        func_1513C5B0(&tile, colors, 12, 0, (backX + point.unk0) - backZ, point.unk4 + 10.0f,
                      backX + point.unk8 + backZ, size, size, angle, 0, 0, 255, 0);
        func_150CA930(&point);
        duration = (u32)func_150ADA20() % 21 + 10;
        tint[0] = r;
        tint[1] = g;
        tint[2] = b;
        func_1514C678(point.unk0, point.unk4, point.unk8, func_150ADA68() * 81.0f + 150.0f,
                      0, 255, duration, 20, 0, 0.0f, tint, 255);
    }
}

#include "structs.h"
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);

/* Submit a randomized type-19 burst at the point after both RNG calls. */
void func_150CA930(struct17 *point) {
    s16 count = (u32)func_150ADA20() % 21U + 10;
    f32 scale = func_150ADA68() * 59.0f + 170.0f;

    func_1514C678(point->unk0, point->unk4, point->unk8, scale,
        0, 255, count, 0x13, 0, 0.0f, 0, 255);
}

s32 func_150CA9D0(u8 *arg0) {
    s32 temp_v0 = *(s16 *)(arg0 + 0x1C);

    if (temp_v0 < 0x20) {
        s32 temp_v1 = temp_v0 << 3;
        if (temp_v1 < *(u8 *)(arg0 + 0x28)) {
            *(u8 *)(arg0 + 0x28) = temp_v1;
        }
    }
    return 1;
}

extern f32 D_800A05AC,D_800A05B0,D_800A05B4,D_800A05B8;

/* Emit a kind-0x29 radial particle and retain its damping payload on success. */
s32 func_150CAA04(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,s16 angle,u8 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 sample;
    RingParticle150C99B4 packet;
    s16 pitch;
    f32 damping;
    void *result;
    s32 pitchDraw;
    packet.kind = 0x29;
    packet.field08 = 0xE03;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.lifetime = (u32)func_150ADA20() % 26U + 25;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field18 = 0xB0;
    packet.field19 = 0xA0;
    packet.field1A = 0x2A;
    packet.field14 = 0x40;
    packet.field15 = 0x0B;
    packet.field16 = 0x6A;
    packet.field17 = 255;
    packet.field1B = (u32)func_150ADA20() % 156U + 100;
    packet.field1C = 255;
    packet.field60 = 3;
    packet.field61 = 3;
    sample = func_150ADA68();
    packet.sizeStart = packet.sizeEnd = sample * D_800A05AC + 800.0f;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    pitchDraw = func_150ADA20();
    sample = func_150ADA68();
    pitch = (u32)pitchDraw % 12U - 21;
    func_15143794(angle,pitch,
        (sample * 300.0f + 498.0f) * D_800A05B0,&packet.direction);
    packet.field54 = 0.0f;
    packet.flags = 0xE05;
    if (func_150ADA20() & 1) packet.flags |= 0x40;
    if (func_150ADA20() & 1) packet.flags |= 0x80;
    packet.field62 = 9;
    packet.field63 = -1;
    packet.field1E = 25;
    packet.field20 = 10;
    packet.field22 = 32;
    packet.field24 = D_800A05B4;
    damping = D_800A05B8;
    result = func_15130374(&packet,1,4,slot,1);
    if (result != 0) memcpy((u8 *)result + 0xA8,&damping,4);
    return 1;
}


extern s32 D_800BE9E4;
typedef struct { u8 pad00[0x58]; f32 x, pad5C, z; u8 pad64[0x44]; f32 damping; } DampingState150CAC28;
/* Apply one damping step for each elapsed tick. */
s32 func_150CAC28(DampingState150CAC28 *state, s32 unused) {
    u32 ticks;
    f32 *factor = &state->damping;
    for (ticks = (u32)D_800BE9E4; ticks != 0; ticks--) {
        state->x *= *factor;
        state->z *= *factor;
    }
    return 1;
}

extern f32 D_800A05BC,D_800A05C0,D_800A05C4,D_800A05C8;
extern f32 D_800A05CC,D_800A05D0,D_800A05D4,D_800A05D8;

/* Emit a rotating radial sprite with randomized velocity and lifetime. */
s32 func_150CADD0(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,s16 angle,u8 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 sample;
    RingSprite150C9DC4 packet;
    s16 pitch;
    s32 pitchDraw;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
    packet.field50 = 0x29E8;
    packet.rotation.z = packet.rotation.y = packet.rotation.x = 0.0f;
    packet.field44 = 0.0f;
    packet.field00 = 1.0f;
    packet.field56 = 32;
    packet.field04 = D_800A05BC;
    pitchDraw = func_150ADA20();
    sample = func_150ADA68();
    pitch = (u32)pitchDraw % 21U - 40;
    func_15143794(angle,pitch,(sample * 204.0f + 500.0f) * D_800A05C0,&packet.direction);
    packet.field40 = (func_150ADA68() * 260.0f + -130.0f) * D_800A05C4;
    packet.field48 = (func_150ADA68() * 260.0f + -130.0f) * D_800A05C8;
    packet.lifetime = (u32)func_150ADA20() % 51U + 50;
    packet.field4C = (func_150ADA68() * 1008.0f + D_800A05CC) * D_800A05D0;
    sample = (func_150ADA68() * D_800A05D4 + 200.0f) * D_800A05D8;
    packet.sizeEnd = packet.sizeStart = sample;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = (u32)func_150ADA20() % 76U + 180;
    packet.field61 = 4;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 32;
    packet.field74 = 7;
    func_15132A4C(&packet,3,255,0,slot,0);
    return 1;
}


/* Integrate position and angles, retaining the original single-precision grouping. */
s32 func_150CB008(u8 *record) {
    ADVANCE_EFFECT_MOTION((EffectMotion *)record);
    return 1;
}
