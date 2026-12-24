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

#pragma GLOBAL_ASM("asm/nonmatchings/game_11A680/func_150ED748.s")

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
