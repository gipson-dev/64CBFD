#include <ultra64.h>
#include "structs.h"

extern s32 (*D_8008CBA0[])(u8 *record);
void func_1516972C(struct102 *record);

typedef struct ByteTable11_19A8B0 {
    u8 values[11];
} ByteTable11_19A8B0;

extern ByteTable11_19A8B0 D_8008CBC4;
extern ByteTable11_19A8B0 D_8008CBD0;
extern ByteTable11_19A8B0 D_8008CBDC;
extern ByteTable11_19A8B0 D_8008CBE8;
void func_1516F864(u8 *record);
void func_1516F94C(u8 *record, u32 scale);

extern s32 D_800BE9E4;
extern u8 D_800DD2A0[4];
extern u8 D_800BE9A0;
extern u8 D_800CC2D4[];
extern u8 D_800A6E00[];
extern u8 D_800A6E0C[];

void *func_15167A68(s32, s32, s32, s32, u8, u8);
struct PositionScaleRecord71820;
struct PositionScaleRecord71820 *func_150448D0(s32, s32, s32, s32, s32, s32,
                                               s32, s16 *, s16 *);

s32 func_150ADA20(void);
f32 func_150489B0(u8 angle);
f32 func_15048A40(u8 angle);

typedef struct FloatTable3_19A8B0 {
    f32 values[3];
} FloatTable3_19A8B0;
typedef struct ByteTable9_19A8B0 {
    u8 values[9];
} ByteTable9_19A8B0;
extern FloatTable3_19A8B0 D_8008CBF4;
extern FloatTable3_19A8B0 D_8008CC00;
extern ByteTable9_19A8B0 D_8008CC0C;
extern f32 D_800A6E84;

extern u16 D_800CC34A;
s32 func_151EF610(void);

/* Non-matching placeholders for the text-only asm slice asm/19A8B0.s. */

/* Advance the four counters, retaining each conditional step read. */
void func_1516D400(void) {
    s32 index;
    s32 value;
    for (index = 0; index < 4; index++) {
        if ((s32)D_800DD2A0[index] < 255) {
            value = D_800DD2A0[index] + D_800BE9A0;
            if (value >= 256) {
                value = 255;
            }
            D_800DD2A0[index] = value;
        }
    }
}

/* Initialize a packed record and optionally bind its position/scale fields. */
void func_1516D4E8(
    s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5,
    u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11,
    u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17,
    u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, s16 arg23,
    s16 arg24, u8 arg25, s16 arg26, s32 arg27, s32 arg28, u8 arg29,
    s32 arg30) {
    u8 *record;
    s32 kind;

    if (arg27 != 0) {
        kind = 0x67;
    } else {
        kind = 0x12;
    }
    record = func_15167A68(kind, arg30, 0x34, 0, arg29, 1);
    if (record != NULL) {
        *(s16 *)(record + 0xE) = arg0;
        *(s16 *)(record + 0x10) = arg1;
        *(s16 *)(record + 0x12) = arg2;
        record[0x1A] = arg3;
        record[0x1B] = arg4;
        record[0x1C] = arg5;
        record[0x1D] = arg6;
        record[0x1E] = arg7;
        record[0x1F] = arg8;
        record[0x20] = arg9;
        record[0x21] = arg10;
        record[0x22] = arg11;
        record[0x23] = arg12;
        *(s16 *)(record + 0x14) = arg23;
        *(s16 *)(record + 0x16) = arg24;
        record[0x24] = arg25;
        *(s16 *)(record + 0x18) = arg26;
        record[0x25] = 0;
        record[0x26] = arg13;
        record[0x27] = arg14;
        record[0x28] = arg15;
        record[0x29] = arg16;
        record[0x2A] = arg17;
        record[0x2B] = arg18;
        record[0x2C] = arg19;
        record[0x2D] = arg20;
        record[0x2E] = arg21;
        record[0x2F] = arg22;
        if (arg28 != 0) {
            *(struct PositionScaleRecord71820 **)(record + 0x30) = func_150448D0(
                -1, 0, arg28, 0x14, 0x14, 0x14, 0,
                (s16 *)(record + 0xE), (s16 *)(record + 0x14));
            return;
        }
        *(struct PositionScaleRecord71820 **)(record + 0x30) = NULL;
    }
}

/* Tick the timer before dispatch. Only result 1 releases the binding
 * and removes the record. Otherwise advance its signed 16.8 Y position. */
void func_1516D678(u8 *record) {
    s32 value = record[0x24];
    u8 *binding;

    if (value != 0) {
        value = (s32)((u32)value - (u32)D_800BE9E4);
        if (value < 0) {
            value = 0;
        }
        record[0x24] = value;
    }
    if (D_8008CBA0[record[0x23]](record) == 1) {
        binding = *(u8 **)(record + 0x30);
        if (binding != NULL) {
            *(s16 *)(binding + 4) = 0;
        }
        func_1516972C((struct102 *)record);
        return;
    }
    value = *(s16 *)(record + 0x10);
    value *= 256;
    value += record[0x25];
    value += (u32)(s32)*(s16 *)(record + 0x18) * (u32)D_800BE9E4;
    *(s16 *)(record + 0x10) = value >> 8;
    record[0x25] = value & 0xFF;
}

extern u8 *D_8008CA4C[];
extern u8 D_800D2DA8, D_800D2DA9, D_800D2DAA, D_800D2DAB;
extern s16 D_800DD1BC, D_800DD1C8, D_800DD1CA, D_800DD1CC;
extern u32 D_800D2C9C;
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
Gfx *func_15095760(Gfx *, s16 *);

/* Render one packed overlay. The texture and render helpers inspect the
 * high byte of the guest sync word, while this routine tests all 32 bits. */
Gfx *func_1516D738(Gfx *out, u8 *record, s32 context) {
    s16 packet[10];
    s32 mode;
    u8 *texture;
    s32 sync = 0;
    u8 red, green, blue;
#if defined(__sgi) && !defined(__GNUC__)
    u32 framePadding[5];
#endif
    volatile u32 renderBits;

    D_800D2DAB = 0;
    texture = D_8008CA4C[record[0x1A]];
    out = func_15142E24(out, texture, record[0x1B] << 8, 2, 256, 256, 0, 6,
        (u8 *)packet, (u8 *)&sync, 3);
    mode = texture[10] == 5 ? 2 : 1;
    if (mode != D_800DD1BC) {
        if (!sync) {
            gDPPipeSync(out++);
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
            sync = 0x01000000;
#else
            sync = 1;
#endif
        }
        D_800DD1BC = mode;
        if (mode == 1) {
            renderBits = 0;
            gDPSetCombine(out++, 0x30B261, 0x5566FF7F);
        } else {
            renderBits = 0x100000;
            gDPSetCombine(out++, 0x30B5FF, 0x5FFEFE38);
        }
    }
#if defined(__sgi) && !defined(__GNUC__)
    /* Cache misses wrote entry SP - 60. Hits inherit that guest word.
     * The o32 home for context is entry SP + 8. */
    out = func_15142FBC(out, *(volatile u32 *)((u32)&context - 68) | D_800D2C9C | 0x2C00, 0x5049DC, (u8 *)&sync);
#else
    else {
        extern u32 overlayRenderStackWord(s32);
        renderBits = overlayRenderStackWord(-60);
    }
    out = func_15142FBC(out, renderBits | D_800D2C9C | 0x2C00, 0x5049DC, (u8 *)&sync);
#endif
    packet[0] = *(s16 *)(record + 14);
    packet[1] = *(s16 *)(record + 16);
    packet[2] = *(s16 *)(record + 18);
    packet[3] = *(s16 *)(record + 20);
    packet[4] = *(s16 *)(record + 22);
    ((u8 *)packet)[10] = record[31];
    ((u8 *)packet)[13] = 0;
    D_800D2DA8 = record[28];
    D_800D2DA9 = record[29];
    D_800D2DAA = record[30];
    red = record[32];
    green = record[33];
    blue = record[34];
    if (red != D_800DD1C8 || green != D_800DD1CA || blue != D_800DD1CC) {
        D_800DD1C8 = red;
        D_800DD1CA = green;
        D_800DD1CC = blue;
        if (!sync) {
            gDPPipeSync(out++);
        }
        gDPSetEnvColor(out++, red, green, blue, 0);
    }
    return func_15095760(out, packet);
}

/* Initialize the 0x4C-byte record. The alternate kind caps arg41 at 3. */
void func_1516D99C(
    s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5,
    u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11,
    u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17,
    u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, u8 arg23,
    u8 arg24, u8 arg25, u8 arg26, s16 arg27, s16 arg28, s16 arg29,
    s16 arg30, u16 arg31, u8 arg32, u8 arg33, u8 arg34, u8 arg35,
    s16 arg36, u16 arg37, u16 arg38, u8 arg39, u8 arg40, u8 arg41,
    u8 arg42, u8 arg43, s32 arg44, u8 arg45, u8 arg46, s32 arg47,
    s32 arg48) {
    s32 kind;
    u8 *record;

    if (arg44 != 0) {
        kind = 0x66;
    } else {
        kind = 0x11;
    }
    /* The flag stays a word at the caller ABI; read its big-endian low byte. */
    record = func_15167A68(kind, arg48, 0x4C, 0, ((u8 *)&arg47)[3], 1);
    if (record != NULL) {
        *(s16 *)(record + 0xE) = arg0;
        *(s16 *)(record + 0x10) = arg1;
        *(s16 *)(record + 0x12) = arg2;
        *(s16 *)(record + 0x14) = arg27;
        *(s16 *)(record + 0x16) = arg28;
        *(s16 *)(record + 0x18) = arg29;
        *(s16 *)(record + 0x1A) = arg30;
        record[0x24] = arg3;
        record[0x25] = arg4;
        record[0x26] = arg5;
        record[0x27] = arg6;
        record[0x28] = arg7;
        record[0x2A] = arg9;
        record[0x2B] = arg10;
        record[0x2C] = arg11;
        record[0x29] = arg8;
        record[0x2D] = arg12;
        record[0x2E] = arg13;
        record[0x2F] = arg14;
        record[0x30] = arg15;
        record[0x31] = arg16;
        record[0x32] = arg17;
        record[0x33] = arg18;
        record[0x34] = arg19;
        record[0x35] = arg20;
        record[0x36] = arg21;
        record[0x37] = arg22;
        record[0x38] = arg23;
        record[0x39] = arg24;
        record[0x3A] = arg25;
        record[0x3B] = arg26;
        *(u16 *)(record + 0x20) = arg31;
        record[0x3C] = arg31;
        record[0x3D] = arg32;
        record[0x3E] = arg33;
        record[0x3F] = arg34;
        record[0x40] = arg35;
        *(s16 *)(record + 0x1C) = arg36;
        *(u16 *)(record + 0x1E) = arg37;
        *(u16 *)(record + 0x22) = arg38;
        record[0x41] = arg39;
        record[0x42] = 0;
        record[0x43] = arg40;
        if (arg44 != 0 && arg41 >= 4) {
            arg41 = 3;
        }
        record[0x44] = arg41;
        record[0x45] = arg42;
        record[0x46] = arg43;
        record[0x47] = arg45;
        record[0x48] = arg46;
    }
}

/* Kind 0x11/0x66 emitter allocated by func_1516D99C. The two position
 * halfwords can also hold a split pointer or an actor anchor index. */
typedef struct {
    u8 kind, context, pad02[10], priority, pad0D;
    s16 x, y, z, width, height, widthRange, heightRange, velocityY;
    u16 velocityRange, lifetime, flags;
    u8 params[10], motion[4], extra[6], spread[4];
    u8 initialLife, radius, verticalRadius, actor, style, period, timer, chance;
    u8 count, speed, offset, bone, resource, pad49[3];
} ParticleEmitter1516;
typedef struct {
    s16 x, y, z, endX, endY, endZ, mask;
} ParticleAnchor1516;
extern ParticleAnchor1516 D_800A6E30[];
extern struct127 D_800CC2D0[26];
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15170034(s32, f32 *, f32 *, f32 *);

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define EMITTER_HI 1
#define EMITTER_LO 0
#else
#define EMITTER_HI 2
#define EMITTER_LO 3
#endif

/* Catch up missed bursts, then age once per tick. The two IDO labels keep
 * packed velocity setup in the delay slots after each position read. */
void func_1516DB90(ParticleEmitter1516 *self) {
    ParticleEmitter1516 *owner = self;
    s32 i, life, velocityY, delta;
    s32 packed;
    s32 xHi, xLo, zHi, zLo;
    s16 x, y, z, width, height;
    f32 radius, sine, cosine;
    u8 extra0, extra1, extra2, extra3, param6, param7, param8, param2;
    f32 ax, ay, az, bx, by, bz;
    f32 vx, vy, vz;
    s16 *pos;
    f32 *point;
    s32 param3, param4;
    u8 angle, yaw;
    u8 roll;
    s32 chance;
    u8 *bytes;
    s32 alternate;
    s32 timer;
    u8 pitch;

#if !defined(__sgi) || defined(__GNUC__)
    /* Give malformed unattached 0x80 records a defined native fallback.
     * Retail callers supply attachment or directional motion in that mode. */
    xHi = xLo = zHi = zLo = velocityY = 0;
    roll = chance = 0;
#endif
    if (self->kind == 0x11)
        alternate = 0;
    else
        alternate = 1;
    timer = self->timer;
    timer -= D_800BE9E4;
    while (timer < 0) {
        if (self->period)
            timer += self->period;
        else
            timer = 0;
        for (i = 0; i < owner->count; i++) {
            if (self->chance) {
                roll = func_150ADA20() & 0xff;
                if (self->flags & 4) {
                    chance = self->chance;
                    chance = self->lifetime * chance / self->initialLife;
                } else
                    chance = self->chance;
            }
            if (!self->chance || roll < chance) {
                if (self->actor == 255) {
                    if (self->flags & 0x10) {
                        pos = (s16 *)((u16)self->y | ((u32)self->x << 16));
                        x = pos[0];
                        y = pos[1] + self->z;
                        z = pos[2];
#if defined(__sgi) && !defined(__GNUC__)
emitterShortPositionReady: ;
#endif
                    } else if (self->flags & 0x20) {
                        point = (f32 *)((u16)self->y | ((u32)self->x << 16));
                        x = (s32)point[0];
                        y = (s32)(point[1] + self->z);
                        z = (s32)point[2];
#if defined(__sgi) && !defined(__GNUC__)
emitterFloatPositionReady: ;
#endif
                    } else {
                        x = self->x;
                        y = self->y;
                        z = self->z;
                    }
                } else {
                    /* A missing bone palette skips this attempt. */
                    if (!D_800CC2D0[self->actor].unk1D4)
                        continue;
                    ax = D_800A6E30[self->x].x;
                    ay = D_800A6E30[self->x].y;
                    az = D_800A6E30[self->x].z;
                    bx = D_800A6E30[self->x].endX;
                    by = D_800A6E30[self->x].endY;
                    bz = D_800A6E30[self->x].endZ;
                    if (D_800A6E30[self->x].mask)
                        bz += (u32)func_150ADA20() & D_800A6E30[self->x].mask;
                    func_150A7960((f32 *)((u8 *)D_800CC2D0[self->actor].unk1D4 + self->bone * 64),
                                  ax, ay, az, &ax, &ay, &az);
                    func_150A7960((f32 *)((u8 *)D_800CC2D0[self->actor].unk1D4 + self->bone * 64),
                                  bx, by, bz, &bx, &by, &bz);
                    vx = (bx - ax) * 8.0f;
                    vy = (by - ay) * 8.0f;
                    vz = (bz - az) * 8.0f;
                    velocityY = vy;
                    yaw = 64 - D_800CC2D0[self->actor].unk76;
                    vx -= D_800CC2D0[self->actor].xz_velocity * func_15048A40(yaw) * 64.0f;
                    vz -= D_800CC2D0[self->actor].xz_velocity * func_150489B0(yaw) * 64.0f;
                    bytes = (u8 *)&packed;
                    packed = vx;
                    xHi = bytes[EMITTER_HI];
                    xLo = bytes[EMITTER_LO];
                    packed = vz;
                    zHi = bytes[EMITTER_HI];
                    zLo = bytes[EMITTER_LO];
                    x = (s32)ax;
                    y = (s32)ay;
                    z = (s32)az;
                }
                if (self->flags & 8) {
                    func_15170034(self->flags, &vx, &vy, &vz);
                    radius = self->speed << 4;
                    sine = (u32)self->offset;
                    y = (s32)(y + sine * vy);
                    vy = radius * vy;
                    velocityY = vy;
                    func_150ADA20(); /* Keep the next particle's random stream aligned. */
                    x = (s32)(x + vx * sine);
                    z = (s32)(z + vz * sine);
                    vx *= radius;
                    vz *= radius;
                    bytes = (u8 *)&packed;
                    packed = vx;
                    xHi = bytes[EMITTER_HI];
                    xLo = bytes[EMITTER_LO];
                    packed = vz;
                    zHi = bytes[EMITTER_HI];
                    zLo = bytes[EMITTER_LO];
                }
                if (self->radius) {
                    angle = func_150ADA20();
                    sine = func_15048A40(angle);
                    cosine = func_150489B0(angle);
                    radius = ((func_150ADA20() & 0xFFFFU) * self->radius) * (1.0f / 65536.0f);
                    x = (s32)(x + radius * sine);
                    z = (s32)(z + radius * cosine);
                }
                if (self->verticalRadius) {
                    pitch = func_150ADA20() & 255;
                    sine = func_15048A40(pitch);
                    radius =
                        ((func_150ADA20() & 0xFFFFU) * self->verticalRadius) * (1.0f / 65536.0f);
                    y += (s32)(radius * sine);
                }
                width = self->width;
                height = self->height;

                if (self->widthRange)
                    delta = (u32)func_150ADA20() % self->widthRange;
                else
                    delta = 0;
                if (self->flags & 1) {
                    width += delta;
                    height += delta;
                } else {
                    width += delta;
                    if (self->heightRange)
                        height += (u32)func_150ADA20() % self->heightRange;
                }
                /* Flag 0x80 preserves the velocity from the actor attachment. */
                if (!(self->flags & 8) && !(self->flags & 128)) {
                    velocityY = self->velocityY;
                    if (self->velocityRange)
                        velocityY += (u32)func_150ADA20() % self->velocityRange;
                    xHi = self->motion[0];
                    if (self->spread[0]) {
                        xHi += (u32)func_150ADA20() % self->spread[0];
                        if (xHi > 255)
                            xHi = 255;
                    }
                    xLo = self->motion[1];
                    if (self->spread[1]) {
                        xLo += (u32)func_150ADA20() % self->spread[1];
                        if (xLo > 255)
                            xLo = 255;
                    }
                    zHi = self->motion[2];
                    if (self->spread[2]) {
                        zHi += (u32)func_150ADA20() % self->spread[2];
                        if (zHi > 255)
                            zHi = 255;
                    }
                    zLo = self->motion[3];
                    if (self->spread[3]) {
                        zLo += (u32)func_150ADA20() % self->spread[3];
                        if (zLo > 255)
                            zLo = 255;
                    }
                }
                extra0 = self->extra[0];
                extra1 = self->extra[1];
                extra2 = self->extra[2];
                extra3 = self->extra[3];
                param6 = self->params[6];
                param7 = self->params[7];
                param8 = self->params[8];
                param2 = self->params[2];
                param3 = self->params[3];
                param4 = self->params[4];
                func_1516D4E8(x, y, z, self->params[0], self->params[1], param2, param3, param4,
                              self->params[5], param6, param7, param8, self->params[9], xHi, xLo,
                              zHi, zLo, extra0, extra1, extra2, extra3, self->extra[4],
                              self->extra[5], width, height, self->style, velocityY, alternate,
                              self->resource, self->priority, self->context);
            }
        }
    }
    self->timer = timer;
    life = self->lifetime;
    if (life != 65535) {
        life -= D_800BE9E4;
        if (life > 0)
            self->lifetime = life;
        else
            func_1516972C((struct102 *)self);
    }
}
#undef EMITTER_HI
#undef EMITTER_LO



/* Split packed signed coordinates; forward arg1/arg4 as words and two low bytes. */
void func_1516E778(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_1516D99C(
        (s16)(arg0 >> 16), (s16)(arg0 & 0xFFFF), 0, (u8)arg2, 0, 0, 0, 0,
        0, 0, 0, 0, 4, 0, 0, 0,
        0xFF, 0xFF, 0xFF, 0, 8, 8, 1, 0,
        0, 0, 0, 0x155, 0x155, 0x155, 0x155, arg1,
        0x1E, 0, 0xFF, 0x28, 0x168, 0x18, 0x21, 4,
        0, 1, 0, 0, 0, 0, 0, (u8)arg3, arg4);
}

/* Fade intensity, grow both extents and interpolate the selected RGB ramp.
 * The byte index seeds the integer cursor. Two guards preserve the dead return. */
s32 func_1516E8CC(u8 *record) {
    u8 *color = record;
    s32 value = record[0x1F];
    s32 phase;
    u8 *time = record;
    u8 start;
    f32 weight;
    f32 complement;

    if (record[0x24] != 0) {
        if (value != 0xFF) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 5));
            if (value >= 0x100) {
                value = 0xFF;
            }
            record[0x1F] = value;
        }
    } else if (value != 0) {
        value = (s32)((u32)value - ((u32)D_800BE9E4 << 4));
        if (value < 0) {
            value = 0;
        }
        record[0x1F] = value;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    value = *(s16 *)(record + 0x14);
    value = (s32)((u32)value + (u32)D_800BE9E4 * 10);
    *(s16 *)(record + 0x16) = value;
    *(s16 *)(record + 0x14) = value;
    phase = record[0x24];
    if (record[0x24] == 0) {
        phase += record[0x1F] >> 5;
    } else {
        phase += 8;
    }
    start = time[0x26];
    value = start;
    if (start < start + 8) {
        time = D_800A6E00 + value;
        do {
            if (phase >= *time) {
                weight = (f32)(phase - *time) / (f32)(time[-1] - *time);
                complement = 1.0f - weight;
                color = D_800A6E0C + value * 3;
                record[0x1C] = (u32)((f32)(u32)color[0] * complement + (f32)(u32)color[-3] * weight);
                record[0x1D] = (u32)((f32)(u32)color[1] * complement + (f32)(u32)color[-2] * weight);
                record[0x1E] = (u32)((f32)(u32)color[2] * complement + (f32)(u32)color[-1] * weight);
                break;
            }
            value++;
            time++;
        } while (value < color[0x26] + 8);
    }
    return 0;
}

/* Fade in while the timer runs, then decay at the record's rate.
 * Once both timer and intensity reach zero, leave both extents unchanged. */
s32 func_1516ECAC(u8 *record) {
    s32 value = record[0x1F];
    s32 scale;
    s32 base;

    if (record[0x24] != 0) {
        if (value != 0xFF) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 7));
            if (value >= 0x100) {
                value = 0xFF;
            }
            record[0x1F] = value;
        }
    } else if (value != 0) {
        value -= (u32)D_800BE9E4 * record[0x26];
        if (value < 0) {
            value = 0;
        }
        record[0x1F] = value;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    base = record[0x2D] | (record[0x2C] << 8);
    scale = (s32)((u32)base * (u32)value);
    scale >>= 7;
    *(s16 *)(record + 0x16) = scale;
    *(s16 *)(record + 0x14) = scale;
    return 0;
}

/* Create the type-0x3A actor preset; preserve word arguments and the low flag byte. */
void func_1516ED68(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 type = D_800CC2D4[(u32)arg0 * 0x32C];

    if (type == 0x3A) {
        func_1516D99C(
            5, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
            0, 0, 0, 0, 2, 0, 0, 0,
            0, 0, 0, 8, 0, 0, 0, 0,
            0, 0, 0, 0x124, 0x124, 0, 0, arg1,
            0, 0, arg0, 0xC, 0, 0, 0x81, 2,
            0, 1, 0, 0, 0, 5, 0, (u8)arg2, arg3);
    }
}

/* Consume a qualifying slot counter before creating its effect preset.
 * Callers supply a nonnegative slot. A failed allocation still consumes the count. */
void func_1516EED4(s32 slot, s32 threshold, s32 flags, s32 context) {
    if (slot < 4 && (s32)D_800DD2A0[slot] >= threshold) {
        D_800DD2A0[slot] = 0;
        func_1516D99C(
            0, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
            0, 0, 0, 0, 2, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0x200, 0x200, 0, 0, 0x1E,
            0, 0, slot, 0x14, 0, 0, 0x81, 8,
            0, 1, 0, 0, 0, 0xC, 0, (u8)flags, context);
    }
}

/* Snapshot the preset tables, fade a full word, then update motion and size.
 * Read the step and extent again after movement, which may change both. */
s32 func_1516F024(u8 *record) {
    u8 *intensity;
    s32 *step;
    s32 value;
    s32 extent;
    s32 index;
    ByteTable11_19A8B0 scales = D_8008CBC4;
    ByteTable11_19A8B0 growth = D_8008CBD0;
    ByteTable11_19A8B0 limits = D_8008CBDC;
    ByteTable11_19A8B0 fades = D_8008CBE8;
    s32 limit;

    intensity = record + 0x1F;
    step = &D_800BE9E4;
    index = record[0x2C];
    value = *intensity;

    if (record[0x24] != 0) {
        limit = limits.values[index];
        if (value != limit) {
            value += (u32)*step << 4;
            if (value > limit) {
                value = limit;
            }
            *intensity = value;
        }
    } else if (value != 0) {
        value -= (u32)*step * fades.values[index];
        if (value < 0) {
            value = 0;
        }
        *intensity = value;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    func_1516F864(record);
    extent = *(s16 *)(record + 0x14);
    extent += (u32)*step * growth.values[index];
    *(s16 *)(record + 0x16) = extent;
    *(s16 *)(record + 0x14) = extent;
    if (index == 3) {
        *(s16 *)(record + 0x18) = 0x64;
    }
    func_1516F94C(record, scales.values[index]);
    return 0;
}

/* Preset 0x2D: forward arg0/arg1/arg3 as words; only arg2 narrows. */
void func_1516F1C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_1516D99C(
        2, 0, 0, 0x2D, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        0xA, 0xA, arg0, 0x3C, 0, 0, 0x81, 4,
        0, 1, 0, 0, 0, 4, 2, (u8) arg2, arg3);
}

/* Preset 0x2B twice: snapshot the first input byte; retain word forwards.
 * Indexed reads preserve the live fifth input and saved snapshot home. */
void func_1516F2F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 firstType;

    firstType = (u8)arg0;
    func_1516D99C(
        3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0,
        0, 0, 0, 2, 0, 0, 0, 0,
        0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        4, 4, firstType, 0x10, 0, 0, 0x81, 4,
        0, 1, 0, 0, 0, 1, 0, (u8)arg4, arg5);
    func_1516D99C(
        3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0,
        0, 0, 0, 3, 0, 0, 0, 0,
        0, 0, 0, 0x50, 0x50, 0, 0, 7,
        4, 4, (&firstType)[0], arg2, 0, 0, 0x81, 5,
        0, 1, 0, 0, 0, 1, arg3, (u8)(&arg4)[0], arg5);
}

s32 func_1000EBC4(struct00 *arg0, s32 arg1, s32 arg2, s32 arg3);
u16 func_1000FA64(u16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4,
                 u16 arg5, s16 arg6, s32 arg7, void *arg8,
                 s32 arg9, s32 argA, s32 argB);

/* Submit two preset-13 records, then event 7 with the live full-word context.
 * Slots 12..14 are unused, but retain the caller's arg15/arg16 positions.
 * Repeated narrowed expressions preserve IDO's shared values and spill homes. */
void func_1516F548(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16) {
    func_1516D99C(
        (s16)arg0, (s16)arg1, (s16)arg2, 13, 0, 0x67, 0x17, 13,
        0, 0, 0x12, 0, 2, (u8)arg4, 0, (u8)arg6,
        0, 0, 0, arg10, 0, 0, 0, 0, 0, 0, 0,
        (s16)((s32)((u32)arg7 << 12) / 4096),
        (s16)((s32)((u32)arg7 << 12) / 4096),
        (s16)((s32)((u32)arg8 << 12) / 4096),
        (s16)((s32)((u32)arg8 << 12) / 4096),
        (u16)arg3, (u8)arg9, 20, 255, 16, (s16)arg5,
        200, 1, 0, 0, 1, 0, 0, 0, 0, 0, (u8)arg15, arg16);
    func_1516D99C(
        (s16)arg0, (s16)arg1, (s16)arg2, 13, 0, 0x67, 0x17, 13,
        0, 0, 0x12, 0, 2, (u8)arg4, 0, (u8)arg6,
        0, 0, 0, arg11, 0, 0, 0, 0, 0, 0, 0,
        (s16)((s32)((u32)arg7 << 12) / 4096),
        (s16)((s32)((u32)arg7 << 12) / 4096),
        (s16)((s32)((u32)arg8 << 12) / 4096),
        (s16)((s32)((u32)arg8 << 12) / 4096),
        (u16)arg3, (u8)arg9, 20, 255, 16, (s16)arg5,
        200, 1, 6, 0, 1, 0, 0, 0, 0, 0, (u8)(&arg15)[0], arg16);
    func_1000FA64(7, (s16)arg0, (s16)arg1, (s16)arg2,
                 0x36B0, 1000, 100, (s32)func_1000EBC4, (void *)arg3, 0, 0, 0);
}

/* Advance two signed 16.8 positions by their packed 8.8 velocities.
 * The fractional bytes live separately at +0x2A and +0x2B. */
void func_1516F864(u8 *record) {
    s32 first, velocity, second;

    first = *(s16 *)(record + 0xE);
    first *= 256;
    first += record[0x2A];
    velocity = *(s8 *)(record + 0x26);
    second = *(s16 *)(record + 0x12);
    velocity *= 256;
    velocity += record[0x27];
    first = (s32)((u32)first + (u32)velocity * (u32)D_800BE9E4);
    *(s16 *)(record + 0xE) = first >> 8;
    record[0x2A] = first & 0xFF;

    second *= 256;
    second += record[0x2B];
    velocity = *(s8 *)(record + 0x28);
    velocity *= 256;
    velocity += record[0x29];
    second = (s32)((u32)second + (u32)velocity * (u32)D_800BE9E4);
    *(s16 *)(record + 0x12) = second >> 8;
    record[0x2B] = second & 0xFF;
}

/* Scale the signed pair at +0x26 by factor / 256, keeping the low 16 bits. */
void func_1516F8EC(u8 *record, u32 factor) {
    s32 value = *(s8 *)(record + 0x26);

    value *= 256;
    value += record[0x27];
    value *= factor;
    value >>= 8;
    record[0x26] = value >> 8;
    record[0x27] = value & 0xFF;
}

/* Scale the signed pair at +0x28 by factor / 256, keeping the low 16 bits. */
void func_1516F91C(u8 *record, u32 factor) {
    s32 value = *(s8 *)(record + 0x28);

    value *= 256;
    value += record[0x29];
    value *= factor;
    value >>= 8;
    record[0x28] = value >> 8;
    record[0x29] = value & 0xFF;
}

void func_1516F94C(u8 *arg0, u32 arg1) {
    func_1516F8EC(arg0, arg1);
    func_1516F91C(arg0, arg1);
}

// Matched by preserving the scaled field's source-level lifetime.
void func_1516F984(u8 *arg0, u32 arg1) {
    s32 val;

    func_1516F94C(arg0, arg1);
    val = *(s16 *) (arg0 + 0x18);
    val = val * arg1;
    val = val >> 8;
    *(s16 *) (arg0 + 0x18) = val;
}

/* Keep the clamp value full-width; narrow only the stored record fields. */
s32 func_1516F9C4(u8 *record) {
    s32 extent;
    s32 value = record[0x1F];

    if (record[0x24] != 0) {
        if (value != 255) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 4));
            if (value >= 256) {
                value = 255;
            }
            record[0x1F] = value;
        }
    } else {
        if (value != 0) {
            value = (s32)((u32)value - ((u32)D_800BE9E4 << 3));
            if (value < 0) {
                value = 0;
            }
            record[0x1F] = value;
        }
        extent = (s32)((u32)value << 9) >> 8;
        *(s16 *)(record + 0x16) = extent;
        *(s16 *)(record + 0x14) = extent;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    func_1516F864(record);
    func_1516F984(record, 0xF0);
    return 0;
}

/* Preset 0x1B: signed coordinates, full-word variant/context, byte flag. */
void func_1516FA88(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_1516D99C(
        arg0, arg1, arg2, 0x1B, 0, 0xFF, 0xFF, 0xFF,
        0, 0xFF, 0xFF, 0xFF, 3, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0x400, 0x400, 0, 0, 2,
        0, 0, 0xFF, 0xF, 0, 0, 9, 0,
        0xFF, 0xA, 0x5A, 5, arg3, 0, 0, (u8)arg4, arg5);
}

/* Keep fade math full-width and preserve retail's repeated width test.
 * Interpolate unsigned color endpoints using the doubled, capped phase. */
s32 func_1516FBCC(u8 *record) {
    s16 width;
    s32 start;
    s32 end;
    s32 value;

    value = record[0x1F];
    if (record[0x24] != 0) {
        if (value != 255) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 4));
            if (value >= 256) {
                value = 255;
            }
            record[0x1F] = value;
        }
    } else if (value != 0) {
        /* IDO emits SLLV, which uses only the low five bits of the count. */
#if defined(__sgi) && !defined(__GNUC__)
        value = (s32)((u32)value - ((u32)D_800BE9E4 << record[0x2F]));
#else
        value = (s32)((u32)value - ((u32)D_800BE9E4 << (record[0x2F] & 31)));
#endif
        if (value < 0) {
            value = 0;
        }
        record[0x1F] = value;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    value = *(s8 *)(record + 0x2D);
    value = (s32)((u32)value * (u32)D_800BE9E4);
    *(s16 *)(record + 0x14) = (s16)((u32)(s32)*(s16 *)(record + 0x14) + (u32)value);
    width = *(s16 *)(record + 0x14);
    value = *(s8 *)(record + 0x2E);
    value = (s32)((u32)value * (u32)D_800BE9E4);
    *(s16 *)(record + 0x16) = (s16)((u32)(s32)*(s16 *)(record + 0x16) + (u32)value);
    if (width <= 0 || width <= 0) {
        *(s16 *)(record + 0x16) = 0;
        *(s16 *)(record + 0x14) = *(s16 *)(record + 0x16);
        return 1;
    }
    value = record[0x2C];
    value += (u32)D_800BE9E4;
    if (value >= 128) {
        value = 127;
    }
    start = record[0x26];
    end = record[0x29];
    record[0x2C] = value;
    value = (s32)((u32)value << 1);
    record[0x1C] = ((s32)((u32)(end - start) * (u32)value) >> 8) + start;
    start = record[0x27];
    end = record[0x2A];
    record[0x1D] = ((s32)((u32)(end - start) * (u32)value) >> 8) + start;
    start = record[0x28];
    end = record[0x2B];
    record[0x1E] = ((s32)((u32)(end - start) * (u32)value) >> 8) + start;
    return 0;
}

/* Fade with full-word clamps; apply the live signed byte after movement. */
s32 func_1516FD50(u8 *record) {
    s32 extent;
    s32 value = record[0x1F];

    if (record[0x24] != 0) {
        if (value != 255) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 4));
            if (value >= 256) {
                value = 255;
            }
            record[0x1F] = value;
        }
    } else {
        if (value != 0) {
            value = (s32)((u32)value - ((u32)D_800BE9E4 << 3));
            if (value < 0) {
                value = 0;
            }
            record[0x1F] = value;
        }
        extent = (s32)((u32)value << 9) >> 8;
        *(s16 *)(record + 0x16) = extent;
        *(s16 *)(record + 0x14) = extent;
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    func_1516F864(record);
    *(s16 *)(record + 0x18) = *(s8 *)(record + 0x2C) + *(s16 *)(record + 0x18);
    return 0;
}

extern struct127 D_800CC2D0[26];
#if !defined(__sgi) || defined(__GNUC__)
extern s32 pairedOverlayStackWord(s32 byteOffset);
#endif

/* Submit both actor overlays. Only the first non-interacting overlay
 * inherits its preset from the word just below the incoming guest SP. */
void func_1516FE1C(s32 index, s32 width, s32 alpha, s32 extra) {
#if defined(__sgi) && !defined(__GNUC__)
    u32 frameTop[2];
#endif
    struct127 *actor = &D_800CC2D0[index];
    s32 adjust;
    s32 flags;
    s32 preset;
    s32 i;
    s16 first;
    s16 second;

    if (actor->interaction_state == 1) {
        first = 4;
        second = 0;
        preset = 25;
        flags = 1;
    } else {
#if defined(__sgi) && !defined(__GNUC__)
        first = (s32)((u32)actor + 0x14) >> 16;
        second = (u32)actor + 0x14;
#else
        /* The packet contains halves of an N64 address, even on a 64-bit host. */
        u32 address = 0x800CC2D0U + (u32)index * 0x32C + 0x14;
        first = (s16)(address >> 16);
        second = (s16)address;
#endif
        index = 255;
        flags = 33;
#if defined(__sgi) && !defined(__GNUC__)
        /* IDO o32 places this anchor at entry SP - 8. */
        preset = *(volatile s32 *)((u32)frameTop + 4);
#else
        preset = pairedOverlayStackWord(-4);
#endif
    }
    adjust = 0;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            preset = 27;
            adjust = 8;
        }
        func_1516D99C(
            first, second, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, adjust, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 170, 170, 170,
            170, width, 30, 0, index, 30, 360, 24, flags, 4,
            0, 1, 0, 0, 0, preset, 0,
#if defined(__sgi) && !defined(__GNUC__)
            ((u8 *)&alpha)[3], extra);
#else
            (u8)alpha, extra);
#endif
    }
}

/* Write a random direction; flag 0x40 restricts the polar-angle range. */
void func_15170034(s32 flags, f32 *x, f32 *y, f32 *z) {
    s32 mask;
    s32 randomWord;
    f32 azimuthCosine;
    f32 radius;
    s32 angle;
    f32 azimuthSine;

    if (flags & 0x40) {
        mask = 0x3F;
    } else {
        mask = 0x7F;
    }
    randomWord = func_150ADA20() & mask;
    angle = randomWord;
    *y = func_150489B0((u8)randomWord);
    radius = func_15048A40((u8)(&angle)[0]);
    randomWord = func_150ADA20() & 0xFF;
    angle = randomWord;
    azimuthCosine = func_150489B0((u8)randomWord);
    azimuthSine = func_15048A40((u8)(&angle)[0]);
    *x = radius * azimuthSine;
    *z = radius * azimuthCosine;
}

/* Emit packed particles along each edge of a four-vertex perimeter.
 * Guards normalize the checked loop schedule and unescaped private homes. */
void func_151700D8(f32 *vertices, f32 originX, f32 originZ, s32 preset,
                  f32 scale, s32 kind, s32 xCount, s32 zCount, u8 flags,
                  s32 context) {
    s32 edge;
    s32 presetByte;
    s32 xHigh;
    s32 xLow;
    s32 zHigh;
    s32 zLow;
    f32 startY;
    f32 startZ;
    f32 x;
    f32 y;
    f32 z;
    s32 extent;
    s32 xFixed;
    s32 zFixed;
    s32 delay;
    s32 limit;
    s32 base;
    s32 nextIndex;
    s32 index;
    f32 *next;
    u8 *color;
    s32 count;
    FloatTable3_19A8B0 initial = D_8008CBF4;
    FloatTable3_19A8B0 ranges = D_8008CC00;
    ByteTable9_19A8B0 colors = D_8008CC0C;
    f32 inverse;
    f32 *current;
    s32 nextEdge;

    current = vertices;
    limit = (s32)(ranges.values[kind] * scale);
    edge = 0;
    do {
        index = 0;
        if (edge != 3) {
            nextIndex = edge + 1;
            nextEdge = nextIndex;
        } else {
            nextEdge = edge + 1;
            nextIndex = 0;
        }
        if (edge == 0 || edge == 2) {
            count = xCount;
        } else {
            count = zCount;
        }
        next = (f32 *)((u8 *)vertices + nextIndex * 12);
        color = colors.values + kind * 3;
        xFixed = (s32)(2.0f * ((next[0] + current[0]) * 0.5f - originX));
        zFixed = (s32)(2.0f * ((next[2] + current[2]) * 0.5f - originZ));
        if ((&count)[0] > 0) {
            presetByte = (u8)preset;
            base = (s32)(D_800A6E84 * scale);
            xLow = xFixed & 255;
            xHigh = (xFixed >> 8) & 255;
            zHigh = (zFixed >> 8) & 255;
            zLow = zFixed & 255;
            inverse = 1.0f / (f32)((&count)[0] - 1);
            do {
                startY = current[1];
                startZ = current[2];
                x = (next[0] - current[0]) * ((f32)index * inverse) + current[0];
                y = (next[1] - startY) * ((f32)index * inverse) + startY;
                z = (next[2] - startZ) * ((f32)index * inverse) + startZ;
                delay = (func_150ADA20() & 0x1F) + 15;
                extent = (u32)func_150ADA20() % (u32)(s32)(836.0f * scale) + base;
                func_1516D4E8((s16)(s32)x, (s16)(s32)y, (s16)(s32)z,
                    13, 0, color[0], color[1], color[2], 0, 0, 0, 0, 2,
                    xHigh, xLow, zHigh, zLow, 0, 0, presetByte, 0, 0, 0,
                    (s16)extent, (s16)extent,
                    delay, (u32)func_150ADA20() % (u32)limit + (s32)(143.0f * scale),
                    0, 0, flags, context);
                index++;
            } while (index != (&count)[0]);
        }
        edge = nextEdge;
        current += 3;
    } while (edge != 4);
}

/* Emit a directional burst using the compact or extended record factory.
 * Extended bursts snapshot the global angle before drawing the polar angle. */
void func_15170500(s16 x, s32 y, s16 z, s32 angle, s32 compact,
                  u8 flags, s32 context) {
    f32 vx;
    f32 vy;
    f32 vz;
    s32 fx;
    s32 fz;
    s32 fy;
    f32 polarCosine;
    f32 scaledX;
    f32 scaledZ;
    s32 polar;

    if (compact == 0) {
        angle = D_800CC34A;
    }
    polar = func_151EF610() % 50;
    vx = func_150489B0((u8)angle);
    vz = -func_15048A40((u8)angle);
    vy = 0.0f;
    polarCosine = func_150489B0((u8)polar);
    vx *= polarCosine;
    vz *= polarCosine;
    vx *= 2.0f;
    vy *= 2.0f;
    vz *= 2.0f;
    if (compact != 0) {
        scaledX = vx * 256.0f;
        fx = (s32)scaledX;
        scaledZ = vz * 256.0f;
        fz = (s32)scaledZ;
        fy = (s32)(vy * 256.0f);
        func_1516D4E8(x, y, z, 0x2A, 0, 255, 255, 255, 0, 0, 0, 0, 6,
            fx >> 8, fx & 255, fz >> 8, fz & 255, 0, 0, 0, 0, 0, 1,
            0x200, 0x166, 255, fy - 50, 0, 0, flags, context);
    } else {
        scaledX = vx * 256.0f;
        fx = (s32)scaledX;
        scaledZ = vz * 256.0f;
        fz = (s32)scaledZ;
        fy = (s32)(vy * 256.0f);
        func_1516D99C(x, y, z, 0x2A, 0, 255, 255, 255, 0, 0, 0, 0, 6,
            fx >> 8, fx & 255, fz >> 8, fz & 255, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0x200, 0x166, 0, 0, 20, 0, 0, 255, 255, fy - 50,
            200, 9, 1, 0, 1, 50, 20, 0, 0, 0, flags, context);
    }
}

/* Fade the record and apply randomized drag using the repeated X threshold.
 * Slot 6 returns completion only when both lifetime and the full fade value are zero. */
s32 func_151707E0(u8 *record) {
    s32 packedX;
    s32 value = record[0x1F];

    if (record[0x24] != 0) {
        if (value == 0) {
            record[0x24] = (u32)func_150ADA20() % 25U + 200;
        }
        if (value != 254) {
            value = (s32)((u32)value + ((u32)D_800BE9E4 << 6));
            if (value >= 255) {
                value = 254;
            }
            record[0x1F] = value;
        }
    } else {
        if (value != 0) {
            value = (s32)((u32)value - ((u32)D_800BE9E4 << 4));
            if (value < 0) {
                value = 0;
            }
            record[0x1F] = value;
        }
    }
    if (record[0x24] == 0 && value == 0) {
        return 1;
    }
    func_1516F864(record);
    if (record[0x2F] != 0) {
        func_1516F8EC(record, func_151EF610() % 32 + 230);
        func_1516F91C(record, func_151EF610() % 32 + 230);
    } else {
        /* Retail tests X twice, even though the drag applies to both axes. */
        packedX = record[0x27] + *(s8 *)(record + 0x26) * 256;
        value = (s32)((u32)(*(s8 *)(record + 0x26)) << 8);
        value += record[0x27];
        if ((s32)((u32)packedX * (u32)packedX + (u32)value * (u32)value) >= 2001) {
            func_1516F8EC(record, func_151EF610() % 32 + 220);
            func_1516F91C(record, func_151EF610() % 32 + 220);
        }
    }
    *(s16 *)(record + 0x18) = 0;
    return 0;
}

/* Emit count records using a scaled direction and doubled vertical spread.
 * Split the signed 8.8 horizontal velocities into integer and fractional bytes. */
void func_151709B4(s32 x, s32 y, s32 z, s32 count, f32 scale,
                  u8 flags, s32 context) {
    s32 index;
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    s32 wholeX;
    s32 fractionX;
    s32 wholeZ;
    s32 fractionZ;
    f32 verticalScale;

    index = 0;
    if (count <= 0) {
        return;
    }

    verticalScale = 2.0f * scale;
    do {
        func_15170034(0x40, &directionX, &directionY, &directionZ);
        directionX *= scale;
        directionY *= verticalScale;
        directionZ *= scale;
        wholeX = (s32)directionX >> 8;
        fractionX = (s32)directionX & 255;
        wholeZ = (s32)directionZ >> 8;
        fractionZ = (s32)directionZ & 255;
        func_1516D4E8(x, y, z, 0x2F, 0, 255, 255, 255, 0, 255, 0, 0, 7,
            wholeX, fractionX, wholeZ, fractionZ,
            0, 0, 0, 0, 0, 0, 0x200, 0x200, 40, (s32)directionY, 0, 0,
            flags, context);
        index += 1;
    } while (index != count);
}
