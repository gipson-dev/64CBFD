#include <ultra64.h>

/* Recovered effects for asm/DFBF0.s. */

typedef struct { f32 x, y, z; } EffectPoint;
typedef struct { EffectPoint point; u8 heading, pad[3]; } EffectPreset;
typedef struct { s32 ids[3]; } EffectIds;
typedef struct { u8 data[2464]; } EffectPlayer;
extern EffectPlayer *D_800DBFF0;
extern s32 D_800BE9E8;
extern EffectPreset D_8009F920[];
extern EffectIds D_8009F950, D_8009F95C;
extern const f32 D_8009FB40, D_8009FB44, D_8009FB48, D_8009FB4C, D_8009FB50, D_8009FB54, D_8009FB58, D_8009FB60, D_8009FB64, D_8009FB68, D_8009FB6C, D_8009FB70, D_8009FB74, D_8009FB78, D_8009FB7C, D_8009FB80, D_8009FB84, D_8009FB88;
typedef struct {
    s16 count;
    u8 pad2[2];
    EffectPoint position;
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
} TransitionBurst;
typedef struct {
    s16 countBase;
    s16 countRange;
    EffectPoint origin;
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
} WidePacketInput;
typedef struct {
    EffectPoint position;
    f32 fieldCBase;
    f32 field10Range;
    f32 field14Base;
    f32 field18Range;
    f32 speedBase;
    f32 speedRange;
    s16 countBase;
    s16 countRange;
    s16 firstAngleBase;
    s16 firstAngleRange;
    s16 secondAngleBase;
    s16 secondAngleRange;
    s16 byteBase;
    s16 byteRange;
    s16 shortBase;
    s16 shortRange;
    u8 fixed38;
    u8 fixed39;
    u8 private3A[2];
    s32 argument3C;
    s32 argument40;
    s32 argument44;
    s32 argument48;
    s32 argument4C;
    s32 argument50;
    u8 fixed54;
    u8 fixed55;
    u8 privateTail56[2];
} OrientedEffectInput;
typedef union {
    struct {
        EffectPoint direction;
        f32 field0C;
        u8 field10;
        u8 retained11[3];
        f32 field14;
        f32 field18;
        u8 field1C;
        u8 retained1D[3];
        f32 field20;
        u8 field24;
        u8 retained25;
        s16 field26;
        f32 field28;
        f32 field2C;
        u8 field30;
        u8 field31;
        u8 field32;
        u8 field33;
        u8 field34;
        u8 field35;
        s16 field36;
        u8 field38;
        u8 retained39[3];
        f32 field3C;
    } fields;
    f32 words[16];
} TransitionParticles;

void func_1512D748(EffectPlayer *, s32, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
void func_151A6F00(TransitionBurst *, u8, u8, s32);
void func_1514C858(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void func_151539B4(WidePacketInput *, u8);
void func_15152F70(OrientedEffectInput *, u8);
void func_151494E0(void *, u8);
u8 *func_150B3F5C(f32 *, EffectPoint *, s16);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Emit the selected transition effects and play both positional sounds. */
void func_150B2740(u8 index, u8 slot) {
    TransitionBurst burst;
    s32 pad[2];
    WidePacketInput wide;
    OrientedEffectInput spray;
    f32 sine, cosine;
    EffectPoint point;
    TransitionParticles packet;
    u8 id[4];
    EffectIds first, second;
    s16 count;

    func_1512D748(&D_800DBFF0[D_800BE9E8], 7, 1);
    burst.count = (u32)func_150ADA20() % 2 + 3;

    burst.position = D_8009F920[index].point;
    burst.duration = 300;
    burst.radius = 170.0f;
    burst.angle0 = D_8009F920[index].heading - 32;
    burst.range0 = 65;
    burst.angle1 = -40;
    burst.range1 = 80;
    burst.speed = D_8009FB40;
    burst.speedRange = D_8009FB44;
    burst.unk28 = D_8009FB48;
    burst.unk2C = D_8009FB4C;
    burst.direction[0] = 0.0f;
    burst.direction[1] = 0.0f;
    burst.direction[2] = 0.0f;
    burst.scale = D_8009FB50;
    burst.scaleRange = D_8009FB54;
    burst.unk44 = -1.0f;
    burst.unk48 = D_8009FB58;
    burst.unk4C = -5.0f;
    burst.unk50 = 10.0f;
    burst.unk54 = 1;
    burst.unk55 = 0;
    burst.unk56 = 50;
    burst.unk58 = 25;
    func_151A6F00(&burst, 0, slot, 1);
    count = (u32)func_150ADA20() % 2 + 1;
    while (count--) {
        f32 radius = func_150ADA68() * 73.0f + 31.0f;
        func_1514C858(D_8009F920[index].point.x, D_8009F920[index].point.y, D_8009F920[index].point.z,
                      radius, D_8009F920[index].heading + 64,
                      0, 255, (u32)func_150ADA20() % 3 + 4, 9, 0, 0.009615385f, 0, slot);
    }

    wide.countBase = 30;
    wide.countRange = 15;
    wide.origin = D_8009F920[index].point;
    wide.firstAngleBase = D_8009F920[index].heading - 64;
    wide.firstAngleRange = 128;
    wide.secondAngleBase = -45;
    wide.secondAngleRange = 90;
    wide.firstValueBase = 6.0f;
    wide.firstValueRange = D_8009FB60;
    wide.secondValueBase = D_8009FB64;
    wide.secondValueRange = D_8009FB68;
    wide.copiedBytes[0] = 255;
    wide.copiedBytes[1] = 255;
    wide.copiedBytes[2] = 255;
    wide.copiedBytes[3] = 255;
    wide.copiedBytes[4] = 255;
    wide.copiedBytes[5] = 255;
    wide.copiedBytes[6] = 255;
    wide.copiedBytes[7] = 255;
    wide.copiedBytes[8] = 9;
    wide.shortBase = 16;
    wide.shortRange = 22;
    wide.fixed36 = 0x1601;
    wide.floatBase = D_8009FB6C;
    wide.floatRange = D_8009FB70;
    wide.byteBase = 127;
    wide.byteRange = 127;
    wide.fixed42 = 10;
    wide.fixed44 = 25;
    wide.kind = 0;
    func_151539B4(&wide, slot);

    spray.position = D_8009F920[index].point;
    spray.countBase = 15;
    spray.countRange = 8;
    spray.firstAngleBase = D_8009F920[index].heading - 25;
    spray.firstAngleRange = 50;
    spray.secondAngleBase = -50;
    spray.secondAngleRange = 60;
    spray.speedBase = 20.0f;
    spray.speedRange = 40.0f;
    spray.fieldCBase = 10.0f;
    spray.field10Range = 30.0f;
    spray.field14Base = 1.5f;
    spray.field18Range = 1.0f;
    spray.byteBase = 3;
    spray.byteRange = 2;
    spray.shortBase = 60;
    spray.shortRange = 20;
    spray.fixed38 = 6;
    spray.fixed39 = 8;
    spray.argument3C = 1;
    spray.argument40 = 7;
    spray.argument44 = 0;
    spray.argument48 = 0;
    spray.argument4C = 0;
    spray.argument50 = 0;
    spray.fixed54 = 255;
    spray.fixed55 = 160;
    func_15152F70(&spray, slot);
    spray.countBase = 10;
    spray.countRange = 6;
    spray.shortBase = 100;
    spray.shortRange = 0;
    spray.fixed39 = 9;
    spray.argument48 = 5;
    func_15152F70(&spray, slot);

    sine = func_151423D8(D_8009F920[index].heading);
    cosine = func_151423D8(D_8009F920[index].heading - 64);
    point.x = D_8009F920[index].point.x - 150.0f * cosine;
    point.y = D_8009F920[index].point.y;
    point.z = D_8009F920[index].point.z - 150.0f * sine;
    packet.fields.direction.x = 10.0f * cosine;
    packet.fields.direction.y = 3.0f;
    packet.fields.direction.z = 10.0f * sine;
    packet.fields.field0C = D_8009FB74;
    packet.fields.field24 = 128;
    packet.fields.field38 = 0;
    packet.fields.field26 = 255;
    packet.fields.field30 = 2;
    packet.fields.field31 = 5;
    packet.fields.field10 = 4;
    packet.fields.field36 = 30; packet.fields.field1C = 6;
    packet.fields.field32 = 5; packet.fields.field33 = 51;
    packet.fields.field34 = 3; packet.fields.field35 = 85;
    packet.fields.field20 = D_8009FB78;
    packet.fields.field2C = 47.0f;
    packet.fields.field28 = D_8009FB7C;
    packet.fields.field14 = D_8009FB80;
    packet.fields.field18 = D_8009FB84;
    packet.fields.field3C = D_8009FB88;

    first = D_8009F950;
    second = D_8009F95C;
    id[0] = first.ids[index];
    func_151494E0(id, 23);
    id[0] = second.ids[index];
    func_151494E0(id, 23);
    func_150B3F5C(packet.words, &point, 20);
    func_10010F88(231, 32767, 0, 2, 0, D_8009F920[index].point.x, D_8009F920[index].point.y, D_8009F920[index].point.z, 1000, 3000);
    func_10010F88(34, 32767, 0, 0, 0, D_8009F920[index].point.x, D_8009F920[index].point.y, D_8009F920[index].point.z, 1000, 3000);
}

typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 field40, field44, field48, field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    u32 field5C;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[6];
} AngularExtended150B2EB4;

f32 func_151423D8(u8);
f32 func_150ADA68(void);
void *func_15132A4C(void *,s32,s32,s32,u8,s32);
extern f32 D_8009FB8C,D_8009FB90,D_8009FB94,D_8009FB98;

/* Build one extended emitter from the registry heading and radial parameters. */
s32 func_150B2EB4(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,u32 heading,s32 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 headingCosine,headingSine,horizontal,yawCosine,yawSine,pitchCosine,pitchSine,speed;
    AngularExtended150B2EB4 descriptor;
    headingCosine = func_151423D8((u8)(heading - 64U));
    headingSine = func_151423D8((u8)heading);
    descriptor.flags = 0x9E8;
    descriptor.rotation[0] = 0.0f;
    descriptor.rotation[1] = 0.0f;
    descriptor.rotation[2] = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.position[0] = x;
    descriptor.position[1] = y;
    descriptor.position[2] = z;
    descriptor.field04 = D_8009FB8C;
    speed = func_150ADA68() * 31.0f + 18.0f;
    /* Narrow each angular offset before applying the yaw or pitch bias. */
    index = (u32)start + (s16)(s32)(((60.0f * headingSine) * radius) * extra) - 64U;
    yawCosine = func_151423D8((u8)(index - 64));
    yawSine = func_151423D8((u8)index);
    index = (s16)(s32)(48.0f * headingCosine) - 20;
    pitchCosine = func_151423D8((u8)(index - 64));
    pitchSine = func_151423D8((u8)index);
    horizontal = speed * pitchSine;
    descriptor.velocity[0] = horizontal * yawCosine;
    descriptor.velocity[1] = -speed * pitchCosine;
    descriptor.velocity[2] = horizontal * yawSine;
    descriptor.field40 = func_150ADA68() * 80.0f + -40.0f;
    descriptor.field44 = 0.0f;
    descriptor.field48 = func_150ADA68() * 80.0f + -40.0f;
    descriptor.duration = 100;
    descriptor.field4C = func_150ADA68() * D_8009FB90 + D_8009FB94;
    descriptor.field00 = 1.0f;
    descriptor.field08 = descriptor.field0C = func_150ADA68() * 72.5f + D_8009FB98;
    descriptor.resource = 28;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = 255;
    descriptor.field61 = 1;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 0;
    descriptor.field6A = 2;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 255;
    func_15132A4C(&descriptor,3,255,0,slot,0);
    return 1;
}


#include <string.h>
s32 func_151422DC(s32,s32,s32,s32,s32,s32,s32);
extern u8 D_8009F968[],D_8009F970[],D_8009F998[],D_8009F9A4[];
extern u8 D_8009F9CC[],D_8009F9D8[],D_8009FA00[],D_8009FA0C[];
extern u8 D_8009FA34[],D_8009FA44[],D_8009FA6C[],D_8009FA78[];
extern u8 D_8009FAA0[],D_8009FAB0[],D_8009FAD8[],D_8009FAE4[],D_8009FB0C[],D_8009FB18[];
extern f32 D_8009FB9C,D_8009FBA0,D_8009FBA4,D_8009FBA8,D_8009FBAC,D_8009FBB0;

/* Capture retail tweak defaults, build the effect, and attach its extra float. */
s32 func_150B3188(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,u32 heading,s32 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 headingCosine,headingSine,horizontal,yawCosine,yawSine,pitchCosine,pitchSine,speed;
    s16 duration;
    f32 fieldBias,fieldRange,speedBase,speedRange,sizeBase,sizeRange,yawScale,pitchScale;
    AngularExtended150B2EB4 descriptor;
    u8 *created;
    f32 payload;
    headingCosine = func_151423D8((u8)(heading - 64U));
    headingSine = func_151423D8((u8)heading);
    duration = func_151422DC(6,(s32)D_8009F968,1,500,300,(s32)D_8009F970,0x742);
    fieldBias = func_151422DC(7,(s32)D_8009F998,-5000,0,0,(s32)D_8009F9A4,0x750) * D_8009FB9C;
    fieldRange = func_151422DC(8,(s32)D_8009F9CC,-5000,0,0,(s32)D_8009F9D8,0x752) * D_8009FBA0;
    speedBase = func_151422DC(9,(s32)D_8009FA00,0,500,0,(s32)D_8009FA0C,0x75A);
    speedRange = func_151422DC(10,(s32)D_8009FA34,0,500,0,(s32)D_8009FA44,0x75C);
    sizeBase = func_151422DC(11,(s32)D_8009FA6C,0,5000,1000,(s32)D_8009FA78,0x761) * D_8009FBA4;
    sizeRange = func_151422DC(12,(s32)D_8009FAA0,0,5000,0,(s32)D_8009FAB0,0x763) * D_8009FBA8;
    yawScale = func_151422DC(13,(s32)D_8009FAD8,-255,255,0,(s32)D_8009FAE4,0x769);
    pitchScale = func_151422DC(14,(s32)D_8009FB0C,-255,255,0,(s32)D_8009FB18,0x76F);
    descriptor.flags = 0x29E9;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.rotation[0] = 0.0f;
    descriptor.rotation[1] = 0.0f;
    descriptor.rotation[2] = 0.0f;
    payload = -18.0f;
    descriptor.position[0] = x;
    descriptor.position[1] = y;
    descriptor.position[2] = z;
    descriptor.field04 = D_8009FBAC;
    speed = func_150ADA68() * speedRange + speedBase;
    /* Narrow each angular offset before applying the yaw or pitch bias. */
    index = (u32)start + (s16)(s32)(((yawScale * headingSine) * radius) * extra) - 64U;
    yawCosine = func_151423D8((u8)(index - 64));
    yawSine = func_151423D8((u8)index);
    index = (s16)(s32)(pitchScale * headingCosine) - 20;
    pitchCosine = func_151423D8((u8)(index - 64));
    pitchSine = func_151423D8((u8)index);
    horizontal = speed * pitchSine;
    descriptor.velocity[0] = horizontal * yawCosine;
    descriptor.velocity[1] = -speed * pitchCosine;
    descriptor.velocity[2] = horizontal * yawSine;
    descriptor.field40 = func_150ADA68() * 4.0f + -2.0f;
    descriptor.field44 = 0.0f;
    descriptor.field48 = func_150ADA68() * 4.0f + -2.0f;
    descriptor.duration = duration + 32;
    descriptor.field4C = func_150ADA68() * fieldRange + fieldBias;
    descriptor.field08 = descriptor.field0C = func_150ADA68() * sizeRange + sizeBase;
    descriptor.field00 = descriptor.field08 * D_8009FBB0;
    descriptor.resource = 28;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = 255;
    descriptor.field61 = 1;
    descriptor.field62 = 0;
    descriptor.field63 = 5;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 0;
    descriptor.field6A = 2;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 32;
    descriptor.field74 = 7;
    created = func_15132A4C(&descriptor,3,255,4,slot,0);
    if (created != 0) {
        memcpy((u8 *)created + 0x170,&payload,4);
    }
    return 1;
}


/* Reset motion above the threshold; otherwise scale its six components. */
s32 func_150B36AC(u8 *record, s32 unused1, s32 unused2, s32 unused3, f32 offset, void *unused6) {
    f32 vertical = *(f32 *)(record + 0x48);
    f32 scale;
    (void)unused1;
    (void)unused2;
    (void)unused3;
    (void)unused6;

    *(f32 *)(record + 0x3C) = *(f32 *)(record + 0x10) + offset;
    if (*(f32 *)(record + 0x170) < vertical) {
        *(u32 *)(record + 0x60) = *(u32 *)(record + 0x60) & ~7u;
        *(u32 *)(record + 0x60) = *(u32 *)(record + 0x60) & ~8u;
        *(u32 *)(record + 0x60) = *(u32 *)(record + 0x60) & ~0x40u;
        *(u32 *)(record + 0x60) = *(u32 *)(record + 0x60) & ~0x20u;
        *(f32 *)(record + 0x44) = 0.0f;
        *(f32 *)(record + 0x48) = 0.0f;
        *(f32 *)(record + 0x4C) = 0.0f;
        if (*(s16 *)(record + 0x64) >= 33) {
            *(s16 *)(record + 0x64) = 32;
        }
    } else {
        scale = *(f32 *)(record + 0x14);
        *(f32 *)(record + 0x44) *= scale;
        *(f32 *)(record + 0x48) = -vertical * scale;
        *(f32 *)(record + 0x4C) *= scale;
        *(f32 *)(record + 0x50) *= scale;
        *(f32 *)(record + 0x54) *= scale;
        *(f32 *)(record + 0x58) *= scale;
    }
    return 1;
}

s32 func_150B378C(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C) << 4;

    if (temp_v1 >= 0x100) {
        temp_v1 = 0xFF;
    }
    if (temp_v1 < *(temp_v0 + 0x1B)) {
        *(temp_v0 + 0x1B) = temp_v1;
    }
    return 1;
}

#include "structs.h"
typedef struct { f32 x,y,z; u8 opaque0C[8]; } Position150B37C8;
typedef struct {
    s32 flags; s16 duration; u8 kind,opaque07;
    s32 field08,field0C;
    u8 field10,field11,field12,field13,field14,field15,opaque16[2];
    u32 resource; u8 opaque1C[12];
} Descriptor150B37C8;
typedef struct { s16 entries[3]; } Choices150B37C8;
typedef struct {
    vertex position; s16 duration,field0E; s32 active;
    u8 opaque14,count,opaque16[6];
} Request150B37C8;
typedef struct {
    f32 field00; vertex velocity; f32 field10;
    u8 opaque14[4],field18,kind,alpha,field1B,opaque1C[4];
} Payload150B37C8;
typedef struct {
    s32 field00,field04,field08,field0C,field10,field14,field18;
    u8 field1C,field1D,opaque1E[2];
} Render150B37C8;
extern Choices150B37C8 D_80088700;
s32 func_150ADA20(void);
struct210 *func_1513C73C(s32,u8,u8,s32,f32,f32,f32,f32,f32,u8,u8,s32,u8,s32);
void *func_15147DA0(void *,void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,void *,s32,u8,s32);

/* Submit the actor's captured position effect and its live secondary payload. */
s32 func_150B37C8(u8 *actor,f32 previousX,f32 previousY,f32 previousZ,
    f32 height,void *parameter) {
    u8 *record=*(u8 **)(actor+0x98);
    Position150B37C8 *positions=*(Position150B37C8 **)(actor+0x94);
    Descriptor150B37C8 descriptor;
    f32 range;
    Choices150B37C8 choices=D_80088700;
    Request150B37C8 request;
    Payload150B37C8 payload;
    Render150B37C8 render;
    s32 byteDraw,parity;
    record[0x20]=4;
    range=func_150ADA68()*50.0f+50.0f;
    descriptor.kind=choices.entries[(u32)func_150ADA20()%3U];
    descriptor.field08=0;
    descriptor.field0C=0;
    descriptor.flags=17;
    descriptor.duration=150;
    descriptor.field10=record[0x1B];
    descriptor.field11=record[0x1A];
    descriptor.field12=0;
    descriptor.field13=0;
    descriptor.field14=0;
    descriptor.field15=255;
    descriptor.resource=0x30002;
    /* Capture one byte draw, then combine the following two low bits. */
    byteDraw=func_150ADA20();
    parity=func_150ADA20();
    parity=(func_150ADA20()&1)+(parity&1);
#if defined(__sgi) && !defined(__GNUC__)
    /* Finish both random draws for parity before staging the submission. */
submitActorDescriptor: ;
#endif
    func_1513C73C((s32)&descriptor,1,0,(s32)parameter,positions[*(s8 *)(actor+0x2D)].x,height,positions[*(s8 *)(actor+0x2D)].z,range,range,
        byteDraw&255,parity,0,actor[0x0C],actor[1]);
    render.field00=0;
    render.field04=1;
    render.field08=0x160600;
    render.field0C=3;
    render.field10=16;
    render.field14=128;
    render.field18=32;
    render.field1C=0;
    render.field1D=9;
    request.active=1;
    request.field0E=1;
    payload.field18=8;
    payload.kind=record[0x19];
    payload.alpha=record[0x1A];
    payload.field1B=record[0x1B];
    request.position.x=positions[*(s8 *)(actor+0x2D)].x;
    request.position.y=height;
    request.position.z=positions[*(s8 *)(actor+0x2D)].z;
    request.count=actor[0x25];
    request.duration=60;
    payload.field00=*(f32 *)(record+0)*0.75f;
    payload.field10=*(f32 *)(record+0x10);
    payload.velocity.x=*(f32 *)(record+4);
    payload.velocity.y=func_150ADA68()*15.0f+15.0f;
    payload.velocity.z=*(f32 *)(record+0x0C);
    func_15147DA0(&request,&payload,0,1,7,0,0,0,0,0,0,&render,0,actor[0x0C],actor[1]);
    return 1;
}
