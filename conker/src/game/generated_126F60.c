#include "game/angular_trail.h"
#include <ultra64.h>
#include "structs.h"
extern s32 D_80082FA4;
extern u8 *D_800BE628;

typedef struct {
    u8 pad0[0x24];
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    u8 pad34[0x14C];
} ViewBounds150F9AB0;

void func_15110360(s32, f32 [4][4], f32, f32, f32);
Gfx *func_15110544(Gfx *, s32, s32, s32, s32, u8, u8, u8);
Gfx *func_150FB4C0(Gfx *, f32 [4][4]);
extern u8 *D_800D3098;

/* Restored functions and remaining placeholders for asm/126F60.s. */

/* Draw through the active view using the requested matrix rotation. */
Gfx *func_150F9AB0(Gfx *commands, f32 unusedX, f32 unusedY, f32 unusedZ,
                   f32 rotationX, f32 rotationY, f32 rotationZ,
                   void *unusedContext) {
    f32 matrix[4][4];
    ViewBounds150F9AB0 *view;

    func_15110360(D_80082FA4, matrix, rotationX, rotationY, rotationZ);
    view = &((ViewBounds150F9AB0 *)D_800BE628)[D_80082FA4];
    commands = func_15110544(commands, (s32)view->left, (s32)view->top,
        (s32)(view->right - 1.0f), (s32)view->bottom, 0, 0, 0);
    gDPPipeSync(commands++);
    gDPSetOtherMode(commands++, 0x2C0F, 0x0F0A4004);
    gDPSetCombine(commands++, 0x357E6A, 0xFFFFFFFF);
    return func_150FB4C0(commands, matrix);
}

extern struct17 D_800A1CCC, D_800A1CD8, D_800A1CE4, D_800A1CF0;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);

typedef struct {
    u8 pad0[0x48];
    f32 width, height;
    u8 pad50[8];
    u8 flags;
    u8 pad59[7];
} PrimaryA1B8;

typedef struct {
    u8 pad0[4];
    f32 scale;
} SecondaryA1B8;

typedef struct {
    u8 pad0[0x34];
    struct17 start, end;
    u8 pad4C[12];
    u32 flags;
    u8 pad5C[0xB4];
    PrimaryA1B8 state;
    SecondaryA1B8 tail;
} LinkedChildA1B8;

typedef struct {
    struct127 *owner;
    u8 identity;
    u8 pad5[3];
    LinkedChildA1B8 *first[2], *second[2];
} LinkedPayloadA1B8;

typedef struct {
    u8 mode, kind;
    u16 flags;
    s16 life, pad;
    s32 event, extra;
    u8 color[4];
    f32 width, height;
    struct17 start, end;
    f32 axes[3];
    u32 optionsMask;
    u8 parameters[4];
    s32 options;
    u8 tail[12];
} AttachmentDescriptor9BB0;

typedef struct {
    struct127 *owner;
    u8 identity, index, pad6[2];
    f32 parameters[16];
    f32 width, height;
    struct260 *record;
    f32 scale;
    u8 flags, pad59[3];
} PrimaryState9BB0;

typedef struct {
    s16 timer, pad;
    f32 scale;
    struct260 *record;
    u8 index, padD[3];
    struct127 *owner;
    u8 identity, pad15[3];
} SecondaryState9BB0;

typedef struct {
    f32 values[9];
    s32 colors[8];
    s32 flags;
    f32 rate;
    s16 limits[4];
    s8 bytes[8];
    /* The 120-byte copy includes the first 28 bytes of this descriptor. */
    AttachmentDescriptor9BB0 first;
} AttachmentSettings9BB0;

typedef struct {
    u8 type, pad;
    s16 timer;
    u8 value, enabled;
    s8 code;
    u8 pad7;
} AttachmentEvent9BB0;

extern const f32 D_800A1D60, D_800A1D64, D_800A1D68, D_800A1D6C, D_800A1D70;
extern const f32 D_800A1D74, D_800A1D78, D_800A1D7C, D_800A1D80, D_800A1D84;
extern const f32 D_800A1D88, D_800A1D8C, D_800A1D90;
extern struct17 D_800A5480, D_800A1CC0;
extern u8 D_800A4AA0[];
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
s32 func_150ADA20(void);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);

/* Create two pairs of attachments tracked by the slot 77 callback. */
void func_150F9BB0(struct127 *owner, u8 channel, s32 context) {
    struct {
        LinkedPayloadA1B8 init;
        struct260 *record;
    } creation;
    LinkedPayloadA1B8 *payload;
    PrimaryState9BB0 primary;
    AttachmentSettings9BB0 settings;
    AttachmentDescriptor9BB0 second;
    SecondaryState9BB0 secondary;
    AttachmentEvent9BB0 event;

    creation.init.owner = owner;
    creation.init.identity = owner->unique_id;
    creation.init.first[0] = creation.init.first[1] = creation.init.second[0] = creation.init.second[1] = NULL;
    creation.record = func_15149130(70, -1, 77, -1, 1, 51, 24, channel, context);
    if (creation.record != NULL) {
        payload = (LinkedPayloadA1B8 *)((u8 *)creation.record + 0x28);
        memcpy(payload, &creation.init, 24);
        primary.owner = owner;
        settings.first.width = 0.0f;
        settings.first.height = 0.0f;
        primary.flags = 0;
        primary.scale = (owner->xz_scale + owner->y_scale) * 0.5f;
        primary.identity = owner->unique_id;
        primary.parameters[0] = D_800A1D60;
        primary.parameters[2] = D_800A1D64;
        primary.parameters[4] = D_800A1D68;
        primary.parameters[1] = D_800A1D6C;
        primary.parameters[3] = D_800A1D70;
        primary.parameters[6] = D_800A1D74;
        primary.parameters[5] = D_800A1D78;
        primary.parameters[7] = 0.0f;
        primary.parameters[8] = 0.0f;
        primary.parameters[9] = 160.0f;
        primary.parameters[10] = 95.0f;
        primary.parameters[11] = D_800A1D7C;
        primary.parameters[12] = 0.0f;
        primary.parameters[13] = 0.0f;
        primary.width = 1.0f;
        primary.parameters[14] = 1.0f;
        primary.height = 1.0f;
        primary.parameters[15] = 1.0f;
        primary.record = creation.record;
        settings.first.mode = 95;
        settings.first.kind = 8;
        settings.first.flags = 0x2203;
        settings.first.life = 300;
        settings.first.event = 0;
        settings.first.extra = 0;
        settings.first.color[0] = 255;
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the first color byte with the attachment header stores. */
fillRemainingColor: ;
#endif
        settings.first.color[1] = 255;
        settings.first.color[2] = 255;
        settings.first.color[3] = 255;
        settings.first.start = D_800A5480;
        settings.first.end = D_800A5480;
        settings.first.axes[0] = 1.0f;
        settings.first.axes[1] = 1.0f;
        settings.first.axes[2] = 1.0f;
        settings.first.optionsMask = 0x40EC0000;
        settings.first.parameters[0] = 0;
        settings.first.parameters[1] = 255;
        settings.first.parameters[2] = 0;
        settings.first.parameters[3] = 7;
        settings.first.options = 0;
        for (primary.index = 0; primary.index < 2; primary.index++) {
            payload->first[primary.index] = func_1513D2F0(&settings.first, (s32)D_800A4AA0, 0, 37, 0, 29,
                ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0, 92, channel, context);
            if (payload->first[primary.index] != NULL) {
                memcpy(&payload->first[primary.index]->state, &primary, 92);
            }
        }

        secondary.timer = 0;
        secondary.scale = 1.0f;
        secondary.record = creation.record;
        secondary.owner = owner;
        secondary.identity = owner->unique_id;
        settings.values[0] = D_800A1D80;
        settings.values[1] = D_800A1D80;
        settings.values[2] = D_800A1D84;
        settings.values[3] = D_800A1D84;
        settings.values[4] = D_800A1D88;
        settings.values[5] = D_800A1D88;
        settings.values[6] = 1.0f;
        settings.values[7] = D_800A1D8C;
        settings.values[8] = D_800A1D90;
        settings.colors[0] = -1;
        settings.colors[4] = -1;
        settings.colors[1] = -1;
        settings.colors[5] = -1;
        settings.colors[2] = -1;
        settings.colors[6] = -1;
        settings.colors[3] = -1;
        settings.colors[7] = -1;
        settings.flags = 0;
        settings.rate = 1.0f;
        settings.limits[0] = 0;
        settings.limits[1] = 0;
        settings.limits[2] = 0;
        settings.limits[3] = 0;
        settings.bytes[0] = 0;
        settings.bytes[1] = 0;
        settings.bytes[2] = 0;
        settings.bytes[3] = 0;
        settings.bytes[4] = 15;
        settings.bytes[5] = -1;
        second.mode = 96;
        second.kind = 3;
        second.flags = 0x2203;
        second.life = 300;
        second.event = 0;
        second.extra = 0;
        second.color[0] = 255;
        second.color[1] = 255;
        second.color[2] = 255;
        second.color[3] = 255;
        second.width = 100.0f;
        second.height = 100.0f;
        second.start = D_800A5480;
        second.end = D_800A5480;
        second.axes[0] = 1.0f;
        second.axes[1] = 1.0f;
        second.axes[2] = 1.0f;
        second.optionsMask = 0xCD2002;
        second.parameters[0] = 255;
        second.parameters[1] = 255;
        second.parameters[2] = 0;
        second.parameters[3] = 7;
        second.options = 0;
        second.tail[0] = 255;
        for (secondary.index = 0; secondary.index < 2; secondary.index++) {
            payload->second[secondary.index] = (LinkedChildA1B8 *)func_151407D0(&settings, 120,
                (u8 *)&second, 0, 42, 0, 0, -1, channel, context);
            if (payload->second[secondary.index] != NULL) {
                memcpy((u8 *)payload->second[secondary.index] + 0x170, &secondary, 24);
            }
        }
    }

    /* Both notifications run even when the record allocation failed. */
    event.type = 1;
    event.timer = 70;
    event.enabled = 1;
    event.value = 8;
    event.code = -1;
    func_151D8868((u8 *)&event, 0, channel, context);
    func_15160A58((u8 *)owner, 1, &D_800A1CC0, 3, 70, 40, 255, 255, 255, 255,
                  0, -1, 0, 0, channel, context);
}

/* Track two attachment pairs while the owner still has the recorded identity. */
void func_150FA1B8(struct260 *record) {
    LinkedPayloadA1B8 *payload;
    struct127 *owner;
    struct17 startPoints[2], endPoints[2];
    u8 i, j, k;
    struct17 *inputs[4], *outputs[4];
    LinkedChildA1B8 *child;
    LinkedChildA1B8 *other;
    struct17 *starts, *ends;
    PrimaryA1B8 *inactive;
    u8 *matrix;
    PrimaryA1B8 *state;
    SecondaryA1B8 *tail;

    payload = (LinkedPayloadA1B8 *)((u8 *)record + 0x28);
    owner = payload->owner;
    if (!owner->interaction_state || owner->unique_id != payload->identity) {
        record->unkE = -1;
        return;
    }

    if (owner->unk1D4 != NULL) {
        inputs[0] = &D_800A1CCC;
        inputs[1] = &D_800A1CD8;
        inputs[2] = &D_800A1CE4;
        inputs[3] = &D_800A1CF0;
        starts = startPoints;
        ends = endPoints;
        outputs[0] = starts;
        outputs[1] = &startPoints[1];
        outputs[2] = ends;
        outputs[3] = &endPoints[1];
        matrix = (u8 *)owner->unk1D4 + 0x40;
        func_15145EA4(inputs, outputs, matrix, 4);

        for (i = 0; i < 2; i++) {
            if (payload->first[i] != NULL) {
                child = payload->first[i];
                child->state.flags |= 1;
                child->start = starts[i];
                child->end = ends[i];
            }
            if (payload->second[i] != NULL) {
                other = payload->second[i];
                other->flags |= 2;
                other->flags &= ~4;
                other->start = starts[i];
                other->end = ends[i];
            }
        }
    } else {
        for (j = 0; j < 2; j++) {
            if (payload->first[j] != NULL) {
                inactive = &payload->first[j]->state;
                inactive->flags &= ~1;
            }
            other = payload->second[j];
            if (other != NULL) {
                other->flags &= ~2;
            }
        }
    }

    /* A lifetime below ten suppresses both effects even without a matrix. */
    for (k = 0; k < 2; k++) {
        if (payload->first[k] != NULL) {
            state = &payload->first[k]->state;
            if (record->unkE < 10) {
                state->width = 0.0f;
                state->height = 0.0f;
            } else {
                state->width = 6.0f;
                state->height = 15.0f;
            }
        }
        if (payload->second[k] != NULL) {
            tail = &payload->second[k]->tail;
            if (record->unkE < 10) {
                tail->scale = 0.0f;
            } else {
                tail->scale = 1.3060001f;
            }
        }
    }
}

void func_1515D4D4(s32, s32, s32, u8);

/* Set the record timer and apply the requested black or white color override. */
void func_150FA468(struct260 *record, s32 eventAddress, u8 command) {
    if (command == 0x4C) {
        record->unk11 = -1;
        func_1515D4D4(0, 0, 0, 255);
    } else if (command == 0x4D) {
        record->unk11 = 30;
    } else if (command == 0x4E) {
        record->unk11 = -1;
    } else if (command == 0x4F) {
        record->unk11 = -1;
        func_1515D4D4(255, 255, 255, 255);
    }
}

typedef struct {
    u32 flags;
    s32 field04;
    s16 mode08, lifetime;
    s32 field0C, field10;
    u8 color14, color15, color16, color17, color18;
    u8 color19, color1A, color1B, color1C, mode1D;
    s16 enabled1E, opacity20, enabled22;
    f32 scale, width, height;
    struct17 position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    s32 field5C;
    s8 startCallback, transformCallback, updateCallback, callback63;
    s8 callback64, callback65;
    u8 callback66;
    u8 retained67;
    s16 field68;
    u8 retained6A[2];
    f32 field6C;
} ParticleA520;

/* Each emitter takes the angle bounds and the settings starting at point separately. */
typedef struct {
    s16 angles[4];
    struct17 point;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange, durationBase, durationRange, modeBase, modeRange;
    u8 selector, pad[3];
    f32 chance;
    s16 first, second;
    s32 request;
} TrailA520;

typedef struct {
    s16 angles[4];
    struct17 point;
    s16 countBase, countRange;
    f32 radiusBase, radiusRange;
    s16 durationBase, durationRange;
    f32 valueBase1C, valueRange20;
    u8 alphaBase, alphaRange, pad[2];
    f32 valueBase28, valueRange2C;
    u8 reserved30, selector, pad2[2];
    f32 chance34;
    u8 mode38, pad3[3];
    f32 chance3C;
} BurstA520;

typedef struct {
    f32 age, duration, rate, intensity, decay;
} ParticleStateA520;

extern struct17 D_800A1CFC[];
extern const f32 D_800A1D98, D_800A1D9C, D_800A1DA0, D_800A1DA4;
extern const f32 D_800A1DA8, D_800A1DAC, D_800A1DB0, D_800A1DB4;
void func_15143134(f32 *, f32 *, u8 *);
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
typedef struct HeightActor71820 HeightActor71820;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_15150178(void *, void *, s32, u8, s32);
f32 func_150ADA68(void);
void *func_15130280(void *, u8, void *, s32, u8, s32);
void func_151C329C(struct17 *, s32, s32);

/* Three animation events select a local point to emit a trail, a burst and a particle. */
void func_150FA520(struct127 *owner, u8 index, u8 channel, s32 context) {
    struct17 point;
    HeightResult71820 height;
    TrailA520 trail;
    BurstA520 burst;
    ParticleA520 effect;
    ParticleStateA520 state;
    void *created;
    u32 secondFlip, firstFlip;

    if (owner->unk1D4 != NULL) {
        func_15143134((f32 *)&D_800A1CFC[index], (f32 *)&point, (u8 *)owner->unk1D4 + 0x140);
        func_1504715C(&height, (HeightActor71820 *)owner);

        trail.angles[0] = 0;
        trail.point = point;
        trail.timeBase = 4.0f;
        trail.timeRange = D_800A1D98;
        trail.scaleBase = D_800A1D9C;
        trail.scaleRange = D_800A1DA0;
        trail.radiusBase = 12.0f;
        trail.radiusRange = D_800A1DA4;
        trail.countBase = 9;
        trail.countRange = 6;
        trail.angles[1] = 255;
        trail.angles[2] = -40;
        trail.angles[3] = 50;
        trail.requestSelectorBase = 3;
        trail.requestSelectorRange = 1;
        trail.durationBase = 30;
        trail.durationRange = 50;
        trail.modeBase = 100;
        trail.modeRange = 100;
        trail.first = 16;
        trail.second = 15;
        trail.request = 0;
        trail.selector = 1;
        trail.chance = 1.0f;
        func_15153F18(&trail, &trail.point, (s32)&height, channel, context);

        burst.angles[0] = 0;
        burst.point = point;
        burst.countBase = 7;
        burst.countRange = 6;
        burst.radiusBase = 8;
        burst.radiusRange = 10;
        burst.angles[1] = 255;
        burst.angles[2] = -63;
        burst.angles[3] = 24;
        burst.durationBase = 35;
        burst.durationRange = 11;
        burst.valueBase1C = D_800A1DA8;
        burst.valueRange20 = D_800A1DAC;
        burst.alphaBase = 100;
        burst.alphaRange = 100;
        burst.valueBase28 = 123;
        burst.valueRange2C = 104;
        burst.reserved30 = 1;
        burst.selector = 1;
        burst.chance34 = 1;
        burst.mode38 = 1;
        burst.chance3C = D_800A1DB0;
        func_15150178(&burst, &burst.point, (s32)(u32)&height, channel, context);

        state.age = 0;
        state.rate = D_800A1DB4;
        state.duration = func_150ADA68() * 3.0f + 10.0f;
        state.intensity = func_150ADA68() * 100.0f + 100.0f;
        state.decay = state.intensity / (state.duration * state.duration);

        effect.color1B = state.intensity;
        effect.mode1D = 121;
        effect.mode08 = 0x4403;
        effect.flags = 0x200005;
        effect.field04 = 0;
        effect.field0C = 0;
        effect.field10 = 0;
        effect.color18 = 220;
        effect.color19 = 220;
        effect.color1A = 255;
        effect.color17 = 255;
        effect.color14 = 255;
        effect.color15 = 255;
        effect.color16 = 255;
        effect.color1C = 255;
        effect.position = point;
        effect.velocity = D_800A5480;
        effect.enabled1E = 1;
        effect.opacity20 = 255;
        effect.enabled22 = 1;
        effect.scale = 1.0f;
        firstFlip = (func_150ADA20() & 1) ? 0x40 : 0;
        secondFlip = (func_150ADA20() & 1) ? 0x80 : 0;
        effect.renderFlags = firstFlip | (secondFlip | 0x4C000);
        effect.startCallback = 6;
        effect.transformCallback = 6;
        effect.updateCallback = 39;
        effect.callback63 = -1;
        effect.callback64 = -1;
        effect.callback65 = 0;
        effect.field5C = 0;
        effect.callback66 = 255;
        effect.acceleration = D_800A5480;
        effect.lifetime = 300;
        effect.width = 0;
        effect.height = 0;
        effect.field54 = 0;

        created = func_15130280(&effect, 1, NULL, sizeof(state), channel, context);
        if (created != NULL) {
            memcpy((u8 *)created + 0xA8, &state, sizeof(state));
        }
        /* Reload the channel byte even when particle allocation failed. */
        func_151C329C(&point, *(u8 *)&channel, context);
    }
}

typedef struct {
    void *first;
    void *second;
    f32 zero;
} OneShotLinkPayload;

extern u8 D_80088B60;

/* Capture both owner links and attach the payload only once allocation succeeds. */
void func_150FAA40(u8 code, s32 value) {
    OneShotLinkPayload payload;
    u8 *effect;

    if (D_80088B60 == 0) {
        payload.first = D_800D3098 + 0x71C;
        payload.second = D_800D3098 + 0x6E8;
        payload.zero = 0.0f;
        effect = func_15149130(300, -1, 0x57, -1, 0, 0x46, 12, code, value);
        if (effect != 0) {
            D_80088B60 = 1;
        }
        if (effect != 0) {
            memcpy(effect + 0x28, &payload, 12);
        }
    }
}

typedef struct {
    void *first;
    void *second;
    f32 accumulator;
} LinkedEmitterPayload150FAAEC;

typedef struct {
    u8 count;
    u8 reserved[3];
    u16 *identifiers;
    f32 *scales;
} LinkedEmissionResources150FAAEC;
extern LinkedEmissionResources150FAAEC D_80088B2C;
extern f32 D_800A1DB8, D_800A1DBC, D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1514470C(void *, void *);
void func_150F4570(f32 *, f32 *, u8, f32, f32, f32, u8, s32, u8, s32);

void func_150FAAEC(struct260 *record) {
    f32 variationUnit;
    f32 firstPosition[3];
    f32 secondPosition[3];
    LinkedEmitterPayload150FAAEC *payload;
    f32 duration;
    f32 variation;
    u8 selection;
    u32 variants = 3;
    u32 lifetime;

    variation = func_150ADA68();
    payload = (LinkedEmitterPayload150FAAEC *)((u8 *)record + 0x28);
    payload->accumulator += (D_800A1DB8 + variation * D_800A1DBC) * D_800BE9A4;
    if (payload->accumulator > 1.0f) {
        variationUnit = 1;
        do {
            func_1514470C(payload->first, firstPosition);
            func_1514470C(payload->second, secondPosition);
            /* The draw can change the count: retain retail's post-call read. */
            lifetime = (u32)func_150ADA20();
            selection = lifetime % D_80088B2C.count;
            duration = func_150ADA68() * 25.0f + 30.0f;
            variation = func_150ADA68();
            lifetime = (u32)func_150ADA20() % variants + 750;
            func_150F4570(firstPosition, secondPosition, D_80088B2C.identifiers[selection],
                duration, 1.0f / duration,
                (variation * variationUnit + variationUnit) * D_80088B2C.scales[selection],
                1, lifetime, ((u8 *)record)[0xC], ((u8 *)record)[1]);
            payload->accumulator -= 1.0f;
        } while (payload->accumulator > 1.0f);
    }
}

void func_150FACE4(u8 *arg0, u8 arg1, u8 arg2) {
    if ((arg2 == 0x4E) || (arg2 == 0x4F)) {
        func_1516972C(arg0);
    }
}

void func_150FAD28(void) {
    func_1515F170(8, 0);
    func_1515F170(0xB, 1);
    func_151494E0(D_800D3098 + 0x514, 0x30);
    func_151494E0(0, 0x4D);
}

void func_150FAD78(void) {
    func_1515F170(8, 1);
    func_1515F170(7, 0);
    func_151494E0(D_800D3098 + 0x514, 0x31);
    func_151494E0(0, 0x4C);
}

void func_150FADC8(u8 *arg0, u8 arg1, u8 arg2) {
    if (arg2 == 0x53) {
        *(u32 *) (arg0 + 0x58) |= 2;
    } else if (arg2 == 0x54) {
        *(u32 *) (arg0 + 0x58) &= ~2;
    }
}

typedef struct {
    u8 flags;
    s8 callback;
    u8 kind, material, field04;
    u8 retained05;
    s16 lifetime;
    s32 resource, field0C, flags10, flags14, flags18;
    s32 mode, width, alpha, count;
    u8 field2C, field2D;
    u8 retained2E[2];
    u8 firstColor[4], secondColor[4];
    u8 field38, retained39[3];
    s32 field3C;
    u8 field40, field41, retained42[2];
    struct17 position;
    f32 retained50;
    s16 field54, field56;
} ModelAE18;

typedef struct {
    f32 x, y, width, height;
    u8 resource, retained11;
    s16 lifetime;
    u16 flags;
    s16 field16, field18;
    u8 enabled, field1B, field1C, field1D;
    u8 color1E, color1F, color20, color21, color22, color23;
    s32 field24, flags28, flags2C, field30, field34, field38, field3C;
    u8 field40, field41, retained42[2];
    u8 field44, retained45[3];
    f32 scaleX, scaleY, velocityX, velocityY;
} GlyphAE18;

typedef struct { s16 ids[8]; } GlyphTableAE18;
extern const GlyphTableAE18 D_800A1D20;
s32 func_15157010(s32, s32, f32, s32, s32, s32, u8, s32);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);

/* Give the model and each successfully created glyph the same lifetime. */
void func_150FAE18(s16 lifetime, u8 channel, s32 context) {
    struct { s16 lifetime, pad; } initial;

    /* Each successful allocation gets its own two-byte lifetime copy. */
    initial.lifetime = lifetime;

    {
        ModelAE18 model;
        u8 *created;

        model.field38 = 0;
        model.flags = 0x61;
        model.callback = 3;
        model.kind = 4;
        model.material = 2;
        model.resource = 0xA5;
        model.field0C = 23;
        model.flags14 = 0x200405;
        model.flags18 = 0x60200;
        model.field2D = 8;
        model.mode = 1;
        model.width = 56;
        model.alpha = 128;
        model.field04 = 0;
        model.lifetime = lifetime;
        model.flags10 = 0;
        model.field2C = 0;
        model.count = 32;
        model.firstColor[0] = 255;
        model.firstColor[1] = 255;
        model.firstColor[2] = 255;
        model.firstColor[3] = 255;
        model.secondColor[0] = 255;
        model.secondColor[1] = 255;
        model.secondColor[2] = 255;
        model.secondColor[3] = 255;
        model.field3C = 0;
        model.field40 = 0;
        model.field41 = 1;
        model.position = D_800A5480;
        model.field54 = 10;
        model.field56 = 25;

        created = (u8 *)func_15157010((s32)&model, 0, 1.0f, 0, 0, 2, channel, context);
        if (created != NULL) {
            memcpy(created + 0x120, &initial, 2);
        }

        {
            GlyphAE18 glyph;
            u8 index;
            GlyphTableAE18 table;

            /* Snapshot all eight IDs after the model attempt, even on failure. */
            table = D_800A1D20;
            glyph.flags = 41;
            glyph.field16 = 10;
            glyph.width = 16.0f;
            glyph.height = 16.0f;
            glyph.field18 = 25;
            glyph.field1B = 255;
            glyph.field1C = 255;
            glyph.field1D = 255;
            glyph.color1E = 255;
            glyph.color1F = 255;
            glyph.color20 = 255;
            glyph.lifetime = lifetime;
            glyph.enabled = 0;
            glyph.color21 = 255;
            glyph.color22 = 255;
            glyph.color23 = 255;
            glyph.field24 = 0;
            glyph.flags28 = 0x200405;
            glyph.flags2C = 0x60200;
            glyph.field40 = 0;
            glyph.field41 = 7;
            glyph.field30 = 25;
            glyph.field34 = 34;
            glyph.field38 = 128;
            glyph.field3C = 32;
            glyph.field44 = 0;
            glyph.scaleX = 1.0;
            glyph.scaleY = 1.0;
            glyph.velocityX = 0.0f;
            glyph.velocityY = 0.0f;
            glyph.y = 62.0f;

            for (index = 0; index < 8; index++) {
                glyph.x = index * 24.75f + (-65.0f);
                glyph.resource = table.ids[index];
                created = func_1515548C((u8 *)&glyph, 14, NULL, 0, 2, channel, context);
                if (created != NULL) {
                    memcpy(created + 0x70, &initial, 2);
                }
            }
        }
    }
}


Gfx *func_151D710C(Gfx *, u8 *, s32, s32, u8 *);
s32 func_15157F80(s32, s32, s32, s32, s32);

void func_150FB1E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0 = (s32)func_151D710C((Gfx *)arg0, (u8 *)arg1, arg2, arg3, (u8 *)arg4);
    func_15157F80(arg0, arg1, arg2, arg3, arg4);
}

void func_150FB240(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    if (arg2 - arg3 < arg1) {
        *arg0 = (arg2 - arg1) * arg4;
    } else {
        *arg0 = 0xFF;
    }
}

s32 func_150FB29C(u8 *arg0) {
    func_150FB240(arg0 + 0x43, *(s16 *) (arg0 + 0x16), *(s16 *) (arg0 + 0x120),
                  *(s16 *) (arg0 + 0x64), *(s16 *) (arg0 + 0x66));
    return 1;
}

s32 func_150FB2E0(u8 *arg0) {
    func_150FB240(arg0 + 0x2E, *(s16 *) (arg0 + 0x22), *(s16 *) (arg0 + 0x70),
                  *(s16 *) (arg0 + 0x26), *(s16 *) (arg0 + 0x28));
    return 1;
}

extern struct17 D_800A1D30, D_800A1D3C, D_800A1D48, D_800A1D54;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void func_150FEC28(u8 *, u8, struct17 *, struct17 *, struct17 *, u8, s32);
void func_151D4408(struct17 *, struct17 *, void *, u8 *, f32, u8, s32);

/* Transform three attachment vectors and submit the paired effects. */
void func_150FB324(struct127 *owner, u8 selector, s32 context) {
    struct17 point, origin, direction;
    u8 *matrix;
    struct127 *activeOwner;
    struct17 first = D_800A1D30;
    struct17 second = D_800A1D3C;
    struct17 third = D_800A1D48;
    struct17 fourth = D_800A1D54;

    if (owner->unk1D4 != NULL) {
        struct17 *input[3];
        struct17 *output[3];
        input[0] = &first;
        input[1] = &third;
        input[2] = &fourth;
        output[0] = &point;
        output[1] = &origin;
        output[2] = &direction;
        activeOwner = owner;
        matrix = (u8 *)activeOwner->unk1D4 + 0x380;
        func_15145EA4(input, output, matrix, 3);
        direction.unk0 -= origin.unk0;
        direction.unk4 -= origin.unk4;
        direction.unk8 -= origin.unk8;
        func_150FEC28((u8 *)owner, 14, &first, &second, &point, selector, context);
        func_151D4408(&origin, &direction, matrix, (u8 *)owner,
                     1.0f, selector, context);
    }
}
