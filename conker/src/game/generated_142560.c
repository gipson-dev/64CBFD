#include <ultra64.h>
#include "structs.h"

extern s32 D_800BE9F0;
void func_1511490C(f32 matrix[4][4], u8 *actor);
void func_150A7960(f32 matrix[4][4], f32 x, f32 y, f32 z,
                   f32 *outX, f32 *outY, f32 *outZ);

extern s32 D_800BE9E4;
extern f32 D_800A2F8C;
extern u8 *D_800DBFF0;
extern u8 *D_800DBEF4;
extern u8 D_800C35EA;
extern f32 D_800A31E0;

/* Non-matching placeholders for the text-only asm slice asm/142560.s. */

void func_151169B4(u8 *actor);
u8 *func_151149AC(u32 arg0);
u8 *func_15083E90(s32 arg0);
f32 func_150484A0(f32 arg0, f32 arg1);
s32 func_15195FB0();
s32 func_15022B08(s32 recordIndex, s32 category);

f32 func_151172D8(u8 *arg0, f32 arg1);
f32 func_15117518(u8 *arg0, f32 arg1);

extern f32 D_800A31F4;
void func_151189AC(u8 *actor, s32 action);

void func_151150B0(s32 arg0) {
}

void func_151150BC(u8 *arg0) {
    f32 temp;

    *(f32 *) (arg0 + 0x68) = (f32)((*(s32 *) (arg0 + 0x3C) >> 16) * D_800BE9E4) * 0.00390625f;
    *(f32 *) (arg0 + 0x8) = *(volatile f32 *) (arg0 + 0x68) + *(f32 *) (arg0 + 0x8);
    temp = *(volatile f32 *) (arg0 + 0x8);
    if (temp < 0.0f) {
        *(f32 *) (arg0 + 0x8) = temp + 360.0f;
        return;
    }
    if (temp >= 360.0f) {
        *(f32 *) (arg0 + 0x8) = temp - 360.0f;
    }
}

void func_1511515C(u8 *arg0) {
    f32 temp;

    *(f32 *) (arg0 + 0x64) = (f32)((*(s32 *) (arg0 + 0x3C) >> 16) * D_800BE9E4) * 0.00390625f;
    *(f32 *) (arg0 + 0x4) = *(volatile f32 *) (arg0 + 0x64) + *(f32 *) (arg0 + 0x4);
    temp = *(volatile f32 *) (arg0 + 0x4);
    if (temp < 0.0f) {
        *(f32 *) (arg0 + 0x4) = temp + 360.0f;
        return;
    }
    if (temp >= 360.0f) {
        *(f32 *) (arg0 + 0x4) = temp - 360.0f;
    }
}

void func_151151FC(u8 *arg0) {
    f32 temp;

    *(f32 *) (arg0 + 0x60) = (f32)((*(s32 *) (arg0 + 0x3C) >> 16) * D_800BE9E4) * 0.00390625f;
    *(f32 *) arg0 = *(volatile f32 *) (arg0 + 0x60) + *(f32 *) arg0;
    temp = *(volatile f32 *) arg0;
    if (temp < 0.0f) {
        *(f32 *) arg0 = temp + 360.0f;
        return;
    }
    if (temp >= 360.0f) {
        *(f32 *) arg0 = temp - 360.0f;
    }
}

void func_1511529C(s32 arg0) {
}

/* Capture the initial value and advance the signed halfword by its selected mode. */
void func_151152A8(u8 *record) {
    s32 baseline = *(s32 *)(record + 0x7C);
    s32 current;
    s32 difference;
    s32 packed;

    if (baseline == 0) {
        baseline = *(s16 *)(record + 0x12);
        *(s32 *)(record + 0x7C) = baseline;
    }
    current = *(s16 *)(record + 0x12);
    difference = (s32)((u32)baseline - (u32)current);
    if (record[0x4F] & 4) {
        packed = *(s32 *)(record + 0x3C);
        if (difference < (s16)packed) {
            *(s16 *)(record + 0x12) = (u32)current -
                (u32)(s16)(packed >> 16) * (u32)D_800BE9E4;
        }
    } else {
        *(s16 *)(record + 0x12) = (s32)((f32)current +
            (f32)difference * D_800A2F8C * (f32)D_800BE9E4);
    }
}

#include "structs.h"
extern f32 D_800A2F90;
extern f32 D_800A2F94;
extern struct127 D_800CC2D0[26];

/* Apply the packed delay, oscillation and descent; reset beyond the player radius. */
void func_15115368(u8 *state) {
    s32 packed;
    s32 duration = (s8)(*(s32 *)(state + 0x3C) >> 8);
    f32 elapsed;
    s32 lead = *(s32 *)(state + 0x3C) >> 24;
    s32 advancing;
    s32 end;
    s32 origin;
    f32 two = 2.0f;
    f32 angle;
    f32 dx;
    f32 dz;

    if (state[0x4F] & 4) {
        *(s32 *)(state + 0x80) = (s32)((u32)*(s32 *)(state + 0x80) + (u32)D_800BE9E4);
    }
    advancing = state[0x4F] & 4;
    end = lead + duration;
    if ((*(s32 *)(state + 0x80)) <= lead) {
        if (!advancing && (*(s32 *)(state + 0x80)) != 0) {
            *(s32 *)(state + 0x80) = lead;
        }
        return;
    }
    if ((*(s32 *)(state + 0x80)) <= end) {
        if (!advancing) {
            *(s32 *)(state + 0x80) = end;
        }
        return;
    }
    if (!advancing) {
        (*(s32 *)(state + 0x80)) = (s32)((u32)(*(s32 *)(state + 0x80)) + (u32)D_800BE9E4);
    }
    elapsed = (f32)(s32)((u32)(*(s32 *)(state + 0x80)) - (u32)lead - (u32)duration);
    if (*(s32 *)(state + 0x84) == 0) {
        angle = elapsed * D_800A2F90;
        *(f32 *)(state + 0x00) = -3.0f * sinf(angle * two);
        *(f32 *)(state + 0x08) = two * sinf(angle * 3.0f);
        if (elapsed > 10.0f) {
            origin = *(s32 *)(state + 0x7C);
            if (origin == 0) {
                origin = *(s16 *)(state + 0x12);
                *(s32 *)(state + 0x7C) = origin;
            }
            packed = *(s32 *)(state + 0x3C);
            *(s16 *)(state + 0x12) = (u32)*(s16 *)(state + 0x12) -
                (u32)(s8)(packed >> 16) * (u32)D_800BE9E4;
            if ((s32)((u32)origin - (u32)*(s16 *)(state + 0x12)) > ((packed & 255) << 4)) {
                *(s32 *)(state + 0x84) = 1;
                state[0x4F] &= ~0x61;
                state[0x4F] |= 0x20;
            }
        }
    } else {
        dx = D_800CC2D0[0].x_position - (f32)*(s16 *)(state + 0x10);
        dz = D_800CC2D0[0].z_position - (f32)*(s16 *)(state + 0x14);
        dx *= dx;
        dz *= dz;
        if (dx + dz > D_800A2F94) {
            state[0x4F] &= ~0x61;
            state[0x4F] |= 1;
            origin = *(s32 *)(state + 0x7C);
            *(s32 *)(state + 0x7C) = 0;
            *(s32 *)(state + 0x84) = 0;
            *(s32 *)(state + 0x80) = 0;
            *(s16 *)(state + 0x12) = origin;
        }
    }
}

typedef struct HeightState151155C0 HeightState151155C0;
struct HeightState151155C0 {
    u8 retained00[0x12];
    s16 height;
    u8 retained14[0x24];
    s32 (*update)(HeightState151155C0 *);
    s32 packed;
    u8 retained40[0x0F];
    u8 flags;
    u8 retained50[0x0C];
    s16 delta;
    u8 retained5E[0x10];
    u8 disabled, updateFlags;
    u8 retained70[0x0C];
    s32 origin;
    s32 hold;
    u8 retained84[0x1C];
};
/* Interpolate signed height between the saved origin and packed target, with end holds. */
s32 func_151155C0(HeightState151155C0 *record) {
    s32 origin;
    s32 candidate = (record->packed >> 16) & 255;
    s32 holdLength = ((record->packed >> 24) & 255) + 1;
    s32 target = (s16)record->packed;
    s32 startForward = 0;
    s32 inside = 0;
    s32 current = record->height;
    s32 previous = current;
    s32 step;
    s32 hold;

    if ((record->flags & 4) == 4) {
        startForward = 1;
    }
    origin = record->origin;
    if (origin == 0) {
        record->origin = current;
        origin = current;
    }
    step = (s32)((u32)target - (u32)origin) / candidate;
    hold = record->hold;
    if (hold == 0) {
        candidate = (s32)((u32)current - (u32)step);
        if (origin == current) {
            if (startForward) {
                record->hold = hold = holdLength;
            }
        } else {
            candidate = (s16)candidate;
            if (origin < target) {
                if (origin < candidate) {
                    inside = 1;
                }
            } else if (candidate < origin) {
                inside = 1;
            }
            if (inside) {
                record->height = candidate;
                hold = *(volatile s32 *)&record->hold;
            } else {
                record->height = origin;
                record->hold = hold = -holdLength;
            }
        }
    }
    if (hold > 0) {
        candidate = (s16)((u32)record->height + (u32)step);
        if (record->origin < target) {
            if (candidate < target) {
                inside = 1;
            }
        } else if (target < candidate) {
            inside = 1;
        }
        hold--;
        if (inside) {
            record->height = candidate;
            record->hold = holdLength;
            hold = holdLength;
        } else {
            record->height = target;
            record->hold = hold;
        }
    }
    if (hold < 0) {
        record->hold = hold + 1;
    }
    record->delta = (u32)record->height - (u32)previous;
    return candidate;
}

extern f32 D_800A2F98, D_800A2F9C;
void func_100111C8(u16);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
u16 func_10010E78(u16, s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

typedef struct {
    u8 pad00[16];
    s16 x, y, z;
    u8 pad16[0x26];
    s32 travel;
    u8 pad40[15], flags, pad50[10];
    s16 dx, dy, dz;
    u8 pad60[28];
    s32 originXY, motion, sound;
} Travel1575C;

/* Move between the saved origin and a signed, 64-unit offset on each axis. */
void func_1511575C(Travel1575C *r) {
    u8 duration = r->travel >> 16;
    s16 offsetX = (s8)r->travel * 64;
    s16 offsetY = (s8)(r->travel >> 24) * 64;
    s16 offsetZ = (s8)(r->travel >> 8) * 64;
    s16 holdLength = 100;
    s16 endX, endY, endZ;
    s32 oldX, oldY, oldZ;
    s16 x, y, z;
    s16 soundNear = 200;
    s16 hold;
    u8 forward = 0;
    f32 fraction;
    s32 progress;
    s16 soundFar = 1000;
    u16 handle = r->sound >> 16;
    u16 id = r->sound;

    oldX = r->x;
    oldY = r->y;
    oldZ = r->z;
    if ((r->flags & 4) == 4) {
        forward = 1;
    }
    if (r->originXY == 0) {
        r->originXY = ((u32)r->x << 16) | (u16)r->y;
        r->motion = (u16)r->z;
    }
    /* Motion packs progress, signed hold time and the original Z coordinate. */
    x = r->originXY >> 16;
    y = r->originXY;
    z = r->motion;
    hold = (s8)(r->motion >> 16);
    progress = (u8)(r->motion >> 24);
    endX = x + offsetX;
    endY = y + offsetY;
    endZ = z + offsetZ;
    if (hold == 0) {
        if (x == r->x && y == r->y && z == r->z) {
            if (forward) {
                hold = holdLength;
            }
        } else {
            progress -= (u8)(255.0f / duration);
            if (progress <= 0) {
                progress = 0;
                hold = -holdLength;
                if (handle) {
                    func_100111C8(handle);
                    handle = 0;
                    func_10010F88(131, 20480, 0, 0, 0, r->x, r->y, r->z, soundNear, soundFar);
                }
            } else if (id && !handle) {
                handle = func_10010E78(handle, id, 32767, 0, 0, 0, r->x, r->y, r->z, soundNear, soundFar);
            }
            fraction = progress * D_800A2F98;
            r->x = x + (endX - x) * fraction;
            r->y = y + (endY - y) * fraction;
            r->z = z + (endZ - z) * fraction;
        }
    }
    /* Reaching full travel starts the countdown on the following update. */
    if (hold > 0) {
        if (progress < 255) {
            progress += (u8)(255.0f / duration);
            hold = holdLength;
            if (id && !handle) {
                handle = func_10010E78(handle, id, 32767, 0, 0, 0, r->x, r->y, r->z, soundNear, soundFar);
            }
            if (progress > 255) {
                progress = 255;
            }
        } else {
            hold--;
            progress = 255;
            if (handle) {
                func_100111C8(handle);
                handle = 0;
                func_10010F88(131, 20480, 0, 0, 0, r->x, r->y, r->z, soundNear, soundFar);
            }
        }
        fraction = progress * D_800A2F9C;
        r->x = x + (endX - x) * fraction;
        r->y = y + (endY - y) * fraction;
        r->z = z + (endZ - z) * fraction;
    }
    /* Returning to the origin consumes the first negative hold tick immediately. */
    if (hold < 0) {
        hold++;
    }
    r->motion &= 0xffff;
    r->motion |= ((u8)hold << 16) | ((u32)(u8)progress << 24);
    r->dx = r->x - oldX;
    r->dy = r->y - oldY;
    r->dz = r->z - oldZ;
    r->sound = ((u32)handle << 16) | id;
}

extern f32 D_800A2FA0, D_800A2FA4;
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

/* Apply the oriented target displacement when state flag 4 is set. */
void func_15115E0C(u8 *state, u8 *target) {
    f32 cosine;
    f32 sine;
    f32 deltaX;
    f32 deltaZ;

    cosine = func_150AD780(*(f32 *)(state + 4) * D_800A2FA0);
    sine = func_150AD78C(*(f32 *)(state + 4) * D_800A2FA4);
    deltaX = *(f32 *)(target + 0x14) - (f32)*(s16 *)(state + 0x10);
    deltaZ = *(f32 *)(target + 0x1C) - (f32)*(s16 *)(state + 0x14);
    if ((state[0x4F] & 4) == 4) {
        *(f32 *)(state + 0x7C) += sine * deltaX + cosine * deltaZ;
        *(f32 *)(state + 0x80) -= sine * deltaZ + cosine * deltaX;
    }
}

void func_15115EDC(u8 *arg0, u8 *arg1) {
    f32 old_x;
    f32 old_z;
    f32 x;
    f32 z;

    old_x = *(f32 *) (arg0 + 0x7C);
    old_z = *(f32 *) (arg0 + 0x80);
    func_15115E0C(arg0, arg1);

    if (*(u16 *) (arg1 + 0x84) == 0x4B) {
        x = *(f32 *) (arg0 + 0x7C);
        z = *(f32 *) (arg0 + 0x80);
        old_x = (x - old_x) * 4.0f;
        old_z = (z - old_z) * 4.0f;
        *(f32 *) (arg0 + 0x7C) = x + old_x;
        *(f32 *) (arg0 + 0x80) = z + old_z;
    }
}

/* Advance the packed scalar, clamp it, and consume its pending offsets. */
void func_15115F68(u8 *state) {
    s8 divisor = (s8)(*(s32 *)(state + 0x3C));
    s8 increment = (s8)((*(s32 *)(state + 0x3C)) >> 16);
    s8 upper = (s8)((*(s32 *)(state + 0x3C)) >> 8);
    s8 lower = (s8)((*(s32 *)(state + 0x3C)) >> 24);
    if (divisor != 0) {
        *(f32 *)state += *(f32 *)(state + 0x7C) / (f32)divisor + (f32)increment;
    } else {
        *(f32 *)state += (f32)(s32)((u32)increment * (u32)D_800BE9E4);
    }
    if ((f32)upper < *(f32 *)state) *(f32 *)state = (f32)upper;
    else if (*(f32 *)state < (f32)lower) *(f32 *)state = (f32)lower;
    *(f32 *)(state + 0x80) = 0.0f;
    *(f32 *)(state + 0x7C) = 0.0f;
}

typedef struct {
    u8 reserved[0x16];
    u16 vertexCount;
    u8 reserved18[8];
    u8 *buffers[2];
    u8 reserved28[0x14];
    s32 packedOffset;
} TexcoordShiftRecord;
extern u8 D_800BE9C0;

/* Add packed signed offsets to texture coordinates in the selected buffer. */
void func_15116058(TexcoordShiftRecord *record) {
    s16 offsetS = record->packedOffset >> 16;
    s16 offsetT = record->packedOffset & 0xFFFF;
    s32 index = 0;
    s32 offset;

    if (record->vertexCount > 0) {
        offset = 0;
        do {
            *(s16 *)(record->buffers[D_800BE9C0] + offset + 8) =
                *(s16 *)(record->buffers[!D_800BE9C0] + offset + 8) + offsetS;
            *(s16 *)(record->buffers[D_800BE9C0] + offset + 10) =
                *(s16 *)(record->buffers[!D_800BE9C0] + offset + 10) + offsetT;
            index++;
            offset += 16;
        } while (index < record->vertexCount);
    }
}

void func_15116110(u8 *arg0) {
    s32 packed;
    u16 selector;
    u8 byte3;
    u8 byte2;

    if (*(s32 *) (arg0 + 0x7C) == 0) {
        packed = *(s32 *) (arg0 + 0x3C);
        selector = packed & 0x7FFF;
        byte3 = packed >> 24;
        byte2 = packed >> 16;
        *(s32 *) (arg0 + 0x7C) = func_15195FB0(
            arg0, selector, packed >> 15, -1, 0, byte3, byte2);
        *(s32 *) (arg0 + 0x3C) = 0;
    }
}

extern u16 D_800CC354[];
extern f32 D_800A2FA8, D_800A2FAC;
f32 func_1510F648(f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Query the surface height, relax its signed offset, and retain the Y change. */
void func_1511617C(u8 *state) {
    s16 oldY = *(s16 *)(state + 0x12);
    s32 velocity;
    s32 target;

    *(f32 *)(state + 0x7C) = func_1510F648((f32)*(s16 *)(state + 0x10),
        (f32)*(s16 *)(state + 0x12), (f32)*(s16 *)(state + 0x14));
    if (fabsf(*(f32 *)(state + 0x7C) - (f32)*(s16 *)(state + 0x12)) > 200.0f) {
        *(s32 *)(state + 0x3C) = 0;
    }
    if (!(state[0x4F] & 4)) {
        velocity = *(s32 *)(state + 0x3C);
        *(s32 *)(state + 0x3C) = (s32)((f32)velocity +
            (f32)(s32)(0u - (u32)velocity) * D_800A2FA8);
    } else {
        target = -20;
        if (D_800CC354[0] == 0x4B) {
            target = -40;
        }
        velocity = *(s32 *)(state + 0x3C);
        *(s32 *)(state + 0x3C) = (s32)((f32)velocity +
            (f32)(s32)((u32)target - (u32)velocity) * D_800A2FAC);
    }
    *(s16 *)(state + 0x12) = (s32)(*(f32 *)(state + 0x7C) + (f32)*(s32 *)(state + 0x3C));
    *(s16 *)(state + 0x5C) = *(s16 *)(state + 0x12) - oldY;
}


typedef struct {
    u8 reserved00[0x12];
    s16 height;
    u8 reserved14[4];
    f32 offset;
    u8 reserved1C[0x20];
    s32 packed;
    u8 reserved40[0x1C];
    s16 delta;
    u8 reserved5E[0x1E];
    u32 phase;
} CosineHeightRecord;
extern s32 D_800BE9E4;

/* Advance the cosine offset and publish its change in integral height. */
void func_151162D4(CosineHeightRecord *record) {
    f32 amplitude;
    s32 speed;
    s16 previousHeight;
    f32 offset;

    previousHeight = (s32)((f32)record->height + record->offset);
    amplitude = (s16)(record->packed & 0xFFFF);
    speed = (record->packed >> 16) & 0xFFFF;
    offset = cosf((f32)(s32)record->phase * 0.0054931640625f) * amplitude;
    record->offset = offset;
    record->phase += (u32)speed * (u32)D_800BE9E4;
    record->delta = (s32)(((f32)record->height + offset) - (f32)previousHeight);
}

extern f32 D_800A2FB0, D_800A2FB4;

/* Apply the packed cosine amplitudes and phase steps, then publish both deltas. */
void func_151163C0(u8 *state) {
    f32 amplitude = (f32)((*(s32 *)(state + 0x3C)) & 0xFF);
    u32 firstStep = ((*(s32 *)(state + 0x3C)) >> 16) & 0xFF;
    u32 secondStep = ((*(s32 *)(state + 0x3C)) >> 24) & 0xFF;
    f32 angleAmplitude = (f32)(u32)(((*(s32 *)(state + 0x3C)) >> 8) & 0xFF) * 1.40625f;
    s16 previousY = *(s16 *)(state + 0x12);
    f32 previousAngle = *(f32 *)state;
    f32 angle;

    *(f32 *)(state + 0x18) = cosf((f32)*(s32 *)(state + 0x7C) * D_800A2FB0) * amplitude;
    angle = cosf((f32)*(s32 *)(state + 0x80) * D_800A2FB4) * angleAmplitude;
    *(f32 *)state = angle;
    *(u32 *)(state + 0x7C) += firstStep * (u32)D_800BE9E4;
    *(u32 *)(state + 0x80) += secondStep * (u32)D_800BE9E4;
    *(s16 *)(state + 0x5C) = *(s16 *)(state + 0x12) - previousY;
    *(f32 *)(state + 0x60) = angle - previousAngle;
}

s32 func_15116888(s32, s32, void *, void *);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1000F91C(u16, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_100111C8(u16);
extern f64 D_800A2FB8;
extern f32 D_800A2FC0, D_800A2FC4, D_800A2FC8, D_800A2FCC, D_800A2FD0;

typedef struct {
    u8 pad[16];
    s16 x, y, z;
    u8 pad16[38];
    union {s32 word; s16 high;} velocity;
    u8 pad40[15], flags, pad50[20];
    f32 speed;
    u8 pad68[12];
    u16 sound;
    u8 pad76[6];
    s32 scratch, timer;
} Motion1511650C;

/* Dampen the signed high half while preserving the fractional bits.
 * Sample speed after integration and use its sign to gate the sound. */
void func_1511650C(Motion1511650C *m, s32 flags, s32 id, f32 range) {
    s32 impulse, v, delta;
    f32 level;
    u32 volume;
    if (!(m->flags & 4)) impulse = 0;
    else impulse = func_15116888(m->x, m->z, &m->scratch, D_800CC2D0) >> 3;
    if ((flags & 1) && impulse < 0) impulse = 0;
    v = m->velocity.high;
    v += impulse;
    if (impulse) m->timer = 0;
    delta = v * D_800A2FB8;

    if (m->timer <= 0) {
        v += delta;
        if (v > 0) {
            if (--v <= 0) {
                if (!impulse) {
                    if (!m->timer) m->timer = 20;
                    else { m->timer = 0; v = 0; }
                } else v = 0;
            }
        } else if (v < 0) {
            if (++v >= 0) {
                if (!impulse) {
                    if (!m->timer) m->timer = 20;
                    else { m->timer = 0; v = 0; }
                } else v = 0;
            }
        }
    } else if (m->timer > 0) {
        if (v > 0) {
            v++;
            if ((m->timer -= D_800BE9E4) <= 0) m->timer = -1;
        } else {
            v--;
            if ((m->timer -= D_800BE9E4) <= 0) m->timer = -1;
        }
    }
    v = (u32)v << 16;
    m->velocity.word = (m->velocity.word & 0xFFFF) | v;
    func_1511515C((u8 *)m);
    if (id) {
        f32 pitchRange = range;
        level = fabsf(m->speed) * D_800A2FC0;
        if (level > 1.0f) level = 1.0f;
        volume = D_800A2FC4 * level + D_800A2FC8;
        level = level * pitchRange - 500.0f;
        if (!m->sound) {
            if (m->speed > D_800A2FCC)
                m->sound = func_10010F88(id, volume, level, 0, -1, m->x, m->y, m->z, 1000, 6000);
        } else if (m->speed > D_800A2FD0) {
            func_1000F91C(m->sound, volume, level, 0, -1, m->x, m->y, m->z, 200, 2000);
        } else {
            func_100111C8(m->sound);
            m->sound = 0;
        }
    }
}

#include "structs.h"
s32 func_150490A8(struct17 *);
f32 func_15048A40(u8);

/* Project the actor's speed onto the horizontal direction from an origin. */
s32 func_15116888(s32 originX, s32 originZ, void *unused, void *actor) {
    s32 actorX = (s32)*(f32 *)((u8 *)actor + 0x14);
    s32 actorZ = (s32)*(f32 *)((u8 *)actor + 0x1C);
    s32 deltaZ = (s32)((u32)actorZ - (u32)originZ);
    s32 facing;
    s32 angle;
    f32 scale;
    struct17 offset;
    f32 projected;
    offset.unk0 = (s32)((u32)actorX - (u32)originX);
    offset.unk8 = deltaZ;
    angle = func_150490A8(&offset);
    facing = *(u16 *)((u8 *)actor + 0x76);
    facing = 64 - (facing >> 8);
    facing -= angle;
    scale = func_15048A40((u8)facing);
    projected = *(f32 *)((u8 *)actor + 0x3C) * scale;
    return (s32)projected;
}

void func_15116924(s32 arg0) {
}

void func_15116930(u8 *arg0, u8 *arg1) {
    u8 value;
    u8 **owner_slot = (u8 **) (arg1 + 0x31C);

    if (*(arg0 + 0x4F) & 4) {
        value = *(arg0 + 0x73);

        if (!(value & 3)) {
            if (!(value & 4)) {
                if (*(*owner_slot + 0x57) == 1) {
                    *(arg0 + 0x73) = value & 0xFFFC;
                    *(arg0 + 0x73) |= 2;
                }
            }
        }
    }
}

/* Scene action 43 enables target tracking through bit 1 of the state byte. */
void func_15116984(u8 *actor) {
    if (actor[0x73] & 2) {
        func_151169B4(actor);
    }
}

typedef struct {
    s16 soundIds[4];
    s16 approachSound;
    s16 leadTicks;
} AngleSpringSound151172D8;
extern AngleSpringSound151172D8 D_80089260[];
/* Alternate update and stop sound fields use the same 12-byte table stride. */
extern s16 D_80089268[][6];
extern s16 D_80089264[][6];
void func_15116BAC(u8 *actor);
void func_15114D24(void *, s32, s32, s16, s16, s32);

/* Approach the three targets and retain each axis's signed displacement. */
void func_151169B4(u8 *actor) {
    s32 step;
    s32 selector;
    s32 i;
    s16 *pos;
    s32 *goal;
    s16 *delta;
    s32 sound;

    selector = *(s32 *)(actor + 0x3C) >> 10;
    if (*(s32 *)(actor + 0x7C) != *(s16 *)(actor + 0x10) ||
        *(s32 *)(actor + 0x80) != *(s16 *)(actor + 0x12) ||
        *(s32 *)(actor + 0x84) != *(s16 *)(actor + 0x14)) {
        if (selector && D_80089268[selector][0]) {
            func_15116BAC(actor);
            return;
        }
        step = *(s32 *)(actor + 0x3C) & 0xFFFF03FF;
        if (selector && !*(u16 *)(actor + 0x74)) {
            sound = D_80089260[selector].soundIds[0];
            if (sound) {
                func_15114D24(actor, sound, 24000, 2000, 4000, 0);
            }
        }
        step *= (u32)D_800BE9E4;
        step >>= 1;
        pos = (s16 *)(actor + 0x10);
        goal = (s32 *)(actor + 0x7C);
        delta = (s16 *)(actor + 0x5A);
        for (i = 0; i < 3; i++) {
            delta[i] = pos[i];
            if (pos[i] != goal[i]) {
                if (pos[i] > goal[i]) {
                    pos[i] -= step;
                    if (pos[i] < goal[i]) {
                        pos[i] = goal[i];
                    }
                } else {
                    pos[i] += step;
                    if (pos[i] > goal[i]) {
                        pos[i] = goal[i];
                    }
                }
            }
            delta[i] = pos[i] - delta[i];
        }
    } else {
        *(s16 *)(actor + 0x5A) = *(s16 *)(actor + 0x5C) = *(s16 *)(actor + 0x5E) = 0;
        if (*(u16 *)(actor + 0x74)) {
            if (selector && (sound = D_80089264[selector][0])) {
                func_15114D24(actor, sound, 24000, 2000, 4000, 4);
            }
            *(u16 *)(actor + 0x74) = 0;
        }
    }
}

/* Trigger the approach sound when the last axis reaches its lead distance. */
void func_15116BAC(u8 *actor) {
    s32 speed;
    s32 started;
    s32 selector = *(s32 *)(actor + 0x3C) >> 10;
    s32 step;
    s32 i;
    s16 *pos;
    s32 *goal;
    s16 *delta;
    s32 remaining;
    s32 farthest;
    s32 sound;

    started = 0;
    farthest = 0;
    speed = *(s32 *)(actor + 0x3C) & 0xFFFF03FF;
    if (selector && !*(u16 *)(actor + 0x74)) {
        sound = D_80089260[selector].soundIds[0];
        if (sound) {
            func_15114D24(actor, sound, 24000, 2000, 4000, 0);
            started = 1;
        }
    }
    step = (s32)(speed * (u32)D_800BE9E4) >> 1;
    pos = (s16 *)(actor + 0x10);
    goal = (s32 *)(actor + 0x7C);
    delta = (s16 *)(actor + 0x5A);
    for (i = 0; i < 3; i++) {
        delta[i] = pos[i];
        if (pos[i] != goal[i]) {
            if (pos[i] > goal[i]) {
                pos[i] -= step;
                remaining = pos[i] - goal[i];
                if (remaining < 0) {
                    pos[i] = goal[i];
                }
            } else {
                pos[i] += step;
                remaining = goal[i] - pos[i];
                if (remaining < 0) {
                    pos[i] = goal[i];
                }
            }
            if (remaining > farthest) {
                farthest = remaining;
            }
        }
        delta[i] = pos[i] - delta[i];
    }
    if (selector && (sound = D_80089260[selector].approachSound)) {
        farthest -= (s32)(D_80089260[selector].leadTicks * (u32)speed) >> 1;
        if (farthest <= 0 && (farthest > -step || started)) {
            func_15114D24(actor, sound, 24000, 2000, 4000, 0);
        }
    }
}

/* Approach three target angular velocities and wrap each updated angle once. */
void func_15116D7C(u8 *state) {
    f32 maxStep = (f32)*(s32 *)(state + 0x3C) * 0.00390625f;
    f32 ticks = (f32)D_800BE9E4;
    s32 offset = 0;
    f32 *angle = (f32 *)state;
    f32 *velocity = (f32 *)(state + 0x60);
    f32 *desired = (f32 *)(state + 0x7C);

    do {
        if (*desired != *velocity) {
            if (*velocity > *desired) {
                *velocity -= maxStep;
                if (*velocity < *desired) {
                    *velocity = *desired;
                }
            } else {
                *velocity += maxStep;
                if (*velocity > *desired) {
                    *velocity = *desired;
                }
            }
        }
        *angle += *velocity * ticks;
        if (*angle < 0.0f) {
            *angle += 360.0f;
        } else if (*angle >= 360.0f) {
            *angle -= 360.0f;
        }
        velocity++;
        desired++;
        angle++;
        offset += 4;
    } while (offset != 12);
}

typedef struct { u8 resource, count; } FrameSequence15116EA4;
typedef struct { s32 start, end; } FrameRange15116EA4;
typedef struct { s16 x, y, z; } FramePoint15116EA4;
typedef struct {
    u8 pad00[16];
    s16 x, y, z;
    u8 pad16[10];
    Vtx *buffers[2];
    u8 pad28[20];
    s32 parameters;
    u8 pad40[60];
    s32 goal;
    u8 *data;
    s32 phase;
} FrameActor15116EA4;
extern FrameSequence15116EA4 D_80089320[];
extern FrameRange15116EA4 D_8002AAD0[];
extern f32 D_800A2FD4;
s32 allocate_memory(s32, s32, s32, s32);
s32 func_10004514(s32, void *, u32, s32);

/* Load the packed frames on first use. The last frame interpolates with itself.
 * The record stores its Y and Z offsets in the opposite order to the vertices. */
void func_15116EA4(FrameActor15116EA4 *actor) {
    s32 size;
    u32 current;
    u32 stride;
    s32 vertices;
    FramePoint15116EA4 *a, *b;
    f32 frame, fraction;
    s32 phase;
    s32 resource;
    s32 count;
    s32 step;
    s32 index;

    index = actor->parameters & 0xFFFF;
    resource = D_80089320[index].resource;
    phase = actor->phase;
    count = D_80089320[index].count;
    step = actor->parameters >> 16;
    size = D_8002AAD0[resource].end - D_8002AAD0[resource].start;
    if (!actor->data) {
        actor->data = (u8 *)allocate_memory(size, 1, 2, 0);
        func_10004514(D_8002AAD0[resource].start, actor->data, size, 1);
    }
    frame = count * (phase * D_800A2FD4);
    current = (s32)frame;
    fraction = frame - (s32)current;
    if (current == count) {
        fraction = 1.0f;
        current--;
    }
    stride = (size / count) & ~1;
    vertices = stride / sizeof(FramePoint15116EA4);
    a = (FramePoint15116EA4 *)(actor->data + current * stride);
    if (count != current + 1) {
        b = (FramePoint15116EA4 *)(actor->data + (current + 1) * stride);
    } else {
        b = a;
    }
    for (index = 0; index < vertices; index++) {
        actor->buffers[D_800BE9C0][index].v.ob[0] = actor->x + (a[index].x + fraction * ((f32)b[index].x - a[index].x));
        actor->buffers[D_800BE9C0][index].v.ob[2] = actor->y + (a[index].z + fraction * ((f32)b[index].z - a[index].z));
        actor->buffers[D_800BE9C0][index].v.ob[1] = actor->z + (a[index].y + fraction * ((f32)b[index].y - a[index].y));
    }
    if (phase > actor->goal) {
        phase -= step;
        if (phase < actor->goal) phase = actor->goal;
    } else if (phase < actor->goal) {
        phase += step;
        if (phase > actor->goal) phase = actor->goal;
    }
    actor->phase = phase;
}

extern f32 D_800A2FD8;
f32 func_15048A70(f32 current, f32 target);

/* Integrate the wrapped target angle and damp its stored angular velocity. */
f32 func_151172D8(u8 *actor, f32 angle) {
    const u32 *controlWord = (const u32 *)(actor + 0x3C);
    f32 damping = *(f32 *)(actor + 0x7C);
    f32 acceleration = *(f32 *)(actor + 0x80);
    f32 velocity = *(f32 *)(actor + 0x84);
    f32 target;
    f32 difference;
    f32 magnitude;
    /* Decode the target and sound selector from one shared word read. */
    s32 selector = (s32)*controlWord;

    target = (f32)((s32)((u32)selector << 22) >> 22);

    if (angle != target || velocity != 0.0f) {
        /* Reuse the packed selector for its sound index, then its sound ID. */
        selector >>= 10;
        if (velocity == 0.0f && selector != 0) {
            selector = D_80089260[selector].soundIds[0];
            if (selector != 0) {
                func_15114D24(actor, selector, 24000, 200, 2500, 0);
            }
        }
        angle += velocity * (f32)D_800BE9E4;
        difference = func_15048A70(angle, target);
        /* Keep the signed error for settling and its magnitude for acceleration. */
        magnitude = fabsf(difference);
        if (difference > 0.0f) {
            velocity += magnitude * acceleration;
        } else {
            velocity -= magnitude * acceleration;
        }
        velocity *= damping;
        /* Acceleration is dead after integration; reuse its scalar for the threshold. */
        acceleration = D_800A2FD8;
        if (fabsf(difference) < acceleration && fabsf(velocity) < acceleration) {
            angle = target;
            velocity = 0.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        *(f32 *)(actor + 0x84) = velocity;
    }
    return angle;
}

void func_151174A0(u8 *arg0) {
    *(f32 *)(arg0 + 8) = func_151172D8(arg0, *(f32 *)(arg0 + 8));
}

void func_151174C8(u8 *arg0) {
    *(f32 *)(arg0 + 4) = func_151172D8(arg0, *(f32 *)(arg0 + 4));
}

void func_151174F0(u8 *arg0) {
    *(f32 *)(arg0 + 0) = func_151172D8(arg0, *(f32 *)(arg0 + 0));
}


/* Advance an angular spring and reflect its velocity when it crosses target. */
f32 func_15117518(u8 *actor, f32 angle) {
    f32 damping = *(f32 *)(actor + 0x7C);
    f32 acceleration = *(f32 *)(actor + 0x80) * (f32)D_800BE9E4;
    s32 selector = *(s32 *)(actor + 0x3C);
    f32 velocity = *(f32 *)(actor + 0x84);
    f32 target = (f32)((s32)((u32)selector << 22) >> 22);
    struct { f32 before, after; } error;

    if (angle != target || velocity != 0.0f) {
        selector >>= 10;
        if (velocity == 0.0f && selector != 0) {
            selector = D_80089260[selector].soundIds[0];
            if (selector != 0) {
                func_15114D24(actor, selector, 24000, 200, 2500, 0);
            }
        }
        error.before = func_15048A70(angle, target);
        angle += velocity * (f32)D_800BE9E4;
        error.after = func_15048A70(angle, target);
        if ((error.after <= 0.0f && error.before > 0.0f) ||
            (error.after >= 0.0f && error.before < 0.0f)) {
            angle = target;
            error.after = 0.0f;
            velocity = -damping * velocity;
        } else if (error.after > 0.0f) {
            velocity += acceleration;
        } else {
            velocity -= acceleration;
        }
        if (fabsf(error.after) < 2.0f && fabsf(velocity) < 1.0f) {
            angle = target;
            velocity = 0.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        *(f32 *)(actor + 0x84) = velocity;
    }
    return angle;
}

void func_15117770(u8 *arg0) {
    *(f32 *)(arg0 + 0) = func_15117518(arg0, *(f32 *)(arg0 + 0));
}

void func_15117798(u8 *arg0) {
    *(f32 *)(arg0 + 8) = func_15117518(arg0, *(f32 *)(arg0 + 8));
}

void func_15104A80(struct131 *record);

/* Lower the scene record, hold it at the limit, then return to its saved height. */
void func_151177C0(u8 *record) {
    s32 distance = 40;
    s32 speed = 3;
    s32 release = 0;
    void (*onLimit)(struct131 *) = NULL;
    s32 mode = record[0x73] & 3;
    s32 locked = record[0x73] & 4;
    s32 origin;
    s16 lower;

    if (*(u16 *)(record + 0x54) == 0x800B && D_800BE9F0 == 12) {
        distance = 34;
    } else if (D_800BE9F0 == 49) {
        distance = 20;
        release = 1;
    } else if (D_800BE9F0 == 10) {
        distance = 20;
        release = 1;
    } else if (D_800BE9F0 == 52) {
        distance = 10;
        release = 1;
        speed = 6;
        onLimit = func_15104A80;
    } else if (*(u16 *)(record + 0x54) == 4) {
        distance = 15;
    }
    if (!*(s32 *)(record + 0x7C)) {
        *(s32 *)(record + 0x7C) = *(s16 *)(record + 0x12) | 0x80000000;
    }
    origin = *(s32 *)(record + 0x7C) & 0xFFFF;
    origin = (s16)origin;
    if (mode == 3) {
        lower = origin - distance;
        if (lower != *(s16 *)(record + 0x12)) {
            *(s16 *)(record + 0x12) = lower;
        }
        if (release && !(record[0x4F] & 4) && !locked) {
            mode = 1;
        }
    } else if (mode == 0) {
        if ((s16)(origin - distance) != *(s16 *)(record + 0x12)) {
            *(s16 *)(record + 0x12) = origin;
        }
    } else if (mode == 2) {
        lower = origin - distance;
        *(s16 *)(record + 0x12) -= speed;
        if (*(s16 *)(record + 0x12) <= lower) {
            *(s16 *)(record + 0x12) = lower;
            mode = 3;
            if (onLimit) {
                onLimit((struct131 *)record);
            }
        }
    } else if (mode == 1) {
        *(s16 *)(record + 0x12) += 3;
        if (*(s16 *)(record + 0x12) >= origin) {
            *(s16 *)(record + 0x12) = origin;
            mode = 0;
        }
    }
    record[0x73] &= 0xFFFC;
    record[0x73] |= mode;
}

typedef struct {
    f32 angle[3];
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0x26];
    s32 parameters;
    u8 pad40[15], flags, pad50[0x23], mode;
    u8 pad74[8];
    s32 originXY, originZ, hold;
} Travel151179BC;
extern f32 D_800A2FDC, D_800A2FE0, D_800A2FE4, D_800A2FE8, D_800A2FEC, D_800A2FF0;
s32 func_150AD9A0(s32, s32, s32);

/* Cache the origin once. The sign bit marks a valid origin even when Z is zero.
 * Mode 2 extends, mode 3 holds, mode 1 retracts and mode 0 restores the origin. */
void func_151179BC(Travel151179BC *actor) {
    s16 x, y, z;
    s16 limit;
    s32 distance, target;
    s32 deltaX, deltaY;
    s32 mode;
    s32 duration;
    f32 cx, sx, cy, sy, cz, sz;

    mode = actor->mode & 3;
    limit = (actor->parameters >> 16) & 0xFFFF;
    duration = actor->parameters & 0xFFFF;
    if (!actor->originZ) {
        actor->originXY = (actor->x & 0xFFFF) | ((u32)actor->y << 16);
        actor->originZ = actor->z | 0x80000000;
    }
    x = actor->originXY & 0xFFFF;
    y = actor->originXY >> 16;
    z = actor->originZ & 0xFFFF;
    if (!mode) {
        actor->x = x;
        actor->y = y;
        actor->z = z;
        return;
    }
    deltaX = x - actor->x;
    deltaY = y - actor->y;
    distance = func_150AD9A0(deltaX, deltaY, z - actor->z);
    if (mode == 3) {
        target = limit < 0 ? -limit : limit;
        if (duration && !(actor->flags & 4) && !(actor->mode & 4)) {
            if (actor->hold > D_800BE9E4) {
                actor->hold -= D_800BE9E4;
            } else {
                mode = 1;
            }
        } else {
            actor->hold = duration;
        }
    } else if (mode == 2) {
        target = distance + 6;
        if (target >= (limit < 0 ? -limit : limit)) {
            mode = 3;
            target = limit < 0 ? -limit : limit;
            actor->hold = duration;
        }
    } else if (mode == 1) {
        if (distance < 3) {
            target = 0;
            mode = 0;
        } else {
            target = distance - 3;
        }
    }
    if (distance != target) {
        cx = cosf(actor->angle[0] * D_800A2FDC);
        sx = sinf(actor->angle[0] * D_800A2FE0);
        cy = cosf(actor->angle[1] * D_800A2FE4);
        sy = sinf(actor->angle[1] * D_800A2FE8);
        cz = cosf(actor->angle[2] * D_800A2FEC);
        sz = sinf(actor->angle[2] * D_800A2FF0);
        if (limit < 0) {
            target = -target;
        }
        actor->x = x + target * (cx * sy * cz + sx * sz);
        actor->y = y + target * (cx * sy * sz - sx * cz);
        actor->z = z + target * cx * cy;
    }
    actor->mode &= ~3;
    actor->mode |= mode;
}

/* Scene actions 1 and 72 can require an eligible owner before activation. */
/* Retail consumes a0 and a1. Native calls use the dispatcher's full prototype. */
#if defined(__sgi) && !defined(__GNUC__)
void func_15117D3C(u8 *record, u8 *actor) {
#else
void func_15117D3C(u8 *record, u8 *actor, u8 *records) {
#endif
    s32 parameter = *(s32 *)(record + 0x3C) & 0xFFFF;
    s32 state;

    if (*(s32 *)actor == 1 && (record[0x4F] & 4)) {
        state = record[0x73];
        if (!(state & 3) && !(state & 4)) {
            if (!parameter || (*(u8 **)(actor + 0x31C))[0x57] == 1) {
                record[0x73] = state & 0xFFFC;
                record[0x73] |= 2;
            }
        }
    }
}

typedef struct {
    f32 angleX, angleY;
    u8 retained08[8];
    s16 position[3];
    u8 retained16[0x3E];
    u16 type;
    u8 retained56[2];
} TransformState15117DA4;
extern f32 D_800A2FF4, D_800A2FF8, D_800A2FFC;
void func_1511F31C(u8 *object);
/* Rotate the local vector around two actor angles and add its position. */
void func_15117DA4(TransformState15117DA4 *record, f32 x, f32 y, f32 z, f32 out[3]) {
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 oldZ;
    f32 oldX;
    f32 translationZ;

    if (record->type == 0x8006 && D_800BE9F0 == 0x35) {
        record = (TransformState15117DA4 *)func_151149AC(0xFD);
        func_1511F31C((u8 *)record);
        x = 0.0f;
        y = D_800A2FF4;
        z = 0.0f;
    }
    angle = record->angleX * D_800A2FF8;
    sine = sinf(angle);
    cosine = cosf(angle);
    out[0] = x;
    out[1] = y * cosine - z * sine;
    out[2] = y * sine + z * cosine;

    angle = record->angleY * D_800A2FFC;
    sine = sinf(angle);
    cosine = cosf(angle);
    oldX = out[0];
    oldZ = out[2];
    out[0] = oldZ * sine + oldX * cosine;
    out[2] = oldZ * cosine + (-oldX) * sine;
    oldX = (f32)record->position[0] + ((volatile f32 *)out)[0];
    oldZ = ((volatile f32 *)out)[2];
    out[0] = oldX;
    out[1] += (f32)record->position[1];
    translationZ = (f32)record->position[2];
    out[2] = oldZ + translationZ;
}


extern s8 D_8008FD8C;
extern f32 D_800A3000, D_800A3108, D_800A310C, D_800A3110, D_800A3114;
extern f32 D_800A3118, D_800A311C, D_800A3120, D_800A3124, D_800A3128;
extern f32 D_800A312C, D_800A3130, D_800A3134;
void func_15060A30(s32, struct127 *);

typedef struct {
    TransformState15117DA4 transform;
    u8 pad58[0x1B], flags;
    u16 sound;
    u8 pad76[6];
    s32 packed;
    f32 acceleration, speed;
} PivotLift;

#define PIVOT_LINK(p) ((u8 *)(p)->unk31C)
#define PIVOT_COORD(p, n) (*(s16 *)(PIVOT_LINK(p) + 0x6C + (n) * 2))
#define PIVOT_SCALE(n) (*(f32 *)((u8 *)actor + 0x2C + (n) * 4))

void func_15117F3C(PivotLift *actor) {
    f32 limit;
    s32 i;
    f32 speed, acceleration;
    f32 dx, dy, dz, distance;
    struct127 *candidate;
    s32 hold;
    s32 sound = 1208;
    f32 radiusSquared;
    u8 *link;
    struct127 *player;
    s32 framePad6C;
    f32 x, y, z;
    f32 point[3];
    s32 framePad50;
    s32 mode = actor->flags & 3;
    s32 active;
    s32 alternate = actor->flags & 4;
    s32 timer;
    u8 framePad34[12];

    limit = 40.0f;
    radiusSquared = D_800A3000;
    hold = actor->flags & 8;
    /* Category selects the scaled attachment point, angle limit and capture radius. */
    switch (D_800BE9F0) {
        case 1:
        case 41:
            x = -13.0f;
            y = 76.0f;
            z = 354.0f;
            radiusSquared = D_800A3108;
            break;
        case 11:
            x = 70.0f;
            y = 120.0f;
            z = D_800A310C;
            sound = 1210;
            hold = 8;
            break;
        case 23:
            x = 0.0f;
            y = 125.0f;
            z = 322.0f;
            break;
        case 40:
            limit = 55.0f;
            x = 0.0f;
            y = 99.0f;
            z = 168.0f;
            hold = 8;
            break;
        case 53:
            limit = 20.0f;
            x = 0.0f;
            y = -328.0f;
            z = D_800A3110;
            break;
        case 47:
            limit = 90.0f;
            radiusSquared = D_800A3114;
            x = 0.0f;
            y = 61.0f;
            z = 104.0f;
            hold = 8;
            break;
        case 60:
            limit = 30.0f;
            radiusSquared = D_800A3118;
            x = 22.0f;
            y = 13.0f;
            z = D_800A311C;
            hold = 8;
            break;
        case 65:
            limit = 45.0f;
            if (alternate == 4) radiusSquared = -1.0f;
            x = 0.0f;
            y = 25.0f;
            z = 336.0f;
            hold = 8;
            break;
        case 64:
            limit = 45.0f;
            x = 0.0f;
            y = 47.0f;
            z = 72.0f;
            hold = 8;
            radiusSquared = D_800A3120;
            break;
        default:
            return;
    }
    x *= PIVOT_SCALE(0);
    y *= PIVOT_SCALE(1);
    z *= PIVOT_SCALE(2);
    radiusSquared *= PIVOT_SCALE(2) * PIVOT_SCALE(2);
    if (!actor->packed) {
        actor->packed = 2;
        if (mode == 3) actor->transform.angleX = limit;
    }
    timer = (actor->packed >> 8) & 255;
    active = actor->packed & 1;
    acceleration = actor->acceleration;
    speed = actor->speed;
    func_15117DA4(&actor->transform, x, y, z, point);
    player = NULL;
    if (mode != 3 && mode != 1) {
        for (i = 0; i < D_8008FD8C; i++) {
            candidate = &D_800CC2D0[i];
            if (((u8 *)candidate)[0x65]) continue;
            if (((u8 *)candidate)[0x104]) continue;
            if (PIVOT_LINK(candidate)[0x17]) continue;
            if (PIVOT_LINK(candidate)[0x27]) continue;
            if (PIVOT_LINK(candidate)[0x6B] >= 4) continue;
            if (candidate->y_position + 40 < point[1]) {
                dy = candidate->y_position + *(s16 *)((u8 *)candidate + 0xE6) - point[1];
                dz = candidate->z_position - point[2];
                dx = candidate->x_position - point[0];
                distance = dz * dz + (dx * dx + dy * dy);
                if (distance < radiusSquared) {
                    player = candidate;
                    break;
                }
            }
        }
    }
    /* During motion an existing player link survives leaving the capture radius. */
    if (!player && mode == 2) {
        for (i = 0; i < D_8008FD8C; i++) {
            if (PIVOT_LINK(&D_800CC2D0[i])[0x6B]) {
                player = &D_800CC2D0[i];
                break;
            }
        }
    }
    if (player || mode == 2) {
        if (player && !active) func_15060A30(363, player);
        if (!alternate) {
            mode = 2;
            if (!active) {
                acceleration = 0.0f;
                timer = 50;
                active++;
            }
            if (player) {
                if (timer) PIVOT_LINK(player)[0x6B] = 1;
                else PIVOT_LINK(player)[0x6B] = 2;
            }
            if (timer) {
                if (D_800BE9E4 < timer) timer -= D_800BE9E4;
                else timer = 0;
            } else {
                speed += acceleration;
                if (speed > 30) speed = 30;
                acceleration += D_800A3124;
                if (acceleration > D_800A3128 && !actor->sound) {
                    func_15114D24((u8 *)actor, sound, 32000, 1500, 3500, 0);
                }
                actor->transform.angleX += speed;
                if (actor->transform.angleX >= limit) {
                    actor->transform.angleX = limit;
                    mode = 3;
                    active = 0;
                    speed = 0.0f;
                    acceleration = 0.0f;
                    func_15114D24((u8 *)actor, 20, 32000, 1500, 3500, 4);
                    if (player) PIVOT_LINK(player)[0x6B] = 0;
                }
            }
            if (player) {
                func_15117DA4(&actor->transform, x, y, z, point);
                PIVOT_COORD(player, 0) = point[0];
                PIVOT_COORD(player, 1) = point[1];
                PIVOT_COORD(player, 2) = point[2];
            }
        } else if (player && (link = PIVOT_LINK(player)) != NULL) {
            if (!active && !link[0x6B]) {
                timer = 50;
                active++;
            }
            if (timer) link[0x6B] = 3;
            else if (link[0x6B] == 3) {
                link[0x6B] = 4;
                active = 0;
            }
            if (timer) {
                if (D_800BE9E4 < timer) timer -= D_800BE9E4;
                else timer = 0;
            }
        }
        /* Retail publishes the point again after the normal path, and once for alternate lifts. */
        if (player && PIVOT_LINK(player)) {
            func_15117DA4(&actor->transform, x, y, z, point);
            PIVOT_COORD(player, 0) = point[0];
            PIVOT_COORD(player, 1) = point[1];
            PIVOT_COORD(player, 2) = point[2];
        }
    } else if (!hold || mode == 1) {
        if (actor->transform.angleX > 0.0f) {
            if (!active) {
                acceleration = D_800A312C;
                active++;
            }
            mode = 1;
            speed += D_800A3130;
            if (speed > 30) speed = 30;
            acceleration += D_800A3134;
            actor->transform.angleX -= speed;
            if (actor->transform.angleX <= 0.0f) {
                actor->transform.angleX = 0.0f;
                active = 0;
                mode = 0;
                acceleration = 0.0f;
                speed = 0.0f;
            }
        }
        if (player) PIVOT_LINK(player)[0x6B] = 0;
    }
    actor->flags &= ~3;
    actor->flags |= mode;
    /* Preserve bits 1 through 7. The next byte stores the remaining delay. */
    actor->packed &= 0xFE;
    actor->packed |= timer << 8;
    actor->packed |= active;
    actor->acceleration = acceleration;
    actor->speed = speed;
    ((u8 *)actor)[0x4F] &= ~0x60;
    if (mode == 2 || (mode == 0 && timer)) ((u8 *)actor)[0x4F] |= 0x20;
    else ((u8 *)actor)[0x4F] |= 0;
}

#undef PIVOT_SCALE
#undef PIVOT_COORD
#undef PIVOT_LINK


void func_1511896C(register u8 *arg0) {
    func_151189AC(arg0, 0);
}

void func_1511898C(register u8 *arg0) {
    func_151189AC(arg0, 3);
}

extern f32 D_800A3138, D_800A313C, D_800A3140, D_800A3144;
void func_1000E75C(s32 value);
void func_15173C90(s32 value, s32 index, s32 limit);
void func_1511F990(u8 *record, s32 action);
extern u8 D_800BE9B4;
void func_1518804C(s32 index, f32 value);
void func_15173C60(s32 value, s32 index);

void func_151189AC(u8 *actor, s32 action) {
    f32 velocity, target, angle, difference, damping, speed;
    s32 phaseOrChannel, channel, extent, soundSetOrValue;
    s32 sound = 0;
    s32 slow = 0;
    f32 weight;

    func_1511F990(actor, action);
    /* Phases 0 and 3 hold the endpoints. Phases 1 and 2 spring toward them. */
    phaseOrChannel = actor[0x73] & 3;
    soundSetOrValue = ((s32) * (u32 *)(actor + 60) & 0xfc00) >> 10;
    extent = (s32)(*(u32 *)(actor + 60) << 22) >> 22;

    target = extent;
    angle = *(f32 *)(actor + 4);
    velocity = *(f32 *)(actor + 132);
    if (phaseOrChannel == 0 || phaseOrChannel == 1) {
        target = 0.0f;
        if (phaseOrChannel == 1 && (actor[0x73] & 4))
            slow = 1;
    }
    if (phaseOrChannel == 0 || phaseOrChannel == 3) {
        angle = target;
        velocity = 0.0f;
    }
    if (angle != target || velocity != 0.0f) {
        if (*(f32 *)(actor + 124) == 0.0f) {
            if (slow)
                *(f32 *)(actor + 124) = D_800A3138;
            else
                *(f32 *)(actor + 124) = D_800A313C;
        }
        damping = *(f32 *)(actor + 124);
        if (*(f32 *)(actor + 128) == 0.0f) {
            if (slow)
                *(f32 *)(actor + 128) = D_800A3140;
            else
                *(f32 *)(actor + 128) = D_800A3144;
        }
        speed = *(f32 *)(actor + 128);
        if (velocity == 0.0f) {
            if (target == 0.0f)
                sound = D_80089260[soundSetOrValue].soundIds[1];
            else
                sound = D_80089260[soundSetOrValue].soundIds[0];
        }
        angle += velocity;
        difference = func_15048A70(angle, target);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * damping;
            if (fabsf(velocity) < 1.0f) {
                velocity = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    phaseOrChannel = 0;
                    sound = D_80089260[soundSetOrValue].soundIds[3];
                } else {
                    phaseOrChannel = 3;
                    sound = D_80089260[soundSetOrValue].soundIds[2];
                }
            } else {
                speed *= 0.5f;
                *(f32 *)(actor + 128) = speed;
            }
        } else if (difference > 0.0f) {
            velocity += speed;
            if (velocity > 5.0f)
                velocity = 5.0f;
        } else {
            velocity -= speed;
            if (velocity < -5.0f)
                velocity = -5.0f;
        }
        if ((difference < 0 ? -difference : difference) > 30.0f && difference * velocity < 0.0f)
            velocity = 0.0f;
        if (angle < -180.0f)
            angle += 360.0f;
        else if (angle >= 180.0f)
            angle -= 360.0f;
        actor[0x73] &= ~3;
        actor[0x73] |= phaseOrChannel;
        if (sound)
            func_15114D24(actor, sound, 24000, 2500, 4500, 0);
    }
    *(f32 *)(actor + 132) = velocity;
    if (D_800BE9B4 || angle != *(f32 *)(actor + 4)) {
        /* A blocked turn keeps the old angle for output without undoing velocity. */
        if (D_800C35EA == 1 && func_15022B08((actor - D_800DBEF4) / 160, 0))
            angle = *(f32 *)(actor + 4);
        else
            *(f32 *)(actor + 4) = angle;
        channel = (*(s32 *)(actor + 60) >> 24) & 255;
        if (D_800BE9F0 == 2) {
            func_1000E75C(255.0f - fabsf((angle - (f32)extent) * 255.0f / (f32)extent));
        } else if (channel) {
            weight = 1.0f - fabsf((fabsf(angle) - (extent < 0 ? -extent : extent)) / (f32)extent);
            phaseOrChannel = channel - 1;
            func_1518804C(phaseOrChannel, weight);
            soundSetOrValue = weight * 255.0f;
            func_15173C60(soundSetOrValue, phaseOrChannel);
            if (D_800BE9F0 == 1 && phaseOrChannel == 0)
                func_15173C90(soundSetOrValue, 0, 248);
        }
    }
}

extern f32 D_800A3148, D_800A314C, D_800A3150, D_800A3154, D_800A3158;
void func_151669A0(s32 x, s32 y, s32 z, f32 scale, u8 selector, s32 category);

/* Reflect the angular velocity at either endpoint and update the selected channel. */
void func_15118F24(u8 *actor) {
    f32 velocity;
    f32 target;
    f32 angle;
    f32 difference;
    f32 damping;
    f32 speed;
    s32 phase;
    s32 channel;
    s32 extent;
    f32 weight;

    func_1511F990(actor, 1);
    /* Phases 0 and 3 lock the actor to the start and end respectively. */
    phase = actor[0x73] & 3;
    extent = *(s16 *)(actor + 0x3E);
    target = (f32)extent;
    angle = *(f32 *)(actor + 8);
    velocity = *(f32 *)(actor + 0x84);
    if (phase == 0 || phase == 1) {
        target = 0.0f;
    }
    if (phase == 0 || phase == 3) {
        angle = target;
        velocity = 0.0f;
    }
    if (angle != target || velocity != 0.0f) {
        if (*(f32 *)(actor + 0x7C) == 0.0f) {
            *(f32 *)(actor + 0x7C) = D_800A3148;
        }
        damping = *(f32 *)(actor + 0x7C);
        if (*(f32 *)(actor + 0x80) == 0.0f) {
            *(f32 *)(actor + 0x80) = D_800A314C;
        }
        if (angle > 90.0f) {
            speed = *(f32 *)(actor + 0x80) * (180.0f - angle);
        } else {
            speed = *(f32 *)(actor + 0x80) * angle;
        }
        if (velocity == 0.0f) {
            if (target == 0.0f) {
                speed += D_800A3150;
            } else {
                func_10010F88(0x4BA, 24000, 0, 0, 0, *(s16 *)(actor + 0x10),
                              *(s16 *)(actor + 0x12), *(s16 *)(actor + 0x14), 200, 2500);
                speed += D_800A3154;
            }
        }
        angle += velocity;
        difference = func_15048A70(angle, target);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * damping;
            if (fabsf(velocity) < *(f32 *)(actor + 0x80) * D_800A3158) {
                velocity = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    phase = 0;
                } else {
                    phase = 3;
                    func_10010F88(0x4BB, 24000, 0, 0, 0, *(s16 *)(actor + 0x10),
                              *(s16 *)(actor + 0x12), *(s16 *)(actor + 0x14), 200, 2500);
                }
            } else {
                *(f32 *)(actor + 0x80) *= 0.5f;
            }
            func_151669A0(*(s16 *)(actor + 0x10), *(s16 *)(actor + 0x12),
                          *(s16 *)(actor + 0x14), 0.15f, 255, 0);
        } else if (difference > 0.0f) {
            velocity += speed;
            if (velocity > 10.0f) velocity = 10.0f;
        } else {
            velocity -= speed;
            if (velocity < -10.0f) velocity = -10.0f;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        actor[0x73] &= ~3;
        actor[0x73] |= phase;
    }
    *(f32 *)(actor + 0x84) = velocity;
    if (D_800BE9B4 != 0 || angle != *(f32 *)(actor + 8)) {
        /* The phase is stored. Reuse its local for the one-based channel. */
#if defined(__sgi) && !defined(__GNUC__)
        phase = (*(s32 *)(actor + 0x3C) >> 24) & 0xFF;
#else
        /* Native actors store the signed extent separately at 0x3E. */
        phase = actor[0x3C];
#endif
        *(f32 *)(actor + 8) = angle;
        if (phase != 0 && extent != 0) {
            channel = phase - 1;
            weight = 1.0f - fabsf((angle - extent) / extent);
            func_1518804C(channel, weight);
            func_15173C60((s32)(weight * 255.0f), channel);
        }
    }
}

void func_151193AC(u8 *arg0, u8 *arg1) {
    if (*(s32 *) arg1 == 1) {
        if (*(arg1 + 0x65) == 0) {
            u8 temp_v0 = *(arg0 + 0x73);

            if (!(temp_v0 & 3)) {
                if (!(temp_v0 & 4)) {
                    *(arg0 + 0x73) = temp_v0 & 0xFFFC;
                    *(arg0 + 0x73) |= 2;
                }
            }
        }
    }
}

/* Approach the scaled signed halfword target and mark an already reached target. */
void func_151193F4(u8 *record) {
    s32 step;
    s32 scale;
    s32 origin;
    s32 rate;
    s32 target;
    s32 current;
    s32 difference;

    if (*(s32 *)(record + 0x84) == 0) {
        current = *(s16 *)(record + 0x12);
        *(s32 *)(record + 0x84) = current | 0x80000000;
    }
    step = *(s32 *)(record + 0x7C);
    if (step != 0) {
        scale = *(s32 *)(record + 0x80);
        origin = *(s32 *)(record + 0x84);
        origin = (s16)origin;
        rate = (*(s32 *)(record + 0x3C) >> 16) & 0xFFFF;
        current = *(s16 *)(record + 0x12);
        record[0x73] &= ~3;
        target = (s32)((u32)rate * (u32)scale) / 256 + origin;
        if (target != current) {
            difference = current - target;
            if (difference < 0) {
                if (-difference < step) {
                    *(s16 *)(record + 0x12) = target;
                } else {
                    *(s16 *)(record + 0x12) = (u32)current + (u32)step;
                }
            } else {
                if (difference < step) {
                    *(s16 *)(record + 0x12) = target;
                } else {
                    *(s16 *)(record + 0x12) = (u32)current - (u32)step;
                }
            }
            record[0x73] |= 0;
        } else {
            record[0x73] |= 3;
        }
    }
}

/* Propagate a group through connected mesh vertices beyond the XZ threshold.
 * A vertex command establishes the base before triangle commands use it.
 */
void func_151194D4(u8 *mesh, s16 *position, s32 squared_threshold, s32 group) {
    Gfx *commands = *(Gfx **)(mesh + 0x1C);
    u32 packed;
    u32 vertex_base;
    u32 indices;
    u32 i;
    s32 found;
    Vtx *vertex;

    while (((s8 *)commands)[0] != -0x21) {
        switch (((s8 *)commands)[0]) {
        case 1:
            vertex_base = commands->words.w1;
            vertex_base = (vertex_base & 0xFFFFFFU) >> 4;
            break;
        case 5:
            packed = commands->words.w1;
            found = 0;
            indices = packed;
            for (i = 0; i < 3U; i++) {
                vertex = &(*(Vtx **)(mesh + 0x28))[(indices & 0xFF) / 10U + vertex_base];
                if ((vertex->v.ob[0] == position[0]) &&
                    (vertex->v.ob[1] == position[1]) &&
                    (vertex->v.ob[2] == position[2])) {
                    found = 1;
                    vertex->v.flag = (u16)group;
                } else {
                    /* Retail repeats a matching probe; only mismatches advance. */
                    indices >>= 8;
                }
            }
            if (found != 0) {
                indices = packed;
                i = 0;
                do {
                    vertex = &(*(Vtx **)(mesh + 0x28))[(indices & 0xFF) / 10U + vertex_base];
                    if ((vertex->v.flag == 0) &&
                        (squared_threshold < (s32)((u32)(vertex->v.ob[0] * vertex->v.ob[0]) +
                                                  (u32)(vertex->v.ob[2] * vertex->v.ob[2])))) {
                        vertex->v.flag = (u16)group;
                        func_151194D4(mesh, vertex->v.ob, squared_threshold, group);
                    }
                    i++;
                    indices >>= 8;
                } while (i != 3U);
            }
            break;
        }
        commands++;
    }
}

extern f32 D_800A315C;
f32 func_150489B0(u8 angle);

/* Group connected vertices, then rotate XZ positions by each group's centroid angle. */
void func_151196D4(u8 *mesh) {
    Vtx *vertices;
    Vtx *cursor;
    s32 index;
    s32 group;
    s32 threshold;
    s32 pointX;
    s32 pointZ;
    s32 x;
    s32 z;
    s32 angle;
    u8 inverseAngle;
    f32 sine;
    f32 cosine;
    f32 scale;
    f32 oldX;
    f32 oldZ;

    threshold = 100;
    cursor = *(Vtx **)(mesh + 0x28);
    if (*(u16 *)(mesh + 0x54) == 0x21 || *(u16 *)(mesh + 0x54) == 0x22) {
        threshold = 400;
    }
    *(s32 *)(mesh + 0x84) = 1;
    group = 0;
    for (index = 0; index < *(u16 *)(mesh + 0x16); index++, cursor++) {
        if (cursor->v.flag == 0) {
            pointX = cursor->v.ob[0];
            pointZ = cursor->v.ob[2];
            if (threshold < (s32)((u32)(pointZ * pointZ) + (u32)(pointX * pointX))) {
                group++;
                cursor->v.flag = group;
                func_151194D4(mesh, cursor->v.ob, threshold, group);
            }
        }
    }
    if (group != 0) {
        scale = D_800A315C;
        do {
            vertices = *(Vtx **)(mesh + 0x28);
            x = 0;
            z = 0;
            for (index = 0, cursor = vertices;
                 index < *(u16 *)(mesh + 0x16); index++, cursor++) {
                if (cursor->v.flag == group) {
                    x = (s32)((u32)x + (u32)cursor->v.ob[0]);
                    z = (s32)((u32)z + (u32)cursor->v.ob[2]);
                }
            }
            if (x != 0 || z != 0) {
                cursor = vertices;
                angle = (u8)(s32)(func_150484A0((f32)x, (f32)z) * scale);
                if (group < angle) {
                    inverseAngle = -angle;
                    sine = func_15048A40(inverseAngle);
                    cosine = func_150489B0(inverseAngle);
                    for (index = 0;
                         index < *(u16 *)(mesh + 0x16); index++, cursor++) {
                        if (cursor->v.flag == group) {
                            oldZ = cursor->v.ob[2];
                            oldX = cursor->v.ob[0];
                            cursor->v.flag = (((group - 1) & 3) << 8) | angle;
                            cursor->v.ob[0] = (s32)(oldZ * sine + oldX * cosine);
                            cursor->v.ob[2] = (s32)(oldZ * cosine - oldX * sine);
                        }
                    }
                }
            }
            group--;
        } while (group != 0);
    }
}

extern f32 D_800A3160, D_800A3164, D_800A3168, D_800A316C, D_800BE9A4;
s32 func_151EF610(void);
u8 *func_1505EFD0(s32);

typedef struct {
    f32 sine, cosine;
} MeshBendPair;

typedef struct {
    u8 pad00[4];
    f32 rotation;
    u8 pad08[8];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Vtx *buffers[2], *base;
    f32 scaleX, scaleY, scaleZ;
    u8 pad38[0x44];
    s32 state;
    f32 phase;
    s32 initialized;
} MeshBend19938;

/* Bend each group in Y/Z, then undo the per-group X/Z rotation into the active buffer. */
void func_15119938(MeshBend19938 *mesh) {
    Vtx *dst = mesh->buffers[D_800BE9C0];
    Vtx *src = mesh->base;
    s32 rotation, i;
    u8 angle;
    u8 *player;
    MeshBendPair *group;
    f32 px, py, pz, sx, sy, sz;
    f32 x, y, z, sine;
    MeshBendPair bend[4];
    f32 cosine;
    f32 groupSin, groupCos;

    px = mesh->x;
    py = mesh->y;
    pz = mesh->z;
    sx = mesh->scaleX;
    sy = mesh->scaleY;
    sz = mesh->scaleZ;
    rotation = mesh->rotation * D_800A3160;
    if (!mesh->initialized) {
        func_151196D4((u8 *)mesh);
    }
    /* States above 1024 relax toward a target bend. 1056 holds its target. */
    if (mesh->state >= 1024) {
        mesh->phase += (mesh->state - 1024 - mesh->phase) * D_800A3164 * D_800BE9A4;
        if (mesh->state != 1056 && --mesh->state == 1024) {
            mesh->state = 0;
            mesh->phase = 0.0f;
        }
    } else {
        mesh->phase += (0.01953125f + 0.00390625f * (func_151EF610() % 6)) * D_800BE9A4;
        mesh->state -= func_151EF610() % 3;
        if (mesh->state < 20) {
            mesh->state = 236;
        }
    }
    for (i = 0; i < 4; i++) {
        if (mesh->state >= 1024) {
            bend[i].sine = func_15048A40(mesh->phase);
            bend[i].cosine = func_150489B0(mesh->phase);
        } else {
            y = mesh->phase * D_800A3168 - D_800A316C * i;
            if (y <= 0.0f) {
                y = 5.0f;
            } else {
                sine = func_15048A40(mesh->state >> 1);
                y = sinf(y) * (sine + sine) + 5.0f;
            }
            angle = y;
            bend[i].sine = func_15048A40(angle);
            bend[i].cosine = func_150489B0(angle);
        }
    }
    /* Proximity changes the next frame. This frame already has its four angle pairs. */
    if (mesh->state != 1056) {
        player = func_1505EFD0(0);
        if (player != NULL) {
            x = *(f32 *)(player + 20) - mesh->x;
            y = *(f32 *)(player + 24) - mesh->y;
            z = *(f32 *)(player + 28) - mesh->z;
            if (x * x + y * y + z * z < 3072.0f) {
                if ((*(u8 **)(player + 796))[87] == 1) {
                    mesh->state = 1056;
                } else {
                    mesh->state = 1055;
                }
            }
        }
    }
    for (i = 0; i < mesh->count; i++, dst++, src++) {
        if (src->v.flag != 0) {
            sine = func_15048A40(src->v.flag + rotation);
            cosine = func_150489B0(src->v.flag + rotation);
            /* The initializer packs the group above the original angle byte. */
            group = &bend[src->v.flag >> 8];
            groupSin = group->sine;
            groupCos = group->cosine;
            z = src->v.ob[2] * groupCos + src->v.ob[1] * groupSin;
            y = src->v.ob[1] * groupCos - src->v.ob[2] * groupSin;
            if (y < 1.0f) {
                z -= y;
                y = 1.0f;
            }
            x = src->v.ob[0] * cosine + z * sine;
            z = z * cosine - src->v.ob[0] * sine;
        } else {
            x = src->v.ob[0];
            y = src->v.ob[1];
            z = src->v.ob[2];
        }
        dst->v.ob[0] = x * sx + px;
        dst->v.ob[1] = y * sy + py;
        dst->v.ob[2] = z * sz + pz;
    }
}

extern f32 D_800A3170, D_800A3174, D_800A3178, D_800A317C, D_800BE9A4;
extern s8 D_8008FD8C;
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
s32 func_15060BA4(struct127 *, s32);
void func_1508EE0C(u16, u16);
s32 func_10010344(u16, void *, s32, s16, u16);
typedef struct HeightActor71820 HeightActor71820;
typedef struct {
    u8 retained00[0x10];
    s16 position[3];
} EffectPosition151D69B4;
void func_151D69B4(EffectPosition151D69B4 *, HeightActor71820 *);

/* Bob the health pickup, check player overlap, then count down to respawn. */

void func_15119FC0(u8 *record) {
    f32 dz, dx;
    u16 height, width, depth;
    f32 phaseOrDistanceSq;
    struct127 *actor;

    /* During the last 32 ticks the pickup fades back in. */
    if (*(s32 *)(record + 0x84) < 32) {
        if (*(s32 *)(record + 0x80) == 0) {
            *(s32 *)(record + 0x80) = *(s16 *)(record + 0x12);
        }
        *(f32 *)record = sinf(*(f32 *)(record + 0x7C)) * 15.0f;
        *(f32 *)(record + 4) = *(f32 *)(record + 0x7C) * D_800A3170;
        *(f32 *)(record + 8) = cosf(*(f32 *)(record + 0x7C)) * 15.0f;
        *(f32 *)(record + 0x7C) += D_800A3178 * D_800BE9A4;
        phaseOrDistanceSq = *(f32 *)(record + 0x7C);
        if (phaseOrDistanceSq >= D_800A3174) {
            *(f32 *)(record + 0x7C) = phaseOrDistanceSq - D_800A3174;
            phaseOrDistanceSq = *(f32 *)(record + 0x7C);
        }
        *(s16 *)(record + 0x12) = *(s32 *)(record + 0x80) + (s32)(cosf(phaseOrDistanceSq + phaseOrDistanceSq) * 10.0f) + 10;
        if (*(s32 *)(record + 0x84) == 0) {
            actor = D_800CC2D0;
            if (D_8008FD8C > 0) {
                do {
                    if (!actor->interaction_state || ((u8 *)actor)[0x127] == 255 || *(s32 *)(record + 0x3C) < 0) {
                        goto nextActor;
                    }
                    dz = *(s16 *)(record + 0x14) - actor->z_position;
                    dx = *(s16 *)(record + 0x10) - actor->x_position;
                    phaseOrDistanceSq = dz * dz + dx * dx;
                    if (phaseOrDistanceSq < 6400.0f) {
                        func_1507C3E0(actor, &height, &width, &depth);
                        record[0x4F] = 49;
                        if (actor->y_position < *(s16 *)(record + 0x12) + 80.0f &&
                            actor->y_position + (s16)height > *(s16 *)(record + 0x12) - 80.0f && actor->health > 0) {
                            if (func_15060BA4(actor, 1)) {
                                if (*(s32 *)(record + 0x3C)) {
                                    *(s32 *)(record + 0x84) = ((*(s32 *)(record + 0x3C) >> 16) & 0xFFFF) * 60;
                                    record[0x70] |= 4;
                                } else {
                                    record[0x6E] = 1;
                                    func_1508EE0C(2, (record - D_800DBEF4) / 0xA0);
                                }
                                record[0x4F] = 32;
                                func_10010344(0x1CF, actor, 32000, 200, 2500);
                                func_151D69B4((EffectPosition151D69B4 *)record, (HeightActor71820 *)actor);
                            } else {
                                phaseOrDistanceSq *= D_800A317C;
                                record[0x4F] = 49;
                                record[0x8A] = (0.25f + phaseOrDistanceSq) * 255.0f;
                            }
                            break;
                        }
                    } else {
                        record[0x8A] = 255;
                        record[0x4F] = 33;
                    }
                nextActor:
                    actor++;
                } while (actor < &D_800CC2D0[D_8008FD8C]);
            }
        } else {
            record[0x4F] = 49;
            record[0x8A] = (32U - (u32)*(s32 *)(record + 0x84)) << 3;
        }
    }

    /* A successful pickup consumes the first tick immediately. */
    if (*(s32 *)(record + 0x84) > 0) {
        *(s32 *)(record + 0x84) -= D_800BE9E4;
        if (*(s32 *)(record + 0x84) <= 0) {
            *(s32 *)(record + 0x84) = 0;
            record[0x8A] = 255;
            record[0x4F] = 33;
        }
    }
}

s32 func_1511A410(s8 *records, s32 *second_index) {
    /* Retail reserves three scratch words although only two matches are kept. */
    s32 matches[3];
    s32 match_count = 0;
    s32 index = 0;

    matches[0] = 0;
    matches[1] = 0;

    while ((records[index << 3] != -0x21) && (match_count < 2)) {
        if (records[index << 3] == -3) {
            matches[match_count] = index;
            match_count++;
        }
        index++;
    }

    *second_index = matches[1];
    return matches[0];
}

typedef struct {
    s32 *resources;
    u8 frameCount;
    u8 material;
    s8 category;
    u8 period;
    u8 bounce;
    u8 padding[3];
} MaterialAnimationEntry1511A494;

extern MaterialAnimationEntry1511A494 D_80089324[24];
typedef struct {
    f32 gain, acceleration;
    u16 baseS, rangeS;
    u8 phaseOffset, pad;
    u16 rangeT;
    u8 brightnessOffset, brightnessPhase;
    u8 unused[2];
} UVWave1511D394;

extern UVWave1511D394 D_80089444[];
u32 func_1510D0EC(s32 id, s32 *extent, s32 priority, s32 retain);
void func_1510D874(s32 record, s32 address, s32 palette, s32 bank, s32 paletteBank);

/* Find the material animation, advance its phase and queue its resource banks. */
void func_1511A494(u8 *record, s32 *materialOutput, s32 *animationOutput) {
    MaterialAnimationEntry1511A494 *end;
    s32 extent;
    MaterialAnimationEntry1511A494 *entry;
    MaterialAnimationEntry1511A494 *selected = NULL;
    s32 priority;
    s32 phase;
    s32 direction;
    s32 secondIndex;
    s32 material;
    u32 address;
    u32 palette;
    s32 duration;
    s32 index;

    /* Category-specific material IDs use bit 15. A material of 0xFF matches any ID. */
    entry = D_80089324;
    end = (MaterialAnimationEntry1511A494 *)D_80089444;
    do {
        material = entry->material;
        if (-1 != entry->category) {
            if (D_800BE9F0 != entry->category) {
                continue;
            }
            if (material != 0xFF) {
                material |= 0x8000;
            }
        }
        if (material != 0xFF && material != *(u16 *)(record + 0x54)) {
            continue;
        }
        selected = entry;
        break;
    } while (++entry != end);
    if (selected != NULL) {
        /* Cache the first two texture command indices in one word. */
        if (*materialOutput == 0) {
            index = func_1511A410(*(s8 **)(record + 0x1C), &secondIndex);
            *materialOutput = ((u32)secondIndex << 16) | (u32)index;
        } else {
            secondIndex = (*materialOutput >> 16) & 0xFFFF;
        }

        /* The signed step occupies the high half of the animation word. */
        direction = (s16)((*animationOutput >> 16) & 0xFFFF);
        phase = *animationOutput & 0xFFFF;
        if (direction == 0) {
            direction = 1;
        }
        phase += direction;
        if (selected->bounce) {
            if (phase < 0) {
                phase = selected->period;
                direction = 1;
            } else if (phase >= selected->frameCount * selected->period) {
                phase = (selected->frameCount - 1) * selected->period;
                direction = -1;
            }
        } else {
            duration = selected->frameCount * selected->period;
            if (phase >= duration) {
                phase -= duration;
                direction = 1;
            }
        }

        index = selected->resources[phase / selected->period];
        palette = 0;
        priority = (D_800BE9F0 == 6 || D_800BE9F0 == 0x3B) ? 3 : 0x3E;
        address = func_1510D0EC(index, &extent, priority, 0);
        /* Retail reads the previous stack contents here if allocation left extent unwritten. */
        if (secondIndex != 0) {
            palette = (u32)extent + address - 0x20U;
        }
        func_1510D874((s32)record, address, palette, 4, 5);
        *animationOutput = ((u32)direction << 16) | (u32)phase;
    }
}

void func_1511A6FC(u8 *arg0) {
    if (*(s32 *) (arg0 + 0x3C) != 0) {
        func_15116110(arg0);
    }
    func_1511A494(arg0, (s32 *)(arg0 + 0x80), (s32 *)(arg0 + 0x84));
}

void func_1511A738(u8 *arg0) {
    if (D_800C35EA == 1) {
        if (func_15022B08((arg0 - D_800DBEF4) / 0xA0, 0) != 0) {
            *(s32 *) (arg0 + 0x7C) = 0;
            *(f32 *) (arg0 + 0x18) = 0.0f;
        }
    }

    func_151162D4((CosineHeightRecord *)arg0);
    func_1511A494(arg0, (s32 *)(arg0 + 0x80), (s32 *)(arg0 + 0x84));
}

void func_1511A7C0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x80);
    s32 i = 0;
    s32 offset = 0;

    temp_v0[0x1E] = 1;
    *(f32 *) (temp_v0 + 0x10) = 0.0f;
    temp_v0[0x1C] = 0;
    temp_v0[0x1D] = 7;
    *(f32 *) (temp_v0 + 0x14) = 260.0f;
    *(f32 *) (temp_v0 + 0x18) = 100.0f;

    while (i < *(u16 *) (arg0 + 0x16)) {
        *(f32 *) (*(u8 **) (temp_v0 + 4) + offset) = 0.0f;
        i++;
        offset += sizeof(f32);
    }
}

extern f32 D_800A3180, D_800A3184;
s32 func_150ADA20(void);
extern f32 sqrtf(f32);

typedef struct {
    u8 *phase;
    f32 *height, *response, *weight;
    f32 displacement, amplitude, threshold;
    u8 angle, step, active, pad1F;
    s32 material, animation;
} MeshRippleState;

typedef struct {
    u8 pad00[0x16];
    u16 count;
    u8 pad18[8];
    Vtx *buffers[2], *base;
    u8 pad2C[0x10];
    s32 config;
    u8 pad40[0x33], flags, pad74[12];
    MeshRippleState *state;
    s32 phases;
} MeshRippleRecord;

void func_1511A838(MeshRippleRecord *mesh) {
    Vtx *src = mesh->base;
    Vtx *dst;
    f32 matrix[4][4];
    f32 x, y, z;
    f32 offsetX, offsetZ, inverse, distance, dx;
    f32 wave;
    u8 phases[4];
    u8 *phase;
    f32 *height, *response, *weight;
    f32 amplitude = mesh->config & 255;
    MeshRippleState *state;
    s32 displacement;
    f32 limit, dz, decay, delta;
    u8 angle, previous;
    s32 i, j;

    if (mesh->state == NULL) {
        state = mesh->state = (MeshRippleState *)allocate_memory(sizeof(MeshRippleState), 1, 0, 0);
        phase = state->phase = (u8 *)allocate_memory(mesh->count, 1, 0, 0);
        height = state->height = (f32 *)allocate_memory(mesh->count * sizeof(f32), 1, 0, 0);
        response = state->response = (f32 *)allocate_memory(mesh->count * sizeof(f32), 1, 0, 0);
        weight = state->weight = (f32 *)allocate_memory(mesh->count * sizeof(f32), 1, 0, 0);
        limit = (mesh->config >> 16) & 0xffff;
        if (limit == 0.0f) {
            inverse = 1.0f;
        } else {
            inverse = 1.0f / limit;
        }
        /* Keep both random draws per vertex, even though the second pass replaces the first. */
        for (i = 0; i < mesh->count; i++) {
            phase[i] = (u32)func_150ADA20() % 255;
            dx = src[i].v.ob[0];
            dz = src[i].v.ob[2];
            dx *= dx;
            dz *= dz;
            distance = sqrtf(dx + dz);
            weight[i] = (limit - distance) * inverse;
            response[i] = (limit - distance * D_800A3180) * inverse;
            if (response[i] < 0.0f) {
                response[i] = 0.0f;
            }
        }
        for (i = 0; i < mesh->count; i++) {
            /* The last copy of a coincident vertex sets the phase for the whole group. */
            phase[i] = func_150ADA20();
            for (j = 0; j < mesh->count; j++) {
                if (src[i].v.ob[0] == src[j].v.ob[0] && src[i].v.ob[1] == src[j].v.ob[1] &&
                    src[i].v.ob[2] == src[j].v.ob[2]) {
                    phase[j] = phase[i];
                }
            }
        }
        state->displacement = 0.0f;
        state->active = 0;
        for (i = 0; i < mesh->count; i++) {
            height[i] = 0.0f;
        }
        state->material = 0;
        state->animation = 0;
    }
    state = mesh->state;
    phase = state->phase;
    height = state->height;
    response = state->response;
    weight = state->weight;
    if ((mesh->flags & 3) == 3) {
        func_1511A7C0((u8 *)mesh);
        mesh->flags &= ~3;
    }
    if (state->active) {
        previous = state->angle;
        state->angle += state->step * D_800BE9E4;
        decay = state->amplitude < state->threshold ? 0.5f : D_800A3184;
        /* Decay once when the phase wraps or passes the half-cycle boundary. */
        if (state->angle < previous || (state->angle > 128 && previous <= 128)) {
            state->amplitude *= decay;
        }
        wave = func_15048A40(state->angle);
        state->displacement = state->amplitude * wave;
        if (state->amplitude <= 3.0f) {
            state->displacement = 0.0f;
            state->active = 0;
        }
        for (i = 0; i < mesh->count; i++, response++) {
            delta = state->displacement - height[i];
            height[i] += delta * *response;
        }
    }
    func_1511490C(matrix, (u8 *)mesh);
    dst = mesh->buffers[D_800BE9C0];
    phases[0] = mesh->phases & 255;
    phases[1] = (mesh->phases >> 8) & 255;
    phases[2] = (mesh->phases >> 16) & 255;
    phases[3] = mesh->phases >> 24;
    displacement = 0;
    for (i = 0; i < mesh->count; i++, dst++, src++) {
        /* Pinned vertices still receive the mesh transform. */
        if (!(dst->v.flag & 0x4000)) {
            angle = phase[i] + phases[phase[i] & 3];
            if (phase[i] & 128) {
                angle = -angle;
            }
            offsetX = func_15048A40(angle) * amplitude;
            offsetZ = func_150489B0(angle) * amplitude;
            if (state->active) {
                displacement = height[i] * weight[i];
            }
            func_150A7960(matrix, src->v.ob[0] + offsetX, src->v.ob[1] + displacement,
                          src->v.ob[2] + offsetZ, &x, &y, &z);
        } else {
            func_150A7960(matrix, src->v.ob[0], src->v.ob[1], src->v.ob[2], &x, &y, &z);
        }
        dst->v.ob[0] = x;
        dst->v.ob[1] = y;
        dst->v.ob[2] = z;
    }
    phases[0]++;
    phases[1] += 2;
    phases[2] += 3;
    phases[3] += 4;
    mesh->phases = ((u32)phases[3] << 24) | (phases[1] << 8) | (phases[2] << 16) | phases[0];
    func_1511A494((u8 *)mesh, &state->material, &state->animation);
}

s32 func_150ADA20(void);
extern f32 D_800A3188,D_800A318C,D_800A3190,D_800A3194;

/* Approach the command target and filter a randomized resting offset. */
void func_1511AF30(u8 *state) {
    f32 command = (f32)*(s32 *)(state + 0x3C);
    f32 target = 75.0f * command * D_800A3188;
    f32 current = *(f32 *)(state + 0x7C);
    f32 delta;
    s32 step;
    s32 sample;
    f32 resting;
    f32 adjustment;

    if (target != current) {
        delta = target - current;
        if (fabsf(delta) < 1.0f) {
            *(f32 *)(state + 0x7C) = target;
        } else {
            step = delta < 0.0f ? -1 : 1;
            *(f32 *)(state + 0x7C) = current + (f32)step;
        }
        *(f32 *)(state + 0x80) = 0.0f;
    } else {
        sample = (u32)func_150ADA20() % 1000U;
        if (sample < 500) {
            *(f32 *)(state + 0x84) = (f32)sample * 5.0f * command * D_800A318C * D_800A3190;
        }
        resting = *(f32 *)(state + 0x80);
        adjustment = *(f32 *)(state + 0x84) - resting;
        *(f32 *)(state + 0x80) = resting + adjustment * D_800A3194;
    }
    *(f32 *)state = *(f32 *)(state + 0x80) + *(f32 *)(state + 0x7C);
}

extern f32 D_800A31B8;

/* Move a sliding object between its saved origin and its configured endpoint. */
void func_1511B07C(u8 *actor) {
    f32 speed;
    f32 limit = 7.0f;
    s32 phaseOrStep;
    s32 pattern;
    s32 x;
    s32 z;
    s32 savedX;
    s32 xFirst = 0;
    s32 zFirst = 0;
    s32 sound = 0;

    if (D_800C35EA == 1 && func_15022B08((actor - D_800DBEF4) / 0xA0, 0)) {
        return;
    }
    if (!*(s32 *)(actor + 0x7C)) {
        *(s32 *)(actor + 0x7C) = *(s16 *)(actor + 0x10) | 0x80000000;
        *(s32 *)(actor + 0x80) = *(s16 *)(actor + 0x14);
    }
    savedX = *(s32 *)(actor + 0x7C);
    x = (s16)savedX;
    z = *(s32 *)(actor + 0x80);
    pattern = *(s32 *)(actor + 0x3C) & 0x3FF;
    if (pattern >= 4 && pattern < 7) {
        func_1511F990(actor, 1);
    }
    phaseOrStep = actor[0x73] & 3;
    if (phaseOrStep == 3 || phaseOrStep == 2) {
        switch (pattern) {
            case 0:
                x = -69;
                z = -120;
                if (phaseOrStep == 2) sound = 78;
                xFirst = 1;
                break;
            case 1:
                x = -69;
                z = 120;
                xFirst = 1;
                break;
            case 2:
                x = 100;
                if (phaseOrStep == 2) sound = 78;
                break;
            case 3:
                x = 0;
                break;
            case 4:
                limit = 15.0f;
                x = 270;
                z = -1878;
                zFirst = 1;
                if (phaseOrStep == 2) sound = 78;
                break;
            case 5:
                z = 140;
                if (phaseOrStep == 2) sound = 1217;
                break;
            case 6:
                z = -140;
                break;
            case 7:
                limit = 15.0f;
                x = -4100;
                z = 422;
                xFirst = 1;
                if (phaseOrStep == 2) sound = 78;
                break;
        }
    } else {
        switch (pattern) {
            case 4:
                limit = 15.0f;
                xFirst = 1;
                if (phaseOrStep == 1) sound = 78;
                break;
            case 7:
                limit = 15.0f;
                zFirst = 1;
                if (phaseOrStep == 1) sound = 78;
                break;
        }
    }
    if (sound) {
        func_15114D24(actor, sound, 32000, 100, 2500, 1);
    }
    speed = *(f32 *)(actor + 0x84);
    if (phaseOrStep == 0 || phaseOrStep == 3) {
        speed = 0.0f;
        *(s16 *)(actor + 0x10) = x;
        *(s16 *)(actor + 0x14) = z;
    }
    if (speed < limit) {
        speed += (limit - speed) * D_800A31B8;
    }
    /* Once an axis is selected the phase is dead, so reuse its slot for the step. */
    if ((xFirst || z == *(s16 *)(actor + 0x14)) && x != *(s16 *)(actor + 0x10) &&
        (!zFirst || z == *(s16 *)(actor + 0x14))) {
        phaseOrStep = x - *(s16 *)(actor + 0x10);
        if (phaseOrStep < -speed) {
            phaseOrStep = -speed;
        } else if (phaseOrStep > speed) {
            phaseOrStep = speed;
        }
        *(s16 *)(actor + 0x10) += phaseOrStep;
        if (x == *(s16 *)(actor + 0x10)) {
            speed = 0.0f;
            if (pattern == 0) {
                func_15114D24(actor, 78, 32000, 100, 2500, 1);
            }
        }
    } else if (z != *(s16 *)(actor + 0x14)) {
        phaseOrStep = z - *(s16 *)(actor + 0x14);
        if (phaseOrStep < -speed) {
            phaseOrStep = -speed;
        } else if (phaseOrStep > speed) {
            phaseOrStep = speed;
        }
        *(s16 *)(actor + 0x14) += phaseOrStep;
    } else if (phaseOrStep == 2 || phaseOrStep == 1) {
        if (phaseOrStep == 2) {
            phaseOrStep = 3;
        } else {
            phaseOrStep = 0;
        }
        actor[0x73] &= ~3;
        actor[0x73] |= phaseOrStep;
        if (*(u16 *)(actor + 0x74)) {
            func_100111C8(*(u16 *)(actor + 0x74));
            *(u16 *)(actor + 0x74) = 0;
            func_15114D24(actor, 1224, 32000, 100, 2500, 1);
        }
    }
    *(f32 *)(actor + 0x84) = speed;
}

extern f32 D_800A31BC, D_800A31C0, D_800A31C4, D_800A31C8;
extern u8 D_800BE9B4;
void func_1518804C(s32 index, f32 value);
void func_15173C60(s32 value, s32 index);

/* Reflect the angular velocity at either endpoint and update the selected channel. */
void func_1511B51C(u8 *actor) {
    f32 velocity;
    f32 target;
    f32 angle;
    f32 difference;
    f32 damping;
    f32 speed;
    s32 phaseOrChannel;
    s32 extent;
    f32 weight;
    f32 limit;

    /* Phases 0 and 3 lock the actor to the start and end respectively. */
    extent = *(s16 *)(actor + 0x3E);
    phaseOrChannel = actor[0x73] & 3;
    limit = (f32)extent;
    target = limit;
    angle = *(f32 *)(actor + 8);
    velocity = *(f32 *)(actor + 0x84);
    if (phaseOrChannel == 0 || phaseOrChannel == 1) {
        target = 0.0f;
    }
    if (phaseOrChannel == 0 || phaseOrChannel == 3) {
        angle = target;
        velocity = 0.0f;
    }
    if (angle != target || velocity != 0.0f) {
        damping = *(f32 *)(actor + 0x7C);
        if (damping == 0.0f) {
            damping = D_800A31BC;
        }
        speed = *(f32 *)(actor + 0x80);
        if (speed == 0.0f) {
            speed = 0.5f;
        }
        angle += velocity;
        difference = func_15048A70(angle, target);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * damping;
            if (fabsf(velocity) < speed * D_800A31C0) {
                velocity = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    phaseOrChannel = 0;
                } else {
                    phaseOrChannel = 3;
                }
            }
        } else if (difference > 0.0f) {
            velocity += (speed - velocity) * D_800A31C4;
        } else {
            velocity -= (speed + velocity) * D_800A31C8;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        actor[0x73] &= ~3;
        actor[0x73] |= phaseOrChannel;
    }
    *(f32 *)(actor + 0x84) = velocity;
    if (D_800BE9B4 != 0 || angle != *(f32 *)(actor + 8)) {
        /* The phase is stored. Reuse its local for the one-based channel. */
#if defined(__sgi) && !defined(__GNUC__)
        phaseOrChannel = (*(s32 *)(actor + 0x3C) >> 24) & 0xFF;
#else
        /* Native actors store the signed extent separately at 0x3E. */
        phaseOrChannel = actor[0x3C];
#endif
        *(f32 *)(actor + 8) = angle;
        if (phaseOrChannel != 0 && extent != 0) {
            phaseOrChannel--;
            weight = fabsf((angle - limit) / limit);
            func_1518804C(phaseOrChannel, weight);
            func_15173C60((s32)((1.0f - weight) * 255.0f), phaseOrChannel);
        }
    }
}

extern u8 D_800A2F70;
extern u8 D_800A2F71[];
extern u8 D_800BE9C0;
extern f32 D_800A31CC;

/* Rotate the selected vertex coordinates using the two preceding records. */
void func_1511B7D4(u8 *record) {
#if defined(__sgi) && !defined(__GNUC__)
    /* The o32 cursor home is entry SP - 4. The two parent pointers are
     * 48 and 44 bytes below that home when initialization is skipped. */
    u32 frameTop[1];
#define MESH_PARENT(i) (((u8 **)((u32)frameTop - 48))[i])
#define MESH_VERTICES(offset) (*(Vtx **)(record + (offset)))
#else
    extern u8 *meshStackPointer(s32 offset);
    extern Vtx *meshVertexBuffer(u8 *record, s32 offset);
#define MESH_PARENT(i) parents[i]
#define MESH_VERTICES(offset) meshVertexBuffer(record, (offset))
#endif
    u8 *cursor;
    s32 count = 0;
    s32 delta0, delta1;
    f32 sine, cosine, component0, component1;
    f32 factor;
    s32 output2;
    u8 *parents[2];

    if (*(s32 *)(record + 0x3C) == 0) {
        count = D_800A2F70;
        parents[0] = record - 0xA0;
        parents[1] = record - 0x140;
#if defined(__sgi) && !defined(__GNUC__)
        frameTop[0] = (u32)D_800A2F71;
#else
        cursor = D_800A2F71;
    } else {
        parents[0] = meshStackPointer(-52);
        cursor = meshStackPointer(-4);
        parents[1] = meshStackPointer(-48);
#endif
    }
#if defined(__sgi) && !defined(__GNUC__)
    cursor = *(u8 *volatile *)((u32)frameTop);
#endif
    if (*(f32 *)(record + 0x80) != *(f32 *)(MESH_PARENT(0) + 8) ||
        *(f32 *)(record + 0x84) != *(f32 *)(MESH_PARENT(1) + 8)) {
        *(f32 *)(record + 0x80) = *(f32 *)(MESH_PARENT(0) + 8);
        *(f32 *)(record + 0x84) = *(f32 *)(MESH_PARENT(1) + 8);
        *(s32 *)(record + 0x7C) = 2;
    }
    if (*(s32 *)(record + 0x7C) != 0) {
        (*(s32 *)(record + 0x7C))--;
        if (count--) {
            factor = D_800A31CC;
            do {
                delta0 = *(s16 *)(MESH_PARENT(cursor[1]) + 0x10) - *(s16 *)(record + 0x10);
                delta1 = *(s16 *)(MESH_PARENT(cursor[1]) + 0x12) - *(s16 *)(record + 0x12);
                component0 = -*(f32 *)(MESH_PARENT(cursor[1]) + 8) * factor;
                sine = sinf(component0);
                cosine = cosf(component0);
                component0 = MESH_VERTICES(0x28)[cursor[0]].v.ob[0] - delta0;
                component1 = MESH_VERTICES(0x28)[cursor[0]].v.ob[1] - delta1;
                delta1 = (s32)(component1 * cosine - component0 * sine) + delta1 + *(s16 *)(record + 0x12);
                delta0 = (s32)(component1 * sine + component0 * cosine) + delta0 + *(s16 *)(record + 0x10);
                output2 = MESH_VERTICES(0x28)[cursor[0]].v.ob[2] + *(s16 *)(record + 0x14);
                MESH_VERTICES(0x20 + D_800BE9C0 * 4)[cursor[0]].v.ob[0] = delta0;
                MESH_VERTICES(0x20 + D_800BE9C0 * 4)[cursor[0]].v.ob[1] = delta1;
                MESH_VERTICES(0x20 + D_800BE9C0 * 4)[cursor[0]].v.ob[2] = output2;
                cursor += 2;
            } while (count--);
        }
    }
}
#undef MESH_PARENT
#undef MESH_VERTICES

void func_15188010(s32, f32 *);

/* Store the sampled factor scaled to a nonzero actor byte. */
void func_1511BA24(u8 *actor) {
    f32 factor = 0.0f;

    func_15188010(*(s32 *)(actor + 0x3C), &factor);
    actor[0x8A] = (u32)(factor * 255.0f);
    if (actor[0x8A] == 0) {
        actor[0x8A] = 1;
    }
}

extern f32 D_800A31D0, D_800A31D4, D_800A31D8, D_800A31DC;
extern u8 D_800BE9C0;
s32 allocate_memory(s32, s32, s32, s32);

/* Preserve the original texture coordinates and rescale the active vertex buffer. */
void func_1511BB04(u8 *record, f32 x, f32 z, f32 scaleS, f32 scaleT) {
    s16 *coordinates;
    s32 i;
    f32 offsetS;
    f32 offsetT;
    f32 factorS;
    f32 factorT;

    if (*(s16 **)(record + 0x7C) == NULL) {
        coordinates = (s16 *)allocate_memory(*(u16 *)(record + 0x16) * 4, 1, 0, 0);
        *(s16 **)(record + 0x7C) = coordinates;
        for (i = 0; i < *(u16 *)(record + 0x16); i++) {
            coordinates[i * 2] = (*(Vtx **)(record + 0x28))[i].v.tc[0];
            coordinates[i * 2 + 1] = (*(Vtx **)(record + 0x28))[i].v.tc[1];
            (*(Vtx **)(record + 0x20))[i] = (*(Vtx **)(record + 0x28))[i];
            (*(Vtx **)(record + 0x24))[i] = (*(Vtx **)(record + 0x28))[i];
            (*(Vtx **)(record + 0x20))[i].v.ob[0] += *(s16 *)(record + 0x10);
            (*(Vtx **)(record + 0x20))[i].v.ob[1] += *(s16 *)(record + 0x12);
            (*(Vtx **)(record + 0x20))[i].v.ob[2] += *(s16 *)(record + 0x14);
            (*(Vtx **)(record + 0x24))[i].v.ob[0] += *(s16 *)(record + 0x10);
            (*(Vtx **)(record + 0x24))[i].v.ob[1] += *(s16 *)(record + 0x12);
            (*(Vtx **)(record + 0x24))[i].v.ob[2] += *(s16 *)(record + 0x14);
        }
    }
    coordinates = *(s16 **)(record + 0x7C);
    offsetS = x - (*(s16 *)(record + 0x10) + D_800A31D0);
    offsetT = z - (*(s16 *)(record + 0x14) + D_800A31D4);
    offsetS = -offsetS;
    offsetS *= D_800A31D8;
    offsetT *= D_800A31DC;
    offsetS -= 1024.0f;
    offsetT -= 1024.0f;
    factorS = 1.0f;
    factorT = 1.0f;
    if (scaleS != 1.0f) factorS = 1.0f / scaleS;
    if (scaleT != 1.0f) factorT = 1.0f / scaleT;
    for (i = 0; i < *(u16 *)(record + 0x16); i++) {
        (*(Vtx **)(record + 0x20 + D_800BE9C0 * 4))[i].v.tc[0] = (coordinates[i * 2] + offsetS) * factorS + 1024.0f;
        (*(Vtx **)(record + 0x20 + D_800BE9C0 * 4))[i].v.tc[1] = (coordinates[i * 2 + 1] + offsetT) * factorT + 1024.0f;
    }
}


void func_1511BDF4(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x80);
    u8 *temp_v1;

    if (temp_v0 != NULL) {
        temp_v1 = temp_v0;
    } else {
        temp_v1 = func_15083E90(*(u8 *)(arg0 + 0x3F));
    }

    if (temp_v1 != NULL) {
        func_1511BB04(arg0, *(f32 *)(temp_v1 + 0x14),
                      *(f32 *)(temp_v1 + 0x1C), 1.0f, 1.0f);
    }
}

void func_1511BE5C(u8 *arg0) {
    *(f32 *)(arg0 + 4) =
        func_150484A0((f32)*(s16 *)(arg0 + 0x10) - *(f32 *)(D_800DBFF0 + 0x2F8),
                      (f32)*(s16 *)(arg0 + 0x14) - *(f32 *)(D_800DBFF0 + 0x300)) *
        D_800A31E0;
}

extern f32 D_800A31E4, D_800A31E8;
void func_15060A30(s32, struct127 *);
void func_150DDED0(u8 *);

#define LIFT_LINK(a) ((u8 *)(a)->unk31C)
#define LIFT_X (*(s16 *)(state + 0x10))
#define LIFT_Y (*(s16 *)(state + 0x12))
#define LIFT_Z (*(s16 *)(state + 0x14))
#define LIFT_PACKED (*(s32 *)(state + 0x7C))

/* Track the player under the moving object and publish its pre-step position. */
void func_1511BEBC(u8 *state) {
    f32 point[3];
    s16 homeY;
    struct127 *player;
    struct127 *candidate;
    s32 index;
    f32 dx;
    s32 mode;
    f32 dy, dz, magnitude;
    s32 holdPosition;
    s32 timer;
    /* Keep both floating-point values in their retail stack slots across calls. */
    f32 radiusSquared[1];
    s32 alternateMode;
    s32 activated;
    f32 verticalSpeed[1];

    func_1511BE5C(state);
    mode = state[0x73] & 3;
    alternateMode = state[0x73] & 4;
    holdPosition = state[0x73] & 8;
    activated = *(s32 *)(state + 0x80);
    verticalSpeed[0] = *(f32 *)(state + 0x84);
    if (D_800BE9F0 != 10) return;
    magnitude = *(f32 *)(state + 0x34) * 100.0f;
    radiusSquared[0] = magnitude * magnitude;
    /* The high half is the signed countdown. The low half retains home Y. */
    if (!LIFT_PACKED) {
        if (!LIFT_Y) LIFT_Y = 1;
        LIFT_PACKED = (u16)LIFT_Y;
        homeY = LIFT_Y;
        if (mode == 3) LIFT_Y = homeY;
    }
    homeY = LIFT_PACKED & 0xFFFF;
    timer = LIFT_PACKED >> 16;
    point[0] = LIFT_X;
    point[1] = LIFT_Y + D_800A31E4;
    point[2] = LIFT_Z;
    player = NULL;
    if (mode != 3 && mode != 1) {
        for (index = 0; index < D_8008FD8C; index++) {
            u8 *record = D_800DBFF0 + index * 0x9A0;
            if ((*(u8 **)(record + 0x3D4))[0x6B] >= 4) continue;
            candidate = *(struct127 **)(record + 0x3D0);
            if (candidate->y_position + 40.0f < point[1]) {
                dy = candidate->y_position + *(s16 *)((u8 *)candidate + 0xE6) - point[1];
                dz = candidate->z_position - point[2];
                dx = candidate->x_position - point[0];
                magnitude = dz * dz + (dx * dx + dy * dy);
                if (magnitude < radiusSquared[0]) {
                    player = candidate;
                    break;
                }
            }
        }
    }
    /* Resume an existing player binding during either travel phase. */
    if (!player && (mode == 2 || mode == 1)) {
        for (index = 0; index < D_8008FD8C; index++) {
            if (LIFT_LINK(&D_800CC2D0[index])[0x6B]) {
                player = &D_800CC2D0[index];
                break;
            }
        }
    }
    if (player || mode == 2) {
        if (player && !activated) func_15060A30(363, player);
        if (!alternateMode) {
            /* This transition also runs for an already active object. */
            mode = 2;
            if (!activated) {
                void (*spawn)(u8 *);
                timer = 50;
                activated = (s32)((u32)activated + 1);
                spawn = func_150DDED0;
                if (spawn) spawn(state);
            }
            if (player) {
                if (timer) LIFT_LINK(player)[0x6B] = 1;
                else LIFT_LINK(player)[0x6B] = 2;
            }
            if (timer) {
                if (D_800BE9E4 < timer) timer -= D_800BE9E4;
                else {
                    timer = 0;
                    func_10010F88(420, 32767, 0, 0, 0, LIFT_X, LIFT_Y, LIFT_Z, 1500, 3500);
                }
            } else {
                verticalSpeed[0] += 1.0f;
                LIFT_Y -= verticalSpeed[0];
                if (LIFT_Y <= homeY - 300.0f) {
                    LIFT_Y = homeY - 300.0f;
                    mode = 3;
                    activated = 0;
                    verticalSpeed[0] = 0.0f;
                    if (player) LIFT_LINK(player)[0x6B] = 0;
                    func_10010F88(421, 32767, 0, 0, 0, LIFT_X, LIFT_Y, LIFT_Z, 1500, 3500);
                }
            }
            /* Retail publishes twice on the normal path. */
            if (player) {
                *(s16 *)(LIFT_LINK(player) + 108) = point[0];
                *(s16 *)(LIFT_LINK(player) + 110) = point[1];
                *(s16 *)(LIFT_LINK(player) + 112) = point[2];
            }
        } else if (player) {
            if (!activated && !LIFT_LINK(player)[0x6B]) {
                timer = 50;
                activated = (s32)((u32)activated + 1);
            }
            if (timer) LIFT_LINK(player)[0x6B] = 3;
            else if (LIFT_LINK(player)[0x6B] == 3) {
                LIFT_LINK(player)[0x6B] = 4;
                activated = 0;
            }
            if (timer) {
                if (D_800BE9E4 < timer) timer -= D_800BE9E4;
                else timer = 0;
            }
        }
        if (player) {
            *(s16 *)(LIFT_LINK(player) + 108) = point[0];
            *(s16 *)(LIFT_LINK(player) + 110) = point[1];
            *(s16 *)(LIFT_LINK(player) + 112) = point[2];
        }
    } else if (!holdPosition || mode == 1) {
        s16 height = LIFT_Y;
        if (height < homeY) {
            mode = 1;
            if (!activated) activated = (s32)((u32)activated + 1);
            verticalSpeed[0] += D_800A31E8;
            LIFT_Y = verticalSpeed[0] + height;
            if (LIFT_Y >= homeY) {
                LIFT_Y = homeY;
                activated = 0;
                mode = 0;
                verticalSpeed[0] = 0.0f;
            }
        }
        if (player) LIFT_LINK(player)[0x6B] = 0;
    }
    *(s32 *)(state + 0x80) = activated;
    state[0x73] &= ~3;
    state[0x73] |= mode;
    LIFT_PACKED &= 0xFFFF;
    LIFT_PACKED |= (u32)timer << 16;
    *(f32 *)(state + 0x84) = verticalSpeed[0];
}
#undef LIFT_LINK
#undef LIFT_X
#undef LIFT_Y
#undef LIFT_Z
#undef LIFT_PACKED

void func_1511C540() {
}

extern f32 D_800BE9A4,D_800A31EC,D_800A31F0;
f32 func_15144B68(f32);

/* Update paired sine outputs and wrapped phases, preserving the zero fallback. */
void func_1511C548(u8 *state) {
    f32 second;
    f32 first;

    first = sinf(*(f32 *)(state + 0x80));
    second = sinf(*(f32 *)(state + 0x84));
    *(f32 *)state = first * 16.0f;
    *(f32 *)(state + 8) = second * 16.0f;
    *(f32 *)(state + 0x80) += D_800A31EC * D_800BE9A4;
    *(f32 *)(state + 0x84) += D_800A31F0 * D_800BE9A4;
    *(f32 *)(state + 0x80) = func_15144B68(*(f32 *)(state + 0x80));
    *(f32 *)(state + 0x84) = func_15144B68(*(f32 *)(state + 0x84));
    if (0.0f == *(f32 *)(state + 8) && 0.0f == *(f32 *)(state + 0x84)) {
        *(f32 *)state = 7.5f;
        *(f32 *)(state + 8) = 8.0f;
    }
}

typedef struct {
    u16 id[3];
} TransitionSounds;

extern TransitionSounds D_800A2F84;
extern u8 D_800BE9B4;
extern s32 D_800BE9F0, D_800BE9E4;
void func_15173C60(s32, s32);
void func_15170F4C(u8 *, u8, s32);
s32 func_150ADA20(void);
void func_150B2740(u8, u8);
u16 func_10010F30(s32, u16, u8, s16, u8);
s32 func_1000EC24();
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);

/* Advance the low two state bits and synchronize the adjacent records. */
void func_1511C638(u8 *actor) {
    s32 state;
    s32 pad; /* Preserve the state and third-record stack slots. */
    u8 *third;
    u16 first, second;
    TransitionSounds sounds;

    u8 **childSlot;
    u8 *child;

    /* Keep the child pointer in its own slot across the effect calls. */
    childSlot = &child;
    state = actor[0x73] & 3;
    if (D_800BE9F0 == 4) {
        third = actor + 0x140;
    } else {
        third = NULL;
    }
    if (state == 1) {
        state = 0;
        actor[0x8A] = 0;
        actor[0x10E] = 0;
        if (third) third[0x6E] = 0;
        if (*(s32 *)(actor + 0x3C) != 255) {
            func_15173C60(0, *(s32 *)(actor + 0x3C));
        }
    }
    if (D_800BE9B4) {
        if (state == 3) {
            actor[0x8A] = 255;
            actor[0x10E] = 1;
            if (third) third[0x6E] = 1;
        } else {
            actor[0x8A] = 0;
            actor[0x10E] = 0;
            if (third) third[0x6E] = 0;
        }
    }
    if (state == 2) {
        if (*(s32 *)(actor + 0x7C) < 0) {
            *(s32 *)(actor + 0x7C) += D_800BE9E4;
        } else {
            *childSlot = actor + 0xA0;
            if (*(s32 *)(actor + 0x80) == 0) {
                switch (*(s32 *)(child + 0x3C) & 255) {
                    case 1:
                        func_15170F4C(child, 255, 0);
                        func_10010F30(702, 32767, 64, 0, 0);
                        break;
                    case 0:
                        /* Choose distinct entries while preserving the six random draws. */
                        first = (u32)func_150ADA20() % 3;
                        sounds = D_800A2F84;
                        second = (((u32)func_150ADA20() & 1) + first + 1) % 3;
                        first = sounds.id[first];
                        second = sounds.id[second];
                        func_10010F30(695, 32767, 64, 0, 0);
                        func_10010F30(first, 32767, 10, 0, 0);
                        func_10010F30(second, 32767, 54, 0, 0);
                        first = (u32)func_150ADA20() % 5;
                        second = (((u32)func_150ADA20() & 3) + first + 1) % 5;
                        func_1000FA64(first + 689, *(s16 *)(actor + 16), *(s16 *)(actor + 18),
                                      *(s16 *)(actor + 20), 16384, 10001, 10000, (s32)func_1000EC24,
                                      (void *)0x1001E, 0, 512, 0);
                        func_1000FA64(second + 689, *(s16 *)(actor + 16), *(s16 *)(actor + 18),
                                      *(s16 *)(actor + 20), 16384, 10001, 10000, (s32)func_1000EC24,
                                      (void *)0x1001E, 0, 0, 0);
                        first = (u32)func_150ADA20() % 5;
                        second = (((u32)func_150ADA20() & 3) + first + 1) % 5;
                        func_1000FA64(first + 689, *(s16 *)(actor + 16), *(s16 *)(actor + 18),
                                      *(s16 *)(actor + 20), 16384, 10001, 10000, (s32)func_1000EC24,
                                      (void *)60, 0, 768, 0);
                        func_1000FA64(second + 689, *(s16 *)(actor + 16), *(s16 *)(actor + 18),
                                      *(s16 *)(actor + 20), 16384, 10001, 10000, (s32)func_1000EC24,
                                      (void *)60, 0, 256, 0);
                        break;
                    case 2:
                        break;
                    case 3:
                        func_150B2740(*(s32 *)(child + 0x3C) >> 8, 255);
                        break;
                }
            }
            actor[0x8A] = 255;
            child[0x6E] = 1;
            if (third) third[0x6E] = 1;
            *(s32 *)(actor + 0x80) += D_800BE9E4 * 30;
            if (*(s32 *)(actor + 0x80) >= 255) {
                *(s32 *)(actor + 0x80) = 255;
                state = 3;
            }
            if (*(s32 *)(actor + 0x3C) != 255) {
                func_15173C60(*(s32 *)(actor + 0x80), *(s32 *)(actor + 0x3C));
            }
            if (state == 3) {
                *(s32 *)(actor + 0x7C) = 0;
                *(s32 *)(actor + 0x80) = 0;
            }
        }
    }
    actor[0x73] &= ~3;
    actor[0x73] |= state;
}

void func_1511CB2C(s32 arg0, f32 *arg1) {
    *arg1 = D_800A31F4;
}

extern f32 D_800A31F8, D_800A31FC;
extern s32 D_800902D8;
void func_15094AB8(Vtx *, s16 *, s32, f32, s32, s32);

typedef struct {
    u8 *phase;
    u16 angle, speed;
    f32 height;
    s32 handle;
    u8 fade, offset, pulse, lag;
    f32 rotation;
    s16 (*uv)[2];
} WaveSurfaceState;

typedef struct {
    u8 pad00[16];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Vtx *buffers[2], *base;
    u8 pad2C[0x46], variant, pad73[9];
    WaveSurfaceState *state;
    u8 pad80[10], alpha;
} WaveSurface;

void func_1511CB44(WaveSurface *mesh) {
    Vtx *dst;
    Vtx *src;
    s32 i;
    WaveSurfaceState *state;
    f32 scale, origin, distance;
    s32 fresh;
    f32 wave, y, z;
    u16 speed, half;
    u8 angle, shade, lag;
    f32 minimum, boundary;
    u8 framePad[8];
    s32 mode;
    f32 step = 0.0f;
    s32 width, height;

    if (D_800BE9F0 == 4) {
        mode = 0;
    } else if (D_800BE9F0 == 19) {
        mode = 1;
        if (mesh->variant == 254) {
            step = D_800A31F8;
            width = 32;
            height = 32;
        }
    } else {
        return;
    }
    func_1511CB2C((s32)mesh, &origin);
    origin -= mesh->z;
    if (mesh->state == NULL) {
        fresh = 1;
        state = mesh->state = (WaveSurfaceState *)allocate_memory(sizeof(WaveSurfaceState), 1, 0, 0);
        state->phase = (u8 *)allocate_memory(mesh->count, 1, 0, 0);
        if (step != 0.0f) {
            /* Rotate from the original texture coordinates, centered on (8192, 8192). */
            state->uv = (s16 (*)[2])allocate_memory(mesh->count * 4, 1, 0, 0);
            for (i = 0; i < mesh->count; i++) {
                state->uv[i][0] = mesh->base[i].v.tc[0] - 8192;
                state->uv[i][1] = mesh->base[i].v.tc[1] - 8192;
            }
            state->rotation = 0.0f;
        }
    } else {
        fresh = 0;
    }
    state = mesh->state;
    if (fresh) {
        if (mode == 0) {
            state->speed = 474;
            state->height = 100.0f;
            state->lag = 109;
            scale = D_800A31FC;
        } else {
            state->speed = 601;
            state->height = 36.0f;
            state->lag = 109;
            scale = 1.0f;
        }
        state->angle = 0;
        dst = mesh->buffers[D_800BE9C0];
        src = mesh->base;
        for (i = 0; i < mesh->count; i++, dst++, src++) {
            distance = origin - mesh->base[i].v.ob[2];
            state->phase[i] = (u32)(distance * scale);
            dst->v.ob[0] = src->v.ob[0] + mesh->x;
            dst->v.ob[2] = src->v.ob[2] + mesh->z;
        }
        /* Variant 242 keeps per-vertex shading. The other category 4 surfaces pulse alpha. */
        state->pulse = 0;
        state->fade = 0;
        if (D_800BE9F0 == 4 && mesh->variant != 242) {
            state->offset = mesh->variant == 241 ? 0 : 128;
            state->pulse = 1;
        }
        if (mode == 1) {
            state->handle = func_15195FB0((u8 *)mesh, D_800902D8, 0, 0, 0, 0, 8);
        }
    }
    dst = mesh->buffers[D_800BE9C0];
    src = mesh->base;
    minimum = 0.81f;
    boundary = 12000.0f;
    angle = state->angle >> 8;
    for (i = 0; i < mesh->count; i++, dst++, src++) {
        wave = func_150489B0(state->phase[i] + angle);
        y = src->v.ob[1] + mesh->y + wave * state->height;
        if (mode == 0) {
            z = src->v.ob[2] + mesh->z;
            /* Below the boundary the rescaled wave also drives the vertex shade. */
            if (z < boundary) {
                wave += 1.0f;
                wave *= 0.5f;
                distance = (z - boundary) * ((1.0f - minimum) * wave + minimum);
                z = boundary + distance;
                dst->v.ob[2] = z;
            }
        }
        dst->v.ob[1] = y;
        if (!state->pulse) {
            wave += 1.0f;
            shade = 32.5f * wave + 190.0f;
            dst->v.cn[0] = shade;
            dst->v.cn[1] = shade;
            dst->v.cn[2] = shade;
        }
    }
    speed = state->speed;
    if (mode == 0) {
        /* Modulate the phase speed with a delayed sample of the same wave. */
        half = state->speed >> 1;
        lag = state->lag;
        wave = func_150489B0((state->angle >> 8) + lag);
        speed = half + (wave + 1.0f) * 0.5f * half;
    }
    state->angle -= speed * D_800BE9E4;
    if (state->pulse) {
        state->fade += D_800BE9E4 * 2;
        mesh->alpha = (func_150489B0(state->fade + state->offset) + 1.0f) * 0.5f * 205.0f + 50.0f;
    }
    if (step != 0.0f) {
        func_15094AB8(mesh->buffers[D_800BE9C0], state->uv[0], mesh->count, state->rotation, width, height);
        state->rotation += step;
        if (state->rotation >= 360.0f) {
            state->rotation -= 360.0f;
        } else if (state->rotation < 0.0f) {
            state->rotation += 360.0f;
        }
    }
}


/* Cache original S coordinates, follow the linked animation phase, then
 * write the active vertex buffer. The brightness clock belongs to the preset. */
void func_1511D394(u8 *record) {
    u8 *state;
    s32 pad0[2];
    u8 offset;
    s16 *existing;

    f32 target;
    s32 shiftS, packed;
    s32 rangeS, baseS, rangeT;
    s32 i;
    s16 *coords;
    UVWave1511D394 *wave;
    f32 gain;
    s32 fresh;
    f32 vertical;
    f32 acceleration;
    s32 phase;
    f32 delta;

    packed = *(s32 *)(record + 0x3C);
    state = func_151149AC(packed & 0xFF);
    if (state == NULL) return;
    state = *(u8 **)(state + 0x7C);
    if (state == NULL) return;
    wave = &D_80089444[(*(s32 *)(record + 0x3C) >> 8) & 0xFF];
    rangeS = wave->rangeS;
    baseS = wave->baseS;
    offset = wave->phaseOffset;
    gain = wave->gain;
    acceleration = wave->acceleration;

    rangeT = wave->rangeT;

    existing = *(s16 **)(record + 0x7C);

    if (existing == NULL) {
        coords = (s16 *)allocate_memory(*(u16 *)(record + 0x16) * 2, 1, 0, 0);
        *(s16 **)(record + 0x7C) = coords;
        for (i = 0; i < *(u16 *)(record + 0x16); i++) {
            coords[i] = (*(Vtx **)(record + 0x28))[i].v.tc[0];
        }
        wave->brightnessPhase = 0;
        fresh = 1;
    } else {
        coords = existing;
        fresh = 0;
    }

    phase = *(u16 *)(state + 4);
    phase = ((phase >> 8) + offset) & 0xFF;
    target = (func_150489B0(phase & 0xFF) + 1.0f) * 0.5f;
    vertical = (func_15048A40(phase & 0xFF) + 0.5f) * 0.5f;
    if (fresh) {
        *(f32 *)(record + 0x84) = target;
        *(f32 *)(record + 0x80) = 0.0f;
    } else {
        delta = (target - *(f32 *)(record + 0x84)) * gain;
        if (delta > 0.0f) {
            *(f32 *)(record + 0x80) += acceleration;
            if (*(f32 *)(record + 0x80) > delta) *(f32 *)(record + 0x80) = delta;
        } else {
            *(f32 *)(record + 0x80) -= acceleration;
            if (*(f32 *)(record + 0x80) < delta) *(f32 *)(record + 0x80) = delta;
        }
        *(f32 *)(record + 0x84) += *(f32 *)(record + 0x80);
    }

    shiftS = (s32)(*(f32 *)(record + 0x84) * rangeS) + baseS;
    rangeT = (s32)(rangeT * vertical);
    if ((*(Vtx **)(record + 0x20 + D_800BE9C0 * 4))->v.tc[1] > 2048) rangeT -= 2048;
    for (i = 0; i < *(u16 *)(record + 0x16); i++) {
        ((Vtx **)(record + 0x20))[D_800BE9C0][i].v.tc[0] = coords[i] - shiftS;
        ((Vtx **)(record + 0x20))[D_800BE9C0][i].v.tc[1] =
            ((Vtx **)(record + 0x20))[!D_800BE9C0][i].v.tc[1] + rangeT;
    }

    wave->brightnessPhase += (u32)D_800BE9E4 * 2;
    phase = wave->brightnessPhase + wave->brightnessOffset;
    record[0x8A] = (func_150489B0(phase & 0xFF) + 1.0f) * 0.5f * 205.0f + 50.0f;
}

s32 allocate_memory(s32, s32, s32, s32);
typedef struct {
    s16 *coordinates;
    s32 material;
    s32 animation;
} VertexUVOffsetState1511D7BC;
f32 func_150489B0(u8);

/* Retain original UVs and apply lookup-driven offsets to the active vertex bank. */
void func_1511D7BC(u8 *record) {
    VertexUVOffsetState1511D7BC *existing;
    s32 index;
    s16 *coordinates;
    s32 amplitudeS;
    s32 amplitudeT;
    u32 rate;
    f32 cosine;
    f32 sine;
    u8 angle;
    VertexUVOffsetState1511D7BC *state;

    existing = *(VertexUVOffsetState1511D7BC **)(record + 0x7C);
    state = existing;
    if (existing == NULL) {
        state = (VertexUVOffsetState1511D7BC *)allocate_memory(12, 1, 0, 0);
        *(VertexUVOffsetState1511D7BC **)(record + 0x7C) = state;
        state->material = 0;
        state->animation = 0;
        coordinates = (s16 *)allocate_memory(*(u16 *)(record + 0x16) * 4, 1, 0, 0);
        index = 0;
        state->coordinates = coordinates;
        if (*(u16 *)(record + 0x16) > 0) {
            do {
                coordinates[index * 2] = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + index * 16 + 8);
                coordinates[index * 2 + 1] = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + index * 16 + 10);
                index++;
            } while (index < *(u16 *)(record + 0x16));
            index = 0;
        }
    } else {
        index = 0;
        coordinates = state->coordinates;
    }
    amplitudeS = *(s32 *)(record + 0x3C) & 0xFFF;
    amplitudeT = (*(s32 *)(record + 0x3C) >> 12) & 0xFFF;
    rate = (*(s32 *)(record + 0x3C) >> 24) & 0xFF;
    angle = (*(s32 *)(record + 0x80) >> 4) & 0xFF;
    sine = func_15048A40(angle);
    cosine = func_150489B0(angle);
    *(u32 *)(record + 0x80) += rate * (u32)D_800BE9E4;
    if (*(u16 *)(record + 0x16) > 0) {
        amplitudeS = (s16)(s32)((f32)amplitudeS * cosine);
        amplitudeT = (s16)(s32)((f32)amplitudeT * sine);
        do {
            *(s16 *)((u8 *)*(Vtx **)(record + 0x20 + D_800BE9C0 * 4) + index * 16 + 8) = coordinates[index * 2] + amplitudeS;
            *(s16 *)((u8 *)*(Vtx **)(record + 0x20 + D_800BE9C0 * 4) + index * 16 + 10) = coordinates[index * 2 + 1] + amplitudeT;
            index++;
        } while (index < *(u16 *)(record + 0x16));
    }
    func_1511A494(record, &state->material, &state->animation);
}

extern f64 D_800A3208;
s32 allocate_memory(s32, s32, s32, s32);
void func_15094AB8(Vtx *, s16 *, s32, f32, s32, s32);

/* Retain original UV pairs, initialize both vertex banks, and advance their phase. */
void func_1511D9E4(u8 *record) {
    s16 *coordinates;
    f32 angularSpeed;
    s32 packed;
    s32 textureSpanT;
    s32 textureSpanS;
    s32 index;
    s32 uvOffset;
    s32 positionOffset;
    u8 *existing;
    u8 *created;
    u8 *cursor;

    existing = *(u8 **)(record + 0x7C);
    if (existing == NULL) {
        created = (u8 *)allocate_memory(*(u16 *)(record + 0x16) * 4, 1, 0, 0);
        *(u8 **)(record + 0x7C) = created;
        coordinates = (s16 *)created;
        index = 0;
        uvOffset = 0;
        cursor = created;
        if (*(u16 *)(record + 0x16) > 0) {
            do {
                index++;
                cursor += 4;
                *(s16 *)(cursor - 4) = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + uvOffset + 8) - 0x2000;
                *(s16 *)(cursor - 2) = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + uvOffset + 10) - 0x2000;
                uvOffset += 16;
            } while (index < *(u16 *)(record + 0x16));
            index = 0;
        }
        positionOffset = 0;
        if (*(u16 *)(record + 0x16) > 0) {
            do {
                index++;
                *(s16 *)((u8 *)*(Vtx **)(record + 0x20) + positionOffset) =
                    *(s16 *)((u8 *)*(Vtx **)(record + 0x24) + positionOffset) = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + positionOffset) + *(s16 *)(record + 0x10);
                *(s16 *)((u8 *)*(Vtx **)(record + 0x20) + positionOffset + 2) =
                    *(s16 *)((u8 *)*(Vtx **)(record + 0x24) + positionOffset + 2) = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + positionOffset + 2) + *(s16 *)(record + 0x12);
                *(s16 *)((u8 *)*(Vtx **)(record + 0x20) + positionOffset + 4) =
                    *(s16 *)((u8 *)*(Vtx **)(record + 0x24) + positionOffset + 4) = *(s16 *)((u8 *)*(Vtx **)(record + 0x28) + positionOffset + 4) + *(s16 *)(record + 0x14);
                positionOffset += 16;
            } while (index < *(u16 *)(record + 0x16));
        }
    } else {
        coordinates = (s16 *)existing;
    }
    packed = *(s32 *)(record + 0x3C);
    textureSpanT = packed >> 16;
    textureSpanS = packed >> 24;
    angularSpeed = (f32)((f64)(f32)(s16)packed * D_800A3208);
    *(f32 *)(record + 0x80) = *(f32 *)(record + 0x80) + angularSpeed * (f32)D_800BE9E4;
    func_15094AB8(*(Vtx **)(record + 0x20 + D_800BE9C0 * 4), coordinates,
                  *(u16 *)(record + 0x16), *(f32 *)(record + 0x80), textureSpanS, textureSpanT & 0xFF);
}

extern f32 D_800A3210, D_800A3214;
s32 allocate_memory(s32, s32, s32, s32);
f32 cosf(f32);

/* Update the object's four-mode angle state and retained phase. */
void func_1511DBC4(u8 *object) {
    s32 mode;
    f32 *state;
    f32 *existing = *(f32 **)(object + 0x7C);

    if (existing == NULL) {
        existing = (f32 *)allocate_memory(16, 1, 0, 0);
        *(f32 **)(object + 0x7C) = existing;
        existing[0] = 0.0f;
        existing[1] = 0.0f;
        existing[2] = 0.0f;
        existing[3] = D_800A3210;
        state = existing;
    } else {
        state = existing;
    }
    mode = object[0x73] & 3;
    if (mode == 0) {
        *(f32 *)(object + 8) = 0.0f;
    } else if (mode == 3) {
        *(f32 *)(object + 8) = 90.0f;
        *(f32 *)(object + 8) += cosf(state[0] * D_800A3214) * 0.5f;
        state[0] += 3.0f * (f32)D_800BE9E4;
    } else if (mode == 2) {
        if (*(f32 *)(object + 8) == 0.0f) {
            state[1] = 0.0f;
            state[2] = 0.0f;
        }
        state[2] += state[3];
        state[1] += state[2];
        *(f32 *)(object + 8) += state[1];
        if (90.0f <= *(f32 *)(object + 8)) {
            mode = 3;
            *(f32 *)(object + 8) = 90.0f;
        }
    } else {
        if ((f32)D_800BE9E4 < *(f32 *)(object + 8)) {
            *(f32 *)(object + 8) -= (f32)D_800BE9E4;
        } else {
            *(f32 *)(object + 8) = 0.0f;
            mode = 0;
        }
    }
    object[0x73] &= ~3;
    object[0x73] |= mode;
}

void func_10010630(u16, struct127 *, s32, s16, u16);
void func_10010558(u16, struct127 *, s32, s16, u16, s32);

/* Select the scene record's sound and any extra sound for this actor type. */
void func_1511DD98(u8 *record, struct127 *actor) {
    s32 sound = 0;
    s32 volume = 26000;
    s32 isType3B = actor->id == 0x3B;
    s32 isType80 = actor->id == 0x80;

    switch (*(u16 *)(record + 0x54)) {
        case 0x39:
        case 0x5C:
        case 0x5D:
        case 0x5E:
            if (isType3B) {
                func_10010630(0x542, actor, 26000, 100, 1000);
            } else if (isType80) {
                func_10010630(0x567, actor, 26000, 100, 1000);
            }
            sound = 0x2B0;
            break;
        case 0x3A:
            if (isType3B) {
                sound = (func_150ADA20() & 1) + 0x53E;
            } else if (isType80) {
                sound = 0x567;
            } else {
                sound = 0x60A;
            }
            break;
        case 0x3B:
        case 0x51:
            sound = 0x181;
            break;
        case 0x3C:
        case 0x6A:
            sound = 0xB1;
            break;
        case 0x3D:
        case 0x6B:
            sound = 0x442;
            break;
        case 0x3E:
            sound = 0x444;
            break;
        case 0x46:
            sound = 0x2F0;
            break;
        case 0x47:
            sound = 0x4A3;
            break;
        case 0x50:
        case 0x55:
            sound = (func_150ADA20() & 1) + 11;
            break;
        case 0x52:
        case 0x58:
            sound = 0x510;
            break;
        case 0x53:
            sound = 0x2AF;
            if (isType80) {
                func_10010558(0x567, actor, 32000, 100, 1000, 30);
            }
            break;
        case 0x56:
            if (isType80) {
                func_10010630(0x567, actor, 26000, 100, 1000);
            }
            sound = 0x5AE;
            break;
        case 0x57:
        case 0x6D:
        case 0x6E:
            sound = 0x51;
            volume = 9000;
            break;
        case 0x64:
        case 0x65:
            sound = 0x629;
            volume = 32767;
            break;
    }
    if (sound) {
        func_10010630(sound, actor, volume, 100, 1000);
    }
}

extern f32 D_800A32F0, D_800A32F4, D_800A32F8, D_800A32FC, D_800A3300;
extern f32 D_800A3304, D_800A3308, D_800A330C, D_800A3310, D_800A3314, D_800A3318;
u16 *func_1509B570(s32);
struct126 *func_1503195C(struct127 *, s32, s32);
void func_151D6970(u8 *, s32);

typedef struct {
    u16 tiltPhase, liftPhase, stage, pulsePhase;
    f32 amplitude, size;
} PickupState1511DF6C;

typedef struct {
    f32 tilt, spin;
    u8 reserved08[8];
    s16 x, y, z, reserved16;
    f32 lift;
    u8 reserved1C[16];
    f32 scale[3];
    u8 reserved38[0x1C];
    u16 model;
    u8 reserved56[0x18];
    u8 inactive, reserved6F[13];
    PickupState1511DF6C *state;
    s32 collector, filter;
} ScenePickup1511DF6C;

/* Scene action 40. Animate the pickup and let the first eligible actor collect it. */
void func_1511DF6C(u8 *record) {
#define PICKUP ((ScenePickup1511DF6C *)record)
    PickupState1511DF6C *state;
    struct127 *actor;
    f32 radius;
    s32 blocked;
    u16 height, width, depth;
    f32 distanceSq, dx, dz;
    u16 *object;
    s32 value, exclusion;
    s32 mode;

    if (!PICKUP->state) {
        state = PICKUP->state =
            (PickupState1511DF6C *)allocate_memory(sizeof(PickupState1511DF6C), 1, 0, 0);
        bzero(state, sizeof(PickupState1511DF6C));
        state->size = PICKUP->scale[0];
        PICKUP->scale[2] = 0.0f;
        PICKUP->scale[1] = 0.0f;
        PICKUP->scale[0] = 0.0f;
    } else {
        state = PICKUP->state;
    }

    blocked = 0;
    exclusion = -1;
    switch (PICKUP->model) {
        case 0x54:
            exclusion = 0x17;
            if (D_800BE9F0 == 0x2D) {
                object = func_1509B570(0xBA);
                if (object) {
                    value = *(s32 *)((u8 *)object + 0x1FE4);
                    if (value <= 0) blocked = 1;
                }
            }
            /* fall through */
        default:
            PICKUP->spin += D_800BE9E4 * D_800A32F0;
            PICKUP->tilt = 8.0f * cosf((u32)state->tiltPhase * D_800A32F4);
            PICKUP->lift = 12.0f * cosf((u32)state->liftPhase * D_800A32F8);
            state->tiltPhase = (u32)((u32)state->tiltPhase + D_800BE9E4 * D_800A32FC);
            state->liftPhase = (u32)((u32)state->liftPhase + D_800BE9E4 * D_800A3300);
            break;
        case 0x59:
        case 0x5A:
            break;
    }

    if (state->stage < 3 && !blocked && D_8008FD8C > 0) {
        actor = D_800CC2D0;
        do {
            if (!actor->interaction_state || actor->health <= 0 || actor->unk127 == 0xFF) goto nextActor;
            if (!actor->unk300) goto nextActor;
            mode = PICKUP->filter;
            if ((mode == 1 && ((u8 *)actor)[0x128]) ||
                (mode == 2 && !((u8 *)actor)[0x128]) ||
                (mode == 3 && (((u8 *)actor)[0x128] & 1))) goto nextActor;
            if (exclusion != -1 && func_1503195C(actor, exclusion, 0)) goto nextActor;

            radius = 100.0f;
            /* Keep the horizontal distance calculation together before reusing dx. */
            do {
                dx = PICKUP->x - actor->x_position;
                dz = PICKUP->z - actor->z_position;
                distanceSq = dx * dx + dz * dz;
            } while (0);
            dx = (((s8 *)actor->unk31C)[0x1AF] & 255) * 0.015625f;
            if (((u8 *)actor->unk31C)[0x84]) dx *= D_800A3304;
            radius *= dx;
            if (distanceSq < radius * radius) {
                func_1507C3E0(actor, &height, &width, &depth);
                if (PICKUP->y < *(f32 *)((u8 *)actor + 0x17C) &&
                    actor->y_position < PICKUP->y + radius &&
                    PICKUP->y - radius < actor->y_position + (s16)height) {
                    PICKUP->collector = actor->unique_id;
                    state->stage = 3;
                    func_1511DD98(record, actor);
                    func_151D6970((u8 *)actor, (s32)record);
                    break;
                }
            }
nextActor:
            actor++;
        } while (actor < &D_800CC2D0[D_8008FD8C]);
    }

    if (state->stage == 0) {
        PICKUP->scale[2] += D_800A3308 * state->size;
        if (PICKUP->scale[2] >= state->size) {
            PICKUP->scale[2] = state->size;
            state->pulsePhase = 0;
            state->stage++;
            state->amplitude = D_800A330C;
        }
        PICKUP->scale[0] = PICKUP->scale[1] = PICKUP->scale[2];
    } else if (state->stage == 1) {
        state->amplitude -= D_800A3310 * state->size;
        if (state->amplitude <= 0.0f) {
            state->stage++;
            state->amplitude = 0.0f;
        }
        PICKUP->scale[2] = cosf((u32)state->pulsePhase * D_800A3314) * state->amplitude + state->size;
        PICKUP->scale[0] = PICKUP->scale[1] = PICKUP->scale[2];
        state->pulsePhase += (u32)D_800BE9E4 * 5651;
    } else if (state->stage == 2) {
        return; /* Hold at full size until collection. */
    } else if (state->stage == 3) {
        PICKUP->scale[2] -= D_800A3318 * state->size;
        if (PICKUP->scale[2] <= 0.0f) {
            state->stage = 0;
            PICKUP->inactive = 1;
            PICKUP->scale[2] = 0.0f;
        }
        PICKUP->scale[0] = PICKUP->scale[1] = PICKUP->scale[2];
    }
#undef PICKUP
}

extern f32 D_800A3354, D_800A3358, D_800A335C, D_800A3360;
extern f32 D_800A3364, D_800A3368;
extern f64 D_800A3370;

typedef struct {
    f32 angle[3];
    u8 reserved0C[0x30];
    s32 control;
    u8 reserved40[0x33];
    u8 flags;
    u8 reserved74[8];
    s32 initialized, command;
    f32 origin;
} AngleMotion1511E780;

/* Apply a commanded turn or oscillation and preserve the upper flag bits. */
void func_1511E780(AngleMotion1511E780 *actor) {
    f32 step, extent, speed;
    s32 phase, mode, direction, sound;

    phase = actor->flags & 3;
    direction = -1;
    if (actor->command == 1) {
        if (phase == 0 || phase == 1) {
            phase = 2;
            direction = 0;
        }
        step = 1.0f;
    } else if (actor->command == 0) {
        if (phase == 3 || phase == 2) {
            phase = 1;
            direction = 1;
        }
        step = -1.0f;
    } else {
        step = 90.0f;
    }
    if (direction != -1) {
        sound = actor->control & 0xFFFF;
        sound = D_80089260[sound].soundIds[direction];
        if (sound > 0) {
            func_15114D24((u8 *)actor, sound, 24000, 200, 2500, 0);
        }
    }

    step *= D_800BE9E4;
    mode = actor->control >> 16;
    extent = 70.0f;
    speed = 6.0f;
    switch (mode) {
        case 6:
            speed = 3.0f;
            extent = 82.0f;
            break;
        case 2:
        case 4:
            extent = 80.0f;
            break;
    }

    switch (mode) {
        case 0:
            if (!actor->initialized) actor->origin = actor->angle[2];
            actor->angle[2] -= step * speed;
            if (actor->angle[2] > actor->origin) {
                actor->angle[2] = actor->origin;
                phase = 0;
            }
            if (actor->angle[2] < -110.0f) {
                actor->angle[2] = -110.0f;
                phase = 3;
            }
            break;
        case 3:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] -= step * 3.0f;
            if (actor->angle[1] < 260.0f) {
                actor->angle[1] = 260.0f;
                phase = 3;
            }
            if (actor->angle[1] > actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            break;
        case 2:
        case 8:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] += step * speed;
            if (actor->angle[1] > actor->origin + extent) {
                actor->angle[1] = actor->origin + extent;
                phase = 3;
            }
            if (actor->angle[1] < actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            break;
        case 4:
        case 6:
        case 7:
            if (!actor->initialized) actor->origin = actor->angle[1];
            actor->angle[1] -= step * speed;
            if (actor->angle[1] > actor->origin) {
                actor->angle[1] = actor->origin;
                phase = 0;
            }
            if (actor->angle[1] < actor->origin - extent) {
                actor->angle[1] = actor->origin - extent;
                phase = 3;
            }
            break;
        case 10:
            actor->origin += D_800A3354;
            /* fall through */
        case 11:
            actor->origin += D_800A3358 * D_800BE9E4;
            actor->angle[2] = sinf(actor->origin) * 10.0f;
            if (actor->origin > D_800A335C) {
                actor->origin -= D_800A3360 * (((u32)func_150ADA20() & 4) + 1);
                func_15114D24((u8 *)actor, 0x503, 8000, 150, 600, 0);
            }
            break;
        case 12:
            actor->origin += D_800A3364;
            /* fall through */
        case 13:
            actor->origin += D_800A3368 * D_800BE9E4;
            actor->angle[2] = D_800A3370 - sinf(actor->origin) * 10.0f;
            break;
    }
    actor->initialized = 1;
    actor->flags &= ~3;
    actor->flags |= phase;
}

typedef struct {
    u8 pad00[0x12];
    s16 height;
    s16 z;
    u8 pad16[0x26];
    s32 slow;
    u8 pad40[0x2E];
    u8 inactive;
    u8 pad6F[3];
    u8 variant;
    u8 pad73[9];
    s32 initialized;
    s32 active;
    f32 base;
} Motion1511EC50;

/* Scene action 67 stops after crossing the upper limit or settles at the saved height. */
void func_1511EC50(Motion1511EC50 *record) {
    f32 step;

    if (!record->initialized) {
        record->base = record->height;
    }
    step = D_800BE9E4 * 4.0f;
    if (record->slow) {
        step *= 0.25f;
    }
    if (record->active) {
        record->height += step * 5.0f;
        if (record->height > record->base + 500.0f) {
            record->height = record->base + 500.0f;
            record->inactive = 1;
        }
    } else {
        record->height -= step;
        if (record->height < record->base) {
            record->height = record->base;
        }
    }
    record->initialized = 1;
}

/* Scene action 68 slides 350 units along Z or returns to the saved position. */
void func_1511ED84(Motion1511EC50 *record) {
    f32 step;
    s32 reverse;

    if (!record->initialized) {
        record->base = record->z;
    }
    step = D_800BE9E4 * 4.0f;
    reverse = 1 - (record->variant & 1);
    if (record->active) {
        if (reverse & 1) {
            record->z += step;
            if (record->z > record->base) {
                record->z = record->base;
            }
        } else {
            record->z -= step;
            if (record->z < record->base) {
                record->z = record->base;
            }
        }
    } else if (reverse & 1) {
        record->z -= step;
        if (record->z < record->base - 350.0f) {
            record->z = record->base - 350.0f;
        }
    } else {
        record->z += step;
        if (record->z > record->base + 350.0f) {
            record->z = record->base + 350.0f;
        }
    }
    record->initialized = 1;
}

extern f32 D_800A3378;
extern s32 D_80082FA0;
s32 func_151239CC(u8 *, s32);
s32 func_15123934(u8 *, s32, s32, s32, s32);
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
f32 sqrtf(f32);

typedef struct {
    f32 x, y, z, radius, angle, dx, dz;
    s16 timer;
    u8 reserved[6];
} ArcState1511EF40;
typedef struct {
    u8 pad[16];
    s16 x, y, z;
    u8 pad16[0x58];
    u8 done;
    u8 pad6F[13];
    ArcState1511EF40 *arc;
    s32 phase, index;
} ArcObject1511EF40;
typedef struct { f32 x, y, z; } ArcPoint1511EF40;

/* Follow a half ellipse from the indexed position to marker 40. The actor
 * receives the previous frame's coordinates before the arc advances. */
void func_1511EF40(ArcObject1511EF40 *obj) {
    struct127 *pos;
    f32 x, y, z;
    f32 angle;
    f32 sine;
    u8 *actor;
    ArcState1511EF40 *arc;

    if (obj->arc == NULL) {
        arc = obj->arc = (ArcState1511EF40 *)allocate_memory(0x24, 1, 0, 0);
        bzero(arc, 0x24);
    } else {
        arc = obj->arc;
    }
    if (arc->timer > 0) {
        arc->timer -= D_800BE9E4;
        if (arc->timer <= 0) {
            actor = D_800DBFF0 + obj->index * 0x9A0;
            func_151239CC(actor, 10);
        }
    }
    if (obj->phase == 1) {
        pos = &D_800CC2D0[obj->index];
        obj->x = pos->x_position;
        /* Retail truncates the source height before applying the lift. */
        obj->y = (s16)pos->y_position + 100;
        obj->z = pos->z_position;
        func_15086CBC(func_15086D48(40), &x, &y, &z);
        arc->dx = (x - pos->x_position) * 0.5f;
        arc->dz = (z - pos->z_position) * 0.5f;
        arc->x = pos->x_position + arc->dx;
        arc->y = pos->y_position + 100.0f;
        arc->z = pos->z_position + arc->dz;
        arc->radius = sqrtf(arc->dx * arc->dx + arc->dz * arc->dz);
        arc->angle = -90.0f;
        obj->phase = 2;
    } else if (obj->phase == 2) {
        if (obj->index <= D_80082FA0) {
            actor = D_800DBFF0 + obj->index * 0x9A0;
            if (*(s32 *)(actor + 0x2C) != 0x400000) {
                func_15123934(actor, 0x400000, 0, *(s32 *)(actor + 0x134), 10);
            }
            *(f32 *)(actor + 0x2BC) = obj->x;
            *(f32 *)(actor + 0x2C0) = obj->y;
            *(f32 *)(actor + 0x2C4) = obj->z;
            *(ArcPoint1511EF40 *)(actor + 0x2A4) = *(ArcPoint1511EF40 *)(actor + 0x2BC);
            *(f32 *)(actor + 0x2F8) = 0.0f;
            *(f32 *)(actor + 0x300) = 0.0f;
            *(f32 *)(actor + 0x2FC) = 300.0f;
            arc->timer = 60;
        }
        angle = arc->angle * D_800A3378 / 180.0f;
        obj->y = cosf(angle) * arc->radius + arc->y;
        sine = sinf(angle);
        obj->x = arc->x + arc->dx * sine;
        obj->z = arc->z + arc->dz * sine;
        arc->angle += D_800BE9E4;
        /* Exactly 90 degrees still gets a final update on the next tick. */
        if (arc->angle > 90.0f) {
            arc->angle = 90.0f;
            obj->phase = 0;
            obj->done = 1;
            if (obj->index <= D_80082FA0) func_151239CC(actor, 10);
        }
    }
}

/* Position category-0x35 attachments from their linked actor's matrix.
 * Two expected-word guards preserve retail's 0x90-byte matrix frame. */
void func_1511F31C(u8 *object) {
    f32 matrix[4][4];
    f32 x;
    f32 y;
    f32 z;
    u8 *actor;
    u16 selector = *(u16 *)(object + 0x3E);

    if (*(u16 *)(object + 0x54) == 0x8005 && D_800BE9F0 == 0x35) {
        actor = func_151149AC(selector & 0xFF);
        if (actor != NULL) {
            func_1511490C(matrix, actor);
            func_150A7960(matrix, -3.0f, 223.0f, 549.0f, &x, &y, &z);
            *(s16 *)(object + 0x10) = (s16)(s32)x;
            *(s16 *)(object + 0x12) = (s16)(s32)y;
            *(s16 *)(object + 0x14) = (s16)(s32)z;
        }
    }
}

typedef struct {
    u8 pad00[0x3C];
    s32 durations;
    u8 pad40[0x2E];
    u8 inactive;
    u8 pad6F[0xD];
    s32 initialized;
    s32 delay;
    s32 remaining;
    u8 pad88[2];
    u8 opacity;
} Fade1511F3E8;

/* Scene action 63 counts down a delay before fading the record out. */
void func_1511F3E8(Fade1511F3E8 *record) {
    s32 duration;

    if (!record->initialized) {
        duration = record->durations;
        record->delay = ((duration >> 16) & 0xFFFF) * 60;
        record->initialized = 1;
    }
    duration = (record->durations & 0xFFFF) * 60;
    if (record->delay) {
        if (record->delay > D_800BE9E4) {
            record->delay -= D_800BE9E4;
        } else {
            record->delay = 0;
            record->remaining = duration;
        }
    } else if (record->remaining > D_800BE9E4) {
        record->remaining -= D_800BE9E4;
        record->opacity = (record->remaining * 255) / duration;
    } else {
        record->inactive = 1;
    }
}

/* Advance two staged coordinate offsets for four linked records. */
void func_1511F4D0(u8 *record) {
    s32 mode;
    s32 span;
    s32 first;
    s32 second;
    s32 packed;
    s32 existing;
    s32 base[2];
    s32 next;
    s32 divisor;
    s32 quotient;

    mode = record[0x73] & 3;
    if ((record[0x73] & 4) == 4) {
        if (mode == 2) {
            mode = 0;
        } else if (mode == 1) {
            mode = 3;
        }
    }
    span = (s32)(*(f32 *)(record + 0x30) * (f32)*(s32 *)(record + 0x3C));
    packed = *(s32 *)(record + 0x84);
    first = packed & 0xFFFF;
    second = (packed >> 16) & 0xFFFF;
    existing = *(s32 *)(record + 0x7C);
    if (existing == 0) {
        packed = ((u32)*(s16 *)(record + 0x12) << 16) | (*(s16 *)(record + 0x10) & 0xFFFF);
        *(s32 *)(record + 0x7C) = packed;
        if (mode == 3) {
            first = 13;
            second = 13;
            existing = packed;
        } else {
            first = 0;
            second = 0;
            existing = *(s32 *)(record + 0x7C);
        }
    }
    base[0] = (s16)existing;
    base[1] = (s16)((*(s32 *)(record + 0x7C) >> 16) & 0xFFFF);
    if (mode == 2) {
        next = (s32)((u32)first + (u32)D_800BE9E4);
        first = next < 13 ? next : 13;
        if (first >= 9) {
            next = (s32)((u32)second + (u32)D_800BE9E4);
            second = 13;
            if (next < 13) {
                second = next;
            } else {
                mode = 3;
            }
        }
    } else if (mode == 1) {
        next = (s32)((u32)second - (u32)D_800BE9E4);
        second = next > 0 ? next : 0;
        if (second < 4) {
            next = (s32)((u32)first - (u32)D_800BE9E4);
            first = 0;
            if (next > 0) {
                first = next;
            } else {
                mode = 0;
            }
        }
    }
    divisor = 13;
    quotient = (s32)((u32)first * (u32)span) / divisor;
    *(s16 *)(record + 0x12) = (s32)((u32)base[1] + (u32)quotient);
    quotient = (s32)(((u32)span + 1) * (u32)first) / divisor;
    *(s16 *)(record + 0xB2) = (s32)((u32)base[1] - (u32)quotient);
    quotient = (s32)((u32)second * (u32)span) / divisor;
    *(s16 *)(record + 0x150) = (s32)((u32)base[0] - (u32)quotient);
    record[0x73] &= ~3;
    *(s16 *)(record + 0x1F0) = (s32)((u32)base[0] + (u32)quotient);
    *(u32 *)(record + 0x84) = ((u32)first & 0xFFFF) | (((u32)second & 0xFFFF) << 16);
    record[0x73] |= mode;
}

void func_1511F768(u8 *arg0, s32 arg1) {
    if (*(s32 *)(arg0 + 0x80) == 0) {
        *(s32 *)(arg0 + 0x80) = 1;
    }
}

typedef struct {
    u8 reserved00[0x12];
    s16 height;
    u8 reserved14[4];
    f32 offset;
    u8 reserved1C[0x20];
    s32 duration;
    u8 reserved40[0x1C];
    s16 delta;
    u8 reserved5E[0x10];
    u8 finished;
    u8 reserved6F[0x0D];
    u32 phase;
    s32 mode;
    s32 timer;
} HeightPhaseState1511F788;
extern u8 D_800BE9B4;

/* Advance a cosine height phase, timed fall state, and integral height delta. */
void func_1511F788(HeightPhaseState1511F788 *record) {
    u8 resetPhase = D_800BE9B4;
    HeightPhaseState1511F788 *active = record;
    s32 threshold;
    f32 radians;
    s16 previousHeight;
    s32 divisor = 60;

    previousHeight = (s32)((f32)record->height + record->offset);
    threshold = record->duration;
    /* The pinned N64 compiler keeps the low word of this signed product. */
    threshold = threshold * divisor;
    threshold /= divisor;
    if (resetPhase != 0) {
        active->phase = func_150ADA20() & 0xFFFF;
    }
    radians = (f32)(s32)record->phase * 0.0054931640625f;
    record->offset = cosf(radians) * 25.0f;
    record->phase += 10u * (u32)D_800BE9E4;
    if (record->mode == 1) {
        record->timer = (s32)((u32)record->timer + (u32)D_800BE9E4);
        if (threshold < record->timer) {
            record->mode = 2;
        }
    } else if (record->mode == 2) {
        record->height = (s16)((u32)(s32)record->height - (u32)D_800BE9E4);
        if (record->height < -10000) {
            record->finished = 1;
        }
    }
    record->delta = (s32)(((f32)record->height + record->offset) - (f32)previousHeight);
}


void func_1511F92C(u8 *arg0) {
    register u8 *dst = arg0;
    u8 *src = func_151149AC(*(arg0 + 0x3F));

    if (src != NULL) {
        *(s16 *) (dst + 0x10) = *(s16 *) (src + 0x10);
        *(s16 *) (dst + 0x12) = *(s16 *) (src + 0x12);
        *(s16 *) (dst + 0x14) = *(s16 *) (src + 0x14);
    }
}
