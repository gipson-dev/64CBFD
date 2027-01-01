#include <ultra64.h>
#include "structs.h"
void func_1516972C(struct102 *);
void func_15169804(struct102 *);
void func_15169824(struct102 *);
void func_151617C4(struct225 *);
void func_151617E4(struct225 *);

typedef struct {
    u8 retained00[0x0D];
    u8 flags;
    s16 timer;
    u8 retained10[0x18];
    u8 *owner;
    u8 ownerId;
} OwnerEventRecord15191A84;


typedef struct {
    u8 retained00[0x34];
    f32 position[3];
    f32 endPoint[3];
    u8 retained4C[0xF4];
    f32 velocity[3];
    f32 verticalAcceleration;
    f32 damping;
    u8 retained154[8];
    f32 blend;
} BlendedDualPointMotion1518EF54;

typedef struct {
    u8 retained00[0x10];
    u8 *owner;
    u8 ownerId;
    u8 retained15;
    s16 timer;
    u8 flags;
} OwnerEventRecord15191980;

typedef struct {
    u8 *owner;
    u8 ownerId;
} OwnerEvent15191980;

typedef struct {
    s32 period;
    s32 elapsed;
    struct127 *eventTarget;
} PeriodicActorEventClock151905BC;

typedef struct {
    u8 retained00[0x10];
    struct127 *owner;
    u8 retained14[0x7C];
    PeriodicActorEventClock151905BC clock;
} PeriodicActorEventNested151905BC;

s32 func_1505D024(struct127 *, s32, u16, s32);
extern struct127 D_800CC2D0[];

extern s32 D_800BE9E4;
f32 func_151423D8(u8);
typedef struct { u32 words[20]; } Generated1BA1D0Preset;
extern Generated1BA1D0Preset *D_8008D630[];
void *func_1518F5D0(struct127 *, const Generated1BA1D0Preset *, s16, s8, s8, s8, u8, s32, u8, s32);
f32 func_150ADA68();
s32 func_150ADA20(void);
void func_151429E0(u8, u8 *, u8 *, u8 *);
extern f32 D_800BE9A4;
extern s32 (*D_8008D67C[])(u8 *);
extern void (*D_8008D680[])();
extern void (*D_8008D684[])(u8 *, void *, u8);
typedef struct { s32 a, b, c; } ThreeWord1BA1D0;
void func_15169260(void *, s32, s32, u8);
extern u8 D_800A74D4[];
extern s32 D_800A8010;
typedef struct { s32 val; } OneWord1BA1D0;
typedef struct {
    f32 count;
    f32 pad4[2];
    f32 base;
    f32 scale;
} AttachmentCountRange;
typedef struct {
    f32 value;
    f32 base;
    f32 scale;
    u8 padC[0x4C];
    s8 callback;
} RandomStep1BA1D0;
typedef struct {
    u8 pad0[0x1C];
    s16 timer;
    u8 pad1E[0x3E];
    u8 value;
    u8 pad5D[0xC7];
    s16 limit;
    s16 scale;
} Generated1BA1D0Record;
typedef struct {
    u8 pad0[0x1C];
    s16 timer;
    u8 pad1E[0x12];
    f32 value30;
    u8 pad34[0x28];
    u8 value5C;
    u8 pad5D[0xF7];
    f32 factor;
    s16 limit;
    s16 scale;
} Generated1BA1D0Record154;
typedef struct {
    u8 pad0;
    u8 selector;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[0xB];
    void *object;
    u8 pad1C[2];
    s16 value;
    u8 pad20;
    s8 state;
} Generated1BA1D0Setup;
extern u8 D_800A7460[];
extern u8 D_800A749C[];

typedef struct {
    u8 *actor;
    u8 retained04[8];
} ActiveResetEntry15191400;
typedef struct {
    s16 base, range;
    u8 retained04[16];
} ActiveResetPreset15191400;
typedef struct {
    u8 retained00[0x1C];
    f32 value1C;
    s32 state20;
    ActiveResetEntry15191400 *entries;
} ActiveResetOwner15191400;
extern ActiveResetPreset15191400 D_800A9D40[];
void func_1513F680(struct171 *, u8, u8, u8, u8);

void func_1518F8E0(u8 *);

void func_15191400(ActiveResetOwner15191400 *);
void func_151D33FC(u8 *arg0, void *arg1);

typedef struct {
    u8 *owner;
    u8 ownerId;
    s16 value;
    u8 enabled;
    s8 mode;
    u8 kind;
} EffectDescriptor1518D1C0;

extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern void *D_800DD198[];
void *func_1518E3C4(void *, u8);

/* Classify the record preset; only variant zero accepts a supported type. */
s32 func_1518FDC4(u8 *record, u8 *presetIndex, u8 variant) {
    switch (record[4]) {
        case 0x87:
        case 0xB0:
            *presetIndex = 13;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0xB1:
            *presetIndex = 14;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0xB4:
            *presetIndex = 15;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x70:
        case 0xB2:
            *presetIndex = 16;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x53:
            *presetIndex = 17;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x96:
            *presetIndex = 18;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
            *presetIndex = 0;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x49:
            *presetIndex = 1;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x58:
            *presetIndex = 2;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x50:
            *presetIndex = 3;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x5A:
        case 0x5F:
        case 0x74:
        case 0x75:
        case 0x7A:
            *presetIndex = 4;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x80:
            *presetIndex = 5;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x11:
        case 0x14:
        case 0x3B:
        case 0x98:
        case 0x99:
            *presetIndex = 6;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x16:
            *presetIndex = 7;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x88:
        case 0x90:
            *presetIndex = 8;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x9C:
            *presetIndex = 9;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x9D:
            *presetIndex = 10;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0x9F:
            *presetIndex = 11;
            if (variant > 0) {
                return 0;
            }
            return 1;
        case 0xA0:
            *presetIndex = 12;
            if (variant > 0) {
                return 0;
            }
            return 1;
        default:
            return 0;
    }
}


extern u8 D_800A7AFC[], D_800A7B00[], D_800A7B04[], D_800A7B08[], D_800A7B0C[], D_800A7B10[], D_800A7AC8[], D_800A7ACC[], D_800A7AD0[], D_800A7AD4[], D_800A7AD8[], D_800A7ADC[], D_800A7AE0[], D_800A7AE4[], D_800A7AE8[], D_800A7AEC[], D_800A7AF0[], D_800A7AF4[], D_800A7AF8[];

/* Select the byte preset and report whether the record type has an entry. */
u8 *func_1519003C(u8 *record, s32 *count) {
    u8 *preset;

    switch (record[4]) {
        case 0x87:
        case 0xB0:
            preset = D_800A7AFC;
            *count = 1;
            break;
        case 0xB1:
            preset = D_800A7B00;
            *count = 1;
            break;
        case 0xB4:
            preset = D_800A7B04;
            *count = 1;
            break;
        case 0x70:
        case 0xB2:
            preset = D_800A7B08;
            *count = 1;
            break;
        case 0x53:
            preset = D_800A7B0C;
            *count = 1;
            break;
        case 0x96:
            preset = D_800A7B10;
            *count = 1;
            break;
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
            preset = D_800A7AC8;
            *count = 1;
            break;
        case 0x49:
            preset = D_800A7ACC;
            *count = 1;
            break;
        case 0x58:
            preset = D_800A7AD0;
            *count = 1;
            break;
        case 0x50:
            preset = D_800A7AD4;
            *count = 1;
            break;
        case 0x75:
            preset = D_800A7AD8;
            *count = 1;
            break;
        case 0x80:
            preset = D_800A7ADC;
            *count = 1;
            break;
        case 0x11:
        case 0x14:
        case 0x3B:
        case 0x98:
        case 0x99:
            preset = D_800A7AE0;
            *count = 1;
            break;
        case 0x16:
            preset = D_800A7AE4;
            *count = 1;
            break;
        case 0x88:
        case 0x90:
            preset = D_800A7AE8;
            *count = 1;
            break;
        case 0x9C:
            preset = D_800A7AEC;
            *count = 1;
            break;
        case 0x9D:
            preset = D_800A7AF0;
            *count = 1;
            break;
        case 0x9F:
            preset = D_800A7AF4;
            *count = 1;
            break;
        case 0xA0:
            preset = D_800A7AF8;
            *count = 1;
            break;
        default:
            preset = NULL;
            *count = 0;
            break;
    }
    return preset;
}

/* Optionally retire matching effects, then prepare the selected descriptor. */
s32 func_1518D1C0(void *object, s16 selector, s16 value, u8 replace, u8 priority,
                  u8 unused, void *data) {
    EffectDescriptor1518D1C0 effect;
    u8 *actor = object;
    u8 *group;
    u8 *node;

    if (actor == NULL) {
        return 0;
    }
    if (replace) {
        for (group = D_800DCE50; group < D_800DCE50 + sizeof(D_800DCE50); group += 0x1A0) {
            node = *(u8 **)(group + 0x84);
            D_800DD190++;
            while (node != NULL) {
                D_800DD198[D_800DD190] = *(u8 **)(node + 8);
                if (actor == *(u8 **)(node + 0x18) || actor[0x3B] == node[0x1C]) {
                    func_1516972C((struct102 *)node);
                }
                /* A release can redirect the saved successor at this depth. */
                node = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        }
    }
    effect.owner = actor;
    effect.ownerId = actor[0x3B];
    switch (selector) {
        case 10:
            effect.value = 75;
            if (actor[0x1CA]) {
                effect.enabled = 1;
            } else {
                effect.enabled = 0;
            }
            effect.mode = 1;
            effect.kind = 7;
            return (s32)func_1518E3C4(&effect, priority);
        case 11:
            effect.value = 75;
            if (actor[0x1CA]) {
                effect.enabled = 1;
            } else {
                effect.enabled = 0;
            }
            effect.mode = 0;
            effect.kind = 1;
            return (s32)func_1518E3C4(&effect, priority);
        case 12:
            effect.value = 75;
            if (actor[0x1CA]) {
                effect.enabled = 1;
            } else {
                effect.enabled = 0;
            }
            effect.mode = 1;
            effect.kind = 7;
            return (s32)func_1518E3C4(&effect, priority);
        case 1:
            effect.value = 500;
            effect.enabled = 1;
            effect.mode = 0;
            effect.kind = 1;
            return (s32)func_1518E3C4(&effect, priority);
        case 2:
            effect.value = 3000;
            effect.enabled = 1;
            effect.mode = 1;
            effect.kind = 7;
            return (s32)func_1518E3C4(&effect, priority);
        case 3:
            effect.value = 200;
            effect.enabled = 1;
            effect.mode = -1;
            effect.kind = 8;
            return (s32)func_1518E3C4(&effect, priority);
        case 4:
            effect.value = 200;
            effect.enabled = 1;
            effect.mode = -1;
            effect.kind = 9;
            return (s32)func_1518E3C4(&effect, priority);
        case 5:
            effect.value = 3000;
            effect.enabled = 0;
            effect.mode = -1;
            effect.kind = 2;
            return (s32)func_1518E3C4(&effect, priority);
        case 6:
            effect.value = 3000;
            effect.enabled = 0;
            effect.mode = -1;
            effect.kind = 3;
            return (s32)func_1518E3C4(&effect, priority);
        case 7:
            effect.value = 3000;
            effect.enabled = 0;
            effect.mode = -1;
            effect.kind = 4;
            return (s32)func_1518E3C4(&effect, priority);
        case 8:
            effect.value = 3000;
            effect.enabled = 0;
            effect.mode = -1;
            effect.kind = 5;
            return (s32)func_1518E3C4(&effect, priority);
        case 9:
            effect.value = 3000;
            effect.enabled = 0;
            effect.mode = -1;
            effect.kind = 6;
            return (s32)func_1518E3C4(&effect, priority);
        case 13:
            effect.value = value;
            if (effect.value == 999) {
                effect.enabled = 0;
            } else {
                effect.enabled = 1;
            }
            effect.mode = -1;
            effect.kind = 10;
            return (s32)func_1518E3C4(&effect, priority);
        case 14:
            effect.value = value;
            effect.enabled = 1;
            effect.mode = -1;
            effect.kind = 11;
            return (s32)func_1518E3C4(&effect, priority);
        case 15:
            effect.value = value;
            if (effect.value == 999) {
                effect.enabled = 0;
            } else {
                effect.enabled = 1;
            }
            effect.mode = -1;
            effect.kind = 12;
            return (s32)func_1518E3C4(&effect, priority);
        case 16:
            effect.value = value;
            if (effect.value == 999) {
                effect.enabled = 0;
            } else {
                effect.enabled = 1;
            }
            effect.mode = -1;
            effect.kind = 13;
            return (s32)func_1518E3C4(&effect, priority);
        case 17:
            effect.value = 300;
            effect.enabled = 1;
            effect.mode = -1;
            effect.kind = 14;
            return (s32)func_1518E3C4(&effect, priority);
        case 18:
            effect.value = value;
            effect.enabled = 1;
            effect.mode = -1;
            effect.kind = 15;
            return (s32)func_1518E3C4(&effect, priority);
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} EmitterPoint1518;
typedef struct {
    EmitterPoint1518 pos;
    s16 bone, pad;
} EmitterAnchor1518;
typedef struct {
    f32 x, y, z, w, h, a, b;
    EmitterPoint1518 parameters;
    s16 start, end;
    f32 spin, scale;
    s16 base, range;
    u8 create[3], release[4], init;
} EmitterPreset1518;
typedef struct {
    f32 x, y, initialX, z, w, h, initialZ;
    s16 ticks, delay;
    f32 a, b;
    u8 pad28[4];
    s16 time;
    u8 pad2E[2];
    EmitterPoint1518 velocity, parameters;
    s16 start, end;
    f32 spin, scale;
    EmitterPreset1518 *preset;
} EmitterMotion1518;
typedef struct {
    u8 pad0[28];
    s16 timer;
    u8 pad1E[22];
    EmitterPoint1518 pos, prev;
    u8 pad4C[12];
    u32 flags;
    u8 pad5C[180];
    EmitterMotion1518 motion;
} EmitterChild1518;
typedef struct EmitterSlot1518 {
    EmitterChild1518 *child;
    s32 ticks;
    EmitterPoint1518 offset;
    struct EmitterSlot1518 *next;
} EmitterSlot1518;
typedef struct {
    EmitterPreset1518 *preset;
    s32 count;
    EmitterAnchor1518 *anchors;
    f32 rate;
    s32 limit;
    s16 base, range;
    u8 shape, mode, pad[2];
    f32 radius, height, lift;
    EmitterPoint1518 origin;
    u8 bone;
} EmitterSetup1518;
typedef struct {
    s16 count;
    u8 *types;
} EmitterGroup1518;
typedef struct {
    EmitterSetup1518 **table;
    s16 count;
    EmitterGroup1518 *groups;
} EmitterLookup1518;
typedef struct {
    s32 active;
    u8 pad04[16];
    EmitterPoint1518 pos;
    u8 pad20[27], tag, pad3C[56], mask, pad75[15];
    u16 type;
    u8 pad86[322], variant, pad1C9[11];
    u8 *bones;
} EmitterActor1518;
typedef struct {
    u8 pad[24];
    f32 *value;
} EmitterScale1518;
typedef struct {
    u8 pad0[16];
    u32 flags, unused;
    EmitterActor1518 *actor;
    u8 tag, pad1D;
    s16 timer;
    u8 timed;
    s8 callback;
    u8 setup, pad23;
    f32 amount;
    s32 used;
    u8 state, mode, pad2E[2];
    EmitterScale1518 *source;
    f32 scale;
    EmitterPoint1518 pos;
    u8 pad44[4];
    EmitterSlot1518 slots[100];
} Emitter1518;
typedef struct {
    u8 id, pad;
    s16 flags;
    s16 timer;
    u8 pad6[2];
    s32 a, b;
    u8 rgba[4];
    f32 x, y;
    u8 pad1C[24];
    EmitterPoint1518 scale;
    s32 d;
    u8 alpha, extra, pad46[18];
} EmitterSpawn1518;
extern s32 D_80082FA4;
extern f32 D_800BE9A8, D_800A7B5C;
extern EmitterLookup1518 *D_8008D5E0[];
extern s32 (*D_8008D628[])(Emitter1518 *);
extern void (*D_8008D620[])(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, s16 *);
void func_1518E308(u8 *);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15143134(f32 *, f32 *, u8 *);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Update attached effects, releasing expired children and recycling their slots. */
void func_1518D6E0(Emitter1518 *self) {
    Emitter1518 *volatile owner = self;
    s8 done = 0;
    u8 state;
    EmitterSetup1518 *setup;
    EmitterLookup1518 *lookup;
    EmitterSetup1518 **row;
    s16 i, j;
    s32 found;
    u8 reset;
    EmitterSlot1518 *slot, *head, *tail;
    s32 n, freeCount;
    u8 available;
    EmitterMotion1518 *motion;
    EmitterSpawn1518 spawn;
    EmitterMotion1518 data;
    EmitterPreset1518 *preset;
    u8 ok, flags;
    s32 choice;
    Emitter1518 *current;
    if (!(self->flags & 1)) {
        if (self->used) {
            func_1518E308((u8 *)self);
            self->state = 1;
        }
        return;
    }
    if (!self->actor || !self->actor->active || self->actor->tag != self->tag)
        goto invalid;
    {
        if (self->source)
            self->scale = *self->source->value * D_800A7B5C;
        if (self->timed & 1) {
            self->timer -= D_800BE9E4;
            if (self->timer < 0) {
                if (self->callback != -1)
                    done = D_8008D628[self->callback](self);
                else
                    done = 1;
            }
        }
        if (self->actor->mask & (1 << D_80082FA4)) {
            if (!(self->state & 1)) {
                func_1518E308((u8 *)self);
                self->state |= 1;
            }
            goto finish;
        }
        reset = 0;
        head = NULL;
        freeCount = 0;
        tail = NULL;
        lookup = D_8008D5E0[self->setup];
        /* Two fallback entries follow each variant's type-specific groups. */
        if (self->actor->bones && (self->actor->mask & 15) != 15) {
            state = 4;
            row = &lookup->table[self->actor->variant * (lookup->count + 2)];
            setup = row[lookup->count];
            i = 0;
            for (found = 0; !found && i < lookup->count; i++) {
                for (j = 0; !found && j < lookup->groups[i].count; j++) {
                    if (lookup->groups[i].types[j] == self->actor->type) {
                        found = 1;
                        setup = row[i];
                    }
                }
            }
        } else {
            setup = lookup->table[self->actor->variant * (lookup->count + 2) + lookup->count + 1];
            state = 2;
        }
        if (!(self->state & 8) && (state != self->state || self->mode != setup->mode)) {
            func_1518E308((u8 *)self);
            reset = 1;
            self->amount = setup->limit;
        }
        if (state == 2) {
            self->pos.x = self->actor->pos.x;
            self->pos.y = self->actor->pos.y + setup->lift;
            self->pos.z = self->actor->pos.z;
        } else if (setup->mode == 2) {
            func_150A7960((f32 *)(self->actor->bones + setup->bone * 64), setup->origin.x,
                          setup->origin.y, setup->origin.z, &self->pos.x, &self->pos.y,
                          &self->pos.z);
        }
        /* Detach expired children and chain all free slots in reverse order. */
        for (n = 0, slot = self->slots; n < setup->count; n++, slot++) {
            available = 1;
            if (slot->child) {
                slot->child->prev = slot->child->pos;
                if (setup->mode == 2 || state == 2) {
                    slot->child->pos.x = self->pos.x + slot->offset.x;
                    slot->child->pos.y = self->pos.y + slot->offset.y;
                    slot->child->pos.z = self->pos.z + slot->offset.z;
                } else {
                    func_15143134(&setup->anchors[n].pos.x, &slot->child->pos.x,
                                  self->actor->bones + setup->anchors[n].bone * 64);
                }
                slot->ticks -= D_800BE9E4;
                if (slot->ticks < 0) {
                    motion = &slot->child->motion;
                    motion->velocity.x = (slot->child->pos.x - slot->child->prev.x) * D_800BE9A8;
                    if (motion->velocity.x > 10.0f)
                        motion->velocity.x = 10.0f;
                    else if (motion->velocity.x < -10.0f)
                        motion->velocity.x = -10.0f;
                    motion->velocity.z = (slot->child->pos.z - slot->child->prev.z) * D_800BE9A8;
                    if (motion->velocity.z > 10.0f)
                        motion->velocity.z = 10.0f;
                    else if (motion->velocity.z < -10.0f)
                        motion->velocity.z = -10.0f;
#if defined(__sgi) && !defined(__GNUC__)
                    /* Keep the Y reset after both horizontal velocity clamps. */
releaseEmitterChild: ;
#endif
                    motion->velocity.y = 0;
                    func_1513F680((struct171 *)slot->child, motion->preset->release[0],
                                  motion->preset->release[1], motion->preset->release[2],
                                  motion->preset->release[3]);
                    slot->child->timer =
                        (u32)func_150ADA20() % (motion->preset->range + 1) + motion->preset->base;
                    slot->child->flags |= 1;
                    slot->child = NULL;
                    self->used--;
                } else
                    available = 0;
            }
            if (available) {
                freeCount++;
                if (!tail)
                    tail = slot;
                slot->next = head;
                head = slot;
            }
        }
        if (freeCount) {
            self->amount += setup->rate;
            if (self->amount > 1.0f) {
                preset = setup->preset;
                ok = 1;
                /* Close the free list so a full revolution selects the first slot again. */
                tail->next = head;
                spawn.a = 0;
                data.a = preset->a;
                data.b = preset->b;
                data.time = 0;
                spawn.b = (s32)((preset->a + preset->b) * 0.5f);
                data.parameters.x = preset->parameters.x;
                data.parameters.y = preset->parameters.y;
                data.parameters.z = preset->parameters.z;
                data.spin = preset->spin;
                data.scale = preset->scale;
                data.start = preset->start;
                data.end = preset->end;
                data.x = preset->x * self->scale;
                data.y = preset->y * self->scale;
                data.ticks = 0;
                data.initialX = spawn.x = reset ? (data.x + data.y) * 0.5f : 0.0f;
                data.z = preset->z * self->scale;
                data.w = preset->w * self->scale;
                data.h = preset->h * self->scale;
                data.delay = 0;
                data.initialZ = spawn.y = reset ? (data.z + data.w) * 0.5f : 0.0f;
                data.preset = preset;
                spawn.scale.x = 1;
                spawn.scale.y = 0;
                spawn.scale.z = 1;
                spawn.d = 0x40000000;
                spawn.alpha = 255;
                spawn.extra = 255;
                if (freeCount && !(self->amount < 1.0f) && self->used < setup->limit)
                    do {
                        choice = (u32)func_150ADA20() % (freeCount + 1);
                        while (choice--) {
                            tail = head;
                            head = head->next;
                        }
                        D_8008D620[preset->init](&spawn.id, &flags, &spawn.rgba[0], &spawn.rgba[1],
                                                 &spawn.rgba[2], &spawn.rgba[3], &spawn.flags);
                        head->child = func_1513D524(&spawn, preset->create[0], preset->create[1], 0,
                                                    preset->create[2], flags, 88, 255, 0);
                        if (head->child) {
                            memcpy(&head->child->motion, &data, 88);
                            head->child->flags |= 0x40000000;
                            if (setup->mode == 2 || state == 2) {
                                switch (setup->shape) {
                                case 1: {
                                    u8 yaw = (u32)func_150ADA20() % 256;
                                    u8 pitch = (u32)func_150ADA20() % 256;
                                    f32 radius = func_150ADA68() * setup->radius;
                                    f32 a = func_151423D8(pitch - 64);
                                    f32 b = func_151423D8(pitch);
                                    f32 c = func_151423D8(yaw - 64);
                                    f32 d = func_151423D8(yaw);
                                    head->offset.x = radius * b * c;
#if defined(__sgi) && !defined(__GNUC__)
                                    /* Finish the X store before negating the radius for Y. */
finishEmitterOffset:
#endif
                                    head->offset.y = -radius * a;
                                    head->offset.z = radius * b * d;
                                    break;
                                }
                                case 2: {
                                    u8 angle = (u32)func_150ADA20() % 256;
                                    f32 r = func_150ADA68() * setup->radius;
                                    head->offset.x = func_151423D8(angle) * r;
                                    head->offset.y = func_150ADA68() * setup->height;
                                    head->offset.z = -func_151423D8(angle - 64) * r;
                                    break;
                                }
                                }
                                head->child->pos.x = self->pos.x + head->offset.x;
                                head->child->pos.y = self->pos.y + head->offset.y;
                                head->child->pos.z = self->pos.z + head->offset.z;
                            } else {
                                n = head - self->slots;
                                func_15143134(&setup->anchors[n].pos.x, &head->child->pos.x,
                                              self->actor->bones + setup->anchors[n].bone * 64);
                            }
                            head->child->prev = head->child->pos;
                            head->ticks = (u32)func_150ADA20() % (setup->range + 1) + setup->base;
                            head = head->next;
                            tail->next = head;
                            self->used++;
                        } else
                            ok = 0;
                        /* A failed allocation still consumes an emission interval. */
                        freeCount--;
                        self->amount -= 1.0f;
                        current = owner;
                    } while (ok && freeCount && !(self->amount < 1.0f) &&
                             current->used < setup->limit);
                while (self->amount > 1.0f)
                    self->amount -= 1.0f;
            }
        }
        self->state = state;
        self->mode = setup->mode;
    }
    goto finish;
invalid:
    done = 1;
finish:
    if (done)
        func_1516972C((struct102 *)self);
}



s32 func_1518E298(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *source = *(u8 **)(arg0 + 0x1C);

    if (source != NULL) {
        if (*(s32 *)source != 0) {
            *(s16 *)(arg0 + 2) = (s16)*(f32 *)(source + 0x14);
            *(s16 *)(arg0 + 4) = (s16)*(f32 *)(source + 0x18);
            *(s16 *)(arg0 + 6) = (s16)*(f32 *)(source + 0x1C);
            return 0;
        }
    }
    return 1;
}

void func_1518E308(u8 *arg0) {
    u8 *record;
    s32 i;

    record = arg0 + 0x48;
    *(s32 *) (arg0 + 0x28) = 0;
    *(f32 *) (arg0 + 0x24) = 0.0f;
    for (i = 0; i < 100; i++, record += 0x18) {
        if (*(void **) record != NULL) {
            func_1516972C(*(void **) record);
        }
    }
    bzero(arg0 + 0x48, 0x960);
}

void func_1518E37C(u8 *arg0, u8 arg1) {
    if (arg1 != *(arg0 + 0x22)) {
        func_1518E308(arg0);
        *(arg0 + 0x22) = arg1;
    }
}

void *func_15167A68(s32, s32, s32, s32, u8, u8);
void *memcpy(void *, const void *, u32);

/* Reject descriptor type150; otherwise allocate and initialize its effect buffer. */
void *func_1518E3C4(void *descriptor, u8 priority) {
    u8 *record;

    if ((*(u8 **)descriptor)[4] == 150) {
        return NULL;
    }
    record = func_15167A68(0x21, 1, 0x9EC, 1, priority, 1);
    if (record == NULL) {
        return NULL;
    }
    memcpy(record + 0x18, descriptor, 12);
    *(u32 *)(record + 0x28) = 0;
    record[0x2C] = 8;
    record[0x2D] = 4;
    *(u32 *)(record + 0x30) = 0;
    *(u32 *)(record + 0x10) = 1;
    *(u32 *)(record + 0x14) = 0;
    *(f32 *)(record + 0x24) = 0.0f;
    *(f32 *)(record + 0x38) = 0.0f;
    *(f32 *)(record + 0x3C) = 0.0f;
    *(f32 *)(record + 0x40) = 0.0f;
    *(f32 *)(record + 0x34) = 1.0f;
    bzero(record + 0x48, 0x960);
    return record;
}

void func_1518E4A0(u8 *arg0) {
    func_1518E308(arg0);
    func_1514EDF0(arg0, *(s32 *) (arg0 + 0x18));
}

/* Effect type 33 releases its attachment before the common handler. */
void func_1518E4CC(struct102 *record) {
    func_1518E4A0((u8 *)record);
    func_15169804(record);
}

void func_1518E4F8(struct102 *record) {
    func_1518E4A0((u8 *)record);
    func_15169824(record);
}

/* Initialize flags, choose the kind, and set opaque black RGBA defaults. */
void func_1518E524(u8 *kind, u8 *flags, u8 *red, u8 *green, u8 *blue,
                  u8 *alpha, s16 *mode) {
    *flags = 2;
    if (func_150ADA20() & 1) {
        *flags |= 1;
    }
    switch (func_150ADA20() & 1) {
        case 0:
            *kind = 0x13;
            break;
        case 1:
            *kind = 0x14;
            break;
    }
    *red = 0;
    *green = 0;
    *blue = 0;
    *alpha = 0xFF;
    *mode = 0x301;
}

void func_1518E5D8(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, s16 *arg6) {
    s32 selector;

    if (func_150ADA20() & 1) {
        *arg1 |= 1;
    }
    *arg0 = 0x16;
    if (func_150ADA20() & 1) {
        selector = 3;
    } else {
        selector = 4;
    }
    func_151429E0(selector, arg2, arg3, arg4);
    *arg5 = 0xC8;
    *arg6 = 0x401;
}

s32 func_1518E66C(Generated1BA1D0Setup *arg0) {
    func_1518D1C0(arg0->object, 3, 0, 0, arg0->owner, arg0->selector,
                  D_800A7460);
    arg0->value = 0x80;
    arg0->state = -1;
    return 0;
}

s32 func_1518E6D4(Generated1BA1D0Setup *arg0) {
    func_1518D1C0(arg0->object, 4, 0, 0, arg0->owner, arg0->selector,
                  D_800A749C);
    arg0->value = 0x80;
    arg0->state = -1;
    return 0;
}

extern f32 D_800DD1E8[];
extern f32 D_800DD1D8[];
extern f32 D_800BE9A8;
extern f32 D_800A7B60, D_800A7B64;
f32 func_15048A40(u8);
f32 func_150489B0(u8);
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 sqrtf(f32);

/* Slot 5 takes a byte angle and preserves the template flags. */
Vtx *func_1518E73C(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 u, v, cosine, sine;
    f32 across, rise;
    f32 projection, along, down, angle, limit;
    s32 reverse;
    u8 fresh;
    u8 phase;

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

    v = D_800DD1D8[view];
    u = D_800DD1E8[view];
    reverse = -1;
    projection = ((*(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34)) * u -
                  (*(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C)) * v) * D_800BE9A8;
    if (projection < 0.0f) {
        projection = -projection;
        reverse = 0;
    }
    /* IDO folds both jumps. Keep the tilt and vertex calculations in separate blocks. */
    goto computeTilt;
computeTilt:
    angle = *(f32 *)(actor + 0x160) * sqrtf(projection);
    limit = D_800A7B60;
    if (limit < angle) {
        angle = limit;
    }
    if (reverse) {
        angle = -angle;
    }
    /* IDO returns 0xFF when the truncated angle is outside unsigned range. */
#if defined(__sgi) && !defined(__GNUC__)
    phase = (u8)(angle * D_800A7B64);
#else
    {
        f32 scaled = angle * D_800A7B64;

        phase = (scaled > -1.0f && scaled < 4294967296.0f) ? (u8)(u32)scaled : 0xFF;
    }
#endif
    sine = func_15048A40(phase);
    cosine = func_150489B0(phase);
    goto projectVertices;
projectVertices:
    across = *(f32 *)(actor + 0x2C) * cosine;
    rise = *(f32 *)(actor + 0x2C) * sine;
    along = *(f32 *)(actor + 0x30) * sine;
    down = *(f32 *)(actor + 0x30) * cosine;

    cursor[0].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + across * u);
    cursor[0].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + rise);
    cursor[0].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - across * v);

    cursor[1].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + (-across) * u);
    cursor[1].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - rise);
    cursor[1].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - (-across) * v);

    cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + (-(across + along)) * u);
    cursor[2].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + down - rise);
    cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - (-(across + along)) * v);

    cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + (across - along) * u);
    cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + down + rise);
    cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - (across - along) * v);

    return first;
}

extern struct108 *D_800DBFF0;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 sqrtf(f32);

/* View callback 6 shares the endpoint math of callback 9 (func_15197C10). */
Vtx *func_1518EB10(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 *camera;
    struct17 end, delta, ray, offset;
    f32 magnitude;
    u8 fresh;
    f32 startScale, endScale;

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

    camera = &D_800DBFF0[view].unk2F8;
    delta.unk0 = *(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34);
    delta.unk4 = *(f32 *)(actor + 0x44) - *(f32 *)(actor + 0x38);
    delta.unk8 = *(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C);
    end.unk0 = delta.unk0 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x34);
    end.unk4 = delta.unk4 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38);
    end.unk8 = delta.unk8 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x3C);
    delta.unk0 = end.unk0 - *(f32 *)(actor + 0x34);
    delta.unk4 = end.unk4 - *(f32 *)(actor + 0x38);
    delta.unk8 = end.unk8 - *(f32 *)(actor + 0x3C);

    ray.unk0 = *(f32 *)(actor + 0x34) - camera[0];
    ray.unk4 = *(f32 *)(actor + 0x38) - camera[1];
    ray.unk8 = *(f32 *)(actor + 0x3C) - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        startScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= startScale;
        offset.unk4 *= startScale;
        offset.unk8 *= startScale;
    }

    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - offset.unk8);
    (cursor++)->v.flag = 0;

    /* Reverse the segment and recompute the offset at the far end. */
    delta.unk0 = -delta.unk0;
    delta.unk4 = -delta.unk4;
    delta.unk8 = -delta.unk8;
    ray.unk0 = end.unk0 - camera[0];
    ray.unk4 = end.unk4 - camera[1];
    ray.unk8 = end.unk8 - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        endScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= endScale;
        offset.unk4 *= endScale;
        offset.unk8 *= endScale;
    }

    cursor->v.ob[0] = (s32)(end.unk0 + offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 + offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.unk0 - offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 - offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 - offset.unk8);
    cursor->v.flag = 0;
    return first;
}

/* Advance both damped points, then blend the endpoint toward the position. */
s32 func_1518EF54(BlendedDualPointMotion1518EF54 *motion) {
    struct BlendedPointPayload1518EF54 {
        u8 retained00[0x4C];
        f32 blend;
    } *payload = (void *)((u8 *)motion + 0x110);
    f32 x, y, z;
    f32 damping = motion->damping;
    f32 step;
    f32 dx, dy, dz;

    motion->velocity[0] *= damping;
    motion->velocity[1] += motion->verticalAcceleration * D_800BE9A4;
    motion->velocity[2] *= damping;
    step = D_800BE9A4;
    dx = motion->velocity[0] * step;
    dy = motion->velocity[1] * step;
    dz = motion->velocity[2] * step;
    motion->position[0] += dx;
    motion->position[1] += dy;
    motion->position[2] += dz;
    motion->endPoint[0] += dx;
    motion->endPoint[1] += dy;
    motion->endPoint[2] += dz;

    /* Blend from the advanced position. Y and Z first recover the retail FPR allocation. */
    y = motion->position[1];
    z = motion->position[2];
    /* Keep the X read and blend together for the retail load order. */
    x = motion->position[0],
        motion->endPoint[0] = x + (motion->endPoint[0] - x) * motion->blend;
    motion->endPoint[1] = y + (motion->endPoint[1] - y) * payload->blend;
    motion->endPoint[2] = z + (motion->endPoint[2] - z) * payload->blend;
    return 1;
}

typedef struct {
    u8 reserved[0x34];
    f32 position[3];
    f32 endPoint[3];
    u8 reserved4C[0xF4];
    f32 velocity[3];
    f32 verticalAcceleration;
    f32 damping;
} DualPointMotion1BA1D0;

/* Damp planar velocity and advance both points by the same displacement. */
s32 func_1518F058(DualPointMotion1BA1D0 *pair) {
    DualPointMotion1BA1D0 *motion = pair;
    f32 damping = motion->damping;
    f32 step;
    f32 dx, dy, dz;

    motion->velocity[0] *= damping;
    motion->velocity[1] += motion->verticalAcceleration * D_800BE9A4;
    motion->velocity[2] *= damping;
    step = D_800BE9A4;
    dx = motion->velocity[0] * step;
    dy = motion->velocity[1] * step;
    dz = motion->velocity[2] * step;
    motion->position[0] += dx;
    motion->position[1] += dy;
    motion->position[2] += dz;
    motion->endPoint[0] += dx;
    motion->endPoint[1] += dy;
    motion->endPoint[2] += dz;
    return 1;
}

/* Decay both components and update the output byte before the timer limit. */
s32 func_1518F108(u8 *effect) {
    typedef struct {
        s16 limit;
        s16 rate;
    } DecayParams;
    DecayParams *params = (DecayParams *)(effect + 0x158);
    f32 second = *(f32 *)(effect + 0x30);
    f32 factor = *(f32 *)(effect + 0x154);
    f32 first = *(f32 *)(effect + 0x2C);
    s16 timer = *(s16 *)(effect + 0x1C);

    *(f32 *)(effect + 0x30) = second - second * factor;
    *(f32 *)(effect + 0x2C) = first - first * factor;
    if (timer < params->limit) {
        effect[0x5C] = timer * params->rate;
    }
    return 1;
}

s32 func_1518F15C(u8 *arg0) {
    Generated1BA1D0Record154 *self = (void *) arg0;
    s32 temp_v0 = self->timer;

    self->value30 = self->value30 - self->value30 * self->factor;
    if (temp_v0 < self->limit) {
        self->value5C = temp_v0 * (u32) self->scale;
    }
    return 1;
}

typedef struct {
    f32 firstA, firstB, firstTarget;
    f32 splitPivot, splitA, splitB, splitTarget;
    s16 firstTimer, splitTimer;
    f32 rateA, rateB, rateTarget;
    s16 rateTimer;
    u8 retained2E[2];
} RandomTargetTracks1518F1A0;
typedef struct {
    u8 retained00[0x24];
    s32 animationRate; /* The dispatcher uses offset0x24 to advance animation. */
    u8 retained28[4];
    f32 firstValue, splitValue;
    u8 retained34[0xDC];
    RandomTargetTracks1518F1A0 targets;
} RandomTargetState1518F1A0;
extern s32 D_800BE9E4;
extern f32 D_800A7B68, D_800A7B6C, D_800A7B70;

/* Refresh timer-driven float targets and the animation rate; keep the record alive. */
s32 func_1518F1A0(u8 *record) {
    RandomTargetTracks1518F1A0 *targets;

    ((RandomTargetState1518F1A0 *)record)->targets.splitTimer -= (u32)D_800BE9E4;
    if (((RandomTargetState1518F1A0 *)record)->targets.splitTimer < 0) {
        targets = &((RandomTargetState1518F1A0 *)record)->targets;
        targets->splitTimer = (u32)func_150ADA20() % 6;
        if ((func_150ADA20() & 3) != 0) {
            targets->splitTarget = func_150ADA68() * (targets->splitPivot - targets->splitA)
                                   + targets->splitA;
        } else {
            targets->splitTarget = func_150ADA68() * (targets->splitB - targets->splitPivot)
                                   + targets->splitPivot;
        }
    }
    targets = &((RandomTargetState1518F1A0 *)record)->targets;
    /* IDO folds this boundary and schedules the following loads together. */
    goto blendSplitTarget;
blendSplitTarget:
    ((RandomTargetState1518F1A0 *)record)->splitValue = ((RandomTargetState1518F1A0 *)record)->splitValue + (targets->splitTarget - ((RandomTargetState1518F1A0 *)record)->splitValue) * D_800A7B68;
    targets->firstTimer -= (u32)D_800BE9E4;
    if (targets->firstTimer < 0) {
        targets->firstTimer = (u32)func_150ADA20() % 17;
        targets->firstTarget = func_150ADA68() * (targets->firstA - targets->firstB)
                               + targets->firstB;
    }
    ((RandomTargetState1518F1A0 *)record)->firstValue = ((RandomTargetState1518F1A0 *)record)->firstValue + (targets->firstTarget - ((RandomTargetState1518F1A0 *)record)->firstValue) * D_800A7B6C;
    targets->rateTimer -= (u32)D_800BE9E4;
    if (targets->rateTimer < 0) {
        targets->rateTimer = (u32)func_150ADA20() % 15;
        targets->rateTarget = func_150ADA68() * (targets->rateA - targets->rateB)
                                 + targets->rateB;
    }
    ((RandomTargetState1518F1A0 *)record)->animationRate += (u32)(s32)((targets->rateTarget - (f32)((RandomTargetState1518F1A0 *)record)->animationRate)
                                * D_800A7B70);
    return 1;
}


extern f32 D_800A7B74;
extern f32 D_800A7B78;

typedef struct {
    f32 firstUpper;
    f32 firstLower;
    f32 firstTarget;
    f32 secondUpper;
    f32 secondLower;
    f32 reserved14;
    f32 secondTarget;
    s16 firstReady;
    s16 secondReady;
} RandomTargets1BA1D0;

/* Initialize missing random targets, then interpolate the two live coordinates. */
s32 func_1518F384(u8 *object) {
    RandomTargets1BA1D0 *targets = (RandomTargets1BA1D0 *)(object + 0x110);

    if (targets->firstReady == 0) {
        targets->firstTarget = func_150ADA68() *
            (targets->firstUpper - targets->firstLower) + targets->firstLower;
        targets->firstReady = 1;
    }
    if (targets->secondReady == 0) {
        targets->secondTarget = func_150ADA68() *
            (targets->secondUpper - targets->secondLower) + targets->secondLower;
        targets->secondReady = 1;
    }
    *(f32 *)(object + 0x30) +=
        (targets->secondTarget - *(f32 *)(object + 0x30)) * D_800A7B74;
    *(f32 *)(object + 0x2C) +=
        (targets->firstTarget - *(f32 *)(object + 0x2C)) * D_800A7B78;
    return 1;
}

void func_1518F45C(s32 arg0, u8 arg1) {
    OneWord1BA1D0 tmp;

    tmp = *(OneWord1BA1D0 *) D_800A74D4;
    func_15169260(&tmp, 1, arg0, arg1);
}

void func_1518F49C(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    u8 temp_a0;
    u8 temp_a1;

    func_15169850((s32)arg1, ((u8 *)&arg2)[3], (s32)(arg0 + 0x18),
                  (s32)(arg0 + 0x1C), (s32)arg0);

    if (((u8 *)&arg2)[3] != 0x49) {
        return;
    }
    temp_v0 = *(s32 *)(arg0 + 0x18);
    temp_v1 = *(s32 *)arg1;
    temp_a0 = arg0[0x1C];
    temp_a1 = arg1[4];
    if ((temp_v0 != temp_v1) && (temp_a0 != temp_a1)) {
        return;
    }
    func_1516972C((struct102 *)arg0);
}

/* Select the object's preset, then forward the payload arguments. */
void *func_1518F51C(void *object, u8 variant, s16 mode, s8 first,
                  s8 second, s8 third, u8 value, s32 extraBytes,
                  u8 channel, s32 context) {
    u32 reserved; /* Retail keeps this word unwritten above the byte output. */
    u8 preset;

    if (object == NULL) {
        return NULL;
    }
    if (!func_1518FDC4(object, &preset, variant)) {
        return NULL;
    }
    return func_1518F5D0(object, &D_8008D630[preset][variant], mode, first,
                       second, third, value, extraBytes, channel, context);
}

typedef struct {
    f32 progress;
    Generated1BA1D0Preset preset;
    struct225 *child;
    s8 first;
    s8 second;
    u8 value;
    u8 pad5B;
} OwnerPresetPayload1518F5D0;
typedef struct {
    struct127 *actor;
    u8 identifier;
    u8 pad5;
    s16 lifetime;
    u8 finite;
    u8 zero9, zeroA, zeroB, zeroC;
    u8 active;
    u8 padE[2];
} OwnerPresetHeader1518F5D0;
struct224 *func_151D2F00(void *, s32, u8, s32);
void func_151D2AB0(s32);
struct225 *func_1519021C(u8 *, struct127 *, u8, s16, u8, s32);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);

/* Copy the preset, attach its optional child and submit the owner's position event. */
void *func_1518F5D0(struct127 *actor, const Generated1BA1D0Preset *preset,
                   s16 lifetime, s8 first, s8 second, s8 childPreset,
                   u8 value, s32 extraBytes, u8 channel, s32 context) {
    OwnerPresetHeader1518F5D0 header;
    s32 finite;
    OwnerPresetPayload1518F5D0 packet;
    OwnerPresetPayload1518F5D0 *attached;
    struct224 *created;

    packet.progress = 0.0f;
    packet.preset = *preset;
    packet.first = first;
    packet.second = second;
    packet.value = value;
    header.actor = actor;
    header.identifier = actor->unique_id;
    header.lifetime = lifetime == -1 ? 300 : lifetime;
    finite = lifetime == -1 ? 0 : 1;
    header.finite = finite;
    header.zero9 = 0;
    header.zeroA = 0;
    header.zeroB = 0;
    header.zeroC = 0;
    header.active = 1;
    created = func_151D2F00(&header, extraBytes + 0x60, channel, context);
    if (created != NULL) {
        attached = (OwnerPresetPayload1518F5D0 *)((u8 *)created + 0x30);
        memcpy(attached, &packet, 0x5C);
        if (childPreset != -1) {
            attached->child = func_1519021C((u8 *)created, actor, (u8)childPreset,
                                           lifetime, channel, context);
        } else {
            attached->child = NULL;
        }
        func_151D2AB0((s32)attached->preset.words[17]);
        func_1000FA64(0x4D, (s16)(s32)actor->x_position,
                      (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
                      15000, 2000, 800, (s32)func_1518E298, created,
                      (s32)actor, 0, 0);
    }
    return created;
}


s32 func_1518F7C4(u8 *owner) {
    RandomStep1BA1D0 *step;
    f32 random;
    u8 *cursor = owner;

    random = func_150ADA68();
    step = (RandomStep1BA1D0 *)(cursor += 0x30);
    step->value += (step->base + random * step->scale) * D_800BE9A4;
    func_1518F8E0(owner);

    /* Read the callback selector after processing the pending steps. */
    if (step->callback != -1) {
        return D_8008D67C[step->callback](owner);
    }
    return 1;
}

void func_1518F858(u8 *arg0) {
    volatile s8 *index = (s8 *) (arg0 + 0x89);

    if (*index == -1) {
        return;
    }

    D_8008D680[*index]();
}

void func_1518F89C(u8 *state) {
    AttachmentCountRange *range = (AttachmentCountRange *)(state + 0x30);

    /* Begin attachment with a sampled count before consuming any pending steps. */
    range->count = func_150ADA68() * range->scale + range->base;
    func_1518F8E0(state);
}

typedef struct {
    u8 matrixIndex;
    u8 pad01[3];
    struct17 point;
} AttachmentPoint1518F8E0;

typedef struct {
    f32 count;
    u8 pad04[0x10];
    f32 base[2], range[2];
    u8 opacityBase, opacityRange;
    s16 timerBase, timerRange;
    u8 pad2A[2];
    s32 limit;
    u8 pad30[0x18];
    s32 group;
    u8 flags, pad4D[3];
    f32 scale;
} Emitter1518F8E0;

typedef struct {
    u8 *actor;
    u8 actorId, pad05[3];
    struct17 point;
    u8 matrixIndex, pad15;
    s16 timer;
    u8 flags, updateKind, releaseKind, pad1B;
    u8 *child, *owner;
} LinkedEffect1518F8E0;

extern s16 D_800E0968[];
extern s32 D_800E0990[];
extern f32 D_800A5480;
void func_15143134(f32 *, f32 *, u8 *);
u8 *func_1514B8E4(f32 *, f32 *, s16, u8, void *, f32, f32, f32, u8, u8, u8, s32, u8, s16, s16, s32, u8, s32);
struct224 *func_151D2BA4(void *, struct17 *, s32, u8, s32);

/* Consume pending steps even when the actor cannot emit an attached effect. */
void func_1518F8E0(u8 *owner) {
    u8 *actor = *(u8 **)(owner + 0x10);
    Emitter1518F8E0 *emitter = (Emitter1518F8E0 *)(owner + 0x30);
    f32 size[2];
    struct17 position;
    AttachmentPoint1518F8E0 *point;
    u8 *child;
    s32 group;
    LinkedEffect1518F8E0 link;
    u32 random;
    s32 tag;

    if (emitter->count > 1.0f) {
        if (*(u8 **)(actor + 0x1D4) && (actor[0x74] & 0xF) != 0xF) {
            do {
                if (*(s16 *)(owner + 0x20) < emitter->limit) {
                    group = emitter->group;
                    point = &((AttachmentPoint1518F8E0 *)D_800E0990[group])[
                        (u32)func_150ADA20() % (u16)D_800E0968[group]];
                    size[0] = emitter->base[0] + emitter->range[0] * func_150ADA68();
                    size[1] = emitter->base[1] + emitter->range[1] * func_150ADA68();
                    func_15143134(&point->point.unk0, &position.unk0,
                                  *(u8 **)(actor + 0x1D4) + point->matrixIndex * 64);
                    random = (u32)func_150ADA20();
                    tag = (func_150ADA20() & 1) ? 0x13 : 0x14;
                    child = func_1514B8E4(&position.unk0, size, -1,
                        (u8)(random % (emitter->opacityRange + 1) + emitter->opacityBase),
                        &D_800A5480, 0.0f, 1.0f, emitter->scale, 0, 0x23, 0, tag,
                        1, 1, 255, 0, owner[0xC], owner[1]);
                    if (child) {
                        link.actor = actor;
                        link.actorId = actor[0x3B];
                        link.point = point->point;
                        link.matrixIndex = point->matrixIndex;
                        link.timer = (u32)func_150ADA20() % (emitter->timerRange + 1) + emitter->timerBase;
                        link.flags = 1;
                        link.updateKind = (emitter->flags & 1) ? 1 : 0;
                        link.releaseKind = 0;
                        link.owner = owner;
                        link.child = child;
                        func_151D2BA4(&link, &position, 0, owner[0xC], owner[1]);
                    }
                }
                emitter->count -= 1.0f;
            } while (emitter->count > 1.0f);
        } else {
            do {
                emitter->count -= 1.0f;
            } while (emitter->count > 1.0f);
        }
    }
}

s32 func_1518FC04(u8 *arg0, ThreeWord1BA1D0 *arg1) {
    u8 *temp = *(u8 **) (arg0 + 0x2C);

    *(ThreeWord1BA1D0 *) (temp + 0x34) = *arg1;
    func_1514BE20(temp);
    return 1;
}

s32 func_1518FC44(u8 *arg0, ThreeWord1BA1D0 *arg1) {
    u8 *temp = *(u8 **) (arg0 + 0x2C);

    *(ThreeWord1BA1D0 *) (temp + 0x34) = *arg1;
    func_1514BF50(temp);
    return 1;
}

typedef struct {
    u8 reserved00[0x60]; f32 velocityScale, randomBase, randomRange, fixedValue;
    s16 low, high, timerBase, timerRange; u8 reserved78[4]; u8 flags;
} ReleaseMotionParameters1518FC84;
typedef struct ReleaseChainNode ReleaseChainNode;
typedef struct {
    u8 reserved00[0x1C]; s16 timer; u8 reserved1E[0x3A]; u32 flags;
    u8 reserved5C[0x10]; s16 low, high; u8 callback, event;
    u8 reserved72[0xD6]; f32 velocity[3], randomValue, fixedValue;
} ReleaseMotionChild1518FC84;
typedef struct {
    u8 reserved00[0x2C]; ReleaseMotionChild1518FC84 *child;
    ReleaseMotionParameters1518FC84 *parameters; struct17 origin;
} ReleaseMotionOwner1518FC84;
/* Initialize the released child from its linked motion parameters. */
void func_1518FC84(ReleaseChainNode *record, void *payload) {
    ReleaseMotionOwner1518FC84 *owner = (ReleaseMotionOwner1518FC84 *)record;
    struct17 *target = (struct17 *)payload;
    ReleaseMotionChild1518FC84 *child = owner->child;
    ReleaseMotionParameters1518FC84 *parameters = owner->parameters;
    u32 randomValue;
    f32 randomScale;
    if (parameters == NULL) {
        func_1516972C((struct102 *)child);
        return;
    }
    child->velocity[0] = (target->unk0 - owner->origin.unk0) * parameters->velocityScale;
    child->velocity[1] = (target->unk4 - owner->origin.unk4) * parameters->velocityScale;
    child->velocity[2] = (target->unk8 - owner->origin.unk8) * parameters->velocityScale;
    randomScale = func_150ADA68();
    child->randomValue = randomScale * parameters->randomRange + parameters->randomBase;
    child->fixedValue = parameters->fixedValue;
    child->low = parameters->low;
    child->high = parameters->high;
    randomValue = (u32)func_150ADA20();
    child->timer = (s16)(randomValue % (u32)((s32)parameters->timerRange + 1) + parameters->timerBase);
    child->callback = (parameters->flags & 1) ? 0x21 : 0x20;
    child->event = 0x24;
    child->flags |= 0x08000001;
}

typedef struct {
    struct127 *owner;
    u8 identifier;
} PresetOwnerPair1519021C;
extern f32 D_800A6760[], D_800A67C0[], D_800A6820[], D_800A8004;
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Capture the owner's identity and position, then attach the selected preset record. */
struct225 *func_1519021C(u8 *parentRecord, struct127 *actor, u8 preset,
                        s16 lifetime, u8 channel, s32 context) {
    struct225 *created;
    Header header;
    PresetOwnerPair1519021C owner;
    f32 values[8];
    u8 *parent;
    Header2 position;

    if (preset >= 24) {
        return NULL;
    }
    parent = parentRecord;
    values[0] = D_800A67C0[preset];
    values[1] = D_800A6760[preset];
    values[2] = D_800A6820[preset];
    values[3] = 1.0f;
    values[5] = 5.0f;
    values[4] = 0.0f;
    values[7] = 0.0f;
    values[6] = D_800A8004;
    header.unk0 = 2 | (lifetime == -1 ? 0 : 1);
    header.unk1 = 18;
    header.unk2 = lifetime == -1 ? 300 : lifetime;
    header.unk4 = 37;
    owner.owner = actor;
    owner.identifier = actor->unique_id;
    position.unk0 = (s32)actor->x_position;
    position.unk4 = (s32)actor->y_position;
    position.unk8 = (s32)actor->z_position;
    created = func_151602C0(&header, &position, 0, 255, 209, 0, 255, 0,
                           0x30, channel, context);
    if (created != NULL) {
        memcpy((u8 *)created + 0x18, &owner, 8);
        memcpy((u8 *)created + 0x20, values, 0x20);
        memcpy((u8 *)created + 0x40, &parent, 4);
    }
    return created;
}


void func_151903D0(u8 *arg0) {
    func_15163DEC(arg0, arg0 + 0x20);
    func_15163F50(arg0, arg0 + 0x18);
}

void func_15190400(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    u8 temp_a2;
    u8 temp_a3;

    if (arg2 == 0) {
        temp_v0 = *(s32 *)(arg0 + 0x18);
        temp_v1 = *(s32 *)arg1;
        temp_a2 = arg0[0x1C];
        temp_a3 = arg1[4];
        if (temp_v0 != temp_v1) {
            if (temp_a2 != temp_a3) {
                return;
            }
        }
        func_1516972C((struct102 *)arg0);
    }
}

void func_15190454(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x40);
    *(s32 *)(temp_v0 + 0x84) = 0;
}

/* Record type 37 clears the linked state before forwarding the record. */
void func_15190464(struct225 *record) {
    func_15190454((u8 *)record);
    func_151617C4(record);
}

void func_15190490(struct225 *record) {
    func_15190454((u8 *)record);
    func_151617E4(record);
}

void func_151904BC(u8 *record) {
    s32 soundKey;
    u8 *volatile resource;

    /* Re-read the link for release. Read the sound key after the callback. */
    if (*(u8 *volatile *)(record + 0x84) != NULL) {
        func_1516972C((struct102 *)*(u8 *volatile *)(record + 0x84));
    }
    soundKey = *(s32 *)(record + 0x10);
    resource = record + 0x30;
    func_1000FD38(func_1518E298, record, soundKey);
    func_151D2B4C(*(s32 *)(resource + 0x48));
}

void func_15190518(u8 *arg0) {
    struct {
        u8 *target;
        u8 code;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    func_1516944C(0x3E, &rec, 0x2A);
}

void func_15190550(u8 *arg0, void *arg1, u8 arg2) {
    void (*callback)(u8 *, void *, u8);

    if (arg2 == 0x2A) {
        func_151D33FC(arg0, arg1);
    }

    callback = D_8008D684[arg0[0x8A]];
    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
}

/* Emit one actor event per elapsed period and refresh the attached target. */
s32 func_151905BC(PeriodicActorEventNested151905BC *record) {
    PeriodicActorEventClock151905BC *clock = &record->clock;
    struct127 *base;
    s32 eventCode;
    s32 stride;
    struct126 *attached;

    clock->elapsed = (s32)((u32)clock->elapsed + (u32)D_800BE9E4);
    if (clock->elapsed >= clock->period) {
        base = D_800CC2D0;
        eventCode = 0x60021;
        stride = sizeof(struct127);
        do {
            func_1505D024(record->owner, eventCode, 0,
                          (s32)((u32)clock->eventTarget - (u32)base) / stride);
            clock->elapsed = (s32)((u32)clock->elapsed - (u32)clock->period);
        } while (clock->elapsed >= clock->period);
    }
    attached = record->owner->unk31C;
    if (attached != NULL && ((u8 *)attached)[0x84] == 0) {
        *(s16 *)((u8 *)attached + 0x46) = 1000;
    }
    return 1;
}

void func_151906C4(u8 *arg0) {
    u8 *target = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x31C);

    if (target != NULL) {
        target[0x1AC] = 0;
    }
}

void func_151906E0(u8 *arg0, s32 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x90;

    if (arg2 == 0x2D) {
        s32 temp_v1 = arg1[0];
        s32 temp_a2 = *(s32 *) (temp_v0 + 8);

        if (temp_v1 == temp_a2) {
            *(s32 *) (temp_v0 + 8) = arg1[1];
        } else if ((u32) arg1[1] - (u32) temp_a2 == 0) {
            *(s32 *) (temp_v0 + 8) = temp_v1;
        }
    }
}

void func_1519072C(u8 *arg0) {
    struct {
        s32 pad;
        s32 rec_ptr;
        struct {
            u8 *target;
            u8 code;
        } rec;
    } locals;

    locals.rec.target = arg0;
    locals.rec.code = *(arg0 + 0x3B);
    locals.rec_ptr = (s32)&locals.rec;
    func_151D343C(locals.rec_ptr, 0x2A);
    func_1518F45C(locals.rec_ptr, 0x49);
}

void func_15191B8C(s32, u8);
void *func_15167A68(s32, s32, s32, s32, u8, u8);
void *memcpy(void *, const void *, u32);
u8 func_151D8E20(void);
typedef struct {
    u8 *owner;
    u8 owner_id;
    u8 padding[7];
} OwnerBufferNotice1BA1D0;
/* Notify the owner, then allocate and initialize its payload buffer. */
void *func_15190770(struct185 *payload, s32 extraBytes, u8 priority, s32 context) {
    OwnerBufferNotice1BA1D0 notice;
    u8 *created;

    notice.owner = (u8 *)payload->unk0;
    notice.owner_id = ((u8 *)payload->unk0)[0x3B];
    func_15191B8C((s32)&notice, 14);
    created = func_15167A68(0x20, context, extraBytes + 0x300, 1, priority, 1);
    if (created == NULL) {
        return NULL;
    }
    memcpy(created + 0x10, payload, 12);
    *(u8 **)(created + 0x24) = created + 0x30;
    *(u8 **)(created + 0x28) = created + 0x300;
    *(s32 *)(created + 0x20) = 0;
    *(f32 *)(created + 0x1C) = 0.0f;
    bzero(created + 0x30, 0x2D0);
    created[0x2C] = func_151D8E20();
    return created;
}

/* Effect type 32 resets the active owner before the common handler. */
void func_15190840(struct102 *record) {
    func_15191400((ActiveResetOwner15191400 *)record);
    func_15169804(record);
}

void func_1519086C(struct102 *record) {
    func_15191400((ActiveResetOwner15191400 *)record);
    func_15169824(record);
}

typedef struct {
    f32 x, y, z;
} AttachmentPoint15190898;
typedef struct {
    f32 x, y;
} AttachmentPair15190898;
typedef struct {
    s16 base, range;
    AttachmentPair15190898 a, b;
} AttachmentPreset15190898;
typedef struct {
    AttachmentPoint15190898 pos;
    u8 bone, pad[3];
} AttachmentAnchor15190898;
typedef struct {
    u8 kind, pad[3];
    s32 count;
    AttachmentAnchor15190898 *anchors;
    f32 rate;
    s32 max;
    s16 base, range;
} AttachmentSetup15190898;
typedef struct {
    AttachmentPoint15190898 velocity;
    f32 accel, size;
    s16 start, end;
    f32 spin, scale;
    u8 kind, pad33, pad34, dx, dy, pad37[3];
    AttachmentPair15190898 a, b;
    u8 ground[36];
    u8 mode, pad93[3];
} AttachmentMotion15190898;
typedef struct {
    u8 pad0[28];
    s16 timer;
    u8 pad30[22];
    AttachmentPoint15190898 pos, prev;
    u8 pad76[12];
    u32 flags;
    u8 pad92[180];
    AttachmentMotion15190898 motion;
} AttachmentChild15190898;
typedef struct AttachmentSlot15190898 {
    AttachmentChild15190898 *child;
    s32 ticks;
    struct AttachmentSlot15190898 *next;
} AttachmentSlot15190898;
typedef struct {
    s32 active;
    u8 pad4[55];
    u8 tag;
    u8 pad60[220];
    f32 height;
    u8 pad284[184];
    u8 *bones;
} AttachmentParent15190898;
typedef struct {
    u8 pad0[16];
    AttachmentParent15190898 *actor;
    u8 tag, pad21;
    s16 timer;
    u8 flags, pad25, setup, pad27;
    f32 amount;
    s32 used;
    AttachmentSlot15190898 *slots;
    u8 pad40[4];
    u8 mode;
} AttachmentEmitter15190898;
typedef struct {
    u8 id, pad1;
    u16 flags;
    s16 timer;
    u8 pad6[2];
    s32 a, b;
    u8 r, g, b2, alpha;
    f32 p, q;
    AttachmentPoint15190898 pos, prev, scale;
    s32 d;
    u8 opacity, extra, pad70[18];
} AttachmentSpawn15190898;
extern f32 D_800A8014;
extern AttachmentSetup15190898 D_8008FA70[];
extern u8 D_800AB310[], D_800AB404[];
void func_1504715C(void *, void *);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
u8 *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);
/* Follow bone anchors until each child detaches, then reuse free slots for new effects. */
void func_15190898(AttachmentEmitter15190898 *self) {
    AttachmentEmitter15190898 *volatile owner = self;
    u8 done = 0;
    AttachmentSetup15190898 *setup;
    AttachmentSlot15190898 *slot, *tail, *head;
    s32 i, freeCount;
    u8 available;
    AttachmentMotion15190898 *motion;
    AttachmentEmitter15190898 *emitter;
    AttachmentPreset15190898 *preset;
    f32 dz;
    f32 scale;
    AttachmentChild15190898 *child;
    AttachmentSpawn15190898 spawn;
    AttachmentMotion15190898 data;
    s32 choice;
    s32 anchorIndex;
    u8 *other;
    if (self->flags & 1) {
        self->timer -= D_800BE9E4;
        if (self->timer < 0) {
            done = 1;
        }
    }
    if (!done && (!self->actor->active || self->actor->tag != self->tag)) {
        done = 1;
    }
    if (done) {
        goto finish;
    }
    {
        if (self->actor->bones) { /* Thread unused entries into a circular list for random selection. */
            head = NULL;
            tail = NULL;
            freeCount = 0;
            setup = &D_8008FA70[self->setup];

            for (i = 0, slot = self->slots; i < setup->count; i++, slot++) {
                if (slot->child) {
                    slot->child->prev = slot->child->pos;
                    func_15143134(&setup->anchors[i].pos.x, &slot->child->pos.x,
                                  self->actor->bones + setup->anchors[i].bone * 64);
                    slot->ticks -= D_800BE9E4;
                    if (slot->ticks < 0) {
                        f32 dx;
                        child = slot->child;
                        dx = (child->pos.x - child->prev.x);
                        dz = (child->pos.z - child->prev.z);
#if defined(__sgi) && !defined(__GNUC__)
                        /* Finish both displacement calculations before IDO loads the velocity scale. */
scaleDetachedVelocity:
#endif
                        scale = D_800BE9A8;
                        motion = &slot->child->motion;
                        preset = &((AttachmentPreset15190898 *)D_800A9D40)[motion->kind];

                        motion->velocity.x = dx * scale;
                        motion->velocity.z = dz * scale;
                        motion->velocity.y = 0;
                        func_1513F680((struct171 *)slot->child, 13, 18, 0, 13);
                        slot->child->timer = ((u32)func_150ADA20() % (preset->range + 1)) + preset->base;
                        slot->child->flags |= 1;
                        slot->child = NULL;
                        self->used--;
                        available = 1;
                    } else {
                        available = 0;
                    }
                } else {
                    available = 1;
                }
                if (available) {
                    freeCount++;
                    if (tail == NULL) {
                        tail = slot;
                    }
                    slot->next = head;
                    head = slot;
                }
            }
            if (!freeCount) {
                goto finish;
            }
            {
                self->amount += setup->rate * D_800BE9A4;
                if (!(self->amount > 1.0f)) {
                    goto finish;
                }
                {
                    u8 flags;
                    tail->next = head;
                    preset = &((AttachmentPreset15190898 *)D_800A9D40)[setup->kind];
                    data.velocity.x = data.velocity.y = data.velocity.z = 0;
                    data.size = D_800A8014;
                    data.spin = 0;
                    data.accel = -1.0f;
                    data.start = 15;
                    data.end = 17;
                    data.scale = D_800A8014;
                    data.kind = setup->kind;
                    func_1504715C(data.ground, self->actor);
                    data.mode = self->mode;
                    spawn.id = D_800AB310[self->mode];
                    spawn.flags = 4097;
                    spawn.timer = 300;
                    spawn.a = 0;
                    spawn.b = 0;
                    spawn.r = spawn.g = spawn.b2 = 0;
                    spawn.alpha = 255;
                    spawn.prev.x = spawn.prev.y = spawn.prev.z = 0;
                    spawn.scale.x = spawn.scale.y = spawn.scale.z = 1.0f;
                    spawn.d = 0;
                    spawn.extra = 255;
                    data.pad33 = data.pad34 = 0;
                    do {
                        choice = ((u32)func_150ADA20() % (freeCount));
                        while (choice--) {
                            tail = head;
                            head = tail->next;
                        }
                        {
                            anchorIndex = head - self->slots;
                            spawn.opacity = ((u32)func_150ADA20() % (101)) + 100;
                            spawn.p = 0;
                            spawn.q = 0;
                            data.a = preset->a;
                            data.b = preset->b;
                            data.dx = ((u32)func_150ADA20() % (5)) + 4;
                            data.dy = ((u32)func_150ADA20() % (5)) + 4;
                            func_15143134(&setup->anchors[anchorIndex].pos.x, &spawn.pos.x,
                                          self->actor->bones + setup->anchors[anchorIndex].bone * 64);
                        }
                        spawn.prev = spawn.pos;
                        if (spawn.pos.y - data.a.y - data.b.y > self->actor->height) {
                            flags = ((u32)func_150ADA20() % (1)); /* Retail consumes this draw even
                                                                     though the flag is always zero. */
                            child =
                                func_1513D524(&spawn, 12, 0, 0, 13,
                                              (D_800AB404[self->mode] ? 0 : 2) | flags, 96, 255, 0);
                            head->child = child;
                            if (!child) {
                                goto advance;
                            }
                            {
                                memcpy(&child->motion, &data, 96);
                                head->ticks = ((u32)func_150ADA20() % (setup->range + 1)) + setup->base;
                                freeCount--;
                                head = head->next;
                                tail->next = head;
                                self->used++;
                            }
                        }
                    advance:
                        self->amount -= 1.0f;
                        emitter = owner;
                        if (!(self->amount > 1.0f && freeCount && emitter->used < setup->max)) {
                            break;
                        }
                    } while (1);
                }
            }
        } else {
            /* Without bone data, transfer the attachment to the fallback effect. */
            done = 1;
            {
                s16 timer;
                u8 flags;
                if (self->flags & 1) {
                    flags = 1;
                    timer = self->timer;
                } else {
                    flags = 0;
                    timer = 300;
                }
                if ((other = func_151491F4(timer, -1, 13, flags, 8, 12, 255, 0)) != NULL) {
                    memcpy(other + 40, &self->actor, 12);
                }
            }
        }
    }
finish:
    if (done) {
        func_1516972C((struct102 *)self);
    }
}


/* Advance two phase bytes and ease the planar position toward their sampled offsets. */
s32 func_15190F9C(u8 *state) {
    f32 secondSample;
    f32 firstCurrent;
    f32 firstSample;
    f32 secondCurrent;
    u8 *parameters = state;

    state[0x131] += (s32)*(s8 *)(state + 0x133) * (u32)D_800BE9E4;
    state[0x132] += (s32)*(s8 *)(state + 0x134) * (u32)D_800BE9E4;
    firstSample = func_151423D8((u8)(state[0x131] - 0x40));
    parameters += 0x110;
    secondSample = func_151423D8((u8)(parameters[0x22] - 0x40));

    firstCurrent = *(f32 *)(state + 0x2C);
    secondCurrent = *(f32 *)(state + 0x30);
    *(f32 *)(state + 0x2C) +=
        ((*(f32 *)(parameters + 0x28) + *(f32 *)(parameters + 0x30) * firstSample)
         - firstCurrent) * 0.5f;
    *(f32 *)(state + 0x30) +=
        ((*(f32 *)(parameters + 0x2C) + *(f32 *)(parameters + 0x34) * secondSample)
         - secondCurrent) * 0.5f;
    return 1;
}

extern f32 D_800DD1E8[];
extern f32 D_800DD1D8[];
extern f32 D_800BE9A8;
extern f32 D_800A8018;
f32 sinf(f32);
f32 cosf(f32);

/* Tilt the quad by the projected endpoint displacement for the selected view. */
Vtx *func_1519108C(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 cosine, sine;
    f32 across, down, along, rise;
    f32 projection, sign;
    f32 angleLimit, angle;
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

    /* Clamp the angle before applying the direction of the tilt. */
    sign = -1.0f;
    projection = (D_800DD1E8[view] * (*(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34)) -
                  (*(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C)) * D_800DD1D8[view]) * D_800BE9A8;
    if (projection < 0.0f) {
        sign = 1.0f;
        projection = -projection;
    }
    angle = *(f32 *)(actor + 0x12C) * sqrtf(projection);
    angleLimit = D_800A8018;
    if (angle > angleLimit) {
        angle = angleLimit;
    }
    angle *= sign;
    sine = sinf(angle);
    cosine = cosf(angle);
    across = *(f32 *)(actor + 0x2C) * cosine;
    rise = *(f32 *)(actor + 0x2C) * sine;
    down = *(f32 *)(actor + 0x30) * cosine;
    along = *(f32 *)(actor + 0x30) * sine;

    cursor[0].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * -across);
    cursor[0].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + rise);
    cursor[0].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * -across);
    cursor[0].v.flag = 0;

    cursor[1].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * across);
    cursor[1].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - rise);
    cursor[1].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * across);
    cursor[1].v.flag = 0;

    cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * (across - along));
    cursor[2].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - rise - down);
    cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * (across - along));
    cursor[2].v.flag = 0;

    cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + D_800DD1E8[view] * -(across + along));
    cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + rise - down);
    cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - D_800DD1D8[view] * -(across + along));
    cursor[3].v.flag = 0;
    return first;
}

/* Reset active entries, reseed their live actor timers, then clear the owner list. */
void func_15191400(ActiveResetOwner15191400 *owner) {
    ActiveResetEntry15191400 *entry;
    ActiveResetPreset15191400 *preset;
    s32 index;
    u32 random;
    u8 *state;

    owner->value1C = 0.0f;
    owner->state20 = 0;
    entry = owner->entries;
    for (index = 0; index < 60; index++, entry++) {
        if (entry->actor != NULL) {
            state = entry->actor + 0x110;
            preset = &D_800A9D40[state[0x20]];
            *(f32 *)(state + 0) = 0.0f;
            *(f32 *)(state + 4) = 0.0f;
            *(f32 *)(state + 8) = 0.0f;
            func_1513F680((struct171 *)entry->actor, 13, 18, 0, 13);
            random = (u32)func_150ADA20();
            *(s16 *)(entry->actor + 0x1C) = random % (preset->range + 1U) + preset->base;
            *(u32 *)(entry->actor + 0x58) |= 1;
        }
    }
    bzero(owner->entries, 0x2D0);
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

extern f32 D_800A801C, D_800A8020;
s32 func_1514672C(struct17 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
void func_151DBCBC(u8, f32, s16, s16 *, struct17 *, u8, s32);
void func_151D9B8C(u8, f32, u8, s16 *, struct17 *, s16, u8, u8, u8, u8, s32);
void func_151DAB58(u8, f32, u8, void *, u8, u8, s32);

/* Advance both endpoints and retire the record after a ground impact. */
s32 func_15191520(u8 *record) {
    struct ImpactMotion15191520 {
        f32 vx, vy, vz, acceleration, damping;
        u8 retained14[4];
        f32 blend;
        u8 retained1C[0x1C];
        HeightResult71820 hit;
        u8 type;
    } *motion = (void *)(record + 0x110);
    f32 dz, dy, dx;
    s8 keep = 1;
    f32 oldY, oldZ, oldX;

    oldY = *(f32 *)(record + 0x38);
    oldX = motion->vx;
    oldZ = motion->vz;
    motion->vx *= motion->damping * D_800BE9A4;
    motion->vz *= motion->damping * D_800BE9A4;

    /* Average horizontal speeds and integrate the vertical acceleration. */
    dx = (motion->vx + oldX) * 0.5f * D_800BE9A4;
    dy = motion->vy * D_800BE9A4 + (motion->acceleration * D_800BE9A4) * D_800BE9A4 * 0.5f;
    dz = (motion->vz + oldZ) * 0.5f * D_800BE9A4;
    motion->vy += motion->acceleration * D_800BE9A4;

    *(f32 *)(record + 0x34) += dx;
    *(f32 *)(record + 0x38) += dy;
    *(f32 *)(record + 0x3C) += dz;
    *(f32 *)(record + 0x40) += dx;
    *(f32 *)(record + 0x44) += dy;
    *(f32 *)(record + 0x48) += dz;

    /* Scale the separation after translating the pair. */
    *(f32 *)(record + 0x40) =
        (*(f32 *)(record + 0x40) - *(f32 *)(record + 0x34)) * motion->blend + *(f32 *)(record + 0x34);
    *(f32 *)(record + 0x44) =
        (*(f32 *)(record + 0x44) - *(f32 *)(record + 0x38)) * motion->blend + *(f32 *)(record + 0x38);
    *(f32 *)(record + 0x48) =
        (*(f32 *)(record + 0x48) - *(f32 *)(record + 0x3C)) * motion->blend + *(f32 *)(record + 0x3C);

    {
        struct17 point;

        /* Test the lower edge from the previous height to the updated height. */
        point.unk0 = *(f32 *)(record + 0x34);
        point.unk4 = oldY - *(f32 *)(record + 0x30);
        point.unk8 = *(f32 *)(record + 0x3C);
        if (!func_1514672C(&point)) {
            return 0;
        }
        if (func_15046C80(&point.unk0, 0, *(f32 *)(record + 0x38) - *(f32 *)(record + 0x30), &motion->hit)) {
            point.unk4 = motion->hit.height;
            if (motion->hit.state == 3) {
                func_151DBCBC(motion->type, *(f32 *)(record + 0x30) * *(f32 *)(record + 0x2C) * 0.25f,
                              record[0x5C], motion->hit.vertices, &point, record[0xC], record[1]);
            } else if (func_150ADA20() & 1) {
                func_151D9B8C(motion->type, *(f32 *)(record + 0x30) * *(f32 *)(record + 0x2C) * D_800A801C,
                              record[0x5C], motion->hit.vertices, &point, (u32)func_150ADA20() % 41 + 80,
                              1, 1, 0, record[0xC], record[1]);
            } else {
                func_151DAB58(motion->type, *(f32 *)(record + 0x30) * *(f32 *)(record + 0x2C) * D_800A8020,
                              record[0x5C], &point, 1, record[0xC], record[1]);
            }
            keep = 0;
        }
    }
    return keep;
}

s32 func_1519187C(u8 *arg0) {
    Generated1BA1D0Record *self = (void *) arg0;
    s32 temp_v0 = self->timer;

    if (temp_v0 < self->limit) {
        s32 temp_v1 = temp_v0 * (u32) self->scale;

        if (temp_v1 < self->value) {
            self->value = temp_v1;
        }
    }
    return 1;
}

/* Release invalid owner links, or emit the owner payload before releasing the record. */
void func_151918BC(u8 *record) {
    /* Preserve the retail frame and the release flag spill at incoming SP - 9. */
    s32 unused[2];
    u8 release = 0;
    u8 *owner = *(u8 **)(record + 0x28);
    u8 *payload;

    (void)unused;
    if (*(s32 *)owner == 0) {
        release = 1;
    } else if (record[0x2C] != owner[0x3B]) {
        release = 1;
    }
    if (!release && *(s32 *)(owner + 0x1D4) != 0) {
        payload = record + 0x28;
        release = 1;
        if (record[0xD] & 1) {
            /* Copy the lifetime before setting the payload flag. */
            *(s16 *)(payload + 6) = *(s16 *)(record + 0xE);
            payload[8] |= 1;
        } else {
            *(s16 *)(payload + 6) = 300;
        }
        func_15190770((struct185 *)payload, 0, record[0xC], record[1]);
    }
    if (release) {
        func_1516972C((struct102 *)record);
    }
}

/* Apply owner-scoped event state, release, or generic forwarding.
 * The volatile parameter reads preserve the callback's retail stack homes and
 * final command-byte reload; the owner tests and state changes remain C. */
void func_15191980(OwnerEventRecord15191980 *record,
                   OwnerEvent15191980 *volatile event, s32 rawCommand) {
    OwnerEvent15191980 *forwarded;
    u8 **ownerSlot = &record->owner;

    if (((u8 *)&rawCommand)[3] == 0x0D) {
        if (event->owner != record->owner && event->ownerId != record->ownerId) {
            return;
        }
        record->flags |= 1;
        record->timer = 100;
        return;
    }

    /* Capture the forwarding argument before testing release commands. */
    forwarded = event;
    goto checkRelease;
checkRelease:
    if (((u8 *)&rawCommand)[3] == 0x0C ||
        ((u8 *)&rawCommand)[3] == 0x50 ||
        ((u8 *)&rawCommand)[3] == 0x0E) {
        if (event->owner != record->owner && event->ownerId != record->ownerId) {
            return;
        }
        func_1516972C((struct102 *)record);
        return;
    }
    if (((u8 *)&rawCommand)[3] == 0x4E) {
        func_1516972C((struct102 *)record);
        return;
    }
    /* The owner ID follows the pointer at record offset 0x14. */
    func_15169850((s32)forwarded, ((volatile u8 *)&rawCommand)[3],
                  (s32)ownerSlot, (s32)(ownerSlot + 1), (s32)record);
}

/* Release matching owner events before applying timer or forwarding commands.
 * Keep the event pointer and command byte in their retail argument homes. */
void func_15191A84(OwnerEventRecord15191A84 *record,
                   OwnerEvent15191980 *volatile event, s32 rawCommand) {
    OwnerEvent15191980 *forwarded;
    u8 **ownerSlot = &record->owner;

    if (((u8 *)&rawCommand)[3] == 0x0C ||
        ((u8 *)&rawCommand)[3] == 0x0E ||
        ((u8 *)&rawCommand)[3] == 0x50) {
        if (event->owner != record->owner && event->ownerId != record->ownerId) {
            return;
        }
        func_1516972C((struct102 *)record);
        return;
    }
    if (((u8 *)&rawCommand)[3] == 0x4E) {
        func_1516972C((struct102 *)record);
        return;
    }
    /* Retail saves the forwarding argument before testing the timer command. */
    forwarded = event;
    if (((u8 *)&rawCommand)[3] == 0x0D) {
        if (event->owner != record->owner && event->ownerId != record->ownerId) {
            return;
        }
        {
            u8 flags = record->flags;

            record->timer = 100;
            /* Finish the timer store before enabling the timed state. */
            goto enableTimer;
enableTimer:
            record->flags = flags | 1;
        }
        return;
    }
    /* The owner ID immediately follows the owner pointer in this record. */
    func_15169850((s32)forwarded, ((volatile u8 *)&rawCommand)[3],
                  (s32)ownerSlot, (s32)(ownerSlot + 1), (s32)record);
}

void func_15191B8C(s32 arg0, u8 arg1) {
    OneWord1BA1D0 tmp;

    tmp.val = D_800A8010;
    func_151494E0(arg0, arg1);
    func_15169260(&tmp, 1, arg0, arg1);
}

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
    s32 flip;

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
