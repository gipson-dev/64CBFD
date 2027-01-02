#include <ultra64.h>
#include "structs.h"
#include <string.h>

s32 func_150ADA20(void);
f32 func_150ADA68(void);

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    struct17 first, second, third;
    f32 acceleration;
    u32 flags58, zero5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 value66, pad67;
    s16 zero68;
    u8 pad6A[2];
    f32 coefficient;
} SprayDefinition1518CD20;

s32 func_10003C6C(s32, s32, s32, s32, s32);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15145DB4(u8 *, struct17 *, struct17 *, s32);
u8 *func_15130280(SprayDefinition1518CD20 *, u8, void *, s32, u8, s32);

/* Transform a semicircle and its center together, then emit particles
 * with velocity proportional to each point's displacement from the center. */
void func_1518CD20(u8 *cursor, u8 priority, s32 context) {
    s16 count;
    SprayDefinition1518CD20 p;
    struct17 *local, *world;
    u8 *effect;
    f32 payload;
    s16 left, i;
    f32 speed;

    count = left = (u32)func_150ADA20() % 11 + 25;
    if (count <= 0) {
        return;
    }
    local = (struct17 *)func_10003C6C((count + 1) * sizeof(struct17), 3, 1, 0, 1);
    world = (struct17 *)func_10003C6C((count + 1) * sizeof(struct17), 3, 1, 0, 1);
    if (local == NULL || world == NULL) {
        return;
    }

    for (i = 0; i < count; i++) {
        func_1514373C(func_150ADA68() * 3.1415927f + 3.1415927f, 114.0f, &local[i].unk0, &local[i].unk8);
        local[i].unk0 += 111.0f;
        local[i].unk4 = -90.0f;
    }

    /* The last transformed point is the shared origin for every velocity. */
    local[count].unk0 = 111.0f;
    local[count].unk4 = -90.0f;
    local[count].unk8 = 0.0f;
    func_15145DB4(cursor, local, world, count + 1);

    p.paletteIndex = 108;
    p.code08 = 0x5103;
    p.flags00 = 0x200005;
    p.zero04 = 0;
    p.zero0C = 0;
    p.zero10 = 0;
    p.rgba14[0] = 231;
    p.rgba14[1] = 231;
    p.rgba14[2] = 182;
    p.rgba18[0] = 158;
    p.rgba18[1] = 158;
    p.rgba18[2] = 98;
    p.rgba14[3] = 255;
    p.value1C = 255;
    p.second.unk8 = p.second.unk4 = p.second.unk0 = 0.0f;
    p.value1E = 25;
    p.value20 = 10;
    p.flags58 = 0x80CE07;
    p.value60 = 8;
    p.value61 = 6;
    p.value62 = 16;
    p.value63 = -1;
    p.value64 = -1;
    p.value65 = 0;
    p.scale = 1.040569f;
    payload = 0.853381f;

    i = 0;
    do {
        s32 flip;

        p.flags58 &= ~0xC0;
        flip = (func_150ADA20() & 1) ? 0x80 : 0;
        p.flags58 |= ((func_150ADA20() & 1) ? 0x40 : 0) | flip;
        speed = (func_150ADA68() * 202.0f + 250.0f) * 0.001f;
        p.value22 = p.lifetime = (u32)func_150ADA20() % 26 + 25;
        p.extentX = p.extentY = func_150ADA68() * 105.0f + 150.0f;
        p.first = world[i];
        p.third.unk0 = (world[i].unk0 - world[count].unk0) * speed;
        p.third.unk4 = (world[i].unk4 - world[count].unk4) * speed;
        p.third.unk8 = (world[i].unk8 - world[count].unk8) * speed;
        p.acceleration = (func_150ADA68() * 880.0f + 13.0f) * 0.001f;
        p.rgba18[3] = (u32)func_150ADA20() % 176 + 80;
        effect = func_15130280(&p, 1, NULL, 4, priority, context);
        if (effect != NULL) {
            memcpy(effect + 0xA8, &payload, sizeof(payload));
        }
        left--;
        i++;
    } while (left > 0);
}
