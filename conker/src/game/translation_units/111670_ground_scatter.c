#include <ultra64.h>
extern s16 D_800D99F0[3];
extern const f32 D_800A1060;
extern u8 *D_800DBE3C;
extern s32 D_800DBE4C;
extern u32 *D_800DBE5C;
s32 func_150ADA20(void);
s32 func_1510F8D8(s32, s32, s32, u32 *);
u32 func_1510F8CC(u32);
void func_150E4550(f32, f32, f32, s32, u32, u8 *, s32);

/* Try terrain points around the captured center and submit classified effects. */
void func_150E42F8(s32 attempts) {
    s32 x;
    s32 y;
    s32 z;
    s32 centerX;
    u32 kind;
    s32 centerZ;
    s32 iteration;
    s32 index;
    f32 noHeight;
    u32 triangleAddress;

    centerX = D_800D99F0[0];
    centerZ = D_800D99F0[2];
    triangleAddress = 0;
    iteration = 0;
    if (attempts > 0) {
        /* Keep the sentinel load and loop header together for IDO scheduling. */
        noHeight = D_800A1060; do {
            x = func_150ADA20() % 500 + centerX;
            z = func_150ADA20() % 500 + centerZ;
            y = func_1510F8D8(x, 10000, z, &triangleAddress);
            if ((f32)y != noHeight && triangleAddress != 0) {
                index = (s32)((u32)triangleAddress - (u32)D_800DBE3C) / 12;
                if (index >= 0 && index < D_800DBE4C) {
                    kind = func_1510F8CC(D_800DBE5C[index]);
                    if (kind != 0) {
                        func_150E4550((f32)x, (f32)y, (f32)z, 0, kind, (u8 *)triangleAddress, 255);
                    }
                }
            }
            iteration++;
        } while (iteration != attempts);
    }
}

typedef struct {
    s32 fixedHeight;
    u32 *offsets;
    u8 *vertices;
    s32 reserved;
} GroundHit111670;

typedef struct {
    s16 x, y, z;
    u8 attributes[10];
} GroundVertex111670;

extern s32 D_800DBEF0;
extern u8 *D_800DBEF4;
extern u8 D_800BE9C0;
extern GroundHit111670 D_800D3300[];
extern const f32 D_800A1128;
void func_1510F800(s32);
void func_150A44F0(s32, s16 *, s32);
s32 func_151EF610(void);
s32 func_150A43E0(s32, s32, s32, s16 *);
void func_1511490C(f32 matrix[4][4], u8 *);
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Script command 9 samples up to five positions. Stop at the first occupied
 * position. Strict comparison keeps the last listed triangle on a tie. */
void func_150E4928(u8 *record) {
    s16 slot;
    s32 index;
    /* Retain the guest's initial clear and the three loop-exit spills. */
    volatile s32 reserved;
    s32 attempts;
    GroundVertex111670 *points[3];
    u32 *volatile selected;
    volatile s32 selectedX;
    f32 height;
    volatile s32 selectedZ;
    s32 x, z;
    s32 best;
    volatile u32 surface;
    s32 count;
    GroundVertex111670 transformed[3];
    f32 tx, ty, tz;
    f32 matrix[4][4];
    u32 *triangle;

    height = D_800A1128;
    index = (s32)((u32)record - (u32)D_800DBEF4) / 0xA0;
    attempts = 5;
    if (index < D_800DBEF0 && index >= 0) {
        slot = index;
        reserved = 0;
        func_1510F800(2);
        func_150A44F0(1, &slot, 0);
#ifdef __GNUC__
        /* Native builds have no incoming guest stack slot. */
        triangle = NULL;
#else
        /* Retail reads the previous stack word before the first query. */
        triangle = selected;
#endif
        do {
            x = *(s16 *)(record + 0x10);
            z = *(s16 *)(record + 0x14);
            if (*(u16 *)(record + 0x50)) {
                x = x + (func_151EF610() % *(u16 *)(record + 0x50)) * 2 - *(u16 *)(record + 0x50);
                z = z + (func_151EF610() % *(u16 *)(record + 0x50)) * 2 - *(u16 *)(record + 0x50);
            }
            count = func_150A43E0(x, z, 1, &slot);
            if (count) {
                best = -0x800000;
                while (count--) {
                    if (best < D_800D3300[count].fixedHeight) {
                        best = D_800D3300[count].fixedHeight;
                        triangle = D_800D3300[count].offsets;
                        height = best * (1.0f / 256.0f);
                    }
                }
                attempts = 0;
                count = 1;
            } else {
                attempts--;
            }
        } while (attempts);

        selected = triangle;
        selectedX = x;
        selectedZ = z;
        if (count) {
#ifdef __GNUC__
            /* A minimum-only list leaves the guest pointer indeterminate.
             * Never derive a native table index from a missing triangle. */
            if (!triangle && *(u32 **)(record + 0x44)) {
                return;
            }
#endif
            if (*(u32 **)(record + 0x44)) {
                index = (s32)((u32)triangle - (u32)D_800DBE3C);
                surface = (*(u32 **)(record + 0x44))[index / 12 - *(u16 *)(record + 0x58)];
            } else {
                surface = *(u32 *)(record + 0x40);
            }
            func_1511490C(matrix, record);
            if (triangle) {
                /* Resolve byte offsets against the active vertex buffer. */
                index = triangle[0];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[0] = (GroundVertex111670 *)index;
                index = triangle[1];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[1] = (GroundVertex111670 *)index;
                index = triangle[2];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[2] = (GroundVertex111670 *)index;

                /* Only XYZ is written in each 16-byte vertex. */
                for (index = 0; index < 3; index++) {
                    func_150A7960(matrix, points[index]->x, points[index]->y, points[index]->z, &tx, &ty, &tz);
                    transformed[index].x = tx;
                    transformed[index].y = ty;
                    transformed[index].z = tz;
                    points[index] = &transformed[index];
                }
                triangle = (u32 *)points;
            }
            func_150E4550(x, height, z, 1, func_1510F8CC(surface), (u8 *)triangle, 0);
        }
    }
}

typedef struct {
    u16 sprite;
    u16 image;
    u8 chance;
    u8 secondary;
    u8 minimum;
    u8 range;
} GroundStyle111670;

typedef struct {
    Vtx vertices[8];
    u32 value80;
    u16 width, height;
    u32 value88;
    s16 x, y, z;
    s16 lifetime, remaining;
    s16 initialHeight;
    u16 flags;
    u8 pad9A[6];
    u8 textureIndex, mode, tag, padA3;
    u8 alpha;
    u8 padA5[3];
} GroundSprite111670;

extern GroundStyle111670 D_800A1070[];
extern f32 D_800A111C[];
extern u16 D_800A1110[][2];
extern u8 D_800D9963[][28];
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);
void func_15171F04(f32, f32, f32, void *, s16, u16, u8, s32, s32, s32, s32, u8, s32);
void func_150E4E04(f32, f32, f32, s32, s32, u8 *, s32);
void func_151C329C(f32 *, s32, s32);
void func_1516865C(void *, u8, u8, u8, u8);
void *func_15168800(void *, u8, s32);

/* Emit the surface's quad, optional secondary effect and one-frame sprite. */
void func_150E4550(f32 x, f32 y, f32 z, s32 mode, u32 kind, u8 *triangle, s32 slot) {
    s32 scale;
    s32 lifetime;
    s32 flag;
    GroundSprite111670 sprite;
    f32 position[3];
    GroundStyle111670 *style;

    lifetime = 120;
    flag = 0;
    /* Forward the high bit only to the secondary effect. */
    if (kind & 0x8000) {
        kind ^= 0x8000;
        flag = 0x8000;
    }
    style = &D_800A1070[kind];
    if (style->image) {
        scale = func_151EF610() % style->range + style->minimum + 1;
        if (mode != 1) {
            lifetime = 30;
        }
        scale = (s32)(D_800A111C[mode] * scale);
        /* Image 19 always uses the fixed quad, even with a triangle. */
        if (style->image == 19) {
            func_15171D4C(x, y, z, 30, 0, 19, 0.0f, 0, scale, 15, 85, 0, 255, 0);
        } else if (triangle) {
            func_15171F04(x, y, z, triangle, lifetime, 0xB5AD, style->image, scale, 0, 0, 0, 255, 0);
        } else {
            func_15171D4C(x, y, z, lifetime, 0xB5AD, style->image, 0.0f, 0, scale, 0, 0, 0, 255, 0);
        }
    }
    if (style->secondary) {
        func_150E4E04(x, y, z, style->secondary | flag, mode, triangle, slot);
    }
    /* Slot 255 suppresses the per-slot byte update on either outcome. */
    if (mode && func_151EF610() % 100 < style->chance) {
        position[0] = x;
        position[1] = y + 20.0f;
        position[2] = z;
        func_151C329C(position, 255, 1);
        if (slot != 255) {
            D_800D9963[slot][0] = 100;
        }
    } else if (slot != 255) {
        D_800D9963[slot][0] = 0;
    }
    if (style->sprite) {
        bzero(&sprite, sizeof(sprite));
        sprite.x = x;
        sprite.y = y;
        sprite.z = z;
        sprite.tag = 13;
        sprite.textureIndex = style->sprite;
        sprite.width = D_800A1110[mode][0];
        sprite.height = D_800A1110[mode][1];
        sprite.flags = 0x2A00;
        sprite.lifetime = 1;
        sprite.remaining = 1;
        sprite.alpha = 255;
        func_1516865C(&sprite, 180, 180, 180, 255);
        func_15168800(&sprite, 255, 0);
    }
}

/* Secondary ground particles use the compact sprite payload without its header. */
#include <math.h>
extern f32 fabsf(f32);
#pragma intrinsic (fabsf)

typedef struct {
    f32 points[3][3];
} GroundPlane111670;

typedef struct {
    u8 retained[16];
    f32 x, y, z;
} GroundSlot111670;

typedef struct {
    u8 *texture;
    u32 settings;
    s32 orientation;
    s16 phase, speed;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    u8 pad1A[5];
    s8 callbackIndex;
    s16 velocityY, accelerationY;
    s16 width, height, remaining;
    s8 fadeStep;
    u8 pad2B;
    u8 red, green, blue, alpha;
    u8 environment[4];
    u16 flags;
    u8 pad36[2];
} GroundParticle111670;

extern f32 D_800CC210, D_800CC214, D_800CC218;
extern const f32 D_800A112C, D_800A1130, D_800A1134, D_800A1138, D_800A113C;
extern GroundSlot111670 D_800D9960[];
extern u16 D_800A1112[][2];
extern u8 D_8009187C[], D_800918A0[], D_800918AC[], D_80090520[];
void func_15049350(GroundPlane111670);
void func_150440A0(f32 [4][4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 func_15048A40(u8);
f32 func_150489B0(u8);
f32 func_150ADA68(void);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);
void func_150E5558(f32, f32, f32, f32, f32, f32, s32, s32);

/* Orient the surface burst and submit particles until the first failed allocation. */
void func_150E4E04(f32 x, f32 y, f32 z, s32 kind, s32 mode, u8 *triangle, s32 slot) {
    f32 minimum;
    f32 range;
    s32 ok;
    s32 count;
    s32 suppress;
    s32 upright;
    s32 doubleSpeed;
    s32 i;
    GroundPlane111670 plane;
    f32 dx, dy, dz;
    f32 magnitude;
    f32 baseSpeed;
    f32 matrix[4][4];
    GroundParticle111670 particle;
    f32 speed;
    u8 angle;
    f32 vx, vy, vz;
    f32 initial;
    f32 spread;

    initial = D_800A112C;
    ok = 1;
    count = 1;
    upright = 0;
    doubleSpeed = 0;
    suppress = 0;
    baseSpeed = initial;
    bzero(&particle, sizeof(particle));
    if (kind & 0x8000) {
        suppress = 1;
        kind ^= 0x8000;
    }
    /* The high bit suppresses sprites, but the slot still needs its surface update. */
    if (triangle) {
        for (i = 0; i < 3; i++) {
            plane.points[i][0] = ((GroundVertex111670 **)triangle)[i]->x;
            plane.points[i][1] = ((GroundVertex111670 **)triangle)[i]->y;
            plane.points[i][2] = ((GroundVertex111670 **)triangle)[i]->z;
        }
        func_15049350(plane);
        dx = -D_800CC210;
        dy = -D_800CC214;
        dz = -D_800CC218;
        magnitude = sqrtf(dx * dx + dy * dy + dz * dz);
        if (magnitude < D_800A1130) {
            return;
        }
        dx /= magnitude;
        dy /= magnitude;
        dz /= magnitude;
        if (slot != 255 && fabsf(dy) < D_800A1134) {
            func_150440A0(matrix, 0, 0, 0, dx, dy, dz, 0, 1, 0);
            func_150A7960(matrix, 0, 0, 1, &D_800D9960[slot].x, &D_800D9960[slot].y, &D_800D9960[slot].z);
        } else {
            upright = 1;
        }
    } else {
        upright = 1;
    }
    if (slot != 255 && upright) {
        D_800D9963[slot][0] = 0;
    }
    if (!suppress) {
        particle.x = x;
        particle.y = y;
        particle.z = z;
        particle.red = 180;
        particle.green = 180;
        particle.blue = 180;
        particle.alpha = 255;
        particle.callbackIndex = -1;
        particle.flags = 0;
        particle.phase = 0;
        particle.speed = 0;
        minimum = (u32)D_800A1112[mode][0] * 95.0f * (1.0f / 256);
        range = (u32)D_800A1112[mode][0] * 130.0f * (1.0f / 256);
        if (kind == 17) {
            particle.texture = D_8009187C;
        } else if (kind == 10) {
            particle.texture = D_800918A0;
        } else if (kind == 4 || kind == 9) {
            particle.texture = D_800918A0;
        } else if (kind == 8) {
            particle.texture = D_80090520;
            minimum = 180;
            range = 200;
        } else {
            particle.texture = D_800918AC;
        }
        if (mode == 2) {
            doubleSpeed = 1;
            particle.accelerationY = -373;
            count = 12;
            baseSpeed = initial * (0.5f * (func_151EF610() % 3 + 1));
        } else if (mode == 0) {
            particle.accelerationY = -218;
            baseSpeed = initial * 0.5f;
            count = 12;
        } else {
            particle.accelerationY = -218;
        }
        spread = D_800A1138;
        while (count-- && ok) {
            speed = func_150ADA68() * D_800A113C + baseSpeed;
            angle = func_151EF610() % 256;
            if (doubleSpeed) {
                speed += speed;
            }
            if (upright) {
                dx = func_15048A40(angle);
                dy = 1;
                dz = func_150489B0(angle);
            } else {
                magnitude = func_15048A40(angle);
                vz = func_150489B0(angle);
                func_150A7960(matrix, magnitude * 0.5f, vz * 0.5f, 1, &dx, &dy, &dz);
            }
            vx = spread * dx;
            vy = dy;
            vz = spread * dz;
            particle.remaining = func_151EF610() % 2 + 386;
            particle.velocityX = speed * vx;
            particle.velocityY = speed * vy;
            particle.velocityZ = speed * vz;
            /* Preserve the unused draw in the shared random sequence. */
            func_151EF610();
            particle.fadeStep = 10;
            particle.width = func_150ADA68() * range + minimum;
            particle.height = func_150ADA68() * range + minimum;
            if (!func_15167D84(&particle, 0, 0, -1, 255, 0)) {
                ok = 0;
            }
        }
        if (kind == 4 || kind == 9 || kind == 5) {
            if (func_151EF610() % 5 == 0) {
                func_150E5558(x, y, z, dx, dy, dz, kind, mode);
            }
        }
    }
}

/* Ground follow-up uses the 0x7C-byte descriptor accepted by func_15132A4C. */
typedef struct {
    f32 x, y, z;
} GroundVector111670;

typedef struct {
    f32 field00, field04, sizeStart, sizeEnd;
    GroundVector111670 rotation, scale, position, direction;
    f32 field40, field44, field48, field4C;
    u32 flags50;
    s16 lifetime, style;
    u8 field58, padding59[3];
    u32 field5C;
    u8 rgba60[4], rgba64[4], field68, padding69, kind, padding6B;
    u8 *owner;
    u8 ownerId, padding71;
    s16 field72, field74;
    u8 padding76[6];
} GroundFollowup111670;

extern const f32 D_800A1140, D_800A1144, D_800A1148, D_800A114C;
extern const f32 D_800A1150, D_800A1154, D_800A1158, D_800A115C;
f32 func_150484A0(f32, f32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Aim the optional follow-up along the final direction from the burst. */
void func_150E5558(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, s32 kind, s32 mode) {
    GroundFollowup111670 sprite;
    f32 angleXY, angleXZ;
    f32 speed;
    f32 sample;

    bzero(&sprite, sizeof(sprite));
    if (dy != 0.0f) {
        angleXY = func_150484A0(dx, dy) * D_800A1140;
    } else {
        angleXY = 90.0f;
    }
    if (dz != 0.0f) {
        angleXZ = func_150484A0(dx, dz) * D_800A1144;
    } else {
        angleXZ = 90.0f;
    }
    sprite.rotation.y = angleXZ;
    sprite.rotation.z = angleXY;
    sprite.scale.x = 1.0f;
    sprite.scale.y = 1.0f;
    sprite.scale.z = 1.0f;
    sprite.field00 = 1.0f;
    sprite.sizeStart = sprite.sizeEnd = D_800A1148;
    sprite.position.x = x;
    sprite.position.y = y;
    sprite.position.z = z;
    sprite.rotation.x = 0;
    if (kind == 4) {
        sprite.style = 6;
        sprite.field04 = D_800A114C;
    } else if (kind == 9) {
        sprite.style = 8;
        sprite.field04 = D_800A1150;
    } else {
        sprite.style = 7;
        sprite.field04 = D_800A1154;
    }
    sprite.lifetime = func_151EF610() % 60 + 60;
    sprite.flags50 = 0x29E9;
    sample = func_150ADA68();
    sprite.field4C = D_800A1158;
    speed = sample * D_800A115C + 1.5f;
    sprite.direction.x = speed * dx;
    sprite.direction.y = -speed * dy;
    sprite.direction.z = speed * dz;
    sprite.field40 = func_150ADA68() * 6.0f + -3.0f;
    sprite.field48 = func_150ADA68() * 6.0f + -3.0f;
    sprite.field44 = func_150ADA68() * 6.0f + -3.0f;
    sprite.field58 = 0;
    sprite.field5C = 0;
    sprite.rgba60[0] = 255;
    sprite.rgba60[1] = 1;
    sprite.rgba60[2] = 0;
    sprite.rgba60[3] = 3;
    sprite.rgba64[0] = 0;
    sprite.rgba64[1] = 0;
    sprite.rgba64[2] = 0;
    sprite.rgba64[3] = 0;
    sprite.field68 = 0;
    sprite.kind = 2;
    sprite.owner = NULL;
    sprite.ownerId = 0;
    sprite.field72 = 32;
    sprite.field74 = 7;
    func_15132A4C(&sprite, 3, 255, 0, 255, 0);
}

/* Ground contact callback, entry 3 of D_80089934. */
typedef struct GroundContact111670 {
    u8 retained00[0x10];
    f32 radius;
    f32 restitution;
    u8 retained18[0x20];
    GroundVector111670 position;
    GroundVector111670 velocity;
    GroundVector111670 spin;
    f32 field5C;
    u32 flags;
} GroundContact111670;

extern const f32 D_800A1160, D_800A1164, D_800A1168;
f32 func_150AD930(GroundVector111670 *);
void func_15049148(GroundVector111670 *, f32, GroundVector111670 *);
f32 func_150AD900(GroundVector111670 *, GroundVector111670 *);
void func_15048F58(GroundVector111670 *, GroundVector111670 *, GroundVector111670 *);

s32 func_150E5810(GroundContact111670 *effect, f32 oldX, f32 oldY, f32 oldZ, f32 height, s16 *triangle) {
    GroundPlane111670 plane;
    s32 i;
    f32 projection;
    f32 damping;
    f32 length;
    GroundVector111670 incoming;
    GroundVector111670 normal;
    GroundVector111670 unit;

    effect->position.y = effect->radius * D_800A1160 + height;
    if (effect->velocity.y > -2.0f) {
        effect->velocity.x = 0;
        effect->velocity.y = 0;
        effect->velocity.z = 0;
        effect->flags &= ~0x6F;
    } else {
        if (triangle != NULL) {
            /* Keep plane setup after the null test in the IDO schedule. */
            goto copyTriangle;
copyTriangle:
            for (i = 0; i < 3; i++) {
                plane.points[i][0] = triangle[i * 3];
                plane.points[i][1] = triangle[i * 3 + 1];
                plane.points[i][2] = triangle[i * 3 + 2];
            }
            func_15049350(plane);
            normal.x = -D_800CC210;
            normal.y = -D_800CC214;
            normal.z = -D_800CC218;
            /* A degenerate plane leaves velocity intact. Spin still decays below. */
            length = func_150AD930(&normal);
            if (length > D_800A1164) {
                func_15049148(&normal, 1.0f / length, &unit);
                incoming.x = effect->velocity.x;
                incoming.y = effect->velocity.y;
                incoming.z = effect->velocity.z;
                /* Reflect the incoming velocity, then damp the horizontal components. */
                projection = func_150AD900(&unit, &incoming);
                func_15049148(&unit, projection + projection, &normal);
                func_15048F58(&incoming, &normal, &normal);
                damping = D_800A1168;
                effect->velocity.x = effect->restitution * normal.x * damping;
                effect->velocity.y = effect->restitution * normal.y;
                effect->velocity.z = effect->restitution * normal.z * damping;
            }
        } else {
            effect->velocity.x *= effect->restitution;
            effect->velocity.y = -effect->velocity.y * effect->restitution;
            effect->velocity.z *= effect->restitution;
        }
        effect->spin.x *= effect->restitution;
        effect->spin.y *= effect->restitution;
        effect->spin.z *= effect->restitution;
    }
    return 1;
}
