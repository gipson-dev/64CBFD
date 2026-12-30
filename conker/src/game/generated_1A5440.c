#include <ultra64.h>

/* Recovered effects and remaining placeholders for asm/1A5440.s. */

typedef struct CleanupNode {
    u8 pad0[8];
    struct CleanupNode *next;
    u8 padC[8];
    u8 *owner;
} CleanupNode;

typedef struct {
    u8 retained00[0x18];
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} DistanceRecord15178C9C;

typedef struct {
    u8 retained00[0x14];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 retained20[0x30C];
} DistanceActor15178C9C;

extern u8 *D_800DCF38;
extern CleanupNode *D_800DCF3C;
extern DistanceActor15178C9C D_800CC2D0[];
f32 sqrtf(f32 value);
extern Gfx *func_15168118(Gfx *output, void *record, s16 view);
void func_100111C8(u16 arg0);
void func_1516972C(u8 *arg0);
void func_15169824(u8 *arg0);

typedef struct {
    u8 pad0[16];
    u32 packedXY, packedZ;
    s32 x, y, z;
    u8 pad24[10];
    s16 tick, age, limit;
    u8 variant, count, visibility, flags;
} BurstParent15177F90;

typedef struct {
    u32 resource;
    BurstParent15177F90 *parent;
    s32 steering;
    s16 animationFlags, unk0E, x, y, z, dx, dz, heading;
    u8 retained1C[3];
    u8 type;
    s16 vertical, lift, width, height, alpha;
    u8 mode, life, red, green, blue, opacity;
    u8 retained30[4];
    s16 flip;
    u8 retained36[2];
} BurstPayload15177F90;

extern u32 D_8008CA64;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_150ADA20(void);
f32 func_15048A40(u8);
f32 func_150489B0(u8);

/* Create the burst parent even when count is zero. The child template is
 * partially initialized in retail. Preserve its untouched ranges and stop
 * on the first allocation failure without removing earlier children. */
void func_15177F90(u8 count, void *source, u8 variant, s32 x, s32 y, s32 z,
                   s32 unused, s32 alpha, s32 channel, s32 flags, s32 small) {
    BurstPayload15177F90 payload;
    BurstParent15177F90 *parent;
    s32 i;
    s32 angle;
    f32 xFactor, zFactor, radius;
    s32 px, py, pz;
    s8 *child;
    s32 originY;
    s32 framePad; /* Keep the copied payload at sp + 0xB8. */

    parent = func_15167A68(0x3A, 0, 0x38, 0, (u8)channel, 1);
    if (parent == NULL) return;
    small = small == 0 ? 280 : 140;
    if (source != NULL) {
        parent->packedXY = (u32)source;
        parent->packedZ = 0x80000000;
    } else {
        parent->packedXY = ((u32)x << 16) | (y & 0xFFFF);
        parent->packedZ = (u32)z << 16;
    }
    originY = y;
    parent->x = x;
    parent->y = y;
    parent->z = z;
    parent->age = 0;
    parent->limit = 800;
    parent->count = count;
    parent->variant = variant;
    parent->flags = flags;
    parent->tick = 0;
    payload.resource = D_8008CA64;
    payload.parent = parent;
    payload.dx = 0;
    payload.dz = 0;
    payload.heading = 0;
    payload.type = 6;
    payload.vertical = 0;
    payload.lift = 0;
    payload.width = small;
    payload.height = small;
    payload.alpha = alpha;
    payload.mode = 0;
    payload.red = 255;
    payload.green = 255;
    payload.blue = 255;
    payload.opacity = 255;
    payload.flip = 0;
    i = 0;
    if (i < count) {
        do {
            angle = func_150ADA20() & 0xFF;
            xFactor = func_15048A40(angle);
            zFactor = func_150489B0(angle);
            radius = ((u32)func_150ADA20() & 0xFFFF) * 50.0f * (1.0f / 65536.0f);
            px = x + radius * xFactor;
            pz = z + radius * zFactor;
            py = ((u32)func_150ADA20() & 255) + originY - 78;
            payload.life = (func_150ADA20() & 7) + 7;
            payload.animationFlags = 0;
            payload.unk0E = 0;
            payload.x = px;
            payload.y = py;
            payload.z = pz;
            child = func_15167A68(0x3B, 0, 0x4C, 0, (u8)channel, 1);
            if (child == NULL) return;
            bcopy(&payload, child + 0x10, sizeof(payload));
            child[0x48] = -1;
            i++;
        } while (i != count);
    }
}

typedef struct {
    f32 x, y, z;
} BurstVector15178268;

typedef struct {
    u8 header[0x10];
    BurstPayload15177F90 payload;
} BurstChild15178268;

extern u8 *D_800DBFF0;
extern f32 D_800A71E0;
extern u32 D_8008CA4C[];
s32 func_150490A8(BurstVector15178268 *);

/* Turn toward the parent and select the sprite from camera-relative motion. */
void func_15178268(BurstChild15178268 *child) {
    s32 frame, turn, magnitude, dx, dz;
    s32 heading, target, delay;
    f32 originZ, rx;
    /* Preserve the retail stack round trip before the radius check. */
    volatile f32 x, y, z;
    s32 lift;
    BurstVector15178268 offset;
    f32 distance, rz, sine, cosine, speed;
    u8 camera;
    u8 *view;
    BurstParent15177F90 *parent;
    s32 fast;
    f32 originX;

    parent = child->payload.parent;
    heading = child->payload.heading;
    x = originX = parent->x;
    y = parent->y;
    z = originZ = parent->z;
    if (parent->limit > 800) {
        fast = 1;
    } else {
        fast = 0;
    }
    y += parent->age;
    rx = x - originX;
    rz = z - originZ;
    distance = sqrtf(rx * rx + rz * rz);
    if (distance > 100.0f) {
        distance = 100.0f / distance;
        x = rx * distance + originX;
        z = rz * distance + originZ;
    }
    /* The heading helper reads only the horizontal components. */
    offset.x = x - child->payload.x;
    offset.z = z - child->payload.z;
    /* The low nibble counts down until the next heading change. */
    delay = child->payload.steering & 15;
    if (delay == 0) {
        target = func_150490A8(&offset);
        target += (func_150ADA20() & 31) - 15;
        if (!fast) {
            delay = 10;
        } else {
            delay = 2;
        }
    } else {
        delay--;
        target = (child->payload.steering >> 4) & 255;
    }
    child->payload.steering = ((target & 255) << 4) | delay;
    magnitude = child->payload.life;
    if (fast) {
        magnitude *= 2;
    }
    turn = heading < target ? magnitude : -magnitude;
    magnitude = target - heading;
    if ((magnitude < 0 ? -magnitude : magnitude) >= 128) {
        turn = -turn;
    }
    heading += turn;
    if (heading < 0) {
        heading += 256;
    } else if (heading >= 256) {
        heading -= 256;
    }
    speed = parent->limit;
    dx = func_15048A40(heading) * speed;
    dz = -func_150489B0(heading) * speed;
    child->payload.dx = dx;
    child->payload.dz = dz;
    child->payload.heading = heading;
    lift = (func_150ADA20() & 127) + 100;
    if ((f32)((u32)func_150ADA20() & 63) + (y + 50.0f) < child->payload.y) {
        child->payload.lift = -lift;
    } else {
        child->payload.lift = lift;
    }
    if (child->payload.vertical > 1024) {
        child->payload.vertical = 1024;
    } else if (child->payload.vertical < -1024) {
        child->payload.vertical = -1024;
    }
    view = D_800DBFF0;
    camera = (u32)(*(f32 *)(view + 0x380) * D_800A71E0);
    sine = func_15048A40(camera);
    cosine = func_150489B0(camera);
    frame = child->payload.dx * cosine - child->payload.dz * sine;
    if (frame >= 0) {
        child->payload.flip = 0;
    } else {
        child->payload.flip = 4;
        frame = -frame;
    }
    if (frame > 512) {
        frame = 6;
    } else if (frame > 256) {
        frame = 7;
    } else {
        frame = child->payload.dx * sine + child->payload.dz * cosine;
        if (frame >= 0) {
            frame = 8;
        } else {
            frame = 9;
        }
    }
    child->payload.resource = D_8008CA4C[frame];
    child->payload.animationFlags ^= 0x100;
}

s32 func_15178750(u8 *cursor, u8 *state, s16 view) {
    u8 *visibilityOwner = *(u8 **)(state + 0x14);

    if (visibilityOwner[0x36] & (1 << view)) {
        return (s32)func_15168118((Gfx *)cursor, state, view);
    }
    return (s32)cursor;
}

void func_151787A4(void) {
}

extern s32 D_80082FA0, D_800BE9E4;
extern u8 *D_800BE628;
extern f32 D_800D9C10[][4][4];
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1000F91C(u16, u16, s16, u8, s32, s16, s16, s16, s16, s16);
typedef struct {
    u8 pad[16];
    union { f32 *point; struct { s16 x, y; } fixed; } target;
    s16 targetZ, pad16;
    s32 x, y, z, pad24;
    s16 oldX, oldY, oldZ;
    u16 sound;
    s16 lift, size, pad34;
    u8 mask, audio;
} Tracker151787AC;

/* Follow the fixed or live target, then update visibility, sound and size.
 * A live target may move during the callbacks, so sample it again for sizing. */
void func_151787AC(Tracker151787AC *t) {
    f32 tx, ty, tz;
    f32 dx, dy, dz;
    f32 length;
    s32 x, y, z;
    s32 sx, sy, sz;
    s32 dist;
    s32 i, mask;
    s32 pad[7];
    f32 origin[3]; /* Z, Y, X in ascending stack order. */

    /* IDO reuses the X and Y integer temporaries in reverse order when
     * sampling the target below. Keep full precision until the old-position stores. */
    y = t->x;
    x = t->y;
    z = t->z;
    t->oldX = y;
    t->oldY = x;
    t->oldZ = z;
    /* Repeat the sentinel test after callbacks because the target may change. */
    if ((t->targetZ == -32768) != 0) {
        f32 *point = t->target.point;
        tx = point[0];
        ty = point[1];
        tz = point[2];
    } else {
        tx = t->target.fixed.x;
        ty = t->target.fixed.y;
        tz = t->targetZ;
    }
    origin[2] = y;
    dx = tx - origin[2];
    origin[1] = x;
    dy = ty - origin[1];
    origin[0] = z;
    dz = tz - origin[0];
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    if (length > 1.0f) {
        length = 16.0f / length;
        t->x = origin[2] + dx * length;
        t->y = origin[1] + dy * length;
        t->z = origin[0] + dz * length;
    }
    mask = 0;
    /* The explicit visibility loop test preserves IDO temporary register allocation. */
    for (i = 0; (i <= D_80082FA0) != 0; i++) {
        if (func_150A6360(D_800BE628 + i * 0x180, D_800D9C10[i],
                         t->x, t->y, t->z, 100.0f, 100.0f, 2500.0f)) {
            mask |= 1 << i;
        }
    }
    t->mask = mask;
    if (t->audio) {
        if (!t->sound) {
            t->sound = func_10010F88(0x4A2, 10000, 0, 0, 0, t->x, t->y, t->z, 100, 800);
        } else {
            func_1000F91C(t->sound, 10000, 0, 0, 0, t->x, t->y, t->z, 100, 800);
        }
    }
    if ((t->targetZ == -32768) != 0) {
        f32 *point = t->target.point;
        x = point[0];
        y = point[1];
        z = point[2];
    } else {
        x = t->target.fixed.x;
        y = t->target.fixed.y;
        z = t->targetZ;
    }
    y += t->lift;
    sx = x - t->x;
    sy = y - t->y;
    sz = z - t->z;
    dist = (s32)((u32)sx * sx + (u32)sy * sy + (u32)sz * sz);
    if (dist > 10000) {
        if (t->size != 1600) {
            t->size += D_800BE9E4 + 40;
            if (t->size > 1600) t->size = 1600;
        }
    } else if (t->size != 800) {
        t->size -= D_800BE9E4 + 40;
        if (t->size < 800) t->size = 800;
    }
}

s32 func_15178B98(u8 arg0) {
    u8 *node = D_800DCF38;

    while (node != NULL) {
        if (node[0x34] == arg0) {
            return (s32) node;
        }

        node = *(u8 **) (node + 8);
    }

    return 0;
}

void func_15178BE4(u8 arg0, f32 *arg1, s16 arg2) {
    u8 *node = (u8 *) func_15178B98(arg0);

    if (node != NULL) {
        *(f32 **)(node + 0x10) = arg1;
        *(u32 *)(node + 0x14) = 0x80000000;
        *(s16 *)(node + 0x30) = arg2;
    }
}

void func_15178C34(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    u8 *node = (u8 *)func_15178B98(arg0);

    if (node != NULL) {
        *(u32 *)(node + 0x10) = (arg1 << 16) | (arg2 & 0xFFFF);
        *(u32 *)(node + 0x14) = arg3 << 16;
        *(s16 *)(node + 0x30) = (s16)arg4;
    }
}

/* Return the integer distance from a selected record to an actor position. */
s32 func_15178C9C(u8 recordId, s32 actorIndex) {
    DistanceRecord15178C9C *record;
    u32 deltaX;
    u32 deltaY;
    u32 deltaZ;

    record = (DistanceRecord15178C9C *)func_15178B98(recordId);
    if (record != NULL) {
        deltaX = (u32)(s32)(D_800CC2D0[actorIndex].positionX - (f32)record->positionX);
        deltaY = (u32)(s32)(D_800CC2D0[actorIndex].positionY - (f32)record->positionY);
        deltaZ = (u32)(s32)(D_800CC2D0[actorIndex].positionZ - (f32)record->positionZ);

        /* Square and add modulo 2^32, then interpret the sum as signed. */
        deltaX *= deltaX;
        deltaY *= deltaY;
        deltaZ *= deltaZ;
        return (s32)sqrtf((f32)(s32)(deltaX + deltaY + deltaZ));
    }
    return 1;
}

void func_15178DA4(u8 *arg0) {
    CleanupNode *next;
    CleanupNode *node = D_800DCF3C;

    func_100111C8(*(u16 *)(arg0 + 0x2E));

    while (node != NULL) {
        next = node->next;

        if (node->owner == arg0) {
            func_1516972C((u8 *)node);
        }

        node = next;
    }

    func_15169824(arg0);
}

void func_15178E14(u8 arg0) {
    func_15178DA4(func_15178B98(arg0));
}
