#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void *func_1502B5C8(s32 *size, u32 depth, ...);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} ThreeWordCopy;

typedef struct {
    s32 value;
} OneWordCopy;

typedef struct ReleaseChainNode ReleaseChainNode;
struct ReleaseChainNode {
    u8 retained[0x2A];
    s8 releaseKind;
    u8 pad2B;
    void *owner;
    u8 pad30[4];
    u8 payload[12];
    ReleaseChainNode *next;
};
typedef struct {
    u8 retained[0x10];
    void *listOwner;
    u8 pad14[9];
    u8 releaseKind;
    u8 pad1E[6];
    ReleaseChainNode *head;
} ReleaseChainOwner;
typedef void (*ReleaseOwnerCallback)(ReleaseChainOwner *);
typedef void (*ReleaseNodeCallback)(ReleaseChainNode *, void *);
extern ReleaseOwnerCallback D_8008FC5C[];
extern ReleaseNodeCallback D_8008FC48[];
void func_1516972C(struct102 *);
void func_1514EDF0(s32, u8 *);

/* Generated placeholder declarations. */

struct224 *func_151D2F00(void *header, s32 extraBytes, u8 channel, s32 context);
typedef struct {
    u8 retained00[0x10];
    struct127 *actor;
    u8 actorIdentifier;
    u8 retained15;
    s16 lifetime;
    u8 flags;
    s8 update, beginAttachment, endAttachment, expired;
} LifecycleRecord151D2F90;
typedef void (*LifecycleAction151D2F90)(LifecycleRecord151D2F90 *);
typedef s32 (*LifecycleUpdate151D2F90)(LifecycleRecord151D2F90 *);
extern LifecycleAction151D2F90 D_8008FC50[], D_8008FC54[], D_8008FC58[];
extern LifecycleUpdate151D2F90 D_8008FC4C[];

void func_151D2F90(struct102 *);
void func_151D3130(void *ownerData);
void func_151D324C(struct224 *, struct223 *, u8);
/* End generated placeholder declarations. */

void func_151D3354(struct224 *arg0);
void func_151D3308(struct224 *arg0);
struct224 *func_15167A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5);

void func_151D2AB0(s32 arg0) {
    u32 tmp;

    D_800E0950[arg0] = D_800E0950[arg0] + 1;

    if (D_800E0950[arg0] < 2) {
        D_800E0990[arg0] = (s32)func_1502B5C8((s32 *)&tmp, 2, 9, D_800AB140[arg0]);
        D_800E0968[arg0] = tmp >> 4;
    }
}

void func_151D2B4C(s32 arg0) {
    if (D_800E0950[arg0] != 0) {
        D_800E0950[arg0] = D_800E0950[arg0] - 1;
        if (D_800E0950[arg0] == 0) {
            func_100043B4(D_800E0990[arg0], 4);
        }
    }
}

/* Attach a 36-byte link descriptor and a world-space point to the new effect. */
struct224 *func_151D2BA4(void *descriptor, struct17 *position, s32 arg2, u8 arg3, s32 arg4) {
    struct224 *tmp = func_15167A68(0x3D, arg4, arg2 + 0x48, 1, arg3, 1);

    if (tmp == NULL) {
        return NULL;
    }

    memcpy(&tmp->unk10, descriptor, 36);
    *(ThreeWordCopy *)&tmp->unk34 = *(ThreeWordCopy *)position;

    func_151D3308(tmp);
    return tmp;
}



#ifdef __GNUC__
#define EFFECT_UPDATE_ALIAS __attribute__((__may_alias__))
#else
#define EFFECT_UPDATE_ALIAS
#endif
typedef struct EFFECT_UPDATE_ALIAS {
    u8 pad00[0x10];
    struct127 *actor;
    u8 actorId;
    u8 pad15[3];
    f32 point[3];
    u8 matrixIndex;
    u8 pad25;
    s16 timer;
    u8 flags;
    s8 updateKind;
    s8 releaseKind;
    u8 pad2b;
    void *child;
    u8 pad30[4];
    u32 output[3];
} LinkedEffect151D2C40;
typedef struct EFFECT_UPDATE_ALIAS {
    u32 a, b, c;
} LinkedEffectWords151D2C40;
typedef s32 (*LinkedEffectUpdate151D2C40)(LinkedEffect151D2C40 *, f32 *);
extern LinkedEffectUpdate151D2C40 D_8008FC40[];
void func_15143134(f32 *, f32 *, u8 *);


/* Update a linked actor effect, expiring or dispatching its callbacks. */
void func_151D2C40(LinkedEffect151D2C40 *effect) {
    struct127 *actor;
    f32 point[3];
    s8 kind;

    actor = effect->actor;
    if (!actor->interaction_state || actor->id == 255 || actor->unique_id != effect->actorId ||
        !actor->unk1D4 || (actor->unk74 & 15) == 15) {
        func_1516972C((struct102 *)effect);
        return;
    }
    func_15143134(effect->point, point, (u8 *)actor->unk1D4 + (effect->matrixIndex << 6));
    if (effect->flags & 1) {
        effect->timer = (s16)((u32)(s32)effect->timer - (u32)D_800BE9E4); /* Match retail's wrapping subtraction. */
        if (effect->timer < 0) {
            kind = effect->releaseKind;
            if (kind != -1) {
                D_8008FC48[kind]((ReleaseChainNode *)effect, point);
            }
            effect->child = 0;
            func_1516972C((struct102 *)effect);
            return;
        }
    }
    kind = effect->updateKind;
    if (kind != -1 && !D_8008FC40[kind](effect, point)) {
        func_1516972C((struct102 *)effect);
        return;
    }
    /* Copy the transformed point without changing its float bit patterns. */
    *(LinkedEffectWords151D2C40 *)&effect->output[0] = *(LinkedEffectWords151D2C40 *)point;
}


void func_151D2DAC(struct102 *arg0) {
    func_151D3354(arg0);
}

void func_151D2DCC(struct102 *arg0) {
    struct102 *tmp = arg0;

    func_151D2DAC(tmp);

    if (tmp->unk2C != 0) {
        func_1516972C(tmp->unk2C);
    }
    func_15169804(tmp);
}

void func_151D2E14(struct102 *arg0) {
    struct102 *tmp = arg0;

    func_151D2DAC(tmp);

    if (tmp->unk2C != 0) {
        func_1516979C(tmp->unk2C);
    }
    func_15169824(tmp);
}

void func_151D2E5C(struct16 *owner, struct223 *event, u8 command) {
    s32 leftId;
    s32 rightId;
    u8 currentSelector;
    u8 eventSelector;

    if (command == 0) {
        leftId = owner->unk10;
        rightId = event->unk0;
        currentSelector = owner->unk14;
        eventSelector = event->unk4.ub;
        if ((leftId == rightId) || (currentSelector == eventSelector)) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        /* Replace the matching endpoint and its selector as a pair. */
        leftId = event->unk0;
        if (leftId == (s32)owner->unk10) {
            owner->unk10 = event->unk4.w;
            owner->unk14 = event->unk9;
        } else if ((s32)owner->unk10 == event->unk4.w) {
            owner->unk10 = leftId;
            owner->unk14 = event->unk8;
        }
    }
}

struct224 *func_151D2F00(void *header, s32 extraBytes, u8 channel, s32 context) {
    struct224 *record = func_15167A68(0x3E, context, extraBytes + 0x30, 1, channel, 1);

    if (record == NULL) {
        return NULL;
    }
    memcpy(&record->unk10, header, 0x10);
    record->unk20 = 0;
    record->unk24 = 0;
    record->unk28 = 0;
    *(u8 *)((u8 *)record + 0x18) &= ~2;
    return record;
}

/* Validate the owner, update attachment/lifetime state, then dispatch callbacks. */
void func_151D2F90(struct102 *recordData) {
    LifecycleRecord151D2F90 *record = (void *)recordData;
    struct127 *actor = record->actor;
    u8 wasAttached = record->flags & 2;
    u8 isAttached;
    if (actor->interaction_state == 0 || actor->id == 255 ||
        actor->unique_id != record->actorIdentifier) {
        func_1516972C((struct102 *)record);
        return;
    }
    if (actor->unk1D4 != NULL && (actor->unk74 & 15) != 15) {
        record->flags |= 2;
    } else {
        record->flags &= ~2;
    }
    if (record->flags & 1) {
        record->lifetime -= (u32)D_800BE9E4;
        if (record->lifetime < 0) {
            if (record->expired != -1) {
                D_8008FC58[record->expired](record);
            }
            func_1516972C((struct102 *)record);
            return;
        }
    }
    isAttached = record->flags & 2;
    if (wasAttached != isAttached) {
        if (isAttached) {
            D_8008FC50[record->beginAttachment](record);
        } else {
            D_8008FC54[record->endAttachment](record);
        }
    }
    if (record->update != -1 && D_8008FC4C[record->update](record) == 0) {
        func_1516972C((struct102 *)record);
    }
}


/* Notify the owner and release its child chain using links captured before callbacks.
 * Finally detach the owner key from the referenced object's list. */
void func_151D3130(void *ownerData) {
    ReleaseChainOwner *owner = ownerData;
    ReleaseChainNode *node;
    ReleaseChainNode *next;
    ReleaseOwnerCallback callback;
    ReleaseNodeCallback *callbacks;
    s32 skipKind;

    callback = D_8008FC5C[owner->releaseKind];
    if (callback != NULL) {
        callback(owner);
    }
    node = owner->head;
    callbacks = D_8008FC48;
    skipKind = -1;
    if (node != NULL) {
        do {
            s32 kind = node->releaseKind;
            next = node->next;
            if (skipKind != kind) {
                callbacks[kind](node, node->payload);
            }
            node->owner = NULL;
            func_1516972C((struct102 *)node);
            node = next;
        } while (next != NULL);
    }
    func_1514EDF0((s32)owner, (u8 *)owner->listOwner);
}

void func_151D31F4(struct102 *arg0) {
    func_151D3130(arg0);
    func_15169804(arg0);
}

void func_151D3220(struct102 *arg0) {
    func_151D3130(arg0);
    func_15169824(arg0);
}

#include "structs.h"
typedef void (*ObjectEventCallback)(struct224 *, struct223 *, u8);
extern ObjectEventCallback D_8008FC64[];
void func_151D33FC(struct224 *, struct223 *);

/* Retarget object references, then dispatch using the selector after the release check. */
void func_151D324C(struct224 *object, struct223 *event, u8 command) {
    s32 first;
    if (command == 0) {
        func_151D33FC(object, event);
        /* Keep the release check separate from the shared callback lookup in IDO. */
        goto releaseChecked;
releaseChecked:
        ;
    } else if (command == 0x2D) {
        first = event->unk0;
        if (first == object->unk10) {
            object->unk10 = event->unk4.w;
            object->unk14 = event->unk9;
        } else if (object->unk10 == event->unk4.w) {
            object->unk10 = first;
            object->unk14 = event->unk8;
        }
    }
    if (D_8008FC64[((u8 *)object)[0x1D]] != NULL) {
        D_8008FC64[((u8 *)object)[0x1D]](object, event, command);
    }
}

void func_151D3308(struct224 *arg0) {
    struct224 *temp_v0;
    struct224 *temp_v1;

    temp_v0 = arg0->unk30;
    if (temp_v0 != 0) {
        arg0->unk40 = temp_v0->unk24;
        temp_v1 = temp_v0->unk24;
        if (temp_v1 != 0) {
            temp_v1->unk44 = arg0;
        } else {
            temp_v0->unk28 = arg0;
        }
        arg0->unk44 = 0;
        temp_v0->unk24 = arg0;
        temp_v0->unk20 += 1;
        arg0->unk30 = temp_v0;
    }
}

void func_151D3354(struct224 *arg0) {
    struct224 *temp_v0;
    struct224 *temp_v1;
    struct224 *temp_v2;

    if (arg0->unk30) {
        temp_v0 = arg0->unk30;
        if (temp_v1 = arg0->unk44) {
            temp_v1->unk40 = arg0->unk40;
        } else {
            temp_v0->unk24 = arg0->unk40;
        }

        if (temp_v2 = arg0->unk40) {
            temp_v2->unk44 = arg0->unk44;
        } else {
            temp_v0->unk28 = arg0->unk44;
        }

        temp_v0->unk20 -= 1;
    }
}

void func_151D33B8(struct224 *arg0) {
    while (arg0->unk20 > 0) {
        func_1516972C(arg0->unk24);
    };
}

void func_151D33FC(struct224 *arg0, struct223 *arg1) {
    s32 tmp0;
    s32 tmp1;
    s32 tmp2;
    s32 tmp3;

    tmp0 = arg0->unk10;
    tmp1 = arg0->unk14;
    tmp2 = arg1->unk4.ub;
    tmp3 = arg1->unk0;
    if ((tmp0 == tmp3) || (tmp2 == tmp1)) {
        func_1516972C(arg0);
    }
}

void func_151D343C(s32 arg0, u8 arg1) {
    OneWordCopy tmp;

    tmp = *(OneWordCopy *) D_800AB168;
    func_15169260(&tmp, 1, arg0, arg1);
}
