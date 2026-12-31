#include <ultra64.h>
#include "structs.h"

/* Recovered actor chain routines for asm/68C70.s. */

extern u8 D_800CC5CB[];
extern void *allocate_memory(s32 size, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_150ADA20(void);

typedef f32 ChainMatrix[4][4];
typedef struct {
    struct17 points[5];
    f32 phase, swing, step, amplitude;
    s16 delay;
    u8 timer;
    u8 pad4F;
} ChainState1503CB98;

void func_1503B7C0(struct127 *object) {
    object->unk31C->unk11C = allocate_memory(0x50, 1, 0, 0);
    bzero(object->unk31C->unk11C, 0x50);
    ((ChainState1503CB98 *)object->unk31C->unk11C)->step = 30.0f;
    ((ChainState1503CB98 *)object->unk31C->unk11C)->delay =
        func_150ADA20() % 30U;
}

extern u16 D_8009877C, D_8009877E;
extern u16 D_80098780[88], D_80098830[3], D_80098836[];
/* Set the ID-classification flag for objects in interaction state one. */
void func_1503B840(struct127 *object) {
    u16 *cursor;
    u16 *end;
    u32 identity;
    s32 index;

    if (object->interaction_state != 1) {
        return;
    }
    /* Test the three priority IDs before the general list. */
    end = D_80098836,
    identity = object->unk84.uh,
    cursor = D_80098830;
    do {
        if (identity == *cursor++) {
            object->unk2FB |= 2;
            return;
        }
    } while ((u32)cursor < (u32)end);
    if (identity == D_8009877C) {
        object->unk2FB |= 1;
        return;
    }
    if (identity == D_8009877E) {
        object->unk2FB |= 1;
        return;
    }
    for (index = 0; index < 88; index++) {
        if (identity == D_80098780[index]) {
            object->unk2FB |= 1;
            return;
        }
    }
}

s32 func_1503B95C(s32 arg0, u8 *arg1) {
    s32 flags = D_800CC5CB[arg0 * 0x32C];

    if (flags & 2) {
        arg1[0x4E] = 0;
        return 0;
    }
    if (flags & 1) {
        return 0;
    }
    return 1;
}

extern struct127 D_800CC2D0[26];
extern u8 D_800C4000, D_800BEAC0, D_800BEA0C, D_800C35EA, D_800C3C9D;
extern s32 D_800BE9E4, D_800DBFF4;
extern struct17 D_800C4008;
extern f32 D_800986F0[], D_80098700[], D_80098710[], D_80098720[], D_80098730[], D_80098740[], D_80098754[],
    D_80098768[];
extern f32 D_80098838, D_8009883C, D_80098840, D_80098844, D_80098848, D_8009884C, D_80098850, D_80098854,
    D_80098858, D_8009885C;
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);
f32 func_150484A0(f32, f32);
f32 func_15048A70(f32, f32);
f32 func_15048360(f32);
void func_1503CB98(s32, s32, f32, ChainState1503CB98 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#define CHAIN_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((hi) < (x) ? (hi) : (x)))

/* Update the four articulated segments before writing their bone matrices. */
void func_1503B9BC(s32 slot) {
    s32 i, j;

    s32 firstBone = 24;
    struct17 direction;
    struct17 forces[5];

    f32 spacing; /* Retail stack spacing. */
    struct17 target;
    f32 cosine, sine;
    f32 x, y, z, inv, diff, angle, weight;
    f32 speed, amount, other;
    f32 *profile;
    f32 unused; /* Preserve retail frame spacing. */
    s32 tracking = 0;
    s32 pad; /* Preserve retail frame spacing. */
    struct17 *dir = &direction;
    f32 blend;
    s32 mode, reset;
    struct127 *obj;
    struct108 *camera;
    f32 *length;
    ChainState1503CB98 *state;
    struct17 *p;
    ChainMatrix *mat;
    f32 cameraPad[2]; /* Preserve the retail frame layout. */
    s32 changed;
    obj = &D_800CC2D0[slot];
    if (!obj->unk31C)
        return;
    if (!obj->unk31C->unk11C)
        func_1503B7C0(obj);
    state = obj->unk31C->unk11C;
    mode = func_1503B95C(slot, (u8 *)state);
    if (!obj->unk1D4) {
        D_800C4000 = (1 << slot) | D_800C4000;
        return;
    }
    if (D_800C4000 & (1 << slot)) {
        D_800C4000 &= ~(1 << slot);
        reset = 1;
    } else
        reset = 0;
    if (D_800DBFF4 || obj->pad2FC[1])
        reset = 1;
    if (reset) {
        state->phase = 0.0f;
        state->swing = 0.0f;
        state->step = 30.0f;
        state->amplitude = 100.0f;
        state->delay = func_150ADA20() % 30U;
    }
    p = forces;
    if (!mode) {
        if (D_800BE9E4 < state->timer) {
            if (!D_800BEAC0)
                state->timer -= D_800BE9E4;
            mode = 2;
        } else
            state->timer = 0;
    }
    mat = (ChainMatrix *)obj->unk1D4;
    D_800C4008.unk0 = (*mat)[3][0];
    D_800C4008.unk4 = (*mat)[3][1];
    D_800C4008.unk8 = (*mat)[3][2];
    /* Preserve translations while the simulation is disabled. */
    if (!mode) {
        for (i = firstBone; i < 28; i++) {
            mat = (ChainMatrix *)((u32)obj->unk1D4 + i * 64);
            state->points[i - firstBone].unk0 = (*mat)[3][0];
            state->points[i - firstBone].unk4 = (*mat)[3][1];
            state->points[i - firstBone].unk8 = (*mat)[3][2];
        }
        return;
    }
    mat = &((ChainMatrix *)obj->unk1D4)[24];
    state->points[0].unk0 = (*mat)[3][0];
    state->points[0].unk4 = (*mat)[3][1];
    state->points[0].unk8 = (*mat)[3][2];
    if (obj->id == 0x80 || obj->id == 0xb0)
        length = D_80098700;
    else
        length = D_800986F0;
    for (; p < forces + 5; p++) {
        p->unk0 = 0.0f;
        p->unk4 = 0.0f;
        p->unk8 = 0.0f;
    }
    speed = obj->xz_velocity;
    speed = CHAIN_CLAMP(speed, 0.0f, 60.0f);
    if (obj->unk28 > 3.0f)
        speed *= 0.5f;
    amount = sinf(state->phase * D_80098838) * speed;
    if (!D_800BEAC0 && !D_800BEA0C) {
        state->phase += speed;
        if (state->phase >= 360.0f)
            state->phase -= 360.0f;
    }
    other = sinf((state->phase + 180.0f) * D_8009883C) * speed;
    forces[0].unk4 += amount;
    forces[4].unk4 += other;
    camera = obj->camera;
    /* Apply the near-camera swing before the idle motion. */
    if (camera && camera->unk2C == 0x100 && camera->unk388 > -17.0f) {
        changed = 0;
        /* Combine the camera translation and its per-view offset before subtracting the actor position. */
        x = *(f32 *)((u8 *)camera + 0x74c) + *(f32 *)((u8 *)camera + 0x2f8);
        z = *(f32 *)((u8 *)camera + 0x754) + *(f32 *)((u8 *)camera + 0x300);
        diff = func_150484A0(x - obj->x_position, z - obj->z_position) * D_80098840 + 90.0f;
        angle = diff;
        if (diff >= 360.0f)
            angle = diff - 360.0f;
        other = func_15048A70((u32)obj->unk76 * 0.0054931640625f, angle);
        weight = fabsf(other);
        if (weight < 90.0f) {
            if (weight < 0.5f)
                other = 0.0f;
            other = CHAIN_CLAMP(other, -15.0f, 15.0f);
            if (other > 0.0f) {
                if (other < 23.0f) {
                    other = 23.0f;
                    changed = 1;
                }
            } else if (other > -23.0f) {
                other = -23.0f;
                changed = 1;
            }
            if (changed)
                other = state->swing + (other - state->swing) * D_80098844;
            state->swing = other;
            state->delay = 60;
            state->amplitude = 200.0f;
            tracking = 1;
        }
    }
    speed = obj->unk40 * D_80098848;
    if (obj->unk84.uh == 0x122 || obj->unk84.uh == 0x128 || obj->unk84.uh == 0x129 || obj->unk84.uh == 0x12a)
        speed -= D_8009884C;
    sine = sinf(speed);
    cosine = cosf(speed);
    if (obj->unk84.uh == 0x24 || obj->unk84.uh == 0x22 || obj->unk84.uh == 0xd1) {
        D_800C4008.unk4 = state->points[0].unk4;
        if (obj->unkB8 > 0.0f) {
            D_800C4008.unk0 = state->points[0].unk0 + sine;
            D_800C4008.unk8 = state->points[0].unk8 + cosine;
        }
        forces[0].unk4 -= amount;
        forces[1].unk4 += amount;
    } else if (obj->unk28 < 0.5f) {
        speed = obj->xz_velocity;
        speed = CHAIN_CLAMP(speed, 0.0f, 30.0f);
        amount = 60.0f - (speed + speed);
        if (D_800C35EA == 1 && D_800C3C9D < 100) {
            amount *= (u32)D_800C3C9D;
            amount *= D_80098850;
        }
        if (obj->id == 0x80 || obj->id == 0xb0)
            profile = D_80098768;
        else if (obj->unk84.uh == 0x1b || obj->unk84.uh == 0x18b) {
            for (i = 0; i < 5; i++)
                forces[i].unk4 = 0.0f;
            profile = D_80098754;
            amount = 60.0f;
        } else
            profile = D_80098740;
        if (obj->unk31C->unk78 == 0x3b && camera && camera->unk2C == 0x100 && camera->unk388 > -17.0f)
            amount = 0.0f;
        forces[0].unk4 += amount * profile[0];
        forces[1].unk4 += amount * profile[1];
        forces[2].unk4 += amount * profile[2];
        forces[3].unk4 += amount * profile[3];
        forces[4].unk4 += amount * profile[4];
        if (speed == 0.0f) {
            if (state->delay && !tracking) {
                state->delay -= D_800BE9E4;
                if (state->delay <= 0) {
                    state->swing = 0.0f;
                    state->amplitude = func_150ADA20() % 100U;
                    amount = func_150ADA20() % 10U + 10;
                    if (func_150ADA20() & 1)
                        state->step = amount;
                    else
                        state->step = -amount;
                    state->delay = 0;
                }
            } else {
                amount = sinf(state->swing * D_80098854) * state->amplitude;
                other = sinf((state->swing + 30.0f) * D_80098858) * state->amplitude * 5.0f;
                forces[4].unk0 += cosine * other;
                forces[0].unk0 += cosine * amount;
                forces[4].unk8 += -sine * other;
                forces[0].unk8 += -sine * amount;
                if (!D_800BEAC0 && !D_800BEA0C && !tracking) {
                    state->swing += state->step;
                    if (state->swing > 360.0f || state->swing < -360.0f) {
                        if (fabsf(state->step) > 15.0f) {
                            state->step *= 0.5f;
                            state->amplitude *= 0.5f;
                            if (state->swing > 360.0f)
                                state->swing -= 360.0f;
                            else
                                state->swing += 360.0f;
                        } else
                            state->delay = func_150ADA20() % 200U;
                    }
                }
            }
        } else if (!D_800BEAC0 && !D_800BEA0C)
            state->delay = 200;
    }
    /* Only mode 2 reads this argument. Give the other path a defined value. */
    blend = 0.0f;
    if (mode == 2)
        blend = (30 - state->timer) / 30.0f;

    /* Relax each segment toward the previous direction, then enforce its length. */
    for (i = 0, p = &state->points[0]; i < 4; i++, p++) {
        j = i;
        x = forces[i].unk0 * obj->xz_scale + p->unk0;
        y = forces[i].unk4 * obj->y_scale + p->unk4;
        z = forces[i].unk8 * obj->xz_scale + p->unk8;
        if (i == 0) {
            x -= D_800C4008.unk0;
            y -= D_800C4008.unk4;
            z -= D_800C4008.unk8;
        } else {
            x -= p[-1].unk0;
            y -= p[-1].unk4;
            z -= p[-1].unk8;
        }
        inv = 1.0f / sqrtf(x * x + y * y + z * z);
        x *= inv;
        y *= inv;
        z *= inv;
        target.unk0 = length[i] * x * obj->xz_scale + p->unk0;
        target.unk4 = length[i] * y * obj->y_scale + p->unk4;
        target.unk8 = length[i] * z * obj->xz_scale + p->unk8;
        if (!D_800BEAC0 && !D_800BEA0C) {
            diff = target.unk0 - state->points[i + 1].unk0;
            if (!reset)
                diff *= D_80098710[i];
            state->points[i + 1].unk0 += diff;
            diff = target.unk4 - state->points[i + 1].unk4;
            if (!reset)
                diff *= D_80098720[i];
            state->points[i + 1].unk4 += diff;
            diff = target.unk8 - state->points[i + 1].unk8;
            if (!reset)
                diff *= D_80098710[i];
            state->points[i + 1].unk8 += diff;
        }
        dir->unk0 = state->points[i + 1].unk0 - p->unk0;
        dir->unk4 = state->points[i + 1].unk4 - p->unk4;
        dir->unk8 = state->points[i + 1].unk8 - p->unk8;
        inv = 1.0f / sqrtf(dir->unk8 * dir->unk8 + (dir->unk0 * dir->unk0 + dir->unk4 * dir->unk4));
        dir->unk0 *= inv;
        dir->unk4 *= inv;
        dir->unk8 *= inv;
        angle = func_15048360(x * dir->unk0 + y * dir->unk4 + dir->unk8 * z) * D_8009885C;
        angle = fabsf(angle);
        if (!D_800BEAC0 && !D_800BEA0C && D_80098730[i] < angle) {
            weight = 1.0f - D_80098730[i] / angle;
            if (reset)
                weight = 1.0f;
            state->points[i + 1].unk0 += (target.unk0 - state->points[i + 1].unk0) * weight;
            state->points[i + 1].unk4 += (target.unk4 - state->points[i + 1].unk4) * weight;
            state->points[i + 1].unk8 += (target.unk8 - state->points[i + 1].unk8) * weight;
        }
        dir->unk0 = state->points[i + 1].unk0 - p->unk0;
        dir->unk4 = state->points[i + 1].unk4 - p->unk4;
        dir->unk8 = state->points[i + 1].unk8 - p->unk8;
        inv = 1.0f / sqrtf(dir->unk8 * dir->unk8 + (dir->unk0 * dir->unk0 + dir->unk4 * dir->unk4));
        dir->unk0 *= inv;
        dir->unk4 *= inv;
        dir->unk8 *= inv;
        state->points[i + 1].unk0 = length[i] * dir->unk0 * obj->xz_scale + p->unk0;
        state->points[i + 1].unk4 = length[j] * dir->unk4 * obj->y_scale + state->points[j].unk4;
        state->points[i + 1].unk8 = length[j] * dir->unk8 * obj->xz_scale + state->points[j].unk8;
    }
    func_1503CB98(slot, mode, blend, state);
}

#undef CHAIN_CLAMP



void func_150A9B0C(ChainMatrix, f32, f32, f32, f32, f32, f32);
void func_150440A0(ChainMatrix, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15043EC8(ChainMatrix, f32, f32, f32, f32, f32, f32);

/* Orient and scale matrices 24 through 27 along a five-point chain. */
void func_1503CB98(s32 slot, s32 mode, f32 blend, ChainState1503CB98 *state) {
    struct127 *owner;
    struct17 up;
    struct17 *upVector = &up;
    f32 length;
    f32 pad; /* Preserve the retail stack offsets of the matrix snapshots. */
    f32 inverse;
    f32 x, y, z, tx, ty, tz;
    ChainMatrix initial;
    struct17 old[5];
    struct17 *p;
    ChainMatrix *current;
    ChainMatrix *prev;
    s32 i;
    s32 j;
    s32 matrixOffset;
    s32 pointOffset;
    ChainMatrix *matrices;
    struct17 *sample;

    owner = &D_800CC2D0[slot];
    func_150A9B0C(initial, owner->unkB8, owner->unk40, owner->unkC4, 1.0f, 1.0f, 1.0f);
    p = state->points;
    matrixOffset = 24 * sizeof(ChainMatrix);
    i = 0;
    pointOffset = 0;
    do {
        matrices = (ChainMatrix *)owner->unk1D4;
        current = (ChainMatrix *)((u8 *)owner->unk1D4 + matrixOffset);
        prev = i == 0 ? &initial : (ChainMatrix *)((u8 *)matrices + matrixOffset - sizeof(ChainMatrix));
        upVector->unk0 = (*prev)[1][0];
        upVector->unk4 = (*prev)[1][1];
        upVector->unk8 = (*prev)[1][2];
        length = sqrtf(up.unk8 * up.unk8 + (up.unk0 * up.unk0 + up.unk4 * up.unk4));
        if (length != 0.0f) {
            inverse = 1.0f / length;
            up.unk0 *= inverse;
            up.unk4 *= inverse;
            up.unk8 *= inverse;
        }

        x = p[0].unk0;
        y = p[0].unk4;
        z = p[0].unk8;
        tx = p[1].unk0;
        ty = p[1].unk4;
        tz = p[1].unk8;
        if (mode == 2) {
            sample = (struct17 *)((u8 *)old + pointOffset);
            if (i == 0) {
                /* Snapshot all four translations before the first write. */
                for (j = 0; j < 4; j++) {
                    ChainMatrix *row = &matrices[24 + j];
                    old[j].unk0 = (*row)[3][0];
                    old[j].unk4 = (*row)[3][1];
                    old[j].unk8 = (*row)[3][2];
                }
                /* Extrapolate the fifth point from the last segment. */
                old[4].unk0 = (old[3].unk0 - old[2].unk0) + old[3].unk0;
                old[4].unk4 = (old[3].unk4 - old[2].unk4) + old[3].unk4;
                old[4].unk8 = (old[3].unk8 - old[2].unk8) + old[3].unk8;
            }
            x += (sample[0].unk0 - x) * blend;
            y += (sample[0].unk4 - y) * blend;
            z += (sample[0].unk8 - z) * blend;
            tx += (sample[1].unk0 - tx) * blend;
            ty += (sample[1].unk4 - ty) * blend;
            tz += (sample[1].unk8 - tz) * blend;
        }
        /* Avoid a vertical or zero-length look direction. */
        if (x == tx && z == tz) {
            x += 1.0f;
        }
        func_150440A0(*current, x, y, z, tx, ty, tz, up.unk0, up.unk4, up.unk8);
        func_15043EC8(*current, owner->xz_scale, owner->y_scale, owner->xz_scale, x, y, z);
        p++;
        matrixOffset += sizeof(ChainMatrix);
        i++;
        pointOffset += sizeof(struct17);
    } while (p < state->points + 4);
    if (mode != 2) {
        state->timer = 30;
    }
}
