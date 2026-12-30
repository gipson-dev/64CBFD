#include <ultra64.h>

typedef struct {
    f32 rotation[3];
    u8 pad0C[4];
    s16 offset[3];
    u16 count;
    u8 pad18[8];
    Vtx *buffer[2], *original;
    f32 scale[3];
    u8 pad38[0x37], flags;
} VertexObject15177A94;

typedef struct {
    u8 id, flags, inPlace, pad03;
    struct { f32 inverse, amplitude; u16 range; s16 origin[3]; u16 phase; s8 speed, frequency; } parameters;
    u8 extra[8];
    f32 *weights;
    u8 *phases, *angles;
} VertexJob15177A94;

extern VertexJob15177A94 *D_800DD410[];
extern u8 D_800DD418, D_800BE9C0;
extern VertexObject15177A94 *func_151149AC(s32);
extern void func_150A7360(Vtx *, s32, void *, void *, u32, u32, Vtx *);
extern void func_150A71C8(Vtx *, s32, void *, void *, u32, Vtx *);
extern void func_150A6FA0(Vtx *, s32, void *, u32, u32, Vtx *);
extern void func_150A70C0(Vtx *, s32, void *, u32, Vtx *);
extern void func_150A751C(Vtx *, s32, void *, u32, u32, u32, Vtx *);
extern void func_1511490C(f32 (*)[4], VertexObject15177A94 *);
extern void func_150A7960(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);

extern s32 allocate_memory(s32, s32, s32, s32);
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);
f32 func_150484A0(f32, f32);

/* Prepare phase, attenuation and direction data for the model's deformation jobs. */
void func_15177410(u8 flags, u8 id, s16 x, s16 y, s16 z, f32 angle, u16 range,
                   f32 amplitude, s8 speed, s8 frequency, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1) {
    VertexJob15177A94 *job;
    VertexObject15177A94 *object;
    s32 i;
    u8 *modelId = &id;
    VertexJob15177A94 *prev;
    f32 dx, dy, dz;
    f32 origin[3];
    f32 length;
    s32 distance, phase;
    f32 radians;
    f32 cosine, sine;
    f32 scaled;
    u8 direction;
    u8 inPlace;

    job = (VertexJob15177A94 *)allocate_memory(sizeof(VertexJob15177A94), 1, 0, 0);
    if (!job) return;
    D_800DD410[D_800DD418++] = job;
    object = func_151149AC(id);
    job->id = *modelId;
    job->flags = flags;

    /* A later job on the same model consumes the previous job output. */
    inPlace = 0;
    for (i = 0; i < D_800DD418 - 1; i++) {
        prev = D_800DD410[i];
        if (prev->id == id) {
            inPlace = 1;
            break;
        }
    }
    job->inPlace = inPlace;

    origin[0] = x - object->offset[0];
    origin[1] = y - object->offset[1];
    origin[2] = z - object->offset[2];
    job->parameters.origin[0] = origin[0];
    job->parameters.origin[1] = origin[1];
    job->parameters.origin[2] = origin[2];
    job->parameters.range = range;
    job->parameters.amplitude = amplitude;
    job->parameters.phase = 0;
    job->parameters.speed = speed;
    job->parameters.frequency = frequency;

    if (range) {
        scaled = range * 0.01f;
        job->parameters.inverse = 1.0f / (scaled * scaled);
    } else {
        job->parameters.inverse = 0.0f;
    }
    if ((flags & 3) == 1) {
        job->extra[0] = r0;
        job->extra[1] = g0;
        job->extra[2] = b0;
        job->extra[3] = r1;
        job->extra[4] = g1;
        job->extra[5] = b1;
    }

    job->phases = (u8 *)allocate_memory(object->count, 1, 0, 0);
    if ((flags & 3) == 2) {
        job->angles = (u8 *)allocate_memory(object->count, 1, 0, 0);
    }
    if ((flags & 4) == 4) {
        job->weights = (f32 *)allocate_memory(object->count * sizeof(f32), 1, 0, 0);
    }

    if ((flags & 16) == 16) {
        radians = -angle * 0.017453292f;
        sine = sinf(radians);
        cosine = cosf(radians);
        direction = (u8)(angle * 0.7111111f);
    }

    /* Radial direction uses the squared components. Planar waves keep a signed phase. */
    for (i = 0; i < object->count; i++) {
        if ((flags & 16) == 0) {
            dx = object->original[i].v.ob[0] - origin[0];
            dy = object->original[i].v.ob[1] - origin[1];
            dz = object->original[i].v.ob[2] - origin[2];
            dx *= dx;
            dy *= dy;
            dz *= dz;
            length = dx + dy + dz;
            if (length != 0) length = sqrtf(length);
            phase = distance = (s32)(length * 0.01f);
        } else if ((flags & 16) == 16) {
            dx = object->original[i].v.ob[0] - origin[0];
            dz = object->original[i].v.ob[2] - origin[2];
            dz = -dx * sine + dz * cosine;
            distance = (s32)(dz * 0.01f);
            phase = distance;
            if (distance < 0) distance = -distance;
        }
        job->phases[i] = frequency * phase;
        if ((flags & 4) == 4) {
            distance -= range * 0.01f;
            if (distance >= 0) {
                job->weights[i] = 0.0f;
            } else {
                job->weights[i] = job->parameters.inverse * amplitude * (distance * distance);
            }
        }
        if ((flags & 3) == 2) {
            if ((flags & 16) == 16) {
                job->angles[i] = direction;
            } else {
                angle = func_150484A0(dx, dz);
                job->angles[i] = (u8)(angle * 40.743664f);
            }
        }
    }
}

/* Dispatch all deformation jobs before transforming the non-in-place results. */
void func_15177A94(void) {
    s32 i, j;
    VertexObject15177A94 *object;
    Vtx *source;
    f32 matrix[4][4];
    f32 x, y, z;
    VertexJob15177A94 *job;
    VertexJob15177A94 *transformJob;
    VertexJob15177A94 **cursor;

    if (0 < D_800DD418) {
        i = 0;
        cursor = D_800DD410;
        do {
            job = *cursor;
            object = func_151149AC(job->id);
            if (object->flags & 15) {
                source = job->inPlace == 0 ? object->original : object->buffer[D_800BE9C0];
                if ((job->flags & 3) == 1) {
                    if ((job->flags & 4) == 4) {
                        func_150A7360(object->buffer[D_800BE9C0], object->count, &job->parameters,
                                      job->extra, (u32)job->phases, (u32)job->weights, source);
                    } else {
                        func_150A71C8(object->buffer[D_800BE9C0], object->count, &job->parameters,
                                      job->extra, (u32)job->phases, source);
                    }
                } else if ((job->flags & 3) == 0) {
                    if ((job->flags & 4) == 4) {
                        func_150A6FA0(object->buffer[D_800BE9C0], object->count, &job->parameters,
                                      (u32)job->phases, (u32)job->weights, source);
                    } else {
                        func_150A70C0(object->buffer[D_800BE9C0], object->count, &job->parameters,
                                      (u32)job->phases, source);
                    }
                } else if ((job->flags & 3) == 2 && (job->flags & 4) == 4) {
                    func_150A751C(object->buffer[D_800BE9C0], object->count, &job->parameters,
                                  (u32)job->angles, (u32)job->phases, (u32)job->weights, source);
                }
            }
            cursor++; i++;
        } while (i < D_800DD418);
    }

    i = 0;
    if (0 < D_800DD418) {
        cursor = D_800DD410;
        do {
            transformJob = *cursor;
            if ((func_151149AC(transformJob->id)->flags & 15) && !transformJob->inPlace) {
                object = func_151149AC(transformJob->id);
                /* Only Y comes from the deformed buffer. */
                if (object->rotation[0] == 0.0f && object->rotation[1] == 0.0f &&
                    object->rotation[2] == 0.0f && object->scale[0] == 1.0f &&
                    object->scale[1] == 1.0f && object->scale[2] == 1.0f) {
                    for (j = 0; j < object->count; j++) {
                        object->buffer[D_800BE9C0][j].v.ob[0] = object->offset[0] + object->original[j].v.ob[0];
                        object->buffer[D_800BE9C0][j].v.ob[1] += object->offset[1];
                        object->buffer[D_800BE9C0][j].v.ob[2] = object->offset[2] + object->original[j].v.ob[2];
                    }
                } else {
                    func_1511490C(matrix, object);
                    for (j = 0; j < object->count; j++) {
                        func_150A7960(matrix, object->original[j].v.ob[0],
                                      object->buffer[D_800BE9C0][j].v.ob[1],
                                      object->original[j].v.ob[2], &x, &y, &z);
                        object->buffer[D_800BE9C0][j].v.ob[0] = (s32)x;
                        object->buffer[D_800BE9C0][j].v.ob[1] = (s32)y;
                        object->buffer[D_800BE9C0][j].v.ob[2] = (s32)z;
                    }
                }
            }
            cursor++; i++;
        } while (i < D_800DD418);
    }
}
