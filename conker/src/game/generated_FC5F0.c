#include <ultra64.h>
typedef struct {
    f32 fraction;
    s16 characters;
    u8 reserved[2];
} TextRevealPayloadFC5F0;
typedef struct { u8 bytes[5]; } TextRevealHeaderFC5F0;
extern TextRevealHeaderFC5F0 D_800A0880;
extern f32 D_800A0888;
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, s32, ...);
typedef struct {
    u8 tag;
    u8 pad01[3];
    u8 *source;
    u8 active;
    u8 pad09[3];
    u8 *start;
    u8 *next;
    u8 length, index;
    u8 pad16[2];
    u8 *buffers[2];
    u8 *payload;
    s8 kind;
    u8 flags;
    u8 pad26[2];
} TextDescriptorFC5F0;
void *func_15149130(s16, s8, s8, s8, u8, u8, u32, u8, s32);
void func_1516972C(u8 *);
typedef struct {
    s32 value;
    u8 tag;
} LinkStateFC5F0;
extern f32 D_800A0878, D_800A087C, D_800BE9A4;
f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern s32 D_80082FA0;
/* The view byte occupies the first byte of a word-aligned descriptor cell. */
typedef union {
    u8 byte;
    s32 word;
} TransitionViewFC5F0;
typedef struct {
    f32 position[2];
    f32 scale[2];
    u8 tag;
    s16 id;
    u16 flags;
    s16 size0, size1;
    u8 kind, field1B, field1C, field1D, duration, field1F;
    u8 field20, field21, field22, opacity;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 field40, field41;
    TransitionViewFC5F0 view;
    f32 field48, field4C, field50, field54;
} TransitionDescriptorFC5F0;
typedef struct {
    u8 state;
    f32 field04, field08, field0C;
} TransitionPayloadFC5F0;
void *func_1515548C(void *, s32, s32 *, s32, s32, u8, s32);
extern f32 D_800BE9A4;
extern u8 (*D_8008FCD0[])(void);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
f32 sinf(f32);
typedef struct {
    f32 x, y;
} BurstPositionFC5F0;
typedef struct {
    BurstPositionFC5F0 position;
    f32 scale[2];
    u8 tag;
    s16 id;
    u16 flags;
    s16 size0, size1;
    u8 kind, field1B, field1C, field1D, duration, field1F;
    u8 field20, field21, field22, opacity;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 field40, field41;
    TransitionViewFC5F0 view;
    f32 field48, field4C, field50, field54;
} BurstDescriptorFC5F0;
typedef struct {
    f32 velocityX, velocityY, acceleration, floor;
} BurstPayloadFC5F0;
void func_151CF898(u8 *, f32, f32);
extern u8 D_800CC2D0[];
void *memcpy(void *dst, const void *src, unsigned int len);
extern s32 D_80088890;
extern s32 D_80088894;
extern s32 D_80088898;
extern s32 D_8008889C;
extern s32 D_800BE9E4;
extern s32 (*D_800888A0[])(u8 *arg0);
extern s32 (*D_800888B0[])(u8 *arg0, u8 *arg1, u8 arg2);

typedef struct {
    u8 pad0[0x14];
    u8 size;
    u8 index;
    u8 pad16[2];
    u8 *buffers[2];
} BufferState;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    s32 first, second;
    u8 firstId, secondId;
} LinkSwap;

/* Event packets use different layouts for removal and link replacement. */
void func_150CF484(u8 *record, u8 *packet, u8 event) {
    LinkStateFC5F0 *link;
    s32 first;

    link = (LinkStateFC5F0 *)(record + 0x28);
    if (event == 0) {
        first = *(s32 *)packet;
        if (first == link->value || link->tag == packet[4]) {
            func_1516972C(record);
        }
    } else {
        if (event == 0x2D) {
            const LinkSwap *swap = (const LinkSwap *)packet;
            if (link->value == swap->first) {
                link->value = swap->second;
                link->tag = swap->secondId;
            } else if (link->value == swap->second) {
                link->value = swap->first;
                link->tag = swap->firstId;
            }
        }
    }
}

void func_150CF530(s32 arg0) {
    func_151CF898(D_800CC2D0, *(f32 *) (D_800CC2D0 + 0x18) + 300.0f, -10000.0f);
}

void func_150CF578(s32 arg0) {
    s32 value = D_800BE9E4;
    s32 temp = value * 28;

    D_80088890 += value * 26;
    D_80088894 -= temp;
    D_80088898 -= temp;
}

/* Publish the two scrolling texture-tile windows. */
Gfx *func_150CF5E8(Gfx *commands) {
    gDPSetTileSize(commands++, 0, D_80088890 >> 7, D_80088894 >> 7, 0x47E, 0x47E);
    gDPSetTileSize(commands++, 1, D_80088898 >> 7, D_8008889C >> 7, 0x47E, 0x47E);
    return commands;
}

/* Create the fixed descriptor and attach its transition payload. */
void func_150CF680(s16 id, u8 slot, s32 context) {
    TransitionDescriptorFC5F0 descriptor;
    TransitionPayloadFC5F0 payload;
    u8 *event;

    descriptor.position[1] = 72.0f;
    descriptor.tag = 0xC1;
    descriptor.id = id;
    descriptor.flags = 0x31;
    descriptor.size0 = 1;
    descriptor.size1 = 0xFF;
    descriptor.kind = 8;
    descriptor.field1B = 0xFF;
    descriptor.field1C = 0xFF;
    descriptor.field1D = 0xFF;
    descriptor.duration = 0xFF;
    descriptor.field1F = 0xFF;
    descriptor.field20 = 0xFF;
    descriptor.field21 = 0xFF;
    descriptor.field22 = 0xFF;
    descriptor.opacity = 0xFF;
    descriptor.field28 = 0x200004;
    payload.state = 0;
    payload.field04 = 0.0f;
    descriptor.position[0] = -300.0f;
    payload.field08 = -300.0f;
    payload.field0C = 0.0f;
    descriptor.scale[1] = 7.5f;
    descriptor.scale[0] = 7.5f;
    descriptor.field24 = 0;
    descriptor.field2C = 0x9F0601;
    descriptor.field40 = 0;
    descriptor.field41 = 10;
    descriptor.field30 = 23;
    descriptor.field34 = 68;
    descriptor.field38 = 128;
    descriptor.field3C = 32;
    descriptor.field4C = 1.0f;
    descriptor.field48 = 1.0f;
    descriptor.field54 = 0.0f;
    descriptor.field50 = 0.0f;
    descriptor.view.byte = D_80082FA0;
    event = func_1515548C(&descriptor, 12, 0, 0, 16, slot, context);
    if (event != 0) {
        memcpy(event + 0x70, &payload, 16);
    }
}

/* Advance the transition and emit randomized children on completion. */
s32 func_150CF800(u8 *record) {
    f32 progress;
    BurstDescriptorFC5F0 descriptor;
    BurstPayloadFC5F0 payload;
    TransitionPayloadFC5F0 *transition;
    u8 *child;
    s8 count;
    u8 flag0;
    s32 flag1;

    transition = (TransitionPayloadFC5F0 *)(record + 0x70);
    if (transition->state & 1) {
        transition->field04 += 0.1900000125f * D_800BE9A4;
        progress = transition->field04;
        if (progress >= 1.0f) {
            transition->field04 = 1.0f;
            transition->state &= ~1;
            count = (func_150ADA20() & 3) + 2;
            payload.floor = *(f32 *)(record + 0x14) + 15.0f;
            descriptor.position = *(BurstPositionFC5F0 *)(record + 0x10);
            descriptor.size0 = 12;
            descriptor.size1 = 21;
            descriptor.field1B = 0xFF;
            descriptor.field1C = 0xFF;
            descriptor.field1D = 0xFF;
            descriptor.field1F = 0xFF;
            descriptor.field20 = 0xFF;
            descriptor.field21 = 0xFF;
            descriptor.field22 = 0xFF;
            descriptor.opacity = 0xFF;
            descriptor.kind = 0;
            descriptor.field24 = 0;
            descriptor.field28 = 0x200004;
            descriptor.field2C = 0x9F0601;
            descriptor.field40 = 0;
            descriptor.field41 = 10;
            descriptor.field30 = 23;
            descriptor.field34 = 68;
            descriptor.field38 = 128;
            descriptor.field3C = 32;
            descriptor.field48 = 1.0f;
            descriptor.field4C = 1.0f;
            descriptor.field54 = 0.0f;
            descriptor.field50 = 0.0f;
            descriptor.view.byte = D_80082FA0;
            if (count > 0) {
                /* Reuse the completed-progress temporary as the child speed range. */
                progress = 2.0f;
                do {
                    descriptor.duration = func_150ADA20() % 101U + 155;
                    descriptor.tag = D_8008FCD0[2]();
                    flag1 = func_150ADA20();
                    func_15143874((s16)((u32)flag1 % 65U - 160),
                        func_150ADA68() * progress + 2.5f, &payload.velocityX, &payload.velocityY);
                    payload.acceleration = func_150ADA68() * 0.3330000043f + 0.4040000141f;
                    descriptor.scale[1] = descriptor.scale[0] = func_150ADA68() * 1.789999962f + 1.699999928f;
                    descriptor.id = func_150ADA20() % 26U + 30;
                    if (func_150ADA20() & 1) {
                        flag0 = 2;
                    } else {
                        flag0 = 0;
                    }
                    if (func_150ADA20() & 1) {
                        flag1 = 4;
                    } else {
                        flag1 = 0;
                    }
                    descriptor.flags = flag1 | 1 | flag0 | 0x38;
                    child = func_1515548C(&descriptor, 13, 0, 0, 16, record[0xC], record[1]);
                    if (child != 0) {
                        memcpy(child + 0x70, &payload, 16);
                    }
                    count--;
                } while (count > 0);
            }
            progress = transition->field04;
        }
        *(f32 *)(record + 0x10) = transition->field08 + progress * transition->field0C;
        *(f32 *)(record + 0x14) = sinf(transition->field04 * 3.141592741f) * -17.5f + 72.0f;
    }
    return 1;
}

void func_150CFBEC(u8 *arg0, f32 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x70;

    if (arg2 == 0x52) {
        *temp_v0 |= 1;
        *(f32 *) (temp_v0 + 4) = 0.0f;
        *(f32 *) (temp_v0 + 8) = *(volatile f32 *) (arg0 + 0x10);
        *(f32 *) (temp_v0 + 0xC) = *arg1 - *(volatile f32 *) (arg0 + 0x10);
    }
}

s32 func_150CFC38(f32 arg0) {
    f32 value = arg0;

    func_1515572C(&value, 0x52);
}

/* Advance the child and damp its velocity after crossing the floor. */
s32 func_150CFC60(u8 *record) {
    f32 velocityY = *(f32 *)(record + 0x74);
    f32 acceleration = *(f32 *)(record + 0x78);
    f32 *motion;

    *(f32 *)(record + 0x10) += *(f32 *)(record + 0x70) * D_800BE9A4;
    *(f32 *)(record + 0x14) += velocityY * D_800BE9A4 + 0.5f * acceleration * D_800BE9A4 * D_800BE9A4;
    *(f32 *)(record + 0x74) = velocityY + acceleration * D_800BE9A4;
    motion = (f32 *)(record + 0x70);
    if (*(f32 *)(record + 0x7C) < *(f32 *)(record + 0x14)) {
        *(f32 *)(record + 0x14) = motion[3];
        velocityY = fabsf(motion[1]);
        motion[0] *= D_800A0878;
        motion[1] = velocityY * D_800A087C;
    }
    return 1;
}

u8 *func_150CFD20(u8 *arg0) {
    if (*arg0 != 0xBD && *arg0 != 0) {
        do {
            arg0++;
        } while (*arg0 != 0xBD && *arg0 != 0);
    }
    return arg0;
}

u8 *func_150CFD5C(u8 *arg0) {
    if (*arg0 != 0) {
        do {
            arg0++;
        } while (*arg0 != 0);
    }
    return arg0;
}

s32 func_150CFD84(u8 *arg0, u8 **arg1) {
    u8 *end = (u8 *) func_150CFD20(arg0);

    *arg1 = end;
    return end - arg0;
}

s32 func_150CFDB8(u8 *arg0) {
    s32 max = 0;
    u8 *end = func_150CFD5C(arg0);
    u8 *next;

    if (arg0 < end) {
        do {
            s32 len = func_150CFD84(arg0, &next);

            if (max < len) {
                max = len;
            }
            arg0 = next + 1;
        } while (arg0 < end);
    }
    return max;
}

void func_150CFE3C(u8 *arg0) {
    BufferState *state;

    memcpy(*(void **) (arg0 + *(arg0 + 0x3D) * 4 + 0x40),
           *(void **) (arg0 + 0x34), *(arg0 + 0x3C));
    state = (BufferState *) (arg0 + 0x28);
    state->buffers[state->index][state->size] = 0;
}

void func_150CFE98(u8 *arg0) {
    u8 *sub = arg0 + 0x28;

    if (**(u8 **) (arg0 + 0x38) != 0) {
        *(sub + 0x14) = (u8) func_150CFD84(
            *(u8 **) (sub + 0xC) = *(u8 **) (sub + 0x10) + 1,
            (u8 **) (sub + 0x10));
        *(sub + 0x15) ^= 1;
        func_150CFE3C(arg0);
        *(sub + 0x8) |= 1;
    }
}

/* Allocate the descriptor, payload, and two terminated line buffers. */
void *func_150CFF10(u8 tag, u8 *text, s16 duration, s32 payloadBytes, s8 kind,
                    u8 flags, u8 view, s32 owner) {
    TextDescriptorFC5F0 descriptor;
    u8 *record;
    u32 lineBytes;
    TextDescriptorFC5F0 *state;

    descriptor.index = 0;
    descriptor.active = 1;
    descriptor.source = text;
    descriptor.start = text;
    descriptor.flags = flags;
    descriptor.kind = kind;
    descriptor.tag = tag;
    descriptor.length = func_150CFD84(text, &descriptor.next);
    descriptor.buffers[0] = 0;
    descriptor.buffers[1] = 0;
    descriptor.payload = 0;
    lineBytes = (u32)func_150CFDB8(text) + 1;
    record = func_15149130(duration, -1, -1, 5, 3, 0x47,
        (u32)payloadBytes + (lineBytes - 1) * 2 + 0x2A, view, owner);
    if (record != 0) {
        state = (TextDescriptorFC5F0 *)(record + 0x28);
        memcpy(state, &descriptor, 0x28);
        state->payload = (u8 *)state + 0x28;
        state->buffers[0] = (u8 *)((u32)state->payload + (u32)payloadBytes);
        state->buffers[1] = (u8 *)((u32)state->buffers[0] + lineBytes);
        *state->buffers[0] = 0;
        *state->buffers[1] = 0;
        func_150CFE3C(record);
    }
    return record;
}

s32 func_150D0034(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *sub;

    if (*(volatile s8 *) (arg1 + 0x4C) == -1) {
        sub = arg1 + 0x28;
    } else {
        if (D_800888A0[*(volatile s8 *) (arg1 + 0x4C)](arg1) == 0) {
            *(s16 *) (arg1 + 0xE) = -1;
            return (s32) arg0;
        }
        sub = arg1 + 0x28;
    }
    *(sub + 8) &= ~1;
    return (s32) arg0;
}

void func_150D00C0(u8 *arg0, u8 *arg1, u8 arg2) {
    if (arg2 == 0x51) {
        if (*(arg0 + 0x28) == *arg1) {
            func_150CFE98(arg0);
        }
    } else {
        s32 (*fn)(u8 *, u8 *, u8) = D_800888B0[*(arg0 + 0x4D)];

        if (fn != 0) {
            fn(arg0, arg1, arg2);
        }
    }
}

void func_150D0134(u8 arg0, u8 *arg1, s16 arg2, u8 arg3, s32 arg4) {
    u8 zero[8];
    void *result;

    zero[0] = 0;
    result = func_150CFF10(arg0, arg1, arg2, 8, 0, 0, arg3, arg4);
    if (result != 0) {
        memcpy(*(void **) ((u8 *) result + 0x48), zero, 1);
    }
}

/* Blend the two text buffers while the signed byte countdown decays. */
s32 func_150D01A0(u8 *owner) {
    s8 *count;
    u8 opacity;
    u8 inverse;
    /* The second descriptor is captured before its color-provider call. */
    TextDescriptorFC5F0 *firstText;
    TextDescriptorFC5F0 *secondText;

    count = (s8 *)((TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28))->payload;
    if (((((u8 **)&owner)[0])[0x30] & 1) != 0) {
        *count = 8;
    }
    if (*count > 0) {
        opacity = *count * 31;
        inverse = 255 - opacity;
        *count = (u8)((u32)*count - (u32)D_800BE9E4);
    }
    else {
        inverse = 255;
        opacity = 0;
    }
    if (inverse != 0) {
        func_1504332C(206, 196, 97, inverse);
        firstText = (TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28);
        func_15042D94(146, 190, 129, (s32)firstText->buffers[firstText->index]);
    }
    if (opacity) {
        secondText = (TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28);
        func_1504332C(206, 196, 97, opacity);
        func_15042D94(146, 190, 129, (s32)secondText->buffers[secondText->index ^ 1]);
    }
    return 1;
}

void func_150D02B4(u8 arg0, u8 *arg1, s16 arg2, u8 arg3, s32 arg4) {
    struct { f32 word0; s16 half0; u8 tail[4]; } rec;
    void *result;

    rec.word0 = 0.0f;
    rec.half0 = 0;
    result = func_150CFF10(arg0, arg1, arg2, 8, 1, 0, arg3, arg4);
    if (result != 0) {
        memcpy(*(void **) ((u8 *) result + 0x48), &rec, 8);
    }
}

/* Reveal the current line and append the cursor after the visible characters. */
s32 func_150D032C(u8 *record) {
    u8 *state;
    TextRevealPayloadFC5F0 *payload;
    u8 message[80];
    TextRevealHeaderFC5F0 header = D_800A0880;

    state = record + 0x28;
    payload = *(TextRevealPayloadFC5F0 **)(record + 0x48);
    if (record[0x30] & 1) {
        payload->characters = 0;
        payload->fraction = 0.0f;
    }
    if (payload->fraction < (f32)(u32)state[0x14]) {
        payload->fraction += D_800A0888 * D_800BE9A4;
        if (1.0f < payload->fraction) {
            do {
                payload->characters++;
                if ((s32)state[0x14] < payload->characters) {
                    payload->characters = state[0x14];
                }
                payload->fraction -= 1.0f;
            } while (1.0f < payload->fraction);
        }
    }
    memcpy(message, header.bytes, 4);
    memcpy(message + 4, ((void **)(state + 0x18))[state[0x15]], payload->characters);
    message[payload->characters + 4] = 0x20;
    message[payload->characters + 5] = 0xBB;
    message[payload->characters + 6] = 0;
    func_1504332C(0, 255, 0, 150);
    func_15042D94(15, 190, 128, (s32)message);
    return 1;
}

void func_150D04C4(u8 arg0, u8 *arg1, s16 arg2, u8 arg3, s32 arg4) {
    u8 zero[8];
    void *result;

    zero[0] = 0;
    result = func_150CFF10(arg0, arg1, arg2, 8, 2, 0, arg3, arg4);

    if (result != 0) {
        memcpy(*(void **) ((u8 *) result + 0x48), zero, 1);
    }
}

/* Crossfade the current and previous white text buffers. */
s32 func_150D0534(u8 *owner) {
    s8 *count;
    u8 opacity;
    u8 inverse;
    /* The second descriptor is captured before its color-provider call. */
    TextDescriptorFC5F0 *firstText;
    TextDescriptorFC5F0 *secondText;

    count = (s8 *)((TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28))->payload;
    if (((((u8 **)&owner)[0])[0x30] & 1) != 0) {
        *count = 20;
    }
    if (*count > 0) {
        opacity = *count * 12;
        inverse = 255 - opacity;
        *count = (u8)((u32)*count - (u32)D_800BE9E4);
    }
    else {
        inverse = 255;
        opacity = 0;
    }
    if (inverse != 0) {
        func_1504332C(255, 255, 255, inverse);
        firstText = (TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28);
        func_15042D94(20, 20, 128, (s32)firstText->buffers[firstText->index]);
    }
    if (opacity) {
        secondText = (TextDescriptorFC5F0 *)((((u8 **)&owner)[0]) + 0x28);
        func_1504332C(255, 255, 255, opacity);
        func_15042D94(20, 20, 128, (s32)secondText->buffers[secondText->index ^ 1]);
    }
    return 1;
}

typedef struct {
    u8 *owner;
    u8 id;
    f32 fraction;
} SurfaceEmitterFC5F0;
extern f32 D_800A0840, D_800A0844;
void func_1515C244(void *, f32 *, f32 *, f32 *);
void func_1504715C(void *, void *);
void func_15143794(s16, s16, f32, f32 *);
/* Argument 12 forwards the ground pointer to func_15130280 in a single o32 word. */
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, void *, u8, u8, u8, s32);

/* Emit from a random point around the owner's center using its ground information. */
void func_150CF140(u8 *record) {
    SurfaceEmitterFC5F0 *state;
    u8 *owner;
    f32 center[3];
    f32 distance;
    u32 ground[9];
    f32 radius, height;
    f32 position[3], velocity[3];
    s32 heading;
    u32 secondDraw, firstDraw;
    f32 draw, scale;

    state = (SurfaceEmitterFC5F0 *)(record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->id != owner[0x3B]) {
        *(s16 *)(record + 0xE) = -1;
        return;
    }
    if (*(s32 *)(owner + 0x1D4) != 0) {
        draw = func_150ADA68();
        state->fraction += (D_800A0840 + draw * D_800A0844) * D_800BE9A4;
        func_1515C244(owner, center, &radius, &height);
        distance = (radius + height) * 0.5f;
        func_1504715C(ground, owner);
        while (state->fraction > 1.0f) {
            /* Keep the low byte as the shared heading for both vectors. */
            firstDraw = func_150ADA20();
            firstDraw &= 255;
            heading = (u8)firstDraw;
            secondDraw = func_150ADA20();
            func_15143794(heading, secondDraw % 76U - 64, distance, position);
            position[0] += center[0];
            position[1] += center[1];
            position[2] += center[2];
            secondDraw = func_150ADA20();
            draw = func_150ADA68();
            func_15143794(heading, secondDraw % 54U - 56, draw * 1.443000078f + 2.268000126f, velocity);
            /* Draw scale, duration, alpha and size in that order. */
            scale = func_150ADA68();
            firstDraw = func_150ADA20();
            secondDraw = func_150ADA20();
            draw = func_150ADA68();
            func_151D9014(position, velocity, 5, scale * 0.2860000134f + -0.7870000601f,
                          firstDraw % 21U + 30, secondDraw % 156U + 100, draw * 50.0f + 48.0f,
                          1, 1.0f, 1.0f, 0, ground, 1, 0, record[12], record[1]);
            state->fraction -= 1.0f;
        }
    }
}
