#include <ultra64.h>
#include "game/projectile_impact.h"

/* Projectile motion, impacts and effects for asm/1EF500.s. */

typedef struct {
    u8 reserved00[0x2C];
    s16 mode;
} ImpactAudioState;

extern ImpactAudioState *D_800B0DF0;
extern u8 D_800BE616;
extern f32 D_800AAA30, D_800AAA34;
void func_100114D0(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_1000B060(f32, f32, s32);
u32 func_1510F8CC(u32);
void func_1000E7A0(u32, s32);

/* Pack the impact type, volume and pan for audio command 8. */
void func_151C2050(struct127 *actor, struct17 *point, struct17 *direction, u32 type, f32 distance) {
    s32 pan;
    s32 volume;
    struct108 *camera;
    s32 cameraPan;
    s16 mode;
    u32 command;
    f32 level;

    if (actor != NULL) {
        /* Use the listener mix when there is no dedicated camera. */
        if (D_800BE616 || (camera = actor->camera) == NULL) {
            mode = D_800B0DF0->mode;
            if (mode == 36 || mode == 19 || mode == 77 || mode == 133 || mode == 147) {
                func_100114D0(point->unk0, point->unk4, point->unk8, 32767, 1000, 100,
                              &pan, &volume, NULL);
                if ((u32)volume > 4096) {
                    volume = (u32)volume >> 7;
                    command = (func_1510F8CC(type) + 1) | ((u32)volume << 8) | ((u32)pan << 16);
                    func_1000E7A0(8, command);
                }
            }
        } else {
            mode = D_800B0DF0->mode;
            if (mode == 36 || mode == 19) {
                /* Convert the camera angle from radians to a 256-step turn. */
                level = 255.0f - distance * D_800AAA30;
                if (level > 16.0f) {
                    cameraPan = func_1000B060(direction->unk0, direction->unk8,
                                             (u32)(camera->unk3A0 * D_800AAA34));
                    command = (func_1510F8CC(type) + 1) | ((u32)(s32)level << 8) |
                              ((u32)cameraPan << 16);
                    func_1000E7A0(8, command);
                }
            }
        }
    }
}

typedef struct {
    u8 pad00[0x10];
    f32 x, y, z;
    f32 targetX, targetY, targetZ;
} SmoothedPosition;

typedef struct {
    u8 flags;
    u8 pad01[0x5F];
    f32 direction[3];
    u8 pad6C[0x20];
    f32 remaining;
    u8 *owner;
    u8 pad94[4];
    f32 speed;
    u8 pad9C[12];
    s8 filter;
    u8 padA9[3];
    s32 parameter;
} ProjectileMotion151C43E0;

typedef struct {
    u8 flags, reserved01[0x2F];
    u8 position[0x54];
    u8 *linked;
    u8 reserved88[4];
    f32 remaining;
    u8 reserved90[0xC];
    s8 callback;
} Effect1EF500;

typedef struct {
    void *target;
    f32 distance;
    vertex point;
    u8 data14[0x18];
    vertex origin, direction;
    u8 surface[0x15];
    u8 hit, pad5A[2];
    u8 *linked;
    u32 type;
} ProjectilePath;

typedef struct {
    u8 flags, reserved01[3];
    vertex velocity, current, target;
    /* The trace spans 0x64 bytes, including direction at offset 0x38. */
    ProjectilePath trace;
    f32 remaining;
    u8 *owner;
    u8 ownerId, reserved95[3];
    f32 speed;
    s8 callback;
    u8 reserved9D;
    u16 soundHandle;
    u8 flybyEnabled, listenerIndex, reservedA2[2];
    s32 type;
    s8 filter;
    u8 reservedA9[3];
    s32 parameter;
} ProjectileSetup;

typedef struct {
    u8 kind, mode;
    s16 code, lifetime, reserved06;
    s32 zero08, zero0C;
    u8 rgba[4];
    f32 width, length;
    vertex position, velocity, acceleration;
    u32 flags;
    u8 intensity, alpha, zero46, zero47;
    u32 reserved48;
    u8 mask, reserved4D[11];
} ProjectileDescriptor;

extern u8 D_800A4AA0[];
s32 func_150ADA20(void);
s32 func_15145128(vertex *, vertex *, f32 *, f32 *);
s32 func_151D5B6C(void *, vertex *, s32, s8, s32);
s32 func_151C4B0C(void *, ProjectilePath *, vertex *, vertex *, f32 *, f32, u8, vertex *, vertex *,
                  void *, u8, f32, s32, s8, u8, u8, s32, u8);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
s32 func_151C43E0(u8 *, ProjectileMotion151C43E0 *, f32);
void func_151C4510(u8 *, ProjectileSetup *, f32);
s32 func_151C455C(void *, Effect1EF500 *, f32);
void func_1516972C(struct102 *);

/* Apply one interpolation step per elapsed tick. */
void func_151C436C(void *unused, SmoothedPosition *p, s32 ticks) {
    while (ticks > 0) {
        p->x += (p->targetX - p->x) * 0.228659f;
        p->y += (p->targetY - p->y) * 0.228659f;
        p->z += (p->targetZ - p->z) * 0.228659f;
        ticks--;
    }
}

/* Prepare the trace and advance the projectile through its first elapsed ticks. */
void *func_151C229C(void *origin, vertex *axis, void *end, vertex *normal, u8 unitNormal, void *trace,
                   f32 speed, f32 range, f32 width, f32 length, f32 radius, u8 intensity, s32 owner,
                   u8 options, u8 collide, u8 ignore, u8 chance, u8 notify, u8 callbackEnabled,
                   s8 callback, s32 type, f32 ticks, u8 mask, s8 filter, s32 extra, u8 channel, s32 request) {
    u8 *created;
    ProjectileDescriptor desc;
    ProjectileSetup setup;
    vertex direction;
    u8 haveDirection = 0;
    vertex hitNormal;
    u8 haveNormal = unitNormal && normal != NULL;
    void *testPoint;
    vertex *testDirection;

    if (haveNormal) {
        hitNormal = *normal;
    }
    setup.flags = (notify ? 1 : 0) | (callbackEnabled ? 2 : 0) |
                  (collide ? 4 : 0) | (ignore ? 8 : 0);
    setup.parameter = 0;
    setup.filter = filter;
    setup.callback = callback;
    setup.type = type;
    setup.flybyEnabled = (((u32)func_150ADA20() & 255) < chance) ? 1 : 0;
    setup.soundHandle = 0;
    setup.listenerIndex = 0;

    if (end && normal) {
        if (!haveNormal) {
            if (func_15145128(normal, &hitNormal, NULL, NULL)) {
                haveNormal = 1;
            } else {
                return NULL;
            }
        }
        testPoint = end;
        testDirection = &hitNormal;
    } else {
        if (axis) {
            if (func_15145128(axis, &direction, NULL, NULL)) {
                haveDirection = 1;
            } else {
                return NULL;
            }
        }
        testPoint = origin;
        testDirection = &direction;
    }
    setup.parameter = collide ? func_151D5B6C(testPoint, testDirection, owner, filter, 0) : -1;
    if (!func_151C4B0C(trace, &setup.trace, origin, haveDirection ? &direction : NULL,
                       &setup.remaining, range, options, end, haveNormal ? &hitNormal : NULL,
                       &setup, 3, radius, owner, filter, collide, ignore, setup.parameter, 0)) {
        return NULL;
    }

    setup.velocity.x = setup.trace.direction.x * speed;
    setup.velocity.y = setup.trace.direction.y * speed;
    setup.velocity.z = setup.trace.direction.z * speed;
    setup.current.x = 0.0f;
    setup.current.y = 0.0f;
    setup.current.z = 0.0f;
    setup.target.x = setup.trace.direction.x * length;
    setup.target.y = setup.trace.direction.y * length;
    setup.target.z = setup.trace.direction.z * length;
    setup.owner = (u8 *)owner;
    setup.ownerId = setup.owner ? setup.owner[0x3B] : 99;
    setup.speed = speed;

    desc.kind = 65;
    desc.mode = 4;
    desc.code = 0x4503;
    desc.lifetime = 300;
    desc.zero08 = 0;
    desc.zero0C = 0;
    desc.rgba[0] = 0;
    desc.rgba[1] = 0;
    desc.rgba[2] = 0;
    desc.rgba[3] = 255;
    desc.intensity = intensity;
    desc.alpha = 255;
    desc.width = width;
    desc.length = length;
    desc.position = *(vertex *)origin;
    desc.velocity.x = 0.0f;
    desc.velocity.y = 0.0f;
    desc.velocity.z = 0.0f;
    desc.acceleration.x = 0.0f;
    desc.acceleration.y = 0.0f;
    desc.acceleration.z = 0.0f;
    desc.flags = 0xC04C0008;
    desc.zero46 = 0;
    desc.zero47 = 0;
    desc.mask = mask;
    created = func_1513D2F0(&desc, (s32)D_800A4AA0, 22, 0, 0, 20, 0, 0, 0,
                            extra + sizeof(setup), channel, request);
    if (created) {
        u8 *motion = created + 0x110;
        u8 discard = 0;

        memcpy(motion, &setup, sizeof(setup));
        func_151C436C(created, (SmoothedPosition *)motion, (s32)ticks);
        if (!func_151C43E0(created, (ProjectileMotion151C43E0 *)motion, ticks)) {
            discard = 1;
        }
        /* Finish the position and timer updates even after a blocking hit. */
        func_151C4510(created, (ProjectileSetup *)motion, ticks);
        if (!func_151C455C(created, (Effect1EF500 *)motion, ticks)) {
            discard = 1;
        }
        if (discard) {
            func_1516972C((struct102 *)created);
            return NULL;
        }
    }
    return created;
}

typedef struct {
    u16 sound, lead;
} FlybySound;

extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
extern struct108 *D_800DBFF0;
extern s32 D_80082FA0;
extern FlybySound D_8008FBE8[];
s32 func_1000F3D0(u16);
u16 func_10010F30(s32, u16, u8, s16, u8);
void func_1000F85C(u16, s16, s32);
s32 func_1000A420(s32, s32, s32, f32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
f32 sqrtf(f32);

/* Projectile update callback (slot 22). Keep a playing flyby tied to the
 * first listener that was in range and ahead of the projectile. */
s32 func_151C2734(u8 *projectile) {
    s8 active = 1;
    ProjectileSetup *motion = (ProjectileSetup *)(projectile + 0x110);
    struct108 *listener;
    s32 sound;
    s32 i;
    FlybySound *sample;
    f32 dx, dy, dz, along;
    s32 pan, volume;

    func_151C436C(projectile, (SmoothedPosition *)motion, D_800BE9E4);
    if (!func_151C43E0(projectile, (ProjectileMotion151C43E0 *)motion, D_800BE9A4)) {
        active = 0;
    }
    func_151C4510(projectile, motion, D_800BE9A4);
    if (!func_151C455C(projectile, (Effect1EF500 *)motion, D_800BE9A4)) {
        active = 0;
    }

    if (motion->flybyEnabled && active == 1) {
        sound = 0;
        listener = NULL;
        if (!motion->soundHandle) {
            sample = &D_8008FBE8[func_150ADA20() & 7];
            for (i = 0; i <= D_80082FA0; i++) {
                listener = &D_800DBFF0[i];
                dx = listener->unk2F8 - *(f32 *)(projectile + 0x34);
                dy = listener->unk2FC - *(f32 *)(projectile + 0x38);
                dz = listener->unk300 - *(f32 *)(projectile + 0x3C);
                along = motion->trace.direction.x * dx + dy * motion->trace.direction.y + dz * motion->trace.direction.z;
                if (along < (u32)sample->lead * motion->speed && (sample->lead - 10) * motion->speed < along) {
                    /* Reuse the X delta for the full distance after projection. */
                    dx = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (dx != 0.0f && dx < motion->remaining * motion->speed) {
                        along /= dx;
                        if (along > 0.9f) {
                            sound = sample->sound;
                            motion->listenerIndex = i;
                            break;
                        }
                    }
                }
                listener = NULL;
            }
        } else if (func_1000F3D0(motion->soundHandle)) {
            listener = &D_800DBFF0[motion->listenerIndex];
        } else {
            motion->flybyEnabled = 0;
        }

        if (listener) {
            pan = 64;
            func_1000A420(*(f32 *)(projectile + 0x34) - listener->unk2F8,
                          *(f32 *)(projectile + 0x38) - listener->unk2FC,
                          *(f32 *)(projectile + 0x3C) - listener->unk300, listener->unk380,
                          *(f32 *)(projectile + 0x34) - listener->unk2F8,
                          *(f32 *)(projectile + 0x38) - listener->unk2FC,
                          *(f32 *)(projectile + 0x3C) - listener->unk300, 10000, 9999,
                          &pan, &volume, NULL);
            if (sound) {
                motion->soundHandle = func_10010F30(sound, 26000, pan & 127, 0, pan & 128);
            } else {
                func_1000F85C(motion->soundHandle, 4, pan & 127);
                func_1000F85C(motion->soundHandle, 256, pan & 128);
            }
        }
    }
    return active;
}

s32 func_151C2E4C(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (*(arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}

s32 func_151C2E94(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (arg0[4] == 0xFF) {
        return 0;
    }
    if (arg0[0x127] == 0xFF) {
        return 0;
    }
    return 1;
}

/* Forward the impact with the projectile's type, direction and owner fields. */
void func_151C2EF0(void *target, u8 *owner, u8 *projectile, f32 *point, f32 *normal, void *hit) {
    func_151D4DAC(target, (struct127 *)owner, (struct17 *)point, (struct17 *)normal, hit,
                  *(s32 *)(projectile + 0x1B4), (struct17 *)(projectile + 0x170), projectile[0xC], projectile[1]);
}

/* Shared particle ranges for the projectile expiration and impact callbacks. */
typedef struct {
    s32 baseCount;
    s32 countRange;
    struct17 position;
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

typedef struct {
    u32 flags00, field04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    struct17 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} ImpactParticle;

extern f32 D_800AAA44, D_800AAA48, D_800AAA4C, D_800AAA50;
f32 func_150ADA68(void);
void func_15152B38(CompositeEffectInput *, u8, s32);
void *func_15130280(ImpactParticle *, u8, void *, s32, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

extern f32 D_800AAA3C, D_800AAA40, D_800DCA24;
extern u8 D_800DCA20;
void *func_15102920(f32, u8, void *, struct17 *, s16, u8, u8, u32, u8, s32);

typedef struct {
    u8 pad00[0x30];
    struct17 point;
    u8 pad3C[0x30];
    u8 surface[0x1C];
    u32 tag;
} ExpiryTrace;

/* Expiration callback 0 always emits a surface effect. Scale the extra
 * particles by the current effect settings. */
void func_151C2F48(void *owner) {
    ExpiryTrace *trace = (ExpiryTrace *)((u8 *)owner + 0x110);
    Header header;
    Header2 coordinates;
    CompositeEffectInput packet;

    /* IDO draws the scale before the integer roll. Make that order explicit
     * on native builds, where the argument order can be reversed. */
#if defined(__sgi) && !defined(__GNUC__)
    func_15102920(func_150ADA68() * 30.0f + 8.0f, 255, trace->surface, &trace->point,
#else
    f32 scale = func_150ADA68();
    func_15102920(scale * 30.0f + 8.0f, 255, trace->surface, &trace->point,
#endif
                  (u32)func_150ADA20() % 46U + 25, 1, 1, trace->tag,
                  ((u8 *)owner)[0xC], ((u8 *)owner)[1]);
    if (func_150ADA68() < D_800AAA3C * D_800DCA24) {
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (u32)func_150ADA20() % 7U + 4;
        header.unk4 = 0;
        coordinates.unk0 = trace->point.unk0;
        coordinates.unk4 = trace->point.unk4;
        coordinates.unk8 = trace->point.unk8;
        func_151602C0(&header, &coordinates, (u32)func_150ADA20() % 9U + 12,
                      255, 255, 255, 255, 0, 0, ((u8 *)owner)[0xC], ((u8 *)owner)[1]);

        packet.baseCount = 5 >> D_800DCA20;
        packet.countRange = 4 >> D_800DCA20;
        packet.position = trace->point;
        packet.field14Base = 8.25f;
        packet.field18Range = D_800AAA40;
        packet.field1CBase = 0.0f;
        packet.field20Range = 0.0f;
        packet.radiusBase = 7.0f;
        packet.radiusRange = 16.0f;
        packet.firstBase = 0;
        packet.firstRange = 255;
        packet.secondBase = -61;
        packet.secondRange = 80;
        packet.headerByteBase = 3;
        packet.headerByteRange = 1;
        packet.headerShortBase = 12;
        packet.headerShortRange = 10;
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
        packet.field64 = 10;
        packet.field66 = 25;
        packet.field68 = 1;
        packet.field6A = 0;
        packet.field6C = 1.0f;
        packet.field70 = -1;
        packet.field71 = 0;
        ((s8 *)packet.privateTail72)[0] = -1;
        ((s8 *)packet.privateTail72)[1] = -1;
        func_15152B38(&packet, ((u8 *)owner)[0xC], ((u8 *)owner)[1]);
    }
}

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);

/* Face the projectile trail toward this view and fade its trailing edge.
 * Keep this definition after func_151C2F48 for the IDO register schedule. */
Vtx *func_151C2AD0(u8 *actor, s16 view) {
    vertex start, end, delta, midpoint, ray, side;
    f32 length, factor;
    Vtx *cursor, *first;
    f32 *eye;
    u8 fresh;
    ProjectileSetup *motion;

    func_151D5D60(actor + 0x100, view, 64, &cursor, &fresh);
    first = cursor;
    if (first) {
        if (fresh) {
            memcpy(((Vtx **)(actor + 0x100))[view], actor + 0xC0, 64);
            memcpy(((Vtx **)(actor + 0x100))[view] + 4, actor + 0xC0, 64);
        }
    } else {
        return NULL;
    }

    motion = (ProjectileSetup *)(actor + 0x110);
    eye = func_15144B34(view);
    start = *(vertex *)(actor + 0x34);
    end.x = *(f32 *)(actor + 0x34) - motion->current.x;
    end.y = *(f32 *)(actor + 0x38) - motion->current.y;
    end.z = *(f32 *)(actor + 0x3C) - motion->current.z;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;
    midpoint.x = delta.x * 0.5f + start.x;
    midpoint.y = delta.y * 0.5f + start.y;
    midpoint.z = delta.z * 0.5f + start.z;
    ray.x = midpoint.x - eye[0];
    ray.y = midpoint.y - eye[1];
    ray.z = midpoint.z - eye[2];
    side.x = delta.y * ray.z - ray.y * delta.z;
    side.y = delta.z * ray.x - ray.z * delta.x;
    side.z = delta.x * ray.y - ray.x * delta.y;
    length = side.x * side.x + side.y * side.y + side.z * side.z;
    if (length == 0.0f) {
        side.z = side.y = side.x = 0.0f;
    } else {
        factor = *(f32 *)(actor + 0x2C) / sqrtf(length);
        side.x *= factor;
        side.y *= factor;
        side.z *= factor;
    }

    cursor->v.ob[0] = (s32)(start.x - side.x);
    cursor->v.ob[1] = (s32)(start.y - side.y);
    cursor->v.ob[2] = (s32)(start.z - side.z);
    cursor->v.cn[3] = actor[0x5C];
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = (s32)(end.x - side.x);
    cursor->v.ob[1] = (s32)(end.y - side.y);
    cursor->v.ob[2] = (s32)(end.z - side.z);
    cursor->v.cn[3] = 0;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.cn[3] = 0;
    cursor->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.x + side.x);
    cursor->v.ob[1] = (s32)(end.y + side.y);
    cursor->v.ob[2] = (s32)(end.z + side.z);
    cursor++;
    cursor->v.ob[0] = (s32)(start.x + side.x);
    cursor->v.ob[1] = (s32)(start.y + side.y);
    cursor->v.ob[2] = (s32)(start.z + side.z);
    cursor->v.cn[3] = actor[0x5C];
    cursor->v.flag = 0;
    return first;
}

/* Emit the composite burst, a randomized particle and an integer-position effect. */
void func_151C329C(struct17 *point, u8 channel, s32 request) {
    CompositeEffectInput packet;
    ImpactParticle particle;
    Header header;
    Header2 coordinates;

    packet.baseCount = 5;
    packet.countRange = 7;
    packet.position = *point;
    packet.field14Base = D_800AAA44;
    packet.field18Range = D_800AAA48;
    packet.field1CBase = D_800AAA4C;
    packet.field20Range = D_800AAA50;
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
    func_15152B38(&packet, channel, request);

    particle.paletteIndex = 43;
    particle.code08 = 0x4403;
    particle.flags00 = 0x200005;
    particle.field04 = 0x20000;
    particle.lifetime = (u32)func_150ADA20() % 7U + 6;
    particle.zero0C = 0;
    particle.zero10 = 0;
    particle.rgba14[0] = 255;
    particle.rgba14[1] = 255;
    particle.rgba14[2] = 255;
    particle.rgba14[3] = 255;
    particle.rgba18[0] = 255;
    particle.rgba18[1] = 255;
    particle.rgba18[2] = 255;
    particle.rgba18[3] = 255;
    particle.value1C = 255;
    particle.extentX = particle.extentY = func_150ADA68() * 196.0f + 106.0f;
    particle.position = *point;
    particle.value1E = 3;
    particle.value20 = 85;
    particle.value22 = 1;
    particle.velocity.unk0 = 0.0f;
    particle.velocity.unk4 = 0.0f;
    particle.velocity.unk8 = 0.0f;
    particle.acceleration.unk0 = 0.0f;
    particle.acceleration.unk4 = 0.0f;
    particle.acceleration.unk8 = 0.0f;
    particle.parameter = 0.0f;
    particle.scale = 1.0f;
    /* IDO draws bit 6 first in this expression. Make that order explicit elsewhere. */
#if defined(__sgi) && !defined(__GNUC__)
    particle.flags58 = 1 | ((func_150ADA20() & 1) ? 0x40 : 0)
                         | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x200 | 0x4000 | 0x8000;
#else
    {
        u32 firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
        u32 secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
        particle.flags58 = 0xC201 | firstFlag | secondFlag;
    }
#endif
    particle.value60 = 6;
    particle.value61 = 6;
    particle.value62 = -1;
    particle.value63 = -1;
    particle.value64 = -1;
    particle.value65 = 4;
    func_15130280(&particle, 1, NULL, 0, channel, request);

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 7U + 6;
    header.unk4 = 0;
    coordinates.unk0 = point->unk0;
    coordinates.unk4 = point->unk4;
    coordinates.unk8 = point->unk8;
    func_151602C0(&header, &coordinates, (func_150ADA20() & 1) + 5,
                  255, 255, 255, 255, 0, 0, channel, request);
}


extern f32 D_800AAA54, D_800AAA58, D_800AAA5C, D_800AAA60;

/* Use the shorter particle lifetime and smaller extent for this burst. */
void func_151C36D8(struct17 *point, u8 channel, s32 request) {
    CompositeEffectInput packet;
    ImpactParticle particle;
    Header header;
    Header2 coordinates;

    packet.baseCount = 8;
    packet.countRange = 6;
    packet.position = *point;
    packet.field14Base = D_800AAA54;
    packet.field18Range = D_800AAA58;
    packet.field1CBase = D_800AAA5C;
    packet.field20Range = D_800AAA60;
    packet.radiusBase = 10.0f;
    packet.radiusRange = 8.0f;
    packet.firstBase = 0;
    packet.firstRange = 255;
    packet.secondBase = -64;
    packet.secondRange = 80;
    packet.headerByteBase = 3;
    packet.headerByteRange = 0;
    packet.headerShortBase = 15;
    packet.headerShortRange = 10;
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
    func_15152B38(&packet, channel, request);

    particle.paletteIndex = 43;
    particle.code08 = 0x4403;
    particle.flags00 = 0x200005;
    particle.field04 = 0x20000;
    particle.lifetime = (u32)func_150ADA20() % 5U + 4;
    particle.zero0C = 0;
    particle.zero10 = 0;
    particle.rgba14[0] = 255;
    particle.rgba14[1] = 255;
    particle.rgba14[2] = 255;
    particle.rgba14[3] = 255;
    particle.rgba18[0] = 255;
    particle.rgba18[1] = 255;
    particle.rgba18[2] = 255;
    particle.rgba18[3] = 255;
    particle.value1C = 255;
    particle.extentX = particle.extentY = func_150ADA68() * 60.0f + 80.0f;
    particle.position = *point;
    particle.value1E = 2;
    particle.value20 = 127;
    particle.value22 = 1;
    particle.velocity.unk0 = 0.0f;
    particle.velocity.unk4 = 0.0f;
    particle.velocity.unk8 = 0.0f;
    particle.acceleration.unk0 = 0.0f;
    particle.acceleration.unk4 = 0.0f;
    particle.acceleration.unk8 = 0.0f;
    particle.parameter = 0.0f;
    particle.scale = 1.0f;
    /* IDO draws bit 6 first in this expression. Make that order explicit elsewhere. */
#if defined(__sgi) && !defined(__GNUC__)
    particle.flags58 = 1 | ((func_150ADA20() & 1) ? 0x40 : 0)
                         | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x200 | 0x4000 | 0x8000;
#else
    {
        u32 firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
        u32 secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
        particle.flags58 = 0xC201 | firstFlag | secondFlag;
    }
#endif
    particle.value60 = 6;
    particle.value61 = 6;
    particle.value62 = -1;
    particle.value63 = -1;
    particle.value64 = -1;
    particle.value65 = 4;
    func_15130280(&particle, 1, NULL, 0, channel, request);

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 7U + 6;
    header.unk4 = 0;
    coordinates.unk0 = point->unk0;
    coordinates.unk4 = point->unk4;
    coordinates.unk8 = point->unk8;
    func_151602C0(&header, &coordinates, (func_150ADA20() & 1) + 5,
                  255, 255, 255, 255, 0, 0, channel, request);
}

typedef struct {
    u8 reserved00[0x30];
    struct17 position;
    u8 reserved3C[0x24];
    struct17 previous, normal;
    u8 reserved78[0x10];
    u32 material;
} ImpactSurface;

typedef struct {
    u8 reserved00, request, reserved02[10], channel, reserved0D[0x103];
    ImpactSurface surface;
} SurfaceEffectSource;

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 kind, mode;
    u32 zero08, zero0C;
    u8 intensity, alpha, r, g, b, opacity, zero16, layer;
    u32 texture, reserved1C;
    u8 mask, reserved21;
    s16 size, field24;
} SurfaceSprite;

typedef struct {
    u8 kind, mode;
    s16 code, lifetime, reserved06;
    u32 zero08, zero0C;
    u8 rgba[4];
    f32 width, height;
    struct17 position, delta;
    f32 field34, field38, field3C;
    u32 flags;
    u8 intensity, alpha, zero46, layer;
    u32 zero48;
    u8 mask, reserved4D[7];
    s16 field54, field56;
    u32 reserved58;
} SurfaceTrail;

typedef struct {
    s16 count, countRange;
    u8 kind, retained05;
    u16 field06;
    u32 header, field0C;
    s16 field10, field12;
    u32 field14, field18;
    u8 field1C, field1D, field1E, field1F;
    u8 field20, field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    struct17 position;
    s16 field44, field46, field48, field4A;
    f32 field4C, field50, field54, field58;
    u32 flags;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 retained65[3];
    f32 payloadValue;
} SurfaceEmission;

typedef struct { s32 kind[6]; } SurfaceKinds;
typedef struct { u8 rgb[6][3]; } SurfaceColors;
typedef struct { u8 rgb[2][3]; } ImpactColors;

extern s32 D_800BE9F0;
extern SurfaceKinds D_800AA9D0, D_800AA9E8;
extern SurfaceColors D_800AAA00, D_800AAA14;
extern ImpactColors D_800AAA28;
extern f32 D_800AAA64, D_800AAA68, D_800AAA6C, D_800AAA70, D_800AAA74, D_800AAA78;
struct210 *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void func_15153634(SurfaceEmission *, u8, u8, s32);

/* Choose the surface palette, then draw once for each independent effect. */
void func_151C3B0C(void *record, f32 spriteChance, f32 trailChance,
                   f32 emissionChance, f32 pointChance, u8 spriteMask, u8 emissionMask, u8 trailMask) {
    s32 material = ((SurfaceEffectSource *)record)->surface.material & 31;
    ImpactSurface *surface;
    s32 palette;

    if (D_800BE9F0 == 43 || D_800BE9F0 == 48) {
        switch (material) {
            case 1:
                palette = 3;
                break;
            case 0:
            case 5:
            default:
                palette = 4;
                break;
        }
    } else if (material == 11 && D_800BE9F0 == 4) {
        palette = 1;
    } else if ((material == 1 || material == 10) && D_800BE9F0 == 14) {
        palette = 2;
    } else if (D_800BE9F0 == 52) {
        palette = 3;
    } else if (D_800BE9F0 == 39) {
        palette = 5;
    } else {
        /* The independent point chance still applies on unlisted surfaces. */
        palette = 0;
        spriteChance = emissionChance = trailChance = 0.0f;
    }

    if (func_150ADA68() < spriteChance) {
        SurfaceSprite sprite;
        f32 size;
        SurfaceKinds sprites = D_800AA9D0;

        size = func_150ADA68() * 15.0f + 15.0f;
        sprite.kind = sprites.kind[palette];
        sprite.mode = 0;
        sprite.flags = (D_800BE616 ? 0x20000 : 0) | 0xBF01;
        sprite.lifetime = (u32)func_150ADA20() % 61 + 60;
        sprite.zero08 = 0;
        sprite.zero0C = 0;
        sprite.intensity = (u32)func_150ADA20() % 56 + 200;
        sprite.alpha = 255;
        sprite.r = 0;
        sprite.g = 0;
        sprite.b = 0;
        sprite.opacity = 255;
        sprite.texture = (((u8)(palette == 4) ? 72 : 59) << 16) + 2;
        sprite.zero16 = 0;
        sprite.layer = (u8)(palette == 4) ? 6 : 7;
        sprite.mask = spriteMask;
        sprite.size = 32;
        sprite.field24 = 7;
        surface = &((SurfaceEffectSource *)record)->surface;
        func_1513C650((s32)&sprite, 0, 0, (s32)&surface->normal,
                      surface->position.unk0, surface->position.unk4, surface->position.unk8,
                      size, size, func_150ADA20() & 255, 0, 0, 0, 0,
                      ((SurfaceEffectSource *)record)->channel, ((SurfaceEffectSource *)record)->request);
    }

    if (func_150ADA68() < trailChance) {
        SurfaceTrail trail;
        SurfaceKinds trails = D_800AA9E8;

        surface = &((SurfaceEffectSource *)record)->surface;
        trail.kind = trails.kind[palette];
        trail.mode = 0;
        trail.code = 0x3B03;
        trail.lifetime = (u32)func_150ADA20() % 6 + 13;
        trail.zero08 = 0;
        trail.zero0C = 0;
        trail.rgba[0] = 255;
        trail.rgba[1] = 255;
        trail.rgba[2] = 255;
        trail.rgba[3] = 255;
        trail.width = func_150ADA68() * 5.0f + 7.0f;
        trail.height = func_150ADA68() * 40.0f + 10.0f;
        trail.position = surface->position;
        trail.delta.unk0 = surface->position.unk0 - surface->previous.unk0;
        trail.delta.unk4 = surface->position.unk4 - surface->previous.unk4;
        trail.delta.unk8 = surface->position.unk8 - surface->previous.unk8;
        trail.field34 = D_800AAA64;
        trail.field38 = 1.0f;
        trail.field3C = D_800AAA68;
        trail.flags = (D_800BE616 ? 0x40000000 : 0) | 0x8DC0009;
        trail.intensity = (u32)func_150ADA20() % 76 + 180;
        trail.alpha = 255;
        trail.zero46 = 0;
        trail.layer = 7;
        trail.zero48 = 0;
        trail.mask = trailMask;
        trail.field54 = 8;
        trail.field56 = 31;
        func_1513D2F0(&trail, (s32)D_800A4AA0, 34, 0, 0, 28, 2, 0, 0, 0,
                      ((SurfaceEffectSource *)record)->channel, ((SurfaceEffectSource *)record)->request);
    }

    if (func_150ADA68() < emissionChance) {
        SurfaceEmission emission;
        SurfaceColors start = D_800AAA00;
        SurfaceColors end = D_800AAA14;

        emission.count = 5;
        emission.countRange = 15;
        emission.kind = 108;
        emission.field06 = 0x5103;
        emission.header = 0x200005;
        emission.field0C = 0;
        emission.field10 = 20;
        emission.field12 = 15;
        emission.field14 = 0;
        emission.field18 = 0;
        emission.field1F = 255;
        emission.field1C = start.rgb[palette][0];
        emission.field1D = start.rgb[palette][1];
        emission.field1E = start.rgb[palette][2];
        emission.field20 = end.rgb[palette][0];
        emission.field21 = end.rgb[palette][1];
        emission.field22 = end.rgb[palette][2];
        emission.field23 = 230;
        emission.field24 = 20;
        emission.field25 = 255;
        emission.field26 = 25;
        emission.field28 = 10;
        emission.field2A = 30;
        emission.field2C = D_800AAA6C;
        emission.field30 = 60.0f;
        emission.field34 = 65.0f;
        emission.position = ((SurfaceEffectSource *)record)->surface.position;
        emission.field44 = 0;
        emission.field46 = -40;
        emission.field48 = 255;
        emission.field4A = 40;
        emission.field4C = 9.0f;
        emission.field50 = 17.0f;
        emission.field54 = D_800AAA70;
        emission.field58 = D_800AAA74;
        emission.flags = (D_800BE616 ? 0x800000 : 0) | 0x40E07;
        emission.field60 = 16;
        emission.field61 = -1;
        emission.field62 = 8;
        emission.field63 = 6;
        emission.field64 = 1;
        emission.payloadValue = D_800AAA78;
        func_15153634(&emission, emissionMask, ((SurfaceEffectSource *)record)->channel,
                      ((SurfaceEffectSource *)record)->request);
    }

    if (func_150ADA68() < pointChance) {
        Header header;
        Header2 coordinates;
        ImpactColors colors = D_800AAA28;
        u8 color;

        surface = &((SurfaceEffectSource *)record)->surface;
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (u32)func_150ADA20() % 6 + 3;
        header.unk4 = 0;
        coordinates.unk0 = surface->position.unk0;
        coordinates.unk4 = surface->position.unk4;
        coordinates.unk8 = surface->position.unk8;
        color = func_150ADA20() & 1;
        func_151602C0(&header, &coordinates, (u32)func_150ADA20() % 6 + 10,
                      colors.rgb[color][0], colors.rgb[color][1], colors.rgb[color][2],
                      255, 0, 0,
                      ((SurfaceEffectSource *)record)->channel, ((SurfaceEffectSource *)record)->request);
    }
}

typedef struct {
    void *target;
    f32 distance;
    f32 point[3];
    u8 pad14[12];
    f32 normal[3];
    u8 pad2C[0x2D];
    u8 hit;
    u8 pad5A[10];
    /* Space up to the saved owner in this frame. No additional hit fields are assumed. */
    u8 reserved64[0x10];
} ProjectileTrace151C43E0;

void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);

/* Trace the remaining step and stop the projectile on a blocking impact. */
s32 func_151C43E0(u8 *projectile, ProjectileMotion151C43E0 *motion, f32 ticks) {
    u8 keepMoving = 1;
    u8 *owner = motion->owner;
    ProjectileTrace151C43E0 trace;
    f32 distance;

    if (motion->flags & 4) {
        if (motion->remaining < ticks) {
            distance = motion->speed * motion->remaining;
        } else {
            distance = motion->speed * ticks;
        }
        if (distance != 0.0f) {
            func_15081690(owner, *(f32 *)(projectile + 0x34), *(f32 *)(projectile + 0x38),
                          *(f32 *)(projectile + 0x3C), motion->direction[0], motion->direction[1],
                          motion->direction[2], &trace, distance, 1, 0, !(motion->flags & 8),
                          motion->filter, 0, motion->parameter);
            if (trace.hit < 2) {
                keepMoving = 1;
            } else {
                func_151C2EF0(trace.target, owner, projectile, trace.point, trace.normal, &trace);
                keepMoving = 0;
            }
        }
    }
    return keepMoving;
}

void func_151C4510(u8 *projectile, ProjectileSetup *motion, f32 elapsed) {
    f32 *position = (f32 *)(projectile + 0x34);

    position[0] = motion->velocity.x * elapsed + position[0];
    position[1] = motion->velocity.y * elapsed + position[1];
    position[2] = motion->velocity.z * elapsed + position[2];
}

extern void (*D_800E0940)(void *, s32);
extern u8 *D_800DBEF4;
extern void (*D_8008FBD0[])(void *);

/* Run the configured callbacks when the effect timer expires. */
s32 func_151C455C(void *owner, Effect1EF500 *effect, f32 elapsed) {
    s32 active = 1;

    effect->remaining -= elapsed;
    if (effect->remaining <= 0.0f) {
        if (D_800E0940 && (effect->flags & 1) && effect->linked) {
            D_800E0940(effect->position, (effect->linked - D_800DBEF4) / 0xA0);
        }
        if ((effect->flags & 2) && effect->callback != -1) {
            D_8008FBD0[effect->callback](owner);
        }
        active = 0;
    }
    return active;
}

extern s32 D_800BE9E4;
extern f32 D_800AAA80, D_800AAA84;
f32 func_150ADA68(void);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Emit a complete particle packet when the timer expires, then rearm it.
 * The legacy factory carries its payload size in a pointer-sized address word. */
void func_151C4644(struct260 *record) {
    struct260 *created;
    f32 packet[17];
    u8 *data = (u8 *)record + 0x28;
    u32 randomValue;

    *(u32 *)(data + 4) -= (u32)D_800BE9E4;
    if (*(s32 *)(data + 4) < 0) {
        packet[0] = *(f32 *)(data + 0x1C);
        packet[1] = *(f32 *)(data + 0x20);
        packet[2] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[3] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[4] = func_150ADA68() * D_800AAA80;
        packet[5] = func_150ADA68() * D_800AAA84;
        packet[6] = *(f32 *)(data + 0x28);
        packet[7] = *(f32 *)(data + 0x28);
        packet[8] = 0.0f;
        packet[9] = *(f32 *)(data + 0x14) +
                    *(f32 *)(data + 0x18) * func_150ADA68();
        packet[10] = 0.0f;
        packet[11] = (*(s16 **)data)[0];
        packet[12] = (*(s16 **)data)[1];
        packet[13] = (*(s16 **)data)[2];
        packet[14] = *(f32 *)(data + 0x2C);
        packet[15] = *(f32 *)(data + 0x30);
        packet[16] = *(f32 *)(data + 0x34);
        randomValue = (u32)func_150ADA20();
        created = func_15149130(
            (s16)((u32)*(s16 *)(data + 0x10) +
                  randomValue % (u32)(*(s16 *)(data + 0x12) + 1)),
            -1, 0x2B, -1, 1, 0, (struct37 *)sizeof(packet),
            ((u8 *)record)[0xC], ((u8 *)record)[1]);
        if (created != NULL) {
            memcpy((u8 *)created + 0x28, packet, sizeof(packet));
        }
        randomValue = (u32)func_150ADA20();
        *(u32 *)(data + 4) = *(u32 *)(data + 8) +
                            randomValue % (*(u32 *)(data + 0xC) + 1U);
    }
}

extern f32 D_800BE9A4;
f32 sinf(f32);
void func_151436B4(f32, f32, f32, vertex *);
f32 func_15144B68(f32);

/* Accumulate emissions and advance the two sine phases for each particle. */
void func_151C4820(struct260 *record) {
    f32 *data = (f32 *)((u8 *)record + 0x28);
    f32 reciprocal;
    f32 age;
    f32 ageStep;
    f32 phase0;
    f32 phase1;
    f32 delta0;
    f32 delta1;
    f32 phaseStep0;
    f32 phaseStep1;
    vertex point;
    f32 sine1;
    f32 angle0;
    f32 angle1;
    f32 random0;
    f32 random1;
    u32 randomValue;

    data[10] += data[9] * D_800BE9A4;
    if (data[10] > 1.0f) {
        reciprocal = 1.0f / data[10];
        age = data[8] + D_800BE9A4;
        ageStep = age * reciprocal;
        delta0 = data[6] * D_800BE9A4;
        delta1 = data[7] * D_800BE9A4;
        phase0 = data[4];
        phase1 = data[5];
        phaseStep0 = delta0 * reciprocal;
        phaseStep1 = delta1 * reciprocal;
        do {
            f32 sine0 = sinf(phase0);
            sine1 = sinf(phase1);
            angle0 = sine0 * data[2] + data[0];
            angle1 = sine1 * data[3] + data[1];
            func_151436B4(angle0, angle1, 5.0f, &point);
            random0 = func_150ADA68();
            random1 = func_150ADA68();
            randomValue = (u32)func_150ADA20();
            func_151C229C(data + 11, &point, NULL, NULL, 0, NULL,
                data[14], data[15], random0 * 40.0f + 55.0f,
                random1 * 300.0f + 250.0f, data[16],
                randomValue % 56U + 200U, 0, 0, 0, 0, 0, 0, 0,
                -1, 0, age, 255, -1, 0,
                ((u8 *)record)[0xC], ((u8 *)record)[1]);
            phase0 += phaseStep0;
            phase1 += phaseStep1;
            age -= ageStep;
            data[10] -= 1.0f;
        } while (data[10] > 1.0f);
        data[4] = func_15144B68(phase0);
        data[5] = func_15144B68(phase1);
        data[8] = age;
    }
}

typedef struct {
    u8 reserved[0x90];
    void *target;
    u8 index;
} EffectLink;
typedef struct {
    void *first, *second;
    u8 firstIndex, secondIndex;
} EffectLinkSwap;

/* Follow the opposite endpoint and copy its corresponding index. */
void func_151C4AB0(void *actor, s32 eventAddress, u8 command) {
    EffectLinkSwap *event = (EffectLinkSwap *)eventAddress;
    EffectLink *link = (EffectLink *)((u8 *)actor + 0x110);

    if (command == 0x2D) {
        if (link->target == event->first) {
            link->target = event->second;
            link->index = event->secondIndex;
        } else if (link->target == event->second) {
            link->target = event->first;
            link->index = event->firstIndex;
        }
    }
}

s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, void *, f32 *, f32 *, f32 *, f32 *, s32 *, u32 *, f32);

/* Reuse a prepared trace or cast a new one. A miss clears the caller's
 * mask and preserves the fallback lifetime when a direction is available. */
s32 func_151C4B0C(void *prepared, ProjectilePath *path, vertex *origin, vertex *axis, f32 *remaining, f32 scale,
                  u8 trace, vertex *end, vertex *normal, void *flags, u8 mask, f32 fallback,
                  s32 owner, s8 filter, u8 collide, u8 ignore, s32 parameter, u8 refresh) {
    ProjectilePath updated;
    u8 hit;
    s32 index;
    f32 distance;
    ProjectilePath saved;

    if (prepared) {
        *path = *(ProjectilePath *)prepared;
        if (origin->x != path->origin.x || origin->y != path->origin.y || origin->z != path->origin.z) {
            path->direction.x = path->point.x - origin->x;
            path->direction.y = path->point.y - origin->y;
            path->direction.z = path->point.z - origin->z;
            path->origin = *origin;
            if (!func_15145128(&path->direction, &path->direction, &path->distance, NULL)) {
                return 0;
            }
        }
        if (refresh && (path->hit == 2 || path->hit == 3)) {
            func_15081690((u8 *)owner, path->origin.x, path->origin.y, path->origin.z,
                          path->direction.x, path->direction.y, path->direction.z,
                          &updated, 0.0f, 0, 1, 1, -1, 0, parameter);
            if (updated.hit) {
                *path = updated;
            }
        }
        *remaining = path->distance * scale;
    } else if (trace) {
        index = -1;
        if (end && normal) {
            path->origin = *end;
            path->direction = *normal;
        } else {
            path->origin = *origin;
            path->direction = *axis;
        }
        func_15081690((u8 *)owner, path->origin.x, path->origin.y, path->origin.z,
                      path->direction.x, path->direction.y, path->direction.z,
                      path, 0.0f, 0, collide ? 0 : 1, (ignore && collide) ? 0 : 1, filter, 0, parameter);
        if (!path->linked) {
            index = -1;
        } else {
            index = (path->linked - D_800DBEF4) / 0xA0;
        }
        if (!path->hit) {
            hit = 0;
        } else if (path->hit == 1) {
            hit = 1;
        } else if (end && normal) {
            /* Retail snapshots the first hit before the second cast. */
            saved = *path;
            (void)saved;
            path->origin = *origin;
            path->direction.x = path->point.x - origin->x;
            path->direction.y = path->point.y - origin->y;
            path->direction.z = path->point.z - origin->z;
            if (!func_15145128(&path->direction, &path->direction, &path->distance, NULL)) {
                return 0;
            }
            distance = path->distance;
            hit = func_150AC9C0(path->point.x, path->point.y, path->point.z,
                                path->direction.x, path->direction.y, path->direction.z, NULL,
                                path->surface, &path->point.x, &path->point.y, &path->point.z,
                                &path->distance, &index, &path->type, 0.0f);
            if (hit) {
                path->distance += distance;
                path->origin = *origin;
            }
        } else {
            hit = func_150AC9C0(origin->x, origin->y, origin->z,
                                path->direction.x, path->direction.y, path->direction.z, NULL,
                                path->surface, &path->point.x, &path->point.y, &path->point.z,
                                &path->distance, &index, &path->type, 0.0f);
        }
        if (hit) {
            /* Keep the original distance for timing even if rebasing changes it. */
            *remaining = path->distance * scale;
            if (origin->x != path->origin.x || origin->y != path->origin.y || origin->z != path->origin.z) {
                path->direction.x = path->point.x - origin->x;
                path->direction.y = path->point.y - origin->y;
                path->direction.z = path->point.z - origin->z;
                path->origin = *origin;
                if (!func_15145128(&path->direction, &path->direction, &path->distance, NULL)) {
                    return 0;
                }
            }
            func_151C2050((struct127 *)owner, (struct17 *)&path->point, (struct17 *)&path->direction,
                          path->type, path->distance);
            path->linked = index == -1 ? NULL : D_800DBEF4 + index * 0xA0;
        } else {
            *(u8 *)flags &= ~mask;
            *remaining = fallback;
            if (!axis && !normal) {
                return 0;
            }
        }
    } else {
        *(u8 *)flags &= ~mask;
        *remaining = fallback;
        path->origin = *origin;
        if (axis) {
            path->direction = *axis;
        } else if (normal) {
            path->direction = *normal;
        } else {
            return 0;
        }
    }
    return 1;
}
