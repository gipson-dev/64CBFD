#include <ultra64.h>
#include "functions.h"
#include "variables.h"
void func_1515F10C(void *);
typedef struct {
    struct17 base;
    struct17 amplitude;
    f32 phase;
    f32 rate;
} SelectorPayload151623F4;

typedef struct {
    u8 *owner;
    u8 identity, kind;
    u8 pad06[2];
    struct17 vector;
    s8 tag;
    u8 flags;
    u8 pad16[2];
} OwnerVectorPayload15160A58;


typedef struct {
    u32 key;
    u8 tag;
} OwnerIdentityState;

typedef struct {
    u32 first;
    u32 second;
    u8 firstTag;
    u8 secondTag;
} OwnerIdentityEvent;

typedef void (*OwnerIdentityCallback)(void *, void *, u8);

typedef struct { s32 ids[10]; } SoundIds;

extern struct100 D_800886F0, D_800886F4, D_800886F8;
void func_1511172C(s32 mode);
void func_1515F170(s32 category, u8 enabled);
/* The shared legacy declaration is a pointer; this slot contains inline RGB bytes. */
#define CATEGORY_MODE_TINT (*(struct100 *)&D_800DCD20)


/* Private view of the state used by the vertical-point transform pair. */
typedef struct {
    u8 retained[0x14];
    struct226 *actor;
    f32 height;
    f32 angleScale;
    struct17 *angleFactors;
    struct17 translation;
} ActorMatrixPositionState;

void func_150A8050(f32 matrix[4][4], f32, f32, f32);
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);




/* The copied 0x30-byte payload includes the first four header bytes. */
typedef struct {
    f32 unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    s8 unk24, unk25, unk26, unk27, unk28;
    u8 retained29[3];
    Header header;
} StageThresholdPayload1516295C;

/* Generated placeholder declarations. */
void func_151604A0(void *owner, s32 payload, u8 command);
s32 func_151606A8(struct225 *arg0);
struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);

s32 func_15160E30(struct225 *);
void func_151618BC(u16, s16, u8, s32, struct17 *, s16, s16);
void func_151621B8(struct260 *record);
struct225 *func_151623F4(struct226 *, u8, u8, u8, s8, s16, u8, s32);
s32 func_15162510(struct225 *state);
struct225 *func_1516295C(struct226 *owner, u8 selector, u8 kind, u8 flags, s16 duration, s8 callback, s8 tag0, s8 tag1, s8 tag2, s8 tag3, s32 extraSize, u8 priority, s32 category);
s32 func_15162B28(struct225 *);
s32 func_151630F4(struct225 *);
s32 func_15163504(struct225 *arg0);
s32 func_151638E0(struct225 *state);
void func_15163FEC(void *, void *, u8);
void func_15164134(void *, void *, u8);
void func_1516441C(struct225 *arg0, struct227 *arg1);
void func_151645C4(u8 enabled);
/* End generated placeholder declarations. */

s32 func_151149AC(u32);
void func_15145CD0(u8 *arg0, struct17 **arg1, struct17 **arg2, s32 arg3);

struct225 *func_151602C0(Header *header, Header2 *header2, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, u8 arg7, s32 offset, u8 arg9, s32 argA);
struct225 *func_1516037C(Header *src, struct226 *arg1, s32 size, u8 arg3, s32 arg4);
void func_151603FC(struct225 *arg0);
s32  func_15160600(struct225 *arg0);
s32  func_1516065C(struct225 *arg0);
s32  func_15160684(struct225 *arg0);
s32  func_151607A4(struct225 *arg0);
void func_15160954(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, struct225 *arg4);
s32  func_15161238(struct127 *arg0, struct127 *arg1);
struct225 *func_1516127C(s32 arg0, u8 arg1, s32 arg2);
struct225 *func_15161334(s32 arg0, u8 arg1, s32 arg2);
struct225 *func_15161408(s32 arg0, u8 arg1, s32 arg2);
struct225 *func_15161494(s32 arg0, u8 arg1, s32 arg2);
struct225 *func_15161540(s32 arg0, u8 arg1, s32 arg2);
struct225 *func_151615F8(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5);
void func_151616D0(u8 arg0, u8 arg1, s32 arg2);
void func_15161714(struct225 *arg0);
void func_15161740(struct225 *arg0);
void func_1516176C(struct225 *arg0);
void func_15161798(struct225 *arg0);
void func_151617C4(struct225 *arg0);
void func_151617E4(struct225 *arg0);
void func_15161804(struct225 *arg0);
void func_15161860(struct225 *arg0);
struct225 *func_151619A0(s32 arg0, s16 arg1, u8 arg2, s32 arg3);
s32  func_15161A68(struct225 *arg0);
struct225 *func_15161E24(struct127 *arg0, u8 arg1, u8 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9);
void func_15161F2C(struct225 *arg0);
struct225 *func_15162034(s32 arg0, u8 arg1, s32 arg2);
void func_15162110(s32 arg0);
struct225 *func_15162740(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);
struct225 *func_1516284C(Header *header, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6, s32 size, u8 arg8, u8 arg9, s32 argA);
void func_15162EF8(struct239 *arg0);
void func_15162F50(struct239 *arg0);
struct225 *func_15162FAC(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);
struct225 *func_15163414(Header *header, f32* arg1, f32* arg2, f32* arg3, s8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 argA, u8 argB, s32 argC, u8 argD, s32 argE);
struct225 *func_15163604(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);
s32  func_15163704(struct225 *arg0);
void func_1516381C(s32 arg0, u8 arg1, u8 arg2, s32 arg3);
void func_1516387C(s32 arg0, u8 arg1, s8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);
s32  func_151639D0(struct225 *arg0, s32 arg1, u8 arg2);
void func_15163A18(struct225 *arg0, s32 arg1, u8 arg2);
struct225 *func_15163A60(u8 arg0, u8 arg1, s32 arg2);
s32  func_15163B98(struct230 *arg0);
struct225 *func_15163BE8(s32 arg0, u8 arg1, s32 arg2);
s32  func_15163CD0(struct225 *arg0);
void func_15163CF8(struct227 *arg0, struct225 *arg1);
void func_15163DEC(struct225 *arg0, struct228 *arg1);
s32  func_15163F50(struct225 *arg0, struct225 *arg1);
struct225 *func_15164208(s32 arg0, u8 arg1, u8 arg2, s32 arg3);
s32  func_1516429C(struct237 *arg0);
void func_1516434C(u8 *arg0, u8 *arg1, u8 arg2);
void func_151643A8(struct225 *arg0, s32 arg1, u8 arg2);
s32  func_151643F8(struct225 *arg0);
void func_151644F4(ActorMatrixPositionState *, struct17 *, f32, f32, f32);
s32  func_151644A8(ActorMatrixPositionState *);

struct225 *func_151602C0(Header *header, Header2 *header2, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, u8 arg7, s32 offset, u8 arg9, s32 argA) {
    struct225 *ret;
    struct226 *sp30;

    ret = NULL;
    sp30 = func_1515D5F8(header2->unk0, header2->unk4, header2->unk8, arg2, arg3, arg4, arg5, arg6, arg7, 0);
    if (sp30 != 0) {
        ret = func_1516037C(header, sp30, offset, arg9, argA);
        if (ret != 0) {
            ret->unkE |= 2;
        } else {
            func_1515F10C(sp30);
        }
    }
    return ret;
}

struct225 *func_1516037C(Header *header, struct226 *arg1, s32 offset, u8 arg3, s32 arg4) {
    struct225 *ret = func_15167A68(53, arg4, offset + 24, 1, arg3, 1);
    if (ret == 0) {
        return NULL;
    }
    memcpy(&ret->unkE, header, 6);
    ret->unk14 = arg1;
    return ret;
}

void func_151603FC(struct225 *arg0) {
    s32 pad;
    u8 ret = 0;

    if ((arg0->unkE & 1) != 0) {
        arg0->unk10 -= D_800BE9E4;
        if (arg0->unk10 < 0) {
            ret = 1;
        }
    }
    /* The retail dispatcher passes the record to the selected callback. */
    if ((ret == 0) && (arg0->unkF != -1) && (((s32 (*)(struct225 *))(void (*)(void))D_8008B0F0[arg0->unkF])(arg0) == 0)) {
        ret = 1;
    }
    if (ret) {
        func_1516972C(arg0);
    }
}

extern OwnerIdentityCallback D_8008B150[];

/* Class 53 routes targeted commands by identity and forwards all other events. */
void func_151604A0(void *owner, s32 payload, u8 command) {
#define RECORD ((struct225 *)owner)
    OwnerIdentityCallback callback;
    u8 *event = (u8 *)payload;
    struct17 position;

    switch (command) {
        case 0x17:
        case 0x18:
        case 0x1C:
        case 0x1F:
        case 0x22:
            /* Compare the event byte with struct225.unk12 before reading the child. */
            if (*event != ((u8 *)owner)[0x12]) {
                break;
            }
            switch (command) {
                /* Keep the retail table indexed by the unadjusted command. */
                case 0:
                    break;
                case 0x17:
                    RECORD->unk14->unk9 = 0;
                    break;
                case 0x18:
                    RECORD->unk14->unk9 = 1;
                    break;
                case 0x1C:
                    position.unk0 = RECORD->unk14->unkE;
                    position.unk4 = RECORD->unk14->unk10;
                    position.unk8 = RECORD->unk14->unk12;
                    func_151618BC(16000, 0, 0, 0, &position, 500, 1000);
                    break;
                case 0x1F:
                    RECORD->unkF = 11;
                    RECORD->unk14->unk9 = 0;
                    break;
                case 0x22:
                    func_1516972C((struct102 *)owner);
                    break;
            }
            break;
        default:
            callback = D_8008B150[RECORD->unk12];
            if (callback != NULL) {
                callback(owner, event, command);
            }
            break;
    }
#undef RECORD
}

s32 func_15160600(struct225 *arg0) {
    arg0->unk14->unk2F = func_151422DC(0, &D_800A6690, 0, 0xFF, 0xFF, &D_800A6698, 575);
    return 1;
}

s32 func_1516065C(struct225 *arg0) {
    func_15163CF8(&arg0->unk18, arg0);
    return 1;
}

s32 func_15160684(struct225 *arg0) {
    func_15163DEC(arg0, &arg0->unk18);
    return 1;
}
/* Transform the shared point through the linked actor rotation. */
s32 func_151606A8(struct225 *actor) {
    struct227 *transform;
    struct227 **transformRef;
    f32 matrix[4][4];
    struct17 point;

    transform = actor->unk18;
    func_150A8050(matrix, transform->unk0, transform->unk4, transform->unk8);
    transformRef = &actor->unk18;
    /* Keep the transform slot live across all three translation reads. */
    goto readTranslation;
readTranslation:
    matrix[3][0] = (*transformRef)->unk10;
    matrix[3][1] = *(s16 *)&(*transformRef)->pad12[0];
    matrix[3][2] = *(s16 *)&(*transformRef)->pad12[2];
    func_150A7960(matrix, D_800A66B4[0], D_800A66B4[1], D_800A66B4[2],
                  &point.unk0, &point.unk4, &point.unk8);
    actor->unk14->unkE = point.unk0;
    actor->unk14->unk10 = point.unk4;
    actor->unk14->unk12 = point.unk8;
    return 1;
}

s32 func_151607A4(struct225 *arg0) {
    struct227 *temp_a1 = &arg0->unk18;
    if (arg0->unk28 != 0) {
        if (temp_a1->unkC < 0.0f) {
            temp_a1->unk4 = (temp_a1->unk4 + (temp_a1->unk8 * D_800BE9A4));
            if (temp_a1->unk0 < temp_a1->unk4) {
                temp_a1->unk4 = temp_a1->unk0;
                temp_a1->unk10 -= 1;
                if (temp_a1->unk10 != 0) {
                    func_15160954(&temp_a1->unk4, &temp_a1->unk0, &temp_a1->unk8, &temp_a1->unkC, arg0);
                }
            }
        } else {
            temp_a1->unkC -= D_800BE9A4;
        }
    } else if (func_150ADA68() < D_800A6AD4) {
        temp_a1->unk10 = (func_150ADA20() % 5U) + 1;
        func_15160954(&temp_a1->unk4, &temp_a1->unk0, &temp_a1->unk8, &temp_a1->unkC, arg0);
    }
    arg0->unk14->unk2F = arg0->unk1C;
    return 1;
}

void func_15160954(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, struct225 *arg4) {
    s32 pad0;
    struct17 tmp;
    s32 pad1;

    *arg0 = 0.0f;
    *arg2 = *arg1 / ((func_150ADA68() * 12.0f) + 8.0f);
    *arg3 = (func_150ADA68() * 28.0f) + 1.0f;

    tmp.unk0 = arg4->unk14->unkE;
    tmp.unk4 = arg4->unk14->unk10;
    tmp.unk8 = arg4->unk14->unk12;

    if (arg4->unk2A != 0) {
        func_151618BC(25000, 0, 0, 0, &tmp, 500, 1500);
    }
}
/* Construct an owner/vector payload and append it after the record header. */
struct225 *func_15160A58(u8 *owner, u8 kind, void *vector, u8 headerId,
                       s16 lifetime, s32 first, s32 second, s32 third, s32 fourth,
                       s32 unused9, s32 unused10, s8 payloadTag, s32 extraBytes,
                       u8 flags, u8 priority, s32 userData) {
    struct225 *result;
    Header header;
    OwnerVectorPayload15160A58 payload;
    Header2 zero;

    if (owner == 0) {
        return 0;
    }
    header.unk0 = headerId;
    header.unk1 = 5;
    header.unk2 = lifetime;
    header.unk4 = 0x10;
    payload.owner = owner;
    payload.identity = owner[0x3B];
    payload.kind = kind;
    payload.vector = *(struct17 *)vector;
    zero.unk0 = 0;
    zero.unk4 = 0;
    zero.unk8 = 0;
    payload.tag = payloadTag;
    payload.flags = flags;
    result = func_151602C0(&header, &zero, first, second, third, fourth,
                          255, 0, (s32)((u32)extraBytes + sizeof(payload)), priority, userData);
    if (result != 0) {
        memcpy((u8 *)result + 0x18, &payload, sizeof(payload));
    }
    return result;
}
// ??
void func_15143134(f32 *, f32 *, u8 *);

/* Follow the owner's joint when available, otherwise use its world position. */
s32 func_15160B74(struct225 *record) {
    u8 keep = 1;
    s8 tag;
    OwnerVectorPayload15160A58 *payload = (OwnerVectorPayload15160A58 *)&record->unk18;
    u8 *owner = payload->owner;
    struct17 point;

    if (!*(s32 *)owner) {
        return 0;
    }
    if (payload->identity != owner[0x3B]) {
        return 0;
    }
    if (*(u32 *)(owner + 0x1D4) && (owner[0x74] & 0xF) != 0xF) {
        func_15143134(&payload->vector.unk0, &point.unk0,
                      (u8 *)(*(u32 *)(owner + 0x1D4) + (payload->kind << 6)));
        record->unk14->unkE = point.unk0;
        record->unk14->unk10 = point.unk4;
        record->unk14->unk12 = point.unk8;
        tag = payload->tag;
    } else {
        record->unk14->unkE = *(f32 *)(owner + 0x14);
        record->unk14->unk10 = *(f32 *)(owner + 0x18);
        record->unk14->unk12 = *(f32 *)(owner + 0x1C);
#if defined(__sgi) && !defined(__GNUC__)
        /* Finish the fallback coordinate stores before loading the signed tag. */
readFallbackTag:
#endif
        tag = payload->tag;
    }
    if (tag != -1) {
        keep = D_8008B1F8[tag](record);
    }
    return keep;
}
/* Payload layout for the two-vector effect provider. */
/* Retail reference: asm/nonmatchings/game_18D770/func_15160CDC.s. */
typedef struct { f32 x, y, z; } GameEffectVector15160CDC;
typedef struct {
    u8 *owner;
    u8 identity, kind;
    u8 pad06[2];
    GameEffectVector15160CDC first, second;
    f32 scale;
    u8 flags, tag;
    u8 pad26[2];
} TwoVectorPayload15160CDC;

/* Construct a two-vector payload and append it to the allocated effect. */
void *func_15160CDC(u8 *owner, u8 kind, GameEffectVector15160CDC *firstVector,
                   GameEffectVector15160CDC *secondVector, f32 scale, u8 headerId,
                   s16 lifetime, s32 first, s32 second, s32 third, s32 fourth,
                   u8 flag0, u8 tag, u8 flag1, u8 priority, s32 userData) {
    struct225 *result;
    Header header;
    TwoVectorPayload15160CDC payload;
    Header2 zero;
    if (owner == 0) return 0;
    header.unk0 = headerId;
    header.unk1 = 6;
    header.unk2 = lifetime;
    header.unk4 = 0x11;
    payload.owner = owner;
    payload.identity = owner[0x3B];
    payload.kind = kind;
    payload.first = *firstVector;
    payload.second = *secondVector;
    payload.scale = scale;
    payload.flags = (flag0 ? 1 : 0) | (flag1 ? 2 : 0);
    payload.tag = tag;
    zero.unk0 = 0;
    zero.unk4 = 0;
    zero.unk8 = 0;
    result = func_151602C0(&header, &zero, first, second, third, fourth, 255, 0, sizeof(payload), priority, userData);
    if (result != 0) memcpy((u8 *)result + 0x18, &payload, sizeof(payload));
    return result;
}

/* The provider stores the two-vector payload inline after the effect header. */
typedef struct {
    struct127 *target;
    f32 distance;
    GameEffectVector15160CDC point;
    u8 pad14[0x45];
    u8 hit;
    u8 pad5A[10];
} TwoVectorTrace;

void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, TwoVectorTrace *,
                   f32, s32, s32, s32, s32, s32, s32);

/* Follow the owner unless both transformed points define a ray that hits. */
s32 func_15160E30(struct225 *effect) {
    TwoVectorPayload15160CDC *payload;
    struct127 *owner;
    s32 hit;
    GameEffectVector15160CDC origin, direction;
    TwoVectorTrace trace;
    struct17 *input[2], *output[2];
    f32 length, reciprocal;
    f32 intensity;
    u32 value;

    payload = (TwoVectorPayload15160CDC *)((u8 *)effect + 0x18);
    owner = (struct127 *)payload->owner;
    if (!owner->interaction_state) {
        return 0;
    }
    if (owner->unique_id != payload->identity) {
        return 0;
    }
    if (owner->unk1D4 && (payload->flags & 1) && (((u8 *)owner)[0x74] & 15) != 15) {
        input[0] = (struct17 *)&payload->first;
        input[1] = (struct17 *)&payload->second;
        output[0] = (struct17 *)&origin;
        output[1] = (struct17 *)&direction;
        func_15145EA4(input, output, (u8 *)owner->unk1D4 + payload->kind * 64, 2);
        direction.x -= origin.x;
        direction.y -= origin.y;
        direction.z -= origin.z;
        if (!func_15145128((struct17 *)&direction, (struct17 *)&direction, &length, &reciprocal)) {
            effect->unk14->unkE = owner->x_position;
            effect->unk14->unk10 = owner->y_position;
            effect->unk14->unk12 = owner->z_position;
            effect->unk14->unk2F = 0;
            effect->unk14->unk9 = 1;
            return 1;
        }
        func_15081690((u8 *)owner, origin.x, origin.y, origin.z,
                      direction.x, direction.y, direction.z, &trace,
                      0.0f, 0, 0, 1, -1, 0, 0);
        hit = trace.hit;
        if (!hit) {
            effect->unk14->unkE = owner->x_position;
            effect->unk14->unk10 = owner->y_position;
            effect->unk14->unk12 = owner->z_position;
            effect->unk14->unk2F = 0;
            effect->unk14->unk9 = 1;
            return 1;
        }
        /* Only a hit code of two or higher exposes the target used by the second flag. */
        if ((payload->flags & 2) && hit >= 2 && trace.target->id == 0x9E) {
            trace.target->unk2E4 = 1;
        }
        effect->unk14->unkE = trace.point.x;
        effect->unk14->unk10 = trace.point.y;
        effect->unk14->unk12 = trace.point.z;
        intensity = payload->scale * trace.distance;
        if (intensity > 255.0f) {
            intensity = 255.0f;
        }
        if (intensity < 0.0f) {
            intensity = 0.0f;
        }
        value = (u32)intensity;
        effect->unk14->unk2F = value;
        effect->unk14->unk9 = 0;
        return 1;
    }
    effect->unk14->unkE = owner->x_position;
    effect->unk14->unk10 = owner->y_position;
    effect->unk14->unk12 = owner->z_position;
    effect->unk14->unk2F = 0;
    effect->unk14->unk9 = 1;
    return 1;
}
s32 func_15161238(struct127 *arg0, struct127 *arg1) {
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (arg0->id == 0xFF) {
        return 0;
    }
    if (arg0 == arg1) {
        return 0;
    }
    return 1;
}

struct225 *func_1516127C(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    f32 src[4];

    src[0] = 50.0f;
    src[1] = 40.0f;
    src[2] = func_150ADA68() * D_800A6AD8;

    header.unk0 = 0;
    header.unk1 = 1;
    header.unk2 = 300;
    header.unk4 = 5;

    src[3] = D_800A6ADC;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

struct225 *func_15161334(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    f32 tmp1[8];

    tmp1[1] = 1.0f;
    tmp1[3] = 1.0f;

    header.unk0 = 0;
    header.unk1 = 2;
    header.unk2 = 300;
    header.unk4 = 6;

    tmp1[0] = 20.0f;
    tmp1[2] = 50.0f;
    tmp1[4] = 0.0f;
    tmp1[5] = 10.0f;
    tmp1[6] = D_800A6AE0;
    tmp1[7] = 127.0f;

    temp_v0 = func_1516037C(&header, arg0, sizeof(tmp1), arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp1, sizeof(tmp1));
    }
    return temp_v0;
}

struct225 *func_15161408(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    s32 tmp;

    tmp = func_151149AC(249); // what does this return?

    header.unk0 = 0;
    header.unk1 = 3;
    header.unk2 = 300;
    header.unk4 = 8;

    temp_v0 = func_1516037C(&header, arg0, sizeof(tmp), arg1, arg2);

    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp, sizeof(tmp));
    }
    return temp_v0;
}

struct225 *func_15161494(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    f32 tmp[4];

    header.unk0 = 0;
    header.unk1 = 1;
    header.unk2 = 300;
    header.unk4 = 5;

    tmp[0] = 127.0f;
    tmp[1] = 100.0f;
    tmp[2] = 0.0f;
    tmp[3] = D_800A6AE4;

    temp_v0 = func_1516037C(&header, arg0, sizeof(tmp), arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp, sizeof(tmp));
    }
    return temp_v0;
}

struct225 *func_15161540(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    f32 tmp[4];

    tmp[0] = 28.0f;
    tmp[1] = 27.0f;
    tmp[2] = func_150ADA68() * D_800A6AE8;
    tmp[3] = D_800A6AEC;

    header.unk0 = 0;
    header.unk1 = 1;
    header.unk2 = 300;
    header.unk4 = 5;

    temp_v0 = func_1516037C(&header, arg0, sizeof(tmp), arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp, sizeof(tmp));
    }
    return temp_v0;
}

struct225 *func_151615F8(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    struct225 *temp_v0;
    Header header;
    struct232 tmp1;
    f32 tmp;

    if (arg2 < 0) {
        return 0;
    }
    if (arg2 >= 9) {
        return 0;
    }

    tmp = D_800A66C0[arg2];
    tmp1.unk4 = tmp;
    tmp1.unk8 = 0.0f;
    tmp1.unkC = 0.0f;
    tmp1.unk0 = tmp;
    tmp1.unk10 = 0;
    tmp1.unk12 = arg1;

    header.unk0 = 0;
    header.unk1 = 4;
    header.unk2 = 300;
    header.unk4 = arg3;

    temp_v0 = func_1516037C(&header, arg0, sizeof(tmp1), arg4, arg5);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp1, sizeof(tmp1));
    }
    return temp_v0;
}

void func_151616D0(u8 arg0, u8 arg1, s32 arg2) {
    struct234 tmp;

    tmp.unk0 = arg0;
    tmp.unk4 = arg2;

    func_1516944C(53, &tmp, arg1);
}

void func_15161714(struct225 *arg0) {
    func_1514EDF0(arg0, arg0->unk18);
    func_151617C4(arg0);
}

void func_15161740(struct225 *arg0) {
    func_1514EDF0(arg0, arg0->unk18);
    func_151617E4(arg0);
}

void func_1516176C(struct225 *arg0) {
    func_1514EDF0(arg0, arg0->unk18);
    func_151617C4(arg0);
}

void func_15161798(struct225 *arg0) {
    func_1514EDF0(arg0, arg0->unk18);
    func_151617E4(arg0);
}

void func_151617C4(struct225 *arg0) {
    func_15169804(arg0);
}

void func_151617E4(struct225 *arg0) {
    func_15169824(arg0);
}

void func_15161804(struct225 *arg0) {
    if ((arg0->unkE & 2) != 0) {
        func_1515F10C(arg0->unk14);
    }
    D_8008B208[arg0->unk12](arg0);
}

void func_15161860(struct225 *arg0) {
    if ((arg0->unkE & 2) != 0) {
        func_1515F10C(arg0->unk14);
    }
    D_8008B2B0[arg0->unk12](arg0);
}
/* Copy the sound choices before RNG, then submit one positional sound. */
void func_151618BC(u16 volume, s16 pitch, u8 flags, s32 channel, struct17 *position, s16 minimum, s16 maximum) {
    SoundIds sounds;
    s32 selected;
    sounds = *(SoundIds *)D_800A66E4;
    selected = sounds.ids[(u32)func_150ADA20() % 10U];
    func_10010F88(selected, volume, pitch, flags, channel, (s32)position->unk0, (s32)position->unk4, (s32)position->unk8, minimum, maximum);
}
// void func_151618BC(u16 arg0, s16 arg1, u8 arg2, s32 arg3, void *arg4, s16 arg5, s16 arg6) {
//     ? sp38;
//     ? *temp_t6;
//     void *temp_t7;
//     void *phi_t7;
//     ? *phi_t6;
//
//     phi_t7 = &D_800A66E4;
//     phi_t6 = &sp38;
// loop_1:
//     temp_t7 = phi_t7 + 0xC;
//     temp_t6 = phi_t6 + 0xC;
//     temp_t6->unk-C = (s32) *phi_t7;
//     temp_t6->unk-8 = (s32) temp_t7->unk-8;
//     temp_t6->unk-4 = (s32) temp_t7->unk-4;
//     phi_t7 = temp_t7;
//     phi_t6 = temp_t6;
//     if (temp_t7 != (&D_800A66E4 + 0x24)) {
//         goto loop_1;
//     }
//     temp_t6->unk0 = (s32) temp_t7->unk0;
//     func_10010F88((sp + ((func_150ADA20() % 0xAU) * 4))->unk38, arg0, arg1, arg2, arg3, (s32) arg4->unk0, (s32) arg4->unk4, (s32) arg4->unk8, (?32) arg5, (?32) arg6);
// }

struct225 *func_151619A0(s32 arg0, s16 arg1, u8 arg2, s32 arg3) {
    struct225 *temp_v0;
    Header header;
    s32 tmp;
    Header2 header2;

    tmp = arg0;

    header.unk0 = 3;
    header.unk1 = 9;
    header.unk2 = arg1;
    header.unk4 = 20;

    header2.unk0 = 0;
    header2.unk4 = 0;
    header2.unk8 = 0;

    temp_v0 = func_151602C0(&header, &header2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0, sizeof(tmp), arg2, arg3);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp, sizeof(tmp));
    }
    return temp_v0;
}

s32 func_15161A68(struct225 *arg0) {
    struct233 **tmp = &D_800C3958; // fakematch?

    if (D_800C35EA == 1) {
        f32 phi_f0;
        f32 phi_f2;
        struct233 *temp_v0 = *tmp + (s32) arg0->unk18;

        arg0->unk14->unkE = temp_v0->unk0;
        arg0->unk14->unk10 = temp_v0->unk4;
        arg0->unk14->unk12 = temp_v0->unk8;

        if (temp_v0->unk24 < 0.0f) {
            phi_f0 = 0.0f;
        } else {
            if (temp_v0->unk24 > 255.0f) {
                phi_f2 = 255.0f;
            } else {
                phi_f2 = temp_v0->unk24;
            }
            phi_f0 = phi_f2;
        }
        temp_v0->unk24 = phi_f0;
        arg0->unk14->unk5 = phi_f0;
        if (temp_v0->unk28 < 0.0f) {
            phi_f0 = 0.0f;
        } else {
            if (temp_v0->unk28 > 255.0f) {
                phi_f2 = 255.0f;
            } else {
                phi_f2 = temp_v0->unk28;
            }
            phi_f0 = phi_f2;
        }
        temp_v0->unk28 = phi_f0;
        arg0->unk14->unk6 = phi_f0;
        if (temp_v0->unk2C < 0.0f) {
            phi_f0 = 0.0f;
        } else {
            if (temp_v0->unk2C > 255.0f) {
                phi_f2 = 255.0f;
            } else {
                phi_f2 = temp_v0->unk2C;
            }
            phi_f0 = phi_f2;
        }
        temp_v0->unk2C = phi_f0;
        arg0->unk14->unk7 = phi_f0;

        if (temp_v0->unk18 < 0.0f) {
            phi_f0 = 0.0f;
        } else {
            if (temp_v0->unk18 > 255.0f) {
                phi_f2 = 255.0f;
            } else {
                phi_f2 = temp_v0->unk18;
            }
            phi_f0 = phi_f2;
        }
        temp_v0->unk18 = phi_f0;
        arg0->unk14->unk2F = phi_f0;

    }
    return 1;
}

struct225 *func_15161E24(struct127 *arg0, u8 arg1, u8 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9) {
    struct225 *temp_v0;
    Header header;
    struct244 tmp;
    Header2 header2;

    if (arg0 == NULL) {
        return 0;
    }

    header.unk0 = arg2;
    header.unk1 = 10;
    header.unk2 = arg3;
    header.unk4 = 21;

    tmp.unk0 = arg0;
    tmp.unk4 = arg0->unique_id;
    tmp.unk5 = arg1;

    header2.unk0 = arg0->x_position;
    header2.unk4 = arg0->y_position;
    header2.unk8 = arg0->z_position;

    temp_v0 = func_151602C0(&header, &header2, arg4, arg5, arg6, arg7, 0xFF, 0, sizeof(tmp), arg8, arg9);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &tmp, sizeof(tmp));
    }
    return temp_v0;
}

void func_15161F2C(struct225 *arg0) {
    func_15163F50(arg0, &arg0->unk18);
}
typedef struct {void *reference;u8 unique_id;u8 callback;} ReferencePayload;
typedef struct {u8 pad0[0x18];ReferencePayload payload;} ReferenceRecord;
typedef union {
 struct {void *reference;u8 unique_id;} single;
 struct {void *first;void *second;u8 first_id;u8 second_id;} swap;
} ReferenceCommand;
extern void (*D_8008B358[])(ReferenceRecord *, const ReferenceCommand *, u8);
/* Remove a matching reference, replace either side of a pair, then run its callback. */
void func_15161F4C(ReferenceRecord *record, const ReferenceCommand *command, u8 mode) {
    ReferencePayload *payload = &record->payload;
    if (mode == 0) {
        if (command->single.reference != payload->reference && command->single.unique_id != payload->unique_id) {
            goto skipRemoval;
        }
        func_1516972C((void *)record);
skipRemoval: ;
    } else if (mode == 0x2D) {
        if (payload->reference == command->swap.first) {
            payload->reference = command->swap.second;
            payload->unique_id = command->swap.second_id;
        } else if (payload->reference == command->swap.second) {
            payload->reference = command->swap.first;
            payload->unique_id = command->swap.first_id;
        }
    }
    if (D_8008B358[payload->callback] != NULL) {
        D_8008B358[payload->callback](record, command, mode);
    }
}
struct225 *func_15162034(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    Header header;
    f32 src[8];

    header.unk0 = 0;
    header.unk1 = 2;
    header.unk2 = 0x12C;
    header.unk4 = 6;

    src[1] = 15.0f;
    src[0] = 22.0f;

    src[2] = 45.0f;
    src[3] = 1.0f;
    src[4] = 0.0f;
    src[5] = 10.0f;
    src[6] = D_800A6AF0;
    src[7] = 127.0f;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

void func_15162110(s32 arg0) {
    struct236 *temp_v0;
    f32 src[8];

    src[1] = 15.0f;
    src[2] = 0.0f;
    src[4] = 15.0f;
    src[5] = 0.0f;
    src[6] = 0.0f;
    src[0] = 42.5f;
    src[3] = 37.5f;
    src[7] = D_800A6AF4;

    temp_v0 = func_15149130(300, -1, 30, -1, 0, 0, sizeof(src), 0xFF, 1);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk28, &src, sizeof(src));
    }
}
/* Submit the three oscillating byte channels from the registered +0x28 payload. */
void func_151621B8(struct260 *record) {
    struct235 *state;
    f32 sample;

    state = (struct235 *)((u8 *)record + 0x28);
    sample = sinf(state->unk18);
    func_1515D4D4((u8)(state->unk0 + sample * state->unkC), (u8)(state->unk4 + sample * state->unk10), (u8)(state->unk8 + sample * state->unk14), 0);
    state->unk18 += state->unk1C * D_800BE9A4;
    state->unk18 = func_15144B68(state->unk18);
}

/* Build a 32-byte payload from one of the three preset table rows. */
struct225 *func_151623F4(struct226 *actor, u8 selector, u8 flags, u8 headerId,
                       s8 kind, s16 lifetime, u8 priority, s32 userData) {
    SelectorPayload151623F4 payload;
    Header header;
    struct225 *result;

    if (selector >= 3) {
        return 0;
    }
    payload.base = *(struct17 *)D_800A670C[selector];
    payload.amplitude = *(struct17 *)D_800A6730[selector];
    payload.phase = 0.0f;
    payload.rate = D_800A6754[selector];
    header.unk0 = headerId;
    header.unk1 = kind;
    header.unk2 = lifetime;
    header.unk4 = flags;
    result = func_1516037C(&header, actor, sizeof(payload), priority, userData);
    if (result != 0) {
        memcpy((u8 *)result + 0x18, &payload, sizeof(payload));
    }
    return result;
}
/* Apply the phase's sine to the three actor bytes, then advance and wrap it. */
s32 func_15162510(struct225 *arg0) {
    struct235 *state;
    f32 sample;

    state = (struct235 *)((u8 *)arg0 + 0x18);
    sample = sinf(state->unk18);
    arg0->unk14->unk5 = state->unk0 + sample * state->unkC;
    arg0->unk14->unk6 = state->unk4 + sample * state->unk10;
    arg0->unk14->unk7 = state->unk8 + sample * state->unk14;
    state->unk18 += state->unk1C * D_800BE9A4;
    state->unk18 = func_15144B68(state->unk18);
    return 1;
}

struct225 *func_15162740(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7) {
    struct225 *temp_v0;
    Header header;
    f32 src[8];

    if (arg1 >= 24) {
        return 0;
    }

    src[0] = D_800A67C0[arg1];
    src[1] = D_800A6760[arg1];
    src[2] = D_800A6820[arg1];
    src[3] = 1.0f;
    src[4] = 0.0f;
    src[5] = 10.0f;
    src[6] = D_800A6AF8;
    src[7] = 127.0f;

    header.unk0 = arg3;
    header.unk1 = arg5;
    header.unk2 = arg4;
    header.unk4 = arg2;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg6, arg7);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

struct225 *func_1516284C(Header *header, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6, s32 offset, u8 arg8, u8 arg9, s32 argA) {
    struct225 *temp_v0;
    f32 src[8];

    if (arg8 >= 0x18) {
        return 0;
    }

    src[0] = D_800A67C0[arg8];
    src[1] = D_800A6760[arg8];
    src[2] = D_800A6820[arg8];
    src[3] = 1.0f;
    src[4] = 0.0f;
    src[5] = 10.0f;
    src[6] = D_800A6AFC;
    src[7] = 127.0f;
    temp_v0 = func_151602C0(header, arg1, 0, arg2, arg3, arg4, arg5, arg6, offset + sizeof(src), arg9, argA);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}
/* Original assembly: asm/nonmatchings/game_18D770/func_1516295C.s. */
struct225 *func_1516295C(struct226 *owner, u8 selector, u8 kind, u8 flags, s16 duration, s8 callback, s8 tag0, s8 tag1, s8 tag2, s8 tag3, s32 extraSize, u8 priority, s32 category) {
    struct225 *record;
    StageThresholdPayload1516295C src;

    if (selector >= 5) {
        return NULL;
    }
    src.unk25 = tag0;
    src.unk26 = tag1;
    src.unk27 = tag2;
    src.unk28 = tag3;
    src.unk0 = D_800A6880[selector];
    src.unk4 = D_800A6894[selector];
    src.unk8 = D_800A6880[selector] - D_800A6894[selector];
    src.unkC = D_800A68A8[selector];
    src.unk10 = D_800A68BC[selector];

    /* Accumulate each threshold from the same base, preserving single-precision addition order. */
    src.unk14 = D_800A68BC[selector] + D_800A68D0[selector];
    src.unk18 = D_800A68BC[selector] + D_800A68D0[selector] + D_800A68E4[selector];
    src.unk1C = D_800A68BC[selector] + D_800A68D0[selector] + D_800A68E4[selector] + D_800A68D0[selector];
    if (src.unkC < D_800A68BC[selector]) {
        src.unk24 = 0;
    } else if (src.unkC < src.unk14) {
        src.unk24 = 1;
    } else if (src.unkC < src.unk18) {
        src.unk24 = 2;
    } else if (src.unkC < src.unk1C) {
        src.unk24 = 3;
    } else {
        src.unk24 = 4;
    }
    src.header.unk0 = flags;
    src.header.unk1 = callback;
    src.header.unk2 = duration;
    src.header.unk4 = kind;
    src.unk20 = 1.0f / D_800A68D0[selector];
    record = func_1516037C(&src.header, owner, (s32)((u32)extraSize + 0x30u), priority, category);
    if (record != NULL) {
        memcpy(&record->unk18, &src, 0x30);
    }
    return record;
}
// s32 func_1516295C(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, s8 arg6, s8 arg7, s8 arg8, s8 arg9, s32 argA, u8 argB, s32 argC) {
//     struct225 *temp_v0;
//     Header header;
//     struct238 src;
//
//     f32 temp_f0;
//     f32 temp_f12;
//     f32 temp_f16;
//     f32 temp_f18;
//     f32 temp_f2;
//     f32 temp_f8;
//
//     if (arg1 >= 5) {
//         return 0;
//     }
//
//     temp_f2 = D_800A6880[arg1];
//     temp_f12 = D_800A6894[arg1];
//     temp_f8 = D_800A68A8[arg1];
//     temp_f0 = D_800A68BC[arg1];
//     temp_f18 = D_800A68D0[arg1];
//     temp_f16 = D_800A68E4[arg1] ;
//
//     src.unk0 = temp_f2; // sp30
//     src.unk4 = temp_f12;
//     src.unk8 = temp_f2 - temp_f12;
//     src.unkC = temp_f8;
//     src.unk10 = temp_f0;
//     src.unk14 = temp_f18 + temp_f0;
//     src.unk18 = temp_f18 + temp_f0 + temp_f16;
//     src.unk1C = temp_f18 + temp_f0 + temp_f16 + temp_f18;
//
//     src.unk25 = arg6;
//     src.unk26 = arg7;
//     src.unk27 = arg8;
//     src.unk28 = arg9;
//
//     if (src.unkC < temp_f0) {
//         src.unk24 = 0;
//     } else if (src.unkC < src.unk14) {
//         src.unk24 = 1;
//     } else if (src.unkC < src.unk18) {
//         src.unk24 = 2;
//     } else if (src.unkC < src.unk1C) {
//         src.unk24 = 3;
//     } else {
//         src.unk24 = 4;
//     }
//
//     header.unk0 = arg3;
//     header.unk1 = arg5;
//     header.unk2 = arg4;
//     header.unk4 = arg2;
//
//     src.unk20 = 1.0f / temp_f18;
//
//     temp_v0 = func_1516037C(&header, arg0, argA + 0x30, argB, argC);
//     if (temp_v0 != NULL) {
//         memcpy(&temp_v0->unk18, &src, 0x30);
//     }
//     return temp_v0;
// }

extern void (*D_8008B364[])(struct239 *);

s32 func_15162B28(struct225 *record) {
    StageThresholdPayload1516295C *state;
    struct226 **owner;
    u8 previous;
    u8 stage;
    s32 tag;
    f32 scale;

    state = (StageThresholdPayload1516295C *)&record->unk18;
    owner = &record->unk14;
    previous = (u8)state->unk24;
    /* Hold the low value, rise, hold the high value, then fall. */
    if (state->unkC < state->unk10) {
        ((u8 *)*owner)[0x2F] = state->unk4;
        state->unk24 = 0;
    } else if (state->unkC < state->unk14) {
        scale = (state->unkC - state->unk10) * state->unk20;
        ((u8 *)*owner)[0x2F] = state->unk4 + state->unk8 * scale;
        state->unk24 = 1;
#if defined(__sgi) && !defined(__GNUC__)
        /* Finish the ramp conversion and restore FCSR before the stage reload. */
reloadRisingStage:
#endif
        stage = *(volatile u8 *)&state->unk24;
        goto dispatch;
    } else if (state->unkC < state->unk18) {
        ((u8 *)*owner)[0x2F] = state->unk0;
        state->unk24 = 2;
    } else {
        scale = 1.0f - (state->unkC - state->unk18) * state->unk20;
        ((u8 *)*owner)[0x2F] = state->unk4 + state->unk8 * scale;
        state->unk24 = 3;
    }
    stage = (u8)state->unk24;
dispatch:
    if (previous != stage) {
        switch (stage) {
            case 0: tag = state->unk25; break;
            case 1: tag = state->unk26; break;
            case 2: tag = state->unk27; break;
            case 3: tag = state->unk28; break;
            default: tag = -1; break;
        }
        if (tag != -1) {
            D_8008B364[tag]((struct239 *)record);
        }
    }
    state->unkC += D_800BE9A4;
    /* Equality keeps the final sample until the next tick. */
    while (state->unkC > state->unk1C) {
        state->unkC -= state->unk1C;
    }
    return 1;
}

void func_15162EF8(struct239 *arg0) {
    s8 sp1C[9]; // FIXME: what size should this be?
    struct240 *temp_v0;

    temp_v0 = func_151149AC(arg0->unk48);
    if (temp_v0 != NULL) {
        temp_v0->unk7C |= 1;
    }
    sp1C[0] = arg0->unk12 - 21;
    func_151403A8(&sp1C, 36);
}

void func_15162F50(struct239 *arg0) {
    s8 sp1C[9]; // FIXME: what size should this be?
    struct240 *temp_v0;

    temp_v0 = func_151149AC(arg0->unk48);
    if (temp_v0 != NULL) {
        temp_v0->unk7C &= ~1;
    }
    sp1C[0] = arg0->unk12 - 21;
    func_151403A8(&sp1C, 37);
}

struct225 *func_15162FAC(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7) {
    struct225 *temp_v0;
    Header header;
    struct241 src;

    if (arg1 >= 3) {
        return NULL;
    }

    src.unk0 = 0.0f;
    src.unk4 = D_800A68F8[arg1];
    src.unk8 = 0.0f;
    src.unk14 = 0;
    src.unk20 = 0.0f;
    src.unkC = D_800A6904[arg1];
    src.unk10 = D_800A6910[arg1];
    src.unk24 = D_800A6934[arg1];
    src.unk28 = D_800A6940[arg1];
    src.unk2C = D_800A694C[arg1];
    src.unk18 = D_800A691C[arg1];
    src.unk1C = D_800A6928[arg1];
    src.unk30 = D_800A6958[arg1];

    header.unk0 = arg3;
    header.unk1 = arg5;
    header.unk2 = arg4;
    header.unk4 = arg2;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg6, arg7);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

s32 func_151EF610(void);

/* Update the burst timer and decay the output between pulses. */
s32 func_151630F4(struct225 *record) {
    struct241 *state;
    s32 ticks;
    volatile s32 savedOffset;
    volatile s32 savedScale;

    state = (struct241 *)&record->unk18;
    if (((u8 *)record->unk14)[9] == 1) {
        return 1;
    }
    /* Publish the current byte before applying one decay step per tick. */
    ((u8 *)record->unk14)[0x2F] = (u32)state->unk0;
    ticks = D_800BE9E4;
    while (ticks != 0) {
        state->unk0 -= state->unk0 * state->unk4;
        ticks--;
    }
    if (state->unk14 > 0) {
        state->unk20 -= D_800BE9A4;
        if (state->unk20 < 0.0f) {
            state->unk0 = func_150ADA68() * state->unk30 + state->unk2C;
            state->unk20 = func_150ADA68() * state->unk28 + state->unk24;
            /* Retail writes both stack locals before querying the status flags.
             * Neither local is a pointer argument to func_1000E770. */
            ticks = func_151EF610() % 1200 + state->unk14 * 800 - 2400;
            savedScale = 60 - state->unk14 * 10;
            savedOffset = ticks;
            func_1000E770(0, 0);
            state->unk14--;
        }
    } else {
        state->unk8 -= D_800BE9A4;
        if (state->unk8 < 0.0f) {
            state->unk14 = (u32)func_150ADA20() % (state->unk1C + 1) + state->unk18;
            state->unk20 = 0.0f;
            state->unk8 = func_150ADA68() * state->unk10 + state->unkC;
        }
    }
    return 1;
}
struct225 *func_15163414(Header *header, f32* arg1, f32* arg2, f32* arg3, s8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 argA, u8 argB, s32 argC, u8 argD, s32 argE) {
    struct225 *temp_v0;
    struct245 data;
    Header2 header2;

    data.unk0 = arg1;
    data.unk4 = arg2;
    data.unk8 = arg3;
    data.unkC = arg4;
    data.unkD = arg5;

    header2.unk0 = *arg1;
    header2.unk4 = *arg2;
    header2.unk8 = *arg3;

    temp_v0 = func_151602C0(header, &header2, arg6, arg7, arg8, arg9, argA, argB, argC + sizeof(data), argD, argE);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &data, sizeof(data));
    }
    return temp_v0;
}
s32 func_15163504(struct225 *arg0) {
    s32 ret = 1;

    arg0->unk14->unkE = (s16)(s32)*(f32 *)arg0->unk18;
    arg0->unk14->unk10 = (s16)(s32)**(f32 **)&arg0->unk1C;
    arg0->unk14->unk12 = (s16)(s32)*(f32 *)arg0->unk20;
    if (*(volatile s8 *)&arg0->unk24 != -1) {
        return D_8008B36C[*(volatile s8 *)&arg0->unk24]();
    }
    return ret;
}

void func_151635A8(struct225 *object, s32 value, u8 flag) {
    s32 (* volatile *callbacks)(struct225 *, s32, u8) = D_8008B370;
    volatile struct225 *selector = object;

    /* Retail reads the selector and the callback again after the null check. */
    if (callbacks[selector->unk25] != NULL) {
        callbacks[selector->unk25](object, value, flag);
    }
}

struct225 *func_15163604(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7) {
    struct225 *temp_v0;
    Header header;
    f32 src[4];

    if (arg1 < 0) {
        return 0;
    }
    if (arg1 >= 14) {
        return 0;
    }

    src[0] = D_800A6964[arg1];
    src[1] = D_800A699C[arg1];
    src[2] = func_150ADA68() * D_800A6B00;
    src[3] = D_800A69D4[arg1];

    header.unk0 = arg4;
    header.unk1 = 1;
    header.unk2 = arg3;
    header.unk4 = arg2;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg6, arg7);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

s32 func_15163704(struct225 *arg0) {
    struct227 *temp_v0;
    f32 tmp;
    s32 pad1;

    temp_v0 = &arg0->unk18;
    tmp = sinf(temp_v0->unk8);
    arg0->unk14->unk2F = temp_v0->unk0 + (temp_v0->unk4 * tmp);

    temp_v0->unk8 += temp_v0->unkC * D_800BE9A4;
    temp_v0->unk8 = func_15144B68(temp_v0->unk8);

    if (temp_v0->unk8 > D_800A6B04) {
        return 0;
    }
    return 1;
}

void func_1516381C(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    Header tmp;
    tmp.unk0 = 0;
    tmp.unk1 = -1;
    tmp.unk2 = 300;
    tmp.unk4 = arg1;
    func_1516037C(&tmp, arg0, 0, arg2, arg3);
}

void func_1516387C(s32 arg0, u8 arg1, s8 arg2, s16 arg3, u8 arg4, s32 offset, u8 arg6, s32 arg7) {
    Header tmp;
    tmp.unk0 = arg1;
    tmp.unk1 = arg2;
    tmp.unk2 = arg3;
    tmp.unk4 = arg4;

    func_1516037C(&tmp, arg0, offset, arg6, arg7);
}
/* Non-matching C placeholders for asm/nonmatchings/game_18D770/func_151638E0.s. */
void func_15187FC0(s32 index, u32 *vector);
void func_15188010(s32 index, f32 *value);
typedef struct {
    s32 index;
    f32 base;
    f32 scale;
} GameScalarSample;

/* Sample the live scalar record and publish its affine byte value. */
s32 func_151638E0(struct225 *state) {
    GameScalarSample *record;
    u32 vector[3];
    /* The scalar getter writes this slot only for a valid index. */
    f32 factor;
    record = (GameScalarSample *)&state->unk18;
    func_15187FC0(record->index, vector);
    func_15188010(record->index, &factor);
    state->unk14->unk2F = (u8)(record->base + record->scale * factor);
    return 1;
}
s32 func_151639D0(struct225 *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x27) {
        arg0->unk14->unk9 = 1;
    } else if (arg2 == 0x28) {
        arg0->unk14->unk9 = 0;
    }
}

void func_15163A18(struct225 *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x27) {
        arg0->unk14->unk9 = 0;
    } else if (arg2 == 0x28) {
        arg0->unk14->unk9 = 1;
    }
}

struct225 *func_15163A60(u8 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0_2;
    Header header;
    f32 tmp1[4];
    struct226 *temp_v0;
    Header2 header2;

    temp_v0 = func_151149AC(arg0); // maybe different types?
    if (temp_v0 == 0) {
        return 0;
    }
    tmp1[0] = D_800A6964[6]; // D_800A697C
    tmp1[1] = D_800A699C[6]; // D_800A69B4
    tmp1[2] = func_150ADA68() * D_800A6B08;
    tmp1[3] = D_800A69D4[6]; // D_800A69EC;

    header2.unk0 = temp_v0->unk10;
    header2.unk4 = temp_v0->unk12;
    header2.unk8 = temp_v0->unk14;

    header.unk0 = 2;
    header.unk1 = 17;
    header.unk2 = 300;
    header.unk4 = 5;

    temp_v0_2 = func_151602C0(&header, &header2, D_800A6964[6], 0, 0xFF, 0, 0xFF, 0, 20, arg1, arg2);
    if (temp_v0_2 != 0) {
        memcpy(&temp_v0_2->unk18, &tmp1, 16);
        memcpy(&temp_v0_2->unk28, &temp_v0, 4);
    }
    return temp_v0_2;
}

s32 func_15163B98(struct230 *arg0) {
    struct228* tmp;
    if (func_1516065C(arg0) == 0) {
        return 0;
    } else {
        tmp = arg0->unk28;
        if (tmp->unk6E == 1) {
            return 0;
        } else {
            return 1;
        }
    }
}

struct225 *func_15163BE8(s32 arg0, u8 arg1, s32 arg2) {
    struct225 *temp_v0;
    f32 src[4];

    src[0] = D_800A6964[6];
    src[1] = D_800A699C[6];
    src[2] = func_150ADA68() * D_800A6B0C;
    src[3] = D_800A69D4[6];

    temp_v0 = func_15160A58((u8 *)arg0, 1, &D_800A6A0C, 2, 300, 100, 0, 0xFF, 0, 0xFF, 0, 0, sizeof(src), 1, arg1, arg2);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk30, &src, sizeof(src));
    }
    return temp_v0;
}

s32 func_15163CD0(struct225 *arg0) {
    func_15163CF8(&arg0->unk30, arg0);
    return 1;
}

void func_15163CF8(struct227 *arg0, struct225 *arg1) {
    f32 tmp = sinf(arg0->unk8);
    arg1->unk14->unk2F = arg0->unk0 + (arg0->unk4 * tmp);
    arg0->unk8 = arg0->unk8 + (arg0->unkC * D_800BE9A4);
    arg0->unk8 = func_15144B68(arg0->unk8);
}

void func_15163DEC(struct225 *arg0, struct228 *arg1) {
    arg1->unk10 = arg1->unk10 - D_800BE9A4;
    if (arg1->unk10 < 0.0f) {
        arg1->unk10 = func_150ADA68() * arg1->unk14;
        if ((func_150ADA20() & 3) != 0) {
            arg1->unkC = (func_150ADA68() * (arg1->unk0 - arg1->unk4)) + arg1->unk4;
        } else {
            arg1->unkC = (func_150ADA68() * (arg1->unk8 - arg1->unk0)) + arg1->unk0;
        }
    }
    arg1->unk1C += (arg1->unkC - arg1->unk1C) * arg1->unk18;
    arg0->unk14->unk2F = arg1->unk1C;
}

s32 func_15163F50(struct225 *arg0, struct225 *arg1) {
    struct127 *temp_v1;

    temp_v1 = arg1->unk0;
    if (temp_v1->interaction_state == 0) {
        return 0;
    }
    if (temp_v1->id == 0xFF) {
        return 0;
    }
    if (temp_v1->unique_id != arg1->unk4) {
        return 0;
    }
    arg0->unk14->unkE = temp_v1->x_position;
    arg0->unk14->unk10 = temp_v1->y_position;
    arg0->unk14->unk12 = temp_v1->z_position;
    return 1;
}

/* Apply an identity event, or delegate it through the owner's subtype table. */
void func_15163FEC(void *owner, void *event, u8 kind) {
    OwnerIdentityState *current;
    OwnerIdentityState *identity;
    OwnerIdentityCallback callback;
    u32 key;

    current = (OwnerIdentityState *)((u8 *)owner + 0x18);
    if (kind == 0) {
        identity = event;
        key = identity->key;
        if ((key == current->key) || (identity->tag == current->tag)) {
            func_1516972C((struct102 *)owner);
        }
    } else if (kind == 0x2D) {
        OwnerIdentityEvent *replacement = event;
        if ((key = replacement->first) == current->key) {
            current->key = replacement->second;
            current->tag = replacement->secondTag;
        } else if (current->key == replacement->second) {
            current->key = key;
            current->tag = replacement->firstTag;
        }
    } else {
        callback = ((OwnerIdentityCallback *)D_8008B374)[*((u8 *)owner + 0x2d)];
        if (callback != NULL) {
            callback(owner, event, kind);
        }
    }
}

/* Event 0x29 accepts an owner match or either recorded identity byte. */
void func_151640C0(void *volatile object, void *event, u8 kind) {
    OwnerIdentityState *source;
    u32 owner;
    u8 *base;
    u32 sourceOwner;
    u8 sourceId;
    u8 targetId;

    if (kind == 0x29) {
        source = *(OwnerIdentityState **)((u8 *)event + 4);
        base = object;
        sourceOwner = source->key;
        base += 0x18;
        owner = ((OwnerIdentityState *)base)->key;
        targetId = ((OwnerIdentityState *)base)->tag;
        sourceId = source->tag;
        if (owner == sourceOwner || targetId == sourceId || sourceId == ((u8 *)owner)[0x3B]) {
            func_1516972C(object);
        }
    }
}

/* Apply an identity event, or delegate it through the owner's subtype table. */
void func_15164134(void *owner, void *event, u8 kind) {
    OwnerIdentityState *current;
    OwnerIdentityState *identity;
    OwnerIdentityCallback callback;
    u32 key;

    current = (OwnerIdentityState *)((u8 *)owner + 0x18);
    if (kind == 0) {
        identity = event;
        key = identity->key;
        if ((key == current->key) || (identity->tag == current->tag)) {
            func_1516972C((struct102 *)owner);
        }
    } else if (kind == 0x2D) {
        OwnerIdentityEvent *replacement = event;
        if ((key = replacement->first) == current->key) {
            current->key = replacement->second;
            current->tag = replacement->secondTag;
        } else if (current->key == replacement->second) {
            current->key = key;
            current->tag = replacement->firstTag;
        }
    } else {
        callback = ((OwnerIdentityCallback *)D_8008B37C)[*((u8 *)owner + 0x3d)];
        if (callback != NULL) {
            callback(owner, event, kind);
        }
    }
}
struct225 *func_15164208(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    struct225 *temp_v0;
    Header header;
    struct243 src;

    src.unk0 = 0.0f;
    src.unk4 = arg1;

    header.unk0 = 0;
    header.unk1 = 20;
    header.unk2 = 300;
    header.unk4 = 39;

    temp_v0 = func_1516037C(&header, arg0, sizeof(src), arg2, arg3);
    if (temp_v0 != NULL) {
        memcpy(&temp_v0->unk18, &src, sizeof(src));
    }
    return temp_v0;
}

s32 func_1516429C(struct237 *arg0) {
    arg0->unk14->unk2F = arg0->unk18.unk0;
    arg0->unk18.unk0 = arg0->unk18.unk0 - (arg0->unk18.unk0 * D_800A6B10);
    return 1;
}

// what structs?
void func_1516434C(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *dst = arg0 + 0x18;

    if ((arg2 == 0x33) && (arg1[4] == dst[4])) {
        *(f32 *)dst = *(f32 *)arg1;
        (*(u8 **)(arg0 + 0x14))[5] = arg1[5];
        (*(u8 **)(arg0 + 0x14))[6] = arg1[6];
        (*(u8 **)(arg0 + 0x14))[7] = arg1[7];
    }
}

void func_151643A8(struct225 *arg0, s32 arg1, u8 arg2) {
    struct227 *tmp;
    tmp = &arg0->unk18;
    if (arg2 == 64) {
        tmp->unk24 |= 1;      // force odd?
    } else if (arg2 == 65) {
        tmp->unk24 &= 0xFFFE; // force even?
    }
}

s32 func_151643F8(struct225 *arg0) {
    func_1516441C(arg0, (struct227 *)&arg0->unk18);
    return 1;
}

void func_1516441C(struct225 *arg0, struct227 *arg1) {
    struct17 *src;
    struct17 *dst;
    struct17 output;

    src = (struct17 *)arg1;
    dst = &output;
    func_15145CD0(*(u8 **)&arg1->unkC, &src, &dst, 1);
    arg0->unk14->unkE = (s16)output.unk0;
    arg0->unk14->unk10 = (s16)output.unk4;
    arg0->unk14->unk12 = (s16)output.unk8;
}
s32 func_151644A8(ActorMatrixPositionState *state) {
    f32 angleScale;
    struct17 *vector;

    vector = state->angleFactors;
    angleScale = state->angleScale;
    func_151644F4(state, &state->translation, state->height,
                  vector->unk0 * angleScale, vector->unk8 * angleScale);
    return 1;
}
/* Rotate and translate the vertical point, then publish actor coordinates.
 * Height and both angle arguments use the original o32 floating-value ABI. */
void func_151644F4(ActorMatrixPositionState *owner, struct17 *translation, f32 height,
                   f32 angleX, f32 angleZ) {
    f32 point[3];
    f32 matrix[4][4];
    func_150A8050(matrix, angleX, 0.0f, angleZ);
    matrix[3][0] = translation->unk0;
    matrix[3][1] = translation->unk4;
    matrix[3][2] = translation->unk8;
    func_150A7960(matrix, 0.0f, height, 0.0f, &point[0], &point[1], &point[2]);
    owner->actor->unkE = point[0];
    owner->actor->unk10 = point[1];
    owner->actor->unk12 = point[2];
}
/* Apply the category-specific mode transition and restore the matching colors. */
void func_151645C4(u8 enabled) {
    D_800DCDD0 = enabled;
    if (enabled) {
        switch (D_800BE9F0) {
            case 0xB:
                func_1511172C(4);
                return;

            case 6:
                func_1515F170(10, 1);
                func_1511172C(4);
                /* fall through */
            case 0x39:
                CATEGORY_MODE_TINT.unk0 = D_800886F0.unk0;
                CATEGORY_MODE_TINT.unk1 = D_800886F0.unk1;
                CATEGORY_MODE_TINT.unk2 = D_800886F0.unk2;
                D_800B0DF0->unk5 = D_800886F4.unk0;
                D_800B0DF0->unk6 = D_800886F4.unk1;
                D_800B0DF0->unk7 = D_800886F4.unk2;
                break;
            case 7:
            case 0xC:
                break;
            default:
                return;
        }
    } else {
        switch (D_800BE9F0) {
            case 6:
                func_1515F170(10, 0);
                /* fall through */
            case 7:
            case 0xC:
            case 0x39:
                func_1511172C(6);
                CATEGORY_MODE_TINT.unk0 = D_800886F8.unk0;
                CATEGORY_MODE_TINT.unk1 = D_800886F8.unk1;
                CATEGORY_MODE_TINT.unk2 = D_800886F8.unk2;
                D_800B0DF0->unk5 = 0xFF;
                D_800B0DF0->unk6 = 0xFF;
                D_800B0DF0->unk7 = 0xFF;
                break;
            case 0xB:
                func_1511172C(6);
                return;
            case 0x29:
                func_1511172C(1);
                break;
            default:
                return;
        }
    }
}
