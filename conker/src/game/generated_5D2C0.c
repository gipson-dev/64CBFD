#include <ultra64.h>
s32 func_150ADA20(void);
u16 func_10010FFC(s32, s32, u16, s16, u8, void *);
void func_100111C8(u16);
extern u8 D_800BE616;
void func_1508B20C(f32, f32, f32, f32);
extern u8 D_800BEA0C;
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_151026BC(u8 *, int, int, int, int, s32);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_15048B10(f32 [4][4], f32 [4][4]);
void func_150A9B0C(f32 [4][4], f32, f32, f32, f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);
void func_1503E5F8(f32 [4][4], f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15030D54(u8 *, f32, f32, f32, f32, f32, f32);
void *allocate_memory(s32, s32, s32, s32);
extern f32 D_800970DC;
void func_1503F5B8(u8 *, s32, s32, f32, f32, s32);
void func_1505E060(u8 *);
extern s32 D_800902D0;
extern s32 D_800902D4;
typedef struct {
    u8 *actor;
    u8 group;
} NodeCleanupPacket;
u8 *func_15083E90(s32);
s32 func_15033BDC();
void func_1000FD38(s32 (*)(), u8 *, u8 *);
void func_15100180(u8 *);
void func_151616D0(s32, s32, NodeCleanupPacket *);
void func_15147D64(NodeCleanupPacket *, s32);
void func_151494E0(NodeCleanupPacket *, s32);
void func_151BD7F4(u8 *);
void func_151D4668(u8 *);
void func_151D747C(u8 *);
void func_151027E8(u8 *);
void func_151001B4(u8 *);
void func_15163BE8(u8 *, s32, s32);
void func_150D3360(u8 *, u8, s32);
void func_150D5440(u8 *, s32, s32);
void func_151BD828(u8 *, u8, s32);
void func_151D74B0(u8 *, s32, s32, s32, s32);
s32 func_150859AC(s16, s16);
extern s32 D_80090228;
extern s32 D_8009022C;
void func_1503F5B8(u8 *, s32, s32, f32, f32, s32);
extern u8 D_800BE9C0;
extern u8 *D_800C3EE0;
extern u8 D_800C35EA;
extern s32 D_800BE9E4;
extern s32 D_800902BC[];
extern s32 D_800902FC[];
extern f32 D_80097B68;

/* Non-matching placeholders for the text-only asm slice asm/5D2C0.s. */

s32 func_1503195C();

s32 func_15030310(u8 *, s32, u32);

extern u8 D_800DF7D0[];
extern s32 *D_800DF9B8[];
extern u8 *D_800E0148[];
void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(void *, s32, s32, s32, s32 *);
void func_15168E54(void *, void *);

s32 func_1502FE10(s32 kind, u8 **records, u8 *count, u8 **source,
        u8 **transform, u8 **extra, u32 *extraCount) {
    u8 *header;
    s32 index;

    if (D_800DF7D0[kind] == 0) {
        header = func_1502B6BC(0, 0, 0, 2, 9, kind);
        if (header == 0) {
            return 1;
        }
        *records = *(u8 **)header;
        *count = *(u32 *)(header + 4) >> 2;
        index = 0;
        if (*count > 0) {
            do {
                *(u32 *)(*records + index * 4) += (u32)header;
                func_1510CE60(*(u8 **)(*records + index * 4), 0, 1, 0x3E,
                    (s32 *)&D_800DF9B8[kind]);
                func_15168E54(*(u8 **)(*records + index * 4), header);
                index++;
            } while (index < *count);
        }
        D_800E0148[kind] = header;
    } else {
        header = D_800E0148[kind];
        *records = *(u8 **)header;
        *count = *(u32 *)(header + 4) >> 2;
    }
    D_800DF7D0[kind]++;
    *source = header + 0x18;
    if (transform != 0) {
        *transform = *(u8 **)(header + 0x10);
    }
    if (extra != 0) {
        *extra = *(u8 **)(header + 8);
        if (extraCount != 0) {
            *extraCount = *(u32 *)(header + 0xC) >> 4;
        }
    }
    return 0;
}

s32 func_1503F62C();
void func_10004074(void *);

s32 func_1502FFD8(u8 *node, u8 *actor) {
    u8 *source;
    u32 actorFlags;
    s32 size;

    if (*(u8 **)(node + 0x24) == 0) {
        if (*(s8 *)(node + 0x17) == -1) {
            if (func_1502FE10(node[1], (u8 **)(node + 0x24), node + 0x14,
                    &source, (u8 **)(node + 0x30), 0, 0) != 0) {
                return 1;
            }
        } else {
            if (func_1503F62C(node[1], *(s8 *)(node + 0x17), (u8 **)(node + 0x24),
                    node + 0x14, &source, (u8 **)(node + 0x30), (u8 **)(node + 0x48)) != 0) {
                return 1;
            }
        }
        /* Only mode 8 with transform data needs two writable copies. */
        actorFlags = actor[0x66] & 0xC;
        size = (u32)*(u8 **)(node + 0x24) - (u32)source;
        if (!(node[4] & 0x10) && actorFlags == 8 && *(u8 **)(node + 0x30) != 0) {
            *(u8 **)(node + 0x28) = allocate_memory(size, 1, 2, 2);
            if (*(u8 **)(node + 0x28) == 0) {
                return 1;
            }
            *(u8 **)(node + 0x2C) = allocate_memory(size, 1, 2, 2);
            if (*(u8 **)(node + 0x2C) == 0) {
                func_10004074(*(u8 **)(node + 0x28));
                *(u8 **)(node + 0x28) = 0;
                return 1;
            }
            bcopy(source, *(u8 **)(node + 0x28), size);
            bcopy(source, *(u8 **)(node + 0x2C), size);
            node[8] = 1;
        } else {
            *(u8 **)(node + 0x28) = source;
            *(u8 **)(node + 0x2C) = source;
        }
        node[9] = 1;
    }
    return 0;
}

void func_15031C14(u8 *);
void func_100043B4(void *, s32);
void func_1503F7B8(void *);
void func_1518CA04(s32);

void func_15030158(u8 *node, s32 immediate) {
    u8 *directAllocation;
    if (immediate == 0) {
        func_15031C14(node);
    }
    if (node[9] != 0) {
        if (node[8] != 0) {
            if (immediate != 0) {
                func_10004074(*(u8 **)(node + 0x28));
                func_10004074(*(u8 **)(node + 0x2C));
            } else {
                func_100043B4(*(u8 **)(node + 0x28), 4);
                func_100043B4(*(u8 **)(node + 0x2C), 4);
            }
        }
        if (*(u8 **)(node + 0x48) != 0) {
            func_1503F7B8(*(u8 **)(node + 0x48));
        }
        func_1518CA04(node[1]);
    }
    if (*(u8 **)(node + 0x34) != 0) {
        if (immediate != 0) {
            func_10004074(*(u8 **)(node + 0x34));
        } else {
            func_100043B4(*(u8 **)(node + 0x34), 4);
        }
    }
    if (*(u8 **)(node + 0x44) != 0) {
        directAllocation = *(u8 **)(node + 0x44);
        func_10004074(directAllocation);
    }
    if (*(u8 **)(node + 0x4C) != 0) {
        if (immediate != 0) {
            func_10004074(*(u8 **)(node + 0x4C));
        } else {
            func_100043B4(*(u8 **)(node + 0x4C), 4);
        }
    }
    if (*(u8 **)(node + 0x50) != 0) {
        if (immediate != 0) {
            func_10004074(*(u8 **)(node + 0x50));
        } else {
            func_100043B4(*(u8 **)(node + 0x50), 4);
        }
    }
    if (node == D_800C3EE0) {
        D_800C3EE0 = *(u8 **)(node + 0x54);
    }
    if (*(u8 **)(node + 0x58) != 0) {
        *(u8 **)(*(u8 **)(node + 0x58) + 0x54) = *(u8 **)(node + 0x54);
    }
    if (*(u8 **)(node + 0x54) != 0) {
        *(u8 **)(*(u8 **)(node + 0x54) + 0x58) = *(u8 **)(node + 0x58);
    }
    func_10004074(node);
}

void func_150302F0(register s32 arg0, register s32 arg1) {
    func_15030310((u8 *)arg0, arg1, 0xFF);
}

/* Release one indexed match, or all matches for the 0xFF sentinel. */
s32 func_15030310(u8 *actor, s32 filter, u32 skip) {
    u8 *current;
    u8 *next;
    s32 released;

    if (actor[0x3B] == 0) {
        return 0;
    }
    current = D_800C3EE0;
    released = 0;
    if (current != NULL) {
        do {
            next = *(u8 **)(current + 0x54);
            if (actor[0x3B] == current[0] && filter == current[6]) {
                if (skip != 0xFF && skip != 0) {
                    skip--;
                    current = next;
                    continue;
                } else {
                    func_15030158(current, 0);
                    released = 1;
                    if (skip == 0) {
                        break;
                    }
                }
            }
            current = next;
        } while (current != NULL);
    }
    return released;
}

s32 func_150303E4(u8 *arg0) {
    u8 *current;
    u8 *next;
    s32 result;

    if (arg0[0x3B] == 0) {
        return 0;
    }

    current = D_800C3EE0;
    result = 0;
    if (current != 0) {
        do {
            next = *(u8 **) (current + 0x54);
            if (arg0[0x3B] == current[0]) {
                func_15030158(current, 0);
                result = 1;
            }
            current = next;
        } while (current != 0);
    }

    return result;
}

extern s32 (*D_800841C0[])(u8 *, u8 *);
s32 func_15031070(u8 *, u8 *, Mtx **, Mtx **);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_1503F4B0(u8 *);
f32 sqrtf(f32);

/* Update roots before dependent nodes. Save the next link before any
 * callback or removal because those calls can unlink the current node. */
void func_15030468(void) {
    u8 *node;
    u8 *next;
    u8 *actor;
    u8 *parent;
    s32 rejected;
    s32 i, j;
    f32 basis[4][4];
    f32 local[4][4];
    f32 product[4][4];
    f32 (*source)[4];
    Mtx *output;
    f32 converted[4][4];
    s32 pass;
    s32 deferred;
    Mtx *primary;
    Mtx *secondary;
    f32 spin[4][4];
    f32 spun[4][4];
    f32 rotation[4][4];
    f32 rotated[4][4];
    f32 length, factor;

    deferred = 0;
    pass = 0;
    do {
        if (pass == 1 && !deferred) {
            return;
        }
        node = D_800C3EE0;
        if (node == NULL) goto next_pass;
        do {
            next = *(u8 **)(node + 0x54);
            rejected = 0;
            if (pass == 0) {
                if (*(u16 *)(node + 0x1E)) {
                    deferred = 1;
                    node = next;
                    continue;
                }
            } else if (!*(u16 *)(node + 0x1E)) {
                node = next;
                continue;
            }
            actor = func_15083E90(node[0]);
            node[5] = 1;
            if (actor == NULL) {
                func_15030158(node, 0);
                node = next;
                continue;
            }
            if (node[7] != 0) {
                rejected = D_800841C0[node[7]](node, actor);
            }
            if (rejected) {
                func_15030158(node, 0);
                node = next;
                continue;
            }
            if (*(Mtx **)(node + 0x34) || *(u8 **)(node + 0x48)) {
                if (*(Mtx **)(actor + 0x1D4)) {
                    if (*(u16 *)(node + 0x1E)) {
                        parent = (u8 *)func_1503195C(actor, *(u16 *)(node + 0x1E), 0);
                        if (!parent) {
                            func_15030158(node, 0);
                            node = next;
                            continue;
                        }
                        if (!func_15031070(parent, actor, &primary, &secondary)) {
                            func_15030158(node, 0);
                            node = next;
                            continue;
                        }
                        source = converted;
                        if (*(u8 **)(parent + 0x48)) {
                            primary += *(u16 *)(node + 0x20);
                            output = (Mtx *)converted;
                            guMtxL2F(converted, primary);
                        } else {
                            guMtxL2F(converted, primary);
                        }
                    } else {
                        source = (f32 (*)[4])(*(Mtx **)(actor + 0x1D4) + node[2]);
                    }
                    if (*(Mtx **)(node + 0x34)) {
                        output = *(Mtx **)(node + 0x34) + D_800BE9C0;
                        if (*(f32 **)(node + 0x44)) {
                            for (i = 0; i < 3; i++) {
                                length = sqrtf(source[i][0] * source[i][0] + source[i][1] * source[i][1] + source[i][2] * source[i][2]);
                                factor = 1.0f / length;
                                for (j = 0; j < 3; j++) {
                                    basis[i][j] = source[i][j] * factor;
                                }
                                basis[i][3] = 0.0f;
                                basis[3][i] = source[3][i];
                            }
                            basis[3][3] = 1.0f;
                            func_150A9B0C(local, (*(f32 **)(node + 0x44))[3],
                                (*(f32 **)(node + 0x44))[4], (*(f32 **)(node + 0x44))[5],
                                *(f32 *)(node + 0x40), *(f32 *)(node + 0x40), *(f32 *)(node + 0x40));
                            local[3][0] = (*(f32 **)(node + 0x44))[0];
                            local[3][1] = (*(f32 **)(node + 0x44))[1];
                            local[3][2] = (*(f32 **)(node + 0x44))[2];
                            local[0][3] = 0.0f;
                            local[1][3] = 0.0f;
                            local[2][3] = 0.0f;
                            local[3][3] = 1.0f;
                            func_150A7A48(local, basis, product);
                            guMtxF2L(product, output);
                        } else if (node[0x16] == 4) {
                            for (i = 0; i < 3; i++) {
                                length = sqrtf(source[i][0] * source[i][0] + source[i][1] * source[i][1] + source[i][2] * source[i][2]);
                                /* Retail branches on the middle row even though both scales agree. */
                                if (i == 1) {
                                    factor = *(f32 *)(node + 0x40) / length;
                                } else {
                                    factor = *(f32 *)(node + 0x40) / length;
                                }
                                for (j = 0; j < 3; j++) {
                                    basis[i][j] = source[i][j] * factor;
                                }
                                basis[i][3] = 0.0f;
                                basis[3][i] = source[3][i];
                            }
                            basis[3][3] = 1.0f;
                            if (*(s16 *)(node + 0x22)) {
                                func_150A8050(spin, 0.0f, 0.0f, *(s16 *)(node + 0x22) * (180.0f / 32768.0f));
                                func_150A7A48(spin, basis, spun);
                                guMtxF2L(spun, output);
                            } else {
                                guMtxF2L(basis, output);
                            }
                        } else {
                            source[0][3] = 0.0f;
                            source[1][3] = 0.0f;
                            source[2][3] = 0.0f;
                            source[3][3] = 1.0f;
                            if (*(s16 *)(node + 0x22)) {
                                func_150A8050(rotation, 0.0f, 0.0f, *(s16 *)(node + 0x22) * (180.0f / 32768.0f));
                                func_150A7A48(rotation, source, rotated);
                                guMtxF2L(rotated, output);
                            } else {
                                guMtxF2L(source, output);
                            }
                        }
                    }
                } else {
                    source = NULL;
                    output = NULL;
                }
                if (*(u8 **)(node + 0x48)) {
                    if (*(Mtx **)(node + 0x34)) {
                        ((Mtx **)(*(u8 **)(node + 0x48) + 0x3E0))[D_800BE9C0] = output;
                    } else {
                        ((f32 (**)[4])(*(u8 **)(node + 0x48) + 0x3E0))[D_800BE9C0] = source;
                    }
                    func_1503F4B0(*(u8 **)(node + 0x48));
                }
            }
            if (*(u16 *)(node + 0xA)) {
                rejected = 1;
                for (i = 0; i < 3; i++) {
                    if (((u16 *)(node + 0xA))[i] &&
                        *(u16 *)(actor + 0x84) == ((u16 *)(node + 0xA))[i]) {
                        rejected = 0;
                        break;
                    }
                }
                if (rejected) {
                    func_15030158(node, 0);
                    node = next;
                    continue;
                }
            }
            if (*(u16 *)(node + 0x1C) != 0xFFFF) {
                if (*(u16 *)(node + 0x1C)) {
                    if (*(u16 *)(node + 0x1C) > D_800BE9E4) {
                        *(u16 *)(node + 0x1C) -= D_800BE9E4;
                    } else {
                        *(u16 *)(node + 0x1C) = 0;
                    }
                } else {
                    func_15030158(node, 0);
                }
            }
            node = next;
        } while (node);
next_pass:
        pass++;
    } while (pass < 2);
}

void func_15031A50(u8 *, u8 *);

u8 *func_15030AF4(u8 *actor, s32 kind, s32 index, s32 flags,
    s32 slot, s32 mode, s32 duration, s32 key, s32 extra, u8 *values,
    s32 selector, s32 parent, s32 joint) {
    u8 *node;
    u8 *next;
    s32 failed;

    if (actor[0x3B] == 0) {
        return 0;
    }
    if (!(flags & 8)) {
        node = D_800C3EE0;
        if (node != 0) {
            do {
                next = *(u8 **)(node + 0x54);
                if (actor[0x3B] == node[0] && key == node[6] && kind == node[1]) {
                    return 0;
                }
                node = next;
            } while (next != 0);
        }
    }
    node = allocate_memory(0x5C, 1, 0, 2);
    if (node == 0) {
        return 0;
    }
    failed = 0;
    if (D_800C3EE0 != 0) {
        *(u8 **)(D_800C3EE0 + 0x58) = node;
    }
    *(u8 **)(node + 0x54) = D_800C3EE0;
    *(u8 **)(node + 0x58) = 0;
    D_800C3EE0 = node;
    node[0] = actor[0x3B];
    node[1] = kind;
    node[2] = index;
    *(s32 *)(node + 0x24) = 0;
    *(s32 *)(node + 0x28) = 0;
    *(s32 *)(node + 0x2C) = 0;
    *(s32 *)(node + 0x30) = 0;
    node[3] = 0xFF;
    *(u8 **)(node + 0x44) = 0;
    node[4] = flags;
    node[6] = key;
    *(f32 *)(node + 0x40) = 1.0f;
    node[7] = extra;
    *(s32 *)(node + 0x38) = 0;
    *(s32 *)(node + 0x3C) = 0;
    node[8] = 0;
    node[9] = 0;
    *(s16 *)(node + 0x18) = 0;
    *(s16 *)(node + 0x1A) = 0;
    *(u16 *)(node + 0xA) = *(u16 *)(values + 0);
    *(u16 *)(node + 0xC) = *(u16 *)(values + 2);
    *(u16 *)(node + 0xE) = *(u16 *)(values + 4);
    node[0x17] = selector;
    *(u8 **)(node + 0x48) = 0;
    node[0x15] = slot;
    node[0x16] = mode;
    *(s16 *)(node + 0x1E) = parent;
    *(s16 *)(node + 0x20) = joint;
    node[0x13] = 0;
    *(u8 **)(node + 0x4C) = 0;
    *(u8 **)(node + 0x50) = 0;
    node[5] = 0;
    *(s16 *)(node + 0x22) = 0;
    if (mode == 4 || (flags & 4)) {
        *(u8 **)(node + 0x34) = allocate_memory(0x80, 1, 2, 2);
        if (*(u8 **)(node + 0x34) == 0) {
            failed = 1;
        }
    } else {
        *(u8 **)(node + 0x34) = 0;
    }
    if (duration == 0) {
        *(u16 *)(node + 0x1C) = 0xFFFF;
    } else {
        *(u16 *)(node + 0x1C) = duration;
    }
    if (failed == 0) {
        failed |= func_1502FFD8(node, actor);
    }
    if (failed != 0) {
        func_15030158(node, 1);
        return 0;
    }
    func_15031A50(node, actor);
    return node;
}

void func_15030D54(register u8 *node, f32 x, f32 y, f32 z, f32 angle_x, f32 angle_y, f32 angle_z) {
    u8 *values;

    values = allocate_memory(0x18, 1, 0, 2);
    *(u8 **)(node + 0x44) = values;
    if (values != 0) {
        *(f32 *)*(u8 **)(node + 0x44) = x;
        *(f32 *)(*(u8 **)(node + 0x44) + 4) = y;
        *(f32 *)(*(u8 **)(node + 0x44) + 8) = z;
        *(f32 *)(*(u8 **)(node + 0x44) + 0xC) = angle_x;
        *(f32 *)(*(u8 **)(node + 0x44) + 0x10) = angle_y;
        *(f32 *)(*(u8 **)(node + 0x44) + 0x14) = angle_z;
        if (*(u8 **)(node + 0x34) == 0) {
            *(u8 **)(node + 0x34) = allocate_memory(0x80, 1, 2, 2);
        }
    }
}

s32 func_1506196C(u8 *, s32);
Gfx *func_150311C4(Gfx *, u8 *, u8 *, s32, s32);

/* SLLV uses the low five bits of the view or display-list index. */
#if defined(__sgi) && !defined(__GNUC__)
#define NODE_LIST_BIT(index) (1U << (index))
#else
#define NODE_LIST_BIT(index) (1U << ((u32)(index) & 31))
#endif

/* Filter the scene list, preserving each next link across provider calls. */
Gfx *func_15030E08(Gfx *cursor, s32 view, s32 mode) {
    u8 *node;
    u8 *actor;
    u8 *next;
    s32 status;

    node = D_800C3EE0;
    if (node != NULL) {
        do {
            next = *(u8 **)(node + 0x54);
            if (node[3] == 0) {
                node = next;
                continue;
            }
            actor = func_15083E90(node[0]);
            if (actor == NULL || *(u32 *)(actor + 0x1D4) == 0 ||
                ((u32)actor[0x74] & NODE_LIST_BIT(view)) == NODE_LIST_BIT(view)) {
                node = next;
                continue;
            }
            if (mode == 2) {
                if (actor[5] != 7) {
                    node = next;
                    continue;
                }
            } else {
                status = func_1506196C(actor, view);
                if (mode == 1) {
                    if (!(node[4] & 2) && status == 255 && actor[5] != 1) {
                        node = next;
                        continue;
                    }
                } else if ((node[4] & 2) || status < 255 || actor[5] == 1) {
                    node = next;
                    continue;
                }
            }
            cursor = func_150311C4(cursor, node, actor, view, 0);
            node = next;
        } while (node != NULL);
    }
    return cursor;
}


/* Render each enabled node in the actor's group, retaining its next link across calls. */
Gfx *func_15030F94(Gfx *cursor, u8 *actor, s32 view, s32 mode) {
    u8 *node;
    u8 *next;

    if (actor == NULL || *(u32 *)(actor + 0x1D4) == 0 || actor[0x3B] == 0) {
        return cursor;
    }
    node = D_800C3EE0;
    if (node != NULL) {
        do {
            next = *(u8 **)(node + 0x54);
            if (actor[0x3B] != node[0] || node[3] == 0) {
                node = next;
            } else {
                cursor = func_150311C4(cursor, node, actor, view, mode);
                node = next;
            }
        } while (node != NULL);
    }
    return cursor;
}

/* Resolve a node's primary/secondary matrix pair; guarded byte-exact in Working Note 2002. */
s32 func_15031070(u8 *node, u8 *actor, Mtx **primary, Mtx **secondary) {
    u8 *attachment;
    u8 *parent;

    attachment = *(u8 **)(node + 0x48);
    if (attachment != 0) {
        if (attachment[0x3F6] == 0) {
            return 0;
        }
        *primary = ((Mtx **)(attachment + 0x3E8))[D_800BE9C0];
        *secondary = ((Mtx **)(*(u8 **)(node + 0x48) + 0x3E0))[D_800BE9C0];
    } else if (*(u8 **)(node + 0x34) != 0) {
        *primary = *(Mtx **)(node + 0x34) + D_800BE9C0;
        *secondary = node[2] + *(Mtx **)(actor + 0x1D4);
    } else if (*(u16 *)(node + 0x1E) != 0) {
        parent = (u8 *)func_1503195C(actor, *(u16 *)(node + 0x1E), 0);
        if (parent == 0) {
            return 0;
        }
        if (func_15031070(parent, actor, primary, secondary) == 0) {
            return 0;
        }
        *primary += *(u16 *)(node + 0x20);
        /* Give recursive success its own delay slot after advancing the matrix. */
        goto resolvedParent;
resolvedParent:
        return 1;
    } else {
        *primary = *(Mtx **)(actor + 0x1D4);
        *primary += node[2];
        *secondary = *primary;
    }
    return 1;
}

extern Gfx D_80082FC0[], D_80083140[];
extern u8 D_800CC2D0[], D_800D9E28[], D_800DD2E4[];
extern u8 *D_800B0DF0;
extern s32 D_800DCD7C, D_800BEBA4;
extern Gfx *D_800BE9C8[];
void func_1502D54C(s32, s32 *);
void func_1502D630(u8 *, s32 *, s32);
void func_1502CC34(u8 *, s32, s32, s32 *, s32 *, s32 *, s32 *,
    s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
void func_150832AC(u8 *);
Gfx *func_1515E544(Gfx *, s32, u8, u8, u8 *);
Gfx *func_1515D914(Gfx *, s32, s32, s32, s32, s32, u8 *, s32,
    u8 *, u8 *, s32, u8 *, s32, u8 **);
u32 func_1510D0EC(s32, s32 *, s32, s32);
struct ProjectionDisplayDescriptor61D10;
Gfx *func_15035D6C(Gfx *, struct ProjectionDisplayDescriptor61D10 *, s32, s32, s32);

#define NODE_ACTOR_SLOT(actor) ((s32)((u32)(actor) - (u32)D_800CC2D0) / 0x32C)

/* Render one scene node using the actor's matrices and per-view lights. */
Gfx *func_150311C4(Gfx *cursor, u8 *node, u8 *actor, s32 view, s32 mode) {
    Mtx *primary, *secondary;
    s32 list, viewAlpha, extent;
    s32 enabled, lighting;
    s32 primitiveR, primitiveG, primitiveB;
    s32 environmentR, environmentG, environmentB;
    s32 fogR, fogG, fogB, fogA;
    s32 alpha, overflow;
    s32 parameters[4];
    u32 address;
    Gfx *original;

    original = cursor;
    if (node[5] == 0) {
        return cursor;
    }
    gDPPipeSync(cursor++);
    alpha = node[3];
    viewAlpha = func_1506196C(actor, view);
    if (viewAlpha != 255) {
        alpha = (viewAlpha * alpha) >> 8;
    }
    if (alpha < 255) {
        gSPSegment(cursor++, 8, D_80082FC0);
    } else {
        gSPSegment(cursor++, 8, D_80083140);
    }
    if (func_15031070(node, actor, &primary, &secondary) == 0) {
        return cursor;
    }

    func_1502D54C(NODE_ACTOR_SLOT(actor), parameters);
    if (*(s16 *)(D_800B0DF0 + 0x3E) != 0) {
        func_1502D630(D_800CC2D0 + (u32)NODE_ACTOR_SLOT(actor) * 0x32C, parameters, view);
    } else {
        parameters[3] = 255;
    }
    func_1502CC34(actor, view, alpha, parameters, &primitiveR, &primitiveG,
        &primitiveB, &environmentR, &environmentG, &environmentB,
        &fogR, &fogG, &fogB, &fogA);
    enabled = *(s16 *)(D_800B0DF0 + 0x3E);
    lighting = 1;
    if ((actor[0x66] & 0xC) == 0xC) {
        gSPSetGeometryMode(cursor++, G_LIGHTING);
        gSPClearGeometryMode(cursor++, 0x400000);
    } else if ((actor[0x66] & 0xC) != 8 && !(node[4] & 1)) {
        gSPClearGeometryMode(cursor++, G_LIGHTING | 0x400000);
        lighting = 0;
    } else if (D_800DCD7C != 0) {
        gSPSetGeometryMode(cursor++, G_LIGHTING | 0x400000);
    } else {
        gSPClearGeometryMode(cursor++, G_LIGHTING | 0x400000);
        lighting = 0;
    }
    if (lighting) {
        s32 flags;
        s32 refreshed;
        u8 *lightData;

        /* A new buffer has no cached light packets to replay. */
        lightData = *(u8 **)(actor + 0x304 + view * 4);
        if (lightData == NULL) {
            func_150832AC(actor);
            lightData = *(u8 **)(actor + 0x304 + view * 4);
            refreshed = 1;
        } else {
            refreshed = 0;
        }
        if (lightData != NULL) {
            flags = (actor[0x2FD] != 0 || refreshed) ? 10 : 2;
            if (actor[5] != 5 && actor[0x302] && (actor[0x66] & 0xC) && !refreshed) {
                cursor = func_1515E544(cursor, (s32)lightData, actor[0x301], actor[0x302],
                    *(u8 **)(actor + 0x314) + D_800BE9C0 * 8);
            } else {
                cursor = func_1515D914(cursor, view, (s32)*(f32 *)(actor + 0x14),
                    (s32)*(f32 *)(actor + 0x18), (s32)*(f32 *)(actor + 0x1C),
                    *(s32 *)(actor + 0x184), lightData, actor[0x301],
                    *(u8 **)(actor + 0x314) + D_800BE9C0 * 8,
                    actor + 0x302, 2, actor + 0x1DD, flags, (u8 **)D_800D9E28);
            }
        }
    }

    if (enabled == 0) {
        gDPSetFogColor(cursor++, fogR, fogG, fogB, fogA);
    } else {
        gDPSetFogColor(cursor++, D_800DD2E4[0], D_800DD2E4[1], D_800DD2E4[2], fogA);
    }
    /* Retail writes the node fog again even when the previous packet is identical. */
    gDPSetFogColor(cursor++, fogR, fogG, fogB, fogA);
    gDPSetPrimColor(cursor++, 0xF2, 0, primitiveR, primitiveG, primitiveB, 0);
    gDPSetEnvColor(cursor++, environmentR, environmentG, environmentB, alpha);
    gSPSegment(cursor++, 3, primary);
    gSPSegment(cursor++, 1, ((u8 **)(node + 0x28))[D_800BE9C0]);
    if (*(u16 *)(node + 0x18) != 0) {
        address = func_1510D0EC((u32)(s32)*(u16 *)(node + 0x18), &extent, 0x3E, 0);
        gSPSegment(cursor++, 6, address);
    }
    if (*(u16 *)(node + 0x1A) != 0) {
        address = func_1510D0EC((u32)(s32)*(u16 *)(node + 0x1A), &extent, 0x3E, 0);
        gSPSegment(cursor++, 7, address);
    }

    if (mode == 0) {
        gSPSetGeometryMode(cursor++, G_CULL_BACK);
        for (list = 0; list < node[0x14]; list++) {
            if (!(node[0x13] & NODE_LIST_BIT(list))) {
                gSPDisplayList(cursor++, (*(Gfx ***)(node + 0x24))[list]);
            }
        }
    } else {
        gSPSetGeometryMode(cursor++, G_CULL_FRONT);
        cursor = func_15035D6C(cursor, (struct ProjectionDisplayDescriptor61D10 *)node,
            environmentR, environmentG, environmentB);
    }

    /* Overflow rolls back only the returned cursor, after the writes. */
    overflow = (D_800BEBA4 < ((s32)((u32)cursor - (u32)D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (overflow) {
        return original;
    }
    return cursor;
}

#undef NODE_LIST_BIT
#undef NODE_ACTOR_SLOT

void func_1503192C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0 = (u8 *) func_1503195C(arg0, arg1, arg3);

    if (temp_v0 != 0) {
        temp_v0[3] = arg2;
    }
}

s32 func_1503195C(u8 *actor, s32 key, u32 ordinal) {
    u32 group = actor[0x3B];
    u8 *current;
    u8 *next;

    if (group == 0) {
        return 0;
    }
    current = D_800C3EE0;
    if (current != 0) {
        do {
            next = *(u8 **)(current + 0x54);
            if (group == current[0] && key == current[6]) {
                if (ordinal != 0) {
                    ordinal--;
                } else {
                    return (s32)current;
                }
                current = next;
            } else {
                current = next;
            }
        } while (current != 0);
    }
    return 0;
}

s32 func_150319CC(s32 arg0, u8 *arg1) {
    u8 *node;
    u8 *next;

    if (arg1 != 0) {
        node = D_800C3EE0;
        if (node != 0) {
            u8 type = arg1[0x3B];

            do {
                next = *(u8 **) (node + 0x54);
                if (type == node[0]) {
                    if (arg0 == node[6]) {
                        return (s32) node;
                    }
                }
                node = next;
            } while (next != 0);
        }
    }
    node = D_800C3EE0;
    if (node != 0) {
        do {
            next = *(u8 **) (node + 0x54);
            if (arg0 == node[6]) {
                return (s32) node;
            }
            node = next;
        } while (next != 0);
    }
    return 0;
}

void func_15031A50(u8 *node, u8 *actor) {
    u8 *state;

    switch (node[1]) {
        case 0x37:
            func_151001B4(actor);
            break;
        case 0x5A:
            state = *(u8 **)(actor + 0x31C);
            if (state != 0) {
                *(u16 *)(state + 0x1A6) += 0xAA;
            }
            break;
        case 0x90:
            *(u32 *)(actor + 0x9C) |= 0x70;
            break;
        case 0x8F:
            *(u32 *)(actor + 0x9C) |= 0xE00;
            break;
        case 0x49:
            func_15163BE8(actor, 0xFF, 1);
            break;
        case 0x5D:
            func_150D3360(actor, 0xFF, 1);
            func_150D5440(actor, 0xFF, 1);
            break;
        case 0x3D:
            func_151BD828(actor, 0xFF, 1);
            break;
        case 0x1D:
            func_151D74B0(actor, 0, 2, 0xFF, 1);
            break;
        case 0x85:
        case 0x5E:
            *(u32 *)(actor + 0x9C) |= 0x6000;
            break;
        case 0x8D:
            if (func_150859AC(0, 6) < 100) {
                *(s16 *)(node + 0x18) = D_80090228;
            } else {
                *(s16 *)(node + 0x18) = D_8009022C;
            }
            break;
        case 0x82:
            func_151D74B0(actor, 6, -1, 0xFF, 1);
            break;
    }
}

void func_15031C14(u8 *node) {
    u8 *actor;
    NodeCleanupPacket first;
    NodeCleanupPacket second;
    u8 *state;
    /* Preserve the retail private pointer home across the paired callbacks. */
    NodeCleanupPacket *volatile packet;

    actor = func_15083E90(node[0]);
    if (actor == 0) {
        return;
    }
    switch (node[1]) {
        case 0x5A:
            state = *(u8 **)(actor + 0x31C);
            if (state != 0) {
                *(u16 *)(state + 0x1A6) -= 0xAA;
            }
            break;
        case 0x90:
            *(u32 *)(actor + 0x9C) &= ~0x70;
            break;
        case 0x8F:
            *(u32 *)(actor + 0x9C) &= ~0xE00;
            break;
        case 0x37:
        case 0x4B:
        case 0x4C:
            func_1000FD38(func_15033BDC, node, actor);
            if (node[1] == 0x37) {
                func_15100180(actor);
            }
            break;
        case 0x49:
            first.actor = actor;
            first.group = actor[0x3B];
            func_151616D0(0x10, 0x29, &first);
            break;
        case 0x5D:
            second.actor = actor;
            second.group = actor[0x3B];
            packet = &second;
            func_15147D64(&second, 0x2E);
            func_151494E0(packet, 0x2F);
            break;
        case 0x3D:
            func_151BD7F4(actor);
            break;
        case 0x1A:
        case 0x1B:
        case 0x5F:
        case 0x65:
        case 0x66:
            func_151D4668(actor);
            break;
        case 0x1D:
        case 0x82:
            func_151D747C(actor);
            break;
        case 0x85:
        case 0x5E:
            *(u32 *)(actor + 0x9C) &= ~0x6000;
            break;
    }
    switch (node[6]) {
        case 0x16:
        case 0x63:
        case 0x89:
            func_151027E8(actor);
            func_151D4668(actor);
    }
}

s32 func_15031E2C(u8 *node, u8 *actor) {
    s32 index = *(s32 *)(node + 0x38);

    /* The six steps visit entries 0, 1, 2, 2, 1, 0. */
    if (index >= 3) {
        index = 5 - index;
    }
    *(s16 *)(node + 0x18) = D_800902BC[index];
    ++*(s32 *)(node + 0x38);
    if (*(s32 *)(node + 0x38) >= 6) {
        *(s32 *)(node + 0x38) = 0;
    }
    return 0;
}

s32 func_15031E7C(u8 *node, u8 *actor) {
    u8 *source;
    Gfx *commands;
    f32 factor;
    s32 index;
    s32 remaining;

    source = *(u8 **)(actor + 0x2D0);
    if (source == 0) {
        return 0;
    }
    commands = *(Gfx **)*(u8 **)(node + 0x24);
    if (commands == 0) {
        return 0;
    }
    if (*(u16 *)(actor + 0x84) == 0x55) {
        factor = 1.0f;
    } else if (*(u16 *)(actor + 0x84) == 0x56) {
        factor = 0.0f;
    } else if (0.0f <= *(f32 *)(source + 8) && *(f32 *)(source + 8) <= 120.0f) {
        factor = *(f32 *)(source + 8) * D_800970DC;
        factor = 1.0f - factor;
    } else {
        factor = 0.0f;
    }
    index = 0;
    remaining = 4;
    do {
        remaining--;
        while (*(s8 *)&commands[index] != (s8)G_SETTILESIZE) {
            index++;
        }
        if (remaining != 0) {
            index++;
        }
    } while (remaining != 0);
    commands[index].words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8) | _SHIFTL(2, 12, 12) |
        ((s32)(25.0f * factor + 2.0f) & 0xFFF);
    return 0;
}

s32 func_15031FC8(u8 *node, u8 *actor) {
    u8 *source;
    s32 choice;
    u8 *attachment;
    f32 *end_field;
    f32 *current_field;
    s32 old_flags;
    s32 model;
    s32 type;
    s32 copy_state;
    f32 limit;

    source = *(u8 **)(actor + 0x2D0);
    attachment = *(u8 **)(node + 0x48);
    choice = -1;
    if (attachment == 0) {
        return 0;
    }
    old_flags = *(u16 *)(attachment + 4) & ~0x8000;
    copy_state = 1;
    model = actor[4];
    type = *(u16 *)(actor + 0x84);
    switch (model) {
        case 0x58:
            if (node[1] == 0x9B) {
                node[2] = 0x12;
            }
            switch (type) {
                case 0x27: choice = 3; break;
                case 0x28: choice = 4; break;
                case 2: choice = 1; break;
                case 3: choice = 0; break;
                default:
                    choice = 0;
                    if (node[1] == 0x9B) {
                        choice = 3;
                    }
                    break;
            }
            break;
        case 0x5B:
            choice = 0;
            break;
        case 0x5A:
        case 0x74:
        case 0x7A:
            if (*(s32 *)(actor + 0x2E8) != 0) {
                *(s16 *)(node + 0x18) = D_800902D4;
            } else {
                *(s16 *)(node + 0x18) = D_800902D0;
            }
            switch (type) {
                case 0x6: choice = 0x7; break;
                case 0x26:
                case 0x27: choice = 0xF; break;
                case 0x1:
                case 0x2A: choice = 0x3; break;
                case 0x0: choice = 0x5; break;
                case 0x3: choice = 0x6; break;
                case 0x7: choice = 0x2; break;
                case 0xA: choice = 0x4; break;
                case 0xF:
                case 0x1E: choice = 0x8; break;
                case 0x13: choice = 0xD; break;
                case 0x4: choice = 0x9; break;
                case 0x5: choice = 0xA; break;
                case 0x10: choice = 0xB; break;
                case 0x8: choice = 0x10; break;
                case 0x14: choice = 0xE; break;
                case 0x15: choice = 0xE; break;
                case 0x50: choice = 0x13; break;
                case 0x51: choice = 0x14; break;
                default: choice = 6; break;
            }
            break;
        default:
            switch (node[1]) {
                case 0x9E:
                    node[2] = 9;
                    *(u16 *)(node + 0x1E) = 0x41;
                    *(u16 *)(node + 0x20) = 1;
                    switch (type) {
                        case 0x1D6: choice = 1; break;
                        case 0x1D7: choice = 2; node[2] = 0x13; break;
                        case 0x257: choice = 4; node[2] = 0x13; break;
                        case 0x275: choice = 5; node[2] = 0x13; break;
                        case 0x1D8: choice = 3; break;
                    }
                    copy_state = 0;
                    if (node[2] == 0x13) {
                        *(u16 *)(node + 0x1E) = 0;
                    }
                    break;
                case 0x9B:
                    choice = 0;
                    if (actor[5] == 5) {
                        node[2] = 0;
                    } else if (model == 0x8B) {
                        node[2] = 6;
                        switch (type) {
                            case 0xC: choice = 6; break;
                            case 0x13: choice = 7; break;
                        }
                    } else {
                        node[2] = 9;
                        switch (type) {
                            case 0x22E: choice = 5; break;
                            case 0x1B7: choice = 1; break;
                            case 0x1B8: choice = 2; break;
                        }
                    }
                    break;
                case 0x9F:
                    choice = 0;
                    if (actor[5] == 5) {
                        node[2] = 0;
                    } else if (model == 0xB5) {
                        node[2] = 0x12;
                        switch (type) {
                            case 0x34: choice = 1; break;
                            case 0x35: choice = 2; break;
                            case 0x36: choice = 3; break;
                            case 0x37: choice = 4; break;
                        }
                    } else {
                        node[2] = 9;
                    }
                    break;
                case 0x9C:
                    choice = 8;
                    break;
                case 0x9D:
                    choice = 0;
                    if (actor[5] == 5) {
                        node[2] = 0;
                    } else if (model == 0x8B) {
                        node[2] = 6;
                        switch (type) {
                            case 0x13:
                            case 0x20: choice = 4; break;
                            case 0x22: choice = 3; break;
                        }
                    } else {
                        node[2] = 9;
                        switch (type) {
                            case 0x21C: choice = 1; break;
                            case 0x241: choice = 2; break;
                        }
                    }
                    break;
                case 0x9A:
                    switch (model) {
                        case 0x87:
                            node[2] = 0x12;
                            switch (type) {
                                case 1: choice = 1; break;
                                case 5: choice = 2; break;
                                default: choice = 0; break;
                            }
                            break;
                        case 0x99:
                            node[2] = 0x15;
                            switch (type) {
                                case 0x14: choice = 0x3; break;
                                case 0x15: choice = 0x4; break;
                                case 0x16: choice = 0x5; break;
                                case 0x17: choice = 0x6; break;
                                case 0x18: choice = 0x7; break;
                                case 0x1A: choice = 0x8; break;
                                case 0x1B: choice = 0x9; break;
                                case 0x1C: choice = 0xA; break;
                                case 0x1D: choice = 0xB; break;
                                case 0x1E: choice = 0xC; break;
                                case 0x1F: choice = 0xD; break;
                                case 0x20: choice = 0xE; break;
                                case 0x21: choice = 0xF; break;
                                case 0x22: choice = 0x10; break;
                                case 0x23: choice = 0x11; break;
                                default: choice = 0; break;
                            }
                            break;
                    }
                    break;
                case 0x8D:
                    switch (type) {
                        case 0x323: choice = 1; break;
                        case 0x324: choice = 2; break;
                        default: choice = 0; break;
                    }
                    break;
                case 0x8E:
                    switch (type) {
                        case 0xB4: choice = 0; break;
                        case 0xB6: choice = 1; break;
                        case 0xB5: choice = 2; break;
                        case 0xDD: choice = 3; break;
                        case 0xDE: choice = 3; break;
                        default: return 1;
                    }
                    break;
                case 0x8F:
                case 0x90:
                    switch (type) {
                        case 0xB9: choice = 0x1; break;
                        case 0xAE: choice = 0x2; break;
                        case 0xDA: choice = 0x3; break;
                        case 0x104: choice = 0x4; break;
                        case 0x107: choice = 0x5; break;
                        case 0x10B: choice = 0x6; break;
                        case 0x11E: choice = 0x7; break;
                        case 0x11F: choice = 0x8; break;
                        case 0x134: choice = 0x9; break;
                        case 0x135: choice = 0xA; break;
                        case 0x136: choice = 0xB; break;
                        case 0x13B: choice = 0xD; break;
                        case 0x13C: choice = 0xE; break;
                        case 0x145: choice = 0xF; break;
                        case 0x146: choice = 0x10; break;
                        case 0x141: choice = 0x11; break;
                        case 0x147: choice = 0x12; break;
                        case 0x14B: choice = 0x16; break;
                        case 0x14A: choice = 0x15; break;
                        case 0x149: choice = 0x14; break;
                        case 0x148: choice = 0x13; break;
                        case 0x151: choice = 0x18; break;
                        case 0x17F: choice = 0x1A; break;
                        case 0x180: choice = 0x1B; break;
                        case 0x181: choice = 0x1C; break;
                        case 0x182: choice = 0x1D; break;
                        case 0x186: choice = 0x1E; break;
                        case 0x187: choice = 0x1F; break;
                        case 0x189: choice = 0x20; break;
                        case 0x18C: choice = 0x21; break;
                        case 0x18D: choice = 0x22; break;
                        case 0x18E: choice = 0x23; break;
                        case 0x1A0: choice = 0x24; break;
                        case 0x1A3: choice = 0x25; break;
                        case 0x1B3: choice = 0x26; break;
                        case 0x1B4: choice = 0x27; break;
                        case 0x1B5: choice = 0x28; break;
                        case 0x1B6: choice = 0x29; break;
                        case 0x1B7: choice = 0x2A; break;
                        case 0x1B8: choice = 0x2B; break;
                        case 0x1BD: choice = 0x2C; break;
                        case 0x1BE: choice = 0x2D; break;
                        case 0x1BF: choice = 0x2E; break;
                        case 0x1C0: choice = 0x2F; break;
                        case 0x1C1: choice = 0x30; break;
                        case 0x1C2: choice = 0x31; break;
                        case 0x1C3: choice = 0x32; break;
                        case 0x1C4: choice = 0x33; break;
                        case 0x1C5: choice = 0x34; break;
                        case 0x1C6: choice = 0x35; break;
                        case 0x1C7: choice = 0x36; break;
                        case 0x1C8: choice = 0x37; break;
                        case 0x1C9: choice = 0x38; break;
                        case 0x1CA: choice = 0x39; break;
                        case 0x1D1: choice = 0x3A; break;
                        case 0x1D2: choice = 0x3B; break;
                        case 0x1D3: choice = 0x3C; break;
                        case 0x1D5: choice = 0x3D; break;
                        case 0x1D9: choice = 0x3E; break;
                        case 0x1DA: choice = 0x3F; break;
                        case 0x1DB: choice = 0x40; break;
                        case 0x1E3: choice = 0x41; break;
                        case 0x1E4: choice = 0x42; break;
                        case 0x1E5: choice = 0x43; break;
                        case 0x1E6: choice = 0x44; break;
                        case 0x1E7: choice = 0x45; break;
                        case 0x1E8: choice = 0x47; break;
                        case 0x1E9: choice = 0x44; break;
                        case 0x1F0: choice = 0x48; break;
                        case 0x1F1: choice = 0x49; break;
                        case 0x1F2: choice = 0x4A; break;
                        case 0x201: choice = 0x4B; break;
                        case 0x202: choice = 0x4D; break;
                        case 0x203: choice = 0x4E; break;
                        case 0x204: choice = 0x4F; break;
                        case 0x200: choice = 0x50; break;
                        case 0x205: choice = 0x51; break;
                        case 0x208: choice = 0x52; break;
                        case 0x209: choice = 0x53; break;
                        case 0x20A: choice = 0x54; break;
                        case 0x20B: choice = 0x55; break;
                        case 0x20C: choice = 0x56; break;
                        case 0x211: choice = 0x57; break;
                        case 0x212: choice = 0x58; break;
                        case 0x216: choice = 0x59; break;
                        case 0x217: choice = 0x5A; break;
                        case 0x218: choice = 0x5B; break;
                        case 0x219: choice = 0x5C; break;
                        case 0x21A: choice = 0x5D; break;
                        case 0x21B: choice = 0x5E; break;
                        case 0xA8: choice = 0x5F; break;
                        case 0x1FD: choice = 0x4C; break;
                        case 0x228: choice = 0x62; break;
                        case 0x22E: choice = 0x63; break;
                        case 0x22F: choice = 0x64; break;
                        case 0x232: choice = 0x61; break;
                        case 0x220: choice = 0x60; break;
                        case 0x23A: choice = 0x65; break;
                        case 0x23B: choice = 0x66; break;
                        case 0x24D: choice = 0x6E; break;
                        case 0x21C: choice = 0x6F; break;
                        case 0x241: choice = 0x70; break;
                        case 0x23C: choice = 0x67; break;
                        case 0x24B: choice = 0x6D; break;
                        case 0x24A: choice = 0x6C; break;
                        case 0x249: choice = 0x6B; break;
                        case 0x248: choice = 0x6A; break;
                        case 0x246: choice = 0x69; break;
                        case 0x245: choice = 0x68; break;
                        case 0x25C: choice = 0x71; break;
                        case 0x25D: choice = 0x72; break;
                        case 0x25E: choice = 0x73; break;
                        case 0x260: choice = 0x74; break;
                        case 0x266: choice = 0x77; break;
                        case 0x267: choice = 0x78; break;
                        case 0x268: choice = 0x79; break;
                        case 0x26A: choice = 0x7A; break;
                        case 0x26B: choice = 0x7B; break;
                        case 0x26C: choice = 0x7C; break;
                        case 0x26D: choice = 0x7D; break;
                        case 0x275: choice = 0x7E; break;
                        case 0x1D6: choice = 0x7F; break;
                        case 0x1D7: choice = 0x86; break;
                        case 0x1D8: choice = 0x85; break;
                        case 0x276: choice = 0x80; break;
                        case 0x277: choice = 0x81; break;
                        case 0x278: choice = 0x82; break;
                        case 0x265: choice = 0x76; break;
                        case 0x27F: choice = 0x83; break;
                        case 0x280: choice = 0x84; break;
                        case 0x281: choice = 0x87; break;
                        case 0x282: choice = 0x88; break;
                        case 0x290: choice = 0x89; break;
                        case 0x291: choice = 0x8A; break;
                        case 0x292: choice = 0x8B; break;
                        case 0x293: choice = 0x8C; break;
                        case 0x294: choice = 0x8D; break;
                        case 0x295: choice = 0x8E; break;
                        case 0x298: choice = 0x8F; break;
                        case 0x29A: choice = 0x90; break;
                        case 0x29B: choice = 0x91; break;
                        case 0x29C: choice = 0x92; break;
                        case 0x29D: choice = 0x93; break;
                        case 0x2A9: choice = 0x94; break;
                        case 0x2AA: choice = 0x95; break;
                        case 0x2AC: choice = 0x96; break;
                        case 0x2AD: choice = 0x97; break;
                        case 0x2AE: choice = 0x98; break;
                        case 0x2AF: choice = 0x99; break;
                        case 0x2B0: choice = 0x9A; break;
                        case 0x2B2: choice = 0x9B; break;
                        case 0x2B3: choice = 0x9C; break;
                        case 0x2B4: choice = 0x9D; break;
                        case 0x2B5: choice = 0x9E; break;
                        case 0x2B6: choice = 0x9F; break;
                        case 0x2B8: choice = 0xA0; break;
                        case 0x2B9: choice = 0xA1; break;
                        case 0x2BA: choice = 0xA2; break;
                        case 0x2BB: choice = 0xA3; break;
                        case 0x2BC: choice = 0xA4; break;
                        case 0x2BD: choice = 0xA5; break;
                        case 0x2BE: choice = 0xA6; break;
                        case 0x2BF: choice = 0xA7; break;
                        case 0x2C0: choice = 0xA8; break;
                        case 0x2C1: choice = 0xA9; break;
                        case 0x2C4: choice = 0xAA; break;
                        case 0x2CF: choice = 0xAB; break;
                        case 0x2DA: choice = 0xAC; break;
                        case 0x2DB: choice = 0xAD; break;
                        case 0x2DD: choice = 0xAE; break;
                        case 0x2DC: choice = 0xAF; break;
                        case 0x2D9: choice = 0xB0; break;
                        case 0x2DF: choice = 0xB1; break;
                        case 0x2E0: choice = 0xB2; break;
                        case 0x2E1: choice = 0xB3; break;
                        case 0x2E2: choice = 0xB4; break;
                        case 0x2E3: choice = 0xB5; break;
                        case 0x2EC: choice = 0xB6; break;
                        case 0x2ED: choice = 0xB7; break;
                        case 0x2EE: choice = 0xB8; break;
                        case 0x2EF: choice = 0xB9; break;
                        case 0x2F0: choice = 0xBA; break;
                        case 0x2F1: choice = 0xBB; break;
                        case 0x2F8: choice = 0xBC; break;
                        case 0x2F9: choice = 0xBD; break;
                        case 0x301: choice = 0xBE; break;
                        case 0x304: choice = 0xBF; break;
                        case 0x305: choice = 0xC0; break;
                        case 0x306: choice = 0xC1; break;
                        case 0x307: choice = 0xC2; break;
                        case 0x308: choice = 0xC3; break;
                        case 0x309: choice = 0xC4; break;
                        case 0x30A: choice = 0xC5; break;
                        case 0x30B: choice = 0xC6; break;
                        case 0x30C: choice = 0xC7; break;
                        case 0x30D: choice = 0xC8; break;
                        case 0x30E: choice = 0xC9; break;
                        case 0x30F: choice = 0xCA; break;
                        case 0x314: choice = 0xCB; break;
                        case 0x315: choice = 0xCC; break;
                        case 0x316: choice = 0xCD; break;
                        case 0x317: choice = 0xCE; break;
                        case 0x318: choice = 0xCF; break;
                        case 0x319: choice = 0xD0; break;
                        case 0x31C: choice = 0xD1; break;
                        case 0x31D: choice = 0xD2; break;
                        case 0x31E: choice = 0xD3; break;
                        case 0x320: choice = 0xD4; break;
                        case 0x31F: choice = 0xD5; break;
                        case 0x321: choice = 0xD6; break;
                        case 0x322: choice = 0xD7; break;
                        case 0x323: choice = 0xD8; break;
                        case 0x324: choice = 0xD9; break;
                        case 0x326: choice = 0xDA; break;
                        case 0x327: choice = 0xDB; break;
                        case 0x328: choice = 0xDC; break;
                        case 0x32B: choice = 0xDD; break;
                        case 0x32C: choice = 0xDE; break;
                        case 0x32D: choice = 0xDF; break;
                        case 0x32E: choice = 0xE0; break;
                        case 0x32F: choice = 0xE1; break;
                        case 0x330: choice = 0xE2; break;
                        case 0x331: choice = 0xE3; break;
                        case 0x332: choice = 0xE4; break;
                        case 0x333: choice = 0xE5; break;
                        case 0x334: choice = 0xE6; break;
                        case 0x335: choice = 0xE7; break;
                        case 0x345: choice = 0xE8; break;
                        case 0x347: choice = 0xEA; break;
                        case 0x348: choice = 0xEB; break;
                        case 0x349: choice = 0xEC; break;
                        case 0x34A: choice = 0xED; break;
                        case 0x34B: choice = 0xEE; break;
                        case 0x34C: choice = 0xEF; break;
                        case 0x34D: choice = 0xF0; break;
                        case 0x240: choice = 0xE9; break;
                        default: choice = 0; break;
                    }
                    break;
                case 0x83:
                    switch (type) {
                        case 0x5E: choice = 0; break;
                        case 0x5F:
                        case 0xFA: choice = 1; break;
                        case 0x60: choice = 2; break;
                        case 0xB3: choice = 3; break;
                        default: return 1;
                    }
                    break;
                case 0x85:
                    if (type == 0x13E) {
                        choice = 5;
                    } else if (type == 0x13F) {
                        choice = 4;
                    } else if (type == 0x7C) {
                        choice = 2;
                    } else {
                        choice = 0.0f < *(f32 *)(actor + 0x3C) ? 1 : 0;
                    }
                    break;
                case 0x88:
                    switch (type) {
                        case 0x11: choice = 0; break;
                        case 0x26: choice = 1; break;
                        default: choice = 2; break;
                    }
                    break;
                case 0x98:
                    if (model == 0x8B) {
                        node[2] = 6;
                        choice = 5;
                    } else {
                        switch (type) {
                            case 0x12C: choice = 0; break;
                            case 0x12D: choice = 3; break;
                            case 0x142: choice = 4; break;
                            case 0x12E:
                            case 0x358: choice = 2; break;
                            case 0x2AA: choice = 6; break;
                            default: return 1;
                        }
                    }
                    break;
                case 0x87:
                    switch (type) {
                        case 0x172: choice = 0; break;
                        case 0x174: choice = 2; break;
                        case 0x17A: choice = 3; break;
                        case 0x171:
                        case 0x173: choice = 1; break;
                        default: return 1;
                    }
                    break;
                case 0x89:
                    if (actor[5] == 5) {
                        choice = 3;
                        node[2] = 0;
                    } else {
                        switch (type) {
                            case 0x49: choice = 0; node[2] = 9; break;
                            case 0x47: choice = 1; node[2] = 9; break;
                            case 0x81: choice = 2; node[2] = 0x13; break;
                            default: return 1;
                        }
                    }
                    break;
                case 0x91:
                    if (actor[5] == 5) {
                        node[2] = 0;
                        choice = *(f32 *)(actor + 0x24) == 0.0f ? 3 : 0;
                    } else {
                        node[2] = 0xE;
                        switch (type) {
                            case 0x12: choice = 2; break;
                            case 0x10: choice = 1; break;
                            default: choice = 4; break;
                        }
                    }
                    break;
            }
            break;
    }
    if (choice != -1) {
        func_1503F5B8(*(u8 **)(node + 0x48), 0, choice, 0.0f, 0.0f, 1);
    }
    if (source != 0) {
        attachment = *(u8 **)(node + 0x48);
        if (choice == old_flags && *(s16 *)(source + 0x3C) == 0x3FF) {
            func_1505E060(attachment);
            attachment = *(u8 **)(node + 0x48);
        } else {
            attachment = *(u8 **)(node + 0x48);
        }
        *(f32 *)(attachment + 8) = *(f32 *)(source + 8);
        attachment = *(u8 **)(node + 0x48);
        if (copy_state != 0) {
            if (*(s8 *)(attachment + 0x39) != 0 || attachment[0x215] == 0) {
                *(s16 *)(attachment + 0x3A) = *(s16 *)(source + 0x3A);
                *(s16 *)(*(u8 **)(node + 0x48) + 0x3C) = *(s16 *)(source + 0x3C);
                attachment = *(u8 **)(node + 0x48);
            }
        }
        end_field = (f32 *)(attachment + 0x18);
        current_field = (f32 *)(attachment + 8);
        limit = *end_field - 1.0f;
        if (limit <= *current_field) {
            *current_field = limit;
        }
    }
    return 0;
}

s32 func_150331B8(u8 *node, u8 *actor) {
    u8 *source;
    u8 *attachment;
    s32 index;

    source = *(u8 **)(actor + 0x2D0);
    attachment = *(u8 **)(node + 0x48);
    if (attachment == 0) {
        return 0;
    }
    index = *(s32 *)(actor + 0x2E4) & 0xFF;
    if (index != 0xFF) {
        func_1503F5B8(attachment, 0, index, 1.0f, 0.0f, 1);
    }
    if (source != 0) {
        *(f32 *)(*(u8 **)(node + 0x48) + 8) = *(f32 *)(source + 8);
        attachment = *(u8 **)(node + 0x48);
        if (*(f32 *)(attachment + 0x18) <= *(f32 *)(attachment + 8)) {
            *(f32 *)(attachment + 8) = *(f32 *)(attachment + 0x18) - 1.0f;
        }
    }
    return 0;
}

s32 func_1503327C(u8 *node, u8 *actor) {
    u8 *attachment;

    attachment = *(u8 **)(node + 0x48);
    if (attachment == 0) {
        return 0;
    }
    if ((*(u16 *)(attachment + 4) & 0x8000) != 0x8000) {
        func_1503F5B8(attachment, 0, 0, 1.0f, 0.0f, 1);
        attachment = *(u8 **)(node + 0x48);
    }
    if (*(f32 *)(attachment + 0x18) - 1.0f <= *(f32 *)(attachment + 8)) {
        return 1;
    }
    return 0;
}

s32 func_15033328(u8 *arg0, u8 *arg1) {
    s32 result = 0;

    /* Retail swimming-attachment lifetime callback (15033328..150333A7). */
    if (D_800C35EA == 1) {
        return result;
    }
    if (arg1[0xAD] == 0 && *(f32 *)(arg1 + 0x118) < *(f32 *)(arg1 + 0x180)) {
        if (D_800BE9E4 < *(s32 *)(arg0 + 0x38)) {
            *(s32 *)(arg0 + 0x38) -= D_800BE9E4;
            return result;
        } else {
            return 1;
        }
    } else {
        *(s32 *)(arg0 + 0x38) = 30;
    }
    return result;
}

s32 func_150333A8(u8 *node, u8 *actor) {
    u8 *attached;

    if (D_800C35EA == 1) {
        return 0;
    }

    if (actor[0xAD] != 0) {
        attached = *(u8 **)(actor + 0x31C);
        if (attached != NULL) {
            attached[0x11A] = 0;
        }
        return 1;
    }

    /* The sentinel and unordered comparisons both leave the node opaque. */
    if (*(f32 *)(actor + 0x118) != D_80097B68 &&
        *(f32 *)(actor + 0x18) < *(f32 *)(actor + 0x118) + 300.0f) {
        node[3] = 0;
    } else {
        node[3] = 0xFF;
    }
    return 0;
}

s32 func_15033440(u8 *arg0, u8 *arg1) {
    switch (arg0[1]) {
        case 0x27:
        case 0x35:
            if (arg1[5] == 5) {
                arg0[2] = 0;
                *(s16 *) (arg0 + 0x22) += D_800BE9E4 * 0xAAA;
            }
            break;
        case 0x29:
            if (arg1[5] == 5) {
                arg0[2] = 0;
            }
            break;
    }
    return 0;
}

s32 func_150334B8(u8 *node, u8 *actor) {
    Gfx *commands;
    s32 remaining;
    s32 shift;
    s32 index;
    s32 first;
    s32 last;
    s32 original_s;
    s32 original_t;
    s32 span_s;
    s32 span_t;
    s32 wrapped_s;
    s32 wrapped_t;

    commands = 0;
    remaining = 0;
    shift = 0;
    if (node[1] == 0x37) {
        commands = *(Gfx **)*(u8 **)(node + 0x24);
        remaining = 4;
        shift = -100;
    }
    if (commands != 0) {
        index = 0;
        if (remaining != 0) {
            do {
                remaining--;
                while (*(s8 *)&commands[index] != (s8)G_SETTILESIZE) {
                    index++;
                }
                if (remaining != 0) {
                    index++;
                }
            } while (remaining != 0);
        }
        first = commands[index].words.w0;
        last = commands[index].words.w1;
        span_s = ((last >> 12) & 0xFFF) + 2;
        original_s = wrapped_s = ((first >> 12) & 0xFFF) + shift;
        original_t = wrapped_t = first & 0xFFF;
        if (original_s >= span_s) {
            wrapped_s = original_s - span_s;
        }
        if (wrapped_s < 0) {
            wrapped_s += span_s;
        }
        span_t = (last & 0xFFF) + 2;
        if (original_t >= span_t) {
            wrapped_t = original_t - span_t;
        }
        if (wrapped_t < 0) {
            wrapped_t += span_t;
        }
        commands[index].words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8) |
            _SHIFTL(wrapped_s, 12, 12) | (wrapped_t & 0xFFF);
    }
    return 0;
}

u8 *func_150335C8(register u8 *node, u8 *actor, s32 kind, s32 index, s32 clear_flag, s32 zero_position) {
    u8 *created;
    f32 converted[4][4];
    f32 inverse[4][4];
    f32 transform[4][4];
    f32 combined[4][4];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 angle_x;
    f32 angle_y;
    f32 angle_z;

    if (*(Mtx **)(actor + 0x1D4) == 0) {
        return 0;
    }
    created = func_15083568(actor, kind, 1.0f, 0);
    if (created != 0) {
        created[2] = index;
        *(f32 *)(created + 0x40) = *(f32 *)(node + 0x14C);
        if (clear_flag != 0) {
            created[0x16] &= ~4;
        } else {
            created[0x16] |= 4;
        }
        guMtxL2F(converted, *(Mtx **)(actor + 0x1D4) + index);
        func_15048B10(converted, inverse);
        func_150A9B0C(transform, *(f32 *)(node + 0xB8), *(f32 *)(node + 0x40),
            *(f32 *)(node + 0xC4), *(f32 *)(node + 0x14C), *(f32 *)(node + 0x150),
            *(f32 *)(node + 0x14C));
        transform[3][0] = *(f32 *)(node + 0x14);
        transform[3][1] = *(f32 *)(node + 0x18);
        transform[3][2] = *(f32 *)(node + 0x1C);
        transform[0][3] = 0.0f;
        transform[1][3] = 0.0f;
        transform[2][3] = 0.0f;
        transform[3][3] = 1.0f;
        func_150A7A48(transform, inverse, combined);
        func_1503E5F8(combined, &position_x, &position_y, &position_z,
            &angle_x, &angle_y, &angle_z, &scale_x, &scale_y, &scale_z);
        if (zero_position != 0) {
            position_z = 0.0f;
            position_y = 0.0f;
            position_x = 0.0f;
        }
        func_15030D54(created, position_x, position_y, position_z, angle_x, angle_y, angle_z);
        return created;
    }
    return 0;
}

s32 func_1503378C(u8 *arg0, u8 *arg1) {
    u16 temp_v0 = *(u16 *)(arg1 + 0x84);

    if (arg0[1] == 0x11) {
        if ((temp_v0 == 0x3E) || (temp_v0 == 0x3D) ||
                (temp_v0 == 0x41) || (temp_v0 == 0xD9) ||
                (temp_v0 == 0x138) || (temp_v0 == 0x139)) {
            return 0;
        }
    }
    return 1;
}

s32 func_150337E4(u8 *node, u8 *actor) {
    *(s32 *)(node + 0x38) += D_800BE9E4;
    if (*(s32 *)(node + 0x38) >= 0x10) {
        *(s32 *)(node + 0x38) = 0;
        *(s32 *)(node + 0x3C) ^= 1;
    }
    *(s16 *)(node + 0x18) = D_800902FC[*(s32 *)(node + 0x3C)];
    return 0;
}

s32 func_15033838(u8 *node, u8 *actor) {
    s32 valid;
    s32 mode;
    u8 *attached;

    valid = 0;
    if (node[6] == 0x16) {
        mode = 4;
        if (*(u16 *)(actor + 0x84) == 0x165) {
            valid = 1;
        }
    } else if (node[6] == 0x89) {
        mode = 6;
        if (*(u16 *)(actor + 0x84) == 0x221 ||
            *(u16 *)(actor + 0x84) == 0x223 ||
            *(u16 *)(actor + 0x84) == 0x31B) {
            if ((*(u8 **)(actor + 0x31C))[0x198] == 2) {
                valid = 1;
            }
        }
    } else {
        mode = 5;
        if (*(u16 *)(actor + 0x84) == 0x157) {
            valid = 1;
        }
    }
    if (*(s32 *)(node + 0x38) == 0) {
        if (valid != 0) {
            attached = *(u8 **)(actor + 0x31C);
            if ((attached[0x197] != 0 || mode == 6) &&
                (*(u16 *)(attached + 0x8A) & 0x2000) == 0x2000 &&
                *(u16 *)(attached + 0x19E) == 0) {
                *(s32 *)(node + 0x38) = 1;
                func_151026BC(actor, -1, mode, 1, 255, 1);
            }
        }
    } else {
        if (valid != 0) {
            attached = *(u8 **)(actor + 0x31C);
            if ((*(u16 *)(attached + 0x8A) & 0x2000) != 0) {
                if (attached[0x197] != 0) {
                    goto done;
                }
                if (mode == 6) {
                    goto done;
                }
            }
        }
        *(s32 *)(node + 0x38) = 0;
        func_151027E8(actor);
    }
done:
    return 0;
}

s32 func_150339C8(u8 *node, u8 *actor) {
    func_150334B8(node, actor);
    if (D_800C35EA != 1) {
        if (D_800BEA0C != 0) {
            if (*(u32 *)(node + 0x3C) != 0) {
                func_1000FD38(func_15033BDC, node, actor);
            }
            *(u32 *)(node + 0x3C) = 0;
        } else if (*(u32 *)(node + 0x3C) == 0) {
            *(u32 *)(node + 0x3C) = func_1000FA64(0x448,
                (s16)*(f32 *)(actor + 0x14), (s16)*(f32 *)(actor + 0x18),
                (s16)*(f32 *)(actor + 0x1C), 32000, 1000, 500,
                (s32)func_15033BDC, node, (s32)actor, 0, 0) | 0x80000000;
        }
    }
    return 0;
}

s32 func_15033AD8(u8 *node, u8 *actor) {
    if (D_800BE616 != 0) {
        func_1508B20C(*(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18),
            *(f32 *)(actor + 0x1C), 900.0f);
    }
    if (*(s32 *)(node + 0x38) == 0) {
        if (*(s32 *)(node + 0x3C) < 30) {
            *(s32 *)(node + 0x3C) += D_800BE9E4;
        } else {
            *(s32 *)(node + 0x3C) = func_1000FA64(0x513,
                (s16)*(f32 *)(actor + 0x14), (s16)*(f32 *)(actor + 0x18),
                (s16)*(f32 *)(actor + 0x1C), 32000, 1000, 500,
                (s32)func_15033BDC, node, (s32)actor, 0, 0);
            *(s32 *)(node + 0x38) = 0x513;
        }
    }
    return 0;
}

s32 func_15033BDC(u8 *packet, s32 *value, s32 *volume, s32 *pan,
    s32 *cents, s32 *fx, u16 *sound) {
    u8 *node;
    u8 *actor;
    u8 *state;
    s32 soundId;
    s32 cached;

    node = *(u8 **)(packet + 0x18);
    actor = *(u8 **)(packet + 0x1C);
    if ((node != 0) && (actor != 0) && (*(s32 *)actor != 0)) {
        *(s16 *)(packet + 2) = (s16)*(f32 *)(actor + 0x14);
        *(s16 *)(packet + 4) = (s16)*(f32 *)(actor + 0x18);
        *(s16 *)(packet + 6) = (s16)*(f32 *)(actor + 0x1C);
        if (*volume != 0) {
            if (node[1] == 0x37) {
                cached = *(s32 *)(node + 0x38);
                soundId = -1;
                if ((cached & 0xFFFF) != *(u16 *)(actor + 0x84)) {
                    if (*(u16 *)(actor + 0x84) == 0x15F) {
                        soundId = (func_150ADA20() & 3) + 0x444;
                    }
                }
                if (soundId != -1) {
                    func_10010FFC(0, soundId, 24000, 0, 0, actor);
                }
                *(s32 *)(node + 0x38) = *(u16 *)(actor + 0x84);
                /* Keep the result local to this exit for the retail return schedule. */
                {
                    s32 status = 0;
                    return status;
                }
            } else {
                state = *(u8 **)(actor + 0x31C);
                if ((state != 0) && (*(u16 *)(state + 0x19C) < 120) &&
                    (*(s32 *)(node + 0x38) == 0x513)) {
                    *(s32 *)(node + 0x38) = 0x3A1;
                    *(s32 *)(node + 0x3C) = func_1000FA64(0x3A1,
                        (s16)*(f32 *)(actor + 0x14), (s16)*(f32 *)(actor + 0x18),
                        (s16)*(f32 *)(actor + 0x1C), 32000, 1000, 500,
                        (s32)func_15033BDC, node, (s32)actor, 0, 0);
                    return 1;
                }
                return 0;
            }
        } else if (node[1] == 0x37) {
            if (*(u16 *)(packet + 0x24) != 0) {
                func_100111C8(*(u16 *)(packet + 0x24));
                *(u16 *)(packet + 0x24) = 0;
            }
            *sound = 0;
            return 0;
        }
    }
    return 1;
}

s32 func_15033E00(u8 *node, u8 *actor) {
    if (actor[5] == 3) {
        return 1;
    }
    return 0;
}

s32 func_15033E28(u8 *actor, u8 **output) {
    u8 *node;
    u8 *next;
    s32 count;

    next = D_800C3EE0;
    count = 0;
    if (next == 0) {
        return 0;
    }
    for (node = next; node != 0; node = next) {
        next = *(u8 **)(node + 0x54);
        if (actor[0x3B] == node[0]) {
            output[count] = node;
            count++;
        }
    }
    return count;
}

s32 func_15033E84(u8 *arg0) {
    u8 *node = D_800C3EE0;

    if (node != 0) {
        u8 type = arg0[0x3B];
        u8 *next;

        do {
            next = *(u8 **) (node + 0x54);

            if (type == node[0]) {
                return (s32) node;
            }
        } while ((node = next) != 0);
    }
    return 0;
}

void func_15033EC4(s32 first, s32 second) {
    u8 *node;
    u8 *next;
    s32 group;
    s32 firstKey;

    firstKey = first;
    node = D_800C3EE0;
    while (node != 0) {
        next = *(u8 **)(node + 0x54);
        group = node[0];
        if (firstKey == group) {
            node[0] = second;
        } else if (second == group) {
            node[0] = firstKey;
        }
        node = next;
    }
}

s32 func_15033F0C(u8 *arg0, u8 *arg1) {
    u8 *ptr;

    if (D_800C35EA == 1) {
        return 0;
    }
    ptr = *(u8 **) (arg1 + 0x31C);
    if (ptr != 0) {
        if (ptr[0x78] != 9) {
            if (ptr[0x11A] != 3) {
                ptr[0x11A] = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_15033F70(u8 *arg0, u8 *arg1) {
    u8 *ptr;

    if (D_800C35EA == 1) {
        return 0;
    }
    ptr = *(u8 **) (arg1 + 0x31C);
    if (ptr != 0) {
        u8 type = ptr[0x78];

        if ((type != 0xC) && (type != 0x16)) {
            if (ptr[0x11A] != 3) {
                ptr[0x11A] = 0;
                return 1;
            }
        }
    }
    return 0;
}
