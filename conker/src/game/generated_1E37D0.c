#include <ultra64.h>
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ActorPosition151B6320;

typedef struct {
    ActorPosition151B6320 position;
    s16 duration;
    u16 flags;
    s32 kind;
    u8 reserved14; /* Preserved stack byte copied by the retail helper. */
    u8 count;
    u8 reserved16[2]; /* Preserved stack bytes copied by the retail helper. */
} ActorEffectRequest151B6320;

typedef struct {
    u8 *owner;
    u8 identity;
    u8 reserved05[3];
    ActorPosition151B6320 position;
    f32 velocityX;
    f32 velocityY;
    f32 lowerBound;
    f32 upperBound;
    f32 velocityZ;
    u32 reserved28; /* Retail copies this untouched stack word. */
} ActorEffectPayload151B6320;

typedef struct {
    ActorEffectPayload151B6320 payload;
    u32 layoutGap; /* Original local spacing; not part of either packet. */
    ActorEffectRequest151B6320 request;
    u32 layoutTail; /* Preserves the original 0x90-byte frame. */
} ActorEffectLocals151B6320;

u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32,
    void *, u8, s32);
void *memcpy(void *, const void *, unsigned int);

extern void (*D_8008FB98[])(u8 *, s32, u8);

/* Recovered trail callbacks and remaining placeholders from asm/1E37D0.s. */

/* Snapshot one actor position and submit its retail effect packet. */
void func_151B6320(u8 *actor, u8 channel, s32 context) {
    ActorEffectLocals151B6320 locals;
    u8 *record;

    locals.request.count = 10;
    locals.request.position.x = *(f32 *)(actor + 0x14);
    locals.request.position.y = *(f32 *)(actor + 0x18);
    locals.request.position.z = *(f32 *)(actor + 0x1C);
    locals.request.duration = 300;
    locals.request.flags = 6;
    locals.payload.owner = actor;
    locals.payload.identity = actor[0x3B];
    locals.payload.position = locals.request.position;
    locals.payload.velocityX = 0.0f;
    locals.payload.velocityY = 0.0f;
    locals.payload.upperBound = -16384.0f;
    locals.payload.lowerBound = -16384.0f;
    locals.payload.velocityZ = 0.0f;
    locals.request.kind = 13;
    record = func_15147A80(&locals.request, 0x30, 0x1C, 0xB, 0xB, 0xB,
        0, 0, NULL, channel, context);
    if (record != NULL) {
        memcpy(*(void **)(record + 0x98), &locals.payload, 0x2C);
    }
}

typedef struct {
    ActorPosition151B6320 position;
    f32 lifetime;
    u8 opacity;
    u8 retained11[3];
    u32 retained14;
    f32 distance;
} TrailFadeRecord151B6420;
typedef struct {
    u8 retained00[0x1E];
    u16 flags;
    u8 retained20[5];
    u8 capacity;
    u8 retained26[6];
    s8 count, tail, head;
    u8 retained2F[0x25];
    ActorPosition151B6320 position;
    u8 retained60[0x34];
    TrailFadeRecord151B6420 *records;
} TrailFadeOwner151B6420;
extern f32 D_800BE9A4;
extern f32 D_800AA470;

/* IDO emits the retail scale (0x3EFCED92) in the trail literal pool. */
#if defined(__sgi) && !defined(__GNUC__)
#define TRAIL_FADE_SCALE 0.49400001764f
#else
#define TRAIL_FADE_SCALE D_800AA470
#endif

/* Age the trail ring, fade its retained points, and copy its oldest position. */
s32 func_151B6420(TrailFadeOwner151B6420 *owner) {
    TrailFadeRecord151B6420 *records = owner->records;
    TrailFadeRecord151B6420 *record;
    s32 index;
    s32 opacity;
    f32 oldestDistance;
    f32 distanceDelta;

    if (owner->count < 2 && (owner->flags & 8)) return 0;
    index = owner->head;
    while (index != owner->tail) {
        index--;
        if (index < 0) index = owner->capacity - 1;
        record = &records[index];
        record->lifetime -= D_800BE9A4;
        if (record->lifetime < 0.0f) {
            while (index != owner->tail) {
                owner->tail++;
                if (owner->tail == owner->capacity) owner->tail = 0;
                owner->count--;
            }
        }
    }
    if (owner->count > 0) {
        oldestDistance = records[owner->tail].distance;
        index = owner->tail;
        do {
            record = &records[index];
            distanceDelta = record->distance - oldestDistance;
            opacity = distanceDelta * TRAIL_FADE_SCALE;
            if (opacity > 155) record->opacity = 155;
            else record->opacity = opacity;
            index++;
            if (index >= owner->capacity) index = 0;
        } while (index != owner->head);
    }
    if (owner->count > 0) owner->position = records[owner->tail].position;
    else {
        owner->position.x = 0.0f;
        owner->position.y = 0.0f;
        owner->position.z = 0.0f;
    }
    return 1;
}
#undef TRAIL_FADE_SCALE



typedef struct {
    u32 active;
    u8 retained04[0x10];
    ActorPosition151B6320 position;
    u8 retained20[0x1B];
    u8 identity;
    f32 speed;
} TrailActor151B65D4;
typedef struct {
    TrailActor151B65D4 *actor;
    u8 identity;
    u8 retained05[3];
    ActorPosition151B6320 position;
    f32 fraction, age, textureEnd, texture, distance;
    u32 retained28;
} TrailPayload151B65D4;
typedef struct {
    ActorPosition151B6320 position;
    f32 lifetime;
    u8 opacity, retained11[3];
    f32 texture, distance;
} TrailPoint151B65D4;
typedef struct {
    u8 retained00[0x10];
    ActorPosition151B6320 position;
    u8 retained1C[2];
    u16 flags;
    u8 retained20[5], capacity, retained26[6];
    s8 count, tail, head;
    u8 retained2F, state, retained31[0x63];
    TrailPoint151B65D4 *records;
    TrailPayload151B65D4 *payload;
} TrailOwner151B65D4;
extern f32 D_800AA474, D_800AA478;
f32 func_15143E64(f32 *);

/* Add interpolated trail points while the linked actor remains valid and moving. */
s32 func_151B65D4(TrailOwner151B65D4 *owner) {
    TrailPayload151B65D4 *payload = owner->payload;
    TrailPoint151B65D4 *records = owner->records;
    TrailActor151B65D4 *actor = payload->actor;
    f32 difference[3];
    ActorPosition151B6320 step;
    TrailPoint151B65D4 *record;
    ActorPosition151B6320 point;
    f32 distance, reciprocal, age, ageStep, texture;
    f32 emittedDistance, textureGap;
    f32 distanceStep, amount, textureStep;

    if (actor->active == 0 || actor->identity != payload->identity || actor->speed < 15.0f) {
        owner->state = 0;
        owner->flags |= 8;
        return 1;
    }
    owner->position.x = actor->position.x;
    owner->position.y = actor->position.y;
    owner->position.z = actor->position.z;
    difference[0] = owner->position.x - payload->position.x;
    difference[1] = owner->position.y - payload->position.y;
    difference[2] = owner->position.z - payload->position.z;
    distance = func_15143E64(difference);
    payload->fraction += distance * D_800AA474 * D_800BE9A4;
    payload->textureEnd += distance * D_800AA478;
    amount = payload->fraction;

    if (amount > 1.0f) {
        reciprocal = 1.0f / payload->fraction;
        age = payload->age + D_800BE9A4;
        ageStep = -(age * reciprocal);
        point = payload->position;
        step.x = difference[0] * reciprocal;
        step.y = difference[1] * reciprocal;
        step.z = difference[2] * reciprocal;
        /* Start at the saved texture coordinate, then interpolate toward the new end. */
        textureStep = payload->texture;
        texture = textureStep;
        emittedDistance = payload->distance;
        textureGap = payload->textureEnd - textureStep;
        textureStep = textureGap * reciprocal;
        distanceStep = distance * reciprocal;

        do {
            record = &records[owner->head];
            record->position = point;
            record->opacity = 155;
            record->texture = texture;
            record->lifetime = 13.0f - age;
            age += ageStep;
            while (record->texture > 16384.0f) record->texture -= 32768.0f;
            record->distance = emittedDistance;
            owner->head++;
            if (owner->head == owner->capacity) owner->head = 0;
            owner->count++;
            if (owner->head == owner->tail) {
                owner->tail++;
                if (owner->tail == owner->capacity) owner->tail = 0;
                owner->count--;
            }
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            texture += textureStep;
            emittedDistance += distanceStep;
            payload->fraction -= 1.0f;
        } while (payload->fraction > 1.0f);
        payload->position = point;
        payload->texture = texture;
        payload->distance = emittedDistance;
        payload->age = age;
    }
    return 1;
}


extern u8 D_80090CD4[];
extern u32 D_800A4AC8[], D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
f32 sqrtf(f32);

/* Advance the byte cursor by one SDK packet. Each GBI macro below
 * evaluates its packet expression once. */
#define NEXT_TRAIL_PACKET() (packet = (Gfx *)commands, commands += sizeof(Gfx), packet)

/* Render the 28-byte records from func_151B65D4 as camera-facing pairs of trail vertices. */
u8 *func_151B6928(u8 *actor, u8 *commands, s16 index) {
    Vtx *v;
    TrailPoint151B65D4 *samples;
    f32 *eye;
    u8 dirty;
    ActorPosition151B6320 current, previous, tangent, view, side;
    s32 i, last;
    f32 length;
    Gfx *packet;
    f32 tex, prevTex;
    s32 alpha, prevAlpha;

    if ((s8)actor[0x2C] >= 2) {
        func_151D5D60(actor + 0x84, index, (actor[0x25] << 5) + 160, &v, NULL);
        if (v) {
            samples = *(TrailPoint151B65D4 **)(actor + 0x94);
            eye = func_15144B34(index);
            dirty = 1;
            commands = (u8 *)func_15142E24((Gfx *)commands, D_80090CD4, 0, 0, 0, 0, 31, 0, NULL, &dirty, 3);
            commands = (u8 *)func_15142C10((Gfx *)commands, 255, 255, 255, 255, &dirty);
            commands = (u8 *)func_1513F4E4((Gfx *)commands, 78, &dirty);
            commands = (u8 *)func_15142B7C((Gfx *)commands, 0x200005, 0x1F0600);
            commands = (u8 *)func_15142FBC((Gfx *)commands, (D_800D2C9C | 0x80000) | 0x2CA0, D_800A4AC8[6] | D_800A4AC8[7], &dirty);

            /* A live head starts at the actor. Otherwise use the newest saved sample. */
            if (*(u16 *)(actor + 0x1E) & 2) {
                i = (s8)actor[0x2E] - 1;
                if (i < 0) i = actor[0x25] - 1;
                previous = *(ActorPosition151B6320 *)(actor + 0x10);
                prevTex = 0.0f;
                prevAlpha = 128;
            } else {
                last = (s8)actor[0x2E] - 1;
                if (last < 0) last = actor[0x25] - 1;
                i = last - 1;
                if (i < 0) i = actor[0x25] - 1;
                previous = samples[last].position;
                prevAlpha = samples[last].opacity;
                prevTex = samples[last].texture;
            }
            current = samples[i].position;
            alpha = samples[i].opacity;
            tex = samples[i].texture;
            tangent.x = previous.x - current.x;
            tangent.y = previous.y - current.y;
            tangent.z = previous.z - current.z;
            view.x = previous.x - eye[0];
            view.y = previous.y - eye[1];
            view.z = previous.z - eye[2];
            side.x = tangent.y * view.z - view.y * tangent.z;
            side.y = tangent.z * view.x - view.z * tangent.x;
            side.z = tangent.x * view.y - view.x * tangent.y;
            length = side.x * side.x + side.y * side.y + side.z * side.z;
            if (length == 0.0f) {
                side.z = side.y = side.x = 0.0f;
            } else {
                length = 10.0f / sqrtf(length);
                side.x *= length;
                side.y *= length;
                side.z *= length;
            }

            v->v.ob[0] = (s16)(s32)(previous.x + side.x);
            v->v.ob[1] = (s16)(s32)(previous.y + side.y);
            v->v.ob[2] = (s16)(s32)(previous.z + side.z);
            v->v.tc[0] = (s16)(s32)prevTex;
            v->v.tc[1] = 0;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = prevAlpha;
            v->v.flag = 0;
            v++;
            v->v.ob[0] = (s16)(s32)(previous.x - side.x);
            v->v.ob[1] = (s16)(s32)(previous.y - side.y);
            v->v.ob[2] = (s16)(s32)(previous.z - side.z);
            v->v.tc[0] = (s16)(s32)prevTex;
            v->v.tc[1] = 2047;
            v->v.cn[0] = 255;
            v->v.cn[1] = 255;
            v->v.cn[2] = 255;
            v->v.cn[3] = prevAlpha;
            v->v.flag = 0;
            v++;

            /* Reuse the preceding pair for the next two triangles. */
            do {
                tangent.x = previous.x - current.x;
                tangent.y = previous.y - current.y;
                tangent.z = previous.z - current.z;
                view.x = current.x - eye[0];
                view.y = current.y - eye[1];
                view.z = current.z - eye[2];
                side.x = tangent.y * view.z - view.y * tangent.z;
                side.y = tangent.z * view.x - view.z * tangent.x;
                side.z = tangent.x * view.y - view.x * tangent.y;
                length = side.x * side.x + side.y * side.y + side.z * side.z;
                if (length == 0.0f) {
                    side.z = side.y = side.x = 0.0f;
                } else {
                    length = 10.0f / sqrtf(length);
                    side.x *= length;
                    side.y *= length;
                    side.z *= length;
                }
                v->v.ob[0] = (s16)(s32)(current.x + side.x);
                v->v.ob[1] = (s16)(s32)(current.y + side.y);
                v->v.ob[2] = (s16)(s32)(current.z + side.z);
                v->v.tc[0] = (s16)(s32)tex;
                v->v.tc[1] = 0;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = alpha;
                v->v.flag = 0;
                v++;
                v->v.ob[0] = (s16)(s32)(current.x - side.x);
                v->v.ob[1] = (s16)(s32)(current.y - side.y);
                v->v.ob[2] = (s16)(s32)(current.z - side.z);
                v->v.tc[0] = (s16)(s32)tex;
                v->v.tc[1] = 2047;
                v->v.cn[0] = 255;
                v->v.cn[1] = 255;
                v->v.cn[2] = 255;
                v->v.cn[3] = alpha;
                v->v.flag = 0;
                v++;
                gSPVertex(NEXT_TRAIL_PACKET(), v - 4, 4, 0);
                gSP1Triangle(NEXT_TRAIL_PACKET(), 0, 1, 2, 0);
                gSP1Triangle(NEXT_TRAIL_PACKET(), 1, 3, 2, 0);
                last = i;
                if (--i < 0) i = actor[0x25] - 1;
                if (last != (s8)actor[0x2D]) {
                    previous = current;
                    current = samples[i].position;
                    alpha = samples[i].opacity;
                    tex = samples[i].texture;
                }
            } while (last != (s8)actor[0x2D]);
        }
    }
    return commands;
}
#undef NEXT_TRAIL_PACKET

/* Disconnect a matching endpoint or follow its replacement in the event pair. */
void func_151B70B4(u8 *owner, u8 *pair, u8 command) {
    u8 *link;
    s32 current;
    u32 first;

    link = *(u8 **)(owner + 0x98);
    first = *(u32 *)link;
    current = (s32)first;

    if (command == 0) {
        if (*(u32 *)pair != first) {
            return;
        }
        owner[0x30] = 0;
        *(u16 *)(owner + 0x1E) |= 8;
        /* Keep the flag store before the return, outside its delay slot. */
        goto cleared;
cleared:
        return;
    }

    if (command == 0x2D) {
        first = *(u32 *)pair;
        if ((s32)first == current) {
            *(s32 *)link = *(s32 *)(pair + 4);
            link[4] = pair[9];
            return;
        }
        /* The old endpoint is dead after this XOR equality test. */
        if ((current = *(s32 *)(pair + 4) ^ current) == 0) {
            *(u32 *)link = first;
            link[4] = pair[8];
        }
    }
}


typedef struct { u8 retained00[0x14]; ActorPosition151B6320 position; } ParticleActor151B7144;
typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    ActorPosition151B6320 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, retained5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 retained66[2];
    s16 retained68;
    u8 retained6A[2];
    f32 retained6C;
} ParticleDefinition151B7144;
extern f32 D_800AA47C;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_15130280(ParticleDefinition151B7144 *, u8, void *, s32, u8, s32);

/* Submit one randomized particle at the actor's current position. */
void func_151B7144(ParticleActor151B7144 *actor, u8 priority, s32 context) {
    ParticleDefinition151B7144 packet;
    u32 secondFlag, firstFlag;

    packet.paletteIndex = 0x29;
    packet.code08 = 0x0E03;
    packet.flags00 = 0x200005;
    packet.zero04 = 0;
    packet.zero0C = 0;
    packet.zero10 = 0;
    packet.value1E = 0x12;
    packet.value20 = 0x0E;
    firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
    /* The 0x40 draw precedes the 0x80 draw. */
    secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
    packet.flags58 = secondFlag | 1 | firstFlag | 0x200 | 0x400 | 0x800 | 0x4000 | 0x8000 | 0x10000;
    packet.value60 = 3;
    packet.value61 = 3;
    packet.value62 = -1;
    packet.value63 = -1;
    packet.value64 = -1;
    packet.value65 = 0;
    packet.value22 = 0x28;
    packet.rgba14[0] = 0xDD;
    packet.rgba14[1] = 0xD3;
    packet.rgba14[2] = 0xCD;
    packet.rgba14[3] = 0xFF;
    packet.rgba18[0] = 0x57;
    packet.rgba18[1] = 0x55;
    packet.rgba18[2] = 0x5A;
    packet.value1C = 0xFF;
    packet.parameter = 0.0f;
    packet.scale = D_800AA47C;
    packet.position.x = actor->position.x;
    packet.position.y = actor->position.y;
    packet.position.z = actor->position.z;
    packet.velocity.x = 0.0f;
    packet.velocity.y = 0.0f;
    packet.velocity.z = 0.0f;
    packet.rgba18[3] = (u32)func_150ADA20() % 56U + 200;
    packet.lifetime = (u32)func_150ADA20() % 10U + 30;
    packet.extentX = packet.extentY = func_150ADA68() * 50.0f + 89.0f;
    packet.acceleration.x = 0.0f;
    packet.acceleration.y = 0.0f;
    packet.acceleration.z = 0.0f;
    func_15130280(&packet, 1, NULL, 0, priority, context);
}


typedef struct {
    ActorPosition151B6320 position;
    s16 duration;
    u16 flags;
    s32 kind;
    u8 mode, count;
    u8 retained16[6]; /* The factory copies all 28 request bytes. */
} CallbackRequest151B7328;
typedef struct {
    void *particle;
    void *payload;
    u8 callback;
    u8 retained09[7]; /* Payload data begins after the 16-byte prefix. */
} CallbackPayload151B7328;
typedef struct { s32 entries[4]; } ParticlePalette151B7328;
extern ActorPosition151B6320 D_800A5480;
extern ParticlePalette151B7328 D_800AA460;
extern f32 D_800AA480;
extern s32 (*D_8008FB90[])(void *, void *);
void func_1516972C(u8 *);

/* Create a callback-owned record and attach its randomized particle. */
u8 *func_151B7328(const void *payload, u8 callbackIndex, s32 payloadBytes,
    u8 priority, s32 context) {
    CallbackRequest151B7328 request;
    CallbackPayload151B7328 initial;
    CallbackPayload151B7328 *saved;
    ParticleDefinition151B7144 packet;
    ParticlePalette151B7328 palette;
    u8 *record;
    u32 firstFlag;

    initial.particle = NULL;
    initial.payload = NULL;
    initial.callback = callbackIndex;
    request.count = 20;
    request.position = D_800A5480;
    request.duration = 300;
    request.flags = 20;
    request.kind = 16;
    request.mode = 2;
    record = func_15147A80(&request, (u32)payloadBytes + 16U, 20,
        0, 14, 14, 0, 0, NULL, priority, context);
    if (record != NULL) {
        saved = *(CallbackPayload151B7328 **)(record + 0x98);
        memcpy(saved, &initial, 12);
        saved->payload = (u8 *)saved + 16;
#if defined(__sgi) && !defined(__GNUC__)
        /* Pass the destination as an o32 address so IDO keeps the header in a3. */
        memcpy((void *)(u32)saved->payload, payload, payloadBytes);
#else
        memcpy(saved->payload, payload, payloadBytes);
#endif
        if (D_8008FB90[callbackIndex](record,
                (ActorPosition151B6320 *)(record + 0x10)) == 0) {
            func_1516972C(record);
            return NULL;
        }
        palette = D_800AA460;
        packet.paletteIndex = palette.entries[func_150ADA20() & 3];
        packet.code08 = 0x1303;
        packet.flags00 = 0x200005;
        packet.zero04 = 0;
        packet.lifetime = 300;
        packet.zero0C = 0;
        packet.zero10 = 0;
        packet.rgba14[0] = 255;
        packet.rgba14[1] = 255;
        packet.rgba14[2] = 255;
        packet.rgba14[3] = 255;
        packet.rgba18[0] = 255;
        packet.rgba18[1] = 255;
        packet.rgba18[2] = 255;
        packet.rgba18[3] = 255;
        packet.value1C = 255;
        packet.extentX = packet.extentY = func_150ADA68() * 800.0f + D_800AA480;
        packet.position = request.position;
        packet.velocity = D_800A5480;
        packet.acceleration = D_800A5480;
        packet.value1E = 1;
        packet.value20 = 255;
        packet.value22 = 1;
        packet.parameter = 0.0f;
        packet.scale = 1.0f;
        firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
        /* Keep each render bit separate for the retail IDO schedule. */
        packet.flags58 = ((func_150ADA20() & 1) ? 0x80 : 0) | firstFlag | 0x4000 | 0x8000 | 0x40000;
        packet.value60 = 6;
        packet.value61 = 5;
        packet.value62 = -1;
        packet.value63 = -1;
        packet.value64 = -1;
        packet.value65 = 0;
        packet.retained5C = 0;
        packet.retained66[0] = 255;
        saved->particle = func_15130280(&packet, 1, NULL, 0, priority, context);
    }
    return record;
}


typedef struct {
    ActorPosition151B6320 position;
    f32 distance;
    u8 opacity;
    u8 retained11[3];
} TrailRecord151B77F4;
typedef struct { u8 retained00[0x40]; ActorPosition151B6320 position; } TrailAttached151B77F4;
typedef struct {
    TrailAttached151B77F4 *attached;
    void *link;
    u8 callback;
    u8 retained09[3];
} TrailAux151B77F4;
typedef struct {
    u8 retained00[0x10];
    ActorPosition151B6320 position;
    u8 retained1C[9];
    u8 capacity;
    u8 retained26[6];
    s8 count, tail, head;
    u8 retained2F[0x65];
    TrailRecord151B77F4 *records;
    TrailAux151B77F4 *aux;
} TrailOwner151B77F4;
extern s32 D_800BE9E4;
extern s32 (*D_8008FB90[])(void *, void *);
f32 func_15143E64(f32 *);

typedef struct { u8 *record; u8 identity; u8 retained05[3]; } TrailInputLink151B7678;

/* Both table entries accept an owner and a writable position vector. */
s32 func_151B7678(void *owner, void *position) {
    ActorPosition151B6320 *output = position;
    TrailAux151B77F4 *container = ((TrailOwner151B77F4 *)owner)->aux;
    TrailInputLink151B7678 *entry = container->link;
    u8 *record = entry->record;

    if (*(s32 *)record == 0 || entry->identity != record[0x3B]) {
        return 0;
    }
    output->x = *(f32 *)(record + 0x14);
    output->y = *(f32 *)(record + 0x18);
    output->z = *(f32 *)(record + 0x1C);
    return 1;
}

typedef struct { u8 reserved00[0x18]; f32 scaleX, scaleY; f32 rotation[3]; u8 reserved2C[0xC]; f32 translation[3]; } MatrixSource151B76CC;
typedef struct { MatrixSource151B76CC *source; } MatrixLink151B76CC;
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
/* Transform a local offset through the linked scaled rotation and translation. */
s32 func_151B76CC(void *owner, void *output) {
    TrailAux151B77F4 *aux = ((TrailOwner151B77F4 *)owner)->aux;
    MatrixLink151B76CC *link = (MatrixLink151B76CC *)aux->link;
    MatrixSource151B76CC *source = link->source;
    f32 matrix[4][4];

    func_150A8050(matrix, source->rotation[0], source->rotation[1], source->rotation[2]);
    matrix[3][0] = source->translation[0];
    matrix[3][1] = source->translation[1];
    matrix[3][2] = source->translation[2];
    matrix[0][0] *= source->scaleX;
    matrix[0][1] *= source->scaleX;
    matrix[0][2] *= source->scaleX;
    matrix[1][0] *= source->scaleY;
    matrix[1][1] *= source->scaleY;
    matrix[1][2] *= source->scaleY;
    matrix[2][0] *= source->scaleX;
    matrix[2][1] *= source->scaleX;
    matrix[2][2] *= source->scaleX;
    func_150A7960(matrix, 0.0f, 0.0f, -250.0f, &((ActorPosition151B6320 *)output)->x, &((ActorPosition151B6320 *)output)->y, &((ActorPosition151B6320 *)output)->z);
    return 1;
}

/* Append the callback's position and traveled distance to the trail ring. */
s32 func_151B77F4(TrailOwner151B77F4 *owner) {
    TrailAux151B77F4 *aux = owner->aux;
    TrailRecord151B77F4 *records = owner->records;
    ActorPosition151B6320 previous;
    f32 difference[3];
    f32 distance;

    if (D_800BE9E4 > 0) {
        previous = owner->position;
        if (!D_8008FB90[aux->callback](owner, &owner->position)) {
            return 0;
        }
        if (aux->attached != NULL) {
            aux->attached->position = owner->position;
        }
        difference[0] = owner->position.x - previous.x;
        difference[1] = owner->position.y - previous.y;
        difference[2] = owner->position.z - previous.z;
        distance = func_15143E64(difference);
        {
            TrailRecord151B77F4 *record = &records[owner->head];
            record->position = owner->position;
            record->distance = distance;
            record->opacity = 255;
            owner->head++;
            if (owner->head == owner->capacity) owner->head = 0;
            owner->count++;
            if (owner->head == owner->tail) {
                owner->tail++;
                if (owner->tail == owner->capacity) owner->tail = 0;
                owner->count--;
            }
        }
    }
    return 1;
}


extern f32 D_800AA484;

/* Limit the trail's accumulated distance and fade its remaining ring points. */
s32 func_151B7998(TrailOwner151B77F4 *owner) {
    TrailRecord151B77F4 *records = owner->records;
    s32 index, previous;
    f32 total, reciprocal, remaining, opacityScale;
    f32 distance, ratio, limit;
    f32 x0, y0, z0, x1, y1, z1;
    f32 dx, dy, dz;

    if (owner->count >= 2) {
        total = 0.0f;
        index = owner->head - 1;
        if (index < 0) index = owner->capacity - 1;
        if (index != owner->tail) {
            limit = D_800AA484;
            do {
            previous = index;
            index--;
            if (index < 0) index = owner->capacity - 1;
            distance = records[previous].distance;
            total += distance;
            if (total > limit) {
                if (distance != 0.0f) {
                    ratio = (total - limit) / distance;
                    x0 = records[previous].position.x;
                    y0 = records[previous].position.y;
                    z0 = records[previous].position.z;
                    x1 = records[index].position.x;
                    y1 = records[index].position.y;
                    z1 = records[index].position.z;
                    dx = x1 - x0;
                    dy = y1 - y0;
                    dz = z1 - z0;
                    records[index].position.x = x1 - dx * ratio;
                    records[index].position.y = y1 - dy * ratio;
                    records[index].position.z = z1 - dz * ratio;
                    records[previous].distance *= 1.0f - ratio;
                }
                total = limit;
                while (index != owner->tail) {
                    owner->tail++;
                    if (owner->tail == owner->capacity) owner->tail = 0;
                    owner->count--;
                }
            }
            } while (index != owner->tail);
        }
        if (total != 0.0f) reciprocal = 1.0f / total;
        else reciprocal = 0.0f;
    }
    if (owner->count >= 2) {
        remaining = total;
        opacityScale = 255.0f * reciprocal;
        index = owner->head - 1;
        do {
            distance = remaining * opacityScale;
            if (index < 0) index = owner->capacity - 1;
            records[index].opacity = (u32)distance;
            remaining -= records[index].distance;
            if (index == owner->tail) break;
            index--;
        } while (1);
    }
    return 1;
}


extern u8 D_80091100[];

/* Render the 20-byte history from func_151B7998 as camera-facing pairs of trail vertices. */
Gfx *func_151B7C38(TrailOwner151B77F4 *actor, Gfx *commands, s16 index) {
    ActorPosition151B6320 current, previous;
    s32 i, last;
    f32 *eye;
    TrailRecord151B77F4 *samples;
    ActorPosition151B6320 tangent, view, side;
    f32 length;
    u8 dirty;
    Vtx *v;
    s32 alpha, prevAlpha;

    if (actor->count < 2) return commands;
    samples = actor->records;
    func_151D5D60((u8 *)actor + 0x84, index, (actor->capacity << 5) + 160, &v, NULL);
    if (!v) return commands;

    eye = func_15144B34(index);
    dirty = 1;
    commands = func_15142E24(commands, D_80091100, 0, 0, 0, 0, 120, 0, NULL, &dirty, 3);
    commands = func_15142B7C(commands, 0x200005, 0x1F0600);
    commands = func_1513F4E4(commands, 86, &dirty);
    commands = func_15142FBC(commands, (D_800D2C9C | 0x80000) | 0x2CA0, D_800A4AC8[6] | D_800A4AC8[7], &dirty);

    /* Walk backward from the newest saved pair through the tail. */
    last = actor->head - 1;
    if (last < 0) last = actor->capacity - 1;
    i = last - 1;
    if (i < 0) i = actor->capacity - 1;
    previous = samples[last].position;
    prevAlpha = samples[last].opacity;
    current = samples[i].position;
    alpha = samples[i].opacity;
    tangent.x = previous.x - current.x;
    tangent.y = previous.y - current.y;
    tangent.z = previous.z - current.z;
    view.x = previous.x - eye[0];
    view.y = previous.y - eye[1];
    view.z = previous.z - eye[2];
    side.x = tangent.y * view.z - view.y * tangent.z;
    side.y = tangent.z * view.x - view.z * tangent.x;
    side.z = tangent.x * view.y - view.x * tangent.y;
    length = side.x * side.x + side.y * side.y + side.z * side.z;
    if (length != 0.0f) {
        length = 29.0f / sqrtf(length);
        side.x *= length;
        side.y *= length;
        side.z *= length;
    } else {
        side.z = side.y = side.x = 0.0f;
    }

    /* Only the alpha byte of each vertex color is written. */
    v->v.ob[0] = (s16)(s32)(previous.x + side.x);
    v->v.ob[1] = (s16)(s32)(previous.y + side.y);
    v->v.ob[2] = (s16)(s32)(previous.z + side.z);
    v->v.tc[0] = 5;
    v->v.tc[1] = 0;
    v->v.cn[3] = prevAlpha;
    v->v.flag = 0;
    v++;
    /* Only the alpha byte of each vertex color is written. */
    v->v.ob[0] = (s16)(s32)(previous.x - side.x);
    v->v.ob[1] = (s16)(s32)(previous.y - side.y);
    v->v.ob[2] = (s16)(s32)(previous.z - side.z);
    v->v.tc[0] = 8100;
    v->v.tc[1] = 0;
    v->v.cn[3] = prevAlpha;
    v->v.flag = 0;
    v++;

    /* Reuse the preceding pair for the next two triangles. */
    do {
        tangent.x = previous.x - current.x;
        tangent.y = previous.y - current.y;
        tangent.z = previous.z - current.z;
        view.x = current.x - eye[0];
        view.y = current.y - eye[1];
        view.z = current.z - eye[2];
        side.x = tangent.y * view.z - view.y * tangent.z;
        side.y = tangent.z * view.x - view.z * tangent.x;
        side.z = tangent.x * view.y - view.x * tangent.y;
        length = side.x * side.x + side.y * side.y + side.z * side.z;
        if (length != 0.0f) {
            length = 29.0f / sqrtf(length);
            side.x *= length;
            side.y *= length;
            side.z *= length;
        } else {
            side.z = side.y = side.x = 0.0f;
        }
        v->v.ob[0] = (s16)(s32)(current.x + side.x);
        v->v.ob[1] = (s16)(s32)(current.y + side.y);
        v->v.ob[2] = (s16)(s32)(current.z + side.z);
        v->v.tc[0] = 5;
        v->v.tc[1] = 0;
        v->v.cn[3] = alpha;
        v->v.flag = 0;
        v++;
        v->v.ob[0] = (s16)(s32)(current.x - side.x);
        v->v.ob[1] = (s16)(s32)(current.y - side.y);
        v->v.ob[2] = (s16)(s32)(current.z - side.z);
        v->v.tc[0] = 8100;
        v->v.tc[1] = 0;
        v->v.cn[3] = alpha;
        v->v.flag = 0;
        v++;
        gSPVertex(commands++, v - 4, 4, 0);
        gSP2Triangles(commands++, 0, 1, 2, 0, 1, 3, 2, 0);
        last = i;
        if (--i < 0) i = actor->capacity - 1;
        if (last != actor->tail) {
            previous = samples[last].position;
            current = samples[i].position;
            alpha = samples[i].opacity;
        }
    } while (last != actor->tail);
    return commands;
}

void func_151B82CC(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    void (*temp_v1)(u8 *, s32, u8) =
        D_8008FB98[*(temp_v0 + 8)];

    if (temp_v1 != 0) {
        temp_v1(arg0, arg1, arg2);
    }
}

void func_151B8318(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *container = *(u8 **)(arg0 + 0x98);
    u8 *entry = *(u8 **)(container + 4);

    if (arg2 == 0) {
        s32 value = *(s32 *)arg1;

        if (value == *(s32 *)entry || entry[4] == arg1[4]) {
            func_1516972C(arg0);
        }
    }
}

void func_151B8370(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    arg1 = *(s32 *) temp_v0;
    if (arg1 != 0) {
        func_1516972C(arg1);
    }
}

s32 func_151B83A0(s32 arg0) {
    func_151B8370(arg0);
    func_151478F4(arg0);
}

s32 func_151B83CC(s32 arg0) {
    func_151B8370(arg0);
    func_15147928(arg0);
}
