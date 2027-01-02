#include <ultra64.h>
extern u8 *D_800DBFF0;
extern s32 D_800DBDC0, D_800DBDC4;
extern u8 *D_800DBDC8;
extern f32 D_800DBDCC, D_800DBDD0;
extern s16 D_800DBE30[];
extern s32 D_800BE9F0;
u8 *func_1510FD20(s32, s32);
s32 func_1510FE30(u8 *);
void func_150A6760(s32);
void func_150F33F8(s32);

typedef struct { u8 bytes[0x9A0]; } ViewRecord;

/* Publish view coordinates and refresh its leaf/category state. */

extern f32 D_800A2D9C;
f32 sqrtf(f32);
s32 func_1510E388(void *, void *, f32 *, f32 *);
void func_150AD8B0(f32 *, f32 *, f32 *);

/* Non-matching placeholders for the text-only asm slice asm/13BB20.s. */

extern u8 *D_800DBE48;
extern f32 D_800A2D50;
extern f32 D_800A2D54;
extern f32 D_800A2D58;
extern f32 D_800A2D5C;
void func_150A49F4(s32 context);
typedef struct { u32 offset[3]; } GroundTriangle1510;
typedef struct {
    s32 height;
    GroundTriangle1510 *triangle;
    u8 *vertices;
    s32 owner;
} GroundEntry1510;
typedef struct {
    u8 pad00[0x40];
    s32 surface;
    s32 *surfaces;
    u8 pad48[7], flags, pad50[8];
    u16 first;
    u8 pad5A[0x46];
} GroundGroup1510;
typedef struct {
    u8 pad00[0xF8];
    u32 flags;
    u8 padFC[0x80];
    f32 ceiling;
    u8 pad180[0x1E];
    s16 triangle;
    u16 group;
    u8 pad1A2[0xD2];
    u8 contact, pad275[0xB7];
} GroundActor1510;

void func_1510E950(GroundTriangle1510 **volatile, s16 *, s16 *, f32 *, f32 *, s32 *, s16 *,
                   f32, f32, f32, f32, u16, GroundActor1510 *, f32, f32, s32);

/* Test the Y orientation of a triangle addressed by packed vertex offsets. */
s32 func_1510E670(s32 index) {
    extern s32 D_800D3300[];
    s16 *first, *second, *third;
    u32 *offsets;
    u8 *vertices;
    f32 edgeA[3], edgeB[3], normal[3];
    f32 normalY;
    struct TriangleEntry1510E670 {
        s32 unused;
        u32 *offsets;
        u8 *vertices;
        s32 unusedC;
    };

    offsets = ((struct TriangleEntry1510E670 *)D_800D3300)[index].offsets;
    vertices = ((struct TriangleEntry1510E670 *)D_800D3300)[index].vertices;
    if (offsets != NULL) {
        first = (s16 *)(vertices + offsets[0]);
        second = (s16 *)(vertices + offsets[1]);
        third = (s16 *)(vertices + offsets[2]);
        edgeA[0] = second[0] - first[0];
        edgeA[1] = second[1] - first[1];
        edgeA[2] = second[2] - first[2];
        edgeB[0] = third[0] - first[0];
        edgeB[1] = third[1] - first[1];
        edgeB[2] = third[2] - first[2];
        func_150AD8B0(edgeA, edgeB, normal);
        /* A horizontal normal passes. Only a negative Y component fails. */
        normalY = normal[1];
        if (normalY < 0.0f) {
            return 0;
        } else {
            return 1;
        }
    }
    return 0;
}

void func_1510E7A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11,
                   f32 arg12, f32 arg13) {
    func_1510E950((GroundTriangle1510 **)arg0, (s16 *)arg1, NULL, (f32 *)arg2, (f32 *)arg3,
                  (s32 *)arg4, (s16 *)arg5, arg6, arg7, arg8,
                  arg9, arg10, (GroundActor1510 *)arg11, arg12, arg13, 0);
}

void func_1510E82C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11) {
    func_1510E950((GroundTriangle1510 **)arg0, (s16 *)arg1, NULL, (f32 *)arg2, (f32 *)arg3,
                  (s32 *)arg4, (s16 *)arg5, arg6, arg7, arg8,
                  arg9, arg10, (GroundActor1510 *)arg11, D_800A2D50, D_800A2D54, 0);
}

void func_1510E8BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11,
                   f32 arg12, f32 arg13, s32 arg14) {
    func_1510E950((GroundTriangle1510 **)arg0, (s16 *)arg1, NULL, (f32 *)arg2, (f32 *)arg3,
                  (s32 *)arg4, (s16 *)arg5, arg6, arg7, arg8,
                  arg9, arg10, (GroundActor1510 *)arg11, D_800A2D58, D_800A2D5C, arg14);
}

extern s32 D_800D3300[], D_800D330C[][4];
extern u8 D_80089120[], D_800D37E0[], D_800D3830[];
extern f32 D_800DBE54, D_800DBE58, D_800DBE64, D_800DBE68, D_800DBE6C, D_800DBE70;
extern u16 D_800DBE60;
extern GroundTriangle1510 *D_800DBE3C, *D_800C6070[];
extern s32 *D_800DBE5C;
extern GroundGroup1510 *D_800DBEF4;
extern u32 *D_800DBF94;
extern GroundActor1510 D_800CC2D0[];
extern u8 D_800CC2D4[];
extern f32 D_800A2D60, D_800A2D64, D_800A2D78, D_800A2D7C, D_800A2D80;
extern f32 D_800A2D84, D_800A2D88, D_800A2D8C, D_800A2D90, D_800A2D94;
void func_1510F800(s32);
s32 func_150A6568(s32, s32, s32 *, s32, s32, s32, s32, s32);
void func_150A44F0(s32, void *, s32);
s32 func_150A43E0(s32, s32, s32, void *);
s32 func_150A4FA0(s32, s32);
s32 func_150A3A70(s32, s32);

#define GROUND_HITS ((GroundEntry1510 *)D_800D3300)

/* Select a floor and the nearest downward-facing ceiling across enabled layers. */
void func_1510E950(GroundTriangle1510 **volatile triangle, s16 *vertices, s16 *otherVertices,
                   f32 *floor, f32 *otherHeight, s32 *surface, s16 *layer,
                   f32 x, f32 y, f32 z, f32 reference, u16 selector,
                   GroundActor1510 *actor, f32 low, f32 high, s32 skipFallback) {
    s32 i, best, count, first, pass, found, bestLayer, check = 0, total = 0;
    f32 height, bestHeight, limit;
    GroundTriangle1510 *selected = NULL;
    u8 *otherBase, *base;
    s32 layers, index;
    u32 *offsets;
    s16 *dest, *point;
    s32 contact, localSurface;
    s32 intX, intZ, ceilingSurface = 0;
    f32 minimum, ceiling, other;
    s32 fallbackIndex, fallbackLayer, fallback, allowFallback;
    s32 padC4;
    f32 step;
    s32 primary, secondary, otherBest;
    s32 padding[5];
    GroundGroup1510 *group;
    GroundTriangle1510 **outTriangle;

    if ((outTriangle = triangle) != NULL) *outTriangle = NULL;
    step = actor ? D_800DBE64 : 50.0f;
    minimum = D_800A2D60;
    D_800DBE68 = x;
    D_800DBE6C = y;
    D_800DBE70 = z;
    fallback = 0;
    *floor = minimum;
    if (!surface) {
        localSurface = 0;
        surface = &localSurface;
    }
    ceiling = D_800A2D64;
    D_800DBE54 = minimum;
    contact = 0;
    D_800DBE60 = 0;
    if (actor) actor->triangle = 0;
    layers = 4;
    first = 1;
    allowFallback = 1;
    if (otherHeight) *otherHeight = minimum;
    for (pass = 0; pass != layers; pass++) {
        if (D_80089120[pass] != 1) continue;
        if (pass == 3 && actor && (actor->flags & 0x200)) continue;
        intX = x;
        intZ = z;
        i = 0;
        found = 0;
        func_1510F800(pass);
        if (pass == 2) {
            /* Read the secondary list before the primary query reuses the hit buffer. */
            primary = func_150A6568((s16)intX, (s16)intZ, &secondary, selector, intX, intZ, (s32)low, (s32)high);
            func_150A44F0(primary, D_800D37E0, 0);
            if (otherHeight) {
                func_150A44F0(secondary, D_800D3830, 0);
                count = func_150A43E0(intX, intZ, secondary, D_800D3830);
                otherBest = 0;
                minimum = D_800A2D78;
                if (count) {
                    other = minimum;
                    for (i = 0; i < count; i++) {
                        height = GROUND_HITS[i].height * (1.0f / 256.0f);
                        if (height > other && height < ceiling) {
                            otherBest = i;
                            other = height;
                        }
                    }
                    i = 0;
                    *otherHeight = other;
                }
                if (*otherHeight != minimum && otherVertices) {
                    offsets = GROUND_HITS[otherBest].triangle->offset;
                    otherBase = GROUND_HITS[otherBest].vertices;
                    dest = otherVertices;
                    for (; i < 3; i++) {
                        point = (s16 *)(otherBase + *offsets++);
                        dest[0] = point[0];
                        dest[1] = point[1];
                        dest[2] = point[2];
                        dest += 3;
                    }
                    i = 0;
                }
            }
            count = func_150A43E0(intX, intZ, primary, D_800D37E0);
            minimum = D_800A2D7C;
        } else if (pass == 3) {
            count = func_150A4FA0(intX, intZ);
            minimum = D_800A2D80;
        } else {
            count = func_150A3A70(intX, intZ);
            minimum = D_800A2D84;
        }
        total += count;
        if (first) {
            bestHeight = minimum;
            best = -1;
            bestLayer = pass;
            first = 0;
        }
        for (; i < count; i++) {
            height = GROUND_HITS[i].height / 256.0f;
            /* Retail checks the sentinel against itself before the height test. */
            if (!skipFallback && allowFallback && *floor == minimum &&
                (minimum == minimum || height < minimum)) {
                if (func_1510E670(i)) {
                    fallback = 1;
                    fallbackIndex = i;
                    fallbackLayer = pass;
                }
                minimum = D_800A2D88;
            }
            if (height > D_800DBE54) D_800DBE54 = height;
            if (y < reference) {
                if (height < reference + step && height > bestHeight) check = 1;
            } else if (height < y + step) {
                if (height < reference) {
                    if (height > bestHeight) check = 1;
                } else if (bestHeight < reference) check = 1;
                else if (height < bestHeight) check = 1;
            }
            if (check) {
                check = 0;
                if (func_1510E670(i)) {
                    bestLayer = pass;
                    found = 1;
                    bestHeight = height;
                    best = i;
                }
                minimum = D_800A2D8C;
            }
        }
        if (found || fallback) {
            if (!found && fallback) {
                best = fallbackIndex;
                bestLayer = fallbackLayer;
            }
            fallback = 0;
            if (layer) *layer = bestLayer;
            if (best != -1) {
                allowFallback = 0;
                *floor = GROUND_HITS[best].height / 256.0f;
                if (*floor < minimum) *floor = minimum;
                selected = GROUND_HITS[best].triangle;
                base = GROUND_HITS[best].vertices;
                if (pass != 3) {
                    if (actor && !base) actor->triangle = selected - D_800DBE3C;
                } else if (actor) {
                    actor->triangle = selected - D_800C6070[D_800CC2D4[GROUND_HITS[best].owner * 0x32C]];
                }
                if (!base && (outTriangle = triangle) != NULL) *outTriangle = GROUND_HITS[best].triangle;
            } else {
                *floor = minimum;
                base = NULL;
                if ((outTriangle = triangle) != NULL) *outTriangle = D_800DBE3C;
                selected = D_800DBE3C;
            }
            index = selected - D_800DBE3C;
            if (pass == 0 && surface) {
                *surface = D_800DBE5C ? D_800DBE5C[index] : 0;
            } else if (pass == 2 && surface) {
                D_800DBE60 = D_800D330C[best][0] + 1;
                group = &D_800DBEF4[D_800DBE60 - 1];
                if (group->surfaces) *surface = group->surfaces[index - group->first];
                else *surface = group->surface;
            } else if (surface) *surface = 0;
            if (pass == 3) contact = D_800D330C[best][0] + 1;
        }
        if (count >= 2) {
            limit = *floor < y ? y : *floor;
            for (i = 0; i < count; i++) {
                height = GROUND_HITS[i].height / 256.0f;
                if (height > limit && height < ceiling) {
                    if (!func_1510E670(i)) {
                        ceiling = height;
                        index = GROUND_HITS[i].triangle - D_800DBE3C;
                        if (pass == 0) {
                            ceilingSurface = D_800DBE5C ? D_800DBE5C[index] : 0;
                        } else {
                            ceilingSurface = 0;
                            if (pass == 2) {
                                group = &D_800DBEF4[GROUND_HITS[i].owner];
                                if (group->surfaces) ceilingSurface = group->surfaces[index - group->first];
                                else ceilingSurface = group->surface;
                            }
                        }
                    }
                    minimum = D_800A2D90;
                }
            }
        }
    }
    if (otherHeight) {
        if (ceiling != D_800A2D94 && (ceilingSurface & 31) == 8) *otherHeight = D_800A2D94;
        if (*otherHeight == minimum && (*surface & 31) == 8) *otherHeight = *floor;
    }
    if (selected && vertices) {
        dest = vertices;
        offsets = selected->offset;
        for (i = 0; i != 3; i++) {
            point = (s16 *)(base + *offsets++);
            dest[0] = point[0];
            dest[1] = point[1];
            dest[2] = point[2];
            dest += 3;
        }
        if ((outTriangle = triangle) != NULL) *outTriangle = NULL;
    }
    /* Group and moving-platform identifiers are one-based. */
    if (actor) {
        actor->group = D_800DBE60;
        if (D_800DBE60 && y - *floor < 10.0f) {
            D_800DBEF4[D_800DBE60 - 1].flags |= 0x84;
            D_800DBF94[D_800DBE60 - 1] |= 1u << (actor - D_800CC2D0);
        }
        if (contact && y - *floor < 10.0f) actor->contact = contact;
        else actor->contact = 0;
    }
    if (!total) {
        *floor = minimum;
        if (surface) *surface = 0;
    }
    if (actor) actor->ceiling = ceiling;
    D_800DBE58 = ceiling;
}
#undef GROUND_HITS

extern u8 D_800D3830[];
extern s32 D_800D3300[];
extern f32 D_800A2D98;
void func_1510F800(s32);
s32 func_150A64C8(s32, s32, s32 *, s32);
void func_150A44F0(s32, void *, s32);
s32 func_150A43E0(s32, s32, s32, void *);

/* Return the coordinate query's scaled result, or its fallback value. */
f32 func_1510F648(f32 x, f32 y, f32 z) {
    s32 intX;
    s32 value;

    func_1510F800(2);
    intX = x;
    func_150A64C8((s16)intX, (s16)(s32)z, &value, (s32)y);
    func_150A44F0(value, D_800D3830, 0);

    {
        f32 result;
        if (func_150A43E0(intX, (s32)z, value, D_800D3830)) {
            result = D_800D3300[0] * (1.0f / 256.0f);
        } else {
            result = D_800A2D98;
        }
        return result;
    }
}

#define SPATIAL_ABS_13BB20(value) ((value) < 0 ? (s32)(0u - (u32)(value)) : (value))

/* Collect nearby leaf records while following signed relative record offsets. */
s32 func_1510F720(s32 x, s32 z, s32 radius, u8 **output) {
    typedef struct {
        u8 unused[4];
        s16 nextOffset;
        u16 extent;
        s16 x, z;
        s16 childOffset;
    } SpatialNode;
    SpatialNode *node = (SpatialNode *)D_800DBE48;
    s32 count = 0;
    s32 limit, absX;
    s32 offset, child;

    while (node != NULL) {
        absX = SPATIAL_ABS_13BB20((s32)((u32)node->x - (u32)x));
        limit = (s32)((u32)radius + node->extent);
        if (absX < limit &&
            SPATIAL_ABS_13BB20((s32)((u32)node->z - (u32)z)) < limit) {
            child = node->childOffset;
            if (child != 0) {
                offset = child;
            } else {
                *output++ = (u8 *)node;
                count++;
                /* The output store can change the next link. */
                offset = node->nextOffset;
            }
        } else {
            offset = node->nextOffset;
        }
        node = offset != 0 ? (SpatialNode *)((u8 *)node + offset) : NULL;
    }
    return count;
}

void func_1510F800(s32 context) {
    func_150A49F4(context);
}

/* Resolve the plane components and normalize their scaled length. */
void func_1510F820(void *indirectVertices, void *packedVertices,
                   f32 *directionA, f32 *directionB, f32 *unusedOutput,
                   f32 *rawA, f32 *rawB) {
    f32 first, second, length;
    f32 zero = 0.0f;

    func_1510E388(indirectVertices, packedVertices, &first, &second);
    length = sqrtf(first * first + second * second);
    *rawA = first;
    *rawB = second;
    length *= D_800A2D9C;

    /* A flat plane uses the first axis and leaves the fifth argument untouched. */
    if (zero == length) {
        *directionA = 1.0f;
        *directionB = zero;
    } else {
        *directionA = first / length;
        *directionB = second / length;
    }
}

/* Extract the low five bits of the incoming word. */
u32 func_1510F8CC(u32 value) {
    return value & 0x1F;
}

s32 func_150A3A70(s32, s32);

s32 func_1510F8D8(s32 x, s32 y, s32 z, u8 **surface) {
    typedef struct {
        s32 height;
        u8 *surface;
        u32 extra[2];
    } GroundHit;
    s32 count;
    s32 i;
    s32 best;
    f32 distance;
    f32 delta;

    func_1510F800(0);
    count = func_150A3A70(x, z);
    if (count == 0) {
        return -10000;
    }
    /* Prefer the highest hit at or below y. If all are above, take the lowest. */
    best = 0;
    distance = (f32)y - ((GroundHit *)D_800D3300)[0].height * (1.0f / 256.0f);
    for (i = 1; i < count; i++) {
        delta = (f32)y - ((GroundHit *)D_800D3300)[i].height * (1.0f / 256.0f);
        if ((distance >= 0.0f && delta < distance && delta >= 0.0f)
            || (distance < 0.0f && distance < delta)) {
            distance = delta;
            best = i;
        }
    }
    /* Strict comparisons retain the first hit on a tie. */
    if (surface != NULL) {
        *surface = ((GroundHit *)D_800D3300)[best].surface;
    }
    return (s32)(((GroundHit *)D_800D3300)[best].height * (1.0f / 256.0f));
}

void func_1510FC34(s32 view) {
    u8 *record;
    s32 x, z;
    u8 *leaf;
    s32 category;
    s16 *previous;

    D_800DBDC0 = view;
    record = (u8 *)&((ViewRecord *)D_800DBFF0)[view];
    x = (s32)*(f32 *)(record + 0x2F8);
    z = (s32)*(f32 *)(record + 0x300);
    D_800DBDCC = (f32)x;
    D_800DBDD0 = (f32)z;
    leaf = func_1510FD20(x, z);
    D_800DBDC8 = leaf;
    category = func_1510FE30(leaf);
    D_800DBDC4 = category;
    previous = &D_800DBE30[view];
    if (category != *previous) {
        *previous = category;
        func_150A6760(view);
    }
    if (D_800BE9F0 == 60) {
        func_150F33F8(view);
    }
}

/* Keep the N64's wrapping absolute difference, including INT_MIN. */
/* Find the first containing leaf in the signed-relative spatial record chain. */
u8 *func_1510FD20(s32 x, s32 z) {
    u8 *node = D_800DBE48;
    s32 child;
    s32 offset;

    while (node != NULL) {
        child = *(s16 *)(node + 12);
        if (child != 0) {
            if (SPATIAL_ABS_13BB20((s32)((u32)x - (u32)*(s16 *)(node + 8))) <= *(u16 *)(node + 6) &&
                SPATIAL_ABS_13BB20((s32)((u32)z - (u32)*(s16 *)(node + 10))) <= *(u16 *)(node + 6)) {
                node += child;
            } else {
                offset = *(s16 *)(node + 4);
                if (offset != 0) node += offset;
                else node = NULL;
            }
        } else {
            if (SPATIAL_ABS_13BB20((s32)((u32)x - (u32)*(s16 *)(node + 8))) <= *(u16 *)(node + 6) &&
                SPATIAL_ABS_13BB20((s32)((u32)z - (u32)*(s16 *)(node + 10))) <= *(u16 *)(node + 6)) {
                return node;
            } else {
                offset = *(s16 *)(node + 4);
                if (offset != 0) node += offset;
                else node = NULL;
            }
        }
    }
    return NULL;
}

#undef SPATIAL_ABS_13BB20

s32 func_1510FE30(u8 *arg0) {
    u8 *current = D_800DBE48;
    s32 index = 0;
    s16 offset;

    while (current != NULL) {
        if (current == arg0) {
            return index;
        }

        offset = *(s16 *)(current + 0xC);
        if (offset != 0) {
            current += offset;
        } else {
            offset = *(s16 *)(current + 4);
            current += offset;
            if (offset != 0) {
                index++;
            } else {
                current = NULL;
            }
        }
    }

    return 0;
}
