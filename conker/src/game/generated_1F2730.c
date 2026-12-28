#include <ultra64.h>
#include "structs.h"
extern f32 D_800AAABC, D_800AAAC0, D_800AAAC4, D_800AAAC8;
extern f32 D_800AAA90[3], D_800AAA9C[3];
f32 func_150ADA68(void);
s32 func_150ADA20(void);
u8 *func_15102B38(u8 *, u8, f32 *, f32 *, f32 *, s16, u8, f32, f32 *, u8, s32, s16, u8, s32);

extern f32 D_800AAAA8[3], D_800AAAB4, D_800AAAB8;
extern u8 D_800BE616;
void func_15145740(struct127 *, struct17 *, struct17 *, struct17 *, f32);
s32 func_1503195C(u8 *, s32, u32);
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);
void func_151C56A4(f32 *, u8, s32);
u8 *func_151C5588(u8 *, f32 *, s16, u8, s32);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);

/* Use the actor's transformed attachment points when available. Otherwise
 * place both endpoints along the actor's forward vector. */
void func_151C5280(struct127 *actor, u8 priority, s32 mode) {
    struct17 start, end, forward;
    union {
        struct17 up;
        struct { f32 width, length; } samples;
    } scratch;
    struct126 *descriptor;

    if (actor == NULL) return;
    func_15145740(actor, &forward, &scratch.up, NULL, 0.0f);
    forward.unk0 *= D_800AAAB4;
    forward.unk4 *= D_800AAAB4;
    forward.unk8 *= D_800AAAB4;
    if (actor->unk1D4 != NULL) {
        struct17 *input[2], *output[2];
        input[0] = (struct17 *)D_800AAA90;
        input[1] = (struct17 *)D_800AAAA8;
        output[0] = &start;
        output[1] = &end;
        descriptor = (struct126 *)func_1503195C((u8 *)actor, 0x46, 0);
        if (descriptor == NULL) return;
        if (!func_1514654C(actor, (u8 *)descriptor, 0, input, output, 2)) return;
        func_151C56A4((f32 *)&start, priority, mode);
        if (func_150ADA20() & 1) {
            func_151C5588((u8 *)actor, (f32 *)&start, 0x46, priority, mode);
        }
    } else {
        start.unk0 = actor->x_position;
        start.unk4 = actor->y_position + 106.0f;
        start.unk8 = actor->z_position;
        end.unk0 = forward.unk0 * -82.0f + start.unk0;
        end.unk4 = forward.unk4 * -82.0f + start.unk4;
        end.unk8 = forward.unk8 * -82.0f + start.unk8;
        start.unk0 -= forward.unk0 * -120.0f;
        start.unk4 -= forward.unk4 * -120.0f;
        start.unk8 -= forward.unk8 * -120.0f;
    }
    /* The up vector is dead. Draw width before length, then roll intensity.
     * IDO evaluates the length argument first. Native builds sequence it. */
    scratch.samples.width = func_150ADA68();
#if defined(__sgi) && !defined(__GNUC__)
    func_151C229C(&start, NULL, &end, (vertex *)&forward, 1, NULL, 300.0f,
                  D_800AAAB8, scratch.samples.width * 10.0f + 25.0f,
                  func_150ADA68() * 150.0f + 400.0f, 80.0f,
#else
    scratch.samples.length = func_150ADA68();
    func_151C229C(&start, NULL, &end, (vertex *)&forward, 1, NULL, 300.0f,
                  D_800AAAB8, scratch.samples.width * 10.0f + 25.0f,
                  scratch.samples.length * 150.0f + 400.0f, 80.0f,
#endif
                  (u32)func_150ADA20() % 56U + 200, (s32)actor, 1, 1, 0,
                  actor->unk1D4 != NULL ? 255 : 128, 0, 1, 0, 26, 0.0f, 255,
                  D_800BE616 ? -1 : 2, 0, priority, mode);
}

/* Submit an effect with randomized scale, type and angular parameters. */
u8 *func_151C5588(u8 *owner, f32 *position, s16 duration, u8 priority, s32 parameter) {
    f32 scale[2];
    f32 *spawnPosition = position;
    s32 random[2];

    scale[1] = (func_150ADA68() * D_800AAABC + 604.0f) * D_800AAAC0;
    scale[0] = (func_150ADA68() * 59.0f + 141.0f) * D_800AAAC4;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    return func_15102B38(owner, 0, D_800AAA90, D_800AAA9C, scale,
                         (random[0] & 3) + 6, 255,
                         func_150ADA68() * 270.0f + D_800AAAC8,
                         spawnPosition, 255, 0, duration, priority, parameter);
}

s32 func_150ADA20(void);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

typedef struct {
    s16 countBase;
    s16 countRange;
    void *providerType;
    s16 reserved8;
    s16 secondAngleBase;
    s16 reservedC;
    s16 secondAngleRange;
    f32 radiusBase;
    f32 radiusRange;
    f32 scaleBase;
    f32 scaleRange;
    /* Raw mode/pointer word; its floating load preserves the retail caller. */
    f32 modeWord;
    u8 selectorBase;
    u8 selectorRange;
    s16 durationBase;
    s16 durationRange;
    u8 reserved2A[2];
    f32 timeBase;
    f32 timeRange;
    f32 opaqueChance;
    s32 requestValue;
} DirectionEffectInput;

extern f32 D_800AAAF4;
extern f32 D_800AAAF8;
extern f32 D_800AAAFC;
void func_15154684(DirectionEffectInput *, u8, s32);

/* Submit a randomized effect at the position's truncated integer coordinates. */
void func_151C56A4(f32 *position, u8 kind, s32 mode) {
    Header header;
    Header2 coordinates;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 3U + 3;
    header.unk4 = 0;
    coordinates.unk0 = position[0];
    coordinates.unk4 = position[1];
    coordinates.unk8 = position[2];
    func_151602C0(&header, &coordinates, ((u32)func_150ADA20() & 1) + 6,
                 0xFF, 0xE8, 0xAB, 0xFF, 0, 0, kind, mode);
}

typedef struct { f32 x, y, z; } Point151C5F44;
typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    Point151C5F44 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, retained5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 retained66[2];
    s16 retained68;
    u8 retained6A[2];
    f32 retained6C;
} ParticleDefinition151C5F44;
typedef struct { u8 active, state, reserved[2]; f32 factor; } Extra151C5F44;
extern f32 D_800AAAF0;
s32 func_150ADA20(void);
void *func_15130280(void *, u8, void *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                    f32, f32, u8, s32, u8, u8, u8, s32);

extern f32 D_800AAACC, D_800AAAD0, D_800AAAD4, D_800AAADC;
extern f32 D_800AAAE0, D_800AAAE4, D_800AAAE8, D_800AAAEC;
s32 func_15137C64(struct17 *, struct17 *, struct17 *, struct17 *, struct17 *,
                  struct17 *, struct17 *, struct17 *);
void func_151DC034(void *, f32, u8, s16, u8, u8, s32);
void func_15143874(s16, f32, f32 *, f32 *);
void func_15143794(s16, s16, f32, Point151C5F44 *);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
                  f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

/* Emit the initial flash, then independently select radial spray, forward
 * mist and endpoint particles. Keep random draws in retail call order. */
void func_151C577C(f32 *from, f32 *to, f32 *axis, u8 mist, u8 spray, u8 particles,
                   u8 slot, s32 context) {
    struct17 start;
    union { struct17 basis; Point151C5F44 point; } end;
    struct17 direction, first, second;
    struct17 plane, radial;
    s16 remaining;
    f32 scaleOrSpeed;
    struct17 velocity;
    s32 count;
    ParticleDefinition151C5F44 packet;
    f32 extra;
    f32 factor, radiusOrAngle;
    u32 sampleB, sampleA;

    if (!func_15137C64(&start, &end.basis, &direction, &first, &second,
                       (struct17 *)from, (struct17 *)to, (struct17 *)axis)) return;
    scaleOrSpeed = func_150ADA68();
    sampleA = func_150ADA20();
    sampleB = func_150ADA20();
    func_151DC034(&start, scaleOrSpeed * 24.0f + 168.0f, sampleA % 101U + 155,
                  (sampleB & 7) + 15, 1, slot, context);

    if (spray) {
        remaining = (u32)func_150ADA20() % 3U + 5;
        factor = D_800AAACC;
        while (remaining) {
            /* Reuse the radius temporary for the angle after projecting the plane. */
            radiusOrAngle = (func_150ADA68() * 33.0f + 60.0f) * factor;
            func_15143874(func_150ADA20() & 255, radiusOrAngle, &plane.unk0, &plane.unk4);
            radial.unk0 = first.unk0 * plane.unk0 + second.unk0 * plane.unk4;
            radial.unk4 = first.unk4 * plane.unk0 + second.unk4 * plane.unk4;
            radial.unk8 = first.unk8 * plane.unk0 + second.unk8 * plane.unk4;
            radiusOrAngle = func_150ADA68();
            sampleB = func_150ADA20();
            sampleA = func_150ADA20();
            scaleOrSpeed = func_150ADA68();
            func_150ADA20(); /* Retail advances the generator before submission. */
            func_151DA6F8(&start, &radial, radiusOrAngle * D_800AAAD0 + D_800AAAD4,
                          sampleB % 9U + 18, sampleA % 156U + 100, scaleOrSpeed * 4.0f + 4.0f,
                          3, 0, 1.0f, 1.0f, 1, 1, 0, 16, 15, 0, slot, context);
            remaining--;
        }
    }

    factor = D_800AAADC;
    if (mist) {
        count = (u32)func_150ADA20() % 6U + 5;
        while (count) {
            scaleOrSpeed = (func_150ADA68() * 150.0f + 200.0f) * factor;
            velocity.unk0 = direction.unk0 * scaleOrSpeed;
            velocity.unk4 = direction.unk4 * scaleOrSpeed;
            velocity.unk8 = direction.unk8 * scaleOrSpeed;
            radiusOrAngle = func_150ADA68();
            sampleA = func_150ADA20();
            sampleB = func_150ADA20();
            scaleOrSpeed = func_150ADA68();
            func_151D9014(&end.basis, &velocity.unk0, 1, radiusOrAngle * D_800AAAE0 + D_800AAAE4,
                          sampleA % 11U + 5, sampleB % 156U + 100, scaleOrSpeed * 60.0f + 80.0f,
                          0, 1.0f, 1.0f, 1, 0, 1, 0, slot, context);
            count--;
        }
    }

    if (particles) {
        count = (u32)func_150ADA20() % 7U + 3;
        extra = D_800AAAE8;
        packet.paletteIndex = 108;
        packet.code08 = 0x5103;
        packet.flags00 = 0x200005;
        packet.zero10 = packet.zero0C = packet.zero04 = 0;
        packet.value1E = 20;
        packet.value20 = 12;
        packet.flags58 = 0x80D207;
        packet.value60 = 8;
        packet.value61 = 6;
        packet.value62 = 16;
        packet.value63 = -1;
        packet.value64 = -1;
        packet.value65 = 0;
        packet.value22 = 1;
        packet.scale = 1.0f;
        packet.rgba14[0] = 226;
        packet.rgba14[1] = 178;
        packet.rgba14[2] = 96;
        packet.rgba14[3] = 255;
        packet.rgba18[0] = 57;
        packet.rgba18[1] = 15;
        packet.rgba18[2] = 0;
        packet.value1C = 255;
        packet.position = end.point;
        packet.velocity.x = packet.velocity.y = packet.velocity.z = 0.0f;
        factor = D_800AAAEC;
        while (count > 0) {
            u8 *created;
            sampleA = func_150ADA20();
            sampleB = func_150ADA20();
            func_15143794(sampleA & 255, -(s32)(sampleB & 63), func_150ADA68() * 7.0f + 2.0f,
                          &packet.acceleration);
            packet.parameter = (func_150ADA68() * 117.0f + (-197.0f)) * factor;
            packet.flags58 &= ~0xC0;
            sampleA = (func_150ADA20() & 1) ? 0x80 : 0;
            sampleB = (func_150ADA20() & 1) ? 0x40 : 0;
            packet.flags58 = (sampleB | sampleA) | packet.flags58;
            packet.rgba18[3] = (u32)func_150ADA20() % 66U + 190;
            packet.lifetime = (u32)func_150ADA20() % 45U + 44;
            packet.extentX = packet.extentY = func_150ADA68() * 122.0f + 77.0f;
            created = func_15130280(&packet, 1, NULL, 4, slot, context);
            if (created) memcpy(created + 0xA8, &extra, sizeof(extra));
            count--;
        }
    }
}


void func_15137F30(f32 *, f32 *, f32 *, f32 *, f32, void *,
                   f32 *, f32 *, f32 *, f32 *, s16 *, u8 *, f32 *);
/* Interpolate the trail sample and submit the variant with mode 1. */
void func_151C5E74(f32 *position, f32 *direction, f32 *positionStep,
                   f32 *directionStep, f32 time, u8 *trail) {
    f32 sample[3], axis[3], velocity[3];
    f32 angle;
    s16 lifetime;
    u8 alpha;
    f32 scale;

    func_15137F30(position, direction, positionStep, directionStep, time,
                  trail, sample, axis, velocity, &angle, &lifetime, &alpha, &scale);
    func_151D9014(sample, velocity, 1, angle, lifetime, alpha, scale, 0,
                  1.0f, 1.0f, 1, 0, 1, 0, trail[0xC], trail[1]);
}


/* Submit a directional particle and initialize its extra fields on success. */
void *func_151C5F44(void *position, f32 *direction, f32 parameter, f32 mode,
                    u8 alpha, s16 duration, f32 extent, u8 opaque,
                    void *request, u8 priority, s32 owner) {
    ParticleDefinition151C5F44 packet;
    f32 modeWord;
    u8 *created;
    Extra151C5F44 extra;
    u32 secondFlag;
    u32 lifetimeFlag;
    u32 firstFlag;

    modeWord = mode;
    packet.paletteIndex = 0x6C;
    packet.code08 = 0x5103;
    packet.flags00 = 0x200005;
    packet.zero04 = 0;
    packet.zero0C = 0;
    packet.zero10 = 0;
    packet.value1E = 20;
    packet.value20 = 12;
    firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
    lifetimeFlag = duration == -1 ? 0 : 1;
    secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
    packet.flags58 = secondFlag | lifetimeFlag | 2 | 4 | firstFlag | 0x8000 | 0x4000 | 0x200 | 0x800000;
    packet.value60 = 8;
    packet.value61 = 6;
    if (opaque != 0) {
        packet.value62 = 29;
    } else {
        packet.value62 = 10;
    }
    packet.value63 = -1;
    packet.value64 = -1;
    packet.value65 = 0;
    packet.value22 = 1;
    extra.active = 1;
    extra.state = 0;
    packet.rgba14[0] = 0xE2;
    packet.rgba14[1] = 0xB2;
    packet.rgba14[2] = 0x60;
    packet.rgba14[3] = 0xFF;
    packet.rgba18[0] = 0x39;
    packet.rgba18[1] = 0x0F;
    packet.rgba18[2] = 0;
    packet.value1C = 0xFF;
    packet.scale = 1.0f;
    extra.factor = D_800AAAF0;
    packet.position = *(Point151C5F44 *)position;
    packet.velocity.x = 0.0f;
    packet.velocity.y = 0.0f;
    packet.velocity.z = 0.0f;
    packet.acceleration = *(Point151C5F44 *)direction;
    packet.parameter = parameter;
    packet.rgba18[3] = alpha;
    if (duration == -1) {
        packet.lifetime = 300;
    } else {
        packet.lifetime = duration;
    }
    packet.extentX = packet.extentY = extent;
    created = func_15130280(&packet, 1, request, 16, priority, owner);
    if (created) {
        memcpy(created + 0xA8, &modeWord, 4);
        /* The two reserved bytes retain their stack contents in retail. */
        memcpy(created + 0xB0, &extra, 8);
    }
    return created;
}

/* Submit one fixed input descriptor to the directional-effect factory. */
void func_151C61A0(void *providerType, s32 requestValue, u8 channel, s32 owner) {
    DirectionEffectInput input;

    input.countBase = 10;
    input.countRange = 4;
    input.providerType = providerType;
    input.reserved8 = 0;
    input.reservedC = 255;
    input.secondAngleBase = -24;
    input.secondAngleRange = 25;
    input.radiusBase = 5.0f;
    input.radiusRange = 7.0f;
    input.scaleBase = D_800AAAF4;
    input.scaleRange = D_800AAAF8;
    input.modeWord = D_800AAAFC;
    input.selectorBase = 190;
    input.selectorRange = 65;
    input.durationBase = 200;
    input.durationRange = 150;
    input.timeBase = 96.0f;
    input.timeRange = 109.0f;
    input.opaqueChance = 1.0f;
    input.requestValue = requestValue;
    func_15154684(&input, channel, owner);
}

s32 func_151C6290(u8 *arg0, s32 owner, s32 context) {
    u8 temp_v0 = *(arg0 + 4);

    if ((temp_v0 == 0x5A) || (temp_v0 == 0x74) || (temp_v0 == 0x7A)) {
        return 0;
    }
    return 1;
}
