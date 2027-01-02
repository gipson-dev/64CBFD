#include "game/height_result_71820.h"
#include "game/angular_trail.h"
#include <ultra64.h>
#include "structs.h"
#include <string.h>
void func_150432CC(s32, s32);
void func_1504332C(u8, u8, u8, u8);
void func_15042D78(u8);
s32 func_15042E3C(s32, ...);
extern u8 D_800AB254[];

extern Gfx D_80083740[], D_800838C0[];
Gfx *func_15133EEC(Gfx *, u16, u8, s32);

extern s32 D_800BE9F0;

/* Recovered callbacks and remaining placeholders from asm/203E20.s. */

void func_150D6730(u8 *target, u8 slot, s32 context);

void func_151D6970(u8 *arg0, s32 arg1) {
    s32 temp_v0 = D_800BE9F0;

    if ((temp_v0 == 0x32) || (temp_v0 == 0x33)) {
        func_150D6730(arg0, 0xFF, 1);
    }
}

typedef struct HeightActor71820 HeightActor71820;

typedef struct {
    u8 retained00[0x10];
    s16 position[3];
} EffectPosition151D69B4;

typedef struct {
    s16 firstBase, firstRange, secondBase, secondRange;
} EffectAngles151D69B4;

typedef struct {
    f32 position[3];
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, retained35[3];
    f32 opaqueChance;
    s16 firstValue, secondValue;
    s32 requestValue;
} LocalizedEffect151D69B4;

typedef struct {
    f32 position[3];
    s16 countBase, countRange;
    f32 radiusBase, radiusRange;
    s16 durationBase, durationRange;
    f32 valueBase1C, valueRange20;
    u8 alphaBase, alphaRange, retained26[2];
    f32 valueBase28, valueRange2C;
    u8 reserved30, selector, retained32[2];
    f32 chance34;
    u8 mode38, retained39[3];
    f32 chance3C;
} BandEffect151D69B4;

typedef struct {
    EffectAngles151D69B4 angles;
    LocalizedEffect151D69B4 settings;
} LocalizedEmitter151D69B4;
typedef struct {
    EffectAngles151D69B4 angles;
    BandEffect151D69B4 settings;
} BandEmitter151D69B4;

extern f32 D_800AB25C, D_800AB260, D_800AB264, D_800AB268;
extern f32 D_800AB26C, D_800AB270, D_800AB274;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_15150178(void *, void *, s32, u8, s32);

/* Build the actor height record and emit two separately sampled effects. */
void func_151D69B4(EffectPosition151D69B4 *source, HeightActor71820 *actor) {
    HeightResult71820 height;
    LocalizedEmitter151D69B4 localized;
    BandEmitter151D69B4 band;

    func_1504715C(&height, actor);
    localized.settings.position[0] = source->position[0];
    localized.settings.position[1] = source->position[1];
    localized.settings.position[2] = source->position[2];
    localized.settings.timeBase = D_800AB25C;
    localized.settings.timeRange = D_800AB260;
    localized.settings.scaleBase = D_800AB264;
    localized.settings.scaleRange = D_800AB268;
    localized.settings.radiusBase = 17.0f;
    localized.settings.radiusRange = 3.5f;
    localized.settings.countBase = 3;
    localized.settings.countRange = 3;
    localized.angles.firstBase = 0;
    localized.angles.firstRange = 255;
    localized.angles.secondBase = -43;
    localized.angles.secondRange = 32;
    localized.settings.requestSelectorBase = 3;
    localized.settings.requestSelectorRange = 2;
    localized.settings.durationBase = 40;
    localized.settings.durationRange = 20;
    localized.settings.modeBase = 155;
    localized.settings.modeRange = 100;
    localized.settings.firstValue = 16;
    localized.settings.secondValue = 15;
    localized.settings.requestValue = 0;
    localized.settings.selector = 9;
    localized.settings.opaqueChance = D_800AB26C;
    func_15153F18(&localized.angles, &localized.settings, (s32)&height, 255, 1);

    /* The first emitter may change the source position before this reread. */
    band.settings.chance34 = 1.0f;
    band.settings.position[0] = source->position[0];
    band.settings.position[1] = source->position[1];
    band.settings.mode38 = 0;
    band.settings.chance3C = 1.0f;
    band.settings.countBase = 15;
    band.settings.countRange = 6;
    band.settings.position[2] = source->position[2];
    band.angles.firstBase = 0;
    band.angles.firstRange = 255;
    band.settings.radiusBase = 10.0f;
    band.settings.radiusRange = 6.0f;
    band.angles.secondBase = -64;
    band.angles.secondRange = 12;
    band.settings.durationBase = 60;
    band.settings.durationRange = 45;
    band.settings.valueBase1C = D_800AB270;
    band.settings.valueRange20 = D_800AB274;
    band.settings.alphaBase = 200;
    band.settings.alphaRange = 55;
    band.settings.valueBase28 = 44.0f;
    band.settings.valueRange2C = 88.0f;
    band.settings.reserved30 = 1;
    band.settings.selector = 9;
    /* Convert the same surface address through the O32 unsigned word so IDO
     * recomputes it here instead of spilling it across the first emitter. */
    func_15150178(&band.angles, &band.settings, (s32)(u32)&height, 255, 1);
}

typedef struct {
    u8 flags;
    s8 firstTick, secondTick, beforeDraw, afterDraw;
    u8 retained05;
    s16 lifetime;
    s32 resource, field0C, flags10, flags14, flags18;
    s32 mode, width, alpha, count;
    u8 field2C, field2D, retained2E[2];
    u8 firstColor[4], secondColor[4];
    u8 field38, retained39[3];
    u8 *actor;
    u8 identity, enabled, retained42[2];
    struct17 position;
    u8 retained50[4];
    s16 fadeStart, fadeRate;
} CashModel151D6BFC;

typedef struct {
    u8 *actor;
    u8 identity, retained05[3];
    u32 amount;
    s16 fadeStart, fadeRate;
} CashLabel151D6BFC;

typedef struct {
    u32 textWord;
    CashLabel151D6BFC payload;
} CashText151D6BFC;

extern struct17 D_800A5480;
extern u32 D_800AB250;
s32 func_15157010(s32, s32, f32, s32, s32, s32, u8, s32);
s32 func_150859AC(s16, s16);
u16 *func_1509B570(s32);
void *func_150CFF10(u8, u8 *, s16, s32, s8, u8, u8, s32);

/* Create the resource and an attached cash label using the live status value. */
void func_151D6BFC(u8 *actor, u8 channel, s32 owner) {
    CashModel151D6BFC model;
    u32 product;
    CashText151D6BFC text;
    u8 *event;
    u8 *created;
    u32 amount;

    model.flags = 0x27;
    model.firstTick = -1;
    model.secondTick = 3;
    model.beforeDraw = 1;
    model.afterDraw = -1;
    model.lifetime = 150;
    model.resource = 165;
    model.field0C = 23;
    model.flags14 = 0x220405;
    model.flags18 = 0x40200;
    model.field2D = 8;
    model.mode = 1;
    model.width = 0x38;
    model.alpha = 128;
    model.count = 32;
    model.field38 = 0;
    model.flags10 = 0;
    model.field2C = 0;
    model.firstColor[0] = 255;
    model.firstColor[1] = 255;
    model.firstColor[2] = 255;
    model.firstColor[3] = 255;
    model.secondColor[0] = 255;
    model.secondColor[1] = 255;
    model.secondColor[2] = 255;
    model.secondColor[3] = 255;
    model.actor = actor;
    model.identity = actor[0x3B];
    model.enabled = 1;
    model.position = D_800A5480;
    model.fadeStart = 8;
    model.fadeRate = 31;
    func_15157010((s32)&model, 0, 1.0f, 0, 0, 0, channel, owner);

#if defined(__sgi) && !defined(__GNUC__)
    /* Separate label setup from model submission for IDO scheduling. */
setupCashLabel:
#endif
    text.payload.actor = actor;
    /* The retail four-byte word contains the terminated string "500". */
    text.textWord = D_800AB250;
    text.payload.identity = actor[0x3B];
    text.payload.fadeStart = 8;
    text.payload.fadeRate = 31;
    amount = (u32)func_150859AC(0, 6);
    text.payload.amount = amount;
    event = (u8 *)func_1509B570(0x83);
    if (event != NULL) {
        s32 state;

        /* Preserve the retail low-word increment and signed comparison. */
        state = (s32)((u32)*(s32 *)(event + 0x64) + 1U);
        if (state == 255) {
            text.payload.amount += 100U;
        } else if (state == 0) {
            text.payload.amount = 0;
        } else if (state < 3) {
            /* Multiply modulo 32 bits, then divide the signed low word. */
            product = (u32)text.payload.amount * state;
            text.payload.amount = (u32)((s32)product / 3);
        }
    } else {
        text.payload.amount = 0;
    }
    created = func_150CFF10(99, (u8 *)&text.textWord, 150, 16, 3, 1, channel, owner);
    if (created != NULL) {
        memcpy(*(void **)(created + 0x48), &text.payload, 16);
    }
}

typedef struct {
    u8 retained00[0x14];
    f32 x, y, z;
} BufferedMatrixPosition151D6E60;

/* Only the observed prefix and the two matrix pages are described. */
typedef struct {
    u8 retained00[0x4C];
    BufferedMatrixPosition151D6E60 *position;
    u8 retained50[0x2C];
    f32 matrices[2][4][4];
} BufferedMatrixOwner151D6E60;
extern u8 D_800BE9C0;
extern f32 D_800AB278;
f32 func_15144AA8(s32);
void func_150A8050(f32 [4][4], f32, f32, f32);

/* Rebuild the selected matrix, copy the source position and scale its basis. */
s32 func_151D6E60(BufferedMatrixOwner151D6E60 *owner) {
    f32 scale;
    func_150A8050(owner->matrices[D_800BE9C0], 0.0f, func_15144AA8(0) + 25.0f, 0.0f);
    scale = D_800AB278;
    owner->matrices[D_800BE9C0][3][0] = owner->position->x;
    owner->matrices[D_800BE9C0][3][1] = owner->position->y + 120.0f;
    owner->matrices[D_800BE9C0][3][2] = owner->position->z;
    owner->matrices[D_800BE9C0][0][0] *= scale;
    owner->matrices[D_800BE9C0][0][1] *= scale;
    owner->matrices[D_800BE9C0][0][2] *= scale;
    owner->matrices[D_800BE9C0][1][0] *= scale;
    owner->matrices[D_800BE9C0][1][1] *= scale;
    owner->matrices[D_800BE9C0][1][2] *= scale;
    owner->matrices[D_800BE9C0][2][0] *= scale;
    owner->matrices[D_800BE9C0][2][1] *= scale;
    owner->matrices[D_800BE9C0][2][2] *= scale;
    return 1;
}


/* Draw the live attached cash amount with its signed lifetime fade. */
s32 func_151D7000(u8 *owner) {
    u8 *actor;
    u8 *label;
    s32 remaining;
    s16 opacity;

    label = *(u8 **)(owner + 0x48);
    actor = *(u8 **)label;
    if (*(s32 *)actor == 0 || label[4] != actor[0x3B]) return 0;
    remaining = *(s16 *)(owner + 0xE);
    if (remaining < *(s16 *)(label + 0xC)) {
        /* Multiply as unsigned words, then clamp the signed low halfword. */
        opacity = (u32)*(s16 *)(label + 0xE) * *(s16 *)(owner + 0xE);
        if (opacity < 0) opacity = 0;
    } else {
        opacity = 255;
    }
    func_150432CC((s32)actor, 0x109);
    func_1504332C(50, 125, 28, opacity);
    func_15042D78(0x81);
    return func_15042E3C((s32)D_800AB254, *(s32 *)(label + 8));
}

void func_151D70CC(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *target = *(u8 **) (arg0 + 0x48);

    func_15169850(arg1, arg2, (s32) target, (s32) (target + 4), (s32) arg0);
}

/* Select the segment-8 bank, submit segments 6/7 and mark the draw state. */
Gfx *func_151D710C(Gfx *commands, u8 *descriptor, s32 unused2, s32 unused3, u8 *changed) {
    if (descriptor[0x43] < 0xFF) {
        gSPSegment(commands++, 8, D_80083740);
    } else {
        gSPSegment(commands++, 8, D_800838C0);
    }
    commands = func_15133EEC(commands, 0xC3, 6, 3);
    commands = func_15133EEC(commands, 0xC3, 7, 3);
    *changed = 1;
    return commands;
}
