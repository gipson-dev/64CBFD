#include <ultra64.h>
#include "structs.h"
u16 func_1505A630(f32, f32, s32);

f32 func_15144BC8(f32);

/* Return the shortest signed turn in degrees, keeping a half turn positive. */
f32 func_150ED1D0(f32 start, f32 end) {
    f32 delta;

    start = func_15144BC8(start);
    end = func_15144BC8(end);
    delta = func_15144BC8(end - start);
    if (delta > 180.0f) {
        delta = -360.0f + delta;
    }
    return delta;
}

/* Query the heading helper using relative X/Z and the actor scalar at 0x40. */
f32 func_150ED234(void *actor, void *other) {
    return func_150ED1D0((f32) (func_1505A630((*(f32 *)((char *)(other) + 0x14)) - (*(f32 *)((char *)(actor) + 0x14)), (*(f32 *)((char *)(actor) + 0x1C)) - (*(f32 *)((char *)(other) + 0x1C)), 0) + 0x4000) * 0.005493164f, (*(f32 *)((char *)(actor) + 0x40)));
}

f32 func_150484A0(f32, f32);
f32 func_15048408(f32);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 sqrtf(f32);
/* Degrees per radian, no-flight error, radians per degree and two speed
 * factors (148.25). The final pair converts a speed ratio back to degrees. */
extern f32 D_800A1590, D_800A1594, D_800A1598, D_800A159C;
extern f32 D_800A15A0, D_800A15A4, D_800A15A8;

/* Compare the target range with the trajectory at the supplied pitch. */
f32 func_150ED298(struct127 *actor, f32 pitch, f32 x, f32 y, f32 z, f32 offset) {
    f32 time, other, root;
    f32 ox, oy, oz;
    f32 dx, vertical, horizontal, dz, height, range;
    f32 angle, error;
    struct255 *joints;
    f32 matrix[4][4];
    f32 gravity, twice;

    joints = actor->unk1D4;
    if (joints != NULL) {
        /* Joint 3 supplies the origin and forward direction instead of actor pitch. */
        guMtxL2F(matrix, (Mtx *)((u8 *)joints + 0xC0));
        func_150A7960(&matrix[0][0], 0.0f, 0.0f, 1.0f, &ox, &oy, &oz);
        ox -= matrix[3][0];
        oy -= matrix[3][1];
        oz -= matrix[3][2];
        vertical = func_150484A0(oy, sqrtf(ox * ox + oz * oz)) * D_800A1590;
        pitch = vertical;
        if (vertical > 180.0f) {
            pitch = vertical - 360.0f;
        }
        ox = matrix[3][0];
        oy = matrix[3][1];
        oz = matrix[3][2];
    } else {
        ox = actor->x_position;
        oy = actor->y_position;
        oz = actor->z_position;
    }
    dx = x - ox;
    height = y - oy;
    dz = z - oz;
    twice = 2.0f;
    range = sqrtf(dx * dx + dz * dz) - offset;
    if (range < 100.0f) range = 100.0f;
    error = D_800A1594;
    angle = pitch * D_800A1598;
    horizontal = cosf(angle) * D_800A159C;
    vertical = sinf(angle) * D_800A15A0;
    gravity = -2.5f;
    root = vertical * vertical + twice * (height * gravity);
    if (root > 0.0f) {
        root = sqrtf(root);
        vertical = -vertical;
        time = (vertical - root) / gravity;
        /* Preserve the later positive crossing when there are two. */
        if (time > 0.0f) {
            other = (vertical + root) / gravity;
            if (other > 0.0f && other > time) {
                time = other;
            }
        }
        if (time > 0.0f) {
            time *= horizontal;
            error = range - time;
        }
    } else {
        /* At or above the apex, return a scaled pitch correction. */
        error = (func_15048408(sqrtf(-2.0f * height * gravity) * D_800A15A4) * D_800A15A8 - pitch) * 1000.0f;
    }
    return error;
}

extern u8 D_800BE616;
extern u16 **D_800BE728;
extern struct127 D_800CC2D0[];

/* Record the selected player's camera bit when the interaction is enabled. */
void func_150ED578(struct127 *actor) {
    struct126 *state = actor->unk31C;
    struct127 *player;
    struct108 *camera;
    s32 index;

    if (state != NULL && state->unk84 == 0) {
        index = D_800BE616 ? actor->unk127 : actor->unk124;
        if (*D_800BE728[index] & 0x10) {
            player = &D_800CC2D0[index];
            if (player->unk31C->pad196[1] != 0) {
                camera = player->camera;
                if (camera != NULL) {
                    actor->pad2FC[0] |= 1U << camera->unk23D;
                }
            }
        }
    }
}

void func_15062FC0(struct127 *, s32, s32, s32, s32, s32, u32, u32);

/* Scroll two mesh parts. Actor 0x28 reverses the inputs and uses 124 vertices per part. */
void func_150ED638(void *record, s32 first, s32 second) {
    struct127 *actor = record;
    s32 count;
    s32 swap;

    first = first < -45 ? -45 : (first > 45 ? 45 : first);
    second = second < -45 ? -45 : (second > 45 ? 45 : second);
    if (actor->id == 0x28) {
        count = 124;
    } else {
        swap = first;
        first = second;
        count = 28;
        second = swap;
    }
    func_15062FC0(actor, 0, 0, 2048, 2048, count, -second * 7, 0);
    func_15062FC0(actor, 1, count, 2048, 2048, count, -first * 7, 0);
}

/* Interaction 30 extends the player record with a target and turret angles. */
typedef struct {
    u8 pad00[0x129];
    s8 target, bias;
    u8 pad12B;
    u16 timer;
    u8 pad12E[0x8A];
    f32 pitch, yaw;
} TurretState;

typedef struct {
    struct126 *state;
    u8 pad04[0x328];
} DriverStateSlot;

typedef struct {
    u8 pad00[0x2BC];
    struct17 focus;
    u8 pad2C8[0x30];
    struct17 eye;
    u8 pad304[0xD0];
    struct127 *actor;
    u8 pad3D8[0x5C8];
} TurretView;

extern DriverStateSlot D_800CC5EC[];
extern TurretView *D_800DBFF0;
extern s8 D_8008FD8C, D_800E0BCE[];
extern f32 D_800A15AC, D_800A15B0, D_800A15B4, D_800A15B8, D_800A15BC;
extern f32 D_800A15C0, D_800A15C4, D_800A15C8, D_800A15CC, D_800A15D0;
extern f32 D_800A15D4, D_800A15D8, D_800A15DC, D_800A15E0, D_800A15E4, D_800A15E8, D_800A15EC;
extern OSContPad D_800BE748[];
extern u16 D_800BE710[];
extern f32 D_800BE9A4;
extern s32 D_800BE9E4, D_800CC268, D_800CC288;
extern u8 D_800C3E78;
void func_1504C854(struct127 *);
void func_15052590(struct127 *);
void func_15052F9C(struct127 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(struct127 *, f32, f32, s32, s32);
f32 func_1505A6F8(struct127 *, struct127 *);
s32 func_1507BB28(s32, s32);
s32 func_1508DAEC(s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, void *, f32 *, f32 *, f32 *, f32 *, s32 *, u32 *, f32);
s32 func_151452C4(struct17 *, struct17 *, struct17 *, f32, struct17 *, struct17 *, f32 *, f32 *);
s32 func_1514D3B0(u8 *, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

#define TURRET(a) ((TurretState *)(a)->unk31C)
#define STEERING(a) (*(s8 *)&(a)->unk22B)

/* Update the driver, independent tread speeds and turret for actor state 30. */
void func_150ED748(struct127 *actor) {
    s32 slot, controller, alive = 1;
    u8 controlled, driver;
    u16 oldHeading;
    struct127 *player;
    OSContPad *pad;
    s32 action;
    s16 turnRate;
    f32 power;
    s8 stick;
    s32 left, right;
    f32 speed;
    s16 turn;
    s32 pad134[3];
    s32 skidding;

    struct127 *target;
    s32 gap128;
    struct127 *autoTarget;
    f32 offset, angle, leadX, leadZ, dx, relative, lead, lateral;
    f32 dz, yaw, step, change;
    s32 padF0;
    f32 best;
    s32 i, chosen, count;
    f32 score, range, height;
    s32 index, hit;
    f32 x, y, z;
    struct17 direction;
    f32 inverse, distance;
    struct17 nearPoint, farPoint;
    f32 nearDistance, farDistance;
    TurretView *view;
    struct127 *gunner;
    s8 viewNumber;

    slot = D_800BE616 ? actor->unk127 : 0;
    actor->pad2FC[0] = 0;
    actor->unk124 = 0;
    controlled = 0;
    driver = actor->unk124;
    oldHeading = actor->unk7A;
    actor->unk247 = 16;
    actor->unk248 = 8;
    if (!D_800BE616) {
        if (actor->unk13C) {
            controlled = 1;
            if (fabsf(actor->xz_velocity) > 5.0f) {
                actor->unkD0 = 1;
                actor->unk114 = 2.0f;
                if (actor->xz_velocity < 0.0f) actor->unkD0 = 2;
            }
        }
    } else {
        driver = actor->unk127;
        if (actor->unk127 != 255) {
            if (!D_800CC5EC[actor->unk127].state->unk84) controlled = 1;
            player = &D_800CC2D0[driver];
            if (player->health) {
                if (player->unk31C->unk128 & 0x80) {
                    if (TURRET(player)->timer) {
                        actor->immune = 255;
                        if (TURRET(player)->timer > D_800BE9E4) {
                            TURRET(player)->timer -= D_800BE9E4;
                        } else {
                            TURRET(player)->timer = 0;
                            func_1508DAEC(driver, 0);
                            actor->immune = 0;
                        }
                    }
                } else if ((player->unk31C->unk128 & 0x10) && !TURRET(player)->timer) {
                    func_1508DAEC(driver, 0);
                }
            }
        }
    }
    if (controlled) {
        player = &D_800CC2D0[driver];
        alive = player->health;
        power = 0.0f;
        action = 0;
        if (alive) {
            pad = &D_800BE748[driver];
            stick = pad->stick_x;
            actor->unk247 = 50;
            actor->unk248 = 50;
            power = D_800A15AC;
            if ((player->unk31C->unk128 & 1) && (*D_800BE728[driver] & 0x8000) && TURRET(player)->timer) {
                actor->unk247 = actor->unk248 = 28;
                pad->stick_y = 80;
                power = 2.0f * D_800A15AC;
                if (TURRET(player)->timer > D_800BE9E4) {
                    TURRET(player)->timer -= D_800BE9E4;
                } else {
                    TURRET(player)->timer = 0;
                    func_1508DAEC(driver, 0);
                }
            }
            turnRate = ((s16)(18.0f - actor->xz_velocity * (D_800A15B0 / power)) * 0.5f + 9.0f) * D_800BE9A4;
            if (turnRate < 10) turnRate = 10;
            if ((*D_800BE728[driver] & 0x10) && ((player->unk31C->unk128 & 2) || !D_800BE616)) {
                power = 0.0f;
                action = 31;
                stick = 0;
                STEERING(actor) = 0;
                actor->xz_velocity = 0.0f;
            }
            STEERING(actor) += (stick - STEERING(actor)) / 4;
            if (D_800BE616) STEERING(actor) = stick;
            if (!stick && STEERING(actor) >= -4 && STEERING(actor) <= 4) STEERING(actor) = 0;
            actor->unkF4 |= 0x40;
            actor->unk78 = actor->unk7A - STEERING(actor) * turnRate;
            controller = driver;
            if (D_800BE616 && driver < 2 && D_800E0BCE[driver]) controller = D_800E0BCE[driver];
            if (D_800BE710[controller] & 0x2000) {
                actor->unk21C = 0;
                actor->unk218 = (struct216 *)func_1507BB28(0, 2);
            }
        }
        if (actor->disable_run) {
            power = 0.0f;
            actor->disable_run--;
        }
        actor->unk44 = D_800BE748[driver].stick_y * power;
        player->unk31C->unk75 = action;
        player->unk31C->unk78 = action;
    } else if (D_800C3E78 < D_8008FD8C) {
        func_1504C854(actor);
        if (driver < 4 && (*D_800BE728[driver] & 0x2000)) D_800CC288 = 0x2000;
        if (D_800CC288 & 0x2000) actor->unk244 = 1;
    }
    actor->unk247 = 50;
    actor->unk248 = 50;
    if (!D_800BE616 || D_800C3E78 >= D_8008FD8C || !actor->unk31C->unk120) func_15052590(actor);
    if (!actor->interaction_state) return;
    if (actor->unk232 == 13) {
        func_15052F9C(actor, 180.0f, 5, 68, 1, 16, 255, 0, 0, 0);
    } else if (!D_800BE616 && (D_800CC268 & 1)) {
        player = &D_800CC2D0[actor->unk124];
        if (!player->unk65 && !player->unk31C->unk78 && (actor->unk25C & 0x400)) {
            if (player->unk44 > 15.0f && player->y_velocity > 10.0f) {
                func_1505327C(actor, 68.0f, 4.0f, 13, 5);
            } else if (!player->disable_run && player->unk28 > 70.0f && !player->stunned &&
                       func_1505A6F8(player, actor) < 100.0f) {
                func_15052F9C(actor, 180.0f, 5, 68, 1, 16, 255, 0, 1, 0);
            }
        }
    }
    left = right = 0;
    if (actor->health) {
        speed = actor->xz_velocity;
        turn = (s16)(actor->unk7A - oldHeading) / 70;
        if (fabsf(actor->unk44) > 4.0f) {
            /* Preserve the unit gain in the retail tread blend. */
            speed = speed * D_800A15B8 + actor->unk44 * (D_800A15B4 / 1.0f);
        }
        left = (s32)speed + turn;
        right = (s32)speed - turn;
    }
    func_150ED638(actor, left, right);
    if (actor->id == 0x77 || actor->id == 0x28) {
        if (actor->xz_velocity > 5.0f && actor->unk44 <= 0.0f) skidding = 1;
        else {
            skidding = 0;
            if (actor->xz_velocity < -5.0f && actor->unk44 >= 0.0f) skidding = 1;
        }
        if (skidding) func_1514D3B0((u8 *)actor, 25, 13, 0);
        else func_1514D3B0((u8 *)actor, 25, 14, 0);
        ((u8 *)&actor->pad6C)[0] = (skidding ? 12 : 15) + 10;
        ((u8 *)&actor->pad6C)[1] = 19;
    }
    if (D_800CC2D0[slot].unk31C->unk84) {
        if (TURRET(actor)->target >= 0) {
            /* Temporarily lead the target for both heading and ballistic range. */
            autoTarget = &D_800CC2D0[TURRET(actor)->target];
            dx = autoTarget->x_position - actor->x_position;
            dz = autoTarget->z_position - actor->z_position;
            lead = autoTarget->xz_velocity * (sqrtf(dx * dx + dz * dz) / 200.0f);
            angle = autoTarget->unk40 * D_800A15BC;
            leadX = sinf(angle) * lead;
            leadZ = cosf(angle) * lead;
            autoTarget->x_position += leadX;
            autoTarget->z_position += leadZ;
            relative = func_150ED234(actor, autoTarget) * D_800A15C0;
            lateral = sinf(relative) * cosf(actor->unkC4 * D_800A15C4);
            yaw = func_150484A0(lateral * 1000.0f,
                                cosf(relative) * cosf(actor->unkB8 * D_800A15C8) * 1000.0f) * D_800A15CC;
            offset = TURRET(actor)->bias * 400.0f;
            TURRET(actor)->yaw -= func_150ED1D0(yaw + TURRET(actor)->bias * 10.0f, TURRET(actor)->yaw) * 0.125f;
            TURRET(actor)->pitch += func_150ED298(actor, TURRET(actor)->pitch - actor->unkB8,
                                                 autoTarget->x_position, autoTarget->y_position, autoTarget->z_position, offset) * D_800A15D0;
            autoTarget->x_position -= leadX;
            autoTarget->z_position -= leadZ;
        } else {
            TURRET(actor)->yaw *= D_800A15D4;
            TURRET(actor)->pitch *= D_800A15D4;
        }
    } else if (controlled && alive) {
        best = 0.0f;
        step = 3.0f * D_800BE9A4;
        chosen = -1;
        viewNumber = 0;
        count = D_8008FD8C;
        if (D_800BE616 && slot < 2 && D_800E0BCE[slot]) {
            viewNumber = D_800E0BCE[slot] + 1;
        } else {
            if (D_800BE748[slot].button & 1) TURRET(actor)->yaw += step;
            if (D_800BE748[slot].button & 2) TURRET(actor)->yaw -= step;
        }
        if (D_800CC2D0[driver].unk31C->pad196[1]) viewNumber = slot + 1;
        if (!D_800BE616) count = 25;
        if (!viewNumber) {
            /* Prefer targets close to the turret heading and close to the vehicle. */
            for (i = 0; i < count; i++) {
                if (i == slot) continue;
                target = &D_800CC2D0[i];
                if (D_800BE616 || (target->unkF8 & 0x40)) {
                    score = func_150ED1D0(func_150ED234(actor, target), TURRET(actor)->yaw);
                    if (score < 0.0f) score = -score;
                    score = 35.0f - score;
                    if (score < 0.0f) score = 0.0f;
                    if (score > 0.0f) {
                        x = actor->x_position - target->x_position;
                        z = actor->z_position - target->z_position;
                        range = sqrtf(x * x + z * z);
                        if (range < D_800A15D8) {
                            if (range < 1.0f) range = 1.0f;
                            score /= range;
                            if (score > best) {
                                best = score;
                                chosen = i;
                            }
                        }
                    }
                }
            }
            if (chosen != -1) {
                target = &D_800CC2D0[chosen];
                height = D_800BE616 ? target->y_position + 40.0f : *(s16 *)((u8 *)target + 0x1AA);
                change = func_150ED298(actor, 0.0f, target->x_position, height, target->z_position, 0.0f) * D_800A15DC;
                step = 4.0f * D_800BE9A4;
                if (change > step) change = step;
                if (change < -step) change = -step;
                TURRET(actor)->pitch += change;
            } else {
                TURRET(actor)->pitch *= D_800A15E0;
            }
        } else {
            view = &D_800DBFF0[viewNumber - 1];
            gunner = view->actor;
            if (gunner->unk197) {
                angle = -gunner->unk170 - actor->unkB8;
                yaw = actor->unk40 - 90.0f - gunner->unk16C;
                while (angle > 180.0f) angle -= 360.0f;
                while (angle < -180.0f) angle += 360.0f;
                while (yaw > 180.0f) yaw -= 360.0f;
                while (yaw < -180.0f) yaw += 360.0f;
                TURRET(actor)->pitch = angle;
                TURRET(actor)->yaw = yaw;
            } else {
                /* A closer opposing actor takes precedence over the world hit. */
                direction.unk0 = view->focus.unk0 - view->eye.unk0;
                direction.unk4 = view->focus.unk4 - view->eye.unk4;
                direction.unk8 = view->focus.unk8 - view->eye.unk8;
                inverse = 1.0f / sqrtf(direction.unk0 * direction.unk0 + direction.unk4 * direction.unk4 +
                                       direction.unk8 * direction.unk8);
                direction.unk0 *= inverse;
                direction.unk4 *= inverse;
                direction.unk8 *= inverse;
                distance = D_800A15E4;
                hit = func_150AC9C0(view->eye.unk0, view->eye.unk4, view->eye.unk8,
                                    direction.unk0, direction.unk4, direction.unk8, NULL, NULL,
                                    &x, &y, &z, &distance, NULL, NULL, 0.0f);
                if (hit) hit = 1;
                for (index = 0, target = D_800CC2D0; index < D_8008FD8C; index++, target++) {
                    if (*(u8 *)&actor->pad128 != *(u8 *)&target->pad128) {
                        x = target->x_position - view->eye.unk0;
                        z = target->z_position - view->eye.unk8;
                        if (sqrtf(x * x + z * z) + 200.0f < distance &&
                            func_151452C4(&view->eye, &direction, (struct17 *)&target->x_position, 150.0f,
                                          &nearPoint, &farPoint, &nearDistance, &farDistance) && nearDistance < distance) {
                            distance = nearDistance;
                            hit = 2;
                        }
                    }
                }
                *(u8 *)&gunner->pad128 &= ~0x40;
                if (hit) {
                    if (hit == 2) *(u8 *)&gunner->pad128 |= 0x40;
                    x = direction.unk0 * distance + view->eye.unk0;
                    y = direction.unk4 * distance + view->eye.unk4;
                    z = direction.unk8 * distance + view->eye.unk8;
                    TURRET(actor)->pitch += func_150ED298(actor, 0.0f, x, y, z, 0.0f) * D_800A15E8;
                } else {
                    TURRET(actor)->pitch *= D_800A15EC;
                }
            }
        }
    }
    if (TURRET(actor)->pitch < -20.0f) TURRET(actor)->pitch = -20.0f;
    if (TURRET(actor)->pitch > 80.0f) TURRET(actor)->pitch = 80.0f;
    if (TURRET(actor)->yaw > 360.0f) TURRET(actor)->yaw -= 360.0f;
    if (TURRET(actor)->yaw < 0.0f) TURRET(actor)->yaw += 360.0f;
    /* The joint consumes adjacent signed halfwords in units of 1/50 degree. */
    ((s16 *)&actor->unk2E4)[0] = (s32)(TURRET(actor)->yaw * 50.0f);
    ((s16 *)&actor->unk2E4)[1] = -(s32)(TURRET(actor)->pitch * 50.0f);
}
#undef STEERING
#undef TURRET

extern OSContPad D_800BE748[];
void func_151254F4(struct108 *, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);

/* Interaction state 37. Reset the actor and update its camera's player slot. */
void func_150EEC84(s32 address) {
    struct108 *camera;
    struct127 *player;
    s32 slot;

    ((struct127 *)address)->unk5 = 3;
    ((struct127 *)address)->unkE4 = 0;
    ((struct127 *)address)->immune = 0xFF;
    ((struct127 *)address)->pad328[0] = 0;
    if (((struct127 *)address)->camera != NULL) {
        camera = ((struct127 *)address)->camera;
        slot = 0;
        if (camera->unk23D == 3) {
            slot = 1;
        }
        func_151254F4(camera, slot);
        ((u8 *)((struct127 *)address)->unk31C)[0x78] = 0x29;
        D_800BE748[slot].button &= ~0x10;
        player = &D_800CC2D0[slot];
        /* func_150054C4 stores the player index used for the actor pool here. */
        player->pad2FC[0] |= 1U << camera->unk23D;
        if (player->pad10A) {
            func_1517F488(255, 0, 0, 180, 20, camera->unk23D);
            player->pad10A = 0;
        }
    }
}

void func_151045E0(s32, s32, s32);
void func_15052590(struct127 *actor);

/* Enter state three once, then run the actor update on every call. */
void func_150EEDA8(struct127 *actor) {
    if (actor->unk5 != 3) {
        func_151045E0((s32)actor, 15, 0x437A0000);
        actor->unk5 = 3;
        actor->unkE4 = 0;
        actor->immune = 255;
    }
    func_15052590(actor);
}
