#include <ultra64.h>

typedef struct { s32 words[8]; } RenderRecord15147DA0;
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);

typedef struct { u32 words[3]; } ActorPosition15147EB8;
extern s32 (*D_8008A3E0[])(u8 *);
extern s32 (*D_8008A3F8[])(u8 *);
extern s32 (*D_8008A42C[])(u8 *);

typedef struct {
    f32 x, y, z, velocityY, reserved;
} MotionRecord15148AF4;
extern f32 D_800BE9A4;

typedef struct {
    u32 words[4];
    u16 phase, reserved;
} PhaseRecord15148DE0;

typedef struct {
    f32 x, y, z, velocityY;
    u16 phase, reserved;
} GrowthRecord151488C4;

typedef struct { f32 x, y, z; } RecordPosition15148BA4;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
extern s32 (*D_8008A430[])(u8 *, f32, f32, f32, f32, void *);
extern s32 (*D_8008A450[])(u8 *, f32, f32, f32, f32, void *);

typedef struct {
    f32 x, y, z;
    s16 duration, mode;
    s32 active;
    u8 reserved14, count, reserved16[2];
    s32 value;
} RibbonRequest15148F1C;
typedef struct {
    f32 gravity, velocityX, velocityY, velocityZ, threshold;
    u8 reserved14[4], flags, kind, channel, alpha, reserved1C[4];
} RibbonPayload15148F1C;
f32 func_151423D8(u8);

/* Non-matching placeholders for the text-only asm slice asm/175250.s. */

s32 func_151478F4(s32 arg0);

u8 *func_15147DA0(void *request, void *descriptor, s32 payloadBytes,
    s32 active, s32 first, s32 second, s32 third, s32 fourth, s32 fifth,
    s32 fadeFlag, s32 fadeAlpha, void *render, s32 extraBytes, u8 channel, s32 context) {
    u8 *created;
    u8 *payload;

    *(s32 *)((u8 *)request + 0x10) = 1;
    created = func_15147A80(request, (u32)payloadBytes + 0x48, 0x14, 1, 0, 1,
        fadeFlag, fadeAlpha, (void *)extraBytes, channel, context);
    if (created == NULL) {
        return NULL;
    }
    payload = *(u8 **)(created + 0x98);
    memcpy(payload, descriptor, 32);
    payload[0x20] = active;
    payload[0x21] = first;
    payload[0x22] = second;
    payload[0x23] = third;
    payload[0x24] = fourth;
    payload[0x25] = fifth;
    *(RenderRecord15147DA0 *)(payload + 0x28) = *(RenderRecord15147DA0 *)render;
    return created;
}

s32 func_15147EB8(u8 *actor) {
    u8 *payload = *(u8 **)(actor + 0x98);
    s8 failed = 0;
    s32 success;
    u8 (*records)[20];

    /* Callbacks can change later selectors in the original payload. */
    if (payload[0x20] != 0) {
        if (D_8008A3E0[payload[0x20]](actor) == 0) {
            failed = 1;
        }
    }
    if (payload[0x21] != 0 && !failed) {
        if (D_8008A3F8[payload[0x21]](actor) == 0) {
            failed = 1;
        }
    }
    if ((payload[0x18] & 0x40) && !failed) {
        if (*(s16 *)(actor + 0x1C) < *(s16 *)(payload + 0x1C)) {
            s32 product;
            product = (u32)*(s16 *)(payload + 0x1E) * (u32)*(s16 *)(actor + 0x1C);
            if (product < payload[0x1B]) {
                payload[0x1B] = product;
            }
        }
    }
    success = failed == 0;
    if (failed) {
        if (payload[0x22] != 0) {
            D_8008A42C[payload[0x22]](actor);
        }
    }
    /* Read the live record table after the failure callback. */
    records = *(u8 (**)[20])(actor + 0x94);
    if (*(s8 *)(actor + 0x2C) > 0) {
        *(ActorPosition15147EB8 *)(actor + 0x54) =
            *(ActorPosition15147EB8 *)records[*(s8 *)(actor + 0x2D)];
    } else {
        *(f32 *)(actor + 0x54) = 0.0f;
        *(f32 *)(actor + 0x58) = 0.0f;
        *(f32 *)(actor + 0x5C) = 0.0f;
    }
    return (s8)success;
}

extern u8 D_800BE9C0;
extern s32 D_800DD1B0;
extern u32 D_80091564[], D_800915A4[];
extern u32 D_800D2C9C, D_800A4AC8[][2];
f32 sqrtf(f32);
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
s32 func_1514306C(void *, s32, s32, u8);
Gfx *func_150950D4(Gfx *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

typedef struct {
    RecordPosition15148BA4 position;
    f32 velocityY;
    u16 phase, reserved;
} RibbonSample1514803C;

typedef struct {
    f32 width;
    u8 reserved04[20], flags, kind, channel, alpha, reserved1C[12];
    u32 mode, combine0, combine1, blend;
    u8 reserved38[3], state;
    u32 mode1, mode2;
    s8 primMode, envMode;
} RibbonStyle1514803C;

/* Each sample contributes a pair of vertices across the camera-facing strip. */
#define RIBBON_EDGE(point, slot) { \
    delta.x = newer.x - older.x; \
    delta.y = newer.y - older.y; \
    delta.z = newer.z - older.z; \
    sight.x = (point).x - eye[0]; \
    sight.y = (point).y - eye[1]; \
    sight.z = (point).z - eye[2]; \
    cross.x = delta.y * sight.z - sight.y * delta.z; \
    cross.y = delta.z * sight.x - sight.z * delta.x; \
    cross.z = delta.x * sight.y - sight.x * delta.y; \
    length = sqrtf(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z); \
    if (length == 0.0f) { \
        cross.z = cross.y = cross.x = 0.0f; \
    } else { \
        /* Reuse the tangent's last component for the width factor after the cross product. */ \
        delta.z = style->width / length; \
        cross.x *= delta.z; \
        cross.y *= delta.z; \
        cross.z *= delta.z; \
    } \
    cursor->v.ob[0] = (point).x + cross.x; \
    cursor->v.ob[1] = (point).y + cross.y; \
    cursor->v.ob[2] = (point).z + cross.z; \
    cursor->v.tc[1] = records[slot].phase + 0x4000; \
    cursor->v.tc[0] = 0x43C0; \
    cursor->v.cn[0] = 255; \
    cursor->v.cn[1] = 255; \
    cursor->v.cn[2] = 255; \
    cursor->v.cn[3] = 255; \
    cursor->v.flag = 0; \
    cursor++; \
    cursor->v.ob[0] = (point).x - cross.x; \
    cursor->v.ob[1] = (point).y - cross.y; \
    cursor->v.ob[2] = (point).z - cross.z; \
    cursor->v.tc[1] = records[slot].phase + 0x4000; \
    cursor->v.tc[0] = 0x4000; \
    cursor->v.cn[0] = 255; \
    cursor->v.cn[1] = 255; \
    cursor->v.cn[2] = 255; \
    cursor->v.cn[3] = 255; \
    cursor->v.flag = 0; \
    cursor++; \
}

/* Draw slot 1 uses the phase stored by the particle update as its texture offset. */
u8 *func_1514803C(u8 *actor, u8 *buffer, s16 view) {
    RibbonStyle1514803C *style = *(RibbonStyle1514803C **)(actor + 0x98);
    Vtx *cursor;
    u8 sync;
    RecordPosition15148BA4 older, newer;
    s32 index, next;
    f32 *eye;
    RibbonSample1514803C *records;
    RecordPosition15148BA4 delta, sight, cross;
    f32 length;
    s16 r, g, b, a, er, eg, eb, ea;
    s32 image;
    Gfx *commands = (Gfx *)buffer;

    if (*(s8 *)(actor + 0x2C) >= 2) {
        func_151D5D60(actor + 0x84, view, (actor[0x25] - 1) * 2 * sizeof(Vtx), &cursor, NULL);
        if (!cursor) return (u8 *)commands;
        if (cursor) {
            /* The allocator already selects the second half when the flag is clear. */
            if (D_800BE9C0) cursor += actor[0x25] * 2 - 2;
            sync = 1;
            eye = func_15144B34(view);
            records = *(RibbonSample1514803C **)(actor + 0x94);
            image = func_1514306C(NULL, style->kind, 0, 2);
            if (image != D_800DD1B0) {
                D_800915A4[0] = D_80091564[style->kind];
                commands = func_150950D4(commands, D_800915A4, 0, 0, 0, 0,
                    2, 256, 256, (style->flags & 0x80) ? 0x3E : 3);
                D_800DD1B0 = image;
            }
            func_151441A4(&r, &g, &b, &a, 0, 0, 0, 0, 0, 0, 0, style->alpha, style->channel, style->primMode);
            func_151442FC(&er, &eg, &eb, &ea, 0, 0, 0, 0, 0, 0, 0, style->alpha, style->channel, style->envMode);
            commands = func_15142B7C(commands, style->combine0, style->combine1);
            commands = func_15142C10(commands, er, eg, eb, ea, &sync);
            commands = func_15142CF0(commands, 0, 0, r, g, b, a, &sync);
            commands = func_1513F4E4(commands, style->state, &sync);
            commands = func_15142FBC(commands,
                style->mode | 0x80000 | D_800D2C9C | ALPHA_CVG_SEL | ZMODE_DEC | style->mode1 | style->mode2,
                D_800A4AC8[style->blend][0] | D_800A4AC8[style->blend][1], &sync);
            index = *(s8 *)(actor + 0x2E) - 1;
            if (index < 0) index = actor[0x25] - 1;
            next = index - 1;
            if (next < 0) next = actor[0x25] - 1;
            newer = records[index].position;
            older = records[next].position;
            RIBBON_EDGE(newer, index);
            do {
                RIBBON_EDGE(older, next);
                gSPVertex(commands++, cursor - 4, 4, 0);
                gSP1Triangle(commands++, 0, 1, 2, 0);
                gSP1Triangle(commands++, 1, 3, 2, 0);
                index = next;
                if (--next < 0) next = actor[0x25] - 1;
                newer = records[index].position;
                older = records[next].position;
            } while (index != *(s8 *)(actor + 0x2D));
        }
    }
    return (u8 *)commands;
}
#undef RIBBON_EDGE

s32 func_151488C4(u8 *actor) {
    s32 index;
    u8 *payload;
    GrowthRecord151488C4 *records;
    u16 phase;
    u16 step;
    s32 active;

    records = *(GrowthRecord151488C4 **)(actor + 0x94);
    payload = *(u8 **)(actor + 0x98);
    index = *(s8 *)(actor + 0x2D);
    while (index != *(s8 *)(actor + 0x2E)) {
        records[index].velocityY -= *(f32 *)(payload + 0x10) * D_800BE9A4;
        records[index].x += *(f32 *)(payload + 0x04) * D_800BE9A4;
        records[index].y += records[index].velocityY * D_800BE9A4;
        records[index].z += *(f32 *)(payload + 0x0C) * D_800BE9A4;
        if (++index == actor[0x25]) {
            index = 0;
        }
    }
    active = *(s8 *)(actor + 0x2C);
    if (active < actor[0x25] - 1) {
        phase = (payload[0x18] & 0x20) ? 0x1000 : 0;
        /* Retail leaves the stack step untouched when active is zero. */
        if (active != 0) {
            step = 0x1000 / active;
        }
        actor[0x2C] = active + 1;
        *(ActorPosition15147EB8 *)(records + *(s8 *)(actor + 0x2E)) = *(ActorPosition15147EB8 *)(actor + 0x10);
        records[*(s8 *)(actor + 0x2E)].velocityY = *(f32 *)(payload + 0x08);
        if (actor[0x25] == ++(*(s8 *)(actor + 0x2E))) {
            actor[0x2E] = 0;
        }
        index = *(s8 *)(actor + 0x2D);
        while (index != *(s8 *)(actor + 0x2E)) {
            records[index].phase = phase;
            if (payload[0x18] & 0x20) {
                phase -= step;
            } else {
                phase += step;
            }
            if (++index == actor[0x25]) {
                index = 0;
            }
        }
    } else {
        if (payload[0x18] & 0x17) {
            payload[0x20] = 3;
        } else {
            payload[0x20] = 2;
        }
    }
    return 1;
}

typedef MotionRecord15148AF4 RingRecords[];

s32 func_15148AF4(u8 *actor) {
    MotionRecord15148AF4 *records = *(MotionRecord15148AF4 **)(actor + 0x94);
    u8 *payload = *(u8 **)(actor + 0x98);
    s32 index = *(s8 *)(actor + 0x2E);
    MotionRecord15148AF4 *record;

    do {
        index--;
        if (index < 0) {
            index = actor[0x25] - 1;
        }
        record = &(*(RingRecords *)records)[index];
        record->velocityY -= *(f32 *)(payload + 0x10) * D_800BE9A4;
        record->x += *(f32 *)(payload + 0x04) * D_800BE9A4;
        record->y += record->velocityY * D_800BE9A4;
        record->z += *(f32 *)(payload + 0x0C) * D_800BE9A4;
    } while (index != *(s8 *)(actor + 0x2D));
    return 1;
}

s32 func_15148BA4(u8 *actor) {
    MotionRecord15148AF4 *records = *(MotionRecord15148AF4 **)(actor + 0x94);
    u8 *payload = *(u8 **)(actor + 0x98);
    s32 index = *(s8 *)(actor + 0x2E);
    RecordPosition15148BA4 previous;
    f32 position[3];
    s32 selector;

    /* Retail's snapshot gate is narrower than the later response gate. */
    if (payload[0x18] & 7) {
        previous = *(RecordPosition15148BA4 *)(&(*(RingRecords *)records)[*(s8 *)(actor + 0x2D)]);
    }
    do {
        index--;
        if (index < 0) {
            index = actor[0x25] - 1;
        }
        records[index].velocityY -= *(f32 *)(payload + 0x10) * D_800BE9A4;
        records[index].x += *(f32 *)(payload + 0x04) * D_800BE9A4;
        records[index].y += records[index].velocityY * D_800BE9A4;
        records[index].z += *(f32 *)(payload + 0x0C) * D_800BE9A4;
    } while (index != *(s8 *)(actor + 0x2D));
    if (payload[0x18] & 0x17) {
        if (records[*(s8 *)(actor + 0x2D)].y < previous.y) {
            position[0] = records[*(s8 *)(actor + 0x2D)].x;
            position[1] = previous.y;
            position[2] = records[*(s8 *)(actor + 0x2D)].z;
            if (func_15046C80(position, 0, records[*(s8 *)(actor + 0x2D)].y,
                    (HeightResult71820 *)(actor + 0x60))) {
                if (actor[0x7D] == 3) {
                    selector = payload[0x24];
                    if (selector != 0) {
                        if (D_8008A450[selector](actor, previous.x, previous.y,
                                previous.z, *(f32 *)(actor + 0x60), actor + 0x64) == 0) {
                            return 0;
                        }
                    }
                } else {
                    selector = payload[0x23];
                    if (selector != 0) {
                        if (D_8008A430[selector](actor, previous.x, previous.y,
                                previous.z, *(f32 *)(actor + 0x60), actor + 0x64) == 0) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_15148DE0(u8 *actor) {
    u8 *payload;
    PhaseRecord15148DE0 *records;
    s32 index;
    u16 step;
    u16 phase;

    if (*(s8 *)(actor + 0x2C) >= 3) {
        (*(s8 *)(actor + 0x2C))--;
        records = *(PhaseRecord15148DE0 **)(actor + 0x94);
        payload = *(u8 **)(actor + 0x98);
        index = *(s8 *)(actor + 0x2D);
        step = 0x1000 / *(s8 *)(actor + 0x2C);
        phase = (payload[0x18] & 0x20) ? 0x1000 : 0;
        (*(s8 *)(actor + 0x2E))--;
        if (*(s8 *)(actor + 0x2E) < 0) {
            actor[0x2E] = actor[0x25] - 1;
        }
        while (index != *(s8 *)(actor + 0x2E)) {
            records[index].phase = phase;
            if (payload[0x18] & 0x20) {
                phase -= step;
            } else {
                phase += step;
            }
            if (++index == actor[0x25]) {
                index = 0;
            }
        }
        return 1;
    }
    return 0;
}

s32 func_15148EF8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_v1 = *(u8 **) (arg0 + 0x98);

    temp_v1[0x20] = 4;
    return 1;
}

u8 *func_15148F1C(u8 kind, f32 x, f32 y, f32 z, s32 count,
    s32 yaw, s32 pitch, f32 speed, s16 duration, f32 gravity, f32 threshold, u8 channel) {
    RibbonRequest15148F1C request;
    RibbonPayload15148F1C payload;
    f32 pitchValue;
    f32 pitchQuarter;
    f32 yawValue;
    f32 yawQuarter;
    RenderRecord15147DA0 render;

    pitchValue = func_151423D8(pitch);
    pitchQuarter = func_151423D8((u8)((u32)pitch - 0x40));
    yawValue = func_151423D8(yaw);
    yawQuarter = func_151423D8((u8)((u32)yaw - 0x40));
    request.active = 1;
    request.mode = 1;
    payload.channel = 255;
    payload.flags = 8;
    payload.kind = kind;
    if (kind == 10) {
        payload.flags = 0x28;
    }
    request.x = x;
    request.y = y;
    request.z = z;
    payload.gravity = gravity;
    payload.threshold = threshold;
    payload.velocityX = (speed * pitchValue) * yawQuarter;
    payload.velocityY = -speed * pitchQuarter;
    payload.velocityZ = (speed * pitchValue) * yawValue;
    payload.alpha = 255;
    request.count = (u32)count + 3;
    request.duration = duration;
    render.words[0] = 0;
    render.words[1] = 1;
    render.words[2] = 0x160600;
    render.words[3] = 3;
    render.words[4] = 0x10;
    render.words[5] = 0x80;
    render.words[6] = 0x20;
    ((u8 *)&render)[0x1C] = 0;
    ((u8 *)&render)[0x1D] = 9;
    return func_15147DA0(&request, &payload, 0, 1, 0, 0, 0, 0, 0, 0, 0,
        &render, 0, channel, 1);
}

s32 func_151490C8(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C) * 8;

    if (temp_v1 >= 0x100) {
        temp_v1 = 0xFF;
    }
    *(temp_v0 + 0x1B) = temp_v1;
    if ((temp_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}

void func_15149104(s32 arg0) {
    func_151478F4(arg0);
}
