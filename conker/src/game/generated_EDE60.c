#include <ultra64.h>

extern void func_1516972C(void *arg0);

/* Non-matching placeholders for the text-only asm slice asm/EDE60.s. */

void func_150C0A48(u8 *arg0);

void func_150C09B0(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x20), (s32) (arg0 + 0x24), (s32) arg0);
}

s32 func_150C09F0(s32 arg0) {
    func_150C0A48(arg0);
    func_15169804(arg0);
}

s32 func_150C0A1C(s32 arg0) {
    func_150C0A48(arg0);
    func_15169824(arg0);
}

void func_150C0A48(u8 *arg0) {
    s16 index = *(s16 *)(arg0 + 0x44);

    while (index != -1) {
        u8 *entries = *(u8 **)(arg0 + 0x40);

        func_1516972C(*(void **)((s32)entries + index * 8));
        entries = *(u8 **)(arg0 + 0x40);
        index = *(s16 *)((s32)entries + index * 8 + 4);
    }
}

void *func_15167A68(s32, s32, s32, s32, u8, u8);
void *memcpy(void *, const void *, u32);
/* Allocate an owner record and initialize its free-entry chain. */
u8 *func_150C0AC0(u8 *descriptor, u8 slot, s32 context) {
    /* Retain the allocation size and result in the retail stack order. */
    struct { s32 size; u8 *result; } allocation;
    u8 *position;
    s16 index;
    allocation.size = *(s16 *)(descriptor + 0x14) * 8 + 0x48;
    if (!(descriptor[0x18] & 2)) {
        if (!*(u32 **)(descriptor + 8)) return 0;
        if (!**(u32 **)(descriptor + 8)) return 0;
    }
    allocation.result = func_15167A68(0x25, context, allocation.size, 1, slot, 1);
    if (!allocation.result) return 0;
    memcpy(allocation.result + 0x18, descriptor, 0x1c);
    *(u8 **)(allocation.result + 0x40) = allocation.result + 0x48;
    if (descriptor[0x18] & 2) {
        position = *(u8 **)(allocation.result + 0x18);
        *(f32 *)(allocation.result + 0x34) = *(f32 *)position;
        *(f32 *)(allocation.result + 0x38) = *(f32 *)(position + 8);
    } else {
        position = *(u8 **)(allocation.result + 0x20);
        *(f32 *)(allocation.result + 0x34) = *(f32 *)(position + 0x14);
        *(f32 *)(allocation.result + 0x38) = *(f32 *)(position + 0x1c);
    }
    *(f32 *)(allocation.result + 0x3c) = 0.0f;
    *(s16 *)(allocation.result + 0x44) = -1;
    *(s16 *)(allocation.result + 0x46) = 0;
    for (index = 0; index < *(s16 *)(descriptor + 0x14) - 1; index++) {
        *(s16 *)(*(u8 **)(allocation.result + 0x40) + index * 8 + 4) = index + 1;
    }
    *(s16 *)(*(u8 **)(allocation.result + 0x40) + *(s16 *)(descriptor + 0x14) * 8 - 4) = -1;
    *(s32 *)(allocation.result + 0x10) = 1;
    *(s32 *)(allocation.result + 0x14) = 0;
    return allocation.result;
}

extern f32 D_800BE9A4, D_800A01C0;
extern s32 D_800BE9E4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
void *func_15130280(void *, u8, void *, s32, u8, s32);
typedef struct {
    f32 x, y, z;
} TrailVec;
typedef struct {
    u8 *actor;
    s16 next, pad;
} TrailEntry;
typedef struct {
    u8 header[24];
    TrailVec *pos;
    u32 retained1C;
    u8 *source;
    u8 identity, pad25[3];
    f32 rate;
    s16 capacity, timer;
    u8 flags, pad31[3];
    f32 lastX, lastZ, count;
    TrailEntry *entries;
    s16 active, freeHead;
} TrailOwner;
typedef struct {
    u32 flags, mask;
    s16 code, lifetime;
    u32 zero0C, zero10;
    u8 rgba[4], tint[4], opacity, palette;
    s16 start, end, duration;
    f32 scale, width, height;
    TrailVec position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    u32 retained5C;
    s8 callbacks[6];
    u8 retained66[10];
} TrailEffect;
void func_150C0C38(TrailOwner *owner) {
    TrailOwner *self = owner;
    u8 remove = 0;
    TrailVec pos;
    s32 cursor;
    TrailEffect p;
    TrailOwner *payload;
    s16 index; /* Same signed slot as freeHead, active and next. */
    u8 emit;
    u8 angle;
    f32 speed, x, z;
    if (!(owner->flags & 2)) {
        if (!*(u32 *)owner->source)
            remove = 1;
        if (owner->identity != owner->source[59])
            remove = 1;
        pos.x = *(f32 *)(owner->source + 20);
        pos.y = *(f32 *)(owner->source + 384);
        pos.z = *(f32 *)(owner->source + 28);
    } else {
        memcpy(&pos, owner->pos, 12);
        pos.y -= 65.0f;
    }
    emit = 1;
    if (!remove) {
        /* Move existing children even when the source cannot emit. */
        cursor = owner->active;
        while (cursor != -1) {
            *(TrailVec *)(owner->entries[cursor].actor + 64) = pos;
            cursor = owner->entries[cursor].next;
        }
        if ((owner->flags & 4) && *(u16 *)(owner->source + 132) != 29 &&
            *(u16 *)(owner->source + 132) != 30)
            emit = 0;
        if (*(f32 *)(owner->source + 60) < 3.0f)
            emit = 0;
        if ((pos.x != owner->lastX || pos.z != owner->lastZ) && emit) {
            owner->count += owner->rate * D_800BE9A4;
            if (owner->count > 1.0f) {
                p.palette = 108;
                p.code = 0x5103;
                p.flags = 0x200005;
                p.mask = 0x1f0600;
                p.zero0C = 0;
                p.zero10 = 0;
                p.rgba[3] = 255;
                p.opacity = 255;
                p.callbacks[2] = -1;
                p.callbacks[3] = 0;
                p.callbacks[4] = -1;
                p.callbacks[5] = 0;
                p.acceleration.x = 0;
                p.acceleration.y = 0.0f;
                p.acceleration.z = 0.0f;
                p.field54 = 0;
                p.start = 30;
                p.end = 8;
                p.renderFlags = 0x80de01;
                p.callbacks[0] = 8;
                p.callbacks[1] = 6;
                payload = owner;
                while (owner->count > 1.0f && self->freeHead != -1) {
                    index = owner->freeHead;
                    angle = func_150ADA20() & 255;
                    x = func_151423D8(angle - 64);
                    z = func_151423D8(angle);
                    speed = func_150ADA68() * 33.0f + 40.0f;
                    p.tint[0] = 82;
                    p.tint[1] = 107;
                    p.tint[2] = 151;
                    p.rgba[0] = 135;
                    p.rgba[1] = 107;
                    p.rgba[2] = 151;
                    p.tint[3] = (u32)func_150ADA20() % 121 + 80;
                    p.width = p.height = func_150ADA68() * 17.0f + 67.0f;
                    p.position = pos;
                    p.velocity.x = speed * x;
                    p.velocity.y = 0.0f;
                    p.velocity.z = speed * z;
                    p.renderFlags &= ~192;

/* Retail draws the 0x80 bit first. Sequence both draws explicitly on native hosts. */
#if defined(__GNUC__)
                    {
                        u32 flips = (func_150ADA20() & 1) ? 128 : 0;
                        if (func_150ADA20() & 1)
                            flips |= 64;
                        p.renderFlags |= flips;
                    }
#else
                    p.renderFlags |= ((func_150ADA20() & 1) ? 64 : 0) | ((func_150ADA20() & 1) ? 128 : 0);
#endif
                    p.lifetime = p.duration = (u32)func_150ADA20() % 22 + 70;
                    p.scale = D_800A01C0;
                    owner->entries[index].actor =
                        func_15130280(&p, 1, NULL, sizeof(payload), owner->header[12], owner->header[1]);
                    if (owner->entries[index].actor) {
                        memcpy(owner->entries[index].actor + 168, &payload, sizeof(payload));
                        owner->freeHead = owner->entries[index].next;
                        owner->entries[index].next = owner->active;
                        owner->active = index;
                    }
                    owner->count -= 1.0f;
                }
                /* Discard excess whole steps when the free chain is empty. */
                while (owner->count > 1.0f)
                    owner->count -= 1.0f;
            }
        }
        owner->lastX = pos.x;
        owner->lastZ = pos.z;
    }
    if (owner->flags & 1) {
        owner->timer -= D_800BE9E4;
        if (owner->timer < 0)
            remove = 1;
    }
    if (remove)
        func_1516972C(owner);
}

typedef struct { void *actor; s16 next; s16 unused; } OwnerChainEntry150C1198;
/* Unlink the actor from its owner's active chain, then prepend its slot to the free chain. */
void func_150C1198(u8 *actor) {
    u8 *owner;
    s32 found;
    s16 previous;
    s16 index;
    s16 head;
    OwnerChainEntry150C1198 *entries;
    OwnerChainEntry150C1198 *entry;

    owner = *(u8 **)(actor + 0xA8);
    found = 0;
    previous = -1;
    index = *(s16 *)(owner + 0x44);
    head = index;
    while (index != -1 && !found) {
        entries = *(OwnerChainEntry150C1198 **)(owner + 0x40);
        if (entries[index].actor == actor) {
            found = 1;
        } else {
            previous = index;
            index = entries[index].next;
        }
    }
    if (found) {
        entries = *(OwnerChainEntry150C1198 **)(owner + 0x40);
        entry = (OwnerChainEntry150C1198 *)((s32)entries + index * 8);
        if (index == head) {
            *(s16 *)(owner + 0x44) = entry->next;
        } else {
            entries[previous].next = entry->next;
            /* The link store may change the shared entry-table pointer. */
            entry = (OwnerChainEntry150C1198 *)((s32)*(OwnerChainEntry150C1198 **)(owner + 0x40) + index * 8);
        }
        entry->next = *(s16 *)(owner + 0x46);
        *(s16 *)(owner + 0x46) = index;
    }
}
