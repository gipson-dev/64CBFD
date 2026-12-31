#include <ultra64.h>

#include "functions.h"
#include "variables.h"

extern s32 (*D_80089C70[])(u8 *);
extern s32 (*D_80089CA8[])(u8 *);
extern u8 D_80090B64[];

extern s32 (*D_80089CB8[])(u8 *);
extern s32 (*D_80089D60[])(u8 *);
extern s32 (*D_80089E10[])(u8 *);

/* Generated placeholder declarations. */
void func_1513C060(u8 *record);
Gfx *func_1513CBF0(Gfx *, u8 *, s16);
void func_1513CFE4(u8 *record);
Gfx *func_1513DB00(Gfx *, u8 *, s16);
void func_1513DF9C(void *, s32, u8);
s32 func_1513E6E8(u8 *record);
Vtx *func_1513E83C(u8 *actor, s16 view);
Vtx *func_1513EAD8(u8 *actor, u8 rotated, s16 view);
Vtx *func_1513EE14(u8 *actor, s16 view);
Vtx *func_1513F114(u8 *actor, s16 view);
Gfx *func_1513F4E4(Gfx *cursor, u8 index, u8 *dirty);
s32 func_1513F728(u8 *actor);
Vtx *func_1513FAB4(u8 *actor, u8 alternateOrder, f32 *scale, s16 view);
void func_1513FFF4(u8 *out, u8 index, u8 variant);
void func_151400D0(u8 *out, u8 *input);
Vtx *func_15140190(u8 *actor, s16 view);
Vtx *func_15140410(u8 *actor, f32 *widthAxis, f32 *heightAxis, s16 view);
s32 func_151406AC(s32 token, u32 column, u32 row, s16 bypass);
extern void (*D_80089F64[])(void *, s32, u8);
/* End generated placeholder declarations. */

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);

/* Advance the record lifetime and animation cursor through its two callbacks. */
void func_1513C060(u8 *record) {
    s32 callback;
    s8 remove;
    s32 frames;
    s32 flags;
    s32 adjusted;
    s32 rate;
    s32 limit;
    s32 cursor;

    if ((*(u32 *)(record + 0x10) & 1) == 0) return;
    remove = 0;
    if ((*(u32 *)(record + 0x18) & 1) != 0) {
        *(s16 *)(record + 0x1C) -= D_800BE9E4;
        if (*(s16 *)(record + 0x1C) < 0) remove = 1;
    }
    callback = record[0x80];
    if (callback != 0 && D_80089C70[callback](record) == 0) remove = 1;
    flags = *(u32 *)(record + 0x18);
    if ((flags & 0x8000) != 0 && remove == 0 &&
        *(s16 *)(record + 0x1C) < *(s16 *)(record + 0x3A)) {
        adjusted = *(s16 *)(record + 0x3C) * *(s16 *)(record + 0x1C);
        if (adjusted < record[0x28]) record[0x28] = adjusted;
    }
    if ((s32)(*(u32 *)(record + 0x18) << 15) < 0 && remove == 0 &&
        *(s16 *)(record + 0x1C) < *(s16 *)(record + 0x3A)) {
        adjusted = *(s16 *)(record + 0x3C) * *(s16 *)(record + 0x1C);
        if (adjusted < record[0x28]) record[0x2D] = adjusted;
    }
    if (remove == 0 && (rate = *(s32 *)(record + 0x24)) != 0) {
        frames = D_80090B64[record[0x1E] * 12];
        limit = (frames << 16) - 1;
        *(s32 *)(record + 0x20) += (u32)rate * (u32)D_800BE9E4;
        cursor = *(s32 *)(record + 0x20);
        if (cursor > limit) {
            flags = *(u32 *)(record + 0x18);
            if ((flags & 2) != 0) {
                remove = 1;
            } else if ((flags & 0x40) != 0) {
                *(s32 *)(record + 0x24) = 0;
                *(s32 *)(record + 0x20) = limit;
            } else if ((flags & 4) != 0) {
                *(s32 *)(record + 0x20) = limit - cursor % limit;
                *(s32 *)(record + 0x24) = (u32)0 - (u32)rate;
            } else {
                do {
                    cursor = (u32)*(s32 *)(record + 0x20) - (u32)limit;
                    *(s32 *)(record + 0x20) = cursor;
                } while (cursor > limit);
            }
        } else if (cursor < 0) {
            flags = *(u32 *)(record + 0x18);
            if ((flags & 8) != 0) {
                remove = 1;
            } else if ((flags & 0x80) != 0) {
                *(s32 *)(record + 0x24) = 0;
                *(s32 *)(record + 0x20) = 0;
            } else if ((flags & 4) != 0) {
                *(s32 *)(record + 0x20) = (s32)((u32)0 - (u32)cursor) % limit;
                *(s32 *)(record + 0x24) = (u32)0 - (u32)rate;
            } else {
                do {
                    cursor = (u32)*(s32 *)(record + 0x20) + (u32)limit;
                    *(s32 *)(record + 0x20) = cursor;
                } while (cursor < 0);
            }
        }
    }
    if (remove != 0) {
        callback = record[0x81];
        if (callback != 0) {
            if (D_80089CA8[callback](record) != 0) func_1516972C((struct102 *)record);
        } else {
            func_1516972C((struct102 *)record);
        }
    }
}

/* Allocate a record, initialize its resources, and copy an optional three-word payload. */
struct210 *func_1513C350(struct210 *descriptor, s32 table, u8 tag80, u8 tag81,
                       u8 variant, s32 resourceCount, s32 userValue,
                       struct167 *payload, s32 extraBytes, u8 channel, s32 context) {
    extern void *func_15167A68(s32, s32, s32, s32, u8, u8);
    extern u8 *func_1515D480(s32);
    extern u8 *func_1515D440(void);
    struct210 *record;
    u8 category;
    s32 i;

    if (table == 0) {
        table = (s32)&D_800A4AA0;
    }
    if (descriptor->unk0 & 0x40000) {
        category = 0x4A;
    } else {
        category = 0x1B;
    }
    record = func_15167A68(category, context, extraBytes + 0xB0, 1, channel, 1);
    if (record == NULL) {
        return NULL;
    }
    memcpy(&record->unk18.i.unk0, descriptor, 0x28);
    func_1513FFF4((u8 *)&record->unk40, record->unk1E, variant);
    func_151400D0((u8 *)&record->unk40, (u8 *)table);
    record->unk80 = tag80;
    record->unk81 = tag81;
    record->unk84 = resourceCount;
    record->unk10 = 1;
    record->unk14 = 0;
    record->unkA0 = userValue;
    for (i = 0; i < 4; i++) {
        record->unk8C[i] = 0;
    }

    record->unk9C = 0;
    if (resourceCount) {
        for (i = 0; i <= D_80082FA0; i++) {
            record->unk8C[i] = (s32)func_1515D480(resourceCount);
        }
        record->unk9C = (s32)func_1515D440();
    }
    if (payload) {
        *(struct167 *)record->unkA4 = *payload;
    }
    return record;
}

struct210 *func_1513C4EC(s32 arg0, s32 arg1, u8 arg2, u8 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 argA, s32 argB, s32 argC, s32 argD, u8 argE, s32 argF) {
    s32 temp_v0;
    struct17 tmp;

    tmp.unk0 = arg4;
    tmp.unk4 = arg5;
    tmp.unk8 = arg6;
    temp_v0 = func_1513C350(arg0, arg1, arg2, arg3, argA, argB, argC, &tmp, argD, argE, argF);
    if (temp_v0 == 0) {
        return 0;
    }
    func_1513E13C(temp_v0, arg4, arg5, arg6, arg7, arg8, arg9);
    return temp_v0;
}

struct210 *func_1513C5B0(s32 arg0, s32 arg1, u8 arg2, u8 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 argA, s32 argB, u8 argC, s32 argD) {
    s32 tmp = func_1513C350(arg0, arg1, arg2, arg3, argA, 0, 0, 0, argB, argC, argD);
    if (tmp == 0) {
        return 0;
    }
    func_1513E13C(tmp, arg4, arg5, arg6, arg7, arg8, arg9);
    return tmp;
}

struct210 *func_1513C650(s32 arg0, u8 arg1, u8 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 argA, s32 argB, s32 argC, s32 argD, u8 argE, s32 argF) {
    s32 temp_v0;
    struct17 tmp;

    tmp.unk0 = arg4;
    tmp.unk4 = arg5;
    tmp.unk8 = arg6;

    temp_v0 = func_1513C350(arg0, 0, arg1, arg2, argA, argB, argC, &tmp, argD, argE, argF);
    if (temp_v0 == 0) {
        return 0;
    }

    if (func_1513E2AC(temp_v0, 0, arg3, arg4, arg5, arg6, arg7, arg8, arg9) == 0) {
        func_1516972C(temp_v0);
        return 0;
    }
    return temp_v0;
}

struct210 *func_1513C73C(s32 arg0, u8 arg1, u8 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 argA, s32 argB, u8 argC, s32 argD) {
    s32 tmp = func_1513C350(arg0, 0, arg1, arg2, argA, 0, 0, 0, argB, argC, argD);
    if (tmp == 0) {
        return 0;
    }

    if (func_1513E2AC(tmp, 0, arg3, arg4, arg5, arg6, arg7, arg8, arg9) == 0) {
        func_1516972C(tmp);
        return 0;
    }
    return tmp;
}

struct210 *func_1513C804(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u8 argA, u8 argB, s32 argC, u8 argD, s32 argE) {
    s32 tmp = func_1513C350(arg0, 0, arg2, arg3, argB, 0, 0, 0, argC, argD, argE);
    if (tmp == 0) {
        return 0;
    }
    if (func_1513E2AC(tmp, 0, arg4, arg5, arg6, arg7, arg8, arg9, argA) == 0) {
        func_1516972C(tmp);
        return 0;
    }
    return tmp;
}

void func_1513C8D4(struct210 *arg0) {
    func_1513C92C(arg0);
    func_15169804(arg0);
}

void func_1513C900(struct210 *arg0) {
    func_1513C92C(arg0);
    func_15169824(arg0);
}

void func_1513C92C(struct210 *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (arg0->unk8C[i]) {
            func_100043B4(arg0->unk8C[i], 4);
        }
    }
    if (arg0->unk9C != 0) {
        func_100043B4(arg0->unk9C, 4);
    }
}

void func_1513C9B0(struct210 *arg0) {
    s32 idx;
    if ((arg0->unk18.i.unk0 & 0x1000) != 0) {
        idx = arg0->unk1F;
    } else {
        idx = 0;
    }
    D_80089EE8[idx]();
}

void func_1513C9FC(struct210 *arg0) {
    s32 idx;
    if ((arg0->unk18.i.unk0 & 0x1000) != 0) {
        idx = arg0->unk1F;
    } else {
        idx = 0;
    }
    D_80089EF0[idx]();
}

void func_1513CA48(struct210 *arg0) {
    func_151D5E30(&arg0->unk100);
}

void func_1513CA6C(struct210 *arg0) {
    func_1513CA48(arg0);
    func_1513CAD4(arg0);
    func_15169804(arg0);
}

void func_1513CAA0(struct210 *arg0) {
    func_1513CA48(arg0);
    func_1513CAD4(arg0);
    func_15169824(arg0);
}

void func_1513CAD4(struct210 *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (arg0->unkA4[i]) {
            func_100043B4(arg0->unkA4[i], 4);
        }
    }
    if (arg0->unkB4 != 0) {
        func_100043B4(arg0->unkB4, 4);
    }
}

// is this really struct210?
void func_1513CB58(struct210 *arg0) {
    s32 idx;
    if ((arg0->unk58 & 0x400000) != 0) {
        idx = arg0->unk18.b.unk1; //unk19;
    } else {
        idx = 0;
    }
    ((void (*)(struct210 *))D_80089EF8[idx])(arg0);
}

void func_1513CBA4(struct210 *arg0) {
    s32 idx;
    if ((arg0->unk58 & 0x400000) != 0) {
        idx = arg0->unk18.b.unk1; //unk19;
    } else {
        idx = 0;
    }
    ((void (*)(struct210 *))D_80089F2C[idx])(arg0);
}

typedef struct {
    u8 prefix[6];
    u16 width;
    u16 height;
    u8 tail[2];
} ViewDimensions169510;

extern ViewDimensions169510 D_80090B60[];
extern Vtx *(*D_80089E1C[])(u8 *, s16);
extern u32 D_800D2C9C;
extern u32 D_800A4AC8[][2];
Gfx *func_151462C8(Gfx *, void *, u8, u8 *, u8, s16, struct17 *, u8, s32);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Submit the four vertices stored in the actor for the selected view. */
Gfx *func_1513CBF0(Gfx *output, u8 *actor, s16 view) {
    s32 pad; /* The sync byte occupies sp+0x7B in the retail frame. */
    u8 sync;
    u8 blend, mode;
    s16 cull;
    u32 geometry;
    s16 r, g, b, a;
    s16 r2, g2, b2, a2;

    if (*(u32 *)(actor + 0x10) & 1) {
        if ((*(u32 *)(actor + 0x18) & 0x2000) && !(actor[0x38] & (1 << view))) {
            return output;
        }
        sync = 1;
        blend = *(u32 *)(actor + 0x30) & 0xFFFF;
        mode = (*(u32 *)(actor + 0x30) & 0xFFFF0000) >> 16;
        cull = *(u32 *)(actor + 0x18) & 0x30;
        output = func_151462C8(output, actor + 0x84, 0, NULL, 0, view, (struct17 *)(actor + 0xA4), 2,
                              (*(u32 *)(actor + 0x18) & 0x4000) ? *(s32 *)(actor + 0x34) : 0);
        func_151441A4(&r, &g, &b, &a, actor[0x2A], actor[0x2B], actor[0x2C], actor[0x2D],
                      255, 255, 255, actor[0x28], actor[0x29],
                      (*(u32 *)(actor + 0x18) & 0x100) ? actor[0x2E] : 3);
        func_151442FC(&r2, &g2, &b2, &a2, actor[0x2A], actor[0x2B], actor[0x2C], actor[0x2D],
                      255, 255, 255, actor[0x28], actor[0x29],
                      (*(u32 *)(actor + 0x18) & 0x200) ? actor[0x2F] : 4);
        geometry = 0;
        if (cull & 0x10) geometry |= G_CULL_FRONT;
        if (cull & 0x20) geometry |= G_CULL_BACK;
        output = func_15142B7C(output, ((*(u32 *)(actor + 0x18) & 0x400) ? G_LIGHTING : 0) |
                              geometry | G_ZBUFFER, G_CULL_BOTH);
        if (actor[0x1E] != 0xFF) {
            output = func_15142E24(output, &D_80090B60[actor[0x1E]], *(s32 *)(actor + 0x20),
                                  2, 0, 0, actor[0x1E], 0, NULL, &sync,
                                  (*(u32 *)(actor + 0x18) & 0x20000) ? 0x3E : 3);
        }
        output = func_15142C10(output, r2, g2, b2, a2, &sync);
        output = func_15142CF0(output, 0, 0, r, g, b, a, &sync);
        output = func_1513F4E4(output, mode, &sync);
        output = func_15142FBC(output, (actor[0x1E] == 0xFF ? 0 : D_800D2C9C) | 0x82CA0,
                              D_800A4AC8[blend][0] | D_800A4AC8[blend][1], &sync);
        gSPVertex(output++, (Vtx *)(actor + 0x40), 4, 0);
        gSP1Triangle(output++, 0, 1, 2, 0);
        gSP1Triangle(output++, 0, 2, 3, 0);
    }
    return output;
}

void func_1513CF9C(s32 arg0, s32 arg1, u8 arg2) {
    D_80089F60[0](arg0, arg1, arg2);
}

void func_1513CFD0(s32 arg0, s32 arg1, s32 arg2) {
}
/* Update both record callbacks, fade and animation; the exit callback may veto removal. */
void func_1513CFE4(u8 *record) {
    s32 callback;
    s8 remove;
    s32 frames;
    s32 flags;
    s32 adjusted;
    s32 rate;
    s32 limit;
    s32 cursor;

    if ((*(u32 *)(record + 0x10) & 1) == 0) return;
    remove = 0;
    if ((*(u32 *)(record + 0x58) & 1) != 0) {
        *(s16 *)(record + 0x1C) -= D_800BE9E4;
        if (*(s16 *)(record + 0x1C) < 0) remove = 1;
    }
    callback = record[0x70];
    if (callback != 0 && D_80089CB8[callback](record) == 0) remove = 1;
    callback = record[0x71];
    if (callback != 0 && D_80089D60[callback](record) == 0) remove = 1;
    flags = *(u32 *)(record + 0x58);
    if ((s32)((u32)flags << 4) < 0 && remove == 0 &&
        *(s16 *)(record + 0x1C) < *(s16 *)(record + 0x6C)) {
        adjusted = *(s16 *)(record + 0x6E) * *(s16 *)(record + 0x1C);
        if (adjusted < record[0x5C]) record[0x5C] = adjusted;
    }
    if ((*(u32 *)(record + 0x58) & 0x10000000) != 0 && remove == 0 &&
        *(s16 *)(record + 0x1C) < *(s16 *)(record + 0x6C)) {
        adjusted = *(s16 *)(record + 0x6E) * *(s16 *)(record + 0x1C);
        if (adjusted < record[0x5C]) record[0x2B] = adjusted;
    }
    if (remove == 0 && (rate = *(s32 *)(record + 0x24)) != 0) {
        frames = D_80090B64[record[0x18] * 12];
        limit = (frames << 16) - 1;
        *(s32 *)(record + 0x20) += (u32)rate * (u32)D_800BE9E4;
        cursor = *(s32 *)(record + 0x20);
        if (cursor > limit) {
            flags = *(u32 *)(record + 0x58);
            if ((flags & 0x800) != 0) {
                remove = 1;
            } else if ((flags & 0x400) != 0) {
                *(s32 *)(record + 0x20) = limit - cursor % limit;
                *(s32 *)(record + 0x24) = (u32)0 - (u32)rate;
            } else {
                do {
                    cursor = (u32)*(s32 *)(record + 0x20) - (u32)limit;
                    *(s32 *)(record + 0x20) = cursor;
                } while (cursor > limit);
            }
        } else if (cursor < 0) {
            flags = *(u32 *)(record + 0x58);
            if ((flags & 0x1000) != 0) {
                remove = 1;
            } else if ((flags & 0x400) != 0) {
                *(s32 *)(record + 0x20) = (s32)((u32)0 - (u32)cursor) % limit;
                *(s32 *)(record + 0x24) = (u32)0 - (u32)rate;
            } else {
                do {
                    cursor = (u32)*(s32 *)(record + 0x20) + (u32)limit;
                    *(s32 *)(record + 0x20) = cursor;
                } while (cursor < 0);
            }
        }
    }
    if (remove != 0) {
        callback = record[0x72];
        if (callback != 0 && D_80089E10[callback](record) != 0) remove = 0;
    }
    if (remove != 0) func_1516972C((struct102 *)record);
}/* Non-matching C placeholders for asm/nonmatchings/game_169510/func_1513D2F0.s. */
void *func_1513D2F0(void *descriptor, s32 table, u8 kind, u8 mode, u8 first,
                      u8 setup, u8 variant, s32 resource, s32 extra, s32 payload,
                      u8 channel, s32 context) {
    extern f32 D_800A5184;
    extern void *func_15167A68(s32, s32, s32, s32, u8, u8);
    extern u8 *func_1515D480(s32);
    extern u8 *func_1515D440(void);
    u8 *result;
    u32 flags;
    s32 category;
    u8 allocationMode;
    s32 i;

    flags = *(u32 *)((u8 *)descriptor + 0x40);
    if ((flags & 0x800000) != 0) {
        category = 0x56;
    } else if ((flags & 0x2000000) != 0) {
        category = 0x49;
    } else {
        category = 0x1C;
    }
    allocationMode = (flags & 0x80000000) != 0 ? 2 : 1;
    result = func_15167A68(category, context, payload + 0x110, 1, channel, allocationMode);
    if (result == NULL) {
        return NULL;
    }
    memcpy(result + 0x18, descriptor, 0x58);
    result[0x70] = kind;
    result[0x71] = mode;
    result[0x72] = first;
    result[0x73] = setup;
    result[0x74] = 0;
    bzero(result + 0x100, 0x10);
    func_1513FFF4(result + 0xC0, result[0x18], variant);
    func_151400D0(result + 0xC0, (u8 *)table);
    *(s32 *)(result + 0x10) = 1;
    *(s32 *)(result + 0x14) = 0;
    *(f32 *)(result + 0x78) = D_800A5184;
    *(s32 *)(result + 0x98) = 0;
    result[0x95] = 0;
    result[0x94] = 0;
    *(s32 *)(result + 0x90) = 0;
    *(s32 *)(result + 0x9C) = resource;
    *(s32 *)(result + 0xB8) = extra;
    result[0xA0] = 0;
    for (i = 0; i < 4; i++) {
        *(u8 **)(result + 0xA4 + i * 4) = NULL;
    }
    *(u8 **)(result + 0xB4) = NULL;
    if (resource != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            *(u8 **)(result + 0xA4 + i * 4) = func_1515D480(resource);
        }
        *(u8 **)(result + 0xB4) = func_1515D440();
    }
    return result;
}
void *func_1513D4B8(void *descriptor, s32 table, u8 kind, u8 mode, u8 first, u8 setup, u8 variant, s32 size, u8 channel, s32 context) {
    return func_1513D2F0(descriptor, table, kind, mode, first, setup, variant, 0, 0, size, channel, context);
}

void *func_1513D524(void *descriptor, u8 kind, u8 mode, u8 first, u8 setup,
                         u8 variant, s32 size, u8 channel, s32 context) {
    return func_1513D2F0(descriptor, (s32)&D_800A4AA0, kind, mode, first, setup,
                        variant, 0, 0, size, channel, context);
}

s32 func_1513D594(s32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, s16 arg6, f32 arg7, f32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC, u8 argD, s32 argE, u8 argF, s32 arg10) {
    struct210 *temp_v0;

    if (arg1 == 0) {
        arg1 = &D_800A4AA0;
    }
    temp_v0 = func_1513D2F0(arg0, arg1, arg2, arg3, arg4, 0xC, arg5, argB, argC, argE + 0x18, argF, arg10);
    if ((temp_v0 != 0) && (func_1513D6FC(&temp_v0->unk110, arg6, arg7, arg8, arg9, argA, argD) == 0)) {
        func_1516972C(temp_v0);
        return 0;
    }
    return temp_v0;
}

u8 *func_1513D668(void *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, s16 arg6, f32 arg7, f32 arg8, s32 arg9, void *argA, u8 argB, s32 argC, u8 argD, s32 argE) {
    return (u8 *)func_1513D594((s32)arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, (s32)argA, 0, 0, argB, argC, argD, argE);
}
extern f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
s32 func_1510E388(void *, void *, f32 *, f32 *);
s32 func_15144E80(s16 *, struct17 *, struct17 *, struct17 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);

/* Construct the two axes of a textured quad on a surface. The slope
 * path uses the original half-unit vertical bias on both axes. */
s32 func_1513D6FC(struct211 *out, s16 angle, f32 width, f32 height,
                  s32 indirect, s32 packed, u8 useSlopes) {
    f32 slopeX, slopeZ;
    f32 sine, cosine;
    f32 widthX, widthZ, heightZ, heightX;
    s32 pad[4]; /* Preserve the retail slope scratch offsets. */
    f32 riseX, factorX;
    volatile f32 riseZ; /* Spill the vertical contribution across the zero case. */
    f32 factorZ;
    f32 axisSin, axisCos;
    struct17 first, second, normal;
    f32 length, inverse;
    f32 a, b;
    s32 tail; /* Keep the 0xC0 frame with the two vector arrays. */
    f32 zRise, numerator, denominator;

    if (useSlopes) {
        sine = func_151423D8(angle - 64);
        cosine = func_151423D8(angle);
        widthX = width * cosine;
        heightZ = height * cosine;
        if (!func_1510E388((void *)indirect, (void *)packed, &slopeX, &slopeZ)) {
            return 0;
        }
        heightX = height * sine;
        zRise = heightZ * slopeZ;
        numerator = fabsf(heightZ);
        denominator = sqrtf(heightZ * heightZ + zRise * zRise);
        if (heightX != 0.0f) {
            riseX = heightX * slopeX;
            factorX = fabsf(heightX) / sqrtf(heightX * heightX + riseX * riseX);
        } else {
            riseX = 0.0f;
            factorX = 0.0f;
        }
        if (heightZ != 0.0f) {
            riseZ = zRise;
            factorZ = numerator / denominator;
        } else {
            riseZ = 0.0f;
            factorZ = 0.0f;
        }
        out->unk0 = factorX * heightX;
        out->unk8 = factorZ * heightZ;
        out->unk4 = factorX * riseX + factorZ * riseZ + 0.5f;
        widthZ = -(width * sine);
        zRise = widthZ * slopeZ;
        numerator = fabsf(widthZ);
        denominator = sqrtf(widthZ * widthZ + zRise * zRise);
        if (widthX != 0.0f) {
            riseX = widthX * slopeX;
            factorX = fabsf(widthX) / sqrtf(widthX * widthX + riseX * riseX);
        } else {
            riseX = 0.0f;
            factorX = 0.0f;
        }
        if (widthZ != 0.0f) {
            riseZ = zRise;
            factorZ = numerator / denominator;
        } else {
            riseZ = 0.0f;
            factorZ = 0.0f;
        }
        out->unkC = factorX * widthX;
        out->unk10 = factorX * riseX + factorZ * riseZ + 0.5f;
        out->unk14 = factorZ * widthZ;
        return 1;
    } else {
        axisSin = func_151423D8(angle - 64);
        axisCos = func_151423D8(angle);
        if (!func_15144E80((s16 *)packed, &first, &second, &normal)) {
            return 0;
        }
        if (!func_15145128(&first, &first, &length, &inverse)) {
            return 0;
        }
        if (!func_15145128(&second, &second, &length, &inverse)) {
            return 0;
        }
        a = width * axisCos;
        b = width * axisSin;
        out->unk0 = a * first.unk0 + b * second.unk0;
        out->unk4 = a * first.unk4 + b * second.unk4;
        out->unk8 = a * first.unk8 + b * second.unk8;
        a = -height * axisSin;
        b = height * axisCos;
        out->unkC = a * first.unk0 + b * second.unk0;
        out->unk10 = a * first.unk4 + b * second.unk4;
        out->unk14 = a * first.unk8 + b * second.unk8;
    }
    return 1;
}
/* Select a per-view vertex builder and submit its quad with the actor's render state. */
Gfx *func_1513DB00(Gfx *output, u8 *actor, s16 view) {
    s32 pad; /* Keep the sync byte and color outputs in their retail stack slots. */
    u8 sync;
    s16 r, g, b, a;
    s16 r2, g2, b2, a2;
    u8 blend, mode;
    s16 cull;
    u32 geometry;
    Vtx *vertices;
    s32 textureWidth;

    if (*(u32 *)(actor + 0x10) & 1) {
        sync = 1;
        if ((*(u32 *)(actor + 0x58) & 8) && !(actor[0x64] & (1 << view))) {
            if (*(s32 **)(actor + 0x100 + view * 4) != NULL) {
                func_100043B4(*(s32 **)(actor + 0x100 + view * 4), 2);
                *(s32 **)(actor + 0x100 + view * 4) = NULL;
            }
            return output;
        }
        blend = *(u16 *)(actor + 0x1A) & 0xFF;
        mode = (*(u16 *)(actor + 0x1A) & 0xFF00) >> 8;
        cull = *(u32 *)(actor + 0x58) & 0xC000;
        if ((*(u32 *)(actor + 0x58) & 0x1000000) && *(u8 **)(actor + 0x60) != NULL &&
            !(*(s16 *)(*(u8 **)(actor + 0x60) + 2) & (1 << view))) {
            if (*(s32 **)(actor + 0x100 + view * 4) != NULL) {
                func_100043B4(*(s32 **)(actor + 0x100 + view * 4), 2);
                *(s32 **)(actor + 0x100 + view * 4) = NULL;
            }
            return output;
        }
        vertices = D_80089E1C[actor[0x73]](actor, view);
        if (vertices == NULL) {
            if (*(s32 **)(actor + 0x100 + view * 4) != NULL) {
                func_100043B4(*(s32 **)(actor + 0x100 + view * 4), 2);
                *(s32 **)(actor + 0x100 + view * 4) = NULL;
            }
            return output;
        }

        output = func_151462C8(output, actor + 0x9C, 0, NULL, 0, view, (struct17 *)(actor + 0x34), 2,
                              (*(u32 *)(actor + 0x58) & 0x4000000) ? *(s32 *)(actor + 0x68) : 0);
        func_151441A4(&r, &g, &b, &a, actor[0x28], actor[0x29], actor[0x2A], actor[0x2B],
                      255, 255, 255, actor[0x5C], actor[0x5D],
                      (*(u32 *)(actor + 0x58) & 0x40000) ? actor[0x5E] : 4);
        func_151442FC(&r2, &g2, &b2, &a2, actor[0x28], actor[0x29], actor[0x2A], actor[0x2B],
                      255, 255, 255, actor[0x5C], actor[0x5D],
                      (*(u32 *)(actor + 0x58) & 0x80000) ? actor[0x5F] : 5);
        geometry = 0;
        if (cull & 0x4000) geometry |= G_CULL_FRONT;
        if (cull & 0x8000) geometry |= G_CULL_BACK;
        if (*(u32 *)(actor + 0x58) & 0x100000) geometry |= G_LIGHTING;
        output = func_15142B7C(output, geometry | G_ZBUFFER, G_CULL_BOTH);
        /* Isolate the optional texture bind so IDO reloads the display-list cursor. */
        do {
            if (actor[0x18] == 0xFF) break;
            textureWidth = (*(u32 *)(actor + 0x58) & 0x200000) ? 0 : 2;
            output = func_15142E24(output, &D_80090B60[actor[0x18]], *(s32 *)(actor + 0x20),
                                  textureWidth, 0, 0,
                                  actor[0x18], 0, NULL, &sync,
                                  (*(u32 *)(actor + 0x58) & 0x40000000) ? 0x3E : 3);
            goto textureBound;
textureBound:
            ;
        } while (0);
        output = func_15142C10(output, r2, g2, b2, a2, &sync);
        output = func_15142CF0(output, 0xF2, 0, r, g, b, a, &sync);
        output = func_1513F4E4(output, mode, &sync);
        output = func_15142FBC(output, 0x82CA0 |
                              ((*(u32 *)(actor + 0x58) & 0x20000000) ? 0x100000 : 0) |
                              (actor[0x18] == 0xFF ? 0 : D_800D2C9C),
                              D_800A4AC8[blend][0] | D_800A4AC8[blend][1], &sync);
        gSPVertex(output++, vertices, 4, 0);
        gSP2Triangles(output++, 0, 1, 2, 0, 0, 2, 3, 0);
    }
    return output;
}
// jump table
/* Dispatch an actor event by category, using entry zero when flag 22 is clear. */
void func_1513DF9C(void *actorPointer, s32 eventAddress, u8 command) {
    u8 *actor = actorPointer;
    s32 index;
    if ((*(u32 *)(actor + 0x58) & 0x400000) == 0) {
        index = 0;
    } else {
        switch (actor[0x19]) {
        case 12: index = 10; break;
        case 11: index = 9; break;
        case 0:
        case 2: index = 0; break;
        case 1: index = 1; break;
        case 5: index = 2; break;
        case 6: index = 3; break;
        case 3: index = 4; break;
        case 7: index = 5; break;
        case 8: index = 6; break;
        case 9: index = 7; break;
        case 4: index = 8; break;
        default: index = 0; break;
        }
    }
    D_80089F64[index](actor, eventAddress, command);
}
void func_1513E070(s32 arg0, s32 arg1, s32 arg2) {
}

void func_1513E084(struct210 *arg0, struct212 *arg1, u8 arg2) {
    struct212 *temp_v0 = &arg0->unk110;
    if (arg2 == 0x1A) {
        if ((temp_v0->unk0 == arg1->unk0) || (temp_v0->unk4.b.unk0 == arg1->unk4.b.unk0)) {
            func_1516972C(arg0);
        }
    } else {
        temp_v0 = &arg0->unk110;
        if (arg2 == 0x2D) {
            if (temp_v0->unk0 == arg1->unk0) {
                temp_v0->unk0 = arg1->unk4.i.unk0;
                temp_v0->unk4.b.unk0 = arg1->unk9;
            } else if (temp_v0->unk0 == arg1->unk4.i.unk0) {
                temp_v0->unk0 = arg1->unk0;
                temp_v0->unk4.b.unk0 = arg1->unk8;
            }
        }
    }
}

void func_1513E134(void) {
}

/* Build the four rotated X/Z corners at the truncated center height. */
void func_1513E13C(struct210 *record, f32 x, f32 y, f32 z, f32 halfWidth, f32 halfDepth, u8 angle) {
    volatile f32 sine;
    f32 difference[1];
    f32 zPlus;

    f32 cosine;
    f32 depthSin;
    f32 widthCos;
    f32 depthCos;
    f32 xPlus;
    f32 widthSin;
    s32 yInt;

    sine = func_151423D8((u8)(angle - 0x40));
    cosine = func_151423D8(angle);
    depthSin = halfDepth * sine;
    widthCos = halfWidth * cosine;
    xPlus = x + widthCos;
    record->unk40 = (s32)(xPlus - depthSin);
    yInt = (s32)y;
    record->unk42 = yInt;
    depthCos = halfDepth * cosine;
    widthSin = halfWidth * sine;
    zPlus = z + depthCos;
    difference[0] = x - widthCos;
    record->unk44 = (s32)(zPlus + widthSin);
    record->unk52 = yInt;
    record->unk50 = (s32)(difference[0] - depthSin);
    record->unk54 = (s32)(zPlus - widthSin);
    record->unk62 = yInt;
    record->unk60 = (s32)(difference[0] + depthSin);
    record->unk72 = yInt;
    record->unk70 = (s32)(xPlus + depthSin);
    difference[0] = z - depthCos;
    record->unk64 = (s32)(difference[0] - widthSin);
    record->unk74 = (s32)(difference[0] + widthSin);
}

void func_1513E2A4(void) {
}
/* Advance the enabled motion fields and reset byte 0x5D to 255. */
s32 func_1513E6E8(u8 *record) {
    u8 *motion;
    motion = record + 0x110;
    if ((*(u32 *)(record + 0x58) & 0x20) != 0) {
        *(f32 *)(motion + 0x0C) += *(f32 *)(motion + 0x2C) * D_800BE9A4;
    }
    motion = record + 0x110;
    if ((*(u32 *)(record + 0x58) & 0x40) != 0) {
        *(f32 *)(record + 0x34) += *(f32 *)(motion + 0x08) * D_800BE9A4;
        *(f32 *)(record + 0x38) += *(f32 *)(motion + 0x0C) * D_800BE9A4;
        *(f32 *)(record + 0x3C) += *(f32 *)(motion + 0x10) * D_800BE9A4;
    }
    motion = record + 0x110;
    if ((*(u32 *)(record + 0x58) & 0x80) != 0) {
        *(f32 *)(record + 0x40) += *(f32 *)(motion + 0x14) * D_800BE9A4;
        *(f32 *)(record + 0x44) += *(f32 *)(motion + 0x18) * D_800BE9A4;
        *(f32 *)(record + 0x48) += *(f32 *)(motion + 0x1C) * D_800BE9A4;
    }
    motion = record + 0x110;
    if ((*(u32 *)(record + 0x58) & 0x100) != 0) {
        *(f32 *)(record + 0x4C) += *(f32 *)(motion + 0x20) * D_800BE9A4;
        *(f32 *)(record + 0x50) += *(f32 *)(motion + 0x24) * D_800BE9A4;
        *(f32 *)(record + 0x54) += *(f32 *)(motion + 0x28) * D_800BE9A4;
    }
    record[0x5D] = 255;
    return 1;
}
/* Build four scaled record vertices for the requested view. */
Vtx *func_1513E83C(u8 *actor, s16 view) {
    /* Preserve the original private homes and their untouched alignment gaps. */
    struct {
        u8 pad00[3];
        u8 fresh;
        f32 points[4][3];
        Vtx *first;
        Vtx *cursor;
        u32 pad3C;
        f32 matrix[4][4];
    } scratch;
    s16 i;
    func_151D5D60(actor + 0x100, view, 0x40, &scratch.cursor, &scratch.fresh);
    scratch.first = scratch.cursor;
    if (scratch.cursor != NULL) {
        if (scratch.fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    scratch.points[0][0] = *(f32 *)(actor + 0x2C);
    scratch.points[0][1] = *(f32 *)(actor + 0x30);
    scratch.points[1][0] = -*(f32 *)(actor + 0x2C);
    scratch.points[1][1] = *(f32 *)(actor + 0x30);
    scratch.points[2][0] = -*(f32 *)(actor + 0x2C);
    scratch.points[2][1] = -*(f32 *)(actor + 0x30);
    scratch.points[3][0] = *(f32 *)(actor + 0x2C);
    scratch.points[3][1] = -*(f32 *)(actor + 0x30);
    func_150A8050(scratch.matrix, *(f32 *)(actor + 0x40), *(f32 *)(actor + 0x44), *(f32 *)(actor + 0x48));
    scratch.matrix[3][0] = *(f32 *)(actor + 0x34);
    scratch.matrix[3][1] = *(f32 *)(actor + 0x38);
    scratch.matrix[3][2] = *(f32 *)(actor + 0x3C);
    scratch.matrix[0][0] *= *(f32 *)(actor + 0x4C);
    scratch.matrix[0][1] *= *(f32 *)(actor + 0x4C);
    scratch.matrix[0][2] *= *(f32 *)(actor + 0x4C);
    scratch.matrix[1][0] *= *(f32 *)(actor + 0x50);
    scratch.matrix[1][1] *= *(f32 *)(actor + 0x50);
    scratch.matrix[1][2] *= *(f32 *)(actor + 0x50);
    scratch.matrix[2][0] *= *(f32 *)(actor + 0x54);
    scratch.matrix[2][1] *= *(f32 *)(actor + 0x54);
    scratch.matrix[2][2] *= *(f32 *)(actor + 0x54);
    for (i = 0; i < 4; i++) {
        f32 *point = (f32 *)((u32)scratch.points + i * 12);
        func_150A7960((f32 *)scratch.matrix, point[0], point[1], 0.0f,
                     &point[0], &point[1], &point[2]);
        scratch.cursor->v.ob[0] = (s32)point[0];
        scratch.cursor->v.ob[1] = (s32)point[1];
        scratch.cursor->v.ob[2] = (s32)point[2];
        scratch.cursor->v.flag = 0;
        scratch.cursor++;
    }
    return scratch.first;
}
/* Build a view-aligned quad and optionally cycle its four vertices. */
Vtx *func_1513EAD8(u8 *actor, u8 rotated, s16 view) {
    extern f32 D_800DD1D8[];
    extern f32 D_800DD1E8[];
    Vtx *cursor, *first;
    s16 points[4][3];
    f32 forward, side, lower, upper;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    forward = *(f32 *)(actor + 0x2C) * D_800DD1D8[view];
    side = *(f32 *)(actor + 0x2C) * D_800DD1E8[view];
    lower = *(f32 *)(actor + 0x30) * *(f32 *)(actor + 0x50);
    upper = *(f32 *)(actor + 0x30) - lower;
    cursor[0].v.flag = 0;
    cursor[1].v.flag = 0;
    cursor[2].v.flag = 0;
    cursor[3].v.flag = 0;
    points[3][0] = points[0][0] = (s32)(*(f32 *)(actor + 0x34) + side);
    points[1][1] = points[0][1] = (s32)(*(f32 *)(actor + 0x38) - lower);
    points[3][2] = points[0][2] = (s32)(*(f32 *)(actor + 0x3C) - forward);
    points[2][0] = points[1][0] = (s32)(*(f32 *)(actor + 0x34) - side);
    points[3][1] = points[2][1] = (s32)(*(f32 *)(actor + 0x38) + upper);
    points[2][2] = points[1][2] = (s32)(*(f32 *)(actor + 0x3C) + forward);
    if (rotated) {
        cursor[0].v.ob[0] = points[1][0];
        cursor[0].v.ob[1] = points[1][1];
        cursor[0].v.ob[2] = points[1][2];
        cursor[1].v.ob[0] = points[2][0];
        cursor[1].v.ob[1] = points[2][1];
        cursor[1].v.ob[2] = points[2][2];
        cursor[2].v.ob[0] = points[3][0];
        cursor[2].v.ob[1] = points[3][1];
        cursor[2].v.ob[2] = points[3][2];
        cursor[3].v.ob[0] = points[0][0];
        cursor[3].v.ob[1] = points[0][1];
        cursor[3].v.ob[2] = points[0][2];
    } else {
        cursor[0].v.ob[0] = points[0][0];
        cursor[0].v.ob[1] = points[0][1];
        cursor[0].v.ob[2] = points[0][2];
        cursor[1].v.ob[0] = points[1][0];
        cursor[1].v.ob[1] = points[1][1];
        cursor[1].v.ob[2] = points[1][2];
        cursor[2].v.ob[0] = points[2][0];
        cursor[2].v.ob[1] = points[2][1];
        cursor[2].v.ob[2] = points[2][2];
        cursor[3].v.ob[0] = points[3][0];
        cursor[3].v.ob[1] = points[3][1];
        cursor[3].v.ob[2] = points[3][2];
    }
    return first;
}
Vtx *func_1513EDB4(u8 *actor, s16 view) {
    return func_1513EAD8(actor, 0, view);
}

Vtx *func_1513EDE4(u8 *actor, s16 view) {
    return func_1513EAD8(actor, 1, view);
}
/* Transform four record corners through an orientation/translation matrix. */
Vtx *func_1513EE14(u8 *actor, s16 view) {
    struct {
        u8 pad00[3];
        u8 fresh;
        f32 points[4][3];
        f32 corners[4][2];
        f32 matrix[4][4];
        Vtx *first;
        Vtx *cursor;
    } scratch;
    func_151D5D60(actor + 0x100, view, 0x40, &scratch.cursor, &scratch.fresh);
    scratch.first = scratch.cursor;
    if (scratch.cursor != NULL) {
        if (scratch.fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    func_150A8050(scratch.matrix, *(f32 *)(actor + 0x40), *(f32 *)(actor + 0x44), *(f32 *)(actor + 0x48));
    scratch.matrix[3][0] = *(f32 *)(actor + 0x34);
    scratch.matrix[3][1] = *(f32 *)(actor + 0x38);
    scratch.matrix[3][2] = *(f32 *)(actor + 0x3C);
    scratch.corners[0][0] = *(f32 *)(actor + 0x2C);
    scratch.corners[0][1] = *(f32 *)(actor + 0x30);
    scratch.corners[1][0] = -*(f32 *)(actor + 0x2C);
    scratch.corners[1][1] = *(f32 *)(actor + 0x30);
    scratch.corners[2][0] = -*(f32 *)(actor + 0x2C);
    scratch.corners[2][1] = -*(f32 *)(actor + 0x30);
    scratch.corners[3][0] = *(f32 *)(actor + 0x2C);
    scratch.corners[3][1] = -*(f32 *)(actor + 0x30);
    func_150A7960((f32 *)scratch.matrix, scratch.corners[0][0], scratch.corners[0][1], 0.0f, &scratch.points[0][0], &scratch.points[0][1], &scratch.points[0][2]);
    func_150A7960((f32 *)scratch.matrix, scratch.corners[1][0], scratch.corners[1][1], 0.0f, &scratch.points[1][0], &scratch.points[1][1], &scratch.points[1][2]);
    func_150A7960((f32 *)scratch.matrix, scratch.corners[2][0], scratch.corners[2][1], 0.0f, &scratch.points[2][0], &scratch.points[2][1], &scratch.points[2][2]);
    func_150A7960((f32 *)scratch.matrix, scratch.corners[3][0], scratch.corners[3][1], 0.0f, &scratch.points[3][0], &scratch.points[3][1], &scratch.points[3][2]);
    scratch.cursor->v.ob[0] = (s32)scratch.points[0][0];
    scratch.cursor->v.ob[1] = (s32)scratch.points[0][1];
    scratch.cursor->v.ob[2] = (s32)scratch.points[0][2];
    scratch.cursor->v.flag = 0;
    scratch.cursor++;
    scratch.cursor->v.ob[0] = (s32)scratch.points[1][0];
    scratch.cursor->v.ob[1] = (s32)scratch.points[1][1];
    scratch.cursor->v.ob[2] = (s32)scratch.points[1][2];
    scratch.cursor->v.flag = 0;
    scratch.cursor++;
    scratch.cursor->v.ob[0] = (s32)scratch.points[2][0];
    scratch.cursor->v.ob[1] = (s32)scratch.points[2][1];
    scratch.cursor->v.ob[2] = (s32)scratch.points[2][2];
    scratch.cursor->v.flag = 0;
    scratch.cursor++;
    scratch.cursor->v.ob[0] = (s32)scratch.points[3][0];
    scratch.cursor->v.ob[1] = (s32)scratch.points[3][1];
    scratch.cursor->v.ob[2] = (s32)scratch.points[3][2];
    scratch.cursor->v.flag = 0;
    return scratch.first;
}/* Build a view-aligned quad with a signed bend from actor displacement. */
Vtx *func_1513F114(u8 *actor, s16 view) {
    extern f32 sinf(f32), cosf(f32), sqrtf(f32);
    extern f32 D_800A51BC, D_800A51C0;
    /* Keep the escaped buffer fields together across the math calls. */
    struct {
        f32 savedForward;
        Vtx *first;
        Vtx *cursor;
    } scratch;
    f32 side, lower, upper, sine, cosine, widthCos, widthSin, verticalSin, lowerCos, upperCos, work;
    {
        f32 bend, directionSign, angle;
        u8 fresh;
        func_151D5D60(actor + 0x100, view, 0x40, &scratch.cursor, &fresh);
        scratch.first = scratch.cursor;
        if (scratch.cursor != NULL) {
            if (fresh) {
                memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
                memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
            }
        } else {
            return NULL;
        }
        lower = -(*(f32 *)(actor + 0x30) * *(f32 *)(actor + 0x50));
        upper = *(f32 *)(actor + 0x30) + lower;
        /* Work first holds the forward coefficient, then the corner offsets. */
        work = D_800DD1D8[view];
        side = D_800DD1E8[view];
        bend = ((*(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34)) * side -
        work * (*(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C))) * D_800BE9A8;
        directionSign = -1.0f;
        if (bend < 0.0f) {
            directionSign = 1.0f;
            bend = -bend;
        }
        angle = sqrtf(bend) * *(f32 *)(actor + 0x4C);
        if (D_800A51BC < angle) {
            angle = D_800A51C0;
        }
        angle *= directionSign;
        scratch.savedForward = work;
        sine = sinf(angle);
        cosine = cosf(angle);
    }
    {
        f32 forward;
        widthCos = *(f32 *)(actor + 0x2C) * cosine;
        widthSin = *(f32 *)(actor + 0x2C) * sine;
        verticalSin = lower * sine;
        lowerCos = lower * cosine;
        forward = scratch.savedForward;
        work = widthCos - verticalSin;
        scratch.cursor[0].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + work * side);
        scratch.cursor[0].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + lowerCos) + widthSin);
        scratch.cursor[0].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - work * forward);
        scratch.cursor[0].v.flag = 0;
        work = -(widthCos + verticalSin);
        scratch.cursor[1].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + work * side);
        scratch.cursor[1].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + lowerCos) - widthSin);
        scratch.cursor[1].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - work * forward);
        scratch.cursor[1].v.flag = 0;
        verticalSin = upper * sine;
        work = -(widthCos + verticalSin);
        upperCos = upper * cosine;
        scratch.cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + work * side);
        scratch.cursor[2].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + upperCos) - widthSin);
        /* IDO folds this jump and ends the upper Y calculation before reusing work. */
        goto storeUpperDepth;
storeUpperDepth:
        scratch.cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - work * forward);
        scratch.cursor[2].v.flag = 0;
        work = widthCos - verticalSin;
        scratch.cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + work * side);
        scratch.cursor[3].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + upperCos) + widthSin);
        scratch.cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - work * forward);
        scratch.cursor[3].v.flag = 0;
        return scratch.first;
    }
}
void func_1513F4B0(struct210 *arg0, s16 arg1) {
    func_15140410((u8 *)arg0, (f32 *)((u8 *)arg0 + 0x110),
                 (f32 *)((u8 *)arg0 + 0x11C), arg1);
}
/* Select a changed combiner state and append its two-cycle RDP command. */
Gfx *func_1513F4E4(Gfx *cursor, u8 index, u8 *dirty) {
    extern s16 func_15143044(u8 index, s32 mode);
    extern s16 D_800DD1BE;
    extern u8 D_800A4BA8[][16];
    s16 selection;
    u8 *record;
    selection = func_15143044(index, 0);
    if (selection != D_800DD1BE) {
        if (*dirty == 1) {
            gDPPipeSync(cursor++);
            *dirty = 0;
        }
        record = D_800A4BA8[index];
        gDPSetCombine(cursor++,
            GCCc0w0(record[0], record[2], record[4], record[6]) |
            GCCc1w0(record[8], record[10]),
            GCCc0w1(record[1], record[3], record[5], record[7]) |
            GCCc1w1(record[9], record[12], record[14], record[11], record[13], record[15]));
        D_800DD1BE = selection;
    }
    return cursor;
}
void func_1513F680(struct171 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    arg0->unk70 = arg1;
    arg0->unk71 = arg2;
    arg0->unk72 = arg3;
    arg0->unk73 = arg4;
}

void func_1513F6C0(struct210 *arg0, u8 arg1, u8 arg2) {
    arg0->unk80 = arg1;
    arg0->unk81 = arg2;
}

// NON-MATCHING: stackless retail scheduling
s32 func_1513F6E8(struct210 *arg0) {
    arg0->unk2C += arg0->unk128 * D_800BE9A4;
    arg0->unk30 += arg0->unk128 * D_800BE9A4;
    return 1;
}
/* Apply each damping tick, integrate the velocity midpoint, and advance angles. */
s32 func_1513F728(u8 *actor) {
    typedef struct { f32 x, y, z; } Vector;
    struct Motion { Vector velocity; f32 verticalAcceleration; f32 damping; Vector angular; } *motion;
    Vector previous;

    {
        u32 ticks;

        motion = (struct Motion *)(actor + 0x110);
        previous = motion->velocity;
        for (ticks = (u32)D_800BE9E4; ticks != 0; ticks--) {
            motion->velocity.x *= motion->damping;
            motion->velocity.y *= motion->damping;
            motion->velocity.z *= motion->damping;
        }
    }

    {
        f32 ax, ay, az;

        motion->velocity.y += motion->verticalAcceleration * D_800BE9A4;
        ax = (motion->velocity.x - previous.x) * D_800BE9A8;
        ay = (motion->velocity.y - previous.y) * D_800BE9A8;
        az = (motion->velocity.z - previous.z) * D_800BE9A8;
        *(f32 *)(actor + 0x34) += (previous.x + 0.5f * ax * D_800BE9A4) * D_800BE9A4;
        *(f32 *)(actor + 0x38) += (previous.y + 0.5f * ay * D_800BE9A4) * D_800BE9A4;
        *(f32 *)(actor + 0x3C) += (previous.z + 0.5f * az * D_800BE9A4) * D_800BE9A4;
    }

    *(f32 *)(actor + 0x40) += motion->angular.x * D_800BE9A4;
    *(f32 *)(actor + 0x44) += motion->angular.y * D_800BE9A4;
    *(f32 *)(actor + 0x48) += motion->angular.z * D_800BE9A4;
    return 1;
}
Vtx *func_1513FA2C(struct210 *actor, s16 view) {
    f32 scale[2];

    scale[0] = 1.0f;
    scale[1] = 1.0f;
    return func_1513FAB4((u8 *)actor, 0, scale, view);
}

Vtx *func_1513FA70(struct210 *actor, s16 view) {
    f32 scale[2];

    scale[0] = 1.0f;
    scale[1] = 1.0f;
    return func_1513FAB4((u8 *)actor, 1, scale, view);
}
/* Build the view-facing strip between the scaled endpoints. */
Vtx *func_1513FAB4(u8 *actor, u8 alternateOrder, f32 *scale, s16 view) {
    extern f32 sqrtf(f32);
    extern f32 *func_15144B34(s32);
    extern void func_150AD8B0(f32 *, f32 *, f32 *);
    Vtx *cursor, *first;
    f32 *eye;
    struct { f32 x, y, z; } delta, end, midpoint, ray, side;
    f32 length, factor, width;
    u8 fresh;
    Vtx *vertex;

    func_151D5D60(((Vtx **)(actor + 0x100)), view, 64, &cursor, &fresh);
    first = cursor;
    if (first) {
        if (fresh) {
            memcpy(((Vtx **)(actor + 0x100))[view], actor + 0xC0, 64);
            memcpy(((Vtx **)(actor + 0x100))[view] + 4, actor + 0xC0, 64);
        }
    } else {
        return NULL;
    }

    eye = func_15144B34(view);
    width = scale[0] * *(f32 *)(actor + 0x2C);
    factor = scale[1] * *(f32 *)(actor + 0x30);
    delta.x = (*(f32 *)(actor + 64)) - (*(f32 *)(actor + 52));
    delta.y = (*(f32 *)(actor + 68)) - (*(f32 *)(actor + 56));
    delta.z = (*(f32 *)(actor + 72)) - (*(f32 *)(actor + 60));
    delta.x *= factor;
    delta.z *= factor;
    delta.y *= factor;
    end.z = (*(f32 *)(actor + 60)) + delta.z;
    end.x = (*(f32 *)(actor + 52)) + delta.x;
    end.y = (*(f32 *)(actor + 56)) + delta.y;
    midpoint.z = (*(f32 *)(actor + 60)) + delta.z * 0.5f;
    midpoint.y = (*(f32 *)(actor + 56)) + delta.y * 0.5f;
    midpoint.x = (*(f32 *)(actor + 52)) + delta.x * 0.5f;
    ray.x = midpoint.x - eye[0];
    ray.y = midpoint.y - eye[1];
    ray.z = midpoint.z - eye[2];
    func_150AD8B0(&delta.x, &ray.x, &side.x);
    length = side.x * side.x + side.y * side.y + side.z * side.z;
    if (length != 0.0f) {
        factor = width / sqrtf(length);
        side.x *= factor;
        side.y *= factor;
        side.z *= factor;
    } else {
        side.x = 0;
        side.y = 0;
        side.z = 0;
    }
    /* Reuse the midpoint storage for side components shared across vertices. */
    if (alternateOrder) {
        cursor->v.ob[0] = (s32)((*(f32 *)(actor + 52)) + side.x);
        cursor->v.ob[1] = (s32)((*(f32 *)(actor + 56)) + side.y);
        cursor->v.ob[2] = (s32)((*(f32 *)(actor + 60)) + side.z);
        cursor->v.flag = 0;
        vertex = cursor + 1;
        cursor = vertex;
        midpoint.x = side.x;
        midpoint.y = side.y;
        midpoint.z = side.z;
        vertex->v.ob[0] = (s32)((*(f32 *)(actor + 52)) - midpoint.x);
        vertex->v.flag = 0;
        vertex->v.ob[1] = (s32)((*(f32 *)(actor + 56)) - midpoint.y);
        vertex->v.ob[2] = (s32)((*(f32 *)(actor + 60)) - midpoint.z);
        vertex = cursor + 1;
        cursor = vertex;
        vertex->v.flag = 0;
        vertex->v.ob[1] = (s32)(end.y - midpoint.y);
        vertex->v.ob[0] = (s32)(end.x - midpoint.x);
        vertex->v.ob[2] = (s32)(end.z - midpoint.z);
        vertex = cursor + 1;
        cursor = vertex;
        vertex->v.flag = 0;
        vertex->v.ob[0] = (s32)(end.x + midpoint.x);
        vertex->v.ob[1] = (s32)(end.y + midpoint.y);
        vertex->v.ob[2] = (s32)(end.z + midpoint.z);
    } else {
        cursor->v.ob[0] = (s32)((*(f32 *)(actor + 52)) - side.x);
        cursor->v.ob[1] = (s32)((*(f32 *)(actor + 56)) - side.y);
        cursor->v.ob[2] = (s32)((*(f32 *)(actor + 60)) - side.z);
        cursor->v.flag = 0;
        cursor++;
        cursor->v.ob[0] = (s32)(end.x - side.x);
        cursor->v.ob[1] = (s32)(end.y - side.y);
        cursor->v.ob[2] = (s32)(end.z - side.z);
        cursor->v.flag = 0;
        cursor++;
        cursor->v.ob[0] = (s32)(end.x + side.x);
        cursor->v.ob[1] = (s32)(end.y + side.y);
        cursor->v.ob[2] = (s32)(end.z + side.z);
        cursor->v.flag = 0;
        cursor++;
        cursor->v.ob[0] = (s32)((*(f32 *)(actor + 52)) + side.x);
        cursor->v.ob[1] = (s32)((*(f32 *)(actor + 56)) + side.y);
        cursor->v.ob[2] = (s32)((*(f32 *)(actor + 60)) + side.z);
        cursor->v.flag = 0;
    }
    return first;
}

void func_1513FFF4(u8 *out, u8 index, u8 variant) {
    ViewDimensions169510 *record;
    u16 width, height;
    s32 coordinate;

    if (index != 255) {
        record = &D_80090B60[index];
        width = record->width - 1;
        height = record->height - 1;
        coordinate = (variant & 1) ? width << 6 : 0;
        *(s16 *)(out + 0x38) = coordinate;
        *(s16 *)(out + 0x08) = coordinate;
        coordinate = (variant & 1) ? 0 : width << 6;
        *(s16 *)(out + 0x28) = coordinate;
        *(s16 *)(out + 0x18) = coordinate;
        coordinate = (variant & 2) ? height << 6 : 0;
        *(s16 *)(out + 0x1A) = coordinate;
        *(s16 *)(out + 0x0A) = coordinate;
        coordinate = (variant & 2) ? 0 : height << 6;
        *(s16 *)(out + 0x3A) = coordinate;
        *(s16 *)(out + 0x2A) = coordinate;
    }
}
void func_151400D0(u8 *out, u8 *input) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(u16 *)(out + 6) = *(u16 *)(input + 8);
        out[12] = *(s16 *)(input + 0);
        out[13] = *(s16 *)(input + 2);
        out[14] = *(s16 *)(input + 4);
        out[15] = *(s16 *)(input + 6);
        *(u16 *)(out + 6) = 0;
        out += 16;
        input += 10;
    }
}
Vtx *func_15140190(u8 *actor, s16 view) {
    Vtx *cursor;
    Vtx *first;
    f32 matrix[4][4];
    f32 points[4][3];
    u8 i;
    u8 fresh;
    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    points[0][0] = *(f32 *)(actor + 0x2C);
    points[0][2] = 0.0f;
    points[0][1] = *(f32 *)(actor + 0x30);
    points[1][0] = -*(f32 *)(actor + 0x2C);
    points[1][1] = *(f32 *)(actor + 0x30);
    points[1][2] = 0.0f;
    points[2][0] = -*(f32 *)(actor + 0x2C);
    points[2][1] = -*(f32 *)(actor + 0x30);
    points[2][2] = 0.0f;
    points[3][0] = *(f32 *)(actor + 0x2C);
    points[3][1] = -*(f32 *)(actor + 0x30);
    points[3][2] = 0.0f;
    func_150A8050(matrix, *(f32 *)(actor + 0x40), *(f32 *)(actor + 0x44), *(f32 *)(actor + 0x48));
    matrix[3][0] = *(f32 *)(actor + 0x34);
    matrix[3][1] = *(f32 *)(actor + 0x38);
    matrix[3][2] = *(f32 *)(actor + 0x3C);
    for (i = 0; i < 4; i++) {
        f32 *point = points[i];
        func_150A7960((f32 *)matrix, point[0], point[1], 0.0f,
                     &point[0], &point[1], &point[2]);
        cursor->v.ob[0] = (s32)point[0];
        cursor->v.ob[1] = (s32)point[1];
        cursor->v.ob[2] = (s32)point[2];
        cursor->v.flag = 0;
        cursor++;
    }
    return first;
}
void func_151403A8(s32 arg0, u8 arg1) {
    func_15169260(&D_800A5168, 4, arg0, arg1);
}

void func_151403DC(s32 arg0, u8 arg1) {
    func_15169260(&D_800A5178, 3, arg0, arg1);
}
Vtx *func_15140410(u8 *actor, f32 *widthAxis, f32 *heightAxis, s16 view) {
    Vtx *cursor;
    Vtx *first;
    f32 wx, wy, wz, hx, hy, hz;
    {
        u8 fresh;
        func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
        first = cursor;
        if (cursor != NULL) {
            if (fresh) {
                memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
                memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
            }
        } else {
            return NULL;
        }
    }
    wx = *(f32 *)(actor + 0x2C) * widthAxis[0];
    wy = *(f32 *)(actor + 0x2C) * widthAxis[1];
    wz = *(f32 *)(actor + 0x2C) * widthAxis[2];
    hx = *(f32 *)(actor + 0x30) * heightAxis[0];
    hy = *(f32 *)(actor + 0x30) * heightAxis[1];
    hz = *(f32 *)(actor + 0x30) * heightAxis[2];
    cursor[0].v.ob[0] = (s32)((*(f32 *)(actor + 0x34) + wx) + hx);
    cursor[0].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + wy) + hy);
    cursor[0].v.ob[2] = (s32)((*(f32 *)(actor + 0x3C) + wz) + hz);
    cursor[0].v.flag = 0;
    cursor[1].v.ob[0] = (s32)((*(f32 *)(actor + 0x34) - wx) + hx);
    cursor[1].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) - wy) + hy);
    cursor[1].v.ob[2] = (s32)((*(f32 *)(actor + 0x3C) - wz) + hz);
    cursor[1].v.flag = 0;
    cursor[2].v.ob[0] = (s32)((*(f32 *)(actor + 0x34) - wx) - hx);
    cursor[2].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) - wy) - hy);
    cursor[2].v.ob[2] = (s32)((*(f32 *)(actor + 0x3C) - wz) - hz);
    cursor[2].v.flag = 0;
    cursor[3].v.ob[0] = (s32)((*(f32 *)(actor + 0x34) + wx) - hx);
    cursor[3].v.ob[1] = (s32)((*(f32 *)(actor + 0x38) + wy) - hy);
    cursor[3].v.ob[2] = (s32)((*(f32 *)(actor + 0x3C) + wz) - hz);
    cursor[3].v.flag = 0;
    return first;
}
typedef struct SortNode169510 {
    u8 prefix[4];
    struct SortNode169510 *prev;
    struct SortNode169510 *next;
    u8 padC[0xC];
    u8 kind;
    u8 pad19[7];
    s32 value;
    u8 tail[0xEC];
} SortNode169510;

s32 func_151406AC(s32 token, u32 column, u32 row, s16 bypass) {
    SortNode169510 dummy;
    SortNode169510 **slot;
    SortNode169510 *head;
    SortNode169510 *current;
    SortNode169510 *previous;
    SortNode169510 *next;
    s32 key;
    s32 otherKey;

    if (bypass != 0) {
        return token;
    }
    slot = (SortNode169510 **)(D_800DCE50 + row * 0x1A0 + column * 4);
    /* The active path requires a nonempty list. Retail links the dummy first. */
    head = *slot;
    dummy.kind = 0;
    dummy.value = 0;
    dummy.next = head;
    head->prev = &dummy;
    if (head != NULL) {
        current = head->next;
        while (current != NULL) {
            previous = current->prev;
            /* Save the traversal link before moving this node after an equal or lower key. */
            next = current->next;
            key = (current->kind << 8) + (current->value >> 16);
            head = previous;
            while (head != NULL) {
                otherKey = (head->kind << 8) + (head->value >> 16);
                if (key >= otherKey) {
                    if (head != previous) {
                        previous->next = current->next;
                        if (current->next != NULL) {
                            current->next->prev = current->prev;
                        }
                        current->next = head->next;
                        if (current->next != NULL) {
                            current->next->prev = current;
                        }
                        current->prev = head;
                        head->next = current;
                    }
                    break;
                }
                head = head->prev;
            }
            current = next;
        }
    }
    *slot = dummy.next;
    dummy.next->prev = NULL;
    return token;
}

/* Build four positions on the supplied basis or project each corner onto the slope. */
s32 func_1513E2AC(s32 record, s32 indirect, s32 packed, f32 x, f32 y, f32 z,
                  f32 width, f32 depth, s32 angle) {
    Vtx *cursor;
    f32 square, *point;
    f32 reserved[2]; /* Preserve the 0x110 frame and the two basis output slots. */
    f32 sine, cosine;
    f32 a, b;
    struct17 first, second;
    struct17 along;
    f32 acrossX;
    f32 slopeX, slopeZ;
    s16 i;
    f32 corner[4][2];
    f32 dx, dz, riseX, riseZ, factorX, factorZ;

    f32 acrossY, acrossZ;
    Vtx *vertices;

    cursor = vertices = (Vtx *)((u8 *)record + 0x40);
    sine = func_151423D8(angle - 64u);
    cosine = func_151423D8(angle);
    if (packed) {
        if (!func_15144E80((s16 *)packed, &first, &second, NULL)) return 0;
        /* Retail normalizes in place and ignores both return values. */
        func_15145128(&first, &first, NULL, NULL);
        func_15145128(&second, &second, NULL, NULL);
        a = width * cosine;
        b = width * sine;
        along.unk0 = a * first.unk0 + b * second.unk0;
        along.unk4 = a * first.unk4 + b * second.unk4;
        along.unk8 = a * first.unk8 + b * second.unk8;
        a = -depth * sine;
        b = depth * cosine;
        acrossX = a * first.unk0 + b * second.unk0;
        acrossY = a * first.unk4 + b * second.unk4;
        acrossZ = a * first.unk8 + b * second.unk8;
        vertices[0].v.ob[0] = (s32)(x - along.unk0 + acrossX);
        vertices[0].v.ob[1] = (s32)(y - along.unk4 + acrossY);
        vertices[0].v.ob[2] = (s32)(z - along.unk8 + acrossZ);
        vertices[1].v.ob[0] = (s32)(x + along.unk0 + acrossX);
        vertices[1].v.ob[1] = (s32)(y + along.unk4 + acrossY);
        vertices[1].v.ob[2] = (s32)(z + along.unk8 + acrossZ);
        vertices[2].v.ob[0] = (s32)(x + along.unk0 - acrossX);
        vertices[2].v.ob[1] = (s32)(y + along.unk4 - acrossY);
        vertices[2].v.ob[2] = (s32)(z + along.unk8 - acrossZ);
        vertices[3].v.ob[0] = (s32)(x - along.unk0 - acrossX);
        vertices[3].v.ob[1] = (s32)(y - along.unk4 - acrossY);
        vertices[3].v.ob[2] = (s32)(z - along.unk8 - acrossZ);
        return 1;
    } else {
        /* All three known wrappers pass zero for indirect. Preserve the slope path. */
        if (!func_1510E388((void *)indirect, (void *)packed, &slopeX, &slopeZ)) return 0;
        corner[0][0] = width * cosine - depth * sine;
        corner[0][1] = depth * cosine + width * sine;
        corner[1][0] = -(width * cosine) - depth * sine;
        corner[1][1] = depth * cosine - width * sine;
        corner[2][0] = -(width * cosine) + depth * sine;
        corner[2][1] = -(depth * cosine) - width * sine;
        corner[3][0] = width * cosine + depth * sine;
        corner[3][1] = -(depth * cosine) + width * sine;
        for (i = 0; i < 4; cursor++) {
            point = corner[i++];
            dx = point[0];
            dz = point[1];
            riseZ = dz * slopeZ;
            square = dz * dz;
            if (dx) {
                riseX = dx * slopeX;
                factorX = fabsf(dx) / sqrtf(dx * dx + riseX * riseX);
            } else {
                riseX = 0.0f;
                factorX = 0.0f;
            }
            if (dz) {
                factorZ = fabsf(dz) / sqrtf(square + riseZ * riseZ);
            } else {
                riseZ = 0.0f;
                factorZ = 0.0f;
            }
            cursor->v.ob[0] = (s32)(dx * factorX + x);
            cursor->v.ob[1] = (s32)(factorX * riseX + y + factorZ * riseZ + 0.5f);
            cursor->v.ob[2] = (s32)(point[1] * factorZ + z);
        }
    }
    return 1;
}
