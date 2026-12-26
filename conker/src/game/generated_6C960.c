#include <ultra64.h>
#include "structs.h"

/* Recovered routines for the text-only asm slice asm/6C960.s. */

struct AnimEntry;
void func_1505E0C4(struct127 *arg0, struct AnimEntry *arg1, u8 *arg2, s32 arg3, s32 arg4,
                  s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9,
                  f32 arg10, s32 arg11);

extern u8 D_800BE9C0;
extern f32 D_800BE9A4;
void *allocate_memory(s32, s32, s32, s32);
void func_10004074(void *);
void func_1502D824(u8 *, u8 *, u8 *);
void func_150A81D0(u8 **, void *, u8 *, u8 *, s32, s16 *, s32, s32);
void func_150A9984(u8 *, s32);
void func_1507BDB0(struct197 *, f32, struct127 *, s32);

void func_1503F4B0(u8 *node) {
    void *temporary = NULL;
    u8 submissionCount;
    s16 terminator;
    void *matrix;
    u8 *buffer;

    if (((void **)(node + 0x3E0))[D_800BE9C0] != NULL) {
        temporary = allocate_memory(0x320, 1, 2, 2);
        func_1502D824(node, 0, temporary);
        terminator = 0x1000;
        matrix = ((void **)(node + 0x3E0))[D_800BE9C0];
        buffer = ((u8 **)(node + 0x3E8))[D_800BE9C0];
        func_150A81D0(&buffer, matrix,
            node, *(u8 **)(node + 0x3F0), node[0x3F4], &terminator, 0, 0);

        /* The transform may change the selector and count or advance its private cursor. */
        submissionCount = node[0x3F4];
        func_150A9984(((u8 **)(node + 0x3E8))[D_800BE9C0], submissionCount);
        node[0x3F6] = 1;
    }
    func_1507BDB0((struct197 *)node, D_800BE9A4, NULL, 0);
    if (temporary != NULL) {
        func_10004074(temporary);
    }
}

void func_1503F5B8(u8 *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                  s32 arg5) {
    func_1505E0C4(0, 0, arg0, 0, arg1, arg2, arg0[0x3F5], arg3,
                  arg4, 0.0f, 0.0f, arg5);
}

void *allocate_memory(s32, s32, s32, s32);
s32 func_1502FE10(s32, u8 **, u8 *, u8 **, u8 **, u8 **, u32 *);
void func_10004074(void *);
void func_1503F5B8(u8 *, s32, s32, f32, f32, s32);

s32 func_1503F62C(s32 kind, s32 selector, u8 **records, u8 *count,
        u8 **source, u8 **transform, u8 **attached) {
    u32 recordCount;
    u32 nodeAddress;
    u8 *node;

    *attached = allocate_memory(0x3F8, 1, 2, 2);
    if (*attached == 0) {
        return 1;
    }
    bzero(*attached, 0x40);
    (*attached)[0x215] = 1;
    (*attached)[0x45] = 1;
    /* Retail ignores this status, including an unwritten recordCount on failure. */
    func_1502FE10(kind, records, count, source, transform,
        (u8 **)(*attached + 0x3F0), &recordCount);
    (*attached)[0x3F4] = recordCount;
    (*attached)[0x3F5] = selector;
    (*attached)[0x3F6] = 0;
    *(u8 **)(*attached + 0x3E8) = allocate_memory(recordCount << 6, 1, 2, 2);
    *(u8 **)(*attached + 0x3EC) = allocate_memory(recordCount << 6, 1, 2, 2);
    nodeAddress = (s32)*attached;
    node = (u8 *)nodeAddress;
    /* These inverted NULL-free gates are part of the original routine. */
    if (*(u8 **)(node + 0x3E8) == 0 || *(u8 **)(node + 0x3EC) == 0) {
        if (*(u8 **)(node + 0x3E8) == 0) {
            func_10004074(*(u8 **)(node + 0x3E8));
            nodeAddress = (s32)*attached;
            node = (u8 *)nodeAddress;
        }
        if (*(u8 **)(node + 0x3EC) == 0) {
            func_10004074(*(u8 **)(node + 0x3EC));
            nodeAddress = (s32)*attached;
            node = (u8 *)nodeAddress;
        }
        func_10004074(node);
        return 1;
    }
    func_1503F5B8(node, 1, 0, 1.0f, 0.0f, 0);
    return 0;
}

void func_1503F7B8(u8 *arg0) {
    func_100043B4(*(s32 *) (arg0 + 0x3E8), 4);
    func_100043B4(*(s32 *) (arg0 + 0x3EC), 4);
    func_10004074(arg0);
}
