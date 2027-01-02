#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_15075938(void);
void func_1507602C();
void func_15076768(void);
void func_15077508(void);
void func_15077F64(void);
void func_150793D8(void);
void func_15079FBC();
void func_1507B974(void);
s32 func_1507BB28();
/* End generated placeholder declarations. */

s32 func_15083FB0(u8);
void func_1502EA60(u8 *actor, s32 value);
void func_1502EA7C(u8 *actor, s32 value);
void func_1504715C(void *arg0, struct127 *arg1);
f32 func_150489B0(u8 arg0);
void func_1514B364(struct17 *arg0, void *arg1, u8 arg2, s32 arg3);
void func_151669A0(s32 arg0, s32 arg1, s32 arg2, f32 arg3, u8 arg4, s32 arg5);
void func_15197A7C(struct127 *arg0);

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    s16 pad6;
} PathNode8;

extern f32 D_8009A198;
extern f32 D_8009A20C;

void func_15075400(s32 arg0) {
    s32 tmp;
    u8 i;

    if (arg0 < 247) {
        D_800D154C->unk218 += arg0;
        return;
    }

    for (i = 0; i < 100; i++) {
        if (D_800D154C->unk218->unk0 < 247) {
            D_800D154C->unk218++;
        } else {
            tmp = D_800D154C->unk218->unk0 & 0xFF;
            ((u8*)D_800D154C->unk218) += 1;
            if (arg0 == tmp) {
                D_800D154C->unk218 -= 1;
                return;
            }
        }
    }
}

void func_15075498(void) {
    s32 tmp = D_800D1893 & 0x7F;

    if (tmp != 0x7F) {
        D_800D154C->unk244 = tmp;
    }
    D_800D154C->unkF4 &= ~0x143E;
    if (D_800D1890 == 0xFA) {
        D_800D154C->unkF4 |= 0x22;
    } else if (D_800D1890 == 0xFB) {
        D_800D154C->unkF4 |= 4;
    }
    if ((D_800D1893 & 0x80) != 0) {
        D_800D154C->unkF4 |= 16;
    }
}

void func_15075548(void) {
    f32 temp_f6;
    u8 temp_a0;

    D_800D154C->unk223 = 0;
    D_800D154C->unk21C = D_800D1890 * 100;
    temp_a0 = D_800D1892;
    if (temp_a0 != 0xFF) {
        temp_f6 = temp_a0;
        D_800D154C->unk44 = temp_f6;
        if (D_800D154C->unk44 == 1.0f) {
            D_800D154C->unk44 = 0.5f;
        }
        if (D_800BE616 != 0) {
            if ((D_800D154C->id == 40) && ((D_800D154C->unk31C->unk128 & 1) != 0)) {
                D_800D154C->unk44 *= D_8009A13C;
            }
        }
    }
    func_15075498();
}

/* Select the actor byte value and publish its timer, rate and state flags. */
void func_15075650(void) {
    u8 span;
    u8 selection;
    u8 excluded;
    struct127 *actor;
    /* Keep the upper limit until the exclusion is computed, then reuse selection. */
    selection = D_800D2108[D_800D154C->unk13F] - 1;
    if (D_800D154C->unk21F != 0) selection = D_800D154C->unk21F;
    span = selection - D_800D154C->unk220;
    if (D_800D1891 == 0xFF) {
        if (D_800D154C->unk223 != 0xD) {
            D_800D154C->unk21E = ((u32)func_150ADA20() % span) + D_800D154C->unk220;
        }
    } else if (D_800D1891 == 0xFE) {
        if (D_800D154C->unk223 != 0xD) {
            excluded = D_800D154C->unk21E - 1;
            if (D_800D154C->unk21E <= D_800D154C->unk220) excluded = selection - 1;
            selection = ((u32)func_150ADA20() % span) + D_800D154C->unk220;
            if (selection != excluded) {
                D_800D154C->unk21E = selection;
                actor = D_800D154C;
#if defined(__sgi) && !defined(__GNUC__)
                /* Keep the selection live across the actor reload. IDO folds
                 * the product to zero without another memory access. */
                actor->unk223 = D_800D154C->unk21E * 0;
#else
                actor->unk223 = 0;
#endif
                goto finish_selection;
            }
        }
    } else {
        if (D_800D1891 == 0xFF) D_800D154C->unk21E = selection - 1;
        else D_800D154C->unk21E = D_800D1891;
    }
    D_800D154C->unk223 = 0;
finish_selection:
    D_800D154C->unk21C = D_800D1890 * 0x64;
    if (D_800D1892 != 0xFF) {
        D_800D154C->unk44 = D_800D1892;
        if (D_800D154C->unk44 == 1.0f) D_800D154C->unk44 = 0.5f;
    }
    if (D_800D154C->unk21E < D_800D154C->unk220) D_800D154C->unk21E = D_800D154C->unk220;
    func_15075498();
}

// NON-MATCHING: array index is wrong
void func_15075884(void) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f2;
    PathNode8 *temp_v1;

    func_15075548();
    temp_v1 = &((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D154C->unk21E];
    temp_f2 = temp_v1[1].x - D_800D154C->x_position;
    temp_f12 = temp_v1[1].z - D_800D154C->z_position;
    temp_f0 = sqrtf((temp_f2 * temp_f2) + (temp_f12 * temp_f12));
    temp_f2 = D_800D1891;
    D_800D154C->unk44 = 2.0f * (temp_f0 / temp_f2);
}

/* Test the wrapped path offset against the script condition. */
void func_15075938(void) {
    u8 **pathCounts;
    s32 changed;
    s32 current;
    s32 target;
    s32 pathCount;

    changed = 0;
    current = D_800D154C->unk21E - D_800D154C->unk221;
    if (current < 0) {
        pathCounts = &D_800D2108;
        pathCount = (*pathCounts)[D_800D154C->unk13F];
        current = current + pathCount - 1;
    } else {
        pathCount = D_800D2108[D_800D154C->unk13F];
        if (current >= pathCount - 1) {
            current = current - pathCount + 1;
        }
    }

    if (D_800D1891 == 0xFF) {
        target = pathCount - 2;
    } else {
        target = D_800D1891;
    }

    if (D_800D1892 == 0) {
        if (target == current) {
            changed = 1;
        }
    } else if (D_800D1892 == 1) {
        if (target != current) {
            changed = 1;
        }
    } else if (D_800D1892 == 2) {
        if (target < current) {
            changed = 1;
        }
    } else if (target > current) {
        changed = 1;
    }

    if (changed != 0) {
        func_15075400(D_800D1890);
    }
}

void func_15075A50(void) {
    u8 temp_v0 = D_800D154C->unk21E;
    if (((D_800D1892 == 0) && (D_800D1891 == temp_v0)) ||
       ((D_800D1892 == 1) && (D_800D1891 != temp_v0))) {
        func_15075400(D_800D1890);
    }
}

// what is D_800D2104?
void func_15075AAC(void) {
    PathNode8 *temp_v0;
    f32 x_diff;
    f32 z_diff;

    func_15075548();
    temp_v0 = &((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1891];
    x_diff = temp_v0->x - D_800D154C->x_position;
    z_diff = temp_v0->z - D_800D154C->z_position;
    if ((fabsf(x_diff) + fabsf(z_diff)) < 40.0f) {
        D_800D154C->unk21C = 0;
        D_800D154C->xz_velocity = 0.0f;
    }
}

void func_15075B60(void) {
    func_15075548();
    D_800D154C->unk223 = 10;
}

void func_15075B8C(void) {
    func_15075650();
    D_800D154C->unk223 = 10;
}

void func_15075BB8(void) {
    func_15075548();
    D_800D154C->unk22C |= 2;
}

void func_15075BE8(void) {
    if (D_800D1893 != 0) {
        D_800D154C->unk22C |= 0x80;
    }
    D_800D154C->unk233 = D_800D1890;
}

void func_15075C24(void) {
    if (D_800D1893 != 1) {
        D_800D154C->y_velocity = (s16)((D_800D1892 << 8) | D_800D1890);
    }
    if (D_800D1893 != 2) {
        D_800D154C->gravity = (s16)(s8)D_800D1891;
    }
}

void func_15075CA0(void) {
    func_15075548();
    D_800D154C->unk223 = 1;
}

void func_15075CCC(void) {
    func_15075548();
    D_800D154C->unk223 = 16;
    D_800D154C->unk231 = D_800D1891;
}

void func_15075D0C(void) {
    func_15075548();
    D_800D154C->unk223 = 15;
}

void func_15075D38(void) {
    func_15075CA0();
    D_800D154C->unk223 = 14;
}

void func_15075D64(void) {
    func_15075548();
    D_800D154C->unk223 = 12;
    D_800D154C->unk222 = 0;
}

void func_15075D9C(void) {
    func_15075548();
    D_800D154C->unk223 = 9;
}

void func_15075DC8(void) {
    func_15075CA0();
}

void func_15075DE8(void) {
    if (D_800D1891 == 0) {
        D_800D1891 = D_800D154C->unk232;
    }
    if (D_800D1893 != 0) {
        D_800D154C->unk232 = D_800D1893;
    }
    D_800D154C->unk218 = func_1507BB28(0, D_800D1891);
    D_800D154C->unk218 -= 1;
}

void func_15075E6C(void) {
    func_15075548();
    D_800D154C->unk223 = 2;
}

void func_15075E98(void) {
    D_800D154C->unk235 = D_800D1890;
}

void func_15075EB4(void) {
    if ((func_150ADA20() % 0x64U) < D_800D1892) {
        func_15075400(D_800D1890);
    }
}

void func_15075F00(void) {
    D_800D154C->unk234 = D_800D1890;
    D_800D154C->unk236 = D_800D1891;
    D_800D154C->unk237 = D_800D1892;
}

void func_15075F40(void) {
    func_15075548();
    D_800D154C->unk223 = 3;
}

void func_15075F6C(void) {
    if (D_800D1890 != 0) {
        if (D_800D1892 == 0) {
            D_800D154C->y_velocity = D_800D1890;
        } else {
            D_800D154C->y_velocity = -D_800D1890;
        }
    }
    if (D_800D1891 != 0) {
        D_800D154C->gravity = D_800D1891;
    }
    D_800D154C->unk3A = D_800D1893;
}

/* Set the actor movement duration and velocity toward a path node. */
void func_1507602C(void) {
    f32 x;
    f32 z;
    f32 duration;
    PathNode8 *node;

    func_15075548();
    D_800D154C->unk21E = D_800D1891;
    node = &((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1891];
    x = node[1].x - D_800D154C->x_position;
    z = node[1].z - D_800D154C->z_position;
    duration = 2.0f * (sqrtf((x * x) + (z * z)) / D_800D154C->unk44);
    if (duration < 12.0f) {
        D_800D154C->unk44 *= duration * D_8009A140;
        duration = 12.0f;
    }
    D_800D154C->unk21C = duration * 100.0f;
    D_800D154C->y_velocity = D_800D154C->gravity * duration * 0.5f;
    D_800D154C->unk223 = 4;
}
void func_150761C8(void) {
    func_15075650();
    D_800D154C->unk223 = 5;
}

void func_150761F4(void) {

    D_800D154C->unk223 = 6;
    D_800D154C->unk22C &= 0xFFFE;
}

void func_15076220(void) {
    func_150761F4();
    D_800D154C->unk22C |= 1;
}

void func_15076250(void) {
    s32 tmp = (D_800D1890 << 8) | D_800D1891;
    func_15060778(tmp, D_800D154C, 0x7D00, -0x64, 0x1F4, 0x9C4, D_800D1892);
}

void func_150762B0(void) {
    func_1000CBA8(D_800D1890);
}

void func_150762D4(void) {
    func_151669A0((s32)D_800D154C->x_position, (s32)(D_800D154C->y_position + 100.0f), (s32)D_800D154C->z_position, 0.44999998807907104f, 0xFF, 0);
}

void func_15076340(void) {
    if (D_800D154C->unk107 == 0) {
        func_15075400(D_800D1890);
    }
    if (D_800D1891 != 0) {
        D_800D154C->unk107 = 0;
    }
}

void func_15076394(void) {
    D_800D154C->unk236 = D_800D1890;
}

void func_150763B0(void) {

    if (D_800D1890 == 128) {
        D_800D154C->unk1E5 = D_800D154C->unk144->unkF;
    } else {
        D_800D154C->unk1E5 = D_800D1890;
    }
    D_800D154C->unk1E7 = 0;

    if (D_800D1892 != 0) {
        D_800D154C->unk1E5 += (func_150ADA20() % (u32) D_800D1892);
    }
    if (D_800D1893 == 1) {
        D_800D154C->unk1E6 = 0;
        D_800D154C->unk1E8 = 0;
        return;
    }
    if (D_800D1893 == 2) {
        D_800D154C->unk1E6 = D_800D1891;
        D_800D154C->unk1E8 = 0;
        return;
    }
    if (D_800D1891 == 0) {
        D_800D154C->unk1E6 = D_800D154C->unk1E5;
        D_800D154C->unk1E8 = 0;
    }
}

void func_150764C8(void) {
    D_800D154C->unk238 = D_800D1890;
}

void func_150764E4(void) {
    D_800D154C->unk239 = D_800D1890;
}

void func_15076500(void) {
    D_800D154C->unk22E = (D_800D1890 << 8) | D_800D1891;
}

void func_1507652C(void) {
    if (D_800D1891 != 0) {
        D_800CC3F5[D_800D154C->unk124 * 0x32C] = D_800D1890;
    } else {
        D_800D154C->immune = D_800D1890;
    }
}

void func_1507659C(void) {
    D_800D154C->y_position = D_800D154C->y_position + D_800D1890 * 100;
    if (D_800D1893 != 0) {
        D_800D154C->y_position = 1800.0f;
    }
}

void func_15076600(void) {
}

void func_15076608(void) {
    D_800D154C->unk24A = D_800D1890;
}

/* Script operands are big-endian. Shift unsigned bytes so bit 31 is defined. */
#define SCRIPT_MASK_WORD() \
    (((u32)D_800D1890 << 24) | ((u32)D_800D1891 << 16) | ((u32)D_800D1892 << 8) | D_800D1893)
/* Explicit byte masks keep the address and value registers separate in IDO. */
#define SCRIPT_OPERAND_WORD() \
    (((D_800D1890 & 0xFFU) << 24) | ((D_800D1891 & 0xFFU) << 16) | \
     ((D_800D1892 & 0xFFU) << 8) | (D_800D1893 & 0xFFU))

void func_15076624(void) {
    u32 mask = SCRIPT_MASK_WORD();
    D_800D154C->unkF8 |= mask;
}

void func_15076678(void) {
    u32 mask = SCRIPT_MASK_WORD();
    D_800D154C->unkF8 &= ~mask;
}

void func_150766D0(void) {
    if (((D_800D154C->unk28 > 0.0f) && (D_800D1890 == 0)) ||
        (((D_800D1890 * 0x32) < D_800D154C->unk28) && (D_800D1890 != 0))) {
        D_800D154C->unk21C = 99;
        D_800D154C->unk218 -= 1;
    }
}

void func_15076760(void) {
}

void func_15076768(void) {
    struct17 position;

    switch (D_800D1890) {
        case 0:
            func_15197A7C(D_800D154C);
            break;
        case 1:
            position.unk0 = D_800D154C->x_position;
            position.unk4 = -390.0f;
            position.unk8 = D_800D154C->z_position;
            {
                u32 descriptor[9];
                func_1504715C(&descriptor, D_800D154C);
                func_1514B364(&position, descriptor, 0xFF, 0);
                break;
            }
    }
}


/* Script 0x4A checks the target facing after computing the bearing to this actor. */
void func_150767F4(void) {
    struct127 *target = &D_800CC2D0[D_800D154C->unk222];
    u16 bearing = func_1505A630(target->x_position - D_800D154C->x_position,
                                D_800D154C->z_position - target->z_position, 0) >> 8;

    if (((bearing - (*(u16 *)((u8 *)D_800CC34A +
            D_800D154C->unk222 * sizeof(struct127)) >> 8) + D_800D1891) & 0xFF) < D_800D1891 * 2) {
        func_15075400(D_800D1890);
    }
}

/* Select the nearest eligible actor inside the script search cone. */
void func_150768DC(void) {
    s32 cone_width;
    f32 distance;
    s32 own_index;
    struct127 *selected;
    struct127 *candidate;
    f32 closest;
    s32 index;
    u8 selected_slot;
    struct124 *definition;
    u8 angle_byte;

    closest = D_800D1890 * 8;
    D_800D154C->unkA8 = 0;
    own_index = ((s32)D_800D154C - (s32)D_800CC2D0) / (s32)sizeof(struct127);

    for (index = 0; index < 25; index++) {
        candidate = &D_800CC2D0[index];
        if ((candidate->interaction_state != 0) && (candidate->health != 0) && ((candidate->unkF8 & 0x20) != 0) && (index != own_index)) {
            if ((D_800D1891 != 0) || (candidate->id != D_800D154C->id)) {
                if (!(fabsf(D_800D154C->y_position - candidate->y_position) > 50.0f)) {
                    distance = func_1505A72C(D_800D154C, candidate);
                    if (distance < closest) {
                        definition = D_800D1C90[D_800D154C->id];
                        cone_width = definition->unk17;
                        angle_byte = func_1505A630(candidate->x_position - D_800D154C->x_position, D_800D154C->z_position - candidate->z_position, 0) >> 8;
                        if ((((((D_800D154C->unk76 >> 8) + D_800D154C->unk2CA) - angle_byte) + (cone_width / 2)) & 0xFF) < cone_width) {
                            D_800D154C->unkA8 = index + 0x80;
                            closest = distance;
                        }
                        /* End the distance test here to keep the own-slot index in fp. */
                        continue;
                    }
                }
            }
        }
    }

    if (D_800D154C->unkA8 != 0) {
        D_800D154C->unk218 = func_1507BB28(0, D_800D1893);
        D_800D154C->unk218 -= 1;
        if (D_800D1892 != 0) {
            /* The high bit marks a successful search. */
            selected_slot = D_800D154C->unkA8;
            selected = &D_800CC2D0[selected_slot & 0x7F];
            selected->unk218 = 0;
            selected->unk232 = D_800D1892;
            selected->unk222 = own_index;
        }
    }
}

void func_15076B5C(void) {
    D_800D154C->unk222 = (D_800D154C->unkA8 & 0x7F);
}

void func_15076B78(void) {
    D_800D154C->unk5 = D_800D1890;
}

void func_15076B94(void) {
    s32 idx = ((s32)D_800D154C - (s32)D_800CC2D0) / (s32)sizeof(struct127);

    if (D_800D1891) {
        idx = 25;
    }
    while (idx != 0) {
        if ((D_800D1890 == D_800CC2D0[idx-1].id) && (D_800CC2D0[idx-1].health != 0)) {
            func_15075548();
            D_800D154C->unk223 = 9;
            D_800D154C->unk222 = idx - 1;
            D_800D154C->unk21C = 1000;
            return;
        }
        idx--;
    };
}

void func_15076C7C(void) {
    func_1506160C(D_800D154C, 1, D_800D1890, 0, 0);
}

void func_15076CB4(void) {
    D_800D154C->unk76 = D_800D154C->unk78;
}

void func_15076CCC(void) {
    D_800D154C->unk21C = 10000;
    func_15060F28(D_800D154C, 1);
}

void func_15076D04(void) {
    D_800D154C->xz_velocity = D_800D1890;
}

void func_15076DF4(void) {
    D_800D154C->interaction_state = D_800D1890;
}

void func_15076E10(void) {
    D_800D154C->unk1D0 = D_800D1890;
    D_800D154C->unk22C |= D_800D1891;
}

void func_15076E48(void) {
}

void func_15076E50(void) {
    func_15075548();
    D_800D154C->y_velocity = ((f32) (u32) (func_150ADA20() % 0x14U) + 55.0f);
    D_800D154C->gravity = 2.0f;
    D_800D154C->unk78 = func_150ADA20() % 0xFFFFU;
    D_800D154C->xz_velocity = (u32) ((func_150ADA20() % 0x14U) + 0xF);
    D_800D154C->unk44 = D_800D154C->xz_velocity;
    D_800D154C->unk223 = 7;
}

void func_15076F40(void) {
    D_800D154C->unk21C = 1000;
    func_15060F28(D_800D154C, 1);
}

void func_15076F78(void) {
    s8 tmp;
    tmp = D_800D1890;
    D_800D154C->unkCC = tmp;
    tmp = D_800D1891;
    D_800D154C->unkCE = tmp;
}

void func_15076FA8(void) {
    if (D_800D1893 == 0) {
        s16 tmp;
        tmp = (func_150ADA20() % (u32) D_800D1890) - (D_800D1890 / 2);
        D_800D154C->x_position += tmp * 3.0f;
        tmp = (func_150ADA20() % (u32) D_800D1891) - (D_800D1891 / 2);
        D_800D154C->z_position += tmp * 3.0f;
    } else {
        if (D_800D154C->xz_velocity < D_800D1893) {
            D_800D154C->xz_velocity = D_800D1893;
        }
    }
}

void func_150770E4(void) {
    if (*(f32 *)((u8 *)D_800CC30C + D_800D154C->unk222 * 812) < D_800D1892) {
        func_15075400(D_800D1893);
    }
}

void func_15077174(void) {
    D_800D154C->unk10E = D_800D1890;
}

void func_15077190(void) {
    s32 tmp0 = (D_800D1890 << 8) | D_800D1891;
    if (tmp0 != 0) {
        s32 tmp1 = D_800D1892 << 7;
        func_10010630(tmp0, D_800D154C, tmp1, 0x1F4, 0x9C4);
    }
}

/* Capture both operands before selecting the slot-zero command. */
void func_150771F0(void) {
    if (D_800D1893 == 0) {
        u8 first = D_800D1890;
        u8 second = D_800D1891;
        u8 command = (D_800D1892 != 0) ? 1 : 2;

        func_1506160C(D_800D154C, command, first, second, 0);
    } else if (D_800D1892 == 0) {
        func_1502EA60((u8 *)D_800D154C, D_800D1890);
    } else {
        func_1502EA7C((u8 *)D_800D154C, D_800D1890);
    }
}

void func_15077294(void) {
    switch (D_800D1891) {
        case 0:
            D_800D154C->health = D_800D1890;
            break;
        case 1:
            D_800D154C->health--;
            break;
    }
}

void func_150772E8(void) {
    func_1503DE70(D_800D154C, D_800D1890, -1);
}

void func_15077318(void) {
    if (D_800D1890 != 0) {
        D_800D154C->unk101 |= 1;
    } else {
        D_800D154C->unk101 &= 0xFFFE;
    }
}

void func_1507735C(void) {

}

void func_15077364(void) {
    if (D_800D1893 != 0) {
        D_800D1890 += func_150ADA20() % (u32) D_800D1893;
    }
    D_800D154C->unk246 = (u8) D_800D1890;
    D_800D154C->unk249 = (u8) 0;
    D_800D154C->unk247 = (u8) D_800D1891;
    D_800D154C->unk248 = (u8) D_800D1892;
}

/* Script opcode 0x22 updates a packed value or replaces its high byte. */
void func_15077404(void) {
    s16 value;
    s32 rate;

    if (D_800D1893 != 0) {
        value = ((D_800D154C->unk246 & 0x1F) << 8) + D_800D154C->unk249;
        rate = (D_800D1891 << 8) + D_800D1892;
        /* Wrap to a signed halfword before clamping negative results. */
        value += (u32)(s16)rate * (u32)D_800BE9E4;
        if (value < 0) {
            value = 0;
        }
        D_800D154C->unk246 = (u8)((value >> 8) | 0x80);
        D_800D154C->unk249 = (u8)value;
        /* Keep the low byte store before the return and its empty delay slot. */
        goto finishRate;
finishRate:
        return;
    }
    D_800D154C->unk246 = (u8)D_800D1890;
}

void func_150774B4(void) {
    if ((D_800D154C->unk20F == D_800D154C->unk211) || (D_800D154C->unk211 == 0xFF)) {
        D_800D154C->unk25C |= 0x800;
        func_15075400(D_800D1890);
    }
}

extern u8 *D_800D2350;
extern s32 D_800D2354;
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);

/* Choose a route node and write a laterally offset destination to path slot one. */
void func_15077508(void) {
    s32 next;
    f32 x, y, z;
    s8 goals, avoid;
    s32 i;
    s32 choice, current;
    u8 *node;
    f32 reserved[2]; /* Preserve the original local layout. */
    f32 best, squaredDistance;
    f32 radius, width, dx, scoreOrDz, distance;
    s32 result;

    next = 0xFF;
    /* The path timer occupies the halfword at actor offset 0x216. */
    if (D_800D1890 != 1) {
        if (D_800D154C->unk20F == D_800D154C->unk211) {
            *(u16 *)((u8 *)D_800D154C + 0x216) = 0;
            D_800D154C->unk25C |= 0x800;
            return;
        }
        if (D_800D154C->unk211 == 0xFF) {
            *(u16 *)((u8 *)D_800D154C + 0x216) = 0;
        }
    }
    D_800D154C->unk25C &= ~0x800;
    if (D_800D2108[D_800D154C->unk13F] - 1 <= 0) {
        return;
    }
    goals = avoid = 0;
    if (D_800D154C->unk211 != 0xFF) {
        goals = 1;
    }
    if (D_800D154C->unk212[0] != 0xFF) {
        avoid = 1;
    }
    current = D_800D154C->unk20F;
    if (current == 0xFF) {
        if (D_800D1890 == 1) {
            goals = avoid = 0;
            next = D_800D154C->pad210;
        }
        if (next == 0xFF) {
            next = func_15086098(D_800D154C->x_position, D_800D154C->y_position,
                                 D_800D154C->z_position, goals, avoid,
                                 &D_800D154C->unk211, D_800D154C->unk212);
        }
    } else if (current != 0xFF) {
        if (D_800D1890 == 1) {
            node = D_800D2350 + D_800D154C->unk20F * 16;
            /* Exclude the previous node until the fallback below. */
            choice = D_800D154C->pad210;
            if (choice != 0xFF) {
                choice = 0xFF;
            }
            best = 10.0f;
            for (i = 0; i < 5; i++) {
                if (node[9 + i] != 0xFF && node[9 + i] != D_800D154C->pad210) {
                    scoreOrDz = func_150ADA68();
                    if (scoreOrDz < best) {
                        best = scoreOrDz;
                        choice = node[9 + i];
                    }
                }
            }
            result = choice;
            if (result == 0xFF) {
                D_800D154C->unk25C |= 0x800;
                result = D_800D154C->pad210;
            }
            next = result;
        } else {
            next = func_15086364(current, goals, avoid,
                                 &D_800D154C->unk211, D_800D154C->unk212);
        }
    }
    if (next != 0xFF) {
        D_800D154C->unk21E = 0;
        if (func_15086CBC(next, &x, &y, &z)) {
            *(u16 *)((u8 *)D_800D154C + 0x216) = D_800D2354;
            D_800D154C->pad210 = D_800D154C->unk20F;
            D_800D154C->unk20F = next;
            radius = (u32)(D_800D2350 + next * 16)[8];
            dx = x - D_800D154C->x_position;
            scoreOrDz = z - D_800D154C->z_position;
            squaredDistance = dx * dx + scoreOrDz * scoreOrDz;
            distance = sqrtf(squaredDistance);
            width = radius + radius;
            if (distance > 1.0f) {
                radius = (func_150ADA68() * width) / distance;
                x -= scoreOrDz * radius;
                z += dx * radius;
            }
            ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][1].x = x;
            ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][1].pad2 = y;
            ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][1].z = z;
        }
    }
}

// Matches after recovering D_800D2108 as a pointer-owned path-count table.
void func_150778F0(void) {
    u8 temp_t9;

    temp_t9 = D_800D2108[D_800D154C->unk13F] - 1;
    if (D_800D154C->unk21F != 0) {
        temp_t9 = D_800D154C->unk21F;
    }
    D_800D154C->unk21E += D_800D154C->unk221;
    D_800D154C->unk21E += temp_t9;
    D_800D154C->unk21E %= temp_t9;
    if (D_800D154C->unk21E < D_800D154C->unk220) {
        D_800D154C->unk21E = D_800D154C->unk220;
    }
}

void func_150779A8(void) {
    func_15075650();
    D_800D154C->unk223 = 0xB;
}

void func_150779D4(void) {
    struct127 *tmp;
    f32 distance;
    f32 threshold;
    u8 idx = 0;

    if (D_800D1892 != 0) {
        idx = D_800D154C->unk222;
    }
    tmp = &D_800CC2D0[idx];
    if ((D_800C3E78 != idx) && ((tmp->interaction_state != 1) || (tmp->unk65 == 0))) {
        distance = func_1505A6F8(D_800D154C, tmp);
        threshold = D_800D1893 * 8;
        if (distance < threshold) {
            func_15075400(D_800D1890);
        }
    }
}

void func_15077AA0(void) {
    D_800D154C->unk239 = D_800D1890;
}

void func_15077ABC(void) {
    D_800D154C->unk258 = D_800D1890;
    D_800D154C->unk257 = D_800D1891;
    D_800D154C->unk86 = func_150ADA20() % 0xFFU;
}

void func_15077B14(void) {
    D_800D154C->unk24C = D_800D1890;
    D_800D154C->unk24D = D_800D1891;
}

void func_15077B44(void) {
    func_15060A30((D_800D1890 << 8) + D_800D1891, D_800D154C);
}

void func_15077B80(void) {
    s32 tmp = (D_800D1890 << 8) + D_800D1891;
    D_800D154C->unk25C |= tmp;
}

void func_15077BB4(void) {
    struct127 *tmp = func_1505F0AC(D_800D1891);
    tmp->unk218 = 0;
    tmp->unk232 = D_800D1890;
}

void func_15077BE4(void) {
    s32 tmp = ~((D_800D1890 << 8) + D_800D1891);
    D_800D154C->unk25C &= tmp;
}

void func_15077C1C(void) {
    D_800D154C->unk23D = D_800D1890;
}

void func_15077C38(void) {
    struct127 *phi_s0;
    f32 tmp0;
    f32 distance;
    s32 i;

    tmp0 = D_8009A148;
    D_800D154C->unk222 = (u8)0;

    for (i = 0; i < 25; i++) {
        phi_s0 = &D_800CC2D0[i];
        if (((phi_s0->interaction_state != 0) && (phi_s0->health != 0)) &&
            ((phi_s0->immune == 0) || (phi_s0->immune == 0xFF)) &&
            ((phi_s0->unk65 == 0) || (D_800D1892 != 0)) &&
            ((phi_s0->id == D_800D1890) || ((phi_s0->interaction_state == D_800D1891) &&
            (phi_s0->stunned == 0)))) {
            if (D_800D1893 == 0) {
                D_800D154C->unk222 = i;
                return;
            }
            distance = func_1505A72C(D_800D154C, phi_s0);
            if (tmp0 > distance) {
                D_800D154C->unk222 = i;
                tmp0 = distance;
            }
        }
    }
}

void func_15077DA0(void) {
    D_800D154C->unk21E = D_800D1890;
}

/* Copy the selected signed path-node coordinates using live actor/table loads. */
void func_15077DBC(void) {
    if (D_800D1890 != 0xFA) {
        D_800D154C->unk21E = D_800D1890;
    }
    D_800D154C->x_position = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D154C->unk21E + 1].x;
    D_800D154C->y_position = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D154C->unk21E + 1].pad2;
    D_800D154C->z_position = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D154C->unk21E + 1].z;
}

void func_15077E9C(void) {
    s32 tmp = ((D_800D1890 << 8) + D_800D1891);
    func_10012718(tmp, D_800D154C, 0x5DC0, 0x1F4, 0x9C4);
}

void func_15077EEC(void) {
    D_800D154C->unk254 = D_800D1890;
}

void func_15077F08(void) {
    D_800D154C->unk1EA = (D_800D1890 << 8) | D_800D1891;
}

void func_15077F34(void) {
    D_800D154C->unk24F = D_800D1890;
    D_800D154C->unk250 = D_800D1891;
}

/* Face the next path record, then submit turning state past its byte threshold. */
void func_15077F64(void) {
    extern void func_15056A00(void *, u8, u8);
    f32 x;
    f32 z;
    u8 magnitude;
    u8 row;
    PathNode8 *node;
    s32 distance;
    u16 heading;

    /* Save the byte row across the heading query. Mode zero selects row 255. */
    row = D_800D1890;
    row--;
    node = &((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D154C->unk21E];
    x = node[1].x - D_800D154C->x_position;
    z = D_800D154C->z_position - node[1].z;
    heading = func_1505A630(x, z, 0);
    D_800D154C->unk78 = heading;
    /* Fold the high byte of the angle difference into the range 0 through 128. */
    distance = magnitude = ((s32)(D_800D154C->unk78 - D_800D154C->unk76) >> 8);
    if ((distance & 0x80) != 0) {
        distance = magnitude = (u8)-magnitude;
    }
    if (((u8 *)D_80099A3C)[row * 10] < distance) {
        D_800D154C->unk250 = D_800D1891;
        func_15056A00(D_800D154C, magnitude, row);
    }
}

void func_15078074(void) {
    f32 temp_f20;
    struct127 *tmp;
    s32 i;

    temp_f20 = 8 * D_800D1893;

    for (i = 0; i < 25; i++) {
        tmp = &D_800CC2D0[i];
        if ((tmp->interaction_state != 0) && (D_800C3E78 != i)) {
            if (func_1505A6F8(D_800D154C, tmp) < temp_f20) {
                func_15075400(D_800D1890);
                return;
            }
        }
    }
}

void func_1507813C(void) {
    s32 idx = D_800D154C->unk222;
    if (D_800CC2D0[idx].interaction_state == 0) {
        func_15075400(D_800D1890);
    }
}

void func_150781A4(void) {
    D_800D154C->unk23F = D_800D1891;
    D_800D154C->unk240 = D_800D1892;
    D_800D154C->unk241 = D_800D1890;
    D_800D154C->unk242 = D_800D1893;
}

/* Branch the actor script on strict distance to the selected path node. */
void func_150781F4(void) {
    s32 nodeIndex;
    PathNode8 *pathNode;
    f32 distance;
    f32 deltaX;
    f32 deltaZ;

    nodeIndex = D_800D1891 + 1;
    pathNode = &((PathNode8 **)D_800D2104)[D_800D154C->unk13F][nodeIndex];
    deltaX = pathNode->x - D_800D154C->x_position;
    deltaZ = pathNode->z - D_800D154C->z_position;
    distance = sqrtf((deltaX * deltaX) + (deltaZ * deltaZ));
    deltaX = (f32)(D_800D1893 << 3);

    if (((D_800D1892 == 0) && (distance < deltaX)) ||
        ((D_800D1892 != 0) && (deltaX < distance))) {
        func_15075400(D_800D1890);
    }
}

void func_150782CC(void) {
    D_800D154C->unk23E = D_800D1890;
}

void func_150782E8(void) {
    if (((D_800D1892 == 0) && (D_800D154C->unique_id == D_800D1891)) ||
        ((D_800D1892 == 1) && (D_800D154C->unique_id != D_800D1891))) {
        func_15075400(D_800D1890);
    }
}

void func_15078358(void) {
    s32 tmp = func_15083FB0(D_800D1890);
    D_800D154C->unk222 = tmp;
    if (tmp == -1) {
        D_800D154C->unk222 = 0;
    }
}

// NON-MATCHING: JUSTREG
void func_1507839C(void) {
    struct127 *tmp;
    f32 phi_f0;
    f32 phi_f2;

    if (D_800D1892 == 0) {
        tmp = &D_800CC2D0[D_800D154C->unk222];
        phi_f0 = func_1505A6F8(D_800D154C, tmp);
    } else if (D_800D1892 == 1) {
        tmp = &D_800CC2D0[D_800D154C->unk222];
        phi_f0 = func_1505A72C(D_800D154C, tmp);
    } else {
        phi_f0 = fabsf(D_800D154C->y_position - D_800CC2D0[D_800D154C->unk222].y_position);
    }

    phi_f2 = D_800D1893 * 8;
    if (D_800D1893 == 0xFF) {
        phi_f2 = D_800D154C->unk23D * 8;
    }
    if (((D_800D1891 == 0) && (phi_f0 < phi_f2)) ||
        ((D_800D1891 == 1) && (phi_f2 < phi_f0))) {
        func_15075400(D_800D1890);
    }
}

void func_15078520(void) {
    func_15075400(D_800D1890);
}

/* Write the next path-node coordinates from signed packed offsets and facing mode. */
void func_15078544(void) {
    f32 target_x;
    f32 target_y;
    f32 target_z;
    f32 offset_x;
    f32 offset_z;
    f32 sin_angle;
    f32 cos_angle;
    f32 angle;
    u8 angle_byte;
    s32 original_cmd;

    /* Keep the rotation mode locally and publish the six-bit node index. */
    original_cmd = D_800D1890;
    D_800D1890 = original_cmd & 0x3F;

    target_x = D_800CC2D0[D_800D154C->unk222].x_position;
    target_z = D_800CC2D0[D_800D154C->unk222].z_position;
    target_y = D_800CC2D0[D_800D154C->unk222].y_position;
    /* The last byte supplies the low nibbles of two signed 12-bit offsets. */
    offset_x = (((s32)(s8)D_800D1891 * 16) | (D_800D1893 >> 4)) * 8;
    offset_z = (((s32)(s8)D_800D1892 * 16) | (D_800D1893 & 0xF)) * 8;

    if ((original_cmd >> 6) == 0) {
        angle_byte = (u8)(D_800CC2D0[D_800D154C->unk222].unk7A >> 8) - 0x40;
        sin_angle = func_15048A40(angle_byte);
        cos_angle = func_150489B0(angle_byte);
    } else if ((original_cmd >> 6) == 1) {
        sin_angle = 0.0f;
        cos_angle = 1.0f;
    } else {
        angle = func_150484A0(D_800D154C->x_position - target_x, D_800D154C->z_position - target_z);
        sin_angle = sinf(angle);
        cos_angle = cosf(angle);
    }

    target_x += ((offset_x * cos_angle) + (offset_z * sin_angle));
    target_z += ((offset_z * cos_angle) - (offset_x * sin_angle));
    ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1890 + 1].x = (s16)(s32)target_x;
    ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1890 + 1].pad2 = (s16)(s32)target_y;
    ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1890 + 1].z = (s16)(s32)target_z;
}

void func_1507879C(void) {
    struct197 *temp_v0 = (struct197 *)D_800CC5A0[D_800D154C->unk222].interaction_state;
    f32 temp_f0 = temp_v0->unk8;

    if (((D_800D1892 == 0) && (temp_f0 < D_800D1891)) ||
        ((D_800D1892 == 1) && (D_800D1891 < temp_f0))) {
        func_15075400(D_800D1890);
    }
}

void func_15078874(void) {
    D_800D154C->unk251 = D_800D1890;
}

void func_15078890(void) {
    if (((D_800D1892 == 0) && (D_800D154C->unk251 == D_800D1891)) ||
        ((D_800D1892 == 1) && (D_800D154C->unk251 != D_800D1891))) {
        func_15075400(D_800D1890);
    }
}

void func_15078900(void) {
    if (D_800D1893 != 0) {
        if (D_800D154C->unk222 == 0) {
            func_15075400(D_800D1890);
        }
    } else {
        if (((D_800D1892 == 0) && (D_800D1891 == D_800CC521[D_800D154C->unk222 * 0x32C])) ||
            ((D_800D1892 == 1) && (D_800D1891 != D_800CC521[D_800D154C->unk222 * 0x32C]))) {
            func_15075400(D_800D1890);
        }
    }
}

void func_15078A08(void) {
    struct197 *temp_a0;
    struct197 *temp_v0;

    temp_v0 = D_800D154C->unk2D0;
    temp_a0 = D_800CC5A0[D_800D154C->unk222].interaction_state; // wtf
    temp_v0->unk8 = (f32) temp_a0->unk8;
    temp_v0->unkC = (f32) temp_a0->unkC;
}

s32 func_15078A60(s32 actorIndex);

void func_1507900C(void) {
    if (func_15078A60(0) != 0) {
        func_15075400(D_800D1890);
    }
}

void func_1507903C(void) {
    if (func_15078A60(0) != 0) {
        D_800D154C->unk218 = func_1507BB28(0, D_800D1890);
        D_800D154C->unk218 -= 1;
    }
}

void func_15079090(void) {
    if (func_15078A60(D_800C3E78) != 0) {
        func_15075400(D_800D1890);
    }
}

void func_150790C4(void) {
    if (func_15078A60(D_800C3E78) != 0) {
        D_800D154C->unk218 = func_1507BB28(0, D_800D1890);
        D_800D154C->unk218 -= 1;
    }
}

u8 func_1507911C(void) {
    s16 temp_a2;
    s16 phi_a0;
    u8 idx;

    temp_a2 = (D_800D1891 << 8) | D_800D1892;
    idx =  D_800D1893 & 1;
    if (idx != 0) {
        idx = D_800C3E78;
    }
    phi_a0 = D_800CC2D0[idx].y_position;
    if ((D_800D1893 & 2) != 0) {
        phi_a0 = D_800CC2D0[idx].x_position;
    }
    if (phi_a0 < temp_a2) {
        func_15075400(D_800D1890);
    }
}

void func_150791F0(void) {
    if ((s32) D_800D154C->unk2C9 < (s32) D_800D1890) {
        D_800D154C->unk1C9 = (u8)0xFFU;
    } else {
        D_800D154C->unk1C9 = D_800D1890;
    }
}

/* Face the pointed-to path entry and consume one movement step. */
void func_15079228(void) {
    s16 *entry;
    f32 x;
    f32 z;
    u16 v0;
    s32 a2;

    // D_800D3098 is read here as a pointer to the 52-byte entries.
    entry = (s16 *) (*(char **) &D_800D3098 + D_800D154C->unk251 * 52);
    x = entry[0];
    z = entry[2];
    v0 = func_1505A630(D_800D154C->x_position - x, z - D_800D154C->z_position, 0);
    a2 = v0 & 0xFFFF;
    if (v0 == 0) {
        a2 = 1;
    }
    func_1505D024(D_800D154C, D_800D1890, a2, -1);
    D_800D154C->unk218 -= 1;
    D_800D154C->unk21C = 1;
}

void func_150792E0(void) {
    D_800D154C->unk232 = D_800D1890;
}

void func_150792FC(void) {
    D_800D154C->unk2F8 &= 0xFFF8;
    D_800D154C->unk2F8 |= D_800D1890;
}

void func_15079334(void) {
    struct127 *tmp;

    if (D_800D154C->unkA8 != 0) {
        tmp = &D_800CC2D0[D_800D154C->unkA8 & 0x7F];
        tmp->unk218 = 0;
        tmp->unk232 = D_800D1890;
    }
}

void func_15079390(void) {
    u16 tmp0 = D_800D1890;
    s32 tmp1 = D_800D1891;
    s32 tmp2 = D_800D1892;
    func_1514D3B0((u8 *)D_800D154C, tmp0, tmp1, tmp2);
}

/* Choose a bounded randomized path node near the player. */
void func_150793D8(void) {
    f32 dx;
    f32 dz;
    f32 unused;
    const struct127 *player;
    u16 yaw;
    s16 x;
    s16 z;

    player = D_800CC2D0;
    x = player->x_position;
    z = player->z_position;
    if (x < -1180 || x > 1180 || z < -1180 || z > 1180) {
        x = 0;
        z = 0;
    }

    yaw = func_150ADA20();
    func_1505A184(yaw, 550.0f, 0.0f, &dx, &dz, &unused);
    x = x + dx;
    z = z + dz;
    if (x < -1200) x = -1200;
    if (x > 1200) x = 1200;
    if (z < -1200) z = -1200;
    if (z > 1200) z = 1200;
    ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1890 + 1].x = x;
    ((PathNode8 **)D_800D2104)[D_800D154C->unk13F][D_800D1890 + 1].z = z;
}

void func_15079570(void) {
    f32 temp_f2;

    temp_f2 = func_1505A6F8(D_800D154C, &D_800CC2D0[D_800D154C->unk222]);
    D_800D154C->unk44 = D_800D154C->xz_velocity;
    temp_f2 = 2.0f * (temp_f2 / D_800D154C->unk44);
    D_800D154C->y_velocity = D_800D154C->gravity * temp_f2 * 0.5f;
    D_800D154C->y_velocity += ((D_800CC2D0[D_800D154C->unk222].y_position - D_800D154C->y_position) / temp_f2) * 2.0f;
}

void func_1507965C(void) {
    s32 idx;
    struct127 *temp_v1;

    idx = func_15083FB0(D_800D1890);
    if (idx != -1) {
        temp_v1 = &D_800CC2D0[idx];
        temp_v1->unk232 = D_800D1891;
        temp_v1->unk218 = 0;
        temp_v1->unk23A = 0;
    }
}

void func_150796CC(void) {
    s32 idx = func_15083FB0(D_800D1890);
    if (D_800D1892 != 0) {
        if (idx != -1) {
            D_800CC3F5[idx * sizeof(struct127)] = D_800D1891;
        }
    } else if ((idx != -1) && (D_800CC3D4[idx * sizeof(struct127)] != 0)) {
        func_15075400(D_800D1891);
    }
}

void func_15079790(void) {
    s16 temp_t1;
    s16 temp_t0;

    if (D_800D1892 != 0) {
        D_800D154C->id = 0xFF;
    } else {
        D_800D154C->id = 0x3A;
        temp_t1 = (func_150ADA20() % 0x1F4U) - 0xFA;
        temp_t0 = (func_150ADA20() % 0x1F4U) - 0xFA;
        D_800D154C->x_position = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F]->x + temp_t1;
        D_800D154C->z_position = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F]->z + temp_t0;
    }
}

void func_15079880(void) {
    s32 tmp = D_800CC30C[0] + (s8)D_800D1892;

    if (tmp < D_800D1891) {
        tmp = D_800D1891;
    } else if (tmp >= 251) {
        tmp = 250;
    }
    D_800D1892 = tmp;
    func_15075548();
}

void func_150798F8(void) {
    D_800D1891 = D_800D154C->unk21E;
    func_150781F4();
}

void func_15079928(void) {
    s32 phi_a3;

    phi_a3 = ((D_800D1891 << 0x10) + D_800D1892) & 0xFFFF;
    if (phi_a3 == 0) {
        phi_a3 = 0xFFFF;
    }
    func_1507E7E4(D_800D154C, D_800D1890, D_800D1893, phi_a3, 0);
}

void func_15079988(void) {
    func_1507EB4C(D_800D154C, D_800D1890);
}

void func_150799B4(void) {
    s32 temp_a0 = (D_800D1890 << 8) + D_800D1891;
    if (D_800D1892 != 0) {
        temp_a0 += func_150ADA20() % (u32) D_800D1892;
    }
    func_15060A30(temp_a0, D_800D154C);
}

void func_15079A28(void) {
    D_800D154C->unk252 = D_800D1890;
    D_800D154C->unk253 = D_800D1891;
}

void func_15079A58(void) {
    D_800D2110[D_800D154C->unk13F] = (D_800D1890 << 8) + D_800D1891;
}
// void func_15079A58(void) {
//     s16 tmp = (D_800D1890 << 8) + D_800D1891;
//     D_800D2110[D_800D154C->unk13F] = tmp;
// }

u16 func_15079A98(s32 arg0) {
    PathNode8 *temp_v0;
    struct127 *temp_v1;

    temp_v0 = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F];
    temp_v1 = &D_800CC2D0[arg0];
    return func_1505A630(temp_v0->x - temp_v1->x_position, temp_v1->z_position - temp_v0->z, 0);
}

void func_15079B30(void);

void func_15079F24(void) {
    D_800D154C->unk48 = D_800D1898[D_800D1890];
}

void func_15079F50(void) {
    D_800D154C->unk23B = D_800D1890;
}

// Matched with guarded temporary-register normalization.
void func_15079F6C(void) {
    u16 high, low;
    high = D_800D1890;
    low = D_800D1891;
    /* Narrow separately so IDO keeps the low byte in t6 for the packed store. */
    low = (u8)low;
    D_800D154C->unk224 = (high << 8) | low;
    D_800D154C->unk22B = D_800D1892;
    D_800D154C->unk226 = D_800D1893;
}

/* Select the actor script or update the movement command from its speed. */
void func_15079FBC(void) {
    s16 speed;
    if ((D_800CC2D0->unk65 == 0) || (D_800CC2D0->unk44 < 5.0f)) {
        D_800D154C->unk232 = D_800D1891;
        D_800D154C->unk218 = (struct216 *)func_1507BB28(0, D_800D154C->unk232);
        D_800D154C->unk218 -= 1;
        return;
    }
    D_800D154C->unk78 = D_800CC2D0->unk31C->unk4C;
    if (D_800CC2D0->unk31C->chased) {
        speed = D_800CC2D0->unk44;
    } else {
        speed = D_800CC2D0->unk44 * D_8009A1E4;
    }
    if (speed < 17) {
        D_800D1893 += 1;
        D_800D1890 = 8;
    }
    D_800D1892 = speed;
    func_15075F40();
    D_800D154C->unkF4 |= 0x40;
}
/* The halfword selector starts eight bytes past the selected path node. */
void func_1507A100(void) {
    s32 value = ((s8)D_800D1892 * 256) | D_800D1893;

    *(s16 *)((u8 *)&((PathNode8 **) D_800D2104)
        [D_800D154C->unk13F][D_800D1890] + (D_800D1891 * 2) + 8) = value;
}

s32 func_1507A164(void) {
    s32 tmp = D_800CC30C[0] + (s8)D_800D1892;

    if (tmp < D_800D1891) {
        tmp = D_800D1891;
    } else if (tmp > D_800D1890) {
        tmp = D_800D1890;
    }
    D_800D154C->unk44 = tmp;
    if (D_800D154C->unk44 == 1.0f) {
        D_800D154C->unk44 = 0.5f;
    }
}

void func_1507A210(void) {
    D_800D154C->unk223 = 0;
    D_800D154C->unk21C = D_800D1890 * 0x64;
    D_800D154C->unk22C &= 0xFD;
    func_15075498();
}

void func_1507A270(void) {
    func_1503DE70(D_800D154C, D_800D1890, (s8)D_800D1891);
}

void func_1507A2A4(void) {
    D_800D1893 = (func_150ADA20() % (u32) D_800D1891) + D_800D1893;
    func_15075CA0();
}

void func_1507A2F8(void) {
    s32 i;
    u32 used;
    u8 sp1C[25];

    used = 0;
    for (i = 0; i < 25; i++) {
        if ((D_800CC2D0[i].interaction_state != 0) && (D_800CC2D0[i].id == D_800D1890)) {
            sp1C[used] = i;
            used++;
        }
    }
    if (used != 0) {
        i = func_150ADA20();
        D_800D154C->unkA8 = D_800D154C->unk222;
        D_800D154C->unk222 = sp1C[i % used];
    }
}

void func_1507A3B4(void) {
    D_800D154C->unk222 = D_800D154C->unkA8;
}

void func_1507A3CC(void) {
    D_800D154C->unk229 = D_800D1890;
}

s32 func_1507A3E8(void) {
    return (s32)SCRIPT_OPERAND_WORD();
}

void func_1507A428(void) {
    u32 mask = SCRIPT_OPERAND_WORD();

    D_800D154C->unk94 = ~(mask | 1U);
}

void func_1507A47C(void) {
    u32 mask = SCRIPT_OPERAND_WORD();

    D_800D154C->unk94 &= ~mask;
}

void func_1507A4D4(void) {
    u32 mask = SCRIPT_OPERAND_WORD();

    D_800D154C->unk94 |= mask;
}

#undef SCRIPT_OPERAND_WORD
#undef SCRIPT_MASK_WORD

// Matches after recovering D_800D2108 as a pointer-owned path-count table.
void func_1507A528(void) {
    s32 phi_a0;
    s32 temp_a1;

    if (D_800D1890 == 0) {
        D_800D154C->unk221 = D_800D1891;
    } else if (D_800D1890 == 1) {
        D_800D154C->unk221 = -D_800D154C->unk221;
    } else if (D_800D1890 == 2) {
        if (D_800D1892 != 0) {
            phi_a0 = D_800D1892;
        } else {
            phi_a0 = D_800D2108[D_800D154C->unk13F] - 1;
        }
        D_800D154C->unk221 = -D_800D154C->unk221;
        temp_a1 = D_800D154C->unk21E + D_800D154C->unk221;
        if (D_800D154C->unk221 > 0) {
            temp_a1 += D_800D1893;
        } else {
            temp_a1 -= D_800D1893;
        }
        if (temp_a1 >= phi_a0) {
            temp_a1 = temp_a1 - phi_a0;
        } else {
            if (temp_a1 < 0) {
                temp_a1 = temp_a1 + phi_a0;
            }
        }
        D_800D154C->unk21E = temp_a1;
    }
}

void func_1507A620(void) {
    u8 idx;
    u16 tmp;

    idx = D_800D154C->unk222;
    if (D_800D1891 != 0) {
        tmp = D_800D154C->unk78 >> 8;
    } else {
        tmp = (D_800D154C->unk7A - func_1505A630(D_800CC2D0[idx].x_position - D_800D154C->x_position, D_800D154C->z_position - D_800CC2D0[idx].z_position, 0)) >> 8;
    }
    if ((u8)(tmp - D_800D1892) < (u8)(D_800D1893 - D_800D1892)) {
        func_15075400(D_800D1890);
    }
}

s32 func_1507A6FC(s32 arg0) {
    // really??
    u32 tmp0 = (3 * arg0) & 0xFFFFFFFFFFFFFFFF;
    u32 tmp1 = tmp0 & 0xFFFFFFFFFFFFFFFF;
    return D_800BE748[tmp1 & 0xFFFFFFFFFFFFFFFF];
}

void func_1507A71C(void) {
    u16 tmp0 = func_1507A6FC(D_800D1890);
    u16 tmp1 = ((D_800D1891 << 8) | D_800D1892);

    if ((tmp0 & tmp1) == tmp1) {
        func_15075400(D_800D1893);
    }
}

void func_1507A774(void) {
    u16 temp_v0 = (D_800D1891 << 8) | D_800D1892;
    if (D_800BE9F0 == temp_v0) {
        func_15075400(D_800D1890);
    }
}

void func_1507A7C0(void) {
    D_800D154C->disable_run = (u8) D_800D1890;
}

void func_1507A7DC(void) {
    func_150836CC(D_800D154C, D_800D1890);
}

void func_1507A808(void) {
    D_800D154C->unk22C = (D_800D154C->unk22C & D_800D1890) | D_800D1891;
}

void func_1507A838(void) {
    if (D_800D154C->health == D_800D1891) {
        func_15075400(D_800D1890);
    }
}

void func_1507A878(void) {
    func_1512D748(0, D_800D1890, D_800D1891);
}

void func_1507A8A8(void) {
    if ((D_800CC335 != 0) || (D_800BE616 != 0)) {
        func_15075400(D_800D1890);
    }
}

void func_1507A8EC(void) {
    if (D_800D1891 == D_800CC2D4[D_800D154C->unk222 * sizeof(struct127)]) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400(D_800D1890);
    }
}

void func_1507A984(void) {
    s32 temp_v0;

    if (D_800D1890 != 0) {
        temp_v0 = func_15083E90(D_800D1890);
        if (temp_v0 != 0) {
            if (D_800D1892 == 0) {
                D_800D154C->unk101 |= 4;
            }
            if (D_800D1893 != 0) {
                D_800D154C->unk101 |= 0x40;
            }
            D_800D154C->unk65 = ((s32) (temp_v0 - (s32)&D_800CC2D0) / 0x32C) + 1;
            D_800D154C->unk5C = D_800D1891;
        }
    } else {
        D_800D154C->unk65 = 0;
    }
}

/* Update heading fields through the original nine-selector script command. */
void func_1507AA48(void) {
    u16 value;
    f32 angle;
    PathNode8 *path;
    PathNode8 *first;
    PathNode8 *second;

    value = (D_800D1890 << 8) | D_800D1891;
    switch (D_800D1892) {
        case 0:
            D_800D154C->unk78 = D_800D154C->unk76 + value;
            break;
        case 1:
            D_800D154C->unk78 = D_800D154C->unk76 - value;
            break;
        case 2:
            D_800D154C->unk78 = value;
            break;
        case 3:
            D_800D154C->unk76 = D_800D154C->unk78;
            D_800D154C->unk7A = D_800D154C->unk78;
            break;
        case 4:
            path = ((PathNode8 **)D_800D2104)[D_800D154C->unk13F];
            second = &path[D_800D1891];
            first = &path[D_800D1890];
            angle = func_150484A0(second[1].x - first[1].x,
                second[1].z - first[1].z);
            D_800D154C->unk78 = (u32)(angle * D_8009A20C) + (D_800D1893 << 8) + 0x4000;
            break;
        case 5:
            D_800D154C->unk78 = func_150ADA20();
            break;
        case 6:
            D_800D154C->unk78 = D_800D154C->unk76;
            break;
        case 7:
            D_800D154C->unk76 = D_800CC34A[D_800D154C->unk222 * 0x196] + value;
            break;
        case 8:
            D_800D154C->unk76 = D_800D154C->unk7A;
            break;
    }
}

void func_1507ACB0(void) {
    D_800D154C->unk220 = D_800D1890;
    D_800D154C->unk21F = D_800D1891;
}

void func_1507ACE0(void) {
    D_800D154C->unk1E5 = D_800D1890;
    D_800D154C->unk1E6 = D_800D1890;
    D_800D154C->unk1E7 = D_800D1891;
    D_800D154C->unk1E8 = D_800D1891;
}

void func_1507AD30(void) {
    D_800D154C->unk255 = D_800D1890;
    D_800D154C->unk256 = D_800D1891;
}

void func_1507AD60(void) {
    D_800D154C->unk1E4 = D_800D1890;
}

void func_1507AD7C(void) {
    D_800D154C->unkF4 |= func_1507A3E8();
}

void func_1507ADAC(void) {
    D_800D154C->unkF4 &= ~func_1507A3E8();
}

void func_1507ADE0(void) {
    s32 res;
    s32 temp_lo;
    s32 b = D_800D154C->unk7A;
    s32 a = D_800D154C->unk78;

    res = a - b;
    if (res < 0) {
        res = -res;
    }
    if (res >= 32769) {
        res = res + 0xFFFF0000;
    }
    if (res < 0) {
        res = -res;
    }
    temp_lo = res / (s32)D_800D1890;
    D_800D154C->unk1E6 = temp_lo >> 8;
    D_800D154C->unk1E8 = temp_lo & 0xFF;
}

void func_1507AE78(void) {
    D_800D154C->unk229 = D_800D1890;
}

void func_1507AE94(void) {
    D_800D154C->unkD2 = (D_800D1890 << 8) | D_800D1891;
    D_800D154C->unkD4 = (D_800D1892 << 8) | D_800D1893;
    D_800D154C->unkD2 *= D_800D154C->xz_scale;
    D_800D154C->unkD4 *= D_800D154C->y_scale;
}

void func_1507AF3C(void) {
    D_800D154C->unkD6 = (D_800D1890 << 8) | D_800D1891;
    D_800D154C->unkD6 *= D_800D154C->y_scale;
}

void func_1507AF98(void) {
    D_800D154C->unkD8 = (D_800D1890 << 8) | D_800D1891;
    D_800D154C->unkDA = (D_800D1892 << 8) | D_800D1893;
    D_800D154C->unkD8 *= D_800D154C->xz_scale;
    D_800D154C->unkDA *= D_800D154C->xz_scale;
}

void func_1507B040(void) {
    D_800D154C->unk76 = D_800D154C->unk7A;
}

void func_1507B058(void) {
    struct127 *sp24 = D_800D154C;
    s32 sp20 = D_800C3E78;

    D_800D154C = func_15072208(D_800D154C, 0);
    D_800C3E78 = ((s32)D_800D154C - (s32)&D_800CC2D0) / 0x32C;

    if (D_800D154C != 0) {
        switch (D_800D1890) {
            case 0:
                func_1506160C(D_800D154C, 1, D_800D1891, 0, 0);
                break;
            case 1:
                D_800D154C->unk232 = D_800D1891;
            case 2:
                D_800D154C->unk218 = func_1507BB28(0, D_800D1891);
                D_800D154C->unk21C = 0;
        }
    }
    D_800C3E78 = sp20;
    D_800D154C = sp24;
}

void func_1507B15C(void) {
    D_800D154C->disable_jump = D_800D1890;
}

void func_1507B178(void) {
    s16 tmp  = (D_800D1891 << 8) | D_800D1890;
    if (D_800D1893 == 2) {
        D_800D154C->unkE8 = (s16) (tmp * D_800D154C->y_scale);
    } else if (D_800D1893 == 1) {
        func_15062B50(D_800D154C, tmp);
    } else {
        func_15062B1C(D_800D154C, tmp);
    }
}

void func_1507B234(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(300, 1800);
    }
}

void func_1507B280(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(300, 3000);
    }
}

void func_1507B2CC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(300, 1800);
    }
}

void func_1507B318(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(300, 0xBB8);
    }
}

void func_1507B364(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}

void func_1507B3B0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x2BC, 0xFA0);
    }
}

void func_1507B3FC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}

void func_1507B448(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}

void func_1507B494(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0xBE, 0x514);
    }
}

void func_1507B4E0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(100, 800);
    }
}

void func_1507B52C(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(100, 800);
    }
}

void func_1507B578(void) {
    D_800D154C->unkD0 = D_800D1890;
    D_800D154C->unk114 = D_800D1891;
}

void func_1507B5C4(void) {
    if (D_800D154C->unk31C->unk75 == D_800D1891) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400(D_800D1890);
    }
}

void func_1507B630(void) {
    if ((D_800D154C->disable_run == 0) && (D_800D154C->unk28 == 0.0f)) {
        if (D_800D154C->unk31C->unk78 != 0) {
            D_800D1890 ^= 1;
        }
        if (D_800D1890 != 0) {
            D_800D154C->unk31C->unk8C |= 0x4000;
            D_800D154C->unk31C->unk8F = 0;
        }
    } else {
        D_800D154C->unk218 -= 1;
    }
    D_800D154C->unk21C = 100;
}

void func_1507B6E0(void) {
    if ((D_800D154C->disable_run != 0) || (D_800D154C->unk28 > 5.0f)) {
        D_800D154C->unk218 -= 1;
        D_800D154C->unk21C = 0x64;
    }
}

void func_1507B734(void) {
    u16 tmp = ((D_800D1890 << 8) | D_800D1891);
    if (D_800D1893 != 0) {
        D_800D154C->unk31C->unk8C = tmp;
        D_800D154C->unk31C->unk8F = D_800D1892;
    } else {
        D_800D154C->unk31C->unk8A = tmp;
        D_800D154C->unk31C->unk8E = D_800D1892;
    }
}

void func_1507B7BC(void) {
    func_15075548();
    D_800D154C->unk223 = 17;
}

void func_1507B7E8(void) {
    struct127 *tmp = &D_800CC2D0[D_800D154C->unk222];
    if ((tmp->stunned != 0) || (tmp->health == 0)) {
        D_800D1891 ^= 1;
    }
    if (D_800D1891 != 0) {
        func_15075400(D_800D1890);
    }
}

/* Preserve actor/page context around a byte-selected void script callback.
 * The generic table passes one opcode word; this bridge uses D_800D1890.
 */
void func_1507B884(s32 unusedOpcode) {
    struct127 *savedActor;
    s32 savedPage;
    u8 command;
    void (*callback)(s32);

    /* A plain (void) cast makes IDO spill the unused argument to its
     * stack home. Short-circuit discard keeps the table's s32 ABI. */
    (void)(unusedOpcode && 0);
    command = D_800D1890;
    callback = D_80086150[command];
    if (callback != 0) {
        savedActor = D_800D154C;
        savedPage = D_800C3E78;
        callback(command);
        D_800D154C = savedActor;
        D_800C3E78 = savedPage;
    }
}

void func_1507B8F4(void) {

    if (D_800BE616 != 0) {
        if ((D_800D1891 != 0) || ((D_800D154C->unk31C != 0) && (D_800D154C->unk31C->unk84 != 0))) {
            func_15075400(D_800D1890);
        }
    }
}

void func_1507B958(void) {
    D_800D154C->unkB0 = D_800D1890;
}

/* Toggle the selected path-record key gate before the optional script step. */
void func_1507B974(void) {
    struct127 *actor = D_800D154C;
    u8 selector = D_800D154C->unk65;

    /* A zero selector keeps the current actor. Other slots are one-based. */
    if (selector != 0) {
        actor = &D_800CC2D0[selector - 1];
    }
    /* Compare the key at byte six of the selected eight-byte path node. */
    if (D_800D1891 == *(u16 *)(((u8 **)D_800D2104)[actor->unk13F] +
            actor->unk21E * 8 + D_800D1893 * 8 + 6)) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400(D_800D1890);
    }
}
void func_1507BA48(void) {
    u16 tmp = ((D_800D1892 << 8) | D_800D1893);
    if (D_800D1890 != 0) {
        tmp += func_150ADA20() % (u32) D_800D1890;
    }
    func_15060A9C(tmp, D_800D154C);
}

void func_1507BAD0(void) {
    D_800D154C->unkFC = func_1507A3E8();
}

void func_1507BAF8(void) {
    D_800D154C->unk2CC = func_1507A3E8();
}

void func_1507BB20(void) {
}

typedef struct {
    struct216 *script;
    u8 id;
    u8 reserved05[3];
} ScriptLookupEntry;
extern ScriptLookupEntry D_80086A88[];
extern struct216 D_8009A120;

/* Return the script address for the requested ID, using the global fallback. */
s32 func_1507BB28(s32 unused, s32 id) {
    u8 *resource;
    ScriptLookupEntry *table;
    ScriptLookupEntry *cursor;
    s32 index;

    resource = (u8 *)D_800D1588[D_800D154C->id];
    if (resource == NULL) {
        return (s32)&D_8009A120;
    }
    table = *(ScriptLookupEntry **)(resource - 0x10);
    if (table == NULL) {
        return (s32)&D_8009A120;
    }
    index = 0;
    cursor = table;
    while (cursor->id != id) {
        if (cursor->script == NULL) {
            /* Test the ID before the null sentinel. ID zero may match it. */
            cursor = D_80086A88;
            table = cursor;
            index = 0;
            while (D_80086A88[index].id != id) {
                if (table->script == NULL) {
                    for (;;) {}
                }
                index++;
                /* Keep the parallel cursor so IDO emits both fallback addresses. */
                cursor++;
                table++;
            }
            return (s32)D_80086A88[index].script;
        }
        index++;
        cursor++;
    }
    return (s32)table[index].script;
}

void func_1507BC14(struct127 *arg0) {

    if (arg0->unk21C != 0) {
        if (arg0->unk218 != 0) {
            if (arg0->unk21C != 25500) {
                arg0->unk21C = arg0->unk21C - D_800CC264;
            }
            if ((arg0->unk21C >= 50000) || (arg0->unk21C == 0)) {
                arg0->unk21C = 0;
                if ((arg0->unkF4 & 0x400) != 0) {
                    arg0->unk21C = 20000;
                    arg0->unkF4 &= ~0x400;
                    arg0->unkF4 |= 4;
                }
            } else {
                return;
            }
        }
    }

    if (arg0->unk218 == 0) {
        arg0->unk218 = func_1507BB28(0, arg0->unk232);
        arg0->unk21C = 0;
    }

    while (arg0->unk21C == 0) {
        if (arg0->unk218->unk0 >= 0xF7) {
            arg0->unk218 = (u8 *)(arg0->unk218) + 1;
        } else {
            D_800D1890 = arg0->unk218->unk1;
            D_800D1891 = arg0->unk218->unk2;
            D_800D1892 = arg0->unk218->unk3;
            D_800D1893 = arg0->unk218->unk4;
            D_80086730[arg0->unk218->unk0]();
            arg0->unk218 = (u8 *)(arg0->unk218) + 5;
        }
    }
}

/* The script supplies a field selector from 0 through 18 and a comparison from 0 through 5. */

s32 func_15078A60(s32 actorIndex) {
    s32 value;
    struct126 *extra;
    struct127 *subject;
    u8 facing;
    u8 delta;
#if !defined(__sgi) || defined(__GNUC__)
    /* Retail leaves the comparison operand unset for unsupported selectors.
     * Keep the zero fallback in portable builds. */
    value = 0;
#endif
    switch (D_800D1892) {
    case 0:
        value = D_800CC2D0[actorIndex].xz_velocity;
        break;
    case 1:
        value = D_800CC2D0[actorIndex].unk2E4;
        break;
    case 2:
        value = D_800CC2D0[actorIndex].unk2E8;
        break;
    case 3:
        value = D_800CC2D0[actorIndex].unk2EC;
        break;
    case 4:
        value = D_800CC2D0[actorIndex].y_position;
        break;
    case 5:
        value = D_800CC2D0[actorIndex].unk44;
        break;
    case 6: /* Compare the smaller angular distance in a 256-unit turn. */
        subject = &D_800CC2D0[actorIndex];
        facing = subject->unk7A >> 8;
        facing -= 64;
        delta = (u8)(u32)(func_150484A0(subject->x_position - D_800D154C->x_position,
                                        subject->z_position - D_800D154C->z_position) *
                          D_8009A198) -
                facing;
        value = delta;
        if (value >= 129)
            value = 256 - value;
        break;
    case 7:
        value = D_800CC2D0[actorIndex].unk13C;
        break;
    case 8:
        value = D_800CC2D0[actorIndex].stunned;
        break;
    case 9:
        extra = D_800CC2D0[actorIndex].unk31C;
        value = 0;

        if (((s16)extra->unk8 != 0) && (extra->unk16 != 0)) {
            value = 2;
        }
        break;
    case 10:
        value = D_800CC2D0[actorIndex].unk28;
        break;
    case 11:
        value = D_800CC2D0[0].unk31C->unk78;
        break;
    case 12:
        value = D_800CC2D0[0].unk31C->matrix_physics;
        break;
    case 13:
        value = D_800CC2D0[0].unk102;
        break;
    case 14:
        value = D_800BE9EC;
        break;
    case 15:
        value = D_800CC2D0[D_800D154C->unk222].id;
        break;
    case 16:
        value = D_800CC2D0[actorIndex].health;
        break;
    case 17:
        value = D_800CC2D0[D_800D154C->unk222].unk232;
        break;
    case 18:
        value = D_800CC2D0[actorIndex].disable_run;
        break;
    }
    if ((D_800D1891 == 0 && value == D_800D1893) || (D_800D1891 == 1 && value != D_800D1893) ||
        (D_800D1891 == 2 && value < D_800D1893) || (D_800D1891 == 3 && value > D_800D1893) ||
        (D_800D1891 == 4 && value <= D_800D1893) || (D_800D1891 == 5 && value >= D_800D1893))
        return 1;
    return 0;
}
/* Script command 0xC0. Resolve a subject for the counters and script fields.
 * Fields 8 through 11 always operate on the executing actor. */
void func_15079B30(void) {
    s32 index;

    switch (D_800D1891) {
    case 0:
    case 1:
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the current index address load in the selector branch delay slot. */
useCurrentActor:
#endif
        index = D_800C3E78;
        break;
    default:
        index = func_15083FB0((u8)(D_800D1891 - 2));
        if (index == -1) {
            return;
        }
#if defined(__sgi) && !defined(__GNUC__)
        /* Let the current actor path skip the lookup path's address reload. */
actorResolved:
#endif
        break;
    }

    {
        u32 *counter;

        switch (D_800D1892) {
        case 1:
            counter = (u32 *)&D_800CC2D0[index].unk2E4;
            break;
        case 2:
            counter = (u32 *)&D_800CC2D0[index].unk2E8;
            break;
        case 3:
            counter = (u32 *)&D_800CC2D0[index].unk2EC;
            break;
        case 4:
        case 5: {
            struct127 *savedActor;
            s32 savedIndex;

            savedActor = D_800D154C;
            savedIndex = D_800C3E78;
            D_800D154C = &D_800CC2D0[index];
            D_800C3E78 = index;
            if (D_800D154C->unk232 != D_800D1890) {
                D_800D154C->unk232 = D_800D1890;
                D_800D154C->unk218 = (struct216 *)func_1507BB28(0, D_800D154C->unk232);
                D_800D154C->unk21C = 0;
            }
            D_800C3E78 = savedIndex;
            D_800D154C = savedActor;
            return;
        }
        case 6:
#if defined(__sgi) && !defined(__GNUC__)
            *(f32 *)&D_800CC2D0[index].padC8 = (f32)(u32)D_800D1890;
#else
            {
                f32 value = D_800D1890;
                __builtin_memcpy(&D_800CC2D0[index].padC8, &value, sizeof(value));
            }
#endif
            return;
        case 7:
            D_800CC2D0[index].unkB8 = 0.0f;
            return;
        case 8: {
            u16 heading;

            heading = func_15079A98(D_800D154C->unk222);
            if ((func_15079A98(D_800C3E78) - heading) & 0x8000) {
                D_800D154C->unk221 = D_800D1890;
            }
            return;
        }
        case 9: {
            u16 packedValue = (D_800D1893 << 8) | D_800D1890;

            D_800D154C->unk244 = packedValue;
            return;
        }
        case 10:
            D_800D154C->unk236 = D_800D154C->unk23D + (s8)D_800D1890;
            return;
        case 11:
            D_800D154C->pad22A = D_800D1890;
            return;
#if !defined(__sgi) || defined(__GNUC__)
        /* Retail reuses sp+0x28 for invalid selectors. Reject them on hosts. */
        default:
            return;
#endif
        }

        switch (D_800D1893) {
        case 0: *counter = D_800D1890; break;
        case 1: (*counter)--; break;
        case 2: *counter += D_800BE9E4; break;
        case 3: (*counter)++; break;
        case 4: *counter -= D_800BE9E4; break;
        case 5: *counter -= D_800CC264; break;
        case 6: *counter += D_800CC264; break;
        }
    }
}
