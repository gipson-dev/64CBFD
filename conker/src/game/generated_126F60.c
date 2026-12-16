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
extern f32 D_800A1DC0;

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

s32 func_150F9BB0() {
    return 0;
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

s32 func_150FA520() {
    return 0;
}

typedef struct {
    void *first;
    void *second;
    f32 zero;
} OneShotLinkPayload;

extern u8 D_80088B60;
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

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

s32 func_150FAE18() {
    return 0;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} struct_150FB188_params;

void func_15157DEC(u8 *, void *);

s32 func_150FB188(u8 *arg0) {
    struct_150FB188_params params;

    *(f32 *) (arg0 + 0x5C) = 0.0f;
    *(f32 *) (arg0 + 0x54) = -95.0f;
    *(f32 *) (arg0 + 0x58) = -80.0f;
    params.unk0 = 0.0f;
    params.unk4 = 0.0f;
    params.unk8 = 0.0f;
    params.unkC = D_800A1DC0;
    params.unk10 = D_800A1DC0;
    func_15157DEC(arg0, &params);
    return 1;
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
    struct17 first = D_800A1D30;
    struct17 second = D_800A1D3C;
    struct17 third = D_800A1D48;
    struct17 fourth = D_800A1D54;
    struct127 *activeOwner;

    if (owner->unk1D4 != NULL) {
        u8 *matrix;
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
