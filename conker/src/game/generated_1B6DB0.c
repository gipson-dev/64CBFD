#include <ultra64.h>

typedef struct {
    s16 yaw, yawRange, pitch, pitchRange;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 speed, speedRange, rate, rateRange, gravity, gravityRange;
    s16 alpha, alphaRange;
    f32 threshold, thresholdRange;
    s16 duration, durationRange;
    s32 count, countRange;
} MotionEffectDescriptor15189900;

typedef struct {
    u8 retained00, context, retained02[10], slot, retained0D[3];
    MotionEffectDescriptor15189900 descriptor;
    s16 age;
    u8 retained62[2];
    f32 elapsed;
    f32 baselineY;
    s16 *spatialHandle;
    u8 enabled;
    u8 retained71[7];
} MotionEffect15189900;

void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void *memcpy(void *, const void *, u32);

/* Motion emitter routines for asm/1B6DB0.s. */

/* Create and register an effect from a copied motion descriptor. */
void func_15189900(MotionEffectDescriptor15189900 *descriptor, u8 enabled) {
    MotionEffect15189900 *effect;
    s32 enabledValue;

    effect = (MotionEffect15189900 *)func_15167A68(0x1A, 1,
                                                   sizeof(MotionEffect15189900),
                                                   1, 0xFF, 1);
    if (effect != NULL) {
        memcpy(&effect->descriptor, descriptor, sizeof(*descriptor));
        func_1510F800(0);
        effect->spatialHandle = (s16 *)func_1510FD20(
            (s32)(effect->descriptor.positionX + effect->descriptor.velocityX * 0.5f),
            (s32)(effect->descriptor.positionZ + effect->descriptor.velocityZ * 0.5f));
        if (enabled != 0) {
            enabledValue = 1;
        } else {
            enabledValue = 0;
        }
        effect->enabled = enabledValue;
        effect->age = 0;
        effect->elapsed = 0.0f;
        if (effect->descriptor.velocityY < 0.0f) {
            effect->baselineY = effect->descriptor.positionY + effect->descriptor.velocityY;
        } else {
            effect->baselineY = effect->descriptor.positionY;
        }
    }
}

typedef struct {
    f32 x, y, z;
    s16 duration, mode;
    s32 active;
    u8 reserved14, count, reserved16[2];
    s32 value;
} MotionRequest;

typedef struct {
    f32 gravity, vx, vy, vz, threshold, floor;
    u8 flags, kind, channel, alpha;
    s16 width, height;
} MotionPayload;

typedef struct {
    s32 words[7];
    u8 flags, mode, reserved[2];
} MotionRender;

typedef struct {
    f32 x, y, z;
} MotionPosition;

typedef struct {
    u8 pad[0x2F8];
    MotionPosition position;
    u8 tail[0x69C];
} MotionView;

extern MotionView *D_800DBFF0;
extern s32 D_800BE9E4, D_80082FA0;
extern u8 D_800BE630[];
extern f32 D_800BE9A4, D_800A73A0, D_800A73A4;
s32 func_151464B8(s16 *);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, void *, s32, u8, s32);

/* Periodically check player proximity and emit along the source segment. */
void func_15189A00(MotionEffect15189900 *effect) {
    s16 yaw, pitch;
    f32 speed, sinYaw, cosYaw, sinPitch, cosPitch, fraction;
    s32 player;
    MotionRequest request;
    MotionPayload payload;
    f32 baseline;
    MotionRender render;
    s32 i, proximity;
    MotionPosition *view;
    f32 dx, dy, dz;
    u8 *child, *childPayload;

    if (effect->spatialHandle && func_151464B8(effect->spatialHandle)) {
        return;
    }
    effect->age -= D_800BE9E4;
    /* Reuse the expired countdown as the nearby-player flag. */
    proximity = effect->age;
    if (proximity < 0) {
        effect->age = proximity + 50;
        proximity = 0;
        for (i = 0; i <= D_80082FA0 && !proximity; i++) {
            player = D_800BE630[i];
            view = &D_800DBFF0[player].position;
            dx = view->x - effect->descriptor.positionX;
            dy = view->y - effect->descriptor.positionY;
            dz = view->z - effect->descriptor.positionZ;
            if (dx * dx + dy * dy + dz * dz < D_800A73A0) {
                proximity = 1;
            }
        }
        if (!proximity) return;
    }
    effect->elapsed += (effect->descriptor.rate + func_150ADA68() * effect->descriptor.rateRange) * D_800BE9A4;
    if (effect->elapsed > 1.0f) {
        baseline = effect->baselineY;
        request.active = 1;
        request.mode = 5;
        payload.width = 16;
        payload.height = 15;
        payload.floor = D_800A73A4;
        payload.flags = 72;
        payload.kind = 3;
        payload.channel = 255;
        render.words[0] = 0;
        render.words[1] = 1;
        render.words[2] = 0x160600;
        render.words[3] = 3;
        render.words[4] = 34;
        render.words[5] = 128;
        render.words[6] = 32;
        render.flags = 0;
        render.mode = 7;
        do {
            request.count = (u32)func_150ADA20() % (effect->descriptor.countRange + 1) + effect->descriptor.count;
            /* Finish the count store before drawing the position fraction. */
            goto drawFraction;
drawFraction:
            fraction = func_150ADA68();
            request.x = effect->descriptor.positionX + fraction * effect->descriptor.velocityX;
            request.y = effect->descriptor.positionY + fraction * effect->descriptor.velocityY;
            request.z = effect->descriptor.positionZ + fraction * effect->descriptor.velocityZ;
            /* Finish each field store before drawing the next random value. */
            goto drawGravity;
drawGravity:
            payload.gravity = func_150ADA68() * effect->descriptor.gravityRange + effect->descriptor.gravity;
            goto drawYaw;
drawYaw:
            yaw = effect->descriptor.yaw - (u32)func_150ADA20() % (effect->descriptor.yawRange * 2 + 1) - -effect->descriptor.yawRange;
            pitch = (u32)func_150ADA20() % (effect->descriptor.pitchRange + 1) + effect->descriptor.pitch;
            speed = func_150ADA68() * effect->descriptor.speedRange + effect->descriptor.speed;
            sinYaw = func_151423D8(yaw);
            cosYaw = func_151423D8(yaw - 64);
            sinPitch = func_151423D8(pitch);
            cosPitch = func_151423D8(pitch - 64);
            payload.vx = speed * sinPitch * cosYaw;
            payload.vy = -speed * cosPitch;
            payload.vz = speed * sinPitch * sinYaw;
            goto drawThreshold;
drawThreshold:
            payload.threshold = func_150ADA68() * effect->descriptor.thresholdRange + effect->descriptor.threshold;
            payload.alpha = (u32)func_150ADA20() % (effect->descriptor.alphaRange + 1) + effect->descriptor.alpha;
            request.duration = (u32)func_150ADA20() % (effect->descriptor.durationRange + 1) + effect->descriptor.duration;
            child = func_15147DA0(&request, &payload, 8, 1, (effect->enabled & 1) ? 10 : 0,
                                  0, 0, 0, 0, 0, 0, &render, 0, effect->slot, effect->context);
            if (child) {
                childPayload = *(u8 **)(child + 0x98);
                memcpy(childPayload + 0x48, &baseline, sizeof(baseline));
            }
            effect->elapsed -= 1.0f;
        } while (effect->elapsed > 1.0f);
    }
}

typedef struct {
    f32 x, y, z;
    u8 retained0C[8];
} BelowHeightPosition;
extern f64 D_800A73A8;
extern f32 D_800A73B0;
f32 func_150ADA68(void);
u8 func_151D8E20(void);
void func_151DBCBC(u8, f32, s16, s32, void *, u8, s32);

/* Emit an occasional below-height effect, then reset the captured payload. */
s32 func_15189EBC(u8 *actor) {
    f64 roll;
    s32 choice;
    BelowHeightPosition *positions = *(BelowHeightPosition **)(actor + 0x94);
    f32 point[3];
    u8 *payload = *(u8 **)(actor + 0x98);

    /* Only the effect is random. Crossing the height always advances the state. */
    if (positions[(s8)actor[0x2D]].y < *(f32 *)(payload + 0x48)) {
        roll = (f64)func_150ADA68();
        if (roll < D_800A73A8) {
            point[0] = positions[(s8)actor[0x2D]].x;
            point[1] = *(f32 *)(payload + 0x48);
            point[2] = positions[(s8)actor[0x2D]].z;
            choice = func_151D8E20();
            func_151DBCBC((u8)choice, *(f32 *)payload * 6.0f,
                         payload[0x1B], 0, point, actor[0xC], actor[1]);
        }
        payload[0x20] = 4;
        *(f32 *)(payload + 0x48) = D_800A73B0;
    }
    return 1;
}

s32 func_15189FD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 1;
}
