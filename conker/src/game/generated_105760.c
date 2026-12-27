#include <ultra64.h>
#include "structs.h"

/* Actor material callbacks and contact effects from asm/105760.s. */

void func_150D82B0(s32 arg0) {
}

extern s32 D_80090298[];
extern f32 D_800A0B10;

/* Select the animation material and move its first tile-size command. */
s32 func_150D82BC(u8 *material, u8 *actor) {
    u8 *animation;
    Gfx *commands;
    s32 index;
    f32 fraction;
    s32 offset;
    s32 coordinate;
    s32 previous;

    animation = *(u8 **)(actor + 0x2D0);
    if (animation == NULL) return 0;
    *(s16 *)(material + 0x18) = D_80090298[6];
    if (*(u16 *)(actor + 0x84) == 13) {
        if (*(f32 *)(animation + 8) >= 23.0f &&
            *(f32 *)(animation + 8) <= 40.0f) {
            *(s16 *)(material + 0x18) = D_80090298[7];
            fraction = *(f32 *)(animation + 8) - 23.0f;
            fraction *= D_800A0B10;
            commands = **(Gfx ***)(material + 0x24);
            for (index = 0; *(s8 *)&commands[index] != -14; index++) {}
            commands += index;
            previous = (*(s32 *)commands >> 12) & 0xFFF;
            offset = 70.0f * fraction + 2.0f;
            coordinate = offset;
            if (offset < 0) coordinate = offset + previous;
            commands->words.w0 = ((coordinate & 0xFFF) << 12) | 0xF2000000 | 2;
        }
    }
    return 0;
}

extern s32 D_800BE9E4;
extern f32 D_800A0B14;

/* Advance the animation-gated material transition and its tile coordinate. */
s32 func_150D83D8(u8 *material, u8 *actor) {
    Gfx *commands;
    s32 index;
    s32 counter;
    f32 fraction;
    s32 coordinate;

    /* Tick arithmetic wraps before the signed bounds tests. */
    switch (*(s32 *)(material + 0x38)) {
        case 0:
            *(s32 *)(material + 0x3C) = 50;
            *(s16 *)(material + 0x18) = D_80090298[27];
            if (*(u16 *)(actor + 0x84) == 0x18D &&
                *(f32 *)(*(u8 **)(actor + 0x2D0) + 8) >= 46.0f) {
                *(s32 *)(material + 0x38) = 1;
                *(s16 *)(material + 0x18) = D_80090298[28];
            }
            counter = *(s32 *)(material + 0x3C);
            break;
        case 1:
            *(u32 *)(material + 0x3C) += (u32)D_800BE9E4;
            counter = *(s32 *)(material + 0x3C);
            if (counter >= 100) {
                *(s32 *)(material + 0x3C) = 100;
                *(s32 *)(material + 0x38) = 2;
            }
            counter = *(s32 *)(material + 0x3C);
            break;
        case 2:
            if (*(u16 *)(actor + 0x84) == 0x18E &&
                *(f32 *)(*(u8 **)(actor + 0x2D0) + 8) >= 34.0f) {
                *(s32 *)(material + 0x38) = 3;
            }
            counter = *(s32 *)(material + 0x3C);
            break;
        case 3:
            counter = (s32)((u32)*(s32 *)(material + 0x3C) - ((u32)D_800BE9E4 << 2));
            *(s32 *)(material + 0x3C) = counter;
            if (counter <= 0) {
                *(s32 *)(material + 0x3C) = 0;
                *(s32 *)(material + 0x38) = 4;
                counter = 0;
            }
            break;
        default:
            counter = *(s32 *)(material + 0x3C);
            break;
    }
    fraction = (f32)counter * D_800A0B14;
    commands = **(Gfx ***)(material + 0x24);
    for (index = 0; *(s8 *)&commands[index] != -14; index++) {}
    coordinate = 120.0f * fraction + 2.0f;
    commands[index].words.w0 = (coordinate & 0xFFF) | 0xF2002000;
    return 0;
}


u8 *func_150D8590(u16 *arg0, s32 arg1) {
    arg0[0] = 0x42;
    arg0[1] = 0;
    return (u8 *)(arg0 + 2);
}

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;

typedef struct HeightCoordinates71820 {
    s16 values[9];
} HeightCoordinates71820;

typedef struct HeightActor71820 {
    u8 pad0[0x14];
    f32 x;
    u8 pad18[4];
    f32 z;
    u8 pad20[0xD8];
    u32 flags;
    u8 padFC[0x84];
    f32 height;
    u32 metadata;
    u8 pad188[4];
    HeightCoordinates71820 vertices;
    u8 pad19E[2];
    u16 entityIndex;
} HeightActor71820;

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
} Emission150D85AC;

extern f32 D_800A0B18, D_800A0B1C, D_800A0B20, D_800A0B24;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void func_150E83AC(struct17 *, s16, u8, s32);
void func_15153634(Emission150D85AC *, u8, u8, s32);

/* Use the actor's stored height unless the probe finds a flagged surface. */
void func_150D85AC(HeightActor71820 *actor) {
    struct17 position;

    position.unk0 = actor->x;
    position.unk4 = actor->height;
    position.unk8 = actor->z;

    {
        f32 probe[3];
        HeightResult71820 ground;
        Emission150D85AC emission;

        {
            u32 lifetime, shade;
            f32 sample;

            probe[0] = position.unk0;
            probe[1] = position.unk4 + 100.0f;
            probe[2] = position.unk8;
            func_1504715C(&ground, actor);
            if (func_15046C80(probe, 0, position.unk4 - 200.0f, &ground) && (ground.flags & 1)) {
                position.unk0 = probe[0];
                position.unk4 = ground.height;
                position.unk8 = probe[2];
                /* Draw in retail order before scaling either integer. */
                sample = func_150ADA68();
                shade = func_150ADA20();
                lifetime = func_150ADA20();
                func_150E7FEC(sample * 109.0f + 140.0f, shade % 86U + 170U,
                              ground.vertices, &position, lifetime % 251U + 500U,
                              0, 1, 0, 0, 0, 255, 0);
            }
            func_150E83AC(&position, (u32)func_150ADA20() % 62U + 120U, 255, 1);
        }

        /* The packet leaves the reserved bytes untouched. */
        emission.count = 26;
        emission.countRange = 7;
        emission.kind = 108;
        emission.field06 = 0x5103;
        emission.header = 0x200005;
        emission.field0C = 0;
        emission.field10 = 30;
        emission.field12 = 10;
        emission.field14 = 0;
        emission.field18 = 0;
        emission.field1F = 255;
        emission.field1C = 185;
        emission.field1D = 199;
        emission.field1E = 196;
        emission.field20 = 149;
        emission.field21 = 145;
        emission.field22 = 126;
        emission.field23 = 100;
        emission.field24 = 155;
        emission.field25 = 255;
        emission.field26 = 30;
        emission.field28 = 8;
        emission.field2A = 30;
        emission.field2C = D_800A0B18;
        emission.field30 = 150.0f;
        emission.field34 = 298.0f;
        emission.position.unk0 = position.unk0;
        emission.position.unk4 = position.unk4 + 35.0f;
        emission.position.unk8 = position.unk8;
        emission.field44 = 0;
        emission.field46 = -16;
        emission.field48 = 255;
        emission.field4A = 20;
        emission.field4C = 18.0f;
        emission.field50 = 18.0f;
        emission.flags = 0x840E07;
        emission.field60 = 16;
        emission.field61 = -1;
        emission.field62 = 8;
        emission.field63 = 6;
        emission.field64 = 1;
        emission.field54 = D_800A0B1C;
        emission.field58 = D_800A0B20;
        emission.payloadValue = D_800A0B24;
        func_15153634(&emission, 255, 255, 1);
    }
}

s32 func_150D88AC(u8 *arg0) {
    if (*(u8 *) (*(u8 **) (arg0 + 0x18) + 0x6F) != 0) {
        *(u8 *) (*(u8 **) (arg0 + 0x14) + 9) = 0;
    } else {
        *(u8 *) (*(u8 **) (arg0 + 0x14) + 9) = 1;
    }
    return 1;
}

void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
/* Transform the attachment offset selected by bytes 3..6. */
/* Retail leaves joint/x/z uninitialized for other selector bytes. */
s32 func_150D88E0(f32 *position, u8 *owner, u8 selector) {
    s32 joint;
    f32 x;
    f32 y;
    f32 z;
    switch (selector) {
        case 3: joint = 18; x = -7.0f; z = 30.0f; break;
        case 4: joint = 21; x = -4.0f; z = 35.0f; break;
        case 5: joint = 15; x = 5.0f; z = 20.0f; break;
        case 6: joint = 24; x = 5.0f; z = 31.0f; break;
    }
    y = 0.0f;
    func_150A7960((f32 *)(*(u8 **)(owner + 0x1D4) + joint * 64), x, y, z, &x, &y, &z);
    position[0] = x;
    position[1] = y;
    position[2] = z;
    return 1;
}

s32 func_150D8A20(s32 arg0, s32 arg1) {
    return 8;
}

extern f32 D_800A0B30;
extern f32 D_800A0B34;
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* Use the callback selector byte to emit both coordinate effects. */
/* Keep the complete three-word callback ABI, including the unused third word. */
void func_150D8A34(u8 *owner, s32 selector, s32 unused) {
    f32 position[3];

    if (*(s32 *)(owner + 0x1D4) != 0) {
        func_150D88E0(position, owner, (u8)selector);
        func_151875E0(position[0], position[1], position[2], 30, 15, 7,
                     D_800A0B30, D_800A0B34);
        func_15165F80(-1, (s32)position[0],
                     (s32)(*(f32 *)(owner + 0x180) + 4.0f),
                     (s32)position[2], 4, 50, 0, 255, 0);
    }
}
