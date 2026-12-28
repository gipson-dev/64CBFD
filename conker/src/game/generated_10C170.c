#include <ultra64.h>

#include "structs.h"

typedef struct {
    f32 field00, field04, field08, field0C;
    struct17 rotation, scale, position;
    f32 field34, size, field3C, velocityX, field44, velocityZ, drift;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, pad59[3];
    u32 field5C;
    u8 color[8], mode, pad69, kind, pad6B;
    u32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2]; u32 field78;
} ScatterEffect;
typedef struct { u8 pad[896]; f32 heading; u8 tail[1564]; } ScatterPlayer;
extern ScatterPlayer *D_800DBFF0;
extern s32 D_80082FA4;
extern struct17 D_800A5480, D_800A0D60[];
extern f32 D_800A0E14[], D_800A0E50[], D_800A0E8C[], D_800A0EC8[];
extern f32 D_80088960[], D_8008896C[];
typedef struct {
    s16 count;
    u8 pad2[2];
    struct17 position;
    s16 duration;
    u8 pad12[2];
    f32 radius;
    s16 angle0, range0, angle1, range1;
    f32 speed, speedRange;
    f32 unk28, unk2C;
    f32 direction[3];
    f32 scale, scaleRange;
    f32 unk44, unk48, unk4C, unk50;
    u8 unk54, unk55;
    s16 unk56, unk58;
    u8 pad5A[2];
} ScatterBurst;

void *memcpy(void *, const void *, size_t);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);
void func_151D5404(struct17 *, f32, f32, f32, s32, s32, u8, s32);
void func_151D5334(struct17 *, f32, f32, f32, s32, u8, s32);
void func_151D5514(struct17 *, u8, s32);
void func_151D3FF4(struct17 *, u8, s32);
u8 *func_151541B8(struct17 *, f32, f32, f32, f32, u8, s32);
void func_151A6F00(ScatterBurst *, u8, u8, s32);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Scatter fifteen effects around the supplied point and seed the follow-up record. */
void func_150DECC0(struct17 *point, u8 slot, s32 context) {
    s32 heading, i;

    heading = D_800DBFF0[D_80082FA4].heading * 0.7111111283302307f;

    {
        ScatterEffect effect;
        s32 pad2;
        ScatterBurst burst;

        effect.field00 = 15.0f;
        effect.field04 = 0.20000000298023224f;
        effect.field08 = effect.field0C = 1.0f;
        effect.rotation = D_800A5480;
        effect.scale.unk0 = 1.0f;
        effect.scale.unk4 = 1.0f;
        effect.scale.unk8 = 1.0f;
        effect.field44 = 0.0f;
        effect.flags = 0x29E9;
        effect.field58 = 0;
        effect.field5C = 0;
        effect.color[0] = 255;
        effect.color[1] = 13;
        effect.color[2] = 0;
        effect.color[3] = 10;
        effect.color[4] = 0;
        effect.color[5] = 0;
        effect.color[6] = 0;
        effect.color[7] = 0;
        effect.mode = 2;
        effect.kind = 2;
        effect.field6C = 0;
        effect.field70 = 0;
        effect.field72 = 35;
        effect.field74 = 7;
        effect.field78 = 0;
        effect.field34 = effect.field3C = 0.0f;

        for (i = 0; i < 15; i++) {
            u8 group = D_800A0EC8[i];
            effect.position.unk0 = D_800A0D60[i].unk0 + point->unk0;
            effect.position.unk4 = D_800A0D60[i].unk4 + point->unk4;
            effect.position.unk8 = D_800A0D60[i].unk8 + point->unk8;
            effect.size = D_80088960[group] + func_150ADA68() * D_8008896C[group];

            effect.velocityX = D_800A0E8C[i] * D_800A0E50[i] * 0.01900000125169754f;
            effect.velocityZ = D_800A0E8C[i] * D_800A0E14[i] * 0.01900000125169754f;
            effect.drift = func_150ADA68() * 0.20800000429153442f + -1.0320000648498535f;
            effect.duration = (u32)func_150ADA20() % 111 + 130;
            if ((u32)func_150ADA20() % 2) effect.resource = 196;
            else effect.resource = 197;
            func_1513264C(&effect, 3, 255, NULL, 0, slot, context);
        }
        func_15165F80(-1, point->unk0, point->unk4, point->unk8, 30, 50, 0, slot, context);

        func_151D5404(point, 506.0f, 1013.0f, 0.0009871668880805373f, 15, 20, slot, context);
        func_151D5334(point, 506.0f, 1013.0f, 0.0009871668880805373f, 5, slot, context);
        func_151D5514(point, slot, context);
        func_151D3FF4(point, slot, context);
        /* Keep the float draw first when the host evaluates arguments right to left. */
#if defined(__sgi) && !defined(__GNUC__)
        func_151541B8(point, func_150ADA68() * 4.0f + 12.0f, 1.640999913f,
                      (u32)func_150ADA20() % 56 + 200, 0.0f, slot, context);
#else
        {
            f32 sample = func_150ADA68();
            func_151541B8(point, sample * 4.0f + 12.0f, 1.640999913f,
                          (u32)func_150ADA20() % 56 + 200, 0.0f, slot, context);
        }
#endif

        burst.count = (u32)func_150ADA20() % 4 + 3;
        burst.duration = 190;
        burst.radius = 250.0f;
        burst.angle0 = heading - 64;
        burst.range0 = 128;
        burst.angle1 = -63;
        burst.range1 = 90;
        burst.position = *point;
        burst.speed = 5.0f;
        burst.speedRange = 10.0f;
        burst.unk28 = 15.0f;
        burst.unk2C = 15.0f;
        burst.direction[0] = 0.0f;
        burst.direction[1] = 0.0f;
        burst.direction[2] = 0.0f;
        burst.scale = 0.25f;
        burst.scaleRange = 0.5f;
        burst.unk44 = -0.699999988079071f;
        burst.unk48 = -0.6200000047683716f;
        burst.unk4C = -5.0f;
        burst.unk50 = 10.0f;
        burst.unk54 = 1;
        burst.unk55 = 1;
        burst.unk56 = 100;
        burst.unk58 = 50;
        func_151A6F00(&burst, 0, slot, context);
        {
            struct17 position = *point;
            struct260 *child;
            child = func_15149130(15, 8, -1, -1, 1, 0, (struct37 *)12, slot, context);
            if (child) memcpy((u8 *)child + 40, &position, sizeof(position));
        }
    }
}

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
/* Expose the three floats through both helper and struct-copy interfaces. */
typedef union { f32 values[3]; struct17 vector; } GroundVector150DF334;
s32 func_1504697C(f32 *, u16, f32, HeightResult71820 *);
s32 func_150ADA20(void);
void func_150E83AC(struct17 *, s16, u8, s32);
void func_151A9834(f32 *, f32, f32, HeightResult71820 *, s32, u8, u8 *, u8, s32);

/* Resolve contact, submit its timed effect, then scatter ground-tested emissions. */
void func_150DF334(struct260 *owner) {
    HeightResult71820 ground;
    u8 hasContact = 0;
    GroundVector150DF334 contact;
    GroundVector150DF334 probe;
    GroundVector150DF334 burst;
    struct17 *position;
    u32 random;
    struct17 *firstPosition;

    probe.values[0] = *(f32 *)((u8 *)owner + 0x28);
    probe.values[1] = *(f32 *)((u8 *)owner + 0x2C) + 500.0f;
    probe.values[2] = *(f32 *)((u8 *)owner + 0x30);
    if (func_1504697C(probe.values, 0, probe.values[1] - 1000.0f, &ground)) {
        contact.vector.unk0 = *(f32 *)((u8 *)owner + 0x28);
        contact.vector.unk4 = ground.height;
        contact.vector.unk8 = *(f32 *)((u8 *)owner + 0x30);
        hasContact = 1;
    }
    firstPosition = hasContact ? &contact.vector : (struct17 *)((u8 *)owner + 0x28);
    random = (u32)func_150ADA20();
    func_150E83AC(firstPosition, random % 62U + 120U,
                  ((u8 *)owner)[0x0C], ((u8 *)owner)[1]);
    position = (struct17 *)((u8 *)owner + 0x28);
    if (hasContact) position = &contact.vector;
    burst.vector = *position;
    burst.values[1] += 500.0f;
    random = (u32)func_150ADA20();
    func_151A9834(burst.values, burst.values[1] - 1000.0f, 250.0f, &ground,
                  random % 3U + 3U, 1, NULL,
                  ((u8 *)owner)[0x0C], ((u8 *)owner)[1]);
}


typedef struct { f32 x, y, z; } Position150DF4B8;
typedef struct {
    Position150DF4B8 pos;
    f32 size0, delta0, size1, delta1, delta2;
    s16 code0, code1, duration;
    u8 firstColor[3], alpha;
    u16 flags2A;
    u8 secondColor[3], enabled;
    s32 zero30;
    u8 kind34;
    u8 reserved35[3];
    f32 zero38, value3C, value40, value44;
} Packet150DF4B8;
void *func_15149550(Packet150DF4B8 *, u8, u8, s32, u8, s32);
void func_15143874(s16, f32, f32 *, f32 *);
f32 func_150ADA68(void);
/* Submit one central packet, then one to three smaller packets at a
 * radius of 30. Preserve the random draw order and reuse the packet. */
void func_150DF4B8(Position150DF4B8 *origin, s32 unused1, s32 unused2, u8 channel, s32 group) {
    Packet150DF4B8 p;
    f32 size, delta;
    s32 count;
    p.pos = *origin;
    size = func_150ADA68() * 0.5f + 1.0f;
    delta = func_150ADA68() * 0.5f + 1.0f;
    p.size0 = 22.6f * size;
    p.size1 = 13.786f * size;
    p.delta0 = 57.969f * delta;
    p.delta1 = 42.714f * delta;
    p.delta2 = 118.763f * delta;
    /* Keep this pair on one line for IDO -g3 scheduling. */
    p.code0 = 0x6231; p.code1 = 0x1A4D;
    p.duration = (u32)func_150ADA20() % 151 + 150;
    p.firstColor[0] = 0;
    p.firstColor[1] = 0;
    p.firstColor[2] = 0;
    p.alpha = 255;
    p.flags2A = 1;
    p.secondColor[0] = (u32)func_150ADA20() % 156 + 100;
    p.secondColor[1] = 255;
    p.secondColor[2] = 0;
    p.enabled = 1;
    p.zero30 = 0;
    p.kind34 = 15;
    p.zero38 = 0.0f;
    p.value3C = 10000.0f;
    p.value40 = 0.045f;
    p.value44 = 0.7f;
    func_15149550(&p, 10, 0, 0, channel, group);
    count = (u32)func_150ADA20() % 3 + 1;
    while (count > 0) {
        func_15143874((u32)func_150ADA20() & 255, 30.0f, &p.pos.x, &p.pos.z);
        p.pos.x += origin->x;
        p.pos.z += origin->z;
        size = func_150ADA68() * 0.5f + 0.75f;
        delta = func_150ADA68() * 0.5f + 0.75f;
        p.size0 = 22.6f * size;
        p.size1 = 13.786f * size;
        p.delta0 = 57.969f * delta;
        p.delta1 = 42.714f * delta;
        p.delta2 = 118.763f * delta;
        p.duration = (u32)func_150ADA20() % 151 + 150;
        p.secondColor[0] = (u32)func_150ADA20() % 156 + 100;
        p.enabled = 0;
        func_15149550(&p, 10, 0, 0, channel, group);
        count--;
    }
}
