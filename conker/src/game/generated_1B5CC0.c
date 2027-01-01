#include <ultra64.h>
typedef struct {
    u8 retained0, stride, count, step;
    u32 retained4;
    Mtx *records;
    u32 retainedC;
    u8 *descriptor;
} DescriptorDraw151897A4;
extern u8 D_800BE9C0;
Gfx *func_151137D4(Gfx *, u8 *, Mtx *, s32, s32, s32);

typedef struct KeyedNode15188AD0 {
    u8 opaque[8];
    s32 *payload;
    struct KeyedNode15188AD0 *next;
    s32 key;
} KeyedNode15188AD0;
void func_100043B4(s32 *, u32);
void func_10004074(void *);

typedef struct ListNode15188A58 ListNode15188A58;

struct ListNode15188A58 {
    u8 active, kind, cleared, opacity;
    u8 mode, retained05;
    s16 timer;
    u8 *buffer;
    ListNode15188A58 *next;
    s32 key;
};
extern ListNode15188A58 *D_800DF7C8;
extern ListNode15188A58 *D_800DF7CC;
s32 allocate_memory(s32, s32, s32, s32);
void func_15188A58(ListNode15188A58 *, ListNode15188A58 **);
typedef struct { ListNode15188A58 prefix; u32 cleared14; } OwnerBufferNode15188810;
s32 func_1502DB20(s32);

/* Extend an owner timer, or allocate and append its cleared record buffer. */
void func_15188810(u8 *owner, s32 timer, s32 mode) {
    ListNode15188A58 *node = D_800DF7C8;
    s32 key = (s32)owner;
    u32 count;
    s32 size;
    u8 *buffer;

    if (node != NULL) {
        do {
            if (key == node->key) {
                if (node->timer < timer) {
                    node->timer = timer;
                }
                node->mode = mode;
                return;
            }
            node = node->next;
        } while (node != NULL);
    }
    node = (ListNode15188A58 *)allocate_memory(sizeof(OwnerBufferNode15188810), 1, 0, 0);
    if (node == NULL) {
        return;
    }
    count = func_1502DB20(owner[4]);
    if (count == 0) {
        func_10004074(node);
        return;
    }
    size = (count * 3) << 7;
    buffer = (u8 *)allocate_memory(size, 1, 1, 1);
    if (buffer == NULL) {
        func_10004074(node);
        return;
    }
    node->active = 0;
    node->kind = 3;
    node->cleared = 0;
    node->opacity = 20;
    node->mode = mode;
    node->timer = timer;
    node->buffer = buffer;
    node->key = key;
    ((OwnerBufferNode15188810 *)node)->cleared14 = 0;
    bzero(buffer, size);
    func_15188A58(node, &D_800DF7C8);
}

/* Extend the first matching timer, or allocate and append its cleared buffer. */
void func_1518894C(s32 key, s32 timer, s32 mode) {
    ListNode15188A58 *node = D_800DF7CC;
    u8 *buffer;

    if (node != NULL) {
        do {
            if (key == node->key) {
                if (node->timer < timer) {
                    node->timer = timer;
                }
                node->mode = mode;
                return;
            }
            node = node->next;
        } while (node != NULL);
    }
    node = (ListNode15188A58 *)allocate_memory(sizeof(*node), 1, 0, 0);
    if (node == NULL) {
        return;
    }
    buffer = (u8 *)allocate_memory(0x180, 1, 1, 0);
    if (buffer == NULL) {
        func_10004074(node);
        return;
    }
    node->active = 1;
    node->kind = 3;
    node->cleared = 0;
    node->opacity = 20;
    node->mode = mode;
    node->timer = timer;
    node->buffer = buffer;
    node->key = key;
    bzero(buffer, 0x180);
    func_15188A58(node, &D_800DF7CC);
}

/* Append to the owner or keyed buffer list, replacing the head only when empty. */
void func_15188A58(ListNode15188A58 *node, ListNode15188A58 **head) {
    ListNode15188A58 *first;
    ListNode15188A58 *tail;
    ListNode15188A58 *next;

    node->next = NULL;
    first = *head;
    if (first != NULL) {
        tail = first;
        while ((next = tail->next) != NULL) {
            tail = next;
        }
        tail->next = node;
    } else {
        *head = node;
    }
}

void func_15188A9C(s32 arg0) {
    u8 *ptr = (u8 *)D_800DF7C8;

    if (ptr != 0) {
        do {
            if (arg0 == *(s32 *) (ptr + 0x10)) {
                *(u16 *) (ptr + 6) = 0;
            }
            ptr = *(u8 **) (ptr + 0xC);
        } while (ptr != 0);
    }
}

/* Unlink keyed nodes, mark their payload blocks, and free the removed nodes. */
void func_15188AD0(s32 key) {
    KeyedNode15188AD0 *next;
    KeyedNode15188AD0 *node = (KeyedNode15188AD0 *)D_800DF7C8;
    KeyedNode15188AD0 *previous = NULL;

    while (node != NULL) {
        next = node->next;
        if (key == node->key) {
            if (previous == NULL) {
                D_800DF7C8 = (ListNode15188A58 *)next;
            } else {
                previous->next = next;
            }
            func_100043B4(node->payload, 2);
            func_10004074(node);
        } else {
            previous = node;
        }
        node = next;
    }
}

extern s32 D_800BE9E4;
extern void (*D_8008D580[])(ListNode15188A58 *);
extern void (*D_8008D588[])(ListNode15188A58 *);

void func_15188B74(s32 list) {
    ListNode15188A58 **head = (ListNode15188A58 **)((u8 *)&D_800DF7C8 + (u32)list * 4);
    ListNode15188A58 *node = *head;
    ListNode15188A58 *previous = NULL;
    ListNode15188A58 *next;
    /* Cache next before callbacks; an already invisible expired node is skipped. */
    s32 opacity;

    if (node != NULL) {
        do {
            next = node->next;
            if (node->timer != 0) {
                node->timer -= D_800BE9E4;
            }
            if (node->timer < 0) {
                node->timer = 0;
            }
            D_8008D580[node->active](node);
            opacity = node->opacity;
            if (node->timer != 0) {
                if (opacity != 255) {
                    opacity += D_800BE9E4 * 16;
                    if (opacity >= 256) {
                        opacity = 255;
                    }
                    node->opacity = opacity;
                }
                previous = node;
            } else if (opacity != 0) {
                opacity = opacity - D_800BE9E4 * 8;
                if (opacity < 0) {
                    opacity = 0;
                }
                if (opacity == 0) {
                    if (previous == NULL) {
                        *head = next;
                    } else {
                        previous->next = next;
                    }
                    D_8008D588[node->active](node);
                    func_10004074(node);
                } else {
                    node->opacity = opacity;
                    previous = node;
                }
            }
            node = next;
        } while (next != NULL);
    }
}

extern Mtx D_80089470;
typedef Gfx *(*ListDraw15188D00)(Gfx *, ListNode15188A58 *, s16);
extern ListDraw15188D00 D_8008D590[];

/* Set display-list state and draw each node in the selected list. */
Gfx *func_15188D00(Gfx *commands, s32 list, s16 view) {
    ListNode15188A58 *node = *(ListNode15188A58 **)((u8 *)&D_800DF7C8 + (u32)list * 4);
    if (node == NULL) {
        return commands;
    }
    {
        gSPMatrix(commands++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPSetGeometryMode(commands++, 0x00200004);
        gSPClearGeometryMode(commands++, 0x00110000);
        gDPPipeSync(commands++);
        gDPSetAlphaCompare(commands++, G_AC_NONE);
        gDPSetConvert(commands++, 0, 0, 0, 0, 0, 255);
        if (node != NULL) {
            do {
                commands = D_8008D590[node->active](commands, node, view);
                node = node->next;
            } while (node != NULL);
        }
    }
    return commands;
}

/* Shift cached matrix history, then capture the owner's newest matrices. */
void func_15188E48(DescriptorDraw151897A4 *record) {
    s32 snapshots = record->stride;
    s32 matrices = func_1502DB20(record->descriptor[4]);
    u32 span = matrices * snapshots;
    u32 page = D_800BE9C0;
    u32 currentPage = page * span;
    u32 otherPage = (page ^ 1) * span;
    s32 previous = 0;
    s32 index = 1;
    Mtx *source;
    Mtx *destination;

    if (snapshots > 0) {
        do {
            if (snapshots == index) {
                source = *(Mtx **)(record->descriptor + 0x1D4);
                if (source == NULL) {
                    record->count = 0;
                    return;
                }
                destination = record->records + (previous * matrices + currentPage);
            } else {
                source = record->records + (index * matrices + otherPage);
                destination = record->records + (previous * matrices + currentPage);
            }
            bcopy(source, destination, (u32)matrices << 6);
            previous = index;
            index++;
        } while (previous != snapshots);
    }
    if (record->count != record->stride) {
        record->count++;
    }
}

typedef struct { u16 identity, retained; } MatrixDescriptorIndex15188F84;
extern MatrixDescriptorIndex15188F84 **D_80089240[];
extern Mtx **D_80089250[];
extern u16 D_800DBEE8[];
extern u8 *D_800DBEF4;

/* Shift matrix history and capture the current descriptor's newest matrix.
 * For these nodes, kind is the history depth and cleared is the filled count. */
void func_15188F84(register ListNode15188A58 *record) {
    register s32 snapshots = record->kind;
    ListNode15188A58 *entry = record;
    s32 initial = D_800BE9C0 * entry->kind;
    s32 other = (D_800BE9C0 ^ 1) * entry->kind;
    s32 group = 0;
    s32 index = 0;
    s32 next;
    s32 current;
    MatrixDescriptorIndex15188F84 *entries;
    Mtx *last;
    Mtx *source;
    u8 *destination;
    Mtx *buffer;
    u8 *descriptors;

    if (D_800DBEE8[group] > 0) {
        descriptors = D_800DBEF4;
        entries = *D_80089240[0];
        do {
            if (entries->identity * 0xA0 + descriptors == (u8 *)entry->key) {
                break;
            }
            index++;
            entries++;
        } while (index < D_800DBEE8[group]);
    }
    if (index == D_800DBEE8[group]) {
        entry->cleared = 0;
        return;
    }
    last = *D_80089250[D_800BE9C0] + (*D_80089240[0])[index].identity;
    index = 0;
    current = initial;
    if (snapshots > 0) {
        do {
            next = index + 1;
            if (snapshots == next) {
                source = last;
                buffer = (Mtx *)entry->buffer;
            } else {
                buffer = (Mtx *)entry->buffer;
                source = (Mtx *)((u8 *)buffer + ((index + other + 1) << 6));
            }
            /* Shift the previous bank forward and append the live matrix. */
            destination = (u8 *)buffer + (current << 6);
            bcopy(source, destination, 64);
            index = next;
            current++;
        } while (index != snapshots);
    }
    if (entry->cleared != entry->kind) {
        entry->cleared++;
    }
}


f32 sqrtf(f32);

/* The low half is signed here, including when its top bit is set. */
#define TRAIL_COORD(m, i) ((f32)(s32)(((u32)((s16 *)(m))[12 + (i)] << 16) + (u32)((s16 *)(m))[28 + (i)]) * (1.0f / 65536.0f))

/* Walk newest to oldest, limiting the gap to the next snapshot. */
void func_15189118(s32 list) {
#if defined(__sgi) && !defined(__GNUC__)
    ListNode15188A58 *node = *(ListNode15188A58 **)((u8 *)&D_800DF7C8 + (u32)list * 4);
#else
    /* The adjacent retail heads are separate globals on the host. */
    ListNode15188A58 *node = list ? D_800DF7CC : D_800DF7C8;
#endif
    s32 stride, count, start, frame, i;
    Mtx *dst, *src, *live;
    f32 limit, factor, distance;
    f32 x, y, z, u, v, w, dx, dy, dz;

    while (node) {
        if (node->mode) {
            stride = node->kind;
            count = func_1502DB20(((u8 *)node->key)[4]);
            start = D_800BE9C0 * count * stride;
            limit = (u32)node->mode;
            for (frame = node->cleared - 1; frame >= 0; frame--) {
                dst = (Mtx *)node->buffer + (frame * count + start);
                if (frame + 1 == node->cleared) {
                    /* The newest frame follows the live pose. */
                    live = *(Mtx **)(node->key + 0x1D4);
                    if (!live) {
                        node->cleared = 0;
                        break;
                    }
                    src = live;
                } else {
                    src = (Mtx *)node->buffer + ((frame + 1) * count + start);
                }
                x = TRAIL_COORD(dst, 0);
                y = TRAIL_COORD(dst, 1);
                z = TRAIL_COORD(dst, 2);
                u = TRAIL_COORD(src, 0);
                v = TRAIL_COORD(src, 1);
                w = TRAIL_COORD(src, 2);
                dx = x - u;
                dy = y - v;
                dz = z - w;
                distance = sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance > limit) {
                    if (distance == 0.0f) continue;
                    factor = limit / distance;
                    /* Use the first matrix distance for the entire pose. */
                    for (i = 0; i < count; i++) {
                        x = TRAIL_COORD(dst, 0);
                        y = TRAIL_COORD(dst, 1);
                        z = TRAIL_COORD(dst, 2);
                        u = TRAIL_COORD(src, 0);
                        v = TRAIL_COORD(src, 1);
                        w = TRAIL_COORD(src, 2);
                        dx = x - u;
                        dx *= factor;
                        x = dx + u;
                        dy = y - v;
                        dy *= factor;
                        y = dy + v;
                        dz = z - w;
                        dz *= factor;
                        z = dz + w;
                        ((s16 *)dst)[12] = (s32)x;
                        ((s16 *)dst)[13] = (s32)y;
                        ((s16 *)dst)[14] = (s32)z;
                        ((s16 *)dst)[28] = 0;
                        ((s16 *)dst)[29] = 0;
                        ((s16 *)dst)[30] = 0;
                        dst++;
                        src++;
                    }
                }
            }
        }
        node = node->next;
    }
}

#undef TRAIL_COORD

s32 func_151895A4(u8 *arg0) {
    u8 *temp_a2 = arg0;

    func_100043B4(*(s32 **)(temp_a2 + 8), 2);
}

s32 func_151895CC(u8 *arg0) {
    u8 *temp_a2 = arg0;

    func_100043B4(*(s32 **)(temp_a2 + 8), 2);
}

extern u8 D_800CC2D0[];
extern Mtx *D_800DF7C0;
extern u8 D_800DF7C4;
s32 func_150849CC(u8 *, s32 *);
s32 func_1503DA9C(u8 *, s32, s32, s32);
Gfx *func_1502C974(Gfx *, s32, s32, s32, s32);

/* Draw the owner's matrix history with a temporary actor-state override. */
Gfx *func_151895F4(Gfx *cursor, ListNode15188A58 *draw, s16 view) {
    s32 index;
    s32 opacity;
    s32 count;
    s32 increment;
    Gfx *next;
    u8 step;
    u32 stride;
    s32 matrices;
    s32 actorIndex;
    s32 savedFlags;
    s32 resolved;
    s32 result;
    s32 initialCount;
    u32 matrixIndex;
    u32 start;

    initialCount = draw->cleared;
    if (initialCount == 0) {
        return cursor;
    }
    result = func_150849CC(((u8 *)draw->key), &resolved);
    func_1503DA9C(((u8 *)draw->key), result, resolved, 1);
    stride = draw->kind;
    step = draw->opacity;
    matrices = func_1502DB20(((u8 *)draw->key)[4]);
    matrixIndex = D_800BE9C0 * (u32)matrices;
    start = matrixIndex * stride;
    actorIndex = (s32)((u32)((u8 *)draw->key) - (u32)D_800CC2D0) / 0x32C;
    count = draw->cleared;
    if (actorIndex >= 0 && actorIndex < 25) {
        savedFlags = *(s32 *)(((u8 *)draw->key) + 0x94);
        opacity = step * 96;
        *(s32 *)(((u8 *)draw->key) + 0x94) = ((OwnerBufferNode15188810 *)draw)->cleared14;
        index = 0;
        increment = step << 5;
        if (count > 0) {
            matrixIndex = start;
            do {
                D_800DF7C0 = (Mtx *)((u8 *)draw->buffer + (matrixIndex << 6));
                D_800DF7C4 = opacity >> 8;
                next = func_1502C974(cursor, actorIndex, view, 4, 1);
                index++;
                opacity += increment;
                matrixIndex += matrices;
#if defined(__sgi) && !defined(__GNUC__)
                /* Advance the history index before adopting the returned cursor. */
advanceHistoryCursor: ;
#endif
                cursor = next;
            } while (index != count);
        }
        *(s32 *)(((u8 *)draw->key) + 0x94) = savedFlags;
    }
    return cursor;
}

/* Draw matrix records with a temporary opacity ramp, then restore opacity. */
Gfx *func_151897A4(Gfx *cursor, DescriptorDraw151897A4 *draw, s16 viewIndex) {
    s32 index;
    s32 opacity;
    u32 current;
    s32 count;
    s32 increment;
    Gfx *next;
    s32 step;
    s32 start;
    s32 savedOpacity;
    s32 initialCount;

    initialCount = draw->count;
    if (initialCount == 0) {
        return cursor;
    }
    start = draw->stride;
    index = 0;
    start = D_800BE9C0 * start;
    step = draw->step;
    opacity = step * 96;
    savedOpacity = draw->descriptor[0x8A];
    current = start;
    /* Keep the loop setup in a separate IDO block with a word-sized count. */
    goto prepareBatch;
prepareBatch:
    increment = step << 5;
    count = (u32)initialCount & ~0U;
    if (count > 0) {
        do {
            draw->descriptor[0x8A] = opacity >> 8;
            next = func_151137D4(cursor, draw->descriptor,
                                (Mtx *)((u8 *)draw->records + (current << 6)), viewIndex, 0, 0);
            index++;
            opacity += increment;
            current++;
            cursor = next;
        } while (index != count);
    }
    draw->descriptor[0x8A] = savedOpacity;
    return cursor;
}

void func_151898C0(s32 arg0, s32 arg1) {
    u8 *ptr = (u8 *)D_800DF7C8;

    if (ptr != 0) {
        do {
            if (arg0 == *(s32 *) (ptr + 0x10)) {
                *(s32 *) (ptr + 0x14) = arg1;
                return;
            }
            ptr = *(u8 **) (ptr + 0xC);
        } while (ptr != 0);
    }
}
