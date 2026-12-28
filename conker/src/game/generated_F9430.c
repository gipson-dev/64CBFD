#include <ultra64.h>

/* Non-matching placeholders for the text-only asm slice asm/F9430.s. */

typedef struct {
    s16 threshold;
    u8 pad2[2];
    f32 rate;
} GeneratedF9430MotionRecord;

typedef struct {
    u8 pad0[0x1C];
    s16 value;
    u8 pad1E[0xE];
    f32 accumulator0;
    f32 accumulator1;
    u8 pad34[0x24];
    s32 flags;
    u8 limit;
    u8 pad5D[0xCB];
    GeneratedF9430MotionRecord motion;
} GeneratedF9430MotionObject;

extern f32 D_800BE9A4;

typedef struct HeightResult71820 HeightResult71820;
struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
};

typedef struct {
    u8 kind;
    s16 flags, lifetime;
    s32 field08, field0C;
    u8 rgba[4];
    f32 scaleX, scaleY;
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 scaleDX, scaleDY, scaleDZ;
    u32 mode;
    u8 field44, field45, field46, field47;
    u8 tail[16];
} SurfaceFlash;

typedef struct {
    s16 red, green, blue, alpha, pad;
} SurfaceColor;

typedef struct { f32 x, y, z; } FlashPoint;
typedef struct {
    u8 kind, joint;
    f32 offset[3];
    u8 alpha, alphaRange;
    s16 delay, delayRange;
    f32 scale, scaleRange, rate, rateRange;
    s16 yaw;
} FlashPreset;
typedef struct {
    FlashPoint origin;
    s8 active, variant;
    f32 radius;
    s32 count;
    s16 lifetime, fade;
    f32 fadeStep;
    s16 duration;
    f32 step, phase;
    s8 field2C, field2D;
} FlashRing;

extern FlashPreset D_800A0640[];
extern f32 D_800A06C4, D_800A06C8;
void func_1504715C(HeightResult71820 *, void *);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
void *func_150C88D0(FlashRing *, s32, u8, s32);
void func_151D5404(f32 *, f32, f32, f32, s32, s32, s32, s32);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);
u8 *func_1513D668(void *, s32, u8, u8, u8, u8, s16, f32, f32, s32, void *, u8, s32, u8, s32);
void *memcpy(void *, const void *, unsigned int);
s32 func_150ADA20(void);
f32 func_150ADA68(void);

/* Project a joint offset onto the surface and emit its flash, ring and particles. */
void func_150CBF80(u8 *actor, u8 index, s32 group, u8 alpha) {
    FlashPoint point;
    FlashPreset *preset;
    f32 red, green, blue;
    u8 r, g, b;
    HeightResult71820 surface;

    if (actor == NULL || *(void **)(actor + 0x1D4) == NULL) return;
    func_1504715C(&surface, actor);
    preset = &D_800A0640[index];
    func_15143134(preset->offset, (f32 *)&point, *(u8 **)(actor + 0x1D4) + preset->joint * 64);

    {
        f32 start[3];

        start[0] = point.x;
        start[1] = point.y + 200.0f;
        start[2] = point.z;
        if (func_15046C80(start, 0, point.y - 2000.0f, &surface)) {
            point.y = surface.height;
        } else {
            return;
        }

        func_150CCD90(point.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;

        {
            GeneratedF9430MotionRecord motion;
            SurfaceFlash flash;
            u8 *created;
            SurfaceColor colors[4];
            f32 ringSpan;
            FlashRing ring;
            s32 pad68; /* Keep the RGB triplet at its retail stack offset. */
            s16 duration;

            colors[0].red = r;
            colors[0].green = g;
            colors[0].blue = b;
            colors[0].alpha = 255;
            colors[0].pad = 0;
            colors[1].red = r;
            colors[1].green = g;
            colors[1].blue = b;
            colors[1].alpha = 255;
            colors[1].pad = 0;
            colors[2].red = r;
            colors[2].green = g;
            colors[2].blue = b;
            colors[2].alpha = 255;
            colors[2].pad = 0;
            colors[3].red = r;
            colors[3].green = g;
            colors[3].blue = b;
            colors[3].alpha = 255;
            colors[3].pad = 0;
            flash.kind = preset->kind;
            flash.flags = 0x2601;
            flash.lifetime = (u32)func_150ADA20() % 51 + 132;
            flash.field08 = 0;
            flash.field0C = 0;
            flash.rgba[0] = 255;
            flash.rgba[1] = 255;
            flash.rgba[2] = 255;
            flash.rgba[3] = 255;
            flash.scaleX = flash.scaleY = func_150ADA68() * preset->scaleRange + preset->scale;
            flash.scaleDZ = flash.scaleDY = flash.scaleDX = 1.0f;
            flash.x = point.x;
            flash.y = point.y + 10.0f;
            flash.mode = 0x1C0001;
            flash.z = point.z;
            flash.dz = flash.dy = flash.dx = 0.0f;
            flash.field44 = (u32)func_150ADA20() % (preset->alphaRange + 1) + preset->alpha;
            flash.field45 = 255;
            flash.field46 = 0;
            flash.field47 = 6;
            motion.threshold = flash.lifetime - (u32)func_150ADA20() % (preset->delayRange + 1) - preset->delay;
            motion.rate = (func_150ADA68() * preset->rateRange + preset->rate) * flash.scaleX;
            created = func_1513D668(&flash, (s32)colors, 0, 24, 0, 0,
                                   (*(u16 *)(actor + 0x7A) >> 8) + preset->yaw,
                                   500.0f, 500.0f, 0, surface.vertices, 1, 8, alpha, group);
            if (created != NULL) memcpy(created + 0x128, &motion, sizeof(motion));
            /* The first particle has a fixed lifetime but still consumes a random draw. */
            duration = (u32)func_150ADA20() % 1 + 41;
            func_1514C678(point.x, point.y, point.z, func_150ADA68() * 50.0f + 80.0f,
                          0, 255, duration, 17, 0, 0.0f, NULL, alpha);

            /* IDO binds this literal to D_800A06C4 (0x415E6667).
             * Native builds read the same slot directly after the particle call. */
#if defined(__sgi) && !defined(__GNUC__)
            ringSpan = 13.900001f;
#else
            ringSpan = D_800A06C4;
#endif
            {
                u8 tint[3];

                ring.origin = point;
                ring.active = 1;
                ring.variant = -1;
                ring.radius = D_800A06C8;
                ring.count = 12;
                ring.lifetime = 40;
                ring.fade = 30;
                ring.fadeStep = ringSpan / (ring.lifetime - ring.fade);
                ring.duration = 25;
                ring.step = ringSpan / ring.duration;
                ring.phase = 0.0f;
                ring.field2C = -1;
                ring.field2D = -1;
                func_150C88D0(&ring, 0, 255, 1);
                /* The first particle has a fixed lifetime but still consumes a random draw. */
                duration = (u32)func_150ADA20() % 14 + 15;
                tint[0] = r;
                tint[1] = g;
                tint[2] = b;
                func_1514C678(point.x, point.y, point.z, func_150ADA68() * 70.0f + 70.0f,
                              0, 255, duration, 18, 0, 0.0f, tint, alpha);
            }
        }
    }
    func_151D5404((f32 *)&point, 500.0f, 5000.0f, 1.0f / 5000.0f, 12, 15, 255, 0);
}

/* Note 527: flag-gated motion threshold and paired accumulator update. */
s32 func_150CC638(GeneratedF9430MotionObject *object) {
    u8 *record = (u8 *)object;
    s32 scaled;
    f32 delta;

    if (object->flags & 1) {
        if (object->value < 0x20) {
            scaled = object->value * 8;
            if (scaled < object->limit) {
                object->limit = scaled;
            }
        }

        /* Both accumulators use the same step once the motion threshold is crossed. */
        if (((GeneratedF9430MotionRecord *)(record += 0x128))->threshold < object->value) {
            delta = ((GeneratedF9430MotionRecord *)record)->rate * D_800BE9A4;
            object->accumulator0 += delta;
            object->accumulator1 += delta;
        }
    }
    return 1;
}

#include "structs.h"

typedef struct {
    u32 field00,field04; u16 field08; s16 lifetime;
    u32 field0C,field10;
    u8 field14,field15,field16,field17;
    u8 field18,field19,field1A,field1B;
    u8 field1C,kind; s16 field1E,field20,field22;
    f32 field24,sizeStart,sizeEnd;
    vertex position;
    f32 field3C,field40,field44;
    vertex direction;
    f32 field54; u32 flags;
    u8 reserved5C[4]; u8 field60,field61; s8 field62,field63;
    u8 reserved64[12];
} RadialParticle150CC6B8;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16,s16,f32,vertex *);
void *func_15130374(void *,u8,s32,u8,s32);
void *memcpy(void *,const void *,unsigned int);

extern f32 D_800A06CC,D_800A06D0,D_800A06D4,D_800A06D8;

/* Emit a kind-0x29 radial particle and retain its damping payload on success. */
s32 func_150CC6B8(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,s16 angle,u8 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 sample;
    RadialParticle150CC6B8 packet;
    s16 pitch;
    f32 damping;
    void *result;
    s32 pitchDraw;
    packet.kind = 0x29;
    packet.field08 = 0xE03;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.lifetime = (u32)func_150ADA20() % 16U + 20;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field18 = 0xB0;
    packet.field19 = 0xA0;
    packet.field1A = 0x2A;
    packet.field14 = 0x40;
    packet.field15 = 0x0B;
    packet.field16 = 0x6A;
    packet.field17 = 255;
    packet.field1B = (u32)func_150ADA20() % 156U + 100;
    packet.field1C = 255;
    packet.field60 = 3;
    packet.field61 = 3;
    sample = func_150ADA68();
    packet.sizeStart = packet.sizeEnd = sample * D_800A06CC + 300.0f;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    pitchDraw = func_150ADA20();
    sample = func_150ADA68();
    pitch = (u32)pitchDraw % 21U - 25;
    func_15143794(angle,pitch,
        (sample * 200.0f + 350.0f) * D_800A06D0,&packet.direction);
    packet.field54 = 0.0f;
    packet.flags = 0xE05;
    if (func_150ADA20() & 1) packet.flags |= 0x40;
    if (func_150ADA20() & 1) packet.flags |= 0x80;
    packet.field62 = 8;
    packet.field63 = -1;
    packet.field1E = 10;
    packet.field20 = 25;
    packet.field22 = 27;
    packet.field24 = D_800A06D4;
    damping = D_800A06D8;
    result = func_15130374(&packet,1,4,slot,1);
    if (result != 0) memcpy((u8 *)result + 0xA8,&damping,4);
    return 1;
}



extern s32 D_800BE9E4;
typedef struct { u8 pad00[0x58]; f32 x, pad5C, z; u8 pad64[0x44]; f32 damping; } DampingState150CC8D4;
/* Apply one damping step for each elapsed tick. */
s32 func_150CC8D4(DampingState150CC8D4 *state, s32 unused) {
    u32 ticks;
    f32 *factor = &state->damping;
    for (ticks = (u32)D_800BE9E4; ticks != 0; ticks--) {
        state->x *= *factor;
        state->z *= *factor;
    }
    return 1;
}

#include "structs.h"

typedef struct {
    f32 field00,field04,sizeStart,sizeEnd;
    vertex rotation,scale,position,direction;
    f32 field40,field44,field48,field4C;
    u32 field50; s16 lifetime,field56;
    u8 field58,reserved59[3]; u32 field5C;
    u8 field60,field61,field62,field63,field64,field65,field66,field67,field68;
    u8 reserved69,field6A,reserved6B; u32 field6C;
    u8 field70,reserved71; s16 field72,field74; u8 reserved76[6];
} RadialSprite150CCA7C;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16,s16,f32,vertex *);
void *func_15132A4C(void *,s32,s32,s32,u8,s32);

extern f32 D_800A06DC,D_800A06E0,D_800A06E4,D_800A06E8;
extern f32 D_800A06F0,D_800A06F4,D_800A06EC,D_800A06F8;

/* Emit a rotating radial sprite with randomized velocity and lifetime. */
s32 func_150CCA7C(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,s16 angle,u8 start,f32 radius,
    s32 style,f32 extra,s32 context,u8 slot) {
    f32 sample;
    RadialSprite150CCA7C packet;
    s16 pitch;
    s32 pitchDraw;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
    packet.field50 = 0x29E8;
    packet.rotation.z = packet.rotation.y = packet.rotation.x = 0.0f;
    packet.field44 = 0.0f;
    packet.field00 = 1.0f;
    packet.field56 = 32;
    packet.field04 = D_800A06DC;
    pitchDraw = func_150ADA20();
    sample = func_150ADA68();
    pitch = (u32)pitchDraw % 44U - 63;
    func_15143794(angle,pitch,(sample * 200.0f + 300.0f) * D_800A06E0,&packet.direction);
    packet.field40 = (func_150ADA68() * 260.0f + -130.0f) * D_800A06E4;
    packet.field48 = (func_150ADA68() * 260.0f + -130.0f) * D_800A06E8;
    packet.lifetime = (u32)func_150ADA20() % 51U + 50;
    packet.field4C = (func_150ADA68() * D_800A06EC + D_800A06F0) * D_800A06F4;
    sample = (func_150ADA68() * 500.0f + 100.0f) * D_800A06F8;
    packet.sizeEnd = packet.sizeStart = sample;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = (u32)func_150ADA20() % 101U + 155;
    packet.field61 = 3;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 32;
    packet.field74 = 7;
    func_15132A4C(&packet,3,255,0,slot,0);
    return 1;
}


typedef struct {
    u8 pad0[0x20];
    f32 rotation[3];
    u8 pad2C[0xC];
    f32 position[3];
    f32 velocity[3];
    f32 angularVelocity[3];
    f32 verticalAcceleration;
} GeneratedF9430KinematicObject;

/* Advance position and rotation, including vertical acceleration over the timestep. */
s32 func_150CCCB4(GeneratedF9430KinematicObject *object) {
    object->position[0] += object->velocity[0] * D_800BE9A4;
    object->position[1] += object->velocity[1] * D_800BE9A4 +
        object->verticalAcceleration * D_800BE9A4 * D_800BE9A4 * 0.5f;
    object->position[2] += object->velocity[2] * D_800BE9A4;
    object->velocity[1] += object->verticalAcceleration * D_800BE9A4;
    object->rotation[0] += object->angularVelocity[0] * D_800BE9A4;
    object->rotation[1] += object->angularVelocity[1] * D_800BE9A4;
    object->rotation[2] += object->angularVelocity[2] * D_800BE9A4;
    return 1;
}
