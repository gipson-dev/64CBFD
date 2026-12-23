#include <ultra64.h>

extern f32 D_800A8708;
f32 func_150ADA68(void);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15137610(u8 *, f32 *, f32 *, f32 *, s32, s32);


void *func_151AF270(u8 *, u8, s32);
#include "structs.h"
s32 func_15136C3C(void *, s32, s32, s32, s32, s32, s32, s32);
void func_15145A50(struct127 *);
void func_1507CD64(struct127 *, s32);


extern s8 D_8008FD90;
extern s32 D_800E9D00;
extern u8 D_800BE616;
extern u8 D_800A8210[];
extern u8 D_800A822C[];
extern u8 D_800A8244[];

/* Actor hit and reaction dispatch. */

void func_15194FF4(struct127 *, struct127 *, u8);
s32 func_1518D1C0(void *, s16, s16, u8, u8, u8, void *);

typedef struct {
    f32 height; s16 vertices[9]; s16 pad16; u32 metadata;
    u8 flags, state; u16 pad1E; s32 value;
} Surface15194408;

extern f32 D_800CC2C0, D_800CC2C4, D_800CC2C8;
extern u32 D_80043B40[];
void func_150A11C4(struct127 *);
s32 func_150A1DA0(struct127 *, s32, s32);
void func_1504715C(void *, void *);
void func_151C329C(struct17 *, s32, s32);
void func_151DC484(struct17 *, void *, u8, u8, s32);
void func_151DC260(struct17 *, void *, u8, u8, s32);

/* Snapshot the hit point and surface before routing the actor's effect. */
void func_15193CA0(struct127 *actor, u8 alternate, u8 channel, s32 request) {
    struct17 point;
    Surface15194408 surface;
    u8 selector;

    func_1504715C(&surface, actor);
    point.unk0 = D_800CC2C0;
    point.unk4 = D_800CC2C4;
    point.unk8 = D_800CC2C8;

    /* Preserve the retail code range check and its timer-dependent write. */
    {
        u32 *cursor;
        u32 checksum;
        u32 *end;

        cursor = (u32 *)func_150A11C4;
        end = (u32 *)func_150A1DA0;
        checksum = 0;
        for (; (u32)cursor < (u32)end; cursor++) {
            checksum ^= *cursor;
        }
        if (checksum != 0xA3C35D52) {
            cursor = &D_80043B40[(osGetCount() & 0xFF) * 8];
            *cursor = osGetCount() & 0x3FFFF7;
        }
    }

    /* Retail repeats the first comparisons for IDs 6, 5 and 37. */
    if (actor->id == 6 || actor->id == 6 || actor->id == 9 || actor->id == 12 || actor->id == 15 || actor->id == 16 ||
        actor->id == 18 || actor->id == 23 || actor->id == 27 || actor->id == 30 || actor->id == 40 || actor->id == 41 ||
        actor->id == 42 || actor->id == 43 || actor->id == 44 || actor->id == 45 || actor->id == 46 || actor->id == 48 ||
        actor->id == 52 || actor->id == 56 || actor->id == 58 || actor->id == 65 || actor->id == 66 || actor->id == 75 ||
        actor->id == 70 || actor->id == 71 || actor->id == 73 || actor->id == 74 || actor->id == 76 || actor->id == 77 ||
        actor->id == 78 || actor->id == 79 || actor->id == 81 || actor->id == 82 || actor->id == 85 || actor->id == 86 ||
        actor->id == 93 || actor->id == 96 || actor->id == 97 || actor->id == 98 || actor->id == 99 || actor->id == 102 ||
        actor->id == 103 || actor->id == 111 || actor->id == 112 || actor->id == 115 || actor->id == 119 || actor->id == 123 ||
        actor->id == 125 || actor->id == 126 || actor->id == 127 || actor->id == 130 || actor->id == 131 || actor->id == 132 ||
        actor->id == 137 || actor->id == 140 || actor->id == 142 || actor->id == 143 || actor->id == 145 || actor->id == 148 ||
        actor->id == 158 || actor->id == 161 || actor->id == 166 || actor->id == 171 || actor->id == 172 || actor->id == 178 ||
        actor->id == 180 || actor->id == 183 || actor->id == 184 || actor->id == 185) {
        func_151C329C(&point, channel, request);
        return;
    } else if (actor->id == 5 || actor->id == 5 || actor->id == 7 || actor->id == 19 || actor->id == 32 || actor->id == 35 ||
        actor->id == 68 || actor->id == 90 || actor->id == 92 || actor->id == 94 || actor->id == 95 || actor->id == 109 ||
        actor->id == 116 || actor->id == 117 || actor->id == 120 || actor->id == 122 || actor->id == 138 || actor->id == 141 ||
        actor->id == 173 || actor->id == 174 || actor->id == 175 || actor->id == 177) {
        selector = 1;
    } else if (actor->id == 0 || actor->id == 1 || actor->id == 2 || actor->id == 3 || actor->id == 4 || actor->id == 150 ||
        actor->id == 8 || actor->id == 10 || actor->id == 17 || actor->id == 20 || actor->id == 22 || actor->id == 26 ||
        actor->id == 33 || actor->id == 34 || actor->id == 38 || actor->id == 39 || actor->id == 49 || actor->id == 54 ||
        actor->id == 59 || actor->id == 62 || actor->id == 80 || actor->id == 83 || actor->id == 84 || actor->id == 88 ||
        actor->id == 91 || actor->id == 100 || actor->id == 105 || actor->id == 113 || actor->id == 107 || actor->id == 114 ||
        actor->id == 118 || actor->id == 121 || actor->id == 128 || actor->id == 134 || actor->id == 135 || actor->id == 136 ||
        actor->id == 144 || actor->id == 151 || actor->id == 152 || actor->id == 154 || actor->id == 155 || actor->id == 156 ||
        actor->id == 157 || actor->id == 159 || actor->id == 160 || actor->id == 162 || actor->id == 164 || actor->id == 165 ||
        actor->id == 167 || actor->id == 176 || actor->id == 179 || actor->id == 181 || actor->id == 182) {
        selector = 0;
    } else if (actor->id == 37 || actor->id == 37 || actor->id == 146 || actor->id == 149) {
        selector = 2;
    } else if (actor->id == 63) {
        selector = 6;
    } else if (actor->id == 147) {
        selector = 5;
    } else {
        return;
    }

    if (alternate) {
        func_151DC484(&point, &surface, selector, channel, request);
    } else {
        func_151DC260(&point, &surface, selector, channel, request);
    }
}


void func_151942B0(arg0, arg1, arg2)
u8 arg0;
s32 arg1;
u8 arg2;
{
    func_15193CA0((struct127 *)arg1, 0, 0xFF, 1);
}

void func_151942E8(arg0, arg1, arg2)
u8 arg0;
s32 arg1;
u8 arg2;
{
    func_15193CA0((struct127 *)arg1, 1, 0xFF, 1);
}

void func_15194320(s32 arg0, u8 *arg1, s32 arg2) {
    switch (arg1[4]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_1518D1C0(arg1, 0xA, 0, 1, 0xFF, 1, D_800A8210);
        break;
    }
}

void func_15194394(s32 arg0, u8 *arg1, s32 arg2) {
    switch (arg1[4]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_1518D1C0(arg1, 0xC, 0, 1, 0xFF, 1, D_800A822C);
        break;
    }
}

typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } Angles15194408;
typedef struct {
    f32 position[3], timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3]; f32 opaqueChance; s16 firstValue, secondValue; s32 requestValue;
} Trail15194408;
extern f32 D_800A8294, D_800A8298, D_800A829C;
void *func_151AE7B0(u8 *, f32, s16, u8, s32);
void func_15153F18(void *, void *, s32, s32, s32);

/* Submit the surface-aligned angular effect for actor kinds zero through four. */
void func_15194408(u8 *unused, u8 *actor) {
    Trail15194408 trail;
    Angles15194408 angles;
    Surface15194408 surface;

    switch (actor[4]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_151AE7B0(actor, 0.6f, 90, 255, 1);
        func_1504715C(&surface, actor);
        trail.position[0] = *(f32 *)(actor + 0x14);
        trail.position[1] = *(f32 *)(actor + 0x18) + 50.0f;
        trail.position[2] = *(f32 *)(actor + 0x1C);
        trail.countBase = 12;
        trail.countRange = 5;
        angles.firstAngleBase = 0;
        angles.firstAngleRange = 255;
        angles.secondAngleBase = -63;
        angles.secondAngleRange = 35;
        trail.timeBase = 6.0f;
        trail.timeRange = 3.0f;
        trail.scaleBase = D_800A8294;
        trail.scaleRange = D_800A8298;
        trail.radiusBase = 13.0f;
        trail.radiusRange = 8.0f;
        trail.requestSelectorBase = 3;
        trail.requestSelectorRange = 2;
        trail.durationBase = 30;
        trail.durationRange = 30;
        trail.modeBase = 100;
        trail.modeRange = 100;
        trail.opaqueChance = D_800A829C;
        trail.firstValue = 16;
        trail.secondValue = 15;
        trail.requestValue = 0;
        trail.selector = 0;
        func_15153F18(&angles, &trail, (s32)&surface, 255, 1);
        break;
    }
}

void func_15194588(u8 *arg0, u8 *arg1, s32 arg2) {
    func_150C7020(arg0, 0x1F4, 0xFF, 1);
    func_15194408(arg0, arg1);
}

typedef struct { f32 x,y,z; } TrailPoint151945CC;
typedef struct {
    TrailPoint151945CC position;
    f32 timeBase,timeRange,scaleBase,scaleRange,radiusBase,radiusRange;
    s16 countBase,countRange,requestSelectorBase,requestSelectorRange;
    s16 durationBase,durationRange,modeBase,modeRange;
    u8 selector,private35[3];f32 opaqueChance;s16 firstValue,secondValue;s32 requestValue;
} Trail151945CC;
extern f64 D_800A82A0;
extern f32 D_800A82A8,D_800A82AC,D_800A82B0,D_800A82B4,D_800A82B8;
extern u8 D_800A3FE6[];
s32 func_15134070(u8 *);
void *func_151B4CD0(u8 *,u8,s32);

/* Emit a classified trail from the captured source heading and actor position. */
void func_151945CC(u8 *source,u8 *actor,u8 *unusedContext) {
    TrailPoint151945CC position;
    s16 heading;
    Trail151945CC trail;
    Angles15194408 angles;
    Surface15194408 surface;
    s32 category;

    heading = (*(u16 *)(source + 0x7A) >> 8) - 64;
    position.x = *(f32 *)(actor + 0x14);
    position.y = *(f32 *)(actor + 0x18) + D_800A82A0;
    position.z = *(f32 *)(actor + 0x1C);
    func_1504715C(&surface,actor);
    category = func_15134070(actor);
    if (category != 99) {
        category = D_800A3FE6[category * 16];
        if (category != 2) {
            trail.position = position;
            trail.countBase = 15;
            trail.countRange = 12;
            trail.timeBase = D_800A82A8;
            trail.timeRange = D_800A82AC;
            trail.scaleBase = D_800A82B0;
            trail.scaleRange = 0.0f;
            trail.radiusBase = D_800A82B4;
            trail.radiusRange = D_800A82B8;
            angles.firstAngleBase = heading - 64;
            angles.firstAngleRange = 128;
            angles.secondAngleBase = -160;
            angles.secondAngleRange = 32;
            trail.requestSelectorBase = 3;
            trail.requestSelectorRange = 1;
            trail.durationBase = 31;
            trail.durationRange = 19;
            trail.modeBase = 155;
            trail.modeRange = 100;
            trail.firstValue = 16;
            trail.secondValue = 15;
            trail.requestValue = 0;
            trail.opaqueChance = 0.5f;
            if (category == 1) trail.selector = 1;
            else trail.selector = 0;
            func_15153F18(&angles,&trail,(s32)&surface,255,1);
            func_151B4CD0(actor,255,1);
        }
    }
}

void func_15194794(u8 *arg0, u8 *arg1, s32 arg2) {
    func_151B01B8(arg0, arg1);
    func_151B09BC(arg0, arg1, 0x3E8, 0xFF, 0);

    switch (arg1[4]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_151AF270(arg1, 0xFF, 1);
        break;
    }
}

typedef struct {
    u8 flags, private1;
    s16 duration;
    u8 level, playerMask;
    s8 callback;
} PlayerEffect15194810;
extern f32 D_800A82E4, D_800A82E8, D_800A82EC;

/* Capture an actor trail, then register a timed player effect. */
void func_15194810(u8 *unusedSource, u8 *actor, u8 *unusedContext) {
    TrailPoint151945CC position;
    Trail151945CC trail;
    Angles15194408 angles;
    Surface15194408 surface;
    PlayerEffect15194810 effect;

    switch (actor[4]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x53:
        position.x = *(f32 *)(actor + 0x14);
        position.y = *(f32 *)(actor + 0x18) + 95.0f;
        position.z = *(f32 *)(actor + 0x1C);
        func_1504715C(&surface, actor);
        trail.position = position;
        trail.countBase = 15;
        trail.countRange = 10;
        trail.timeBase = 10.0f;
        trail.timeRange = 5.0f;
        trail.scaleBase = D_800A82E4;
        trail.scaleRange = D_800A82E8;
        trail.radiusBase = 5.0f;
        trail.radiusRange = D_800A82EC;
        angles.firstAngleBase = 0;
        angles.firstAngleRange = 255;
        angles.secondAngleBase = -63;
        angles.secondAngleRange = 57;
        trail.requestSelectorBase = 3;
        trail.requestSelectorRange = 2;
        trail.durationBase = 70;
        trail.durationRange = 22;
        trail.modeBase = 155;
        trail.modeRange = 100;
        trail.firstValue = 16;
        trail.secondValue = 15;
        trail.requestValue = 0;
        trail.selector = 0;
        trail.opaqueChance = 0.5f;
        func_15153F18(&angles, &trail, (s32)&surface, 255, 1);
        effect.flags = 1;
        effect.duration = (func_150ADA20() % 0xBU) + 0x14;
        effect.level = 8;
        effect.callback = -1;
        effect.playerMask = 1;
        func_151D8868(&effect, 0, 255, 0);
        break;
    }
}

void func_151949E0(s32 arg0, s32 arg1, s32 arg2) {
}

void func_151949F4(arg0, arg1)
s32 arg0;
u8 *arg1;
{
    if ((D_8008FD90 == 1) && (arg1[0x127] == 0) && ((D_800E9D00 & 8) != 0) &&
        (*(u16 *)(*(s32 *)(arg1 + 0x31C) + 0x1A0) == 0)) {
        func_15104170(arg0, arg1);
        *(u16 *)(*(s32 *)(arg1 + 0x31C) + 0x1A0) = 0x4B0;
    }
}

void func_15194A68(s32 arg0, u8 *arg1, s32 arg2) {
    func_1507DE4C(arg1);
    func_15138BC0(arg1, 0xFF, 1);
    func_151949F4(0, arg0, arg1);
}

void func_15194AB4(u8 *arg0) {
    u8 state = arg0[4];
    s32 temp;

    *(s32 *)(arg0 + 0x9C) |= 0xFFFE;
    temp = -1;
    switch (state) {
        case 0x75:
            temp = 0x73;
            break;
        case 0x80:
            temp = 0x72;
            break;
    }
    if (temp != -1) {
        func_15083568(arg0, temp, 0x3F800000, 0);
    }
}

void func_15138120(struct102 *, s32, u8);

void func_15194B1C(u8 *arg0) {
    s32 temp_v0 = func_15134070(arg0);

    if (temp_v0 != 0x63) {
        func_15138120((struct102 *)arg0, temp_v0, 0);
    }
    func_15136C3C(arg0, 1, 1, 1, 1, 1, 0xFF, 1);
    func_15194AB4(arg0);
}

void func_15194B94(s32 arg0, u8 *arg1, s32 arg2) {
    if (arg1[4] == 0x53) {
        func_151942B0(arg0, arg1, arg2);
    } else {
        func_15194B1C(arg1);
        func_151949F4(1, arg0, arg1);
    }
}

extern struct127 D_800CC2D0[];
void func_15063B64(struct127 *);

/* Dispatch the actor reaction and detach the linked actor for types 22 and 124. */
void func_15194BF0(void *context, struct127 *actor, u8 *state) {
    struct127 *linked;
    s32 index;

    switch (actor->id) {
        case 22:
            func_15136C3C(actor, 1, 1, 1, 1, 0, 255, 1);
            func_15145A50(actor);
            /* fall through */
        case 124:
            if (actor->unk65 != 0) {
                index = actor->unk65 - 1;
                linked = &D_800CC2D0[index];
                linked->unk232 = 10;
                linked->unk218 = NULL;
                actor->unk65 = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 20:
        case 59:
        case 88:
        case 90:
        case 91:
        case 95:
        case 116:
        case 117:
        case 122:
        case 128:
        case 135:
        case 136:
        case 144:
        case 150:
        case 152:
        case 156:
        case 157:
        case 159:
        case 160:
        case 176:
        case 177:
        case 178:
        case 180:
            func_15136C3C(actor, 1, 1, 1, 1, 0, 255, 1);
            func_15145A50(actor);
            func_1507CD64(actor, 6);
            if (actor->unk31C != NULL && actor->unk31C->unk19B != 0) {
                func_15063B64(actor);
            }
            break;
    }
}

void func_15194D80(s32 arg0, s32 arg1, s32 arg2) {
    func_15194FF4((struct127 *)arg0, (struct127 *)arg1, 0);
}

void func_15194DA4(s32 arg0, s32 arg1, s32 arg2) {
    func_15194FF4((struct127 *)arg0, (struct127 *)arg1, 1);
}

void func_15194DC8(s32 arg0, u8 *arg1, s32 arg2) {
    f32 sp2C[9];

    if (D_800BE616 != 0) {
        func_15194DA4(arg0, arg1, arg2);
    } else {
        func_1518D1C0(arg1, 0xB, 0, 1, 0xFF, 1, D_800A8244);
    }
    func_1504715C(sp2C, arg1);
    func_1514B364(arg1 + 0x14, sp2C, 0xFF, 1);
}

void func_15194E54(s32 arg0, u8 *arg1, s32 arg2) {
    u8 state = arg1[4];

    if ((state == 0x3E) || (state == 0xA6)) {
        func_150B06B0(arg1, arg0, 0xFF, 1);
    }
}

void func_15182670(u8, u8, u8, u8, s16, u8, u8, s32);
void func_15194BF0(void *, struct127 *, u8 *);

/* Consume both random draws before applying the camera flash. */
void func_15194EA8(void *context, struct127 *actor, u8 *unused) {
    u8 state = 0;

    if (actor->camera != NULL) {
        s32 duration;
        volatile s32 first = func_150ADA20();
        duration = func_150ADA20() % 11U + 35;
        func_15182670(255, 255, 255, 255, duration,
                      actor->camera->unk23D, 255, 1);
    }
    func_15194BF0(context, actor, &state);
}

typedef struct HeightActor71820 HeightActor71820;
void func_151C0098(struct17 *, HeightActor71820 *, u8, u8, s32);

/* Emit the effect 50 units above the actor before switching to state 6. */
void func_15194F48(void *context, struct127 *actor, u8 *unused) {
    struct17 point;

    point.unk0 = actor->x_position;
    point.unk4 = actor->y_position + 50.0f;
    point.unk8 = actor->z_position;
    func_151C0098(&point, (HeightActor71820 *)actor, 1, 255, 1);
    func_15136C3C(actor, 0, 0, 1, 0, 0, 255, 1);
    func_15145A50(actor);
    func_1507CD64(actor, 6);
}

void func_15190518(u8 *);
void *func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    s32 value;
    s32 count;
    struct127 *source;
} PresetPayload1C1150;

/* Notify the target before selecting its preset and optional source payload. */
void func_15194FF4(struct127 *source, struct127 *target, u8 attach) {
    u8 *created;
    PresetPayload1C1150 payload;

    func_15190518((u8 *)target);
    switch (target->id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 20:
        case 22:
        case 59:
        case 80:
        case 83:
        case 88:
        case 90:
        case 95:
        case 112:
        case 116:
        case 117:
        case 122:
        case 128:
        case 135:
        case 136:
        case 144:
        case 150:
        case 152:
        case 153:
        case 156:
        case 157:
        case 159:
        case 160:
        case 176:
        case 177:
        case 178:
        case 180:
            if (D_800BE616 != 0) {
                payload.value = 125;
                payload.count = 5;
                if (source->id == 255 && source->unk124 != 0) {
                    payload.source = &D_800CC2D0[source->unk124 - 1];
                } else {
                    payload.source = source;
                }
                created = func_1518F51C(target, 0, 250, attach ? 0 : -1,
                                        attach ? 0 : -1, 8, attach ? 1 : 0,
                                        attach ? sizeof(payload) : 0, 255, 1);
                if (created != NULL && attach) {
                    memcpy(created + 0x90, &payload, sizeof(payload));
                    if (target->unk31C != NULL) {
                        ((u8 *)target->unk31C)[0x1AC] = 1;
                    }
                }
            } else {
                func_1518F51C(target, 0, 300, -1, -1, 8, 0, 0, 255, 1);
            }
            break;
    }
}

u8 *func_1505ED34(void);
extern f32 D_800A8704;

/* Initialize an actor and a paired actor with randomized motion. */
void func_151951E0(u8 *actor) {
    u8 *paired;
    u32 link;

    actor[0x1CA] = 0;
    func_1507CD64((struct127 *)actor, 5);
    func_15194AB4(actor);
    *(s32 *)(actor + 0) = 40;
    *(f32 *)(actor + 0x3C) = -3.0f;
    *(f32 *)(actor + 0xBC) = -10.0f - (func_150ADA20() % 5U);
    *(f32 *)(actor + 0x148) = (func_150ADA20() % 10U) - 5.0f;
    *(f32 *)(actor + 0x20) = 0.0f;
    *(f32 *)(actor + 0x24) = 0.0f;
    paired = func_1505ED34();
    *(s32 *)(paired + 0) = 40;
    paired[0x125] = 255;
    paired[0x104] = 255;
    paired[4] = actor[4];
    *(f32 *)(paired + 0x14) = *(f32 *)(actor + 0x14);
    *(f32 *)(paired + 0x18) = *(f32 *)(actor + 0x18);
    *(f32 *)(paired + 0x1C) = *(f32 *)(actor + 0x1C);
    *(f32 *)(paired + 0x40) = *(f32 *)(actor + 0x40);
    *(u16 *)(paired + 0x76) = *(u16 *)(actor + 0x76);
    *(u16 *)(paired + 0x7A) = *(u16 *)(actor + 0x7A);
    *(f32 *)(paired + 0xB8) = *(f32 *)(actor + 0xB8);
    *(f32 *)(paired + 0x14C) = *(f32 *)(actor + 0x14C);
    *(f32 *)(paired + 0x150) = *(f32 *)(actor + 0x150);
    *(f32 *)(paired + 0x3C) = 10.0f;
    *(f32 *)(paired + 0xBC) = (func_150ADA20() % 5U) + 10.0f;
    *(f32 *)(paired + 0x148) = (func_150ADA20() % 10U) - 5.0f;
    paired[0x68] = actor[0x68];
    paired[0x69] = actor[0x69];
    paired[0x6A] = actor[0x6A];
    paired[0x6B] = actor[0x6B];
    paired[0x6C] = actor[0x6C];
    paired[0x6D] = actor[0x6D];
    *(u16 *)(paired + 0x76) = (u32)(((func_150ADA20() % 0x2AAAU) - D_800A8704) + (u32)*(u16 *)(paired + 0x76));
    *(f32 *)(paired + 0x40) = (*(u16 *)(actor + 0x76) + 0x4000) * 0.0054931640625f;
    link = *(u32 *)(actor + 0xF8);
    *(u32 *)(paired + 0x9C) |= 0x0FFF0000;
    *(u32 *)(paired + 0xF8) = link;
    func_150838EC(paired, *(u16 *)(actor + 0x84), 0, *(s32 *)(actor + 0x4C));
    func_150D10E4(actor, 0);
    func_150D10E4(paired, 1);
}

/* Submit a direction-aligned pair of positions around an actor. */
void func_15195528(u8 *source, u8 *actor, s32 unused) {
    f32 angle;
    f32 start[3];
    f32 end[3];
    f32 direction[3];
    f32 x, z;
    if (source != NULL) angle = *(f32 *)(source + 0x40) - 90.0f;
    else if (actor != NULL) angle = *(f32 *)(actor + 0x40) - 90.0f;
    else angle = func_150ADA68() * 360.0f;
    func_1514373C(angle * D_800A8708, 1.0f, &direction[0], &direction[2]);
    direction[1] = 0.0f;
    x = direction[0] * 20.0f;
    start[0] = *(f32 *)(actor + 0x14) + x;
    start[1] = *(f32 *)(actor + 0x18) + 50.0f;
    z = direction[2] * 20.0f;
    start[2] = *(f32 *)(actor + 0x1C) + z;
    end[0] = *(f32 *)(actor + 0x14) - x;
    end[1] = *(f32 *)(actor + 0x18) + 50.0f;
    end[2] = *(f32 *)(actor + 0x1C) - z;
    func_15137610(actor, start, end, direction, 255, 1);
}

void func_15195650(u8 *arg0, s32 arg1, s32 arg2) {
    func_151B01B8(arg0, arg1);
    func_151B09BC(arg0, arg1, 0x3E8, 0xFF, 0);
}

/* Dispatch zero-health actor updates, then clear the type-0x47 actor. */
void func_15195698(struct127 *other, struct127 *actor, u8 *arg2) {
    if ((actor->health == 0) && (actor->unk127 != 0xFF)) {
        func_15136C3C(actor, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(actor);
        func_1507CD64(actor, 6);
    }
    if (other->id == 0x47) {
        other->health = 0;
    }
}

void func_15195738(s32 arg0, s32 arg1, s32 arg2) {
    s8 sp18[7];

    sp18[0] = 1;
    *(s16 *)&sp18[2] = (func_150ADA20() % 0xBU) + 0x14;
    sp18[4] = 8;
    sp18[6] = -1;
    sp18[5] = 1;
    func_151D8868(sp18, 0, 0xFF, 0);
}
