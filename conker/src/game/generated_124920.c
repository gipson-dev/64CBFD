#include <ultra64.h>
#include "structs.h"
f32 func_150ADA68(void);
void *func_151541B8(struct17 *, f32, f32, f32, f32, u8, s32);
void func_151D3F14(struct17 *, u8, s32);


extern u8 D_800A1C40[][2];

/* Non-matching placeholders for the text-only asm slice asm/124920.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/game_124920/func_150F7470.s")

s32 func_150F78B4(u8 *actor);

#include <math.h>

extern f32 D_800A1BD8, D_800BE9A4;
f32 func_15144B68(f32 angle);

typedef struct {
    u8 reserved[0x18];
    f32 remaining;
    f32 phase;
    f32 rate;
    f32 center;
    f32 amplitude;
} SineEffectState124920;

/* Update the intensity, sine-driven value, wrapped phase and remaining time. */
s32 func_150F7E20(u8 *effect) {
    f32 sine;
    f32 value;
    SineEffectState124920 *state;

    state = (SineEffectState124920 *)(effect + 0x110);
    effect[0x5C] = (u32)(*(f32 *)(effect + 0x128) * D_800A1BD8);
    sine = sinf(*(f32 *)(effect + 0x12C));
    value = sine * state->amplitude + state->center;
    *(f32 *)(effect + 0x30) = value;
    *(f32 *)(effect + 0x2C) = value;
    state->phase = func_15144B68(state->phase + state->rate * D_800BE9A4);
    state->remaining -= D_800BE9A4;
    if (state->remaining < 0.0f) {
        return 0;
    }
    return 1;
}

void func_150F7F58(u8 *arg0, s16 arg1) {
    func_15140410(arg0, arg0 + 0x110, arg0 + 0x11C, arg1);
}

/* Submit the randomized point effect, then the secondary point event. */
void func_150F7F8C(struct17 *point, u8 selector, s32 parameter) {
    f32 second;
    f32 first = func_150ADA68();

    second = func_150ADA68();

    func_151541B8(point, first * 3.0f + 9.0f, 0.5119050145149231f,
        second * 70.0f + 70.0f, 0.0f, selector, parameter);
    func_151D3F14(point, selector, parameter);
}

#include "libc/string.h"
typedef struct { f32 x, y, z; } OwnerEffectVector150F802C;
typedef struct {
    f32 position[3];
    f32 direction[3];
    u8 retained18[0x2C];
} OwnerEffectRecord150F802C;
typedef struct {
    OwnerEffectRecord150F802C *owner;
    f32 position[3];
    f32 zero10;
} OwnerEffectTail150F802C;
typedef struct {
    f32 scale[2];
    f32 extent[2];
    f32 direction[3];
    f32 unitScale[3];
    f32 position[3];
    f32 zeroVelocity[3];
    OwnerEffectVector150F802C reference;
    f32 zero4C;
    u32 flags;
    s16 parameter;
    u16 resourceId;
    u8 zero58, padding59[3];
    u32 zero5C;
    u8 value60, value61, zero62, zero63, zero64, zero65, zero66, zero67, zero68;
    u8 padding69, zero6A, padding6B;
    u32 zero6C;
    u8 zero70, padding71;
    u16 value72, value74;
    u8 padding76[2];
    u32 zero78;
} OwnerEffectDescriptor150F802C;
typedef struct ExtendedState15F680 ExtendedState15F680;
extern f32 D_800A1BDC;
extern OwnerEffectVector150F802C D_800A5480;
void *func_1513264C(u8 *,s32,s32,ExtendedState15F680 *,s32,u8,s32);
/* Capture a source record, submit its descriptor, then retain its owner/position. */
void func_150F802C(OwnerEffectRecord150F802C *source,s16 parameter,u8 slot,s32 context) {
    OwnerEffectTail150F802C tail;
    OwnerEffectDescriptor150F802C descriptor;
    void *result;
    descriptor.extent[0]=D_800A1BDC;
    descriptor.extent[1]=D_800A1BDC;
    tail.owner=source;
    tail.position[0]=source->position[0];
    tail.position[1]=source->position[1];
    tail.position[2]=source->position[2];
    tail.zero10=0.0f;
    descriptor.scale[0]=1.0f;
    descriptor.scale[1]=1.0f;
    descriptor.direction[0]=source->direction[0];
    descriptor.direction[1]=source->direction[1];
    descriptor.direction[2]=source->direction[2];
    descriptor.unitScale[0]=1.0f;
    descriptor.unitScale[1]=1.0f;
    descriptor.unitScale[2]=1.0f;
    descriptor.position[0]=source->position[0];
    descriptor.position[1]=source->position[1];
    descriptor.position[2]=source->position[2];
    descriptor.zeroVelocity[0]=0.0f;
    descriptor.zeroVelocity[1]=0.0f;
    descriptor.zeroVelocity[2]=0.0f;
    descriptor.reference=D_800A5480;
    descriptor.zero4C=0.0f;
    descriptor.flags=0x980;
    descriptor.parameter=parameter;
    descriptor.resourceId=47;
    descriptor.zero58=0;
    descriptor.zero5C=0;
    descriptor.value60=255;
    descriptor.value61=20;
    descriptor.zero62=0;
    descriptor.zero63=0;
    descriptor.zero64=0;
    descriptor.zero65=0;
    descriptor.zero66=0;
    descriptor.zero67=0;
    descriptor.zero68=0;
    descriptor.zero6A=0;
    descriptor.zero6C=0;
    descriptor.zero70=0;
    descriptor.value72=1;
    descriptor.value74=255;
    descriptor.zero78=0;
    result=func_1513264C((u8 *)&descriptor,3,255,0,180,slot,context);
    if (result != 0) {
        memcpy((u8 *)result+0x170,&tail,20);
    }
}

extern u8 D_800A4AA0[];
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
s32 func_15146078(struct17 *, struct17 *, struct17 *);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    f32 *source;
    struct17 previous;
    f32 age;
} Trail150F81BC;

typedef struct {
    u8 kind, mode;
    s16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 zero14, zero18;
    struct17 position;
    OwnerEffectVector150F802C reference;
    struct17 scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 value4C, pad4D[3];
    s32 zero50, pad54;
} TrailRequest150F81BC;

typedef struct {
    struct17 first, second;
    f32 remaining, angle, x, y, z;
} TrailPayload150F81BC;

/* Emit trail samples at 20-unit intervals, retaining the fractional remainder. */
s32 func_150F81BC(u8 *actor) {
    Trail150F81BC *trail = (Trail150F81BC *)(actor + 0x170);
    f32 count;
    f32 ageStep;
    struct17 delta;
    f32 length, inverse;
    struct17 direction;
    f32 *source = trail->source;

    *(f32 *)(actor + 0x38) = source[0];
    *(f32 *)(actor + 0x3C) = source[1];
    *(f32 *)(actor + 0x40) = source[2];
    *(f32 *)(actor + 0x20) = source[3];
    *(f32 *)(actor + 0x24) = source[4];
    *(f32 *)(actor + 0x28) = source[5];
    delta.unk0 = *(f32 *)(actor + 0x38) - trail->previous.unk0;
    delta.unk4 = *(f32 *)(actor + 0x3C) - trail->previous.unk4;
    delta.unk8 = *(f32 *)(actor + 0x40) - trail->previous.unk8;
    trail->age += D_800BE9A4;
    if (func_15145128(&delta, &direction, &length, &inverse)) {

        struct17 step;
        step.unk0 = direction.unk0 * 20.0f;
        step.unk4 = direction.unk4 * 20.0f;
        step.unk8 = direction.unk8 * 20.0f;
        count = length * 0.05f;
        if (count > 1.0f) {
            TrailRequest150F81BC request;
            TrailPayload150F81BC payload;
            ageStep = trail->age / count;
            func_15146078(&delta, &payload.first, &payload.second);
            payload.x = 0.4630000293f;
            payload.y = 8.241000175f;
            payload.z = 3.888999939f;
            request.kind = 0x7A;
            request.mode = 0;
            request.type = 0x4404;
            request.life = 10;
            request.user = 0;
            request.phase = 0;
            request.color[0] = 255;
            request.color[1] = 255;
            request.color[2] = 255;
            request.color[3] = 255;
            request.zero14 = request.zero18 = 0.0f;
            request.reference = D_800A5480;
            request.scale.unk0 = 1.0f;
            request.scale.unk4 = 1.0f;
            request.scale.unk8 = 1.0f;
            request.flags = 0xCC0008;
            request.alpha = 255;
            request.zero46 = 0;
            request.mask = 6;
            request.zero48 = 0;
            request.value4C = 255;
            request.zero50 = 0;
            do {
                u8 *child;
                payload.angle = 4.712388992f;
                payload.remaining = 27.0f - trail->age;
                request.position = trail->previous;
#if defined(__sgi) && !defined(__GNUC__)
                request.opacity = (u8)(u32)(payload.remaining * 6.481481552f);
#else
                /* The guest conversion yields all ones for invalid unsigned input. */
                {
                    f32 opacity = payload.remaining * 6.481481552f;
                    request.opacity = opacity > -1.0f && opacity < 4294967296.0f ?
                        (u8)(u32)opacity : 255;
                }
#endif
                child = func_1513D2F0(&request, (s32)D_800A4AA0, 0x24, 0, 0, 33,
                    0, 0, 0, 0x2C, actor[0xC], actor[1]);
                if (child) {
                    memcpy(child + 0x110, &payload, sizeof(payload));
                }
                trail->previous.unk0 += step.unk0;
                trail->previous.unk4 += step.unk4;
                trail->previous.unk8 += step.unk8;
                trail->age -= ageStep;
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
    return 1;
}

typedef struct { f32 x, y, z; } CompositeEffectPosition;

typedef struct {
    s32 baseCount;
    s32 countRange;
    CompositeEffectPosition position;
    f32 field14Base;
    f32 field18Range;
    f32 field1CBase;
    f32 field20Range;
    f32 radiusBase;
    f32 radiusRange;
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 headerByteBase;
    s32 headerByteRange;
    s16 headerShortBase;
    s16 headerShortRange;
    u16 field40;
    u8 fixed42;
    u8 fixed43;
    u8 fixed44;
    u8 byteBase45;
    u8 byteBase46;
    u8 byteBase47;
    u8 byteBase48;
    u8 byteRange49;
    u8 byteRange4A;
    u8 byteRange4B;
    u8 byteRange4C;
    u8 byteBase4D;
    u8 byteBase4E;
    u8 byteBase4F;
    u8 byteBase50;
    u8 byteRange51;
    u8 byteRange52;
    u8 byteRange53;
    u8 byteRange54;
    u8 byteBase55;
    u8 byteRange56;
    u8 fixed57;
    u8 fixed58;
    u8 padding59[3];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    u8 padding6B;
    f32 field6C;
    s8 field70;
    s8 field71;
    u8 privateTail72[2];
} CompositeEffectInput;

extern f32 D_800A1C60, D_800A1C64, D_800A1C68, D_800A1C6C;
s32 func_150ADA20(void);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void func_15152B38(CompositeEffectInput *, u8, s32);

/* Submit a randomized effect and a composite burst 50 units above the actor. */
void func_150F85A0(void *context, u8 *actor, u8 *state) {
    CompositeEffectPosition position;
    Header header;
    Header2 coordinates;
    CompositeEffectInput packet;

    position.x = *(f32 *)(actor + 0x14);
    position.y = *(f32 *)(actor + 0x18) + 50.0f;
    position.z = *(f32 *)(actor + 0x1C);
    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 9 + 5;
    header.unk4 = 0;
    coordinates.unk0 = position.x;
    coordinates.unk4 = position.y;
    coordinates.unk8 = position.z;
    func_151602C0(&header, &coordinates, (u32)func_150ADA20() % 31 + 90,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);

    packet.baseCount = 8;
    packet.countRange = 12;
    packet.position = position;
    packet.field14Base = D_800A1C60;
    packet.field18Range = D_800A1C64;
    packet.field1CBase = D_800A1C68;
    packet.field20Range = D_800A1C6C;
    packet.radiusBase = 15.0f;
    packet.radiusRange = 30.0f;
    packet.firstBase = 0;
    packet.firstRange = 255;
    packet.secondBase = -64;
    packet.secondRange = 80;
    packet.headerByteBase = 3;
    packet.headerByteRange = 1;
    packet.headerShortBase = 20;
    packet.headerShortRange = 15;
    packet.field40 = 1;
    packet.fixed42 = 4;
    packet.fixed43 = 2;
    packet.fixed44 = 3;
    packet.byteBase45 = 255;
    packet.byteBase46 = 255;
    packet.byteBase47 = 255;
    packet.byteBase48 = 255;
    packet.byteRange49 = 0;
    packet.byteRange4A = 0;
    packet.byteRange4B = 0;
    packet.byteRange4C = 0;
    packet.byteBase4D = 255;
    packet.byteBase4E = 255;
    packet.byteBase4F = 255;
    packet.byteBase50 = 255;
    packet.byteRange51 = 0;
    packet.byteRange52 = 0;
    packet.byteRange53 = 0;
    packet.byteRange54 = 0;
    packet.byteBase55 = 255;
    packet.byteRange56 = 0;
    packet.fixed57 = 3;
    packet.fixed58 = 36;
    packet.field5C = 0x200005;
    packet.field60 = 0x60600;
    packet.field64 = 8;
    packet.field66 = 31;
    packet.field68 = 1;
    packet.field6A = 0;
    packet.field6C = 1.0f;
    packet.field70 = -1;
    packet.field71 = 0;
    ((s8 *)packet.privateTail72)[0] = -1;
    ((s8 *)packet.privateTail72)[1] = -1;
    func_15152B38(&packet, 255, 1);
}

void func_150F884C(u8 arg0, s32 arg1) {
    s32 value[2];

    value[0] = arg1;
    func_151494E0(value, 0x3F);
}

typedef struct {
    s32 reference;
    u8 tag, reserved05[3];
    u8 selected, reserved09[3];
    u8 *records[8];
} LinkedRecordGroup124920;

s32 func_150F892C();

/* Select the final linked record or forward a matching reference event. */
void func_150F887C(struct260 *owner, s32 packetAddress, u8 command) {
    LinkedRecordGroup124920 *group;
    u8 i;

    if (command == 0x42) {
        group = (LinkedRecordGroup124920 *)((u8 *)owner + 0x28);
        if (((u8 *)packetAddress)[4] == group->tag) {
            for (i = 0; i < 7; i++) {
                group->records[i][0x6E] = 1;
            }
            group->records[7][0x6E] = 0;
            group->selected = 7;
        }
    } else if (command == 0x3F) {
        if (*(s32 *)packetAddress == *(s32 *)((u8 *)owner + 0x28)) {
            func_150F892C(owner);
        }
    }
}

s32 func_150F892C() {
    return 0;
}

void func_150F9720(u8 arg0) {
    s64 value;
    u8 *pair;

    pair = D_800A1C40[arg0];
    *(s32 *)&value = 0;
    ((u8 *)&value)[4] = pair[0];
    func_151494E0((s32)&value, 0x42);
    ((u8 *)&value)[4] = pair[1];
    func_151494E0((s32)&value, 0x42);
}

void func_150F9788(s32 arg0) {
}

s32 func_150F9794(s32 arg0) {
    func_150F9788(arg0);
    func_1514933C(arg0);
}

s32 func_150F97C0(s32 arg0) {
    func_150F9788(arg0);
    func_15149368(arg0);
}

extern u8 D_80088B50;
extern f32 D_800A1C48[3], D_800A1C54[3];
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
u8 *func_15102B38(u8 *, u8, f32 *, f32 *, f32 *, s16, u8, f32, f32 *, u8, s32, s16, u8, s32);

/* Transform the actor's emitter point and submit an effect with randomized parameters. */
void func_150F97EC(struct127 *actor, u8 priority, s32 parameter) {
    struct17 position;
    f32 sample;
    f32 scale[2];
    struct17 *input;
    struct17 *output;
    f32 span;
    u32 random[2];

    if (actor->unk1D4 != NULL) {
        input = (struct17 *)D_800A1C48;
        output = &position;
        func_15145EA4(&input, &output, (u8 *)actor->unk1D4 + D_80088B50 * 64, 1);
        span = 1.0f;
        sample = func_150ADA68();
        scale[1] = sample * span + 2.0f;
        scale[0] = func_150ADA68() * 14.0f + 28.0f;
        random[0] = func_150ADA20();
        random[1] = func_150ADA20();
        func_15102B38((u8 *)actor, D_80088B50, D_800A1C48, D_800A1C54, scale,
            random[0] % 3U + 4, random[1] % 156U + 100,
            func_150ADA68() * 300.0f + 400.0f, (f32 *)&position,
            255, 0, -1, priority, parameter);
    }
}



u8 *func_150FF288(u8 *);
s32 func_150FF6E0(struct17 *, struct17 *, struct17 *, struct17 *, struct17 *, u8 *, u8 *);
void func_151D3F14(struct17 *, u8, s32);
void func_151D4408(struct17 *, struct17 *, void *, u8 *, f32, u8, s32);
void func_150FF474(struct17 *, struct17 *, u8, s32);
/* Recover descriptor geometry and submit the actor's paired effects. */
void func_150F9950(u8 *actor, u8 selector, s32 parameter) {
    struct17 points[6];
    struct17 origin;
    struct17 direction;
    struct17 velocity;
    struct17 other;
    u8 *descriptor;

    descriptor = func_150FF288(actor);
    if (descriptor != 0) {
        if (func_150FF6E0(points, &origin, &direction, &velocity, &other, actor, descriptor)) {
            func_151D3F14(&origin, selector, parameter);
            func_151D4408(&direction, &velocity,
                *(u8 **)(actor + 0x1D4) + descriptor[2] * 64,
                actor, 1.0f, selector, parameter);
            func_150FF474(&origin, points, selector, parameter);
        }
    }
}

typedef struct {
    u8 pad[56];
    struct17 direction;
    u8 pad44[36];
    f32 remaining, speed;
    u8 flags, pad71[3];
    struct17 first, second;
    f32 distance, age, ageStep;
    struct17 previous, step;
    s8 filter;
} MovingTrail;
typedef struct {
    void *target;
    u32 pad;
    struct17 point;
    u8 pad14[12];
    struct17 normal;
    u8 pad2C[45];
    u8 kind;
    u8 tail[22];
} TrailContact;
void func_1000F9D4(u16, s16, s16, s16);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);
void func_151D4DAC(void *, u8 *, struct17 *, struct17 *, void *, s32, struct17 *, u8, s32);


/* Advance the moving trail until contact or expiry, sampling every 70 units. */
s32 func_150F78B4(u8 *actor) {
    MovingTrail *trail = (MovingTrail *)(actor + 368);
    u8 *owner;
    s8 active = 1;
    f32 dt;
    f32 distance;
    TrailContact hit;

    owner = *(u8 **)(actor + 124);
    dt = trail->remaining < D_800BE9A4 ? trail->remaining : D_800BE9A4;
    if (*(u32 *)(actor + 136))
        func_1000F9D4(*(u32 *)(actor + 136), *(f32 *)(actor + 56), *(f32 *)(actor + 60),
                      *(f32 *)(actor + 64));
    distance = trail->speed * dt;
    if (trail->flags & 2) {
        func_15081690(owner, *(f32 *)(actor + 56), *(f32 *)(actor + 60), *(f32 *)(actor + 64),
                      trail->direction.unk0, trail->direction.unk4, trail->direction.unk8, &hit, distance, 1,
                      0, !(trail->flags & 4), trail->filter, 0, 0);
        if (hit.kind >= 2) {
            func_151D4DAC(hit.target, owner, &hit.point, &hit.normal, &hit, 26, &trail->direction, actor[12],
                          actor[1]);
            if (trail->flags & 1)
                func_150F7F8C(&hit.point, actor[12], actor[1]);
            active = 0;
        }
    }
    *(f32 *)(actor + 56) += *(f32 *)(actor + 68) * dt;
    *(f32 *)(actor + 60) += *(f32 *)(actor + 72) * dt;
    *(f32 *)(actor + 64) += *(f32 *)(actor + 76) * dt;
    if (active == 1) {
        trail->remaining -= D_800BE9A4;
        if (trail->remaining <= 0.0f) {
            active = 0;
            if (trail->flags & 1)
                func_150F7F8C((struct17 *)(actor + 56), actor[12], actor[1]);
        }
    }
    {
        f32 count;
        trail->distance += distance;
        trail->age += dt;
        count = trail->distance * 0.01428571436f;
        if (count > 1.0f) {
            TrailRequest150F81BC request;
            TrailPayload150F81BC payload;
            payload.first = trail->first;
            payload.second = trail->second;
            payload.y = payload.z = 8.318000793f;
            payload.x = 0.4670000076f;
            request.kind = 0x7A;
            request.mode = 0;
            request.type = 0x4404;
            request.life = 10;
            request.user = 0;
            request.phase = 0;
            request.color[0] = 255;
            request.color[1] = 255;
            request.color[2] = 255;
            request.color[3] = 255;
            request.zero14 = request.zero18 = 0.0f;
            request.reference = D_800A5480;
            request.scale.unk0 = 1.0f;
            request.scale.unk4 = 1.0f;
            request.scale.unk8 = 1.0f;
            request.flags = 0xCC0008;
            request.alpha = 255;
            request.zero46 = 0;
            request.mask = 6;
            request.zero48 = 0;
            request.value4C = 255;
            request.zero50 = 0;
            do {
                u8 *child;
                payload.angle = 4.712388992f;
                payload.remaining = 27.0f - trail->age;
                request.position = trail->previous;
#if defined(__sgi) && !defined(__GNUC__)
                request.opacity = (u8)(u32)(payload.remaining * 6.481481552f);
#else
                /* The guest conversion yields all ones for invalid unsigned input. */
                {
                    f32 opacity = payload.remaining * 6.481481552f;
                    request.opacity = opacity > -1.0f && opacity < 4294967296.0f ? (u8)(u32)opacity : 255;
                }
#endif
                child = func_1513D2F0(&request, (s32)D_800A4AA0, 0x24, 0, 0, 33, 0, 0, 0, 0x2C, actor[0xC],
                                      actor[1]);
                if (child) {
                    memcpy(child + 0x110, &payload, sizeof(payload));
                }

                trail->distance -= 70.0f;
                trail->age -= trail->ageStep;
                trail->previous.unk0 += trail->step.unk0;
                trail->previous.unk4 += trail->step.unk4;
                trail->previous.unk8 += trail->step.unk8;
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
    return active;
}
