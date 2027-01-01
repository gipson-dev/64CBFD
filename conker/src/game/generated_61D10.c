#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[26];
extern struct108 *D_800DBFF0;
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);


typedef struct {
    u8 *matrix;
    u8 alpha;
    u8 color[3];
    u8 slot;
    u8 descriptorId;
    u8 descriptorVariant;
    u8 renderMode;
} ProjectionDrawRecord61D10;

typedef struct ProjectionDisplayDescriptor61D10 {
    u8 id;
    u8 reserved01[2];
    u8 alpha;
    u8 reserved04[2];
    u8 variant;
    u8 reserved07[12];
    u8 disabledLists;
    u8 displayListCount;
    u8 reserved15[15];
    Gfx **displayLists;
    u8 reserved28[12];
    Mtx *fixedMatrices;
    u8 reserved38[16];
    u8 *attachment;
    Mtx *cachedMatrices[2];
    struct ProjectionDisplayDescriptor61D10 *next;
    struct ProjectionDisplayDescriptor61D10 *previous;
} ProjectionDisplayDescriptor61D10;

extern Gfx D_80083140[], D_80082FC0[];

extern ProjectionDrawRecord61D10 D_800C3F08[];
Gfx *func_1502CCFC(Gfx *, s32, s32, u8 *, s32, s32 *, s32, s32);


void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);
void func_150A8050(f32 [4][4], f32, f32, f32);
s32 func_150AD960(s32, s32, s32, s32);
void func_15034728(u8 *);
void guMtxF2L2(f32 [4][4], Mtx *);

s32 func_150ADA20(void);
f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern s32 D_800BE9E4;
extern s16 D_800C3EF0;
extern f32 D_80097D40, D_80097D44, D_80097D48, D_80097D4C;
extern f32 D_80097D50, D_80097D54, D_80097D58, D_80097D5C;

/* Non-matching placeholders for the text-only asm slice asm/61D10.s. */

extern u8 *D_800BE628;
extern u8 *D_800D1C90[];
extern f32 D_800D9C10[4][4];
extern f32 D_80097D70;
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);

extern u8 D_800C3F00;
extern s16 D_800C3EF0;
extern f32 D_80097D60;

s32 func_15034860(u8 *output, u8 *actor, s32 first, s32 second) {
    s32 primaryIndex;
    s32 suppressed;
    s32 secondaryBias;
    s32 limit;
    s32 lower;
    s32 upper;
    s32 primaryBias;
    s32 current;
    s32 noise;
    s32 sign;
    s32 choose;
    s32 reverse;
    s32 delta;
    s16 value = actor[4];
    f32 scale;
    f32 magnitude;

    if (value == 0x70) {
        suppressed = 1;
    } else {
        suppressed = 0;
    }
    if ((u32)value == 0x7CU) {
        primaryBias = 4;
        secondaryBias = 0;
    } else {
        primaryBias = 0;
        secondaryBias = 2;
    }
    if ((u32)(delta = value) != 0x69U && (u32)delta != 0x7CU && (u32)delta != 0x87U) {
        noise = 10;
    } else {
        noise = 0;
    }
    limit = 0xFF;
    if (first != limit) {
        if (actor[0x201] == 0) {
            scale = D_80097D40;
        } else {
            scale = (f32)(u32)actor[0x201] * D_80097D44;
        }
        primaryIndex = first;
        lower = 40;
        value = (s32)((f32)(u32)actor[0x1FE] * scale * D_80097D48);
        if (!suppressed) {
            *(s16 *)output = (u32)primaryIndex * 6 + primaryBias;
            *(s16 *)(output + 2) = value;
            output += 4;
        }
        D_800C3EF0 = value;
        primaryIndex = first;
        value = (s32)((f32)(actor[0x1FE] * *(s8 *)(actor + 0x202) / limit)
            * D_80097D4C * D_80097D50);
        if (!suppressed) {
            *(s16 *)output = (u32)primaryIndex * 6 + secondaryBias;
            *(s16 *)(output + 2) = value;
            output += 4;
        }
        if (actor[4] == 0x42) {
            lower = 80;
            upper = 120;
        } else {
            upper = 60;
        }
        if (actor[0x1FF] == 0) {
            *(s8 *)(actor + 0x203) = -upper;
        } else if (actor[0x1FF] == 2) {
            *(s8 *)(actor + 0x203) = upper;
            *(s8 *)(actor + 0x202) = 0;
        } else {
            if (*(s8 *)(actor + 0x203) == 0 ||
                actor[0x1FE] == 0 || actor[0x1FE] == limit) {
                *(s8 *)(actor + 0x203) =
                    (u32)func_150ADA20() % (upper - lower) + lower;
                if (actor[0x1FE] == limit) {
                    *(s8 *)(actor + 0x203) = -*(s8 *)(actor + 0x203);
                } else if (actor[0x1FE] == 0 && noise != 0) {
                    *(s8 *)(actor + 0x202) =
                        (u32)func_150ADA20() % (noise * 2) - noise;
                }
            }
        }
        value = actor[0x1FE] + *(s8 *)(actor + 0x203);
        /* The explicit sign test keeps the secondary channel register schedule. */
        if ((value < 0) != 0) {
            value = 0;
        } else {
            current = value >= 256 ? limit : value;
            value = current;
        }
        actor[0x1FE] = value;
        if (actor[0x1FF] == 3) {
            if (actor[0x200] >= D_800BE9E4) {
                actor[0x200] = (u32)actor[0x200] - (u32)D_800BE9E4;
            } else {
                actor[0x200] = 0;
                actor[0x1FF] = 0;
            }
        }
    }
    if (second != limit) {
        if (*(s8 *)(actor + 0x208) == 0) {
            scale = D_80097D54;
        } else {
            scale = (f32)*(s8 *)(actor + 0x208) * D_80097D58;
        }
        if (scale < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        magnitude = fabsf(scale);
        delta = (s32)((f32)*(s16 *)(actor + 0x204) * magnitude * D_80097D5C);
        *(s16 *)output = (u32)second * 6 + primaryBias;
        *(s16 *)(output + 2) = -delta;
        output += 4;
        choose = 0;
        reverse = 0;
        if (actor[0x206] == 0) {
            *(s8 *)(actor + 0x209) = sign > 0 ? -60 : 60;
        } else if (actor[0x206] == 2) {
            *(s8 *)(actor + 0x209) = sign > 0 ? 60 : -60;
        } else {
            delta = *(s8 *)(actor + 0x209);
            if (delta == 0) {
                choose = 1;
            } else {
                value = *(s16 *)(actor + 0x204);
                if (sign > 0) {
                    /* Separate sign tests keep IDO temporaries across the reversal checks. */
                    if ((value < 0) != 0 && (delta < 0) != 0) {
                        reverse = 1;
                    } else if (value == 0 && delta < 0) {
                        choose = 1;
                    } else if (value == limit) {
                        reverse = 1;
                        choose = 1;
                    }
                } else {
                    if (value > 0 && delta > 0) {
                        reverse = 1;
                    } else if (value == 0 && delta > 0) {
                        choose = 1;
                    } else if (value == -255) {
                        reverse = 1;
                        choose = 1;
                    }
                }
            }
        }
        if (choose) {
            *(s8 *)(actor + 0x209) = (u32)func_150ADA20() % 20 + 40;
            *(s8 *)(actor + 0x209) = *(s8 *)(actor + 0x209) * sign;
        }
        if (reverse) {
            *(s8 *)(actor + 0x209) = -*(s8 *)(actor + 0x209);
        }
#if defined(__sgi) && !defined(__GNUC__)
        /* Finish choosing the signed step before updating the accumulator. */
advanceAccumulator: ;
#endif
        *(s16 *)(actor + 0x204) += *(s8 *)(actor + 0x209);
        if (sign > 0) {
            value = *(s16 *)(actor + 0x204);
            if (value < 0 && *(s8 *)(actor + 0x209) < 0) {
                *(s16 *)(actor + 0x204) = 0;
            } else if (value >= 256) {
                *(s16 *)(actor + 0x204) = limit;
            }
        } else {
            value = *(s16 *)(actor + 0x204);
            if (value > 0 && *(s8 *)(actor + 0x209) > 0) {
                *(s16 *)(actor + 0x204) = 0;
            } else if (value < -255) {
                *(s16 *)(actor + 0x204) = -255;
            }
        }
        if (actor[0x206] == 3) {
            if (actor[0x207] >= D_800BE9E4) {
                actor[0x207] = (u32)actor[0x207] - (u32)D_800BE9E4;
            } else {
                actor[0x207] = 0;
                actor[0x206] = 0;
            }
        }
    }
    return (s32)output;
}

/* Apply the actor's XZ scale to both selected records. A second index of
 * -1 selects only the first record. Equal indices apply the adjustment twice. */
void func_15034EB4(u8 *actorData, s32 first, s32 second) {
    struct127 *actor = (struct127 *)actorData;
    u8 *records;
    f32 amount;

    if (D_800C3EF0 != 0) {
        amount = (f32)D_800C3EF0 * D_80097D60 * actor->xz_scale;
        records = (u8 *)actor->unk1D4;
        *(f32 *)(records + first * 0x40 + 0x34) -= amount;
        if (second != -1) {
            *(f32 *)(records + second * 0x40 + 0x34) -= amount;
        }
    }
}

void func_15034F20(void) {
    D_800C3F00 = 0;
}

void func_15034F30(u8 *actor, u8 *record, volatile s32 mode, Mtx *input,
    u8 *volatile output, volatile s32 count, f32 pivotX, f32 pivotY, f32 pivotZ, f32 unused,
    f32 angle, f32 pointX, f32 pointY, f32 pointZ, f32 nearDistance,
    f32 farDistance, f32 opacity, s32 inputFixed, s32 outputFixed) {
    f32 reflection[4][4];
    f32 rotationMinus[4][4];
    f32 rotationPlus[4][4];
    f32 (*matrix)[4];
    u32 actorFlags;
    u8 *cursor;
    f32 converted[4][4];
    s32 i;
    s32 offset;
    s32 firstMode;
    f32 distance;

    guMtxIdentF(reflection);
    firstMode = mode;
    if (firstMode == 1) goto primary;
    offset = mode;
    /* Explicit mode test keeps IDO temporary register allocation. */
    if ((firstMode != 0) != 0) goto secondary_check;
primary:
    {
        reflection[1][1] = -1.0f;
        i = 0;
        if (count > 0) {
        offset = 0;
        cursor = output;
        do {
            if (inputFixed != 0) {
                guMtxL2F(converted, (Mtx *)(&input[i]));
                matrix = converted;
            } else {
                matrix = (f32 (*)[4])((u8 *)input + offset);
                matrix[0][3] = 0.0f;
                matrix[1][3] = 0.0f;
                matrix[2][3] = 0.0f;
                matrix[3][3] = 1.0f;
                matrix = (f32 (*)[4])(&input[i]);
            }
            func_150A7A48(matrix, reflection, ((f32 (*)[4])cursor));
            distance = matrix[3][1];
            ((f32 (*)[4])cursor)[3][1] = distance - ((distance - pivotY) + (distance - pivotY));
            if (outputFixed != 0) {
                matrix = (f32 (*)[4])((u8 *)&((Mtx *)output)[i]);
                bcopy(matrix, converted, 64);
                guMtxF2L2(converted, (Mtx *)matrix);
            }
            offset += 64;
            cursor += 64;
            i++;
        } while (i != count);
        }
        distance = pointY - pivotY;
        if (farDistance < distance) {
            record[4] = 0;
        } else {
            firstMode = mode;
            if (distance < nearDistance) {
            /* Keep the explicit mode-zero test for IDO register allocation. */
            if ((firstMode == 0) != 0) {
                nearDistance = 10.0f;
                if (distance < nearDistance) {
                    record[4] = (u32)((opacity / nearDistance) * distance);
                } else {
                    record[4] = (u32)opacity;
                }
            } else {
                record[4] = (u32)opacity;
            }
        } else {
            record[4] = (u32)(opacity - ((opacity * (distance - nearDistance)) /
                (farDistance - nearDistance)));
        }
        }
    }
    goto finish;
secondary_check:
    if (offset != 2) return;
    {
        reflection[0][0] = -1.0f;
        func_150A8050(rotationMinus, 0.0f, -angle, 0.0f);
        func_150A8050(rotationPlus, 0.0f, angle, 0.0f);
        firstMode = count;
        i = 0;
        offset = 0;
        cursor = output;
        if (firstMode > 0) {
        do {
            if (inputFixed != 0) {
                guMtxL2F(converted, (Mtx *)(&input[i]));
                matrix = converted;
            } else {
                matrix = (f32 (*)[4])((u8 *)input + offset);
                matrix[0][3] = 0.0f;
                matrix[1][3] = 0.0f;
                matrix[2][3] = 0.0f;
                matrix[3][3] = 1.0f;
                matrix = (f32 (*)[4])(&input[i]);
            }
            bcopy(matrix, ((f32 (*)[4])cursor), 64);
            ((f32 (*)[4])cursor)[3][0] -= pivotX;
            ((f32 (*)[4])cursor)[3][1] -= pivotY;
            ((f32 (*)[4])cursor)[3][2] -= pivotZ;
            func_150A7A48(((f32 (*)[4])cursor), rotationMinus, ((f32 (*)[4])cursor));
            func_150A7A48(((f32 (*)[4])cursor), reflection, ((f32 (*)[4])cursor));
            func_150A7A48(((f32 (*)[4])cursor), rotationPlus, ((f32 (*)[4])cursor));
            ((f32 (*)[4])cursor)[3][0] += pivotX;
            ((f32 (*)[4])cursor)[3][1] += pivotY;
            ((f32 (*)[4])cursor)[3][2] += pivotZ;
            if (outputFixed != 0) {
                matrix = (f32 (*)[4])((u8 *)&((Mtx *)output)[i]);
                bcopy(matrix, converted, 64);
                guMtxF2L2(converted, (Mtx *)matrix);
            }
            offset += 64;
            cursor += 64;
            i++;
        } while (i != count);
        }
        distance = (f32)func_150AD960((s32)pivotX, (s32)pivotZ,
            (s32)pointX, (s32)pointZ);
        if (farDistance < distance) {
            record[4] = 0;
        } else if (distance < nearDistance) {
            record[4] = (u32)opacity;
        } else {
            record[4] = (u32)(opacity - ((opacity * (distance - nearDistance)) /
                (farDistance - nearDistance)));
        }
    }
finish:
    if (actor != 0) {
        actorFlags = *(u32 *)(actor + 0x9C);
        matrix = (f32 (*)[4])output;
        if (actorFlags != 0) {
            cursor = *(u8 **)(actor + 0x1D4);
            *(f32 (**)[4])(actor + 0x1D4) = matrix;
            func_15034728(actor);
            *(u8 **)(actor + 0x1D4) = cursor;
        }
    }
}

u8 *func_150356C8(void) {
    extern ProjectionDrawRecord61D10 D_800C3F08[];
    u8 count = D_800C3F00;

    if (count == 15) {
        return 0;
    }
    count++;
    D_800C3F00 = count;
    return (u8 *)(D_800C3F08 + D_800C3F00 - 1);
}

/* Test an actor's reflected projection against the current view. */
s32 func_15035714(s32 mode, u8 *actor, u8 *projection, f32 reflectionY) {
    f32 offsetY;
    u8 *descriptor;
    struct {
        u8 *view;
        f32 halfWidth, halfHeight, verticalRadius;
    } bounds;
    s32 identity;
    f32 scale;
    f32 heightScaleOrCenterY;

    bounds.view = D_800BE628;
    identity = actor[4];
    descriptor = D_800D1C90[identity];
    scale = (f32)*(u16 *)(descriptor + 0xE);
    heightScaleOrCenterY = *(f32 *)(actor + 0x150);
    bounds.halfWidth = scale;
    bounds.halfWidth *= *(f32 *)(actor + 0x14C);
    bounds.halfHeight = scale * heightScaleOrCenterY;
    bounds.verticalRadius = heightScaleOrCenterY * (f32)*(s16 *)(descriptor + 0x10);

    /* Modes 0 and 1 reflect the center across the horizontal plane. */
    if (mode == 1 || mode == 0) {
        offsetY = (*(f32 *)(actor + 0x18) + bounds.verticalRadius) - reflectionY;
        heightScaleOrCenterY = reflectionY - offsetY;
    } else {
        heightScaleOrCenterY = *(f32 *)(actor + 0x18) + bounds.verticalRadius;
    }
    if (func_150A6360(bounds.view, D_800D9C10,
        *(f32 *)(projection + 0x30), heightScaleOrCenterY,
        *(f32 *)(projection + 0x38),
        bounds.halfWidth, bounds.halfHeight, D_80097D70) == 0) {
        return 1;
    }
    return 0;
}

extern u8 *D_800C3E88, *D_800C3E8C;
extern u16 D_800C3E7A, D_800C3E7C;
extern u8 D_800C35EA, D_800BE9C0;
extern ProjectionDisplayDescriptor61D10 *D_800C3EE0;
s32 func_1502DB20(s32);
s32 func_150AD9A0(s32, s32, s32);
void func_1502D54C(s32, s32 *);
s32 func_15031070(u8 *, u8 *, Mtx **, Mtx **);
s32 allocate_memory(s32, s32, s32, s32);

/* Queue an actor's reflected projection and its matching linked descriptors. */
void func_15035808(s32 mode, s32 actorIndex, f32 x, f32 y, f32 z,
    f32 angle0, f32 angle1, f32 innerRadius, f32 outerRadius, f32 alpha) {
    s32 opacity;
    s32 distanceLimit;
    s32 colors[3];
    Mtx *primary;
    s32 matrixCount;
    ProjectionDisplayDescriptor61D10 *descriptor;
    ProjectionDisplayDescriptor61D10 *next;
    Mtx *secondary;
    ProjectionDrawRecord61D10 *record;
    struct127 *actor;
    s32 factor;
    s32 inputFixed;
    f32 distance;
    s32 deltaX;
    s32 deltaY;
    s32 *slotIndex;
    Mtx *matrixOutput;
    s32 descriptorAlpha;

    if (D_800C3F00 == 15) return;
    distanceLimit = 1400;
    if (mode == 0 && D_800CC2D0[actorIndex].interaction_state != 1) return;
    actor = &D_800CC2D0[actorIndex];
    if (actor->unk1D4 == 0 || (actor->unk74 & 15) == 15) return;
    opacity = actor->unk7;
    if (opacity == 0) return;
    slotIndex = &actorIndex;
    matrixCount = func_1502DB20(actor->id);
    if ((u32)D_800C3E88 + ((u32)matrixCount << 6) - (u32)D_800C3E8C >
        ((u32)D_800C3E7C << 6)) return;
    if (D_800C35EA == 1) distanceLimit = 10000;
    deltaX = (s32)(D_800DBFF0->unk2F8 - actor->x_position);
    deltaY = (s32)(D_800DBFF0->unk2FC - actor->y_position);
    distance = (f32)func_150AD9A0(deltaX, deltaY, (s32)(D_800DBFF0->unk300 - actor->z_position));
    if ((f32)distanceLimit < distance) return;
    factor = 256;
    if ((f32)(distanceLimit - 200) < distance) {
#if defined(__sgi) && !defined(__GNUC__)
scaleProjectionFade: ;
#endif
        factor = (s32)((((f32)distanceLimit - distance) * 256.0f) /
            (f32)(distanceLimit - 200));
    }
    if (opacity != 255) factor = (factor * opacity) >> 8;
    record = (ProjectionDrawRecord61D10 *)func_150356C8();
    if (record == 0) return;
    record->matrix = D_800C3E88;
    func_1502D54C(*slotIndex, colors);
    record->color[0] = colors[0];
    record->color[1] = colors[1];
    record->color[2] = colors[2];
    record->renderMode = 0;
    record->slot = *slotIndex;
    record->descriptorId = actor->unique_id;
    primary = (Mtx *)actor->unk1D4;
    func_15034F30((u8 *)actor, (u8 *)record, mode, primary, record->matrix,
        matrixCount, x, y, z, angle0, angle1, actor->x_position,
        actor->y_position, actor->z_position, innerRadius, outerRadius,
        alpha, 0, 0);
    record->alpha = (record->alpha * factor) >> 8;
    if (func_15035714(mode, (u8 *)actor, (u8 *)primary, y) != 0) {
        D_800C3F00--;
        return;
    }
    D_800C3E88 = (u8 *)((u32)D_800C3E88 + ((u32)matrixCount << 6));
    D_800C3E7A += matrixCount;
    descriptor = D_800C3EE0;
    if (descriptor != 0) {
        do {
            next = descriptor->next;
            if (descriptor->id != actor->unique_id || descriptor->alpha == 0) {
                descriptor = next;
                continue;
            }
            {
                record = (ProjectionDrawRecord61D10 *)func_150356C8();
#if defined(__sgi) && !defined(__GNUC__)
checkProjectionRecord: ;
#endif
                if (record == 0) return;
                record->color[0] = colors[0];
                record->color[1] = colors[1];
                record->color[2] = colors[2];
                record->renderMode = 1;
                record->slot = *slotIndex;
                record->descriptorId = actor->unique_id;
                record->descriptorVariant = descriptor->variant;
                if (func_15031070((u8 *)descriptor, (u8 *)actor, &primary, &secondary) == 0) {
                    descriptor = next;
                    continue;
                }
                {
                    descriptorAlpha = (s32)alpha;
                    /* The fade test is complete. Reuse its limit for the attachment matrix count. */
                    distanceLimit = 1;
                    if (descriptor->attachment != 0) distanceLimit = descriptor->attachment[0x3F4];
                    if (descriptor->cachedMatrices[D_800BE9C0] == 0) {
#if defined(__sgi) && !defined(__GNUC__)
allocateProjectionMatrices: ;
#endif
                        descriptor->cachedMatrices[D_800BE9C0] = (Mtx *)allocate_memory(distanceLimit << 6, 1, 2, 0);
                    }
                    matrixOutput = descriptor->cachedMatrices[D_800BE9C0];
                    record->matrix = (u8 *)matrixOutput;
                    descriptorAlpha = (descriptorAlpha * descriptor->alpha) >> 8;
                    inputFixed = descriptor->fixedMatrices != 0 || descriptor->attachment != 0;
                    func_15034F30(0, (u8 *)record, mode, primary, (u8 *)matrixOutput,
                        distanceLimit, x, y, z, angle0, angle1, actor->x_position,
                        actor->y_position, actor->z_position, innerRadius, outerRadius,
                        (f32)descriptorAlpha, inputFixed, 1);
                    record->alpha = (record->alpha * factor) >> 8;
                }
            }
            descriptor = next;
        } while (descriptor != 0);
    }
}

/* IDO emits SLLV. Portable shifts need the same five-bit count for lists 32..254. */
#if defined(__sgi) && !defined(__GNUC__)
#define PROJECTION_LIST_BIT(list) (1u << (list))
#else
#define PROJECTION_LIST_BIT(list) (1u << ((list) & 31))
#endif

/* Draw matching projection records through the descriptor's enabled lists. */
Gfx *func_15035D6C(Gfx *commands, ProjectionDisplayDescriptor61D10 *descriptor,
    s32 red, s32 green, s32 blue) {
    ProjectionDrawRecord61D10 *record;
    s32 alpha;
    s32 list;

    if (D_800C3F00 == 0) {
        return commands;
    }
    gSPSetGeometryMode(commands++, G_CULL_FRONT);
    record = D_800C3F08;
    if (D_800C3F00 > 0) {
        /* IDO folds this jump and preserves the retail instruction order. */
        goto scanProjectionRecords;
scanProjectionRecords:
        for (;;) {
            if (record->renderMode != 1) goto next_record;
            if (record->descriptorId != descriptor->id) goto next_record;
            if (record->descriptorVariant != descriptor->variant) goto next_record;
            alpha = (record->alpha * descriptor->alpha) >> 8;
            gDPPipeSync(commands++);
            gSPSegment(commands++, 3, record->matrix);
            gDPSetEnvColor(commands++, red, green, blue, alpha);
            if (alpha < 255) {
                gSPSegment(commands++, 8, D_80082FC0);
            } else {
                gSPSegment(commands++, 8, D_80083140);
            }
            for (list = 0; list < descriptor->displayListCount; list++) {
                if ((descriptor->disabledLists & PROJECTION_LIST_BIT(list)) == 0) {
                    gSPDisplayList(commands++, descriptor->displayLists[list]);
                }
            }
next_record:
            record++;
            if (record >= D_800C3F08 + D_800C3F00) break;
        }
    }
    gSPClearGeometryMode(commands++, G_CULL_FRONT);
    return commands;
}

#undef PROJECTION_LIST_BIT

/* Draw queued records with their matrix, opacity and color parameters. */
Gfx *func_15035FE8(Gfx *commands, s32 view) {
    s32 red;
    s32 parameters[4];
    ProjectionDrawRecord61D10 *record;

    if (D_800C3F00 == 0) {
        return commands;
    }
    gSPSetGeometryMode(commands++, G_SHADE | G_SHADING_SMOOTH);
    gSPClearGeometryMode(commands++, G_FOG | G_LOD);
    gDPSetAlphaCompare(commands++, G_AC_NONE);
    if (D_800C3F00 > 0) {
        for (record = D_800C3F08; record < D_800C3F08 + D_800C3F00; record++) {
            if (record->renderMode == 0) {
                red = record->color[0];
                parameters[0] = red;
                parameters[1] = record->color[1];
                parameters[2] = record->color[2];
                parameters[3] = 255;
                commands = func_1502CCFC(commands, record->slot, view, record->matrix,
                record->alpha, parameters, 0, 1);
            }
        }
    }
    return commands;
}


/* Submit projected effects for active actors crossing their recorded height. */
void func_15036148(void) {
    f32 absentHeight;
    u16 heightExtent;
    u16 baseRadius;
    u16 radius;
    struct127 *actor;
    s32 index;

    actor = D_800CC2D0;
    index = 0;
    if ((D_800DBFF0->unk5F0 & 1) == 0) {
        absentHeight = -10000.0f;
        do {
            if (actor->interaction_state != 0 &&
                (actor->unk5 == 0 || actor->unk5 == 1) &&
                actor->unk118 != absentHeight &&
                actor->unk118 < actor->y_position &&
                actor->unk180 < actor->unk118 && actor->unk28 > 5.0f) {
                func_1507C3E0(actor, &heightExtent, &baseRadius, &radius);
                if ((f32)(s16)heightExtent < actor->unk118 - actor->unk180) {
                    func_15035808(1, index, actor->x_position, actor->unk118,
                        actor->z_position, 0.0f, 0.0f, 100.0f, 150.0f, 127.0f);
                }
            }
            index++;
            actor++;
        } while (index != 25);
    }
}
