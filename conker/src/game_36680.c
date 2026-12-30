#include <ultra64.h>

#include "functions.h"
/* The first word is the base pointer, not an inline array of records. */
#define D_800D3098 D_800D3098_legacy_array
#include "variables.h"
#undef D_800D3098

typedef struct {
    s16 x, y, z;
    u8 reserved06[0xF];
    u8 kindFlags, flags, reserved17;
    u32 color, parameters, action;
    u8 reserved24[0x10];
} LightRecord36680;

typedef struct {
    s32 next;
    LightRecord36680 *record;
} LightLink36680;

extern LightRecord36680 *D_800D3098;
s32 allocate_memory(s32 size, s32 color, s32 side, s32 flags);
struct226 *func_1515D5AC(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
void func_15009334(u32 index);

struct225 *func_151623F4(struct226 *, u8, u8, u8, s8, s16, u8, s32);
struct225 *func_1516295C(struct226 *owner, u8 selector, u8 kind, u8 flags, s16 duration, s8 callback, s8 tag0, s8 tag1, s8 tag2, s8 tag3, s32 extraSize, u8 priority, s32 category);

u32 func_1502B8E0(void *buffer, u32 cap, u32 depth, ...);

typedef struct { u8 values[2][3]; } EffectSelectorTable36680;
typedef struct {
    f32 unk0;
    f32 unk4;
    u8 *record;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} UnkB060C;
extern EffectSelectorTable36680 D_80082BEC;
extern s32 D_800BE9F0;
s32 func_150B060C(u8, UnkB060C *);
struct225 *func_1516037C(Header *, struct226 *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct { u8 values[6]; } EffectPointIds36680;
extern EffectPointIds36680 D_80082BF4;
u8 *func_151149AC(u8);

typedef struct { u8 flags, value; u16 span; s16 first, second; u8 divisor, retained09; } ChannelPreset36680;
extern ChannelPreset36680 D_80095CE0[];
extern u8 D_800DDBD0[], D_800DDBE0[], D_800DDBF0[], D_800DDBC0[], D_800DDC80[], D_80095CC4[], D_800DDC20[];
extern s16 D_800BE438[][2];
extern u16 D_800BE478[];

/* The six handlers receive the same three signed xyz pointers. */
typedef const s16 *InterpolationPoints36680[3];
extern const f32 D_80095C64[12][2];

/* Generated placeholder declarations. */
void func_1500A6D8(struct226 *actor, s32 command);
void func_1500A7E8(struct226 *actor, s32 command);
void func_1500AC14(void);
void func_1500AD84(s32, u32, u32);
s32 func_1500AF08();
/* End generated placeholder declarations. */

void func_150091D0(void) {
    int tmp0 = 127;

    D_800DCD78 = 0;
    D_800DCD7C = 1;
    D_800DCD80 = 0;
    D_800DCD84 = 0;

    func_1515D4D4(255, 255, 255, 0);

    D_800DCD24[0] = 0;
    D_800DCD24[1] = 0;
    D_800DCD24[2] = 0;

    D_800DCD28[0] = 255;
    D_800DCD28[1] = 255;
    D_800DCD28[2] = 255;

    if (0) {};

    D_800DCD30 = tmp0;
    D_800DCD31 = 0;
    D_800DCD32 = 0;

    D_800DCD33 = tmp0;
    D_800DCD34 = 0;
    D_800DCD35 = 0;

    D_800DCD36 = tmp0;
    D_800DCD37 = 0;
    D_800DCD38 = 0;

    D_800DCD39 = tmp0;
    D_800DCD3A = 0;
    D_800DCD3B = 0;
    D_800DCD3C = 0;
    D_800DCD3D = 0;
    bzero(&D_800DCD40, 56);
}

void func_150092DC(void) {
    u32 i;
    for (i = 0; i < D_800D3094; i++) {
        func_15009334(i);
    }
}

/* Dispatch packed level lighting records. Reload the record base after external calls. */
void func_15009334(u32 index) {
    s32 kind;
    s32 bgr[3];
    struct226 *light;
    s32 x, y, z, type, alpha, mode, flags, callback;
    u32 color;
    LightLink36680 *link;

    kind = D_800D3098[index].kindFlags >> 2;
    switch (kind) {
    case 9:
    case 10:
    case 16:
        color = D_800D3098[index].color;
        bgr[2] = color & 0xFF;
        bgr[1] = (color >> 8) & 0xFF;
        bgr[0] = (color >> 16) & 0xFF;
        D_800D3098[index].flags |= 4;
        switch (kind) {
        case 10:
            func_1515D4D4(bgr[2], bgr[1], bgr[0], 0);
            if (D_800D3098[index].action != 0) {
                func_1500AB5C(D_800D3098[index].action);
            }
            break;
        case 9:
            x = D_800D3098[index].x;
            y = D_800D3098[index].y;
            z = D_800D3098[index].z;
            type = (D_800D3098[index].parameters >> 8) & 0xFF;
            alpha = (D_800D3098[index].color >> 24) & 0x7F;
            mode = (D_800D3098[index].color >> 31) & 1;
            callback = D_800D3098[index].action & 0xFFFF;
            flags = (D_800D3098[index].action >> 16) & 0xFFFF;
            light = func_1515D5AC(x, y, z, type, bgr[2], bgr[1], bgr[0], alpha, mode, flags);
            if (light != NULL && callback != 0) {
                func_1500A94C((s32)light, callback);
            }
            break;
        case 16:
            D_800DCD24[0] = bgr[2];
            D_800DCD24[1] = bgr[1];
            D_800DCD24[2] = bgr[0];
            D_800DCD28[0] = D_800D3098[index].parameters & 0xFF;
            D_800DCD28[1] = (D_800D3098[index].parameters >> 8) & 0xFF;
            D_800DCD28[2] = (D_800D3098[index].parameters >> 16) & 0xFF;
            D_800DCD3C = (D_800D3098[index].parameters >> 24) & 0xFF;
            D_800DCD3D = (D_800D3098[index].color >> 24) & 0xFF;
            break;
        }
        break;
    case 15:
        {
            enum { LINK_BYTES = sizeof(*link) };

            link = (LightLink36680 *)allocate_memory(LINK_BYTES, 1, 0, 0);
            link->record = &D_800D3098[index];
            link->next = D_800DCD80;
            D_800DCD80 = (s32)link;
        }
        break;
    case 24:
        link = (LightLink36680 *)allocate_memory(sizeof(*link), 1, 0, 0);
        link->record = &D_800D3098[index];
        link->next = D_800DCD84;
        D_800DCD84 = (s32)link;
        break;
    }
}

void func_150095D8(s32 arg0, s32 arg1) {
    func_1516127C(arg0, 0xFF, 1);
}

void func_15009600(s32 arg0, s32 arg1) {
    func_15161334(arg0, 0xFF, 1);
}

void func_15009628(s32 arg0, s32 arg1) {
    struct220 tmp;
    u8 sp24[4] = D_80082BE0; // {1, 2, 3, 4};
    tmp.unk0 = 0;
    tmp.unk1 = -1;
    tmp.unk2 = 300;
    tmp.unk4 = sp24[arg1 - 3];

    func_1516037C((Header *)&tmp, (struct226 *)arg0, 0, 255, 1);
}

void func_1500969C(s32 arg0, s32 arg1) {
    func_15161408(arg0, 0xFF, 1);
}

void func_150096C4(s32 arg0, s32 arg1) {
    struct220 tmp;
    u8 sp24[5] =  D_80082BE4; // {10, 9, 12, 11, 7};
    tmp.unk0 = 0;
    tmp.unk1 = -1;
    tmp.unk2 = 300;
    tmp.unk4 = sp24[arg1 - 8];

    func_1516037C((Header *)&tmp, (struct226 *)arg0, 0, 255, 1);
}

void func_15009740(s32 arg0, s32 arg1) {
    func_15161494(arg0, 0xFF, 1);
}

void func_15009768(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 0, 0, 0xE, 0xFF, 1);
}

void func_150097A4(s32 arg0, s32 arg1) {
    func_15161540(arg0, 0xFF, 1);
}

void func_150121C0(s32 sourceWord);

void func_150097CC(s32 arg0, s32 arg1) {
    s32 temp_v0 = func_151615F8(arg0, 0, 2, 0xE, 0xFF, 1);
    if (temp_v0 != 0) {
        func_150121C0(temp_v0);
    }
}

void func_15009818(s32 arg0, s32 arg1) {
    func_151B8DB0(arg0, 0, 0xFF, 1);
}

void func_15009844(s32 arg0, s32 arg1) {
    func_151B8DB0(arg0, 1, 0xFF, 1);
}

void func_15108850(s32);

void func_15009870(s32 arg0, s32 arg1) {
    func_15108850(arg0);
}

void func_15009894(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 1, 0, 0xE, 0xFF, 1);
}

void func_150098D0(s32 arg0, s32 arg1) {
    func_15162034(arg0, 0xFF, 1);
}

void func_150098F8(s32 arg0, s32 arg1) {
    func_151623F4((struct226 *)arg0, 1, 22, 0, -1, 300, 0xFF, 1);
}

void func_15009944(s32 arg0, s32 arg1) {
    func_15162740(arg0, 1, 6, 0, 300, 2, 0xFF, 1);
}

void func_15009990(s32 arg0, s32 arg1) {
    struct225 *record;
    u8 sp40[4];

    sp40[0] = D_80095B50[arg1];
    record = func_1516295C((struct226 *)arg0, D_80095B48[arg1], D_80095B4C[arg1], 2, 300, 12, -1, 0, -1, 1, 1, 255, 1);
    if (record != 0) {
        /* extraSize=1 reserves this byte after the 0x30-byte payload. */
        memcpy((u8 *)record + 0x48, &sp40, 1);
    }
}

void func_15009A38(s32 arg0, s32 arg1) {
    struct220 tmp;

    tmp.unk0 = 2;
    tmp.unk1 = -1;
    tmp.unk2 = 300;
    tmp.unk4 = D_80095B27[arg1];
    func_1516037C((Header *)&tmp, (struct226 *)arg0, 0, 255, 1);
}

void func_15009AA0(s32 arg0, s32 arg1) {
    func_15162FAC(arg0, 1, 0, 2, 300, 0xD, 0xFF, 1);
}

void func_15009AEC(s32 arg0, s32 arg1) {
    func_15162740(arg0, 2, 6, 0, 300, 2, 0xFF, 1);
}

void func_15009B38(s32 arg0, s32 arg1) {
    func_15162740(arg0, 20, 6, 0, 300, 2, 0xFF, 1);
}

void func_15009B84(s32 arg0, s32 arg1) {
    func_15162740(arg0, 3, 6, 0, 300, 2, 0xFF, 1);
}

void func_15009BD0(s32 arg0, s32 arg1) {
    struct00 *temp_v0; // dummy
    struct221 tmp;

    tmp.unk4 = 0.0f;
    tmp.unk8 = 90.0f;
    tmp.unk0 = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    temp_v0 = func_1516387C(arg0, 2, 16, 300, 0, 12, 255, 1);
    if (temp_v0 != 0) {
        memcpy(&temp_v0->unk18, &tmp, 12);
    }
}

void func_15009C7C(s32 arg0, s32 arg1) {
    struct00 *temp_v0; // dummy
    struct221 tmp;

    tmp.unk4 = 0.0f;
    tmp.unk8 = 50.0f;
    tmp.unk0 = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    temp_v0 = func_1516387C(arg0, 2, 16, 300, 0, 12, 255, 1);
    if (temp_v0 != 0) {
        memcpy(&temp_v0->unk18, &tmp, 12);
    }
}

void func_15009D28(s32 arg0, s32 arg1) {
    func_15163604(arg0, 1, 5, 300, 0, 0, 255, 1);
}

void func_15009D6C(s32 arg0, s32 arg1) {
    func_15163604(arg0, 2, 5, 300, 0, 0, 255, 1);
}

void func_15009DB0(s32 arg0, s32 arg1) {
    func_15162740(arg0, 4, 6, 0, 300, 2, 255, 1);
}

void func_15009DFC(s32 arg0, s32 arg1) {
    func_15162740(arg0, 5, 6, 0, 300, 2, 255, 1);
}

void func_15009E48(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 1, 1, 14, 255, 1);
}

void func_15009E84(s32 arg0, s32 arg1) {
    func_15163604(arg0, 3, 5, 300, 0, 0, 255, 1);
}

void func_15009EC8(s32 arg0, s32 arg1) {
    func_1516381C(arg0, 32, 255, 1);
}

void func_15009EF4(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 1, 3, 35, 255, 1);
}

void func_15009F30(s32 arg0, s32 arg1) {
    func_15163604(arg0, 4, 36, 300, 0, 0, 255, 1);
}

void func_15009F74(s32 arg0, s32 arg1) {
    struct00 *temp_v0; // dummy
    struct221 tmp;

    tmp.unk4 = 0.0f;
    tmp.unk8 = 60.0f;
    tmp.unk0 = func_15187EC0(1, 0.1f, 100, 100, 100, 255, 100, 100);
    temp_v0 = func_1516387C(arg0, 2, 16, 300, 0, 12, 255, 1);
    if (temp_v0 != 0) {
        memcpy(&temp_v0->unk18, &tmp, 12);
    }
}

void func_1500A028(s32 arg0, s32 arg1) {
    func_15163604(arg0, 5, 5, 300, 0, 0, 255, 1);
}

void func_1500A06C(s32 arg0, s32 arg1) {
    func_15163604(arg0, 6, 5, 300, 0, 0, 255, 1);
}

void func_1500A0B0(s32 arg0, s32 arg1) {
    func_15162740(arg0, 7, 6, 0, 300, 2, 255, 1);
}

void func_1500A0FC(s32 arg0, s32 arg1) {
    func_15162740(arg0, 9, 6, 0, 300, 2, 255, 1);
}

void func_1500A148(s32 arg0, s32 arg1) {
    func_15162740(arg0, 10, 6, 0, 300, 2, 255, 1);
}

void func_1500A194(s32 arg0, s32 arg1) {
    func_15162740(arg0, 11, 38, 0, 300, 2, 255, 1);
}

void func_1500A1E0(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 1, 4, 14, 255, 1);
}

void func_1500A21C(s32 arg0, s32 arg1) {
    func_15163604(arg0, 7, 5, 300, 0, 0, 255, 1);
}

void func_1500A260(s32 arg0, s32 arg1) {
    func_15162FAC(arg0, 2, 0, 2, 300, 13, 255, 1);
}

void func_1500A2AC(s32 arg0, s32 arg1) {
    u8 sp1C[4] = D_80095B70;

    func_151B8DB0(arg0, sp1C[arg1 - 0x33], 0xFF, 1);
}

void func_1500A2F4(s32 arg0, s32 arg1) {
    u8 sp1C[2] = D_80095B74;
    func_15164208(arg0, sp1C[arg1 - 0x38], 0xFF, 1);
}

void func_1500A33C(s32 arg0, s32 arg1) {
    func_15163604(arg0, 8, 5, 300, 0, 0, 255, 1);
}

void func_1500A380(s32 arg0, s32 arg1) {
    func_15163604(arg0, 9, 0x28, 300, 0, 0, 255, 1);
}

void func_1500A3C4(s32 arg0, s32 arg1) {
    func_15162740(arg0, 15, 6, 0, 300, 2, 255, 1);
}

void func_1500A410(s32 arg0, s32 arg1) {
    func_15163604(arg0, 10, 5, 300, 0, 0, 255, 1);
}

void func_1500A454(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 0, 5, 14, 255, 1);
}

void func_1500A490(s32 arg0, s32 arg1) {
    func_15163604(arg0, 11, 5, 300, 0, 0, 255, 1);
}

void func_1500A4D4(s32 arg0, s32 arg1) {
    func_15163604(arg0, 12, 41, 300, 0, 0, 255, 1);
}

void func_1500A518(s32 arg0, s32 arg1) {
    func_15163604(arg0, 13, 41, 300, 0, 0, 255, 1);
}

void func_1500A55C(s32 arg0, s32 arg1) {
    func_151623F4((struct226 *)arg0, 1, 22, 0, -1, 300, 255, 1);
}

void func_1500A5A8(s32 arg0, s32 arg1) {
    func_15162740(arg0, 17, 6, 0, 300, 2, 255, 1);
}

void func_1500A5F4(s32 arg0, s32 arg1) {
    func_15162740(arg0, 18, 6, 0, 300, 2, 255, 1);
}

void func_1500A640(s32 arg0, s32 arg1) {
    func_15162740(arg0, 19, 6, 0, 300, 2, 255, 1);
}

void func_1500A68C(s32 arg0, s32 arg1) {
    func_15162740(arg0, 21, 6, 0, 300, 2, 255, 1);
}

/* Select the category-specific payload for commands 0x49..0x4B and spawn it. */
void func_1500A6D8(struct226 *actor, s32 command) {
    Header header;
    UnkB060C payload;
    s32 variant = 0;
    EffectSelectorTable36680 ids = D_80082BEC;
    struct225 *effect;

    if (D_800BE9F0 == 6) {
        variant = 1;
    } else {
        variant = 0;
    }
    if (func_150B060C(ids.values[variant][command - 0x49], &payload) != 0) {
        header.unk0 = 0;
        header.unk1 = 23;
        header.unk2 = 300;
        header.unk4 = 0;
        effect = func_1516037C(&header, actor, sizeof(payload), 255, 1);
        if (effect != NULL) {
            memcpy((u8 *)effect + 0x18, &payload, sizeof(payload));
        }
    }
}
void func_1500A79C(s32 arg0, s32 arg1) {
    func_15162740(arg0, 22, 6, 0, 300, 2, 255, 1);
}

/* Resolve commands 0x50..0x55's record and spawn its coordinate payload. */
void func_1500A7E8(struct226 *actor, s32 command) {
    Header header;
    UnkB060C payload;
    struct225 *effect;
    EffectPointIds36680 ids = D_80082BF4;

    payload.record = func_151149AC(ids.values[command - 0x50]);
    if (payload.record != NULL) {
        payload.unk0 = -400.0f;
        payload.unk4 = 4.0f;
        payload.unkC = (f32)*(s16 *)(payload.record + 0x10);
        payload.unk10 = (f32)*(s16 *)(payload.record + 0x12);
        payload.unk14 = (f32)*(s16 *)(payload.record + 0x14);
        header.unk0 = 0;
        header.unk1 = 23;
        header.unk2 = 300;
        header.unk4 = 0;
        effect = func_1516037C(&header, actor, sizeof(payload), 255, 1);
        if (effect != NULL) {
            memcpy((u8 *)effect + 0x18, &payload, sizeof(payload));
        }
    }
}
void func_1500A8C8(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 0, 6, 0xE, 255, 1);
}

void func_1500A904(s32 arg0, s32 arg1) {
    u8 tmp = arg1 - 80;
    func_151615F8(arg0, 1, tmp, 0xE, 255, 1);
}

void func_1500A94C(s32 arg0, s32 arg1) {
    if ((arg1 > 0) && (arg1 < 89)) {
        if (D_80082BFC[arg1]) {
            D_80082BFC[arg1](arg0);
        }
    }
}

void func_1500A990(s32 arg0) {
    struct164 tmp;
    f32 phi_f18;
    struct164 *temp_v0;

    tmp.unk0 = 35.0f;
    tmp.unk4 = 35.0f;
    tmp.unk8 = 60.0f;
    tmp.unkC = 34.0f;
    tmp.unk10 = 30.0f;
    tmp.unk14 = 50.0f;

    phi_f18 = (u32)(osGetCount() * func_150ADA20()) & 0xFFFF;
    phi_f18 *= D_80095BB8;
    tmp.unk18 = (phi_f18 + phi_f18) * D_80095BBC;

    phi_f18 = (u32)(osGetCount() * func_150ADA20()) & 0xFFFF;
    phi_f18 *= D_80095BC0;
    tmp.unk1C = (phi_f18 + phi_f18) * D_80095BC4;

    phi_f18 = (u32)(osGetCount() * func_150ADA20()) & 0xFFFF;
    phi_f18 *= D_80095BC8;

    tmp.unk20 = (phi_f18 + phi_f18) * D_80095BCC;
    tmp.unk24 = D_80095BD0;
    tmp.unk28 = D_80095BD4;
    tmp.unk2C = D_80095BD8;

    temp_v0 = func_15149130(300, -1, 45, -1, 0, 0, 48, 255, 1);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk28, &tmp, 48);
    }
}

void func_1500AB5C(s32 arg0) {
    if ((arg0 > 0) && (arg0 < 6)) {
        if (D_80082D60[arg0] != 0) {
            D_80082D60[arg0]();
        }
    }
}

void func_1500ABA0(s32 arg0) {
    bzero(&D_800BE4A0, 60);
    func_1502B8E0(&D_800BE4A0, 60, 3, 12, arg0, 10);
    bzero(&D_800DDA90, 240);
    bzero(&D_800DD478, 1560);
}


typedef struct { u16 first, second; } ResourceDimensions36680;
extern ResourceDimensions36680 D_800DDB80[15];
u32 func_1502B020(u32 *, u32, ...);

/* Initialize resource slots and derive their descriptor dimensions. */
void func_1500AC14(void) {
    s32 index;
    s32 outputOffset;
    u32 size;
    u32 id;
    u32 value;
    u32 divisor;
    ResourceSlot *slot;
    ResourcePreset *preset;
    ResourceDimensions36680 *dimensions;

    slot = D_800DDA90;
    preset = D_800BE4A0;
    for (index = 0, outputOffset = 0; index < 15;
         index++, slot++, outputOffset += 4, preset++) {
        id = preset->id;
        slot->address = 0;
        slot->pending = NULL;
        slot->alignedSize = 0;
        slot->state = 0;
        if (id == 255) continue;
        /* Preset 59 loads even when this slot is disabled. */
        if (D_800BE478[index] != 0 || (id == 59) != 0) {
            dimensions = (ResourceDimensions36680 *)((u8 *)&D_800DDB80 + outputOffset);
            value = func_1502B020(&size, 2, 0, id);
            divisor = size;
            slot->address = value;
            slot->alignedSize = (divisor + 15U) & ~15U;
            value = D_80095CE0[id].span;
            if (divisor == 0 || value == 0) {
                value = 0;
                slot->address = 0;
            }
            divisor = D_80095CE0[id].divisor;
            dimensions->first = (divisor << 5) - 1;
            dimensions->second = (((value / divisor) << 6) / 5) - 1;
        }
    }
}
/* Initialize a channel from its preset and option bits. */
void func_1500AD84(s32 slot, u32 preset, u32 options) {
    u8 *channelValue = &D_800DDBD0[slot];
    u32 savedOptions = options;
    s16 value;
    s16 first, second;
    s16 *pair;
    ChannelPreset36680 *entry;

    /* IDO folds this jump and saves options before testing the preset. */
    goto checkPreset;
checkPreset:
    if (preset != 255) {
        entry = &D_80095CE0[preset];
        options = entry->flags;
        value = entry->value;
        *channelValue = value;
        if (options & 0x10) {
            value--;
            *channelValue = value;
            D_800DDBE0[slot] = value;
        } else {
            D_800DDBE0[slot] = 0;
        }
        D_800DDBF0[slot] = (options & 0x80) ? 2 : 1;
        pair = D_800BE438[slot];
        first = entry->first;
        second = entry->second;
        pair[0] = first;
        pair[1] = second;
        D_800DDBC0[slot] = preset;
        D_800DDC80[slot] = savedOptions & 0x7F;
        if (savedOptions & 0x80) D_800DDC00 |= 1U << slot;
        if (options & 1) D_800DDC04 |= 1U << slot;
        if (options & 8) D_800DDC08 |= 1U << slot;
    } else {
        *channelValue = 0;
    }
    D_800BE478[slot] = 0;
    /* Reuse the preset argument for the base byte shared by both outputs. */
    preset = D_80095CC4[slot];
    D_800DDC20[slot * 2] = preset;
    D_800DDC20[slot * 2 + 1] = preset;
}

typedef struct {
    s16 x, y, z;
    u8 texture, selector, preset, retained09, flags, retained0B, first, second;
} ChannelVertex36680;
extern ChannelVertex36680 *D_800DDD18;
s32 func_151EF610(void);

/* Leave the final vertex slot free. Keep the original promoted calls so the
 * callers can pass full words for y, z and flags before narrowing here. */
s32 func_1500AF08(index, channel, texture, x, y, z, spread, flags, sequence)
s32 index;
s32 channel;
s32 texture;
s16 x;
s16 y;
s16 z;
s32 spread;
u8 flags;
s32 sequence;
{
    s16 scale;

    if ((u32)index >= ((u32)*(u16 *)D_800B0DF0->pad18 - 1)) {
        return ((u32)*(u16 *)D_800B0DF0->pad18 - 1);
    }
    D_800DDD18[index].x = x;
    D_800DDD18[index].y = y;
    D_800DDD18[index].z = z;
    if (D_800DDBD0[channel] >= 2) {
        if ((1U << channel) & D_800DDC00) {
            D_800DDD18[index].selector = (channel << 2) + (sequence & 1);
        } else {
            D_800DDD18[index].selector = (index & 3) + (channel << 2);
        }
    } else {
        D_800DDD18[index].selector = 60;
    }
    D_800DDD18[index].texture = ((u32)texture << 5) | channel;
    D_800DDD18[index].flags = flags;
    D_800DDD18[index].preset = D_800DDBC0[channel];
    if (spread) {
        /* The retail add/subtract pair cancels modulo 2^32. */
        scale = (func_151EF610() % spread + (u32)spread) - (u32)spread + 256;
        D_800DDD18[index].first = (D_800BE438[channel][0] * scale) >> 10;
        if (D_80095CE0[D_800DDBC0[channel]].flags & 4) {
            scale = (u32)(func_151EF610() % spread) * 4 + scale;
        }
        D_800DDD18[index].second = (D_800BE438[channel][1] * scale) >> 10;
    } else {
        D_800DDD18[index].first = D_800BE438[channel][0] >> 2;
        D_800DDD18[index].second = D_800BE438[channel][1] >> 2;
    }
    return index + 1;
}

/* Emit weighted vertices from three points, advancing the vertex index.
 * The callback descriptor supplies count (0..12) and three signed xyz points.
 * Preserve the retail nonzero/equality loop and reload points after each emit.
 * The publisher accepts nine promoted argument words; its
 * x coordinate is canonical signed16, while y/z travel as full truncations.
 */
s32 func_1500B1F4(s16 count, u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    u32 index = 0;
    const f32 (*weights)[2];
    const s16 *first;
    const s16 *second;
    const s16 *third;
    f32 edge, blend;
    f32 baseX, baseY, baseZ;
    s16 x;
    s32 y, z;

    if (count != 0) {
        weights = D_80095C64;
        do {
            first = points[0];
            second = points[1];
            third = points[2];
            edge = (*weights)[0];
            blend = (*weights)[1];
            baseX = (f32)(second[0] - first[0]) * edge + (f32)first[0];
            baseY = (f32)(second[1] - first[1]) * edge + (f32)first[1];
            x = (s32)(((f32)third[0] - baseX) * blend + baseX);
            y = (s32)(((f32)third[1] - baseY) * blend + baseY);
            baseZ = (f32)(second[2] - first[2]) * edge + (f32)first[2];
            z = (s32)(((f32)third[2] - baseZ) * blend + baseZ);
            vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                                      x, y, z, 128, flags, vertexIndex);
            index++;
            weights++;
        } while (index != (u32)(s32)count);
    }
    return vertexIndex;
}

typedef struct { f32 a[3], b[3], c[3]; } PlanePoints;
extern f32 *D_80082D80[];
extern u16 D_800BE430;
void func_15049350(PlanePoints points);

/* Project offset pairs onto the triangle's plane. A vertical plane keeps
 * the centroid height. Toggle this channel once after the entire pattern.
 * The volatile byte keeps the retail stack reload on each vertex. */
s32 func_1500B3B0(s16 pattern, volatile u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    f32 centerX = 0.0f, centerY = 0.0f, centerZ = 0.0f;
    u32 i;
    f32 x, y, z;
    union { PlanePoints points; f32 p[3][3]; } tri;

    for (i = 0; i < 3; i++) {
        tri.p[i][0] = points[i][0];
        tri.p[i][1] = points[i][1];
        tri.p[i][2] = points[i][2];
        centerX += tri.p[i][0] / 3.0f;
        centerY += tri.p[i][1] / 3.0f;
        centerZ += tri.p[i][2] / 3.0f;
    }
    func_15049350(tri.points);
    for (i = 1; i <= D_80082D80[pattern][0] * 2; ) {
        x = D_80082D80[pattern][i++] + centerX;
        z = D_80082D80[pattern][i++] + centerZ;
        if (D_800CC214 != 0.0f) {
            y = (D_800CC21C - D_800CC210 * x - D_800CC218 * z) / D_800CC214;
        } else {
            y = centerY;
        }
        vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                                  (s16)(s32)x, (s32)y, (s32)z, 128, flags, D_800BE430 >> channel);
    }
    D_800BE430 ^= 1U << channel;
    return vertexIndex;
}

/* Emit a triangle-centroid vertex and start its positional sound. */
s32 func_1500B714(s16 amount, u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    const s16 *third;
    const s16 *first;
    const s16 *second;
    s16 x, y, z;
    u16 volume = amount;
    s32 divisor = 3;

    third = points[2];
    first = points[0];
    second = points[1];
    x = (third[0] + first[0] + second[0]) / divisor;
    y = (third[1] + first[1] + second[1]) / divisor;
    z = (third[2] + first[2] + second[2]) / divisor;
    vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                              x, y, z, 128, flags, vertexIndex);
    if ((f32)(u32)(u16)amount > 62.5f) {
        volume = 62;
    }
    func_1000FA64(0x4D, x, y, z, 0x8000, volume, volume >> 3,
                  0, 0, 0, 0, 0);
    return vertexIndex;
}
/* Emit weighted vertices, then mark the channel state0x57.
 * Retail dispatch uses positive counts1..7; the zero-count path does not
 * establish a retail return value. Matching qualification excludes zero.
 */
s32 func_1500B8F4(s16 count, u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    u32 index = 0;
    const f32 (*weights)[2];
    const s16 *first;
    const s16 *second;
    const s16 *third;
    f32 edge, blend;
    f32 baseX, baseY, baseZ;
    s16 x;
    s32 y, z;

    if (count != 0) {
        weights = D_80095C64;
        do {
            first = points[0];
            second = points[1];
            third = points[2];
            edge = (*weights)[0];
            blend = (*weights)[1];
            baseX = (f32)(second[0] - first[0]) * edge + (f32)first[0];
            baseY = (f32)(second[1] - first[1]) * edge + (f32)first[1];
            x = (s32)(((f32)third[0] - baseX) * blend + baseX);
            y = (s32)(((f32)third[1] - baseY) * blend + baseY);
            baseZ = (f32)(second[2] - first[2]) * edge + (f32)first[2];
            z = (s32)(((f32)third[2] - baseZ) * blend + baseZ);
            vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                                      x, y, z, 0, flags, vertexIndex);
            index++;
            weights++;
        } while (index != (u32)(s32)count);
    }
    D_800DDBD0[channel] = 0x57;
    return vertexIndex;
}
/* Emit weighted vertices, then mark the channel state 0x08.
 * Retail dispatch uses positive counts 1..7; the zero-count path does not
 * establish a retail return value. Matching qualification excludes zero.
 */
s32 func_1500BAB8(s16 count, u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    u32 index = 0;
    const f32 (*weights)[2];
    const s16 *first;
    const s16 *second;
    const s16 *third;
    f32 edge, blend;
    f32 baseX, baseY, baseZ;
    s16 x;
    s32 y, z;

    if (count != 0) {
        weights = D_80095C64;
        do {
            first = points[0];
            second = points[1];
            third = points[2];
            edge = (*weights)[0];
            blend = (*weights)[1];
            baseX = (f32)(second[0] - first[0]) * edge + (f32)first[0];
            baseY = (f32)(second[1] - first[1]) * edge + (f32)first[1];
            x = (s32)(((f32)third[0] - baseX) * blend + baseX);
            y = (s32)(((f32)third[1] - baseY) * blend + baseY);
            baseZ = (f32)(second[2] - first[2]) * edge + (f32)first[2];
            z = (s32)(((f32)third[2] - baseZ) * blend + baseZ);
            vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                                      x, y, z, 0, flags, vertexIndex);
            index++;
            weights++;
        } while (index != (u32)(s32)count);
    }
    D_800DDBD0[channel] = 0x08;
    return vertexIndex;
}
/* Emit weighted vertices, then mark the channel state 0x21.
 * Retail dispatch uses positive counts 1..6; the zero-count path does not
 * establish a retail return value. Matching qualification excludes zero.
 */
s32 func_1500BC7C(s16 count, u8 flags, s32 channel, s32 texture,
                   s32 vertexIndex, const s16 *const points[3]) {
    u32 index = 0;
    const f32 (*weights)[2];
    const s16 *first;
    const s16 *second;
    const s16 *third;
    f32 edge, blend;
    f32 baseX, baseY, baseZ;
    s16 x;
    s32 y, z;

    if (count != 0) {
        weights = D_80095C64;
        do {
            first = points[0];
            second = points[1];
            third = points[2];
            edge = (*weights)[0];
            blend = (*weights)[1];
            baseX = (f32)(second[0] - first[0]) * edge + (f32)first[0];
            baseY = (f32)(second[1] - first[1]) * edge + (f32)first[1];
            x = (s32)(((f32)third[0] - baseX) * blend + baseX);
            y = (s32)(((f32)third[1] - baseY) * blend + baseY);
            baseZ = (f32)(second[2] - first[2]) * edge + (f32)first[2];
            z = (s32)(((f32)third[2] - baseZ) * blend + baseZ);
            vertexIndex = func_1500AF08(vertexIndex, channel, texture,
                                      x, y, z, 0, flags, vertexIndex);
            index++;
            weights++;
        } while (index != (u32)(s32)count);
    }
    D_800DDBD0[channel] = 0x21;
    return vertexIndex;
}

void func_1500BE40(s32 arg0) {
    D_800DDD10[0] = 0;
    D_800DDD10[1] = 0;
    D_800DDD0C = 110;
}

void func_1500BE68(void) {
    D_800DDD1C = 0;
    D_8008CEB0 = 0;
    D_800DDC04 = D_800DDC00 = D_800DDC08 = 0;
    D_800DDD20 = 0;
    func_1500BE40(0);
}


typedef struct { s16 callback, parameter; } ChannelRule36680;
typedef struct {
    s32 (*emit)(s16, u8, s32, s32, s32, const s16 *const *);
    u32 retained04, retained08;
} ChannelHandler36680;
extern ChannelRule36680 D_8008CF00[][8];
extern ChannelHandler36680 D_8008CEB8[];
extern s32 D_8008CEB4;
extern u16 D_800DDC90[];
extern u8 D_800DDC10[];
void func_1510F800(s32 context);
void func_1517B89C(s32 first, s32 last);

/* Initialize channel presets and emit vertices for marked triangles. */
void func_1500BEC0(void) {
    s32 i, channel;
    u32 descriptor, selector;

    func_1500BE68();
    if (*(u16 *)D_800B0DF0->pad18 == 0) return;
    if (D_800BE9F0 == 6 && D_80038080 == 0) return;
    if (D_800BE9F0 == 29) return;
    for (i = 0; i < 15; i++) {
        func_1500AD84(i, D_800BE4A0[i].id, D_800BE4A0[i].retained);
    }
    D_800DDD18 = (ChannelVertex36680 *)allocate_memory(
        *(u16 *)D_800B0DF0->pad18 * sizeof(ChannelVertex36680), 1, 2, 0);
    func_1510F800(0);
    if (D_800DBE5C) {
        for (i = 0; i < D_800DBE4C; i++) {
            descriptor = ((u32 *)D_800DBE5C)[i];
            if (descriptor & 0xF0000) {
                channel = ((descriptor >> 16) & 15) - 1;
                selector = (descriptor >> 20) & 7;
                D_800DDD20 = D_8008CEB8[D_8008CF00[D_800DDC80[channel]][selector].callback].emit(
                    D_8008CF00[D_800DDC80[channel]][selector].parameter,
                    selector, channel, ((descriptor >> 5) & 3) ^ 3,
                    D_800DDD20,
                    (const s16 *const *)(i * sizeof(InterpolationPoints36680) + D_800DBE3C));
                D_800BE478[channel]++;
            }
        }
    }
    /* Clear byte 11 even if a callback left the previous contents intact. */
    for (i = 0; i < D_800DDD20; i++) {
        D_800DDD18[i].retained0B = 0;
    }
    D_8008CEB4 = 0;
    func_1517B89C(0, D_800DDD20 - 1);
    /* Four timers share each of the fifteen channels. */
    for (i = 0; i < 60; i++) {
        channel = i >> 2;
        if (D_800DDBD0[channel]) {
            D_800DDC90[i] = (func_151EF610() % D_800DDBD0[channel]) * 256;
        } else {
            D_800DDC90[i] = 0;
        }
        D_800DDC10[channel] = func_151EF610();
    }
}
