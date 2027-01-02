#include <ultra64.h>
#include "structs.h"
extern s16 D_800DC204[];
extern s16 D_800DC206[];
f32 sqrtf(f32);
/* Keep the current provider return declaration; this caller ignores it. */
s32 func_15123A54(struct108 *);
void func_1512C150(struct108 *);


/* Restored functions for asm/157840.s. */

extern u8 D_800C3671, D_800BE616;
extern s32 D_800BE9F0;
extern f32 D_800A3650, D_800A3658, D_800A365C, D_800A3660, D_800A3664;
extern f32 D_800A3668, D_800A366C, D_800A3670;
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
struct QueryTriangle71820;
s32 func_150A3FC4(f32, f32, struct QueryTriangle71820 *, s16 *, f32 *);
void func_1510E8BC(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
void func_151236D0(struct108 *);
void func_15128774(struct108 *, struct127 *);
void func_1512523C(struct108 *);
struct127 *func_15125490(struct108 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)
#define VIEW(t,p,o) (*(t *)((u8 *)(p) + (o)))
#define CF(o) VIEW(f32,camera,o)
#define CW(o) VIEW(s32,camera,o)
#define CB(o) VIEW(u8,camera,o)
#define TRACK_STATE VIEW(u8 *,camera,0x3D4)
#define TRACKED ((struct108 *)camera)->unk3D0
#define GROUND VIEW(f32,TRACKED,0x180)
#define FLOOR CF(0x35C)
#define TARGET CF(0x354)
#define FLAGS ((struct108 *)camera)->unk84
#define MODE ((struct108 *)camera)->unk2C
#define LIFT CF(0x8C4)

/* Resolve the camera floor and adjust the vertical target for changes in terrain. */
void func_1512A390(void *camera) {
    /* Retail snapshots this coordinate even though no later instruction reads it. */
    volatile f32 baseY;
    s32 active;
    u16 height, radius, width;
    f32 clearance;
    f32 missing;
    struct127 *actor = TRACKED;

    baseY = VIEW(f32,actor,0x28);
    if (TRACK_STATE != NULL) {
        active = TRACK_STATE[0x4E];
        clearance = VIEW(s16,TRACK_STATE,0x114);
    } else {
        active = 0;
        func_1507C3E0(actor, &height, &radius, &width);
        clearance = (s16)height;
    }
    /* Retail masks the Boolean result, so this early exit is unreachable. */
    if ((!FLAGS) & 0x40) {
        FLOOR = TARGET = GROUND;
        return;
    }
    if (CB(0x23C) || (FLAGS & 0x400000) || (CW(0x5F0) & 0x40) ||
        !func_150A3FC4(CF(0x2F8), CF(0x300), VIEW(struct QueryTriangle71820 *,camera,0x644),
                       &VIEW(s16,camera,0x648), &FLOOR)) {
        func_1510E8BC((s32)&CW(0x644), (s32)&CW(0x648), (s32)&FLOOR, (s32)&CF(0x360),
            (s32)&CW(0x640), 0, CF(0x2F8), FLOOR, CF(0x300), CF(0x308), 0, 0, D_800A3650, CF(0x2FC), 1);
    }
    missing = D_800A3658;
    if (D_800BE9F0 == 0x28) {
        CF(0x364) = missing;
        CF(0x360) = missing;
    }
    if (CF(0x364) != missing) CF(0x360) = CF(0x364);
    func_151236D0(camera);
    missing = D_800A365C;
    if (!(FLAGS & 0x10) && !VIEW(u8,TRACKED,0x102) && !D_800C3671 && !CB(0x92C) && VIEW(f32,TRACKED,0x17C) < FLOOR) {
        func_15128774(camera, TRACKED);
        missing = D_800A3660;
    }
    if (FLOOR == missing) {
        if (D_800BE616) {
            FLOOR = GROUND;
        } else {
            FLOOR = D_800A3664;
            FLAGS |= 0x800000;
            func_1510E8BC((s32)&CW(0x644), (s32)&CW(0x648), (s32)&FLOOR, (s32)&CF(0x360),
                (s32)&CW(0x640), 0, CF(0x2F8), CF(0x2FC), CF(0x300), CF(0x308), 0, 0, missing, CF(0x2FC), 1);
            missing = D_800A3668;
        }
    } else {
        FLAGS &= ~0x800000;
    }
    if (CF(0x364) != missing) CF(0x360) = CF(0x364);
    if (VIEW(u8,TRACKED,0x137)) FLOOR = TARGET = VIEW(f32,TRACKED,0x18);
    if (D_800C3671 || VIEW(u16,camera,0x7F4)) {
        FLOOR = TARGET = GROUND;
        return;
    }
    if (((MODE & 0x100) || MODE != 0x80) && FLOOR < CF(0x360) && CF(0x360) < CF(0x2FC)) {
        FLOOR = CF(0x360);
        TARGET = FLOOR;
    } else {
        TARGET = FLOOR;
    }
    if (CB(0x92C)) {
        if ((TARGET == missing && TARGET < GROUND) || CF(0x928) < fabsf(TARGET - GROUND)) TARGET = GROUND;
    } else if (!D_800C3671 && !(FLAGS & 0x20000000)) {
        if ((FLAGS & 0x10000000) && TARGET < GROUND) FLOOR = TARGET = GROUND;
        if (MODE != 0x80 || ((CW(0x5F0) & 0x80) && VIEW(u8,TRACKED,0x81)) || (FLAGS & 0x800)) {
            if (TARGET < CF(0x2A8)) TARGET = CF(0x2A8);
        }
    }
    if (!(FLAGS & 0x10000000) && MODE != 0x80) {
        if ((CW(0x5F0) & 1) && active) FLOOR = VIEW(f32,TRACKED,0x118);
        if (MODE == 0x80) {
            if (CF(0x2FC) < TARGET + 30.0f) CF(0x2FC) = TARGET + 30.0f;
            func_1512523C(camera);
            return;
        }
        if (CW(0x6C8) && VIEW(s16,camera,0x730)) CF(0x348) = VIEW(s16,camera,0x730);
        else CF(0x348) = CF(0x34C);
    } else {
        TARGET = FLOOR;
    }
    /* Preserve rounding when the target is expressed relative to the floor. */
    TARGET = (TARGET - FLOOR) + FLOOR;
    if ((!(FLAGS & 0x4000) ||
         (actor = func_15125490(camera), missing = D_800A366C, actor == NULL)) &&
        VIEW(u8,TRACKED,0xAD) == 1 && MODE != 0x80 && missing != CF(0x360)) {
        TARGET = CF(0x360) + 50.0f;
    }
    if ((CW(0x5F0) & 0x40) && !VIEW(u8,TRACKED,0x137)) {

        if (CF(0x2A8) - CF(0x2B4) < -5.0f) {
            CW(0x8D0) = 2;
            LIFT += 10.0f;
        } else if (CF(0x2A8) - CF(0x2B4) > 5.0f) {
            CW(0x8D0) = 1;
            LIFT -= 10.0f;
        } else {
            CW(0x8D0) = 0;
            LIFT = 0.0f;
        }
        LIFT = LIFT < -300.0f ? -300.0f : LIFT > 300.0f ? 300.0f : LIFT;
        func_150495B0(&CF(0x8CC), LIFT, &CF(0x8C8), 1.0f, 1.5f, CF(0x7B4));
        if ((TARGET = CF(0x8CC) + CF(0x2A8) + clearance * D_800A3670) < CF(0x348) + GROUND) TARGET = CF(0x348) + GROUND;
        else TARGET = TARGET; /* Retail reloads the stored single-precision result. */
        TARGET = TARGET < FLOOR + 50.0f ? FLOOR + 50.0f : TARGET;
        TARGET = TARGET < CF(0x360) + 50.0f ? CF(0x360) + 50.0f : TARGET;
        FLAGS |= 0x10000000;
        CF(0x674) = 0.0f;
        CB(0x848) = 1;
        goto finish;
    }
    if (CB(0x848)) {
        CF(0x674) = 1.0f;
        FLAGS &= ~0x10000000;
        CW(0x8D0) = 0;
        CB(0x848) = 0;
    }
finish:
    if (MODE != 0x100 && !VIEW(u8,TRACKED,0x137) && CF(0x2FC) < FLOOR + 40.0f) CF(0x2FC) = FLOOR + 40.0f;
}
#undef TRACK_STATE
#undef VIEW
#undef CF
#undef CW
#undef CB
#undef TRACKED
#undef GROUND
#undef FLOOR
#undef TARGET
#undef FLAGS
#undef MODE
#undef LIFT

typedef struct { s16 x, y, width, height; } CoordinatePreset1512ABF8;
extern CoordinatePreset1512ABF8 D_80089590[4], D_800DC200[4][4];
extern u8 D_800DC0C0[];
extern s32 D_80082FA0;

/* Copy and scale the four coordinate presets for each output group. */
void func_1512ABF8(void) {
    u8 group, index;

    /* Truncate each coordinate after each scale. Width and height stay unchanged. */
    for (group = 0; group < 4; group++) {
        index = 0;
        do {
            D_800DC200[group][index] = D_80089590[index];
            if (D_80082FA0 > 0 && D_80082FA0 < 4) {
                D_800DC200[group][index].x = D_800DC200[group][index].x * 0.5f;
                D_800DC200[group][index].y = D_800DC200[group][index].y * 0.5f;
            }
            if (D_800BE9F0 == 27 || D_800BE9F0 == 30) {
                D_800DC200[group][index].x = D_800DC200[group][index].x * 0.75f;
                D_800DC200[group][index].y = D_800DC200[group][index].y * 0.75f;
            }
            index++;
        } while (index < 4);
    }
    bzero(D_800DC0C0, 0x130);
}

typedef struct {
    u8 pad[0x24];
    f32 top, bottom, left, right;
    u8 tail[0x14C];
} ProjectionBounds157840;
extern s32 D_800BE628;
extern f32 D_800DC1F0, D_800DC1F4, D_800DC1F8, D_800DC1FC;
extern f32 D_800A3674;
s32 func_1512B53C(u8 *);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1512B1B8(u8 *, s32, s32, s32);
s32 func_1512B730(struct108 *, f32 *, void *);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);

/* Project the pivot and move the camera away from obstructed screen edges. */
void func_1512AD54(struct108 *actor) {
    s32 column, row, depth;
    f32 height = actor->unk2C0;
    struct17 position;
    f32 limit, speed;

    if (func_1512B53C(((u8 *)actor))) return;
    if (!(actor->unk84 & 0x10)) {
        if (((f32 *)actor->unk3D0)[96] < ((f32 *)actor->unk3D0)[95] && ((f32 *)actor->unk3D0)[95] - 40.0f <= height)
            height = ((f32 *)actor->unk3D0)[95] - 40.0f;
    }
    func_1501A764(actor->unk23D, actor->unk2BC, height, actor->unk2C4,
                  &D_800DC1F0, &D_800DC1F4, &D_800DC1F8);
    depth = D_800DC1F8;
#define VIEW_BOUNDS (&((ProjectionBounds157840 *)D_800BE628)[actor->unk23D])
    column = (s32)D_800DC1F0 < (s32)VIEW_BOUNDS->left ? (s32)VIEW_BOUNDS->left :
             ((s32)VIEW_BOUNDS->right < (s32)D_800DC1F0 ? (s32)VIEW_BOUNDS->right : (s32)D_800DC1F0);
    row = (s32)D_800DC1F4 < (s32)VIEW_BOUNDS->top ? (s32)VIEW_BOUNDS->top :
          ((s32)VIEW_BOUNDS->bottom < (s32)D_800DC1F4 ? (s32)VIEW_BOUNDS->bottom : (s32)D_800DC1F4);
    if (column < VIEW_BOUNDS->left || VIEW_BOUNDS->right <= column ||
        row < VIEW_BOUNDS->top || VIEW_BOUNDS->bottom <= row) {
        *(s16 *)(((u8 *)actor) + 0x5F8) = 1;
        ((u8 *)actor)[0x8B8] = 0;
        return;
    }
#undef VIEW_BOUNDS
    ((u8 *)actor)[0x8B8] = 1;
    *(s16 *)(((u8 *)actor) + 0x8BA) = row;
    func_1512B1B8(((u8 *)actor), column, row, depth);
    position = *(struct17 *)&actor->unk2F8;
    func_1512B730(actor, (f32 *)(((u8 *)actor) + 0x3EC), &D_800DC1FC);
    if (3.0f < fabsf(*(f32 *)(((u8 *)actor) + 0x3EC))) {
        func_1508EF80(&position.unk0, &actor->unk2BC, *(f32 *)(((u8 *)actor) + 0x3EC), &position.unk0);
        speed = 6.0f;
        limit = 8.0f;
        if (*actor->unk36C & 3) {
            speed *= D_800A3674;
            limit *= D_800A3674;
        }
        func_150495B0(&actor->unk2F8, position.unk0, (f32 *)(((u8 *)actor)+0x3FC), speed, limit, actor->unk7B4);
        func_150495B0(&actor->unk2FC, position.unk4, (f32 *)(((u8 *)actor)+0x400), speed, limit, actor->unk7B4);
        func_150495B0(&actor->unk300, position.unk8, (f32 *)(((u8 *)actor)+0x404), speed, limit, actor->unk7B4);
        *(s16 *)(((u8 *)actor) + 0x5F8) = 0;
    } else {
        *(s16 *)(((u8 *)actor) + 0x5F8) = 1;
    }
    if (D_800DC1FC != 0.0f) actor->unk2FC -= D_800DC1FC;
    if (actor->unk240 == 1) actor->unk240 = 0;
    actor->unk698 = 0;
}


extern u8 D_800BEAC0;

/* Request the fixed state unless the actor can use its normal handler. */
void func_1512B100(u8 *actor) {
    s32 type = *(s32 *)(actor + 0x2C);

    if ((type & ~0x100) && !D_800BEAC0 && !D_800C3671) {
        if ((type != 0x40) && (*(s32 *)(actor + 0x84) & 8) &&
            !(*(s32 *)(actor + 0x84) & 0x200) && !actor[0x23C] &&
            !(*(s32 *)(actor + 0x5F0) & 0x80) && !(*(s32 *)(actor + 0x5F0) & 0x40)) {
            func_1512AD54((struct108 *)actor);
        } else {
            *(s16 *)(actor + 0x5F8) = 1;
            *(u16 *)(actor + 0x5FC) = 2;
            *(s16 *)(actor + 0x5FE) = 60;
        }
    }
}

typedef struct {
    u32 shift;
    u32 bias;
} SampleScale157840;

extern const SampleScale157840 D_80089630[8];
typedef struct {
    u8 pad[0x2C];
    f32 left, right;
    u8 tail[0x14C];
} ScreenBounds157840;

extern s32 D_800BE628;
typedef struct {
    u8 state;
    u8 active;
    u8 previous;
    u8 pad3;
    s32 value;
    s32 threshold;
} ActorThresholdTransition;

s32 func_1512B630(u8 *, ActorThresholdTransition *, s32, s32, s32, s32);

/* Smooth the search extents and scan both sides of the current column. */
void func_1512B1B8(u8 *actor, s32 column, s32 row, s32 reference) {
    s32 result;
    s32 differences[640];
    s16 extent;
    s32 height;
    s32 i;
    u16 sample;
    const SampleScale157840 *scale;
    CoordinatePreset1512ABF8 *preset;
    s32 start;
    s32 depth;

    preset = &D_800DC200[actor[0x23D]][*(s16 *)(actor + 0x1B4)];
    extent = preset->x;
    height = preset->y;
    *(f32 *)(actor + 0x60C) += (extent - *(f32 *)(actor + 0x60C)) * 0.05f;
    /* The original narrows before adding the half unit. */
    extent = (s16)*(f32 *)(actor + 0x60C) + 0.5f;
    *(f32 *)(actor + 0x610) += (height - *(f32 *)(actor + 0x610)) * 0.05f;

    /* Stop each direction as soon as the transition accepts a depth sample. */
    start = extent / 4;
    for (i = start; i < extent; i++) {
        if (((ScreenBounds157840 *)D_800BE628)[actor[0x23D]].left < column - i) {
            sample = (*(u16 **)(actor + 0x8BC) + column)[0 - i];
            depth = sample;
            scale = &D_80089630[depth >> 13];
            differences[extent - i] = reference - ((scale->bias + (((depth >> 2) & 0x7FF) << scale->shift)) >> 3);
            result = func_1512B630(actor, (ActorThresholdTransition *)(((u8 (*)[76])D_800DC0C0)[actor[0x23D]]),
                               differences[extent - i], i, extent * 3 / 4, 0);
            if (result) {
                i = extent;
            }
        }
    }
    for (i = start; i < extent; i++) {
        if (column + i < ((ScreenBounds157840 *)D_800BE628)[actor[0x23D]].right) {
            sample = (*(u16 **)(actor + 0x8BC) + column)[i];
            depth = sample;
            scale = &D_80089630[depth >> 13];
            differences[i + extent] = reference - ((scale->bias + (((depth >> 2) & 0x7FF) << scale->shift)) >> 3);
            result = func_1512B630(actor, (ActorThresholdTransition *)(((u8 (*)[76])D_800DC0C0)[actor[0x23D]] + 12),
                               differences[i + extent], i, extent * 3 / 4, 0);
            if (result) {
                i = extent;
            }
        }
    }
}


/* Reset each active slot marker while the actor's refresh counter is nonzero. */
s32 func_1512B53C(u8 *actor) {
    typedef struct {
        u32 reserved;
        f32 count;
        u8 tail[0x178];
    } SlotSetting;
    s32 index;
    u32 offset;

    if (*(s16 *)(actor + 0x5FC) == 0) goto inactive;
    {
        *(s16 *)(actor + 0x5F8) = 1;
        index = 0;
        offset = 0;
        /* Reload the selected count after each marker store. */
        while ((f32)index < ((SlotSetting *)D_800BE628)[actor[0x23D]].count) {
            *(u16 *)(*(u8 **)(actor + 0x8BC) + offset) = 0xFFFC;
            index = (s32)((u32)index + 1);
            offset += 2;
        }
        *(f32 *)(actor + 0x60C) = 0.0f;
        *(s16 *)(actor + 0x5FC) -= 1;
        return 1;
    }
inactive:
    return 0;
}

void func_1512B5FC(u8 *arg0, s32 arg1, s32 arg2) {
    *(arg0 + 2) = *(arg0 + 1);
    if (*(s32 *) (arg0 + 4) < arg1) {
        *(arg0 + 1) = 0;
    } else {
        *(arg0 + 1) = 1;
    }
    *(s32 *) (arg0 + 8) = arg2;
    *(s32 *) (arg0 + 4) = arg1;
}

/* Update a directional transition from the actor's signed threshold. */
s32 func_1512B630(u8 *actor, ActorThresholdTransition *transition,
                  s32 threshold, s32 value, s32 otherValue, s32 alternate) {
    s32 actorThreshold;

    if (alternate == 0) {
        actorThreshold = *(s16 *)((u8 *)D_800DC204 +
                                  *(s16 *)(actor + 0x1B4) * 8 +
                                  actor[0x23D] * 0x20);
    } else {
        actorThreshold = *(s16 *)((u8 *)D_800DC206 +
                                  *(s16 *)(actor + 0x1B4) * 8 +
                                  actor[0x23D] * 0x20);
    }
    if (*(s32 *)(actor + 0x84) & 0x8000) {
        actorThreshold = (s16)(actorThreshold * 2);
    }
    if ((actorThreshold < threshold) && (value < otherValue)) {
        transition->state = 2;
        func_1512B5FC((u8 *)transition, value, threshold);
        return 1;
    }
    if ((actorThreshold < threshold) && (otherValue < value)) {
        transition->state = 1;
        func_1512B5FC((u8 *)transition, value, threshold);
        return 1;
    }
    transition->active = 0;
    transition->state = 0;
    transition->threshold = 0xFFFC;
    return 0;
}

typedef struct {
    ActorThresholdTransition edge[4];
    u8 direction;
    u8 pad31[27];
} CameraEdges157840;
extern s32 D_800BE9E4;
extern f32 D_800A367C, D_800A3680, D_800A3684;
#define CAMERA_EDGES (((CameraEdges157840 *)D_800DC0C0)[camera->unk23D])
#define CAM_S16(offset) (*(s16 *)((u8 *)camera + (offset)))

/* Apply the depth transitions to the horizontal camera offset. */
s32 func_1512B730(struct108 *camera, f32 *offset, void *unused) {
    f32 left, right;
    s32 active = 0;
    u8 leftState;
    u8 rightState;
    u8 topState;
    u8 bottomState;

    leftState = CAMERA_EDGES.edge[0].state;
    left = CAMERA_EDGES.edge[0].value + 1.0f;
    right = CAMERA_EDGES.edge[1].value + 1.0f;
    rightState = CAMERA_EDGES.edge[1].state;
    topState = CAMERA_EDGES.edge[2].state;
    bottomState = CAMERA_EDGES.edge[3].state;
    if (leftState == 2 && rightState != 2) CAMERA_EDGES.direction = 0;
    else if (leftState != 2 && rightState == 2) CAMERA_EDGES.direction = 1;
    if (topState == 2 && bottomState != 2) CAMERA_EDGES.direction = 2;
    else if (topState != 2 && bottomState == 2) CAMERA_EDGES.direction = 3;
    if (leftState == 2 || rightState == 2) {
        f32 limit = D_800DC200[camera->unk23D][camera->unk1B4].x + 1;
        if (leftState == 2 && rightState == 2) {
            if (((u8 *)camera->unk3D0)[0xAD] != 1 && !((u8 *)camera->unk3D4)[0x120]) {
                camera->unk5FE -= D_800BE9E4;
                if (camera->unk5FE < 0) camera->unk5FE = 0;
            }
            if (camera->unk2C != 0x80) CAM_S16(0x3F0) = 30;
            if (CAMERA_EDGES.edge[1].value < CAMERA_EDGES.edge[0].value) *offset = limit - left;
            else if (CAMERA_EDGES.edge[0].value < CAMERA_EDGES.edge[1].value) *offset = right - limit;
            else if (CAMERA_EDGES.direction == 0) *offset = limit - left;
            else *offset = right - limit;
        } else {
            CAM_S16(0x3F0) = 0;
            camera->unk5FE = 60;
            /* Retail tests the camera mode on each side even though both formulas agree. */
            if (CAMERA_EDGES.edge[0].state == 2) {
                if (camera->unk23C) *offset = limit - (CAMERA_EDGES.edge[0].value + 1.0f);
                else *offset = limit - (CAMERA_EDGES.edge[0].value + 1.0f);
            } else {
                if (camera->unk23C) *offset = (CAMERA_EDGES.edge[1].value + 1.0f) - limit;
                else *offset = (CAMERA_EDGES.edge[1].value + 1.0f) - limit;
            }
        }
        camera->unk26C = D_800A367C;
        active = 1;
    } else {
        CAMERA_EDGES.edge[0].state = 4;
        CAMERA_EDGES.edge[1].state = 4;
        *offset -= *offset * D_800A3680;
        camera->unk5FE = 60;
    }
    /* Keep the saved camera settings until the frame after the timer expires. */
    if (CAM_S16(0x3F0)) {
        CAM_S16(0x3F0) -= D_800BE9E4;
        if (CAM_S16(0x3F0) < 0) CAM_S16(0x3F0) = 0;
        if (camera->unk3F4 == -1.0f) {
            camera->unk3F4 = camera->unk374;
            camera->unk3F8 = camera->unk348;
            camera->unk374 = 150.0f;
            camera->unk348 = D_800A3684;
        }
    } else if (camera->unk3F4 != -1.0f) {
        camera->unk374 = camera->unk3F4;
        camera->unk348 = camera->unk3F8;
        camera->unk3F4 = -1.0f;
        camera->unk3F8 = -1.0f;
    }
    return active;
}
#undef CAMERA_EDGES
#undef CAM_S16


typedef struct {
    s32 type;
    u8 pad04[0x10];
    f32 x, y, z, verticalSpeed;
    s32 pad24;
    f32 baseY;
    u8 pad2C[0x14];
    f32 heading;
    u8 pad44[0x13C];
    f32 height;
    s32 pad184;
    s32 region;
    u8 pad18C[0x18C];
    struct108 *camera;
    u8 tail[0x10];
} CameraProbe157840;

struct ContextActor71820;
s32 func_15044380(f32, f32, f32, struct ContextActor71820 *, s32, s32);
extern u8 D_80089120[], D_800CBDD2, D_800CBDD3, D_800CBDD4;
extern f32 D_800A3688, D_800A368C, D_800A3690;
#define CAMERA_FIELD(off) (*(f32 *)((u8 *)camera + (off)))
#define CAMERA_RADIUS CAMERA_FIELD(0x94C)
#define CAMERA_HEIGHT CAMERA_FIELD(0x950)
#define CAMERA_TRACKED (((u8 *)camera->unk3D0)[0x102])

/* Probe the camera position with the current collision settings, then restore the shared flags. */
void func_1512BB10(struct108 *camera) {
    s32 savedMode;
    s32 fixed = 0;
    CameraProbe157840 probe;
    s32 hit;
    s32 saved2, saved1, saved4;

    if (!(camera->unk84 & 0x40000) && !((u8 *)camera->unk3D4)[0x95] &&
        camera->unk2C != 0x40 && !(camera->unk84 & 0x80) && !(camera->unk84 & 0x200)) {
        saved2 = D_80089120[2];
        saved1 = D_80089120[1];
        if (camera->unk5F0 & 0x800) {
            CAMERA_RADIUS = 20.0f;
            CAMERA_HEIGHT = 40.0f;
        } else if (camera->unk5F0 & 0x10) {
            CAMERA_RADIUS = 20.0f;
            CAMERA_HEIGHT = 72.0f;
        } else if (camera->unk374 > 580.0f) {
            CAMERA_RADIUS = 70.0f;
            CAMERA_HEIGHT = 140.0f;
        } else if (D_800BE9F0 == 0x31 && camera->unk23E == 3) {
            CAMERA_RADIUS = 20.0f;
            CAMERA_HEIGHT = 50.0f;
            fixed = 1;
        } else if ((camera->unk73C != 0 && camera->unk73C != 1 && camera->unk73C != 3) ||
                   (CAMERA_TRACKED && (camera->unk2B0 != ((f32 *)camera->unk3D0)[5] ||
                                       camera->unk2B8 != ((f32 *)camera->unk3D0)[7])) ||
                   ((u8 *)camera->unk3D4)[0x1B3]) {
            CAMERA_RADIUS = 20.0f;
            CAMERA_HEIGHT = 20.0f;
        } else if (CAMERA_TRACKED) {
            CAMERA_RADIUS = 25.0f;
            CAMERA_HEIGHT = 30.0f;
            fixed = 1;
        } else {
            CAMERA_RADIUS = 30.0f;
            CAMERA_HEIGHT = 60.0f;
        }
        if (camera->unk23C) {
            CAMERA_FIELD(0x954) = 0.0f;
            CAMERA_FIELD(0x95C) = CAMERA_RADIUS;
            CAMERA_FIELD(0x958) = 0.0f;
            CAMERA_FIELD(0x960) = CAMERA_HEIGHT;
        } else {
            func_150495B0(&CAMERA_FIELD(0x95C), CAMERA_RADIUS, &CAMERA_FIELD(0x954), 4.0f, 6.0f, camera->unk7B4);
            func_150495B0(&CAMERA_FIELD(0x960), CAMERA_HEIGHT, &CAMERA_FIELD(0x958), 4.0f, 6.0f, camera->unk7B4);
        }
        probe.type = 0x2D;
        probe.camera = camera;
        probe.x = camera->unk2F8;
        probe.y = (camera->unk5F0 & 0x800) ? camera->unk2FC + camera->unk18C : camera->unk2FC;
        probe.z = camera->unk300;
        probe.region = *(s32 *)((u8 *)camera + 0x644);
        probe.baseY = probe.y - camera->unk354;
        probe.height = camera->unk354;
        probe.verticalSpeed = 0.0f;
        probe.heading = camera->unk37C;
        if ((camera->unk84 & 0x80000000) || D_800BE9F0 == 0x37) D_80089120[2] = 0;
        if (camera->unk84 & 0x10000) D_80089120[1] = 0;
        D_800CBDD2 = 1;
        savedMode = D_800CBDD3;
        D_800CBDD3 = CAMERA_TRACKED ? 1 : 0;
        saved4 = D_800CBDD4;
        D_800CBDD4 = (camera->unk23C || (camera->unk2C == 0x100 && !fixed)) ? 1 : 0;
        hit = func_15044380(camera->unk304, camera->unk308, camera->unk30C,
                            (struct ContextActor71820 *)&probe, 0, 0);
        D_800CBDD4 = saved4;
        D_800CBDD2 = 0;
        D_800CBDD3 = savedMode;
        D_80089120[2] = saved2;
        D_80089120[1] = saved1;
        if (hit) {
            camera->unk3E8 = 0;
            camera->unk26C = D_800A3688;
        } else {
            camera->unk3E8 = 1;
            camera->unk26C += (1.0f - camera->unk26C) * D_800A368C;
        }
        camera->unk2F8 = probe.x;
        if (camera->unk2C != 0x100) {
            if (camera->unk5F0 & 0x800) camera->unk2FC = probe.y - camera->unk18C;
            else camera->unk2FC = probe.y;
        }
        {
            f32 floor;
            camera->unk300 = probe.z;
            if (D_800BE9F0 != 0x1B && hit && camera->unk2C != 0x100) {
                func_1510E8BC(0, 0, (s32)&floor, 0, 0, 0, camera->unk2F8, camera->unk2FC, camera->unk300,
                              camera->unk308, 0, 0, D_800A3690, camera->unk2FC, 1);
                if (camera->unk2FC < floor + 40.0f) camera->unk2FC = floor + 40.0f;
            }
        }
    } else {
        camera->unk3E8 = 1;
    }
    func_151236D0(camera);
}
#undef CAMERA_TRACKED
#undef CAMERA_HEIGHT
#undef CAMERA_RADIUS
#undef CAMERA_FIELD


/* Start a near-target angle blend, then advance the current blend. */
void func_1512C068(struct108 *actor) {
    f32 direction;
    f32 x;
    f32 z;
    f32 distance;

    if (actor->unk390 < 180.0f) {
        direction = 2.0f;
    } else {
        direction = -2.0f;
    }
    if (actor->unk2C != 0x80 && actor->unk2C != 0x40) {
        x = actor->unk2F8 - actor->unk2BC;
        z = actor->unk300 - actor->unk2C4;
        distance = sqrtf(x * x + z * z);
        *(f32 *)actor->pad370 = distance;
        if (distance < 42.0f) {
            actor->unk384 = actor->unk37C - 45.0f * direction;
            actor->unk5CC = 0.0f;
            func_15123A54(actor);
            actor->unk240 |= 2;
        }
    }
    func_1512C150(actor);
}

extern f32 D_800A3694, D_800A3698;
f32 func_15048A70(f32 current, f32 target);

/* Advance the angle blend, then mark completion or apply one wrapped delta. */
void func_1512C150(struct108 *actor) {
    f32 delta;

    actor->unk5CC += D_800A3694;
    actor->unk5CC = actor->unk5CC > 1.0f ? 1.0f : actor->unk5CC;
    if (actor->unk5CC == 1.0f) {
        actor->unk384 = D_800A3698;
        actor->unk240 &= ~2;
    } else {
        delta = func_15048A70(actor->unk384, actor->unk37C);
        actor->unk384 += delta * actor->unk5CC;
    }
}

void func_1512C200(s32 arg0) {
}

typedef struct {
    u8 pad0[0x2A4];
    struct17 focus;
    u8 pad2B0[0x48];
    struct17 position;
    u8 pad304[0x78];
    f32 heading;
    u8 pad380[0x5B0];
    f32 adjustedHeading;
    u8 pad934[4];
    f32 radius;
    struct17 pivot;
    u8 active;
} CameraRadius157840;

extern f32 D_800895B0;
void func_150491EC(struct17 *, struct17 *, struct17 *);
f32 func_15048FC8(struct17 *);
void func_15048758(f32 *);
void func_15049148(struct17 *, f32, struct17 *);
void func_15048F90(struct17 *, struct17 *, struct17 *);

#define CAMERA_SQUARE(v) ((v) * (v))

/* Push the camera out to the requested radius in the horizontal plane. */
void func_1512C20C(CameraRadius157840 *camera) {
    f32 distance;
    struct17 pos, direction, focusDirection;
    f32 delta;
    struct17 focus;

    if (camera->active) {
        f32 yaw;

        distance = sqrtf(CAMERA_SQUARE(camera->position.unk0 - camera->pivot.unk0) +
                         CAMERA_SQUARE(camera->position.unk8 - camera->pivot.unk8));
        pos = camera->position;
        if (distance < camera->radius) {
            f32 target;

            focus = camera->focus;
            focus.unk4 = 0.0f;
            pos.unk4 = 0.0f;
            camera->pivot.unk4 = 0.0f;
            func_150491EC(&camera->pivot, &pos, &direction);
            yaw = func_15048FC8(&direction) - 180.0f;
            func_15048758(&yaw);
            /* Retail also normalizes the original focus-to-camera vector. */
            func_150491EC(&focus, &pos, &focusDirection);
            func_15049148(&direction, camera->radius, &direction);
            pos.unk0 = camera->pivot.unk0 + direction.unk0;
            pos.unk4 = 0.0f;
            pos.unk8 = camera->pivot.unk8 + direction.unk8;
            distance = sqrtf(CAMERA_SQUARE(focus.unk0 - pos.unk0) +
                         CAMERA_SQUARE(focus.unk8 - pos.unk8));
            func_15048F90(&pos, &focus, &direction);
            target = func_15048FC8(&direction);
            func_15048758(&target);
            camera->adjustedHeading = target;
            delta = func_15048A70(yaw, target);
            /* Nudge the horizontal position away from a near-aligned view. */
            if (fabsf(delta) < 35.0f) {
                if (delta <= 0.0f) delta = 5.0f;
                else delta = -5.0f;
                func_1508EF80(&pos.unk0, &camera->pivot.unk0, delta, &pos.unk0);
            }
            D_800895B0 = distance;
            pos.unk4 = camera->position.unk4;
            camera->position = pos;
            camera->active = 0;
            return;
        } else {
            D_800895B0 = 0.0f;
            camera->adjustedHeading = camera->heading;
            camera->active = 0;
            return;
        }
    } else {
        D_800895B0 = 0.0f;
        camera->adjustedHeading = 0.0f;
        camera->active = 0;
    }
}

#undef CAMERA_SQUARE

s32 func_1512C47C(s32 arg0) {
    return 1;
}
