#include <ultra64.h>

extern s32 D_800BE9E4;
void func_1516F864(u8 *);
s32 func_1510F8D8(s32, s32, s32, u8 **);
void func_1516F94C(u8 *, s32);


typedef struct {
    u8 reserved00, context, reserved02[10], flags, reserved0D[0x83];
    f32 x, y, z, pitch, yaw, roll;
    f32 vx, vy, vz, spinX, spinY, spinZ;
    f32 reservedC0, scale, reservedC8;
    s32 life;
    f32 reservedD0, baseScale, friction, rebound, drag;
    u8 reservedE4, alpha, reservedE6, phase, motion, clearance, resource, impact, state;
} MovingEffect197120;

extern f32 D_800A6CB0, D_800A6CB4, D_800A6CB8, D_800A6CBC, D_800A6CC0, D_800A6CC4;
f32 func_15048A40(u8);
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);
s32 func_150ADA20(void);
void func_1510F800(s32);
void func_15171200(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
void func_151718F0(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);
void func_151709B4(s32, s32, s32, s32, f32, u8, s32);
void func_1518CA04(s32);
void func_1516972C(void *);

/* Integrate the effect, resolve downward impacts, then advance its fade. */
void func_15169C70(MovingEffect197120 *e) {
    f32 step = D_800BE9E4;
    s32 floor;
    s32 alpha;
    s32 life;

    e->x += e->vx * step;
    e->z += e->vz * step;
    e->pitch += e->spinX * step;
    e->yaw += e->spinY * step;
    e->roll += e->spinZ * step;
    e->vy += -0.5f * step;
    e->y += e->vy * step;
    if (e->motion & 1) {
        e->phase += D_800BE9E4 * 8;
        e->scale = (func_15048A40(e->phase) * D_800A6CB0 + 1.0f) * e->baseScale;
    }
    if (e->motion & 2) {
        e->yaw = func_150484A0(e->vx, e->vz) * D_800A6CB4;
        e->pitch = func_150484A0(-e->vy, sqrtf(e->vx * e->vx + e->vz * e->vz)) * D_800A6CB8;
    }

    func_1510F800(0);
    floor = func_1510F8D8(e->x, e->y, e->z, 0) + e->clearance;
    if (e->y < floor && e->vy < 0.0f) {
        e->y = floor;
        if (e->impact == 1) {
            func_15171200(4, 11, e->x, e->y, e->z, e->vy * e->rebound,
                          0.5f, 1.0f, 60.0f, 2, 255, D_800A6CBC, e->flags, e->context);
            func_151718F0(e->x, e->y - e->clearance + 30.0f, e->z, 50.0f,
                          40, 0.0030517578125f, 0, 20, e->flags, e->context);
            func_151718F0(e->x, e->y - e->clearance + 15.0f, e->z, 30.0f,
                          40, 0.0030517578125f, 0, 10, e->flags, e->context);
            func_1518CA04(e->resource);
            func_1516972C(e);
            return;
        }
        if (e->impact == 4) {
            func_15171200(3, 11, e->x, e->y, e->z, e->vy * e->rebound,
                          0.5f, D_800A6CC0, 40.0f, 2, 60, -0.5f, e->flags, e->context);
            func_1518CA04(e->resource);
            func_1516972C(e);
            return;
        }
        if (e->impact == 3) {
            func_15171200(2, 203, e->x, e->y, e->z, 6.0f,
                          0.5f, 1.0f, 60.0f, 5, 60, D_800A6CC4, e->flags, e->context);
            func_151709B4(e->x, e->y + 10.0f, e->z, 4, e->vy * 200.0f, e->flags, e->context);
            func_1518CA04(e->resource);
            func_1516972C(e);
            return;
        }
        if (e->impact == 6) {
            e->vx = e->vy = e->vz = 0.0f;
            e->spinX = e->spinY = e->spinZ = 0.0f;
            e->rebound = 0.0f;
            e->impact = 0;
            e->life = 60;
            return;
        }
        if (e->impact == 8) {
            func_1518CA04(e->resource);
            func_1516972C(e);
            return;
        }
        e->vx *= e->friction;
        e->vz *= e->friction;
        e->vy *= e->rebound;
        if (e->vy < 2.0f) {
            e->vx = 0.0f;
            e->vy = 0.0f;
            e->vz = 0.0f;
            e->spinX = 0.0f;
            e->spinY = 0.0f;
            e->spinZ = 0.0f;
        } else {
            func_151718F0(e->x, e->y - e->clearance + 15.0f, e->z, 20.0f,
                          50, 0.000457763671875f, 0, 4, e->flags, e->context);
            if (e->impact == 2) {
                if (func_150ADA20() & 0x8000) {
                    e->spinX = (func_150ADA20() >> 16) * 0.000152587890625f + 40.0f;
                }
            } else if (e->impact == 5) {
                func_151709B4(e->x, e->y + 10.0f, e->z, 4, e->vy * 200.0f, e->flags, e->context);
            }
        }
        e->spinX *= e->drag;
        e->spinZ *= e->drag;
    }
    life = e->life;
    if (life) {
        life -= D_800BE9E4;
        if (life <= 0) {
            e->state = 2;
            alpha = e->alpha - D_800BE9E4 * 4;
            if (alpha <= 0) {
                func_1518CA04(e->resource);
                func_1516972C(e);
                return;
            }
            e->alpha = alpha;
            life = 1;
        }
        e->life = life;
    }
}

typedef struct {
    u32 tag;
    s16 zero, extent, x, y, z, size1, size2;
    u8 flag, padding, type, alpha;
} ContactEffect1516A3F4;
extern u32 D_8008CADC;
extern f32 D_800A6CC8;
void func_1510F800(s32);
void func_15167AD8(void *, u8, s32);

/* Refresh the floor height and emit the contact effect, or damp motion. */
void func_1516A3F4(u8 *record) {
    s32 height;
    s32 threshold;
    s32 value;
    ContactEffect1516A3F4 effect;
    u8 alpha;
    threshold = *(s16 *)(record + 0x2A) + *(s16 *)(record + 0x22);
    height = *(s32 *)(record + 0x14);
    if (height >= threshold) {
        func_1510F800(0);
        *(s32 *)(record + 0x14) = height = func_1510F8D8(
            *(s16 *)(record + 0x20), *(s16 *)(record + 0x22), *(s16 *)(record + 0x24), 0);
    }
    if (height >= threshold) {
        *(s16 *)(record + 0x38) = 0;
        if ((s32)((u32)threshold - (u32)height) < 50) {
            effect.tag = D_8008CADC;
            effect.zero = 0;
            effect.extent = 256;
            effect.x = *(s16 *)(record + 0x20);
            effect.y = (s32)((u32)*(s32 *)(record + 0x14) + 10u);
            effect.z = *(s16 *)(record + 0x24);
            alpha = record[0x3B];
            effect.flag = 0;
            value = ((s32)alpha << 12) / 5100 + 204;
            effect.size1 = value;
            effect.size2 = value;
            effect.alpha = alpha;
            effect.type = 3;
            func_15167AD8(&effect, record[0x0C], record[1]);
        }
    } else {
        /* Both components use the same damping factor before truncation. */
        f32 scale = D_800A6CC8;
        *(s16 *)(record + 0x26) = (s32)((f32)*(s16 *)(record + 0x26) * scale);
        *(s16 *)(record + 0x28) = (s32)((f32)*(s16 *)(record + 0x28) * scale);
    }
}

s32 func_150ADA20(void);
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);

/* Submit the randomized effect once the signed record value reaches 0x300. */
void func_1516A538(u8 *record) {
    u32 variantRoll;
    u32 variant;
    s32 scale;
    u32 angle;

    if (*(s16 *)(record + 0x14) >= 0x300) {
        variantRoll = func_150ADA20();
        variant = variantRoll % 3u;
        scale = record[0x25];
        angle = (u32)func_150ADA20() % 360u;
        func_15171D4C((f32)*(s16 *)(record + 0x18),
                     (f32)(*(s16 *)(record + 0x1A) - 10),
                     (f32)*(s16 *)(record + 0x1C),
                     100, 0, variant + 32,
                     (f32)angle,
                     0, scale * 25 / 255 + 25, 0, 256, 0,
                     record[0x0C], record[1]);
    }
}

/* Advance the packed record fade, motion and contact response. */
s32 func_1516A648(u8 *record) {
    s32 alpha = record[0x1F];
    s32 state = record[0x24];
    s32 level;
    if (state != 0) {
        if (alpha != 255) {
            alpha = (s32)((u32)alpha + ((u32)D_800BE9E4 << 4));
            if (alpha >= 256) alpha = 255;
            record[0x1F] = alpha;
            state = ((volatile u8 *)record)[0x24];
        }
    } else {
        if (alpha != 0) {
            alpha = (s32)((u32)alpha - ((u32)D_800BE9E4 << 2));
            if (alpha < 0) alpha = 0;
            record[0x1F] = alpha;
            state = ((volatile u8 *)record)[0x24];
        }
    }
    if (state == 0 && alpha == 0) return 1;
    *(s16 *)(record + 0x18) -= 300;
    func_1516F864(record);
    level = (s32)((u32)func_1510F8D8(*(s16 *)(record + 0x0E), *(s16 *)(record + 0x10), *(s16 *)(record + 0x12), 0) + 10u);
    record[0x2C] = level >> 8;
    record[0x2D] = level & 0xFF;
    if (*(s16 *)(record + 0x10) < level) {
        *(s16 *)(record + 0x10) = level;
        *(s16 *)(record + 0x18) = (s32)((f32)*(s16 *)(record + 0x18) * -0.5f);
        func_1516F94C(record, 230);
    }
    return 0;
}
