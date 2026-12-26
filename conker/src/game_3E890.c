#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_150113E0(void);
void func_1501175C(struct127 *actor, u8 channel, s32 context);
/* End generated placeholder declarations. */

#if 0
f32 D_800964C0 = 175.5;
f32 D_800964C4 = 115.4000015258789;
f32 D_800964C8 = 1.0420000553131104;
f32 D_800964CC = 0.9010000228881836;
f32 D_800964D0 = 1.2009999752044678;
f32 D_800964D4 = 0.7023000121116638;
f32 D_800964D8 = 2337.0;
f32 D_800964DC = 2220.0;
f32 D_800964E0 = 0.4099999964237213;
f32 D_800964E4 = 0.20000000298023224;
f32 D_800964E8 = 0.3499999940395355;
f32 D_800964EC = 0.3499999940395355;
f32 D_800964F0 = 9.999999974752427e-07;
f32 D_800964F4 = 2337.0;
f32 D_800964F8 = 2220.0;
f32 D_800964FC = 926.0;
f32 D_80096500 = -710.0;
f32 D_80096504 = -339.0;
// dont think these belong here?
f32 D_80096508 = 15.045271873474121;
f32 D_8009650C = 5.8676557540893555;
#endif

extern f32 D_800964C0, D_800964C4, D_800964C8, D_800964CC, D_800964D0, D_800964D4, D_800964D8, D_800964DC, D_800964E0, D_800964E4, D_800964E8, D_800964EC, D_800964F0, D_800964F4, D_800964F8, D_800964FC, D_80096500, D_80096504;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
typedef struct {
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    u8  sp54;
    s8  pad55[0x1];
    s16 sp56;
    s16 sp58;
    u8  pad5A[0x2];
    s32 sp5C;
    s32 sp60;
    u8  sp64;
    u8  sp65;
    u8  sp66;
    u8  sp67;
    f32 sp68;
    f32 sp6C;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 sp88;
    f32 sp8C;
    f32 sp90;
    s32 sp94;
    u8  sp98;
    u8  sp99;
    u8  sp9A;
    u8  sp9B;
    u8 pad9C[16];
    f32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 spCC;
    u8  padD0[0x24];
    f32 spF4;
    u8 padF8[0x8];
    s8 sp100;
    s8 sp101;
    s8 sp102;
    s8 sp103;
    s8 sp104;
#if !defined(__sgi) || defined(__GNUC__)
    /* Retail copies 0x7C bytes from sp+0xAC, extending 0x20 bytes into
     * the caller's frame. Give native builds a defined, zero-filled tail. */
    u8 payloadTail[0x23];
#endif
} EffectGroup3E890;

/* Submit four effects. Each successful allocation receives the same seven floats. */
void func_150113E0(void) {
#if defined(__sgi) && !defined(__GNUC__)
    EffectGroup3E890 tmp;
#else
    EffectGroup3E890 tmp = {0};
#endif
    u8 *effect;

    tmp.spB0 = tmp.spAC = D_800964C0;
    tmp.spB8 = tmp.spB4 = D_800964C4;
    tmp.sp38 = D_800964C8;
    tmp.sp3C = D_800964CC;
    tmp.sp40 = D_800964D0;
    tmp.sp48 = 0.0f;
    tmp.sp4C = 7.0f;
    tmp.sp50 = D_800964D4;
    tmp.startZ = D_800964D8;
    tmp.endZ = D_800964DC;
    tmp.spBC = D_800964E0;
    tmp.sp54 = 3;
    tmp.sp56 = 0x3403;
    tmp.sp58 = 0x12C;
    tmp.sp64 = 0xE6;
    tmp.sp44 = 1.0f;
    tmp.sp5C = 0;
    tmp.sp60 = 0;
    tmp.sp65 = 0x64;
    tmp.sp66 = 0;
    tmp.sp67 = 0xFF;
    tmp.sp68 = 100.0f;
    tmp.sp6C = 100.0f;
    tmp.startX = 520.0f;
    tmp.startY = 72.0f;
    tmp.endX = 520.0f;
    tmp.endY = 72.0f;
    tmp.sp88 = 1.0f;
    tmp.sp8C = 1.0f;
    tmp.sp90 = 1.0f;
    tmp.sp94 = 0xD2012;
    tmp.sp99 = 0xFF;
    tmp.sp98 = 0xFF;
    tmp.sp9A = 0;
    tmp.sp9B = 6;
    tmp.sp100 = 0;
    tmp.sp101 = 0;
    tmp.sp102 = 0;
    tmp.sp103 = 0;
    tmp.sp104 = 0;
    tmp.spF4 = 1.0f;
    tmp.spC0 = D_800964E4;
    tmp.spC4 = D_800964E8;
    tmp.spC8 = D_800964EC;
    tmp.spCC = D_800964F0;

    effect = func_151407D0((u8 *)&tmp + 0x74, 0x7C, (u8 *)&tmp + 0x1C, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x170, &tmp, 28);
    }
    tmp.startX = -520.0f;
    tmp.endX = -520.0f;
    tmp.startY = 72.0f;
    tmp.endY = 72.0f;
    tmp.startZ = D_800964F4;
    tmp.endZ = D_800964F8;
    effect = func_151407D0((u8 *)&tmp + 0x74, 0x7C, (u8 *)&tmp + 0x1C, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x170, &tmp, 28);
    }

    tmp.startZ = D_800964FC;
    tmp.endZ = D_800964FC;
    tmp.startY = 70.0f;
    tmp.endY = 70.0f;
    tmp.startX = D_80096500;
    tmp.endX = -584.0f;
    effect = func_151407D0((u8 *)&tmp + 0x74, 0x7C, (u8 *)&tmp + 0x1C, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x170, &tmp, 28);
    }
    tmp.startX = 506.0f;
    tmp.endX = 506.0f;
    tmp.startY = 47.0f;
    tmp.endY = 47.0f;
    tmp.startZ = D_80096504;
    tmp.endZ = -208.0f;
    effect = func_151407D0((u8 *)&tmp + 0x74, 0x7C, (u8 *)&tmp + 0x1C, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x170, &tmp, 28);
    }
}

extern f32 D_80096508, D_8009650C, D_80096510, D_80096514, D_80096518, D_8009651C, D_80096520, D_80096524;
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
typedef struct { struct127 *actor; u8 id; u8 *effect; struct225 *other; } Links3E890;
typedef struct {
    struct127 *actor; u8 id;
    f32 values[18];
    struct260 *parent;
    f32 scale;
    u8 state;
} Data3E890;
typedef struct {
    u8 type, mode; s16 flags, duration;
    s32 a, b;
    u8 color[4];
    f32 u, v;
    struct17 start, end;
    f32 x, y, z;
    u32 bits;
    u8 params[4];
    s32 next;
    u8 pad[12];
} Setup3E890;

void func_1501175C(struct127 *actor, u8 channel, s32 context) {
    struct260 *parent;
    Links3E890 initial;
    Links3E890 *links;
    Data3E890 data;
    Setup3E890 setup;
    s32 zero[3];
    Header header;

    /* Keep the owner ID with both effects so a reused actor slot can be detected. */
    initial.actor = actor;
    initial.id = actor->unique_id;
    initial.effect = NULL;
    initial.other = NULL;
    parent = func_15149130(300, -1, 84, -1, 0, 52, (struct37 *)16, channel, context);
    if (parent != NULL) {
        {
            enum { LINKS_OFFSET = 40 };

            links = (Links3E890 *)((u8 *)parent + LINKS_OFFSET);
            memcpy(links, &initial, 16);
        }
        data.state = 0;
        data.scale = (actor->xz_scale + actor->y_scale) * 0.5f;
        data.actor = actor;
        data.id = actor->unique_id;
        data.values[0] = D_80096508;
        data.values[2] = D_8009650C;
        data.values[4] = D_80096510;
        data.values[1] = D_80096514;
        data.values[3] = D_80096518;
        data.values[6] = D_8009651C;
        data.values[5] = D_80096520;
        data.values[7] = 0;
        data.values[8] = 0;
        data.values[9] = 160;
        data.values[10] = 95;
        data.values[11] = D_80096524;
        data.values[12] = 0;
        setup.u = 0;
        setup.v = 0;
        data.values[13] = 0;
        data.values[16] = 1;
        data.values[14] = 1;
        data.values[17] = 1;
        data.values[15] = 1;
        data.parent = parent;
        setup.type = 95;
        setup.mode = 9;
        setup.flags = 0x2203;
        setup.duration = 300;
        setup.a = 0;
        setup.b = 0;
        setup.color[0] = 255;
        setup.color[1] = 255;
        setup.color[2] = 255;
        setup.color[3] = 255;
        setup.start = *(struct17 *)&D_800A5480;
        setup.end = *(struct17 *)&D_800A5480;
        setup.x = 1;
        setup.y = 1;
        setup.z = 1;
        setup.bits = 0x40ec0000;
        setup.params[0] = 0;
        setup.params[1] = 255;
        setup.params[2] = 0;
        setup.params[3] = 7;
        setup.next = 0;
        /* The first child is optional. Its private data starts at offset 0x110. */
        links->effect = func_1513D2F0(&setup, (s32)&D_800A4AA0, 0, 37, 0, 29,
                                     ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0, 92, channel, context);
        if (links->effect != NULL) {
            memcpy(links->effect + 0x110, &data, 92);
        }
        /* Submit the second child even if the first allocation failed. */
        header.unk0 = 2;
        header.unk1 = -1;
        header.unk2 = 300;
        header.unk4 = 0;
        zero[0] = 0;
        zero[1] = 0;
        zero[2] = 0;
        links->other = func_151602C0(&header, (Header2 *)zero, 40, 255, 255, 255, 255, 1, 0, channel, context);
    }
}

void func_15011A78(struct127 *arg0, u8 arg1, s32 arg2) {
    struct182 tmp;
    struct37 *temp_v0;

    tmp.unk0 = arg0;
    tmp.unk4 = arg0->unique_id;
    tmp.unk6 = 0;

    temp_v0 = func_15149130(300, -1, 85, -1, 0, 66, 8, arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk28, &tmp, 8);
    }
}
