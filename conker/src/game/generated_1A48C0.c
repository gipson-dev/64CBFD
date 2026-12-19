#include <ultra64.h>

/* The first routine in asm/1A48C0.s remains a placeholder. */

s32 func_15177410() {
    return 0;
}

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
    u8 parameters[20], extra[8];
    u32 arg20, arg24, arg28;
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

/* Dispatch all deformation jobs before transforming the non-in-place results. */
void func_15177A94(void) {
    f32 matrix[4][4];
    f32 x, y, z;
    s32 i, j;
    /* Keep the job cursor on the stack across both passes. */
    VertexJob15177A94 **volatile cursor, *job;
    VertexObject15177A94 *object;
    Vtx *source;

    i = 0;
    if (0 < D_800DD418) {
        cursor = D_800DD410;
        do {
            job = *cursor;
            object = func_151149AC(job->id);
            if (object->flags & 15) {
                source = job->inPlace == 0 ? object->original : object->buffer[D_800BE9C0];
                if ((job->flags & 3) == 1) {
                    if ((job->flags & 4) == 4) {
                        func_150A7360(object->buffer[D_800BE9C0], object->count, job->parameters,
                                      job->extra, job->arg24, job->arg20, source);
                    } else {
                        func_150A71C8(object->buffer[D_800BE9C0], object->count, job->parameters,
                                      job->extra, job->arg24, source);
                    }
                } else if ((job->flags & 3) == 0) {
                    if ((job->flags & 4) == 4) {
                        func_150A6FA0(object->buffer[D_800BE9C0], object->count, job->parameters,
                                      job->arg24, job->arg20, source);
                    } else {
                        func_150A70C0(object->buffer[D_800BE9C0], object->count, job->parameters,
                                      job->arg24, source);
                    }
                } else if ((job->flags & 3) == 2 && (job->flags & 4) == 4) {
                    func_150A751C(object->buffer[D_800BE9C0], object->count, job->parameters,
                                  job->arg28, job->arg24, job->arg20, source);
                }
            }
            cursor++; i++;
        } while (i < D_800DD418);
    }

    i = 0;
    if (0 < D_800DD418) {
        cursor = D_800DD410;
        do {
            job = *cursor;
            if ((func_151149AC(job->id)->flags & 15) && !job->inPlace) {
                object = func_151149AC(job->id);
                /* Only Y comes from the deformed buffer. */
                if (object->rotation[0] == 0.0f && object->rotation[1] == 0.0f &&
                    object->rotation[2] == 0.0f && object->scale[0] == 1.0f &&
                    object->scale[1] == 1.0f && object->scale[2] == 1.0f) {
                    for (j = 0; j < object->count; j++) {
                        object->buffer[D_800BE9C0][j].v.ob[0] = object->original[j].v.ob[0] + object->offset[0];
                        object->buffer[D_800BE9C0][j].v.ob[1] += object->offset[1];
                        object->buffer[D_800BE9C0][j].v.ob[2] = object->original[j].v.ob[2] + object->offset[2];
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
