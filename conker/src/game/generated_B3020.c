#include <ultra64.h>
extern u8 *D_800D23C0;
extern u32 D_80087380;
extern s16 D_80087290;
extern u8 *D_800D2350;
extern u8 *D_8008FDD4;
extern s8 D_8008FD90;
extern u8 *D_800872A0;
extern s8 D_8008FD8C;
extern f32 D_8009DA5C;
extern u8 D_8008729C;
extern f32 D_8009D9CC;
extern s32 D_800D2354;
f32 func_15086D94(f32, f32, f32, f32, f32);

/* Non-matching placeholders for the text-only asm slice asm/B3020.s. */

extern s32 D_800D23B0;
extern u8 D_800CC40F[];
extern s16 D_80087294;
extern f32 D_800D2360[];
extern u8 D_800D237C[];
extern u8 D_800CC2D0[];
extern s32 D_800D2394;
extern s8 D_800D2398;
extern s8 D_800D2399;
void *func_1502B5C8(s32 *size, u32 depth, ...);
s32 func_1509BFB0(s32 count, ...);
s32 func_15085BE8(void);
s32 func_150888A8(u8 excludedId, u8 recordIndex, s8 alternate);

s32 func_15085B70(s32 arg0) {
    s16 *temp_v0 = (s16 *) func_1502B5C8(0, 2, 0x19, arg0);

    if (temp_v0 == 0) {
        D_80087290 = 0;
        D_80087294 = 0;
        D_800D2350 = 0;
    } else {
        D_80087290 = temp_v0[0];
        D_80087294 = temp_v0[1];
        D_800D2350 = (u8 *) temp_v0 + 4;
    }
    return func_15085BE8();
}

extern s16 D_80087290;
extern u8 *D_800D2350;
extern u8 D_800D2358;
extern u8 D_800D237C[];
extern f32 D_800D2360[];
extern f32 D_8009D9C0;
extern f32 D_8009D9C4;
extern f32 D_8009D9C8;

/* Build category height boundaries and report overlapping adjacent ranges. */
s32 func_15085BE8(void) {
    s32 overlap = 0;
    s32 i;
    u8 category;
    f32 lower;
    f32 upper;
    u8 *row;
    f32 minimum[6];
    f32 maximum[6];

    upper = D_8009D9C0;
    lower = D_8009D9C4;
    for (i = 0; i < 6; i++) {
        minimum[i] = lower;
        maximum[i] = upper;
    }
    for (i = 0; i < D_80087290; i++) {
        row = D_800D2350 + i * 16;
        category = row[6];
        upper = (f32)*(s16 *)(row + 2);
        if (upper < minimum[category]) {
            minimum[category] = upper;
        }
        if (maximum[category] < upper) {
            maximum[category] = upper;
        }
    }
    D_800D2358 = 0;
    for (i = 0; i < 6; i++) {
        if (minimum[i] <= maximum[i]) {
            D_800D237C[D_800D2358] = i;
            D_800D2358++;
        }
    }
    for (i = 0; i < D_800D2358 - 1; i++) {
        upper = maximum[D_800D237C[i]];
        lower = minimum[D_800D237C[i + 1]];
        D_800D2360[i] = (lower + upper) * 0.5f;
        if (lower < upper) {
            overlap = 1;
        }
    }
    D_800D2360[i] = D_8009D9C8;
    return overlap;
}

s32 func_15085DA8(f32 arg0) {
    s32 i = 0;

    if (D_800D2360[0] <= arg0) {
        do {
            i++;
        } while (D_800D2360[i] <= arg0);
    }
    return D_800D237C[i];
}

s32 func_15085DF8(f32 x, f32 y, f32 z, s8 mode, s8 band) {
    s32 i;
    s32 best;
    s32 check;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 minimum;

    check = 0;
    minimum = D_8009D9CC;
    if (mode == 0) {
        check = 1;
    }
    if (D_8008729C != 0xFF) {
        dx = (f32)*(s16 *)((D_800D2350 + D_8008729C * 16) + 0) - x;
        dy = (f32)*(s16 *)((D_800D2350 + D_8008729C * 16) + 2) - y;
        dz = (f32)*(s16 *)((D_800D2350 + D_8008729C * 16) + 4) - z;
        if (!check || (check && func_15086D94(x, y, z, dx, dz) < 0.0f)) {
            minimum = dx * dx + dy * dy + dz * dz + 10.0f;
        }
        D_8008729C = 0xFF;
    }
    best = 0xFF;
    for (i = 0; i < D_80087290; i++) {
        if ((D_800D2350 + (i << 4))[6] == band || band == -1) {
            if ((D_800D2350 + (i << 4))[14] == mode || mode == -1) {
                dx = (f32)*(s16 *)((D_800D2350 + (i << 4)) + 0) - x;
                dy = (f32)*(s16 *)((D_800D2350 + (i << 4)) + 2) - y;
                dz = (f32)*(s16 *)((D_800D2350 + (i << 4)) + 4) - z;
                distance = dx * dx + dy * dy + dz * dz;
                if (distance < minimum &&
                    (!check || (check && func_15086D94(x, y, z, dx, dz) < 0.0f))) {
                    minimum = distance;
                    best = i;
                }
            }
        }
    }
    D_800D2354 = (s32)sqrtf(minimum);
    return best;
}

extern u8 *D_800D2350;
extern f32 D_8009D9D0;
s32 func_15085DA8(f32 y);
s32 func_15085DF8(f32 x, f32 y, f32 z, s8 mode, s8 band);
s32 func_15086C70(s32 index);
s32 func_150A32B4(s32 object, s32 x, s32 y, s32 z);
s32 func_150A3194();
s32 func_15086364(s32, s8, s8, u8 *, u8 *);

/* Refine a spatial node using record containment or the nearest forward edge. */
s32 func_15086098(f32 x, f32 y, f32 z, s8 count, s8 option, u8 *list, u8 *state) {
    s32 refined = 0xFF;
    s32 index;
    s32 object;

    index = func_15085DF8(x, y, z, 0, func_15085DA8(y));
    if ((count > 0) && (index != 0xFF)) {
        object = func_15086C70(index);
        if ((object != 0) && (func_150A32B4(object, (s32)x, (s32)y, (s32)z) != 0)) {
            refined = func_15086364(index, count, option, list, state);
        } else {
            u8 *nodes;
            u8 *node;
            f32 radius;
            f32 minimum;

            nodes = D_800D2350;
            node = nodes + index * 16;
            radius = (f32)(u32)node[8];
            minimum = D_8009D9D0;
            radius += radius;
            if (minimum < radius * radius) {
                refined = func_15086364(index, count, option, list, state);
            } else {
                s32 selected;
                s32 candidate;
                s32 i;
                u8 *cursor;

                selected = 0xFF;
                cursor = node;
                i = 0;
                do {
                    candidate = cursor[9];
                    i++;
                    if (candidate != 0xFF) {
                        s32 originX;
                        s32 originZ;
                        u8 *neighbor;
                        f32 dx;
                        f32 dz;
                        f32 inverseLength;
                        f32 baseX;
                        f32 baseZ;
                        f32 projection;
                        f32 distance;

                        neighbor = nodes + candidate * 16;
                        originX = *(s16 *)(node + 0);
                        originZ = *(s16 *)(node + 4);
                        dx = (f32)(*(s16 *)(neighbor + 0) - originX);
                        dz = (f32)(*(s16 *)(neighbor + 4) - originZ);
                        inverseLength = 1.0f / sqrtf(dx * dx + dz * dz);
                        dx = dx * inverseLength;
                        dz = dz * inverseLength;
                        baseX = (f32)originX;
                        baseZ = (f32)originZ;
                        projection = (x * dx + z * dz) + -(baseX * dx + baseZ * dz);
                        if (projection > 0.0f) {
                            dx = x - (baseX + dx * projection);
                            dz = z - (baseZ + dz * projection);
                            distance = dx * dx + dz * dz;
                            if (distance < minimum) {
                                selected = candidate;
                                minimum = distance;
                            }
                        }
                    }
                    cursor++;
                } while (i < 5);
                if (selected != 0xFF) {
                    object = func_15086364(index, count, option, list, state);
                    if (object == selected) {
                        refined = object;
                    }
                }
            }
        }
    }
    if (refined != 0xFF) {
        index = refined;
    }
    return index;
}

extern s16 D_80087290;
extern u8 D_80087298;
extern u8 *D_800D2350;
extern s32 D_800D2354;
s32 func_15086C70(s32);
f32 func_15086BD0(s32, s32);

/* Search five-neighbor routes, then choose a waypoint and accumulate distance. */
s32 func_15086364(s32 start, s8 goalCount, s8 avoidCount, u8 *goals, u8 *avoid) {
    u8 *nodes;
    u8 *node;
    u8 *cursor;
    u8 *other;
    s32 frontierCount;
    s32 pathCount;
    s32 selected;
    s32 minimum;
    s32 current;
    s32 next;
    s32 penalty;
    f32 distance;
    s32 currentCost;
    s32 hole;
    s32 found;
    s32 i;
    s32 edge;
    s32 previous;
    s32 chosen;
    f32 dx;
    f32 dy;
    s32 costs[200];
    u8 frontier[200];
    u8 parents[200];
    u8 path[64];
    u8 special[64];
    f32 dz;
    s32 proposed;

    D_80087298 = 0xFF;
    D_800D2354 = 0;
    if (goalCount <= 0) {
        return 0xFF;
    }
    if (start < 0 || start >= D_80087290) {
        return 0xFF;
    }
    found = 1;
    for (i = 0; i < goalCount; i++) {
        if (start == goals[i]) {
            found = 0;
        }
    }
    frontierCount = 0;
    if (found == 0) {
        D_80087298 = start;
        return start;
    }
    if (D_80087290 > 0) {
        other = (u8 *)costs;
        cursor = other + D_80087290 * 4;
        do {
            *(s32 *)other = 1000000;
            other += 4;
        } while (other < cursor);
    }
    nodes = D_800D2350;
    node = nodes + start * 16;
    cursor = node;
    edge = 0;
    do {
        next = cursor[9];
        edge++;
        if (next != 0xFF) {
            penalty = 0;
            for (i = 0; i < avoidCount; i++) {
                if (next == (*(u8 **)&avoid)[i]) {
                    penalty = 5000;
                }
            }
            frontier[frontierCount] = next;
            other = nodes + next * 16;
            parents[cursor[9]] = start;
            dx = (f32)(*(s16 *)(node + 0) - *(s16 *)(other + 0));
            dy = (f32)(*(s16 *)(node + 2) - *(s16 *)(other + 2));
            dz = (f32)(*(s16 *)(node + 4) - *(s16 *)(other + 4));
            frontierCount++;
            /* Only the opening edge is narrowed to a signed halfword. */
            costs[cursor[9]] = (s16)(s32)sqrtf((dx * dx + dy * dy) + dz * dz) + penalty;
        }
        cursor++;
    } while (edge != 5);
    pathCount = 0;
    do {
        minimum = 1000000;
        selected = 0xFF;
        for (i = 0; i < frontierCount; i++) {
            if (frontier[i] != 0xFF && costs[frontier[i]] < minimum) {
                minimum = costs[frontier[i]];
                selected = i;
            }
        }
        if (selected != 0xFF) {
            if (frontierCount == selected + 1) {
                frontierCount--;
            }
            current = frontier[selected];
            frontier[selected] = 0xFF;
            found = 0;
            for (i = 0; i < goalCount; i++) {
                if (current == goals[i]) {
                    found = 1;
                }
            }
            if (found != 0) {
                D_80087298 = current;
                next = current;
                while (next != start) {
                    path[pathCount] = next;
                    next = parents[next];
                    pathCount++;
                }
                path[pathCount] = next;
                pathCount++;
                selected = 0xFF;
            } else {
                node = nodes + current * 16;
                currentCost = costs[current];
                cursor = node;
                edge = 0;
                selected = 0;
                do {
                    next = cursor[9];
                    edge++;
                    if (next != 0xFF && next != start) {
                        s32 originX = *(s16 *)(node + 0);
                        s32 originY = *(s16 *)(node + 2);
                        s32 originZ = *(s16 *)(node + 4);
                        penalty = 0;
                        for (i = 0; i < avoidCount; i++) {
                            if (next == (*(u8 **)&avoid)[i]) {
                                penalty = 5000;
                            }
                        }
                        other = nodes + next * 16;
                        dx = (f32)(originX - *(s16 *)(other + 0));
                        dy = (f32)(originY - *(s16 *)(other + 2));
                        dz = (f32)(originZ - *(s16 *)(other + 4));
                        proposed = (s32)sqrtf((dx * dx + dy * dy) + dz * dz) + currentCost + penalty;
                        if (proposed < costs[next]) {
                            hole = 0xFF;
                            for (selected = 0; selected < frontierCount; selected++) {
                                if (hole == 0xFF && frontier[selected] == 0xFF) {
                                    hole = selected;
                                }
                                if (next == frontier[selected]) {
                                    costs[next] = proposed;
                                    parents[next] = current;
                                    selected = frontierCount + 10;
                                }
                            }
                            if (selected == frontierCount) {
                                parents[next] = current;
                                costs[next] = proposed;
                                if (hole == 0xFF) {
                                    hole = frontierCount;
                                    frontierCount++;
                                }
                                frontier[hole] = next;
                            }
                            selected = 0;
                        }
                    }
                    cursor++;
                } while (edge != 5);
            }
        }
    } while (selected != 0xFF);
    if (pathCount < 2) {
        return 0xFF;
    }
    pathCount = pathCount - 2;
    current = path[pathCount];
    for (i = 0; i <= pathCount + 1; i++) {
        special[i] = func_15086C70(path[i]) != 0;
    }
    distance = 0.0f;
    chosen = 0;
    if (special[pathCount] != 0 &&
        (special[pathCount + 1] == 0 || (pathCount > 0 && special[pathCount - 1] == 0))) {
        chosen = 1;
    }
    while (pathCount > 0) {
        previous = pathCount - 1;
        if (special[pathCount - 1] != 0) {
            while (previous >= 0 && special[previous] != 0) {
                previous--;
            }
            previous++;
        }
        distance += func_15086BD0(path[pathCount], path[previous]);
        if (chosen == 0) {
            chosen = 1;
            if (special[pathCount] != 0) {
                current = path[previous];
            }
        }
        pathCount = previous;
    }
    D_800D2354 = (s32)distance;
    return current;
}


f32 func_15086BD0(s32 arg0, s32 arg1) {
    u8 *first;
    u8 *second;
    f32 x;
    f32 y;
    f32 z;

    if ((arg0 == 0xFF) || (arg1 == 0xFF)) {
        return 0.0f;
    }

    first = D_800D2350 + arg0 * 16;
    second = D_800D2350 + arg1 * 16;
    x = (f32)(*(s16 *)(first + 0) - *(s16 *)(second + 0));
    y = (f32)(*(s16 *)(first + 2) - *(s16 *)(second + 2));
    z = (f32)(*(s16 *)(first + 4) - *(s16 *)(second + 4));
    return sqrtf((x * x) + (y * y) + (z * z));
}

s32 func_15086C70(arg0)
s32 arg0;
{
    u8 *temp_v0 = (u8 *) ((s32) D_800D2350 + arg0 * 16);
    s32 temp_v1 = *(s16 *) (temp_v0 + 4);

    return func_150A3194(3, 0xB, *(s16 *) temp_v0, *(s16 *) (temp_v0 + 2), temp_v1);
}

s32 func_15086CBC(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 offset;

    if (arg0 < 0 || arg0 >= D_80087290) {
        return 0;
    }
    offset = arg0 * 16;
    *arg1 = (f32) *(s16 *) (D_800D2350 + offset);
    *arg2 = (f32) *(s16 *) (D_800D2350 + offset + 2);
    *arg3 = (f32) *(s16 *) (D_800D2350 + offset + 4);
    return 1;
}

s32 func_15086D48(s32 arg0) {
    s32 temp_v0 = *(s16 *) &D_80087290;
    s32 i = 0;

    if (temp_v0 > 0) {
        do {
            if (arg0 == D_800D2350[(i * 0x10) + 7]) {
                return i;
            }
            i += 1;
        } while (i < temp_v0);
    }
    return 0xFF;
}

/* Measure horizontal node-edge crossings, retaining the last crossing fraction. */
f32 func_15086D94(f32 x, f32 y, f32 z, f32 dx, f32 dz) {
    s32 band;
    s32 count;
    s32 i;
    s32 j;
    s32 id;
    u8 *nodes;
    u8 *first;
    u8 *second;
    u8 *cursor;
    f32 start;
    f32 end;
    f32 a;
    f32 b;
    f32 ax;
    f32 fraction;
    f32 minimum;
    f32 az;
    f32 nx;
    f32 nz;
    f32 constant;
    f32 cross_x;
    f32 cross_z;
    f32 swap;

    band = func_15085DA8(y);
    count = D_80087290;
    minimum = 100.0f;
    i = 0;
    if (i < count) {
        nodes = D_800D2350;
        do {
            first = nodes + (i << 4);
            if (first[14] == 1 && first[6] == band) {
                for (j = 0, cursor = first; j < 5; j++, cursor++) {
                    id = cursor[9];
                    if (id != 255 && i < id) {
                        second = nodes + (id << 4);
                        if (second[14] == 1) {
                            nx = (f32)(*(s16 *)(second + 4) - *(s16 *)(first + 4));
                            nz = -(f32)(*(s16 *)(second + 0) - *(s16 *)(first + 0));
                            ax = (f32)*(s16 *)(first + 0);
                            az = (f32)*(s16 *)(first + 4);
                            constant = -(ax * nx + nz * az);
                            a = x * nx + z * nz + constant;
                            start = a;
                            b = (x + dx) * nx + (z + dz) * nz + constant;
                            end = b;
                            if ((end < 0.0f && 0.0f <= start) ||
                                (start < 0.0f && 0.0f <= end)) {
                                if (end < 0.0f) {
                                    b = -end;
                                }
                                if (start < 0.0f) {
                                    a = -start;
                                }
                                swap = nx;
                                nx = -nz;
                                nz = swap;
                                fraction = a / (a + b);
                                constant = -(ax * nx + nz * az);
                                cross_x = x + fraction * dx;
                                cross_z = z + fraction * dz;
                                a = cross_x * nx + cross_z * nz + constant;
                                b = (f32)*(s16 *)(second + 0) * nx +
                                      nz * (f32)*(s16 *)(second + 4) + constant;
                                if ((0.0f < b && 0.0f < a && a <= b) ||
                                    (b < 0.0f && a < 0.0f && b <= a)) {
                                    if (fraction < minimum) {
                                        minimum = fraction;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            i++;
        } while (i < D_80087290);
    }
    if (minimum <= 1.0f) {
        /* Retail returns the last crossing fraction, even if that edge was rejected. */
        return sqrtf(dx * dx + dz * dz) * fraction;
    }
    return -1.0f;
}

/* Build a closed route and allocate its player/extra record table. */
void func_150870D0(s32 key, s32 playerCount, s32 extraCount) {
    extern s8 D_800D23A8;
    extern s8 D_800D239A;
    extern void *allocate_memory(u32, s32, s32, s32);
    extern void func_15088824(u8 *);
    /* Represent six observed byte homes within the recovered scratch workspace. */
    struct {
        u8 reserved0[4];
        u8 cursor[4];
        u8 seed[4];
        u8 reservedC[20];
    } scratch;
    s32 limit;
    s32 humanLimit;
    s32 i;
    u32 offset;
    u32 length;
    u8 selected;
    s32 candidate;
    s32 neighbor0;
    s32 neighbor1;
    u8 start;
    u8 *table;
    u8 *route;
    u8 *other;
    u8 *record;

    D_800872A0 = 0;
    start = func_15086D48(key);
    scratch.seed[3] = start;
    if (start != 0xFF) {
        selected = 0xFF;
        table = D_800D2350;
        limit = (D_800D23A8 * 0xFF) & 0xFF;
        route = table + start * 0x10;
        for (i = 0; i != 5; i++) {
            candidate = route[9];
            if (candidate != 0xFF) {
                other = table + candidate * 0x10;
                if (other[0xE] == 0 &&
                    ((D_800D23A8 == 0 && other[0xF] >= limit) ||
                     (D_800D23A8 != 0 && limit >= other[0xF]))) {
                    limit = other[0xF] & 0xFF;
                    selected = candidate;
                }
            }
            route++;
        }
        /* Reuse the call-result temporaries for the stored seed pair at the gate. */
        if (selected != 0xFF) {
            neighbor0 = (u8)func_150888A8(scratch.seed[3], selected, 0);
            neighbor1 = func_150888A8(selected, scratch.seed[3], 0);
            scratch.seed[1] = neighbor0;
            scratch.seed[0] = neighbor1;
        }
        if (selected != 0xFF &&
            (neighbor1 = scratch.seed[1], neighbor0 = scratch.seed[0], neighbor0 != 0xFF) &&
            (i = (u8)neighbor1, neighbor1 != 0xFF)) {
            length = 0;
            start = scratch.seed[3];
            scratch.cursor[1] = selected;
            do {
                scratch.cursor[0] = scratch.cursor[1];
                scratch.cursor[1] = i;
                scratch.cursor[2] = i;
                i = (u8)func_150888A8(scratch.cursor[0], scratch.cursor[1], 0);
                length++;
            } while (start != scratch.cursor[0]);
            scratch.cursor[2] = i;
            D_800D2399 = extraCount;
            D_800D2398 = playerCount;
            playerCount = (s32)((u32)playerCount + (u32)extraCount);
            D_800D2394 = 0;
            D_800872A0 = allocate_memory((u32)playerCount * 0x84u, 1, 0, 0);
            if (playerCount > 0) {
                offset = 0;
                i = 0;
                do {
                    record = D_800872A0 + offset;
                    func_15088824(record);
                    record[0x2B] = neighbor0;
                    start = scratch.seed[3];
                    record[0x2D] = selected;
                    record[0x2E] = neighbor1;
                    record[0x2C] = start;
                    if (i < D_800D2398) {
                        record[0x31] = i;
                    }
                    humanLimit = D_8008FD90;
                    record[0x26] = length;
                    offset += 0x84;
                    record[0x30] = i >= humanLimit;
                    i++;
                } while (i != playerCount);
            }
            D_800D239A = 1;
        }
    }
}

/* Project an actor onto its route, update look-ahead state, then rank players. */
void func_15087350(s32 recordIndex, s32 active, f32 lookAhead) {
    extern f32 D_8009D9E0, D_8009D9E4, D_8009D9E8;
    extern f64 D_8009D9F0;
    extern f32 D_8009D9F8, D_8009D9FC;
    extern s8 D_800D2390, D_800D23A9;
    extern s32 D_800BE9E4;
    extern u16 D_800D18A0;
    extern f32 D_800D239C, D_800D23A0, D_800D23A4, D_800CC310;
    extern u8 **D_800D2104;
    extern void func_15088F30(u8 *, f32 *, f32 *, f32 *);
    extern f32 func_150498A4(f32 *, s32, f32, f32 *);
    extern f32 func_150497E0(f32 *, s32, f32);
    extern s32 func_15088A08(u8 *, f32);
    extern void func_15042D78(s32);
    extern s32 func_1508802C(u8 *, u8 *, s32);
    f32 gain;
    f32 startZ;
    f32 positionX;
    f32 positionZ;
    f32 slopeX;
    f32 slopeZ;
    f32 intercept;
    f32 error;
    f32 absoluteError;
    f32 previousError;
    f32 chordLength;
    f32 valueX;
    f32 inverse;
    f32 x[4];
    f32 y[4];
    f32 z[4];
    f32 pointZ;
    u8 *actor;
    s8 temporary;
    s8 refresh;
    s8 iterations;
    s8 again;
    u8 copy[0x84];
    s8 order[32];
    f32 scores[17];
    u32 recordOffset;
    s32 i;
    u8 *record;
    u8 *cursor;

    iterations = 0;
    if (D_800872A0 == 0) {
        return;
    }
    recordOffset = (u32)recordIndex * 0x84u;
    record = D_800872A0 + recordOffset;
    actor = D_800CC2D0 + (s8)record[0x31] * 0x32C;
    positionX = *(f32 *)(actor + 0x14);
    positionZ = *(f32 *)(actor + 0x1C);
    D_800D2390 = 0;
    if ((s8)record[0x30] == 0) {
        *(f32 *)record = 0.5f;
    } else {
        valueX = (*(f32 *)(record + 4) - *(f32 *)record) * 0.125f;
        if (D_8009D9E0 < valueX) {
            valueX = D_8009D9E0;
        }
        if (valueX < D_8009D9E4) {
            valueX = D_8009D9E4;
        }
        *(f32 *)record += valueX;
    }
    previousError = D_8009D9E8;
    gain = 0.75f;
    refresh = 1;
    do {
        again = 0;
        if (refresh != 0) {
            func_15088F30(record, x, y, z);
            slopeX = x[2] - x[1];
            slopeZ = z[2] - z[1];
            chordLength = sqrtf(slopeX * slopeX + slopeZ * slopeZ);
        }
        valueX = func_150498A4(x, 0, *(f32 *)(record + 8), &slopeX);
        pointZ = func_150498A4(z, 0, *(f32 *)(record + 8), &slopeZ);
        inverse = -1.0f / sqrtf(slopeX * slopeX + slopeZ * slopeZ);
        slopeX *= inverse;
        slopeZ *= inverse;
        *(f32 *)(record + 0xC) = slopeX;
        *(f32 *)(record + 0x10) = slopeZ;
        intercept = -(valueX * slopeX + pointZ * slopeZ);
        /* Reuse the sampled-Z carrier for the signed plane error. */
        pointZ = (slopeX * positionX + slopeZ * positionZ) + intercept;
        if (pointZ < -50.0f || 50.0f < pointZ) {
            absoluteError = pointZ;
            if (pointZ < 0.0f) {
                absoluteError = -pointZ;
            }
            if (previousError < absoluteError) {
                gain *= 0.5f;
            }
            previousError = absoluteError;
            again = 1;
            inverse = (pointZ * gain) / chordLength;
            if (inverse < -0.5f) {
                inverse = -0.5f;
            }
            if (0.5f < inverse) {
                inverse = 0.5f;
            }
            error = pointZ;
            refresh = func_15088A08(record, -inverse);
            pointZ = error;
        }
        iterations++;
        if (iterations >= 11) {
            again = 0;
        }
    } while (again != 0);
    error = pointZ;
    func_15042D78(0x80);
    *(s8 *)(record + 0x32) = *(s8 *)(record + 0x33);
    *(s8 *)(record + 0x33) = D_800BE9E4;
    *(f32 *)(record + 0x14) = (((*(f32 *)(actor + 0x2C) * slopeX +
        *(f32 *)(actor + 0x34) * slopeZ) + intercept) - error) * 4.0f / (f32)(s8)record[0x32];
    if ((s8)record[0x30] != 0) {
        bcopy(record, copy, 0x84);
        func_15088A08(copy, lookAhead + lookAhead);
        func_15088F30(copy, x, y, z);
        D_800D239C = func_150497E0(x, 0, *(f32 *)(copy + 8));
        D_800D23A0 = func_150497E0(y, 0, *(f32 *)(copy + 8));
        D_800D23A4 = func_150497E0(z, 0, *(f32 *)(copy + 8));
        if (recordIndex < D_800D2398) {
            if (active == 0) {
                valueX = (f32)((f64)D_800CC310 * D_8009D9F0);
                D_800D239C = sinf(valueX) * 300.0f + *(f32 *)(actor + 0x14);
                D_800D23A0 = *(f32 *)(actor + 0x18);
                D_800D23A4 = cosf(valueX) * 300.0f + *(f32 *)(actor + 0x1C);
            }
            *(s16 *)(D_800D2104[actor[0x13F]] + 8) = (s32)D_800D239C;
            *(s16 *)(D_800D2104[actor[0x13F]] + 10) = (s32)D_800D23A0;
            *(s16 *)(D_800D2104[actor[0x13F]] + 12) = (s32)D_800D23A4;
            *(f32 *)(actor + 0x44) = (f32)active;
            if (D_800D2390 == 1) {
                *(f32 *)(actor + 0x20) = 75.0f;
            } else if (D_800D2390 == 2) {
                *(f32 *)(actor + 0x20) = 55.0f;
            } else if (D_800D2390 == 3) {
                *(f32 *)(actor + 0x20) = 65.0f;
            }
            actor[0x21E] = 0;
        }
    } else {
        *(f32 *)record = 0.0f;
        func_15088F30(record, x, y, z);
        valueX = func_150497E0(x, 0, *(f32 *)(record + 8));
        startZ = func_150497E0(z, 0, *(f32 *)(record + 8));
        *(f32 *)record = 1.0f;
        func_15088F30(record, x, y, z);
        slopeX = func_150497E0(x, 0, *(f32 *)(record + 8)) - valueX;
        error = func_150497E0(z, 0, *(f32 *)(record + 8));
        slopeZ = error - startZ;
        chordLength = sqrtf(slopeX * slopeX + slopeZ * slopeZ);
        if (1.0f < chordLength) {
            absoluteError = 1.0f / chordLength;
            slopeX *= absoluteError;
            slopeZ *= absoluteError;
            *(f32 *)record = ((slopeX * positionX + slopeZ * positionZ) -
                (slopeX * valueX + slopeZ * startZ)) * absoluteError;
        } else {
            *(f32 *)record = 0.0f;
        }
    }
    record[0x48] = active;
    D_800D23A9 = 1;
    if ((s8)record[0x30] == 0 && record[0x48] > 0 &&
        !(D_800D18A0 & (1u << ((u32)(s8)record[0x31] & 31)))) {
        *(u32 *)(record + 0x1C) += (u32)D_800BE9E4;
    }
    if ((s8)record[0x30] >= 2 && (*(u8 **)(actor + 0x31C))[0x84] == 0) {
        func_1508802C(record, actor, 0xD);
    }
    if (recordOffset == 0) {
        recordOffset = (u32)(D_800D2398 - 1);
        cursor = D_800872A0;
        for (i = 0; i < D_800D2398; i++) {
            order[i] = i;
            scores[i] = *(f32 *)(cursor + 8) + (f32)*(s16 *)(cursor + 0x24);
            if ((s8)cursor[0x2A] != 0x7F) {
                scores[i] += D_8009D9F8 - (f32)(s8)cursor[0x2A] * 1000.0f;
            }
            if (D_800D18A0 & (1u << ((u32)(s8)cursor[0x31] & 31))) {
                scores[i] -= D_8009D9FC;
            }
            cursor += 0x84;
        }
        do {
            again = 1;
            cursor = (u8 *)scores;
            for (i = 0; i < (s32)recordOffset; i++, cursor += 4) {
                inverse = *(f32 *)cursor;
                if (inverse < *(f32 *)(cursor + 4)) {
                    temporary = order[i + 1];
                    order[i + 1] = order[i];
                    order[i] = temporary;
                    *(f32 *)cursor = scores[i + 1];
                    scores[i + 1] = inverse;
                    again = 0;
                }
            }
        } while (!again);
        for (i = 0; i < D_800D2398; i++) {
            D_800872A0[order[i] * 0x84 + 0x29] = i + 1;
        }
    }
}

/* Dispatch route records using their live actor slot and movement state. */
void func_15087CC0(void) {
    extern s8 D_800D23A9;
    extern void func_150891E8(u8 *, u8 *);
    extern void func_150896EC(u8 *, u8 *, s32);
    s32 i;
    u8 *record;
    u8 *actor;

    D_800D23A9 = 0;
    if (D_800872A0 != 0) {
        for (i = 0; i < D_800D2398; i++) {
            record = D_800872A0 + i * 0x84;
            actor = &D_800CC2D0[*(s8 *)(record + 0x31) * 0x32C];
            if (*(s32 *)(actor + 0x318) != 0) {
                if (*(s8 *)(record + 0x30) >= 2) {
                    func_150891E8(record, actor);
                } else if (record[0x48] == 0) {
                    func_150896EC(record, actor, 0);
                } else if (*(s8 *)(record + 0x49) != 0) {
                    func_150896EC(record, actor, 1);
                }
            }
        }
    }
}

void func_15087DCC(s32 arg0, s32 arg1) {
    u8 *rec;
    s32 value;

    if (D_800872A0 == 0) {
        return;
    }
    rec = (u8 *) (arg0 * 0x84 + (s32) D_800872A0);
    if (*(s8 *) (rec + 0x2F) == arg1) {
        return;
    }
    if (arg1 != 0) {
        value = func_150888A8(rec[0x2B], rec[0x2C], 1);
        rec[0x2D] = value;
        value = func_150888A8(rec[0x2C], value, 1);
        rec[0x2E] = value;
    }
    rec[0x2F] = arg1;
}

/* Keep the actor heading within the record's asymmetric wrapped-angle limits. */
void func_15087E54(s32 recordIndex, u8 *actor) {
    extern u16 func_1505A630(f32, f32, s32);
    u8 *table = D_800872A0;
    u8 *record;
    u16 target;
    u16 delta;

    if (table != 0) {
        record = table + recordIndex * 0x84;
        target = (func_1505A630(*(f32 *)(record + 0x10),
                              *(f32 *)(record + 0x0C), 0) + 0x4000);
        delta = target - *(u16 *)(actor + 0x76);
        if (delta & 0x8000) {
            if (delta < 0xDBFF) {
                *(u16 *)(actor + 0x76) = target + 0x2400;
            }
        } else {
            if (delta >= 0x2401) {
                *(u16 *)(actor + 0x76) = target - 0x2400;
            }
        }
    }
}

/* Select a wrapped heading offset from the live mode and record speed. */
void func_15087EF0(s32 recordIndex, u8 *actor) {
    extern u16 func_1505A630(f32, f32, s32);
    extern s8 D_800D23A8;
    u8 *record;
    u16 angle;
    u16 heading;

    if (D_800872A0 != 0) {
        record = D_800872A0 + recordIndex * 0x84;
        angle = func_1505A630(*(f32 *)(record + 0x10), *(f32 *)(record + 0x0C), 0);
        if (D_800D23A8 == 0) {
            if (*(f32 *)record < 0.5f) {
                heading = angle + 0x4A00;
            } else {
                heading = angle + 0x3600;
            }
        } else {
            if (*(f32 *)record >= 0.5f) {
                heading = angle + 0x4A00;
            } else {
                heading = angle + 0x3600;
            }
        }
        *(u16 *)(actor + 0x76) = heading;
    }
}

// Matched with guarded final-pointer register normalization.
void func_15087FC4(s32 arg0, s32 arg1) {
    u8 *temp_v0 = D_800872A0;

    if (temp_v0 != 0) {
        *(u8 *) (arg0 * 0x84 + (s32) temp_v0 + 0x31) = arg1;
    }
}

// Matched with guarded final-pointer register normalization.
void func_15087FEC(s32 arg0, s32 arg1) {
    u8 *temp_v0 = D_800872A0;

    if (temp_v0 != 0) {
        *(f32 *) (arg0 * 0x84 + (s32) temp_v0 + 4) = arg1 * 0.00390625f;
    }
}

extern u8 D_800CC2D0[];
extern u16 D_800D18A0;
extern u8 *D_800D154C;
extern s8 D_800C3E78;
extern s32 func_1507BB28(s32, s32);

/* Start an unblocked actor event and mark its route record active. */
s32 func_1508802C(u8 *record, u8 *actor, s32 reason) {
    u8 *state;
    s32 slot;

    state = *(u8 **)(actor + 0x31C);
    if (state[0x120] != 0) {
        return 1;
    }
    slot = (s32)((u32)actor - (u32)D_800CC2D0) / 0x32C;
    if (D_800D18A0 & (1U << slot)) {
        return 1;
    }
    state[0x84] = 1;
    *(s32 *)actor = 0xC;
    actor[0x232] = reason;
    D_800D154C = actor;
    D_800C3E78 = *(s8 *)(record + 0x31);
    *(s32 *)(actor + 0x218) = func_1507BB28(0, reason);
    *(u16 *)(actor + 0x21C) = 0;
    actor[0x125] = 0xFF;
    record[0x30] = 2;
    return 0;
}

extern u8 *D_800872A0;
extern u8 D_800CC2D0[];
extern s8 D_800D239A;
s32 func_1508802C(u8 *, u8 *, s32);

/* Dispatch a route actor's event state and stamp its sequence counter. */
s32 func_150880F8(s32 recordIndex, s32 reason) {
    u8 *record;
    u8 *actor;
    s32 result;

    result = 0;
    if (D_800872A0 == 0) {
        return 0;
    }
    record = (u8 *)((u32)recordIndex * 0x84 + (u32)D_800872A0);
    actor = (u8 *)((u32)D_800CC2D0 + (s32)*(s8 *)(record + 0x31) * 0x32C);
    if (*(s8 *)(record + 0x30) == 0) {
        result = func_1508802C(record, actor, reason);
    } else if (*(s8 *)(record + 0x30) == 1) {
        record[0x30] = 2;
        actor[0x125] = 0xFF;
    }
    record[0x2A] = D_800D239A;
    D_800D239A++;
    return result;
}

s32 func_150881CC(s32 arg0) {
    u8 *temp_v1 = D_800872A0;
    u8 *ptr;

    if (temp_v1 == 0) {
        return 0;
    }
    ptr = (u8 *) (arg0 * 0x84 + (s32) temp_v1);
    return (s32) (*(f32 *) ptr * 256.0f);
}

s32 func_15088218(s32 arg0) {
    u8 *temp_v1 = D_800872A0;
    s32 idx = arg0;
    s16 temp_a2;

    if (temp_v1 == 0) {
        return 0;
    }
    arg0 = idx * 0x84 + (s32) temp_v1;
    temp_a2 = *(s16 *) (arg0 + 0x24);
    return (s32) (*(f32 *) (arg0 + 8) * 16.0f) + (temp_a2 << 4);
}

s32 func_15088270(s32 arg0) {
    u8 *temp_v1 = D_800872A0;
    s32 idx = arg0;

    if (temp_v1 == 0) {
        return 0;
    }
    arg0 = idx * 0x84 + (s32) temp_v1;
    return (s32) *(f32 *) (arg0 + 0x14);
}

s32 func_150882B0(s32 arg0) {
    u8 *temp_v1 = D_800872A0;
    s32 idx = arg0;

    if (temp_v1 == 0) {
        return 0;
    }
    arg0 = idx * 0x84 + (s32) temp_v1;
    return *(s8 *) (arg0 + 0x27);
}

/* Pack the first matching non-self slot with its quantized separation. */
u32 func_150882E4(u32 recordIndex, u32 idOffset) {
    u8 *table = D_800872A0;
    u8 *candidate;
    u8 *record;
    s32 i;

    if (table == 0) {
        return 0x10;
    }
    record = table + recordIndex * 0x84;
    idOffset = (s32)*(s8 *)(record + 0x29) + idOffset;
    for (i = 0; i < D_800D2398; i++) {
        candidate = table + i * 0x84;
        if ((u32)(s32)*(s8 *)(candidate + 0x29) == idOffset && (u32)i != recordIndex) {
            recordIndex = (u32)(s32)*(s16 *)(record + 0x24) * 16u +
                          (u32)(s32)(*(f32 *)(record + 8) * 16.0f) -
                          (u32)(s32)*(s16 *)(candidate + 0x24) * 16u -
                          (u32)(s32)(*(f32 *)(candidate + 8) * 16.0f);
            if ((s32)recordIndex < 0) {
                recordIndex = 0u - recordIndex;
            }
            return (recordIndex << 8) | (u32)i;
        }
    }
    return 0x10;
}

/* Select the nearest strictly forward actor, optionally restricted by record tag. */
u8 *func_150883B0(s32 recordIndex, s32 direction, f32 *outValue, s32 *outTag) {
    extern f32 D_8009DA00;
    u8 *table = D_800872A0;
    u8 *record;
    u8 *actor;
    u8 *selected;
    s32 i;
    s8 excluded;
    f32 sign;
    f32 actorX;
    f32 actorZ;
    f32 x;
    f32 z;
    f32 bias;
    f32 minimum;
    f32 distance;

    if (table == 0) {
        return 0;
    }
    record = table + recordIndex * 0x84;
    if (direction >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    actor = D_800CC2D0 + *(s8 *)(record + 0x31) * 0x32C;
    direction = *(s8 *)(record + 0x2F);
    actorX = *(f32 *)(actor + 0x14);
    actorZ = *(f32 *)(actor + 0x1C);
    x = *(f32 *)(record + 0x0C) * sign;
    z = *(f32 *)(record + 0x10) * sign;
    selected = 0;
    excluded = *(u8 *)(actor + 0x124) - 1;
    bias = -(x * actorX + z * actorZ);
    minimum = D_8009DA00;
    for (i = 0; i < D_800D2398; i++) {
        record = D_800872A0 + i * 0x84;
        if (*(s8 *)(record + 0x31) != excluded &&
            (direction == 0 || *(s8 *)(record + 0x2F) == direction)) {
            actor = D_800CC2D0 + *(s8 *)(record + 0x31) * 0x32C;
            actorX = *(f32 *)(actor + 0x14);
            actorZ = *(f32 *)(actor + 0x1C);
            distance = x * actorX + z * actorZ + bias;
            if (0.0f < distance && distance < minimum) {
                minimum = distance;
                *outValue = *(f32 *)record;
                *outTag = *(s8 *)(record + 0x2F);
                selected = D_800CC2D0 + *(s8 *)(record + 0x31) * 0x32C;
            }
        }
    }
    return selected;
}

s32 func_1508855C(s32 arg0) {
    u8 *temp_v1 = D_800872A0;
    s32 idx;
    s32 count;
    u8 *rec;
    s32 i;

    if (temp_v1 == 0) {
        return -1;
    }
    idx = (arg0 - (s32) D_800CC2D0) / 0x32C;
    if (idx == 0) {
        return 0;
    }
    count = D_800D2398 + D_800D2399;
    if (count < 2) {
        return -1;
    }
    rec = temp_v1 + 0x84;
    i = 1;
    do {
        if (*(s8 *) (rec + 0x31) == idx) {
            return i;
        }
        i += 1;
        rec += 0x84;
    } while (i < count);
    return -1;
}

extern u8 *D_800872A0;

/* Copy a route record while keeping the destination's identity and state. */
void func_150885EC(s32 sourceIndex, s32 destinationIndex) {
    s32 savedId;
    s32 savedState;
    u8 *table;

    table = D_800872A0;
    if (table != 0) {
        savedId = *(s8 *)((u32)table + ((u32)destinationIndex * 0x84) + 0x31);
        savedState = *(s8 *)((u32)table + ((u32)destinationIndex * 0x84) + 0x30);
        bcopy((u8 *)((u32)sourceIndex * 0x84 + (u32)table),
              table + ((u32)destinationIndex * 0x84), 0x84);
        D_800872A0[((u32)destinationIndex * 0x84) + 0x31] = savedId;
        D_800872A0[((u32)destinationIndex * 0x84) + 0x30] = savedState;
    }
}

extern u8 *D_800872A0;
extern s8 D_800D2399;
extern s8 D_800D2398;
extern s32 D_800D2394;
extern u8 D_800CC2D0[];
void func_15088824(u8 *);

/* Reserve the first free route slot and associate it with the actor. */
s32 func_1508868C(u8 *actor) {
    s32 recordIndex;
    u32 bit;
    u8 *table;

    table = D_800872A0;
    if (table == 0) {
        return -1;
    }
    bit = 1;
    for (recordIndex = 0; recordIndex < D_800D2399; recordIndex++, bit <<= 1) {
        if (((u32)D_800D2394 & bit) == 0) {
            D_800D2394 |= bit;
            recordIndex += D_800D2398;
            func_15088824((u8 *)((u32)recordIndex * 0x84 + (u32)table));
            ((u8 *)((u32)D_800872A0 + (u32)recordIndex * 0x84))[0x30] = 1;
            ((u8 *)((u32)D_800872A0 + (u32)recordIndex * 0x84))[0x31] =
                (s32)((u32)actor - (u32)D_800CC2D0) / 0x32C;
            return recordIndex;
        }
    }
    return -1;
}

void func_15088780(s32 arg0) {
    s32 idx;

    if (D_800872A0 == 0) {
        return;
    }
    idx = func_1508855C(arg0);
    ((u8 *) ((s32) D_800872A0 + idx * 0x84))[0x31] = 0;
    D_800D2394 &= ~(1 << (idx - D_800D2398));
}

s32 func_150887F8(void) {
    u8 *temp_v1 = D_800872A0;

    if (temp_v1 == 0) {
        return 0;
    }
    return temp_v1[0x46] == 0xFF;
}

void func_15088824(u8 *arg0) {
    arg0[0x2B] = 0;
    arg0[0x2C] = 0;
    arg0[0x2D] = 0;
    arg0[0x2E] = 0;
    arg0[0x28] = 0;
    *(s32 *) (arg0 + 0x1C) = 0;
    *(s32 *) (arg0 + 0x18) = 0;
    *(s32 *) (arg0 + 0x20) = -1;
    arg0[0x2F] = 0;
    *(f32 *) (arg0 + 0x8) = 0.0f;
    *(f32 *) (arg0 + 0x0) = 0.5f;
    *(f32 *) (arg0 + 0x4) = 0.5f;
    *(s16 *) (arg0 + 0x24) = 0;
    arg0[0x26] = 0;
    arg0[0x27] = 0;
    arg0[0x31] = 0;
    *(f32 *) (arg0 + 0xC) = 0.0f;
    *(f32 *) (arg0 + 0x14) = 0.0f;
    arg0[0x33] = 2;
    arg0[0x30] = 0;
    arg0[0x2A] = 0x7F;
    arg0[0x49] = 0;
    *(f32 *) (arg0 + 0x10) = 1.0f;
}

/* Prefer a non-requested neighbor class; retain the last requested-class fallback. */
s32 func_150888A8(u8 excludedId, u8 recordIndex, s8 alternate) {
    s32 excluded;
    s32 requested;
    s32 fallback;
    s32 i;
    s32 selected;
    s32 current;
    s32 candidate;
    s32 firstCandidate;
    s32 second;
    s32 kind;
    s32 secondKind;
    u8 *record;
    u8 *cursor;
    u8 *entry;
    u8 *firstEntry;
    u8 *secondEntry;

    excluded = excludedId;
    selected = 0xFF;
    fallback = 0xFF;
    if (alternate != 0) {
        requested = 1;
    } else {
        requested = 2;
    }
    record = D_800D2350 + recordIndex * 0x10;
    firstCandidate = record[9];
    if (firstCandidate != 0xFF && excluded != firstCandidate) {
        firstEntry = D_800D2350 + firstCandidate * 0x10;
        if (firstEntry[0xE] == 0) {
            if (requested != firstEntry[0xF]) {
                selected = firstCandidate & 0xFF;
            } else {
                fallback = firstCandidate & 0xFF;
            }
        }
    }
    i = 1;
    cursor = record + 1;
    current = selected;
    /* The retail loop handles the remaining four neighbors in pairs. */
    do {
        candidate = cursor[9];
        i += 2;
        if (candidate != 0xFF && excluded != candidate) {
            entry = D_800D2350 + candidate * 0x10;
            if (entry[0xE] == 0) {
                kind = entry[0xF];
                if (requested != kind) {
                    if (current == 0xFF || kind != 0) {
                        selected = candidate & 0xFF;
                        current = selected;
                    }
                } else {
                    fallback = candidate & 0xFF;
                }
            }
        }
        second = cursor[0xA];
        if (second != 0xFF && excluded != second) {
            secondEntry = D_800D2350 + second * 0x10;
            if (secondEntry[0xE] == 0) {
                secondKind = secondEntry[0xF];
                if (requested != secondKind) {
                    if (current == 0xFF || secondKind != 0) {
                        selected = second & 0xFF;
                        current = selected;
                    }
                } else {
                    fallback = second & 0xFF;
                }
            }
        }
        cursor += 2;
    } while (i != 5);
    if (current == 0xFF) {
        selected = fallback & 0xFF;
    }
    return selected;
}

/* Advance one neighbor boundary and update signed lap and bounded timer records. */
s32 func_15088A08(u8 *record, f32 delta) {
    extern s8 D_800D23A8;
    extern s8 D_800D2390;
    extern s8 D_800E0BE7;
    extern u8 D_800BE616;
    extern s16 D_800E0C10[];
    extern s32 D_800E0C18[];
    s32 step = 0;
    f32 fraction;
    s32 neighbor;
    s32 middle;
    s32 next;
    u8 *routes;
    s32 kind;
    s32 goal;
    s32 actorId;
    s32 time;
    s32 elapsed;
    s32 finish;
    s16 *best;
    s32 previousBest;

    *(f32 *)(record + 8) += delta;
    fraction = *(f32 *)(record + 8);
    if (fraction < 0.0f) {
        neighbor = record[0x2D];
        middle = record[0x2C];
        next = record[0x2B];
        record[0x2E] = neighbor;
        *(f32 *)(record + 8) = fraction + 1.0f;
        record[0x2D] = middle;
        record[0x2C] = next;
        record[0x2B] = func_150888A8(middle, next, *(s8 *)(record + 0x2F));
        step = -1;
    } else if (fraction >= 1.0f) {
        neighbor = record[0x2C];
        middle = record[0x2D];
        next = record[0x2E];
        *(f32 *)(record + 8) = fraction - 1.0f;
        record[0x2B] = neighbor;
        record[0x2C] = middle;
        record[0x2D] = next;
        record[0x2E] = func_150888A8(middle, next, *(s8 *)(record + 0x2F));
        step = 1;
        if (D_800D23A8 == 0) {
            routes = D_800D2350;
            kind = routes[record[0x2C] * 0x10 + 0xF];
            if (kind == 5) {
                D_800D2390 = 1;
                kind = routes[record[0x2C] * 0x10 + 0xF];
            }
            if (kind == 6) {
                D_800D2390 = 2;
            }
        } else {
            routes = D_800D2350;
            kind = routes[record[0x2C] * 0x10 + 0xF];
            if (kind == 7) {
                D_800D2390 = 1;
                kind = routes[record[0x2C] * 0x10 + 0xF];
            }
            if (kind == 8) {
                D_800D2390 = 2;
                kind = routes[record[0x2C] * 0x10 + 0xF];
            }
            if (kind == 9) {
                D_800D2390 = 3;
            }
        }
    }
    if (step != 0) {
        goal = D_800E0BE7;
        *(s16 *)(record + 0x24) = *(s16 *)(record + 0x24) + step;
        actorId = *(s8 *)(record + 0x31);
        *(s8 *)(record + 0x27) = *(s16 *)(record + 0x24) / *(s8 *)(record + 0x26);
        if (D_800BE616 != 0 && goal < *(s8 *)(record + 0x27)) {
            *(s8 *)(record + 0x27) = goal + 1;
        }
        if (*(s8 *)(record + 0x28) < *(s8 *)(record + 0x27)) {
            *(s8 *)(record + 0x28) = *(s8 *)(record + 0x27);
            if (actorId < D_8008FD90 && *(s8 *)(record + 0x30) == 0) {
                time = *(s32 *)(record + 0x1C);
                if (time > 0) {
                    if (goal >= *(s8 *)(record + 0x28)) {
                        best = D_800E0C10 + actorId;
                        elapsed = (u32)time - *(u32 *)(record + 0x18);
                        if (elapsed >= 32001) {
                            elapsed = 32000;
                        }
                        previousBest = *best;
                        if (previousBest <= 0 || elapsed < previousBest) {
                            *best = elapsed;
                        }
                        *(s32 *)(record + 0x20) = elapsed;
                    }
                    if (goal == *(s8 *)(record + 0x28)) {
                        finish = *(s32 *)(record + 0x1C);
                        if (finish >= 360001) {
                            finish = 360000;
                        }
                        D_800E0C18[actorId] = finish;
                    }
                }
            }
            if (goal == *(s8 *)(record + 0x28)) {
                *(u32 *)(record + 0x18) = 0u - *(u32 *)(record + 0x1C);
            } else if (*(s8 *)(record + 0x28) < goal) {
                *(s32 *)(record + 0x18) = *(s32 *)(record + 0x1C);
            }
        }
    }
    return step;
}

/* Advance past type-four route links, then place and orient the actor. */
void func_15088D58(u8 *actor) {
    extern void func_15088F30(u8 *, f32 *, f32 *, f32 *);
    extern f32 func_150498A4(f32 *, s32, f32, f32 *);
    extern f32 func_150497E0(f32 *, s32, f32);
    extern u16 func_1505A630(f32, f32, s32);
    extern f32 func_15144BC8(f32);
    extern f32 D_8009DA04;
    s32 rotation;
    f32 heading;
    f32 slopeX;
    f32 slopeZ;
    f32 x[4];
    f32 y[4];
    f32 z[4];
    s32 index;
    u8 *record;
    u8 *routes;
    u8 *neighbors;
    s32 kind;
    s32 i;
    s32 neighbor;

    index = func_1508855C((s32)actor);
    if (index >= 0) {
        record = D_800872A0 + index * 0x84;
        *(f32 *)(record + 0) = 0.5f;
        *(f32 *)(record + 4) = 0.5f;
        *(f32 *)(record + 8) = 0.5f;
        do {
            routes = D_800D2350;
            kind = 0;
            neighbors = routes + record[0x2C] * 0x10;
            for (i = 0; i < 5; i++) {
                neighbor = neighbors[i + 9];
                if (neighbor != 0xFF) {
                    if (routes[neighbor * 0x10 + 0xE] == 4) {
                        kind = routes[neighbor * 0x10 + 0xF];
                    }
                }
            }
            if (kind != 0) {
                func_15088A08(record, 1.0f);
            }
        } while (kind != 0);
        *(f32 *)(record + 8) = 0.0f;
        func_15088F30(record, x, y, z);
        *(f32 *)(actor + 0x14) = func_150498A4(x, 0, *(f32 *)(record + 8), &slopeX);
        *(f32 *)(actor + 0x18) = func_150497E0(y, 0, *(f32 *)(record + 8));
        *(f32 *)(actor + 0x1C) = func_150498A4(z, 0, *(f32 *)(record + 8), &slopeZ);
        heading = func_15144BC8((func_1505A630(*(f32 *)(record + 0x10),
            *(f32 *)(record + 0xC), 0) + 0x8000) * 0.0054931640625f);
        *(f32 *)(actor + 0x40) = heading;
        rotation = (s32)(heading * D_8009DA04) - 0x4000;
        *(s16 *)(actor + 0x7A) = rotation;
        *(s16 *)(actor + 0x78) = rotation;
        *(s16 *)(actor + 0x76) = rotation;
    }
}

/* Build four control points, using the first type-four route neighbor. */
void func_15088F30(u8 *record, f32 *xOutput, f32 *yOutput, f32 *zOutput) {
    f32 *x;
    f32 *y;
    f32 *z;
    u8 *cursor;
    u8 *table;
    u8 *route;
    u8 *other;
    s32 slot;
    s32 id;
    s32 candidate;
    s32 i;
    s32 currentX;
    s32 nextX;
    f32 speed;
    f32 deltaX;
    f32 deltaZ;

    slot = 0;
    cursor = record;
    x = xOutput;
    y = yOutput;
    z = zOutput;
    do {
        id = cursor[0x2B];
        cursor++;
        if (id != 0xFF) {
            table = D_800D2350;
            route = table + id * 0x10;
            other = route;
            for (i = 0; i < 5; i++) {
                candidate = route[i + 9];
                if (candidate != 0xFF && table[candidate * 0x10 + 0xE] == 4) {
                    other = (u8 *)((s16 *)table + candidate * 8);
                    i = 5;
                }
            }
            currentX = *(s16 *)(route + 0);
            nextX = *(s16 *)(other + 0);
            speed = *(f32 *)record;
            deltaX = (f32)(nextX - currentX);
            deltaZ = (f32)(*(s16 *)(other + 4) - *(s16 *)(route + 4));
            speed = deltaX * speed;
            *x = (f32)currentX + speed;
            *y = (f32)*(s16 *)(route + 2);
            *z = (f32)*(s16 *)(route + 4) + deltaZ * *(f32 *)record;
        } else {
            *x = (f32)(slot * 64);
            *y = 0.0f;
            *z = 0.0f;
        }
        slot++;
        x++;
        y++;
        z++;
    } while (slot != 4);
}

/* Prefer the first matching class; retain the last type match as fallback. */
u8 func_1508907C(u8 id, u8 type, u8 excluded, u8 preferred) {
    s32 i;
    u8 first;
    u8 candidate;
    u8 next;
    u8 result;
    u8 *node;
    u8 *selectedFirst;
    u8 *selected;
    u8 *selectedNext;
    u8 *cursor;

    result = 0xFF;
    if (id >= D_80087290) {
        return 0xFF;
    }
    node = D_800D2350 + id * 0x10;
    first = node[9];
    if (first != 0xFF && first != excluded &&
        ((selectedFirst = D_800D2350 + first * 0x10, selectedFirst[0xE] == type) || type == 0xFF)) {
        result = first;
        if (selectedFirst[0xF] == preferred) {
            return first;
        }
    }
    i = 1;
    cursor = node + 1;
    do {
        candidate = cursor[9];
        if (candidate != 0xFF && candidate != excluded &&
            ((selected = D_800D2350 + candidate * 0x10, selected[0xE] == type) || type == 0xFF)) {
            result = candidate;
            if (selected[0xF] == preferred) {
                return candidate;
            }
        }
        next = cursor[10];
        i += 2;
        if (next != 0xFF && next != excluded &&
            ((selectedNext = D_800D2350 + next * 0x10, selectedNext[0xE] == type) || type == 0xFF)) {
            result = next;
            if (selectedNext[0xF] == preferred) {
                return next;
            }
        }
        cursor += 2;
    } while (i != 5);
    return result;
}

/* Select the nearer route node and queue a clamped projection payload. */
void func_150891E8(u8 *record, u8 *actor) {
    extern u16 D_8008FDBC;
    extern s8 D_800D23A8;
    extern f32 D_8009DA08;
    extern f32 sqrtf(f32);
    extern void func_1512D560(u8 *, s32, void *);
    typedef struct {
        s16 x, y, z;
        u8 reserved[3];
        u8 neighbors[5];
        u8 kind;
        u8 routeClass;
    } ProjectionNode;
    u8 first;
    u8 next;
    ProjectionNode *node;
    ProjectionNode *candidateNode;
    u8 *payload;
    s32 i;
    s32 j;
    f32 currentDistance;
    f32 dx;
    f32 dz;
    f32 best;
    f32 dy;
    ProjectionNode *currentNode;
    u8 candidate;
    u8 current;
    u8 previous;
    volatile u8 preferred;
    f32 distance;
    u8 *object;
    f32 targetZ;

    i = *(s32 *)(actor + 0x318);
    if (i != 0) {
        if (D_8008FDBC & 0x40) {
            preferred = 1;
        } else {
            preferred = 0;
        }
        object = (u8 *)(u32)i;
        if (*(s8 *)(record + 0x30) == 2) {
            for (i = 0; i < D_80087290; i++) {
                node = (ProjectionNode *)D_800D2350 + i;
                if (node->kind == 5 && node->routeClass == 2) {
                    record[0x4A] = i;
                    record[0x4B] = i;
                    for (j = 0; j < 5; j++) {
                        if ((candidate = node->neighbors[j]) != 0xFF) {
                            i = D_800D23A8;
                            candidateNode = (ProjectionNode *)D_800D2350 + candidate;
                            if ((i == 0 && candidateNode->routeClass == 3) ||
                                (i != 0 && candidateNode->routeClass != 3)) {
                                record[0x4B] = candidate;
                            }
                        }
                    }
                    i = D_80087290;
                }
            }
            current = record[0x4B];
            previous = record[0x4A];
            first = current;
            best = D_8009DA08;
            do {
                node = (ProjectionNode *)D_800D2350 + current;
                next = func_1508907C(current, 0xFF, previous, preferred);
                previous = current;
                current = next;
                dx = *(f32 *)(actor + 0x14) - (f32)node->x;
                dz = *(f32 *)(actor + 0x1C) - (f32)node->z;
                distance = dx * dx + dz * dz;
                if (distance < best) {
                    best = distance;
                    record[0x4A] = previous;
                    record[0x4B] = next;
                }
            } while (first != current);
            func_1512D560(*(u8 **)(actor + 0x318), 5, 0);
            record[0x30] = 3;
        }
        current = record[0x4B];
        currentNode = (ProjectionNode *)D_800D2350 + current;
        previous = record[0x4A];
        node = (ProjectionNode *)D_800D2350 + previous;
        dx = *(f32 *)(actor + 0x14) - (f32)currentNode->x;
        dz = *(f32 *)(actor + 0x1C) - (f32)currentNode->z;
        currentDistance = dx * dx + dz * dz;
        dx = *(f32 *)(actor + 0x14) - (f32)node->x;
        dz = *(f32 *)(actor + 0x1C) - (f32)node->z;
        best = dx * dx + dz * dz;
        if (currentDistance < best) {
            record[0x4A] = current;
            record[0x4B] = func_1508907C(current, 0xFF, previous, preferred);
            node = currentNode;
            dx = *(f32 *)(actor + 0x14) - (f32)node->x;
            dz = *(f32 *)(actor + 0x1C) - (f32)node->z;
            best = currentDistance;
        }
        dy = *(f32 *)(actor + 0x18) - (f32)node->y;
        best = sqrtf(dy * dy + best);
        dx /= best;
        dy /= best;
        dz /= best;
        if (best > 1000.0f) {
            best = 1000.0f;
        }
        payload = record + 0x4C;
        *(u32 *)(payload + 0) = 0;
        *(f32 *)(payload + 0x20) = *(f32 *)(actor + 0x14);
        *(f32 *)(payload + 0x24) = *(f32 *)(actor + 0x18);
        *(f32 *)(payload + 0x28) = *(f32 *)(actor + 0x1C);
        *(f32 *)(payload + 0x14) = *(f32 *)(actor + 0x14) - dx * best;
        *(f32 *)(payload + 0x18) = *(f32 *)(actor + 0x18) - dy * best;
        targetZ = *(f32 *)(actor + 0x1C) - dz * best;
        *(u32 *)(payload + 4) = 0;
        *(f32 *)(payload + 0x30) = 30.0f;
        *(f32 *)(payload + 0x34) = 30.0f;
        *(f32 *)(payload + 0x2C) = 0.0f;
        *(f32 *)(payload + 0x1C) = targetZ;
        func_1512D560(*(u8 **)(actor + 0x318), 7, payload);
        *(f32 *)(object + 0x19C) = 30.0f;
        *(f32 *)(object + 0x1A4) = 30.0f;
        *(f32 *)(object + 0x1A0) = 30.0f;
        *(f32 *)(object + 0x1A8) = 30.0f;
    }
}

/* Queue a route stop or interpolate its six-channel spline payload. */
void func_150896EC(u8 *record, u8 *actor, s32 stop) {
    extern s8 D_800D23A8;
    extern s32 D_800BE9E4;
    extern f32 D_8009DA0C;
    extern f32 D_8009DA10;
    extern f64 D_8009DA18;
    extern void func_1512D560(u8 *, s32, void *);
    extern f32 func_150497E0(f32 *, s32, f32);
    f32 phase;
    u8 *xCursor;
    f32 *yCursor;
    f32 *zCursor;
    f32 *targetXCursor;
    f32 *targetYCursor;
    f32 *targetZCursor;
    f32 x[4];
    f32 y[4];
    f32 z[4];
    f32 targetX[4];
    f32 targetY[4];
    f32 targetZ[4];
    f32 angle;
    s32 previousValid;
    s32 i;
    u8 routeClass;
    u8 id;
    u8 next;
    u8 old;
    u8 *node;
    u8 *recordCursor;
    u8 *payload;

    node = *(u8 **)(actor + 0x318);
    if (node != 0) {
        xCursor = node;
        if (stop != 0) {
            payload = record + 0x4C;
            *(s32 *)(payload + 0x10) = 120;
            *(f32 *)(payload + 0x0C) = D_8009DA0C;
            func_1512D560(*(u8 **)(actor + 0x318), 10, payload);
            func_1512D560(*(u8 **)(actor + 0x318), 6, (void *)(u32)((u8 *)xCursor)[0x23D]);
            record[0x49] = 0;
        } else {
            if (*(s8 *)(record + 0x49) == 0) {
                routeClass = D_800D23A8 + 1;
                for (i = 0; i < D_80087290; i++) {
                    node = D_800D2350 + i * 16;
                    if (node[14] == 6 && node[15] == routeClass) {
                        record[0x44] = i;
                        i = D_80087290;
                    }
                }
                id = func_1508907C(record[0x44], 6, 255, 0);
                record[0x45] = id;
                next = func_1508907C(id, 6, record[0x44], 0);
                record[0x46] = next;
                record[0x47] = func_1508907C(next, 6, record[0x45], 0);
                *(f32 *)(record + 0x38) = *(f32 *)(actor + 0x14);
                *(f32 *)(record + 0x3C) = *(f32 *)(actor + 0x18);
                *(f32 *)(record + 0x40) = *(f32 *)(actor + 0x1C);
                *(f32 *)(record + 0x34) = 0.0f;
                func_1512D560(*(u8 **)(actor + 0x318), 5, (void *)(u32)((u8 *)xCursor)[0x23D]);
                record[0x49] = 1;
            }
            *(f32 *)(record + 0x34) += D_8009DA10 * (f32)D_800BE9E4;
            if (*(f32 *)(record + 0x34) >= 1.0f) {
                previousValid = record[0x46];
                if (previousValid == 255) {
                    *(f32 *)(record + 0x34) = 1.0f;
                } else {
                    i = record[0x47];
                    old = record[0x45];
                    record[0x45] = previousValid;
                    *(f32 *)(record + 0x34) -= 1.0f;
                    record[0x46] = i;
                    record[0x44] = old;
                    record[0x47] = func_1508907C(i, 6, previousValid, 0);
                }
            }
            previousValid = 0;
            recordCursor = record;
            xCursor = (u8 *)x;
            yCursor = y;
            zCursor = z;
            targetXCursor = targetX;
            targetYCursor = targetY;
            targetZCursor = targetZ;
            do {
                id = recordCursor[0x44];
                if (id != 255) {
                    previousValid = 1;
                    func_15086CBC(id, (f32 *)xCursor, yCursor, zCursor);
                    func_15086CBC(func_1508907C(recordCursor[0x44], 4, 255, 0),
                        targetXCursor, targetYCursor, targetZCursor);
                } else if (previousValid == 1) {
                    previousValid = 0;
                    angle = (f32)((f64)*(f32 *)(actor + 0x40) * 0.01745);
                    *(f32 *)xCursor = *(f32 *)(record + 0x38) - sinf(angle) * 500.0f;
                    *yCursor = *(f32 *)(record + 0x3C) + 180.0f;
                    *zCursor = *(f32 *)(record + 0x40) - cosf(angle) * 500.0f;
                    *targetXCursor = *(f32 *)(record + 0x38);
                    *targetYCursor = *(f32 *)(record + 0x3C) + 120.0f;
                    *targetZCursor = *(f32 *)(record + 0x40);
                } else {
                    *(f32 *)xCursor = (*(f32 *)(xCursor - 4) - *(f32 *)(xCursor - 8)) + *(f32 *)(xCursor - 4);
                    *yCursor = (yCursor[-1] - yCursor[-2]) + yCursor[-1];
                    *zCursor = (zCursor[-1] - zCursor[-2]) + zCursor[-1];
                    *targetXCursor = (targetXCursor[-1] - targetXCursor[-2]) + targetXCursor[-1];
                    *targetYCursor = (targetYCursor[-1] - targetYCursor[-2]) + targetYCursor[-1];
                    *targetZCursor = (targetZCursor[-1] - targetZCursor[-2]) + targetZCursor[-1];
                }
                targetZCursor++;
                recordCursor++;
                xCursor += 4;
                yCursor++;
                zCursor++;
                targetXCursor++;
                targetYCursor++;
            } while (targetZCursor != targetZ + 4);
            phase = *(f32 *)(record + 0x34);
            payload = record + 0x4C;
            *(f32 *)(payload + 0x14) = func_150497E0(x, 0, phase);
            *(f32 *)(payload + 0x18) = func_150497E0(y, 0, phase);
            *(f32 *)(payload + 0x1C) = func_150497E0(z, 0, phase);
            *(f32 *)(payload + 0x20) = func_150497E0(targetX, 0, phase);
            *(f32 *)(payload + 0x24) = func_150497E0(targetY, 0, phase);
            *(f32 *)(payload + 0x28) = func_150497E0(targetZ, 0, phase);
            *(u32 *)(payload + 0) = 0;
            *(u32 *)(payload + 4) = 0;
            *(f32 *)(payload + 0x30) = 30.0f;
            *(f32 *)(payload + 0x34) = 30.0f;
            *(f32 *)(payload + 0x2C) = 0.0f;
            func_1512D560(*(u8 **)(actor + 0x318), 7, payload);
        }
    }
}

void func_15089BB0() {
    D_800D23B0 = 0;
}

extern s32 D_800D2E48;
extern s32 D_800D23B0;
extern s8 D_800E0BD0;
extern f32 D_800872B0[];
extern f32 D_800872F8[];
extern s8 D_800872F0[];
u8 *func_1509B570(s32 key);
void func_1508BC20(void);

/* Select the supported asset context, then reset and seed its sixteen rows. */
s32 func_15089BC0(void) {
    u8 *data;
    s32 offset;
    s32 key;

    key = D_800D2E48;
    data = func_1509B570(key);

    if (data == NULL) {
        return 0;
    }
    switch (key) {
        case 0xB9:
            D_800D23B0 = (s32)data;
            break;
        case 0xB8:
            D_800D23B0 = (s32)data;
            break;
        case 0xBB:
            D_800D23B0 = (s32)data;
            break;
        case 0xBA:
            D_800D23B0 = (s32)data;
            break;
        case 0xB7:
            D_800D23B0 = (s32)data;
            break;
        case 0xBD:
            D_800D23B0 = (s32)data;
            break;
        case 0xBE:
            D_800D23B0 = (s32)data;
            break;
        default:
            D_800D23B0 = 0;
            return 0;
    }
    func_1508BC20();
    ((u8 *)D_800D23B0)[0x1700] = 0;
    ((u8 *)D_800D23B0)[0x1701] = 0;
    ((u8 *)D_800D23B0)[0x1703] = 0;
    ((u8 *)D_800D23B0)[0x1702] = 0;
    ((u8 *)D_800D23B0)[0x1704] = 0;
    *(s16 *)((u8 *)D_800D23B0 + 0x16BC) = key;
    *(f32 *)((u8 *)D_800D23B0 + 0x16B8) = D_800872B0[D_800E0BD0];
    ((u8 *)D_800D23B0)[0x1745] = 0;
    for (offset = 0; offset < 0x40; offset += 4) {
        *(s32 *)((u8 *)D_800D23B0 + 0x16C0 + offset) = 0;
        *(f32 *)((u8 *)D_800D23B0 + 0x1868 + offset) = D_800872F8[D_800E0BD0];
        *(f32 *)((u8 *)D_800D23B0 + 0x17A8 + offset) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + 0x17E8 + offset) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + 0x1828 + offset) = 0.0f;
    }
    *(s32 *)((u8 *)D_800D23B0 + 0xC) = D_800872F0[D_800E0BD0];
    return 0;
}

extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern f32 D_8009DA44;
extern f32 D_8009DA48;
extern f32 D_8009DA4C;
extern f32 D_8009DA50;
extern f32 D_8009DA54;
extern f32 D_8009DA58;

/* Select the first eligible actor with the greatest distance-weighted sine score. */
s32 func_15089F9C(s32 slot) {
    u8 *state = (u8 *)D_800D23B0;
    s32 *states = (s32 *)(state + 0xE64);
    u32 activeMask = *(u32 *)(state + 0x14);
    s32 count = *(s32 *)(state + 0x10);
    s32 selected = -1;
    s32 slotOffset = slot * 4;
    s32 i;
    u32 bit;
    u8 *actor;
    u8 *sourceActor;
    f32 minimum;
    f32 maximum;
    f32 best;
    f32 factor;
    f32 dx;
    f32 dz;
    f32 distance;
    f32 score;
    f32 phase;

    if (*(s32 *)(state + slotOffset + 0x15C) == 0) {
        minimum = D_8009DA44;
        maximum = D_8009DA48;
    } else {
        minimum = D_8009DA4C;
        maximum = 8000.0f;
    }
    best = D_8009DA50;
    if (count > 0) {
        phase = D_8009DA54;
        i = 0;
        do {
            bit = 1U << i;
            if ((states[i] != 3) && (activeMask & bit) &&
                (*(u32 *)((u8 *)D_800D23B0 + slotOffset + 0x16C0) & (bit << 16))) {
                factor = D_8009DA58 / (maximum - minimum);
                actor = D_800CC2D0 + i * 0x32C;
                if (actor != 0) {
                    sourceActor = D_800CC2D0 + slot * 0x32C;
                    dx = *(f32 *)(sourceActor + 0x14) - *(f32 *)(actor + 0x14);
                    dz = *(f32 *)(sourceActor + 0x1C) - *(f32 *)(actor + 0x1C);
                    distance = sqrtf(dx * dx + dz * dz);
                } else {
                    distance = 32000.0f;
                }
                if (maximum < distance) {
                    distance = maximum;
                }
                if (distance < minimum) {
                    distance = minimum;
                }
                score = sinf((distance - minimum) * factor + phase) + 1.0f;
                if (best < score) {
                    best = score;
                    selected = i;
                }
            }
        } while (++i < count);
    }
    return selected;
}

extern s32 D_800D23B0;
extern s8 D_8008FD90;
extern u8 D_800CC2D0[];
s32 func_150859AC(s16 slot, s16 field);
f32 sqrtf(f32 value);

/* Rebuild one sorted neighbor row and publish its unweighted minimum distance. */
s32 func_1508A1BC(void) {
    u8 *state;
    s32 *groups;
    s32 *states;
    s32 *active;
    s32 *teams;
    s32 *neighbors;
    s32 *scores;
    s32 count;
    u32 enabled;
    s32 slot;
    s32 start;
    s32 group;
    u32 mask;
    s32 used;
    s32 nearest;
    s32 i;
    s32 position;
    s32 copy;
    s8 primaryCount;
    s16 mode;
    s32 distance;
    s32 score;
    f32 dx;
    f32 dz;

    state = (u8 *)D_800D23B0;
    groups = (s32 *)(state + 0xE64);
    count = *(s32 *)(state + 0x10);
    enabled = *(u32 *)(state + 0x14);
    states = (s32 *)(state + 0x15C);
    active = (s32 *)(state + 0x39C);
    teams = (s32 *)(state + 0x9C);
    neighbors = (s32 *)(state + 0x5DC);
    scores = (s32 *)(state + 0x9DC);
    *(s8 *)(state + 0x1704) = (s8)(*(s8 *)(state + 0x1704) + 1);
    state = (u8 *)D_800D23B0;
    slot = *(s8 *)(state + 0x1704);
    if (*(s32 *)(state + 0x10) == slot) {
        *(s8 *)(state + 0x1704) = 0;
        state = (u8 *)D_800D23B0;
        slot = *(s8 *)(state + 0x1704);
    }
    start = slot * 16;
    used = 0;
    nearest = 32000;
    if (!(enabled & (1u << ((u32)slot & 31)))) {
        for (i = 0; i != 64; i += 16) {
            *(s32 *)((u8 *)neighbors + start * 4 + i + 0) = -1;
            *(s32 *)((u8 *)neighbors + start * 4 + i + 4) = -1;
            *(s32 *)((u8 *)neighbors + start * 4 + i + 8) = -1;
            *(s32 *)((u8 *)neighbors + start * 4 + i + 12) = -1;
        }
        return 0;
    }
    group = groups[slot];
    mask = *(u32 *)(state + slot * 4 + 0x16C0);
    for (i = 0; i < count; i++) {
        if ((active[i] > 0) && (group != groups[i])) {
            primaryCount = D_8008FD90;
            mode = *(s16 *)((u8 *)D_800D23B0 + 0x16BC);
            if ((u32)(D_800CC2D0 + (u32)i * 0x32C) != 0) {
                dx = *(f32 *)(D_800CC2D0 + slot * 0x32C + 0x14) - *(f32 *)(D_800CC2D0 + (u32)i * 0x32C + 0x14);
                dz = *(f32 *)(D_800CC2D0 + slot * 0x32C + 0x1C) - *(f32 *)(D_800CC2D0 + (u32)i * 0x32C + 0x1C);
                distance = (s32)sqrtf(dx * dx + dz * dz);
            } else {
                distance = 32000;
            }
            score = distance;
            if (teams[slot] != teams[i]) {
                score = (s32)((u32)score + 500u);
            }
            if (mask & (0x10000u << ((u32)i & 31))) {
                if ((score >= 3001) && (D_800CC2D0[(u32)i * 0x32C + 0x65] != 0)) {
                    score = -1;
                }
            } else {
                if (i >= primaryCount) {
                    score = (s32)((u32)score * 2u);
                }
                if ((mode != 0xB8) && ((states[i] == 2) || (states[i] == 3))) {
                    score = -1;
                }
            }
            if (mode == 0xB7) {
                if (score == -1) {
                    score = distance;
                }
                if (D_800CC2D0[(u32)i * 0x32C + 0x13C] != 0) {
                    if (i >= primaryCount) {
                        score = (s32)((u32)score * 2u);
                    }
                    score = score / (s32)((u32)func_150859AC((s16)i, 6) + 2u);
                    primaryCount = D_8008FD90;
                }
            }
            if ((i < primaryCount) && (score != -1)) {
                score = (s32)((f32)score * *(f32 *)((u8 *)D_800D23B0 + 0x16B8));
            }
            if (score >= 0) {
                position = 0;
                while ((position < used) && (scores[start + position] < score)) {
                    position++;
                }
                copy = used;
                if (position < used) {
                    if (((used - position) & 3) != 0) {
                        do {
                        neighbors[start + copy] = neighbors[start + copy - 1];
                        scores[start + copy] = scores[start + copy - 1];
                        copy--;
                        } while (copy != used - ((used - position) & 3));
                    }
                    if (copy != position) {
                        do {
                        neighbors[start + copy - 0] = neighbors[start + copy - 1];
                        scores[start + copy - 0] = scores[start + copy - 1];
                        neighbors[start + copy - 1] = neighbors[start + copy - 2];
                        scores[start + copy - 1] = scores[start + copy - 2];
                        neighbors[start + copy - 2] = neighbors[start + copy - 3];
                        scores[start + copy - 2] = scores[start + copy - 3];
                        neighbors[start + copy - 3] = neighbors[start + copy - 4];
                        scores[start + copy - 3] = scores[start + copy - 4];
                        copy -= 4;
                        } while (copy != position);
                    }
                }
                neighbors[start + position] = i;
                used++;
                scores[start + position] = score;
            }
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }
    i = used;
    if (used < 16) {
        if (((16 - used) & 3) != 0) {
            do {
                neighbors[start + i] = -1;
                i++;
            } while (i != used + ((16 - used) & 3));
        }
        if (i != 16) {
            copy = i * 4;
            do {
                *(s32 *)((u8 *)neighbors + start * 4 + copy + 0) = -1;
                *(s32 *)((u8 *)neighbors + start * 4 + copy + 4) = -1;
                *(s32 *)((u8 *)neighbors + start * 4 + copy + 8) = -1;
                *(s32 *)((u8 *)neighbors + start * 4 + copy + 12) = -1;
                copy += 16;
            } while (copy != 64);
        }
    }
    state = (u8 *)D_800D23B0;
    if ((u32)state + 0x51Cu != 0) {
        *(s32 *)(state + slot * 4 + 0x51C) = nearest;
    }
    return 0;
}

extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern u8 D_800E0BB8[];
extern s32 D_800BE9E4;
extern s8 D_800E0BD0;
extern s16 D_800872C4[];
extern s8 D_800872D0[];
extern s8 D_800872E0[];
extern s8 D_800872E8[];
extern f32 D_800872F8[];
extern u8 *D_800BE628;
extern s32 D_80082FA0;
extern u8 D_8009DA20[];
s32 func_150859AC(s16, s16);
s32 func_15085DA8(f32);
void func_1508EC5C(s32, s32);
s32 func_1508DAEC(s32, s32);
void func_1508EBF8(s32, s32);
s32 func_1508CAD8(s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);
void func_1508B3F8(void);
void func_1504332C(s32, s32, s32, s32);
s32 func_15042D94(s32, s32, s32, void *, ...);

/* Advance actor timers, state transitions and steering; return changed slots. */
s32 func_1508A6FC(void) {
    s32 offset;
    s32 slot;
    u8 *actor;
    s32 first;
    u32 bit;
    s32 group;
    s32 actorAction;
    u32 changed;
    s32 *status;
    s32 previousTimer;
    s32 value;
    s32 started;
    u32 active;
    u32 seen;
    s32 count;
    s32 expired;
    s32 *groups;
    s32 *latches;
    s32 *actions;
    u8 *address;
    s32 *states;
    s32 *elapsed;
    s32 *timers;
    s32 *cooldowns;
    s32 *timeouts;
    s32 *events;
    u8 *context;
    s32 *groupCounts;
    s32 *scores;
    u8 idle;
    s32 *reset;
    s32 index;
    s32 *band;
    s32 *counter;
    u8 *row;
    s16 limit;
    s8 steering;
    u16 flags;
    s32 halfWidth;

    context = (u8 *)D_800D23B0;
    changed = 0;
    slot = 0;
    active = *(u32 *)(context + 0x14);
    seen = *(u32 *)(context + 0x18);
    count = *(s32 *)(context + 0x10);
    groups = (s32 *)(D_800D23B0 + 0xE64);
    latches = (s32 *)(D_800D23B0 + 0x35C);
    actions = (s32 *)(D_800D23B0 + 0x31C);
    states = (s32 *)(D_800D23B0 + 0x19C);
    elapsed = (s32 *)(D_800D23B0 + 0x21C);
    timers = (s32 *)(D_800D23B0 + 0x29C);
    cooldowns = (s32 *)(D_800D23B0 + 0x25C);
    timeouts = (s32 *)(D_800D23B0 + 0x41C);
    events = (s32 *)(D_800D23B0 + 0x3DC);
    groupCounts = (s32 *)(D_800D23B0 + 0xDDC);
    scores = (s32 *)(D_800D23B0 + 0x1574);
    address = (u8 *)D_800D23B0 + 0x1C;
    row = (u8 *)D_800D23B0 + 0x39C;
    context = (u8 *)D_800D23B0 + 0x9C;
    if (count > 0) {
        reset = (s32 *)address;
        status = (s32 *)row;
        band = (s32 *)context;
        offset = 0;
        do {
            bit = 1U << slot;
            *reset = 0;
            first = 0;
            value = active & bit;
            if (value == 0) {
                if (!(seen & bit)) {
                    first = 1;
                }
                seen |= bit;
            }
            if (value != 0 || first != 0) {
                actor = D_800CC2D0 + slot * 0x32C;
                group = *(s32 *)((u8 *)groups + offset);
                idle = 1;
                if (group != 0 && *(s16 *)((u8 *)D_800D23B0 + 0x16BC) == 0xB9) {
                    actor[0x1E4] = 1;
                }
                context = (u8 *)latches + offset;
                previousTimer = *(s32 *)((u8 *)timers + offset);
                *(s32 *)((u8 *)elapsed + offset) += D_800BE9E4;
                *(s32 *)((u8 *)timers + offset) += D_800BE9E4;
                *(s32 *)((u8 *)cooldowns + offset) -= D_800BE9E4;
                if (*(s32 *)((u8 *)cooldowns + offset) <= 0) {
                    *(s32 *)((u8 *)cooldowns + offset) = 0;
                }
                *(s32 *)((u8 *)timeouts + offset) -= D_800BE9E4;
                if (*(s32 *)((u8 *)timeouts + offset) <= 0) {
                    *(s32 *)((u8 *)timeouts + offset) = 0;
                }
                *(s32 *)((u8 *)scores + offset) -= D_800BE9E4;
                if (*(s32 *)((u8 *)scores + offset) < 0) {
                    *(s32 *)((u8 *)scores + offset) = 0;
                }
                if (*(s32 *)((u8 *)states + offset) == 3 && (*(s32 *)((u8 *)cooldowns + offset) & 0x1F) >= 0x1D) {
                    func_1508EC5C(slot, 0x8000);
                }
                *(s32 *)((u8 *)events + offset) = D_800E0BB8[slot];
                D_800E0BB8[slot] &= 0x7F;
                if ((u8 *)D_800D23B0 != (u8 *)-0x4DC) {
                    *(s32 *)((u8 *)D_800D23B0 + offset + 0x4DC) =
                        (*(u8 **)(actor + 0x31C))[0x19A];
                }
                *status = func_150859AC((s16)slot, 4);
                *band = func_15085DA8(*(f32 *)(actor + 0x18));
                if (*status == 0 || first != 0 || actor[0x2FD] != 0) {
                    if (*(s32 *)context == 0) {
                        actorAction = actor[0x20F];
                        if (actorAction != 0xFF) {
                            *(s32 *)((u8 *)D_800D23B0 + offset + 0x59C) = actorAction;
                        } else {
                            *(s32 *)((u8 *)D_800D23B0 + offset + 0x59C) = -1;
                        }
                        *(s32 *)context = 1;
                        *(s32 *)((u8 *)cooldowns + offset) = 0;
                        *(s32 *)((u8 *)states + offset) = 0;
                        *(s32 *)((u8 *)D_800D23B0 + offset + 0x5C) = 1;
                        *(s32 *)((u8 *)D_800D23B0 + offset + 0x11C) = -1;
                        counter = groupCounts + group;
                        *counter -= 1;
                        value = *(s32 *)((u8 *)events + offset) & 0x7F;
                        if (value < count) {
                            index = groups[value];
                            if (group != index) {
                                counter = groupCounts + index;
                                *counter += 1;
                            }
                        }
                        if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB9) {
                            *(s32 *)((u8 *)D_800D23B0 + offset + 0xFF0) = 0;
                            func_1508DAEC(slot, 1);
                        }
                        changed |= bit;
                    }
                } else {
                    *(s32 *)context = 0;
                }
                value = *(s32 *)((u8 *)actions + offset);
                if (value != 0 && *(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB8) {
                    expired = 0;
                    if (*(s32 *)((u8 *)states + offset) != 1 && *(s32 *)((u8 *)elapsed + offset) < 0x1E) {
                        actorAction = actor[0x232];
                        actor[0x222] = value - 2;
                        if (actorAction != 4 && actorAction != 5) {
                            func_1508EBF8(slot, 4);
                        }
                        if (actorAction == 4) {
                            *(s32 *)((u8 *)elapsed + offset) = 0;
                        }
                        if (actorAction == 5) {
                            *(s32 *)((u8 *)elapsed + offset) = 0x1E;
                            *(f32 *)((u8 *)D_800D23B0 + offset + 0x1868) = D_800872F8[D_800E0BD0];
                            *(f32 *)((u8 *)D_800D23B0 + offset + 0x17A8) =
                                func_150ADA68() * 50.0f + *(f32 *)(actor + 0x14);
                            *(f32 *)((u8 *)D_800D23B0 + offset + 0x17E8) = *(f32 *)(actor + 0x18) + 40.0f;
                            *(f32 *)((u8 *)D_800D23B0 + offset + 0x1828) =
                                func_150ADA68() * 50.0f + *(f32 *)(actor + 0x1C);
                            value = *(s32 *)((u8 *)actions + offset);
                            if (value - 2 >= 2) {
                                address = D_800CC2D0 + value * 0x32C - 0x658;
                                row = (u8 *)D_800D23B0 + offset;
                                *(f32 *)(row + 0x17A8) +=
                                    (*(f32 *)(address + 0x14) - *(f32 *)(actor + 0x14)) * 0.5f;
                                row = (u8 *)D_800D23B0 + offset;
                                *(f32 *)(row + 0x1828) +=
                                    (*(f32 *)(address + 0x1C) - *(f32 *)(actor + 0x1C)) * 0.5f;
                            }
                        }
                    }
                    idle = 0;
                    value = *(s32 *)((u8 *)timers + offset);
                    started = 0;
                    index = D_800E0BD0;
                    if (D_800872D0[index] < value) {
                        *(s32 *)((u8 *)timers + offset) = 0;
                        previousTimer = -1;
                        index = D_800E0BD0;
                        /* Read back through the retained slot cursor. */
                        value = timers[slot];
                    }
                    if (value >= 0 && previousTimer < 0) {
                        started = 1;
                    }
                    limit = D_800872C4[index];
                    if (limit != -1 && *(s32 *)((u8 *)elapsed + offset) >= limit) {
                        expired = 1;
                    }
                    row = (u8 *)D_800D23B0 + slot;
                    steering = *(s8 *)(row + 0x1725);
                    *(s8 *)(row + 0x1725) = steering + ((*(s8 *)(row + 0x1705) - steering) >> 2);
                    row = (u8 *)D_800D23B0 + slot;
                    steering = *(s8 *)(row + 0x1735);
                    *(s8 *)(row + 0x1735) = steering + ((*(s8 *)(row + 0x1715) - steering) >> 2);
                    row = (u8 *)D_800D23B0 + slot;
                    if (func_1508CAD8(slot, *(s32 *)((u8 *)actions + offset) - 2, started, expired,
                        *(s8 *)(row + 0x1725), *(s8 *)(row + 0x1735)) != 0 && *(s32 *)((u8 *)states + offset) != 1) {
                        *(s32 *)((u8 *)elapsed + offset) = 0;
                    }
                    if (*(s32 *)((u8 *)timers + offset) == 0) {
                        ((u8 *)D_800D23B0)[slot + 0x1705] = 0;
                        ((u8 *)D_800D23B0)[slot + 0x1715] = 0;
                        if (D_800872E8[D_800E0BD0] < (s32)(func_150ADA68() * 100.0f)) {
                            if (func_150ADA68() > 0.5f) {
                                ((u8 *)D_800D23B0)[slot + 0x1705] = -50;
                            } else {
                                ((u8 *)D_800D23B0)[slot + 0x1705] = 50;
                            }
                            if (func_150ADA68() > 0.5f) {
                                ((u8 *)D_800D23B0)[slot + 0x1715] = 50;
                            } else {
                                ((u8 *)D_800D23B0)[slot + 0x1715] = 0;
                            }
                        }
                    }
                }
                if (idle != 0 && *(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB8) {
                    *(s32 *)((u8 *)timers + offset) = -D_800872E0[D_800E0BD0];
                }
                flags = *(u16 *)(actor + 0x22C);
                *(u16 *)(actor + 0x22C) = flags & 0xFDFF;
                if ((flags & 0x200) || (*(s32 *)((u8 *)events + offset) & 0x80)) {
                    *(s32 *)((u8 *)states + offset) = 0;
                    *reset = 1;
                }
                if ((*(u8 **)(actor + 0x31C))[0x1AC] != 0) {
                    *(s32 *)((u8 *)cooldowns + offset) = 0x14;
                }
            } else {
                *status = 0;
                *band = -1;
            }
            slot++;
            band++;
            status++;
            reset++;
            offset += 4;
        } while (slot != count);
    }
    *(u32 *)((u8 *)D_800D23B0 + 0x18) = seen;
    if (D_800BE9E4 != 0) {
        *(f32 *)((u8 *)D_800D23B0 + 0x16B4) = (f32)D_800BE9E4;
    } else {
        *(f32 *)((u8 *)D_800D23B0 + 0x16B4) = 1.0f;
    }
    if ((u8 *)D_800D23B0 != (u8 *)-0x55C) {
        func_1508B3F8();
    }
    if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) == 0xB9) {
        halfWidth = (s32)(*(f32 *)(D_800BE628 + 0x30) - *(f32 *)(D_800BE628 + 0x2C)) >> 1;
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        actor = D_800CC2D0;
        index = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (actor[0x128] == 0) {
                    row = D_800BE628 + index * 0x180;
                    func_15042D94((s32)(*(f32 *)(row + 0x2C) + (f32)halfWidth),
                        (s32)(*(f32 *)(row + 0x24) + 6.0f), 1, D_8009DA20, scores[index] / 60);
                }
                index++;
                actor += 0x32C;
            } while (D_80082FA0 >= index);
        }
    }
    return changed;
}

s32 func_1508B194(s32 arg0) {
    if (arg0 >= D_8008FD90) {
        return 0;
    }
    return *(s16 *) (D_8008FDD4 + arg0 * 12 + 0x70);
}

void func_1508B1D4(s32 arg0) {
    if (arg0 < D_8008FD90) {
        *(u16 *) (D_8008FDD4 + arg0 * 12 + 0x70) = 0;
    }
}

void func_1508B20C(f32 x, f32 y, f32 z, f32 radius) {
    u8 *base;
    s32 index;

    base = (u8 *)D_800D23B0;
    if (base != NULL) {
        if (*(s8 *)(base + 0x1745) < 8) {
            index = (*(s8 *)(base + 0x1745))++;
            *(s16 *)((u8 *)D_800D23B0 + index * 12 + 0x174C) = (s16)(s32)x;
            *(s16 *)((u8 *)D_800D23B0 + index * 12 + 0x174E) = (s16)(s32)y;
            *(s16 *)((u8 *)D_800D23B0 + index * 12 + 0x1750) = (s16)(s32)z;
            *(f32 *)((u8 *)D_800D23B0 + index * 12 + 0x1748) = radius * radius;
        }
    }
}

typedef struct NeighborVisitQueryB3020 {
    f32 x;
    f32 z;
    f32 threshold;
    f32 distances[8];
    s16 count;
    u8 ids[8];
    u8 visited[32];
} NeighborVisitQueryB3020;

void func_1508B2A8(u8 id, NeighborVisitQueryB3020 *query) {
    u8 *node;
    u8 *walk;
    s32 i;
    f32 x;
    f32 z;

    query->visited[id >> 3] |= 1 << (id & 3);
    node = D_800D2350 + id * 16;
    x = (f32)*(s16 *)(node + 0) - query->x;
    z = (f32)*(s16 *)(node + 4) - query->z;
    z = x * x + z * z;
    if (query->threshold < z) {
        if (query->count < 8) {
            ((u8 *)query)[query->count + 0x2E] = id;
            *(f32 *)((u8 *)query + query->count * 4 + 0xC) = z;
            (query->count)++;
        }
    } else {
        for (i = 0, walk = node; i < 5; i++) {
            id = walk[9];
            if (id != 0xFF) {
                if (!(query->visited[(u8)(id / 1) >> 3] & (1 << ((u8)(id / 1) & 3)))) {
                    func_1508B2A8(id, query);
                }
            }
            walk++;
        }
    }
}

/* Resolve queued zones into per-player neighbor labels. */
void func_1508B3F8(void) {
    s32 i;
    NeighborVisitQueryB3020 *context;
    u8 *actor;
    u8 *nodes;
    u8 *node;
    s32 player;
    s32 *selections;
    s32 ready;
    s32 root;
    s32 best;
    s32 j;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    NeighborVisitQueryB3020 query;
    f32 dz;
    f32 minimum;
    u8 *ids;
    u8 *distances;
    u8 *end;
    u8 *zone;
    s32 remainder;

    context = &query;
    selections = (s32 *)(D_800D23B0 + 0x55C);
    zone = (u8 *)D_800D23B0 + 0x1748;
    for (i = 0; i < D_8008FD8C; i++) {
        if (selections[i] != -1) {
            selections[i] = -2;
        }
    }
    for (i = 0; i < *(s8 *)((u8 *)D_800D23B0 + 0x1745); i++, zone += 12) {
        query.threshold = *(f32 *)(zone + 0);
        x = (f32)*(s16 *)(zone + 4);
        y = (f32)*(s16 *)(zone + 6);
        z = (f32)*(s16 *)(zone + 8);
        ready = 0;
        for (player = D_8008FD90, actor = D_800CC2D0 + player * 0x32C;
             player < D_8008FD8C; player++, actor += 0x32C) {
            dz = *(f32 *)(actor + 0x18) - y;
            if (dz < 200.0f && -100.0f < dz) {
                dx = *(f32 *)(actor + 0x14) - x;
                dz = *(f32 *)(actor + 0x1C) - z;
                if (dx * dx + dz * dz < query.threshold + 100.0f) {
                    best = 0xFF;
                    minimum = D_8009DA5C;
                    if (!ready) {
                        context->count = 0;
                        ready = 1;
                        root = func_15085DF8(x, y, z, 0, func_15085DA8(y));
                        if (root != -1) {
                            context->x = x;
                            context->z = z;
                            context->count = 0;
                            bzero(context->visited, 32);
                            func_1508B2A8((u8)root, context);
                        }
                    }
                    /* Keep the remainder-first, four-candidate retail scan. */
                    j = 0;
                    if (context->count > 0) {
                        nodes = D_800D2350;
                        remainder = context->count & 3;
                        if (remainder) {
                            do {
                                node = nodes + context->ids[j] * 16;
                                dx = (f32)*(s16 *)(node + 0) - *(f32 *)(actor + 0x14);
                                dz = (f32)*(s16 *)(node + 4) - *(f32 *)(actor + 0x1C);
                                dz = dx * dx + dz * dz;
                                if (dz < context->distances[j] && dz < minimum) {
                                    best = context->ids[j];
                                    minimum = dz;
                                }
                                j++;
                            } while (j != remainder);
                            if (j == context->count) {
                                goto selection;
                            }
                        }
                        ids = (u8 *)context + j;
                        distances = (u8 *)context + j * 4;
                        end = (u8 *)context + context->count * 4;
                        do {
                            node = nodes + ids[46] * 16;
                            dx = (f32)*(s16 *)(node + 0) - *(f32 *)(actor + 0x14);
                            dz = (f32)*(s16 *)(node + 4) - *(f32 *)(actor + 0x1C);
                            dz = dx * dx + dz * dz;
                            if (dz < *(f32 *)(distances + 12) && dz < minimum) {
                                best = ids[46];
                                minimum = dz;
                            }
                            node = nodes + ids[47] * 16;
                            dx = (f32)*(s16 *)(node + 0) - *(f32 *)(actor + 0x14);
                            dz = (f32)*(s16 *)(node + 4) - *(f32 *)(actor + 0x1C);
                            dz = dx * dx + dz * dz;
                            if (dz < *(f32 *)(distances + 16) && dz < minimum) {
                                best = ids[47];
                                minimum = dz;
                            }
                            node = nodes + ids[48] * 16;
                            dx = (f32)*(s16 *)(node + 0) - *(f32 *)(actor + 0x14);
                            dz = (f32)*(s16 *)(node + 4) - *(f32 *)(actor + 0x1C);
                            dz = dx * dx + dz * dz;
                            if (dz < *(f32 *)(distances + 20) && dz < minimum) {
                                best = ids[48];
                                minimum = dz;
                            }
                            node = nodes + ids[49] * 16;
                            dx = (f32)*(s16 *)(node + 0) - *(f32 *)(actor + 0x14);
                            dz = (f32)*(s16 *)(node + 4) - *(f32 *)(actor + 0x1C);
                            dz = dx * dx + dz * dz;
                            if (dz < *(f32 *)(distances + 24) && dz < minimum) {
                                best = ids[49];
                                minimum = dz;
                            }
                            distances += 16;
                            ids += 4;
                        } while (distances != end);
                    }
                  selection:
                    if (best != 0xFF) {
                        node = D_800D2350 + best * 16;
                        if (selections[player] != -2) {
                            *(s32 *)((u8 *)D_800D23B0 + player * 4 + 0x5C) = 1;
                        }
                        selections[player] = node[7];
                    }
                }
            }
        }
    }
    for (i = 0; i < D_8008FD8C; i++) {
        if (selections[i] < 0) {
            selections[i] = -1;
        }
    }
    *(s8 *)((u8 *)D_800D23B0 + 0x1745) = 0;
}

extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern f32 D_8009DA60;
extern f32 D_8009DA64;
s32 func_1508C5B8(s32 rowIndex, s32 pairBudget);
s32 func_1508A1BC(void);

/* Publish the first minimum weighted neighbor and its current X/Z distance. */
s32 func_1508B9BC(void) {
    s32 count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    s32 current = *(s32 *)((u8 *)D_800D23B0 + 4);
    s32 *active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    s32 *neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    s32 *distances = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    s32 *targets = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    s32 pairBudget = 1;
    s32 selected;
    s32 best;
    s32 i;
    s32 scan;
    s32 limit;
    s32 score;
    u8 *weights;
    u8 *actor;
    u8 *target;
    f32 weight;
    f32 targetScale;
    f32 weightScale;
    f32 dx;
    f32 dz;

    if (count >= 9) {
        pairBudget = 4;
    }
    func_1508C5B8(0, pairBudget);
    func_1508A1BC();
    weights = (u8 *)D_800D23B0 + current * 16 + 0x15B4;
    selected = -1;
    best = 10000000;
    if (count > 0) {
        targetScale = D_8009DA60;
        weightScale = D_8009DA64;
        i = 0;
        do {
            if ((active[i] > 0) && (i != current)) {
                score = -1;
                scan = i * 16;
                limit = scan + 16;
                while ((scan < limit) && (neighbors[scan] != -1)) {
                    if (neighbors[scan] == current) {
                        score = distances[scan];
                        scan = limit;
                    } else {
                        scan++;
                    }
                }
                if (score != -1) {
                    weight = (f32)(u32)weights[i] * weightScale;
                    if (targets[current] == i) {
                        weight *= targetScale;
                    }
                    score = (s32)((f32)score * weight);
                    if (score < best) {
                        best = score;
                        selected = i;
                    }
                }
            }
        } while (++i < count);
    }
    *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x49C) = selected;
    if (selected != -1) {
        actor = D_800CC2D0 + current * 0x32C;
        target = D_800CC2D0 + selected * 0x32C;
        dx = *(f32 *)(actor + 0x14) - *(f32 *)(target + 0x14);
        dz = *(f32 *)(actor + 0x1C) - *(f32 *)(target + 0x1C);
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) =
            (s32)sqrtf(dx * dx + dz * dz);
    } else {
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) = best;
    }
    return 0;
}

extern s8 D_8008FD8C;
extern s32 D_800D23B0;
f32 func_150ADA68(void);

/* Fill each weight row from a random cyclic origin with an upper-threshold bounce. */
void func_1508BC20(void) {
    s32 count = D_8008FD8C;
    u8 *weights = (u8 *)D_800D23B0 + 0x15B4;
    s32 divisor = count >> 1;
    s32 step;
    s8 used[16];
    s32 row;
    s32 i;
    s32 position;
    s32 direction;
    s32 value;
    s32 delta;

    if (divisor < 2) {
        divisor = 2;
    }
    step = 170 / divisor;
    for (row = 0; row < count; row++, weights += 16) {
        direction = -1;
        value = 85;
        delta = step;
        for (i = 0; i < 16; i++) {
            used[i] = 0;
        }
        /* The inclusive RNG endpoint is used without an initial index clamp. */
        position = (s32)(func_150ADA68() * (f32)count);
        if (func_150ADA68() > 0.5f) {
            direction = 1;
        }
        while (used[position] != 0) {
            position += direction;
            if (position < 0) {
                position = count - 1;
            }
            if (position >= count) {
                position = 0;
            }
        }
        used[position] = 1;
        for (i = 0; i < count; i++) {
            weights[position] = value < 256 ? value : 255;
            position++;
            if (position >= count) {
                position = 0;
            }
            value += delta;
            if (value >= 256) {
                delta = -delta;
            }
        }
    }
}

extern s32 D_800D23B0;

/* Assign opposite-team neighbors in two passes, penalizing repeated choices. */
s32 func_1508BF14(void) {
    s32 current = *(s32 *)((u8 *)D_800D23B0 + 4);
    s32 count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    s32 *flags = (s32 *)((u8 *)D_800D23B0 + 0x15C);
    s32 *active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    s32 *teams = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    s32 *costs = (s32 *)((u8 *)D_800D23B0 + 0x45C);
    s32 *targets = (s32 *)((u8 *)D_800D23B0 + 0x49C);
    s32 ownTeam = teams[current];
    s32 *neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    s32 *distances = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    s8 usageStorage[41];
    s8 *uses = usageStorage + 1;
    s32 pass;
    s32 i;
    s32 candidate;
    s32 special;
    s32 selected;
    s32 best;
    s32 scan;
    s32 limit;
    s32 score;
    s32 remainder;
    s8 *clear;
    s8 *end;

    /* Back the no-selection byte too; its value never participates in scoring. */
    usageStorage[0] = 0;
    i = 0;
    if (count > 0) {
        remainder = count & 3;
        if (remainder != 0) {
            clear = uses;
            do {
                i++;
                *clear++ = 0;
            } while (i != remainder);
        }
        if (i != count) {
            clear = uses + i;
            end = uses + count;
            do {
                clear += 4;
                clear[-4] = 0;
                clear[-3] = 0;
                clear[-2] = 0;
                clear[-1] = 0;
            } while (clear != end);
        }
    }
    pass = 0;
    do {
        for (i = 0; i < count; i++) {
            special = 0;
            if ((flags[i] == 2) || (flags[i] == 3)) {
                special = 1;
            }
            if ((special && (pass == 0)) || (!special && (pass != 0))) {
                best = 10000000;
                selected = -1;
                if (teams[i] == ownTeam) {
                    for (candidate = 0; candidate < count; candidate++) {
                        if ((active[candidate] > 0) && (teams[candidate] != ownTeam)) {
                            score = -1;
                            scan = candidate * 16;
                            limit = scan + 16;
                            while ((scan < limit) && (neighbors[scan] != -1)) {
                                if (neighbors[scan] == i) {
                                    score = distances[scan];
                                    scan = limit;
                                } else {
                                    scan++;
                                }
                            }
                            if (score != -1) {
                                score = (s32)((u32)score << ((u32)uses[candidate] & 31));
                                if (score < best) {
                                    best = score;
                                    selected = candidate;
                                }
                            }
                        }
                    }
                    uses[selected]++;
                    costs[i] = best;
                    targets[i] = selected;
                }
            }
        }
    } while (++pass != 2);
    return 0;
}

s32 func_1508C194(s32 arg0) {
    return 0;
}

extern s32 D_800D23B0;
extern s8 D_800E0BD0;
extern s16 D_800872C4[];
u8 *func_1505EEF4(s32 key);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, s32,
    void **, void **, void **, f32 *, s32, s32, f32);
f32 func_15086D94(f32, f32, f32, f32, f32);

/* Set symmetric pair masks after the collision and barrier queries. */
void func_1508C1A4(s32 first, s32 second) {
    s32 clear;
    s32 queryClear;
    u8 *actor;
    f32 dx;
    f32 dz;
    f32 dy;
    u8 *nested;
    f32 distance;
    void *hitA;
    void *hitB;
    void *hitC;
    f32 hitDistance;
    f32 x;
    f32 otherX;
    f32 y;
    f32 otherY;
    f32 startZ;
    f32 otherZ;
    u8 active;
    u8 otherActive;
    u8 *other;
    u32 *row;

    queryClear = 0;
    clear = 0;
    actor = func_1505EEF4(first & 0xFFFF0FFF);
    other = func_1505EEF4(second & 0xFFFF0FFF);
    if ((actor != NULL) && (other != NULL)) {
        x = *(f32 *)(actor + 0x14);
        startZ = *(f32 *)(actor + 0x1C);
        nested = *(u8 **)(actor + 0x31C);
        active = nested[0x84];
        if (active != 0) {
            y = *(f32 *)(actor + 0x18) + (f32)*(s16 *)(nested + 0x114) * 0.75f;
            if ((nested[0x75] & 0x7F) == 9) {
                y -= 50.0f;
            }
            nested = *(u8 **)(other + 0x31C);
            otherActive = nested[0x84];
        } else if (*(s32 *)actor == 0x1F) {
            nested = *(u8 **)(other + 0x31C);
            otherActive = nested[0x84];
            y = *(f32 *)(actor + 0x18) + 80.0f;
        } else {
            nested = *(u8 **)(other + 0x31C);
            otherActive = nested[0x84];
            if ((otherActive != 0) && (D_800872C4[D_800E0BD0] != -1)) {
                x = (f32)*(s16 *)(actor + 0x1A4);
                startZ = (f32)*(s16 *)(actor + 0x1A8);
                y = (f32)*(s16 *)(actor + 0x1A6);
            } else {
                y = *(f32 *)(actor + 0x18) + 40.0f;
            }
        }
        otherX = *(f32 *)(other + 0x14);
        otherZ = *(f32 *)(other + 0x1C);
        if (otherActive != 0) {
            otherY = *(f32 *)(other + 0x18) + (f32)*(s16 *)(nested + 0x114) * 0.75f;
            if ((nested[0x75] & 0x7F) == 9) {
                otherY -= 50.0f;
            }
        } else if (*(s32 *)other == 0x1F) {
            otherY = *(f32 *)(other + 0x18) + 80.0f;
        } else if ((active != 0) && (D_800872C4[D_800E0BD0] != -1)) {
            otherX = (f32)*(s16 *)(other + 0x1A4);
            otherY = (f32)*(s16 *)(other + 0x1A6);
            otherZ = (f32)*(s16 *)(other + 0x1A8);
        } else {
            otherY = *(f32 *)(other + 0x18) + 40.0f;
        }
        dy = otherY - y;
        dz = otherZ - startZ;
        dx = otherX - x;
        distance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        if (func_150AC9C0(x, y, startZ, dx, dy, dz, 0, 0,
                &hitA, &hitB, &hitC, &hitDistance, 0, 0, 0.0f) == 0) {
            clear = 1;
        } else if (distance < hitDistance) {
            clear = 1;
        }
        queryClear = clear;
        if (clear != 0) {
            if (func_15086D94(x, y, startZ, dx, dz) > 0.0f) {
                clear = 0;
            }
        }
    }
    if (clear != 0) {
        row = (u32 *)((u8 *)D_800D23B0 + (u32)first * 4);
        row[0x16C0 / 4] |= 1u << ((u32)second & 31);
        row = (u32 *)((u8 *)D_800D23B0 + (u32)second * 4);
        row[0x16C0 / 4] |= 1u << ((u32)first & 31);
    }
    if (queryClear != 0) {
        row = (u32 *)((u8 *)D_800D23B0 + (u32)first * 4);
        row[0x16C0 / 4] |= 0x10000u << ((u32)second & 31);
        row = (u32 *)((u8 *)D_800D23B0 + (u32)second * 4);
        row[0x16C0 / 4] |= 0x10000u << ((u32)first & 31);
    }
}

extern s32 D_800D23B0;
extern s8 D_8008FD90;
extern s8 D_8008FD8C;
extern u16 D_800D18A0;
extern u8 D_800CC2D0[];
extern f32 D_8009DA68;
void func_1508C1A4(s32 first, s32 second);

/* Refresh three ranked pairs per primary actor, then advance the pair cursor. */
s32 func_1508C5B8(s32 rowIndex, s32 pairBudget) {
    u8 *actor;
    u32 *row;
    s32 primary;
    s32 candidate;
    s32 primaryCount;
    s32 count;
    s32 i;
    s32 attempts;
    s8 displaced;
    u8 first;
    u8 second;
    u8 kind;
    f32 sentinel;
    f32 dx;
    s8 choices[4];
    f32 costs[4];
    s32 *groups;
    f32 x;
    f32 sameX;
    f32 dz;
    f32 cost;

    first = ((u8 *)D_800D23B0)[0x1700];
    second = ((u8 *)D_800D23B0)[0x1701];
    groups = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    if (pairBudget != 0) {
        primaryCount = D_8008FD90;
        primary = 0;
        if (primaryCount > 0) {
            actor = D_800CC2D0;
            sentinel = D_8009DA68;
            do {
                x = *(f32 *)(actor + 0x14);
                sameX = x;
                count = D_8008FD8C;
                for (i = 0; i < 3; i++) {
                    choices[i] = -1;
                    costs[i] = sentinel;
                }
                for (candidate = primaryCount; candidate < count; candidate++) {
                    if ((groups[primary] != groups[candidate]) &&
                            !(*(u32 *)((u8 *)D_800D23B0 + primary * 4 + 0x16C0) &
                                (0x10001u << ((u32)candidate & 31)))) {
                        /* Retail uses this primary actor's X in both deltas. */
                        dx = sameX - x;
                        dz = x - *(f32 *)(actor + 0x1C);
                        if (primary == *(s32 *)((u8 *)D_800D23B0 + candidate * 4 + 0x11C)) {
                            dx *= 0.5f;
                            dz *= 0.5f;
                        }
                        cost = dx * dx + dz * dz;
                        if (cost < costs[2]) {
                            i = 2;
                            dz = costs[i];
                            do {
                                displaced = choices[i];
                                costs[i + 1] = dz;
                                choices[i] = candidate;
                                costs[i] = cost;
                                choices[i + 1] = displaced;
                                i--;
                                if (i < 0) {
                                    break;
                                }
                                dz = costs[i];
                            } while (cost < dz);
                        }
                    }
                }
                for (i = 0; i < 3; i++) {
                    candidate = choices[i];
                    if (candidate != -1) {
                        row = (u32 *)((u8 *)D_800D23B0 + primary * 4);
                        row[0x16C0 / 4] &= ~(0x10001u << ((u32)candidate & 31));
                        row = (u32 *)((u8 *)D_800D23B0 + candidate * 4);
                        row[0x16C0 / 4] &= ~(0x10001u << ((u32)primary & 31));
                        func_1508C1A4(primary, candidate);
                    }
                }
                primary++;
                actor += 0x32C;
                primaryCount = D_8008FD90;
            } while (primary < primaryCount);
        }
    }
    if (pairBudget != 0) {
        actor = D_800CC2D0 + first * 0x32C;
        do {
            kind = actor[0x128];
            attempts = 0;
            do {
                second++;
                count = D_8008FD8C;
                if (second >= count) {
                    first++;
                    if (first >= count - 1) {
                        first = 0;
                    }
                    second = first + 1;
                    actor = D_800CC2D0 + first * 0x32C;
                    kind = actor[0x128];
                }
                row = (u32 *)((u8 *)D_800D23B0 + first * 4);
                row[0x16C0 / 4] &= ~(0x10001u << ((u32)second & 31));
                row = (u32 *)((u8 *)D_800D23B0 + second * 4);
                row[0x16C0 / 4] &= ~(0x10001u << ((u32)first & 31));
                attempts++;
                if (attempts >= 64) {
                    break;
                }
            } while ((D_800D18A0 & ((1u << ((u32)first & 31)) |
                    (1u << ((u32)second & 31)))) ||
                (kind == D_800CC2D0[second * 0x32C + 0x128]));
            func_1508C1A4(first, second);
            pairBudget = (s32)((u32)pairBudget - 1u);
        } while (pairBudget != 0);
    }
    ((u8 *)D_800D23B0)[0x1700] = first;
    ((u8 *)D_800D23B0)[0x1701] = second;
    return *(s32 *)((u8 *)D_800D23B0 + (u32)rowIndex * 4 + 0x16C0);
}

extern s32 D_800D23B0;
extern s8 D_8008FD8C;
extern u16 D_800D18A0;
extern u8 D_800CC2D0[];

/* Advance the signed slot cursor to the next eligible, unmasked actor. */
s32 func_1508C9CC(void) {
    s32 attempts = 0;
    u8 *state = (u8 *)D_800D23B0;
    s32 slot = *(s8 *)(state + 0x1702);
    s32 count = D_8008FD8C;
    s32 selected = -1;
    u8 *actor;
    u8 *nested;

    do {
        slot = (s8)(slot + 1);
        if (slot >= count) {
            slot = 0;
        }
        actor = D_800CC2D0 + slot * 0x32C;
        if (*(s32 *)actor != 0) {
            nested = *(u8 **)(actor + 0x31C);
            if (nested != 0 && nested[0x84] != 0 && !(D_800D18A0 & (1U << slot))) {
                attempts = count;
                selected = slot;
            }
        }
        attempts++;
    } while (attempts < count);
    *(s8 *)(state + 0x1702) = slot;
    return selected;
}

s32 func_1508CA88() {
    s8 *ptr = (s8 *) D_800D23B0;
    s32 value;

    ptr[0x1703] += 1;
    ptr = (s8 *) D_800D23B0;
    value = ptr[0x1703];
    if (value >= D_8008FD90) {
        ptr[0x1703] = 0;
        value = *(s8 *) (D_800D23B0 + 0x1703);
    }
    return value;
}

extern s8 D_800872D8[];
extern s32 D_800BE9AC;
extern f32 D_8009DA6C, D_8009DA70, D_8009DA74, D_8009DA78;
extern f32 D_8009DA7C, D_8009DA80, D_8009DA84, D_8009DA88;
u16 func_1505A630(f32, f32, s32);
f32 func_15144BC8(f32);
void func_15048758(f32 *);
void func_150DA5EC(u8 *, f32);
#define AIM(t, p, o) (*(t *)((u8 *)(p) + (o)))
#define PLAYER AIM(u8 *, actor, 0x31C)
#define PAD AIM(u8 *, camera, 0x36C)
#define TRACK(t, o) AIM(t, D_800D23B0, (o) + slot * 4)
#define TO_DEGREES 0.0054931640625f
#if defined(__sgi)
#define TARGET_BITS (0x10001U << key)
#else
#define TARGET_BITS (0x10001U << (key & 31))
#endif

/* Lead moving targets and steer the actor or its camera toward the filtered position. */
s32 func_1508CAD8(s32 slot, s32 key, s32 started, s32 expired, s32 lateral, s32 vertical) {
    u8 *target;
    f32 dy, dx, dz;
    f32 lead, weight;
    f32 heading, current, turn, pitch;
    f32 demand, distance, offset;
    f32 stickX;
    f32 *drive;
    f32 aspect, height;
    s32 held, direct, mode;
    f32 stickY, magnitude;
    s32 type, useCamera, reset;
    u8 *camera;
    f32 charge;

    u8 *actor;

    direct = 1;
    reset = 0;
    actor = D_800CC2D0 + slot * 0x32C;
    aspect = AIM(f32, D_800BE628, 0x70) / AIM(f32, D_800BE628, 0x6C);
    if (key != -1) {
        camera = AIM(u8 *, actor, 0x318);
        useCamera = camera != NULL ? 1 : 0;
        type = AIM(u8, PLAYER, 0x78);
        if (type == 9 || type == 0x38 || type == 0x15)
            useCamera = 0;
        target = func_1505EEF4(key & 0xFFFF0FFF);
        if (!target)
            return 1;
        held = 0;
        mode = 0;
        if (type == 0x24 || type == 0x18 || type == 0x23 || type == 0x41)
            held = 1;
        else if (type == 9)
            mode = 1;
        else if (type == 0x15 || type == 0x1B || type == 3) {
            mode = 1;
            if (type != 0x1B)
                mode = 3;
            direct = 0;
        } else if (type == 0x38)
            mode = 2;
        if (type == 3)
            expired = 0;
        height = 40.0f;
        if (AIM(s32, target, 0) == 0x1F) {
            expired = 0;
            height = 80.0f;
        }
        dx = 0;
        dz = 0;
        if (AIM(s16, D_800D23B0, 0x16BC) == 0xB9 || D_800E0BD0 >= 3) {
            switch (AIM(u8, PLAYER, 0x78)) {
            default:
                lead = 0;
                break;
            case 0x18:
            case 0x41:
                lead = D_8009DA6C;
                break;
            case 0x14:
            case 0x3F:
                lead = D_8009DA70;
                break;
            case 0x1B:
                lead = D_8009DA74;
                break;
            case 0x16:
                lead = D_8009DA78;
                break;
            }
            if (lead != 0) {
                dx = AIM(f32, target, 0x14) - AIM(f32, actor, 0x14);
                dz = AIM(f32, target, 0x1C) - AIM(f32, actor, 0x1C);
                offset = AIM(f32, target, 0x18) - AIM(f32, actor, 0x18);
                lead = sqrtf(dx * dx + offset * offset + dz * dz) * lead / AIM(f32, D_800D23B0, 0x16B4);
                dx = (AIM(f32, target, 0x14) - AIM(f32, target, 0x2C)) * lead;
                dz = (AIM(f32, target, 0x1C) - AIM(f32, target, 0x34)) * lead;
            }
        }
        if (!expired) {
            dx = AIM(f32, target, 0x14) + dx - TRACK(f32, 0x17A8);
            dz = AIM(f32, target, 0x1C) + dz - TRACK(f32, 0x1828);
        } else {
            dx = AIM(s16, target, 0x1A4) + dx - TRACK(f32, 0x17A8);
            dz = AIM(s16, target, 0x1A8) + dz - TRACK(f32, 0x1828);
        }
        weight = TRACK(f32, 0x1868) * D_800BE9E4;
        if (type == 3) {
            weight = 1;
            vertical = 0;
            lateral = 0;
        }
        if (weight > 1)
            weight = 1;
        TRACK(f32, 0x17A8) += dx * weight;
        TRACK(f32, 0x1828) += dz * weight;
        dx = TRACK(f32, 0x17A8) - AIM(f32, actor, 0x14);
        dz = TRACK(f32, 0x1828) - AIM(f32, actor, 0x1C);
        distance = sqrtf(dx * dx + dz * dz);
        if (distance < 1)
            distance = 1;
        else {
            if ((distance < 100 || type == 3) && vertical) {
                vertical = 0;
                if (!lateral)
                    lateral = 50;
            }
            pitch = lateral;
            if (type == 9)
                pitch *= 1.25f;
            pitch /= distance;
            heading = dx;
            dx -= dz * pitch;
            dz += heading * pitch;
        }
        heading = func_1505A630(dx, -dz, 0) * TO_DEGREES;
        if (type != 3)
            current = AIM(f32, PLAYER, 0x16C);
        else
            current = AIM(f32, actor, 0x40) - 90.0f;
        heading = func_15144BC8(heading);
        turn = func_15144BC8(func_15144BC8(current) - heading);
        if (turn > 180)
            turn = -360.0f + turn;
        if (turn > 45 || turn < -45)
            reset = 1;
        if (!expired)
            dy = AIM(f32, target, 0x18) + height - vertical - TRACK(f32, 0x17E8);
        else
            dy = AIM(s16, target, 0x1A6) - (f32)vertical - TRACK(f32, 0x17E8);
        TRACK(f32, 0x17E8) += dy * weight;
        heading = func_1505A630(distance, AIM(f32, PLAYER, 0x140) - TRACK(f32, 0x17E8), 0) * TO_DEGREES;
        current = AIM(f32, PLAYER, 0x170);
        while (heading > 180)
            heading -= 360;
        while (current > 180)
            current -= 360;
        pitch = func_15144BC8(current - heading);
        while (pitch > 180)
            pitch -= 360;
        stickX = turn * 8;
        stickY = pitch * 8;
        if (stickX < -90)
            stickX = -90;
        if (stickX > 90)
            stickX = 90;
        if (stickY < -30)
            stickY = -30;
        if (stickY > 30)
            stickY = 30;
        magnitude = sqrtf(stickX * stickX + stickY * stickY) * 1.5f;
        demand = magnitude - 20;
        if (magnitude < 20)
            demand = 0;
        demand = -80.0f + demand;
        if (type == 3) {
            demand = 35;
            stickY = 0;
        }
        if (direct) {
            drive = &AIM(f32, PLAYER, 0x90);
            AIM(f32, PLAYER, 0x16C) -= turn;
            AIM(f32, PLAYER, 0x170) = heading;
            func_15048758(&AIM(f32, PLAYER, 0x16C));
            AIM(f32, PLAYER, 0x174) = AIM(f32, PLAYER, 0x16C);
            AIM(f32, PLAYER, 0x178) = AIM(f32, PLAYER, 0x170);
            PLAYER[0x85] = 0;
            PLAYER[0x86] = 0;
        } else if (useCamera) {
            drive = &AIM(f32, camera, 0x1A4);
            PAD[2] = (s8)(s32)stickX;
            PAD[3] = (s8)(s32)-stickY;
        } else {
            drive = &AIM(f32, PLAYER, 0x90);
            PLAYER[0x85] = (s8)(s32)stickX;
            PLAYER[0x86] = (s8)(s32)-stickY;
        }
        if (mode) {
            if (type == 0x1B) {
                if (demand < -50 && (TRACK(u32, 0x16C0) & TARGET_BITS)) {
                    AIM(u16, PLAYER, 0x8A) |= 0x2000;
                    PLAYER[0x8E] = 2U;
                }
            } else if (type == 3) {
                charge = (distance - 136.0f) / 664.0f;
                if (charge < 0)
                    charge = 0;
                charge = sinf((D_800BE9AC & 63) * D_8009DA7C) * D_8009DA80 + charge;
                if (charge > 1)
                    charge = 1;
                charge = charge * D_8009DA84 + D_8009DA88;
                PLAYER[0x86] = 0;
                PLAYER[0x85] = 0;
                AIM(u16, actor, 0x76) -= (s32)(stickX * 16);
                AIM(u16, actor, 0x7A) = AIM(u16, actor, 0x76);
                AIM(f32, actor, 0x40) = (s16)(AIM(u16, actor, 0x7A) + 0x4000) * TO_DEGREES;
                func_150DA5EC(actor, charge);
            } else if (TRACK(s32, 0x29C) >= 0) {
                AIM(u16, PLAYER, 0x8A) = 0x2000;
                if (mode == 1) {
                    PLAYER[0x8E] = 2U;
                    if (D_800872D8[D_800E0BD0] < TRACK(s32, 0x29C)) {
                        AIM(u16, PLAYER, 0x8A) &= 0xDFFF;
                        PLAYER[0x8E] = 0;
                    }
                } else if (mode == 2U) {
                    if (started)
                        PLAYER[0x8E] = 10;
                    else
                        AIM(u16, PLAYER, 0x8A) &= 0xDFFF;
                } else
                    PLAYER[0x8E] = 2U;
            }
        } else if (started) {
            if (held) {
                AIM(u16, PLAYER, 0x8C) = 0;
                AIM(u16, PLAYER, 0x8A) = 0;
            } else {
                AIM(u16, PLAYER, 0x8C) = 0x2000;
                PLAYER[0x8F] = 1;
            }
        } else if (held) {
            if (camera)
                AIM(u16, PAD, 0) |= 0x2000;
            AIM(u16, PLAYER, 0x8A) = 0x2000;
            PLAYER[0x8E] = 2U;
        }
        AIM(u16, PLAYER, 0x8A) |= 0x10;
        PLAYER[0x8E] = 1;
        *drive += (demand - *drive) * 0.125f;
        if (useCamera)
            AIM(f32, camera, 0x1A8) = AIM(f32, camera, 0x1A4) * aspect;
        if (camera)
            AIM(u16, PAD, 0) |= 0x10;
    }
    return reset;
}
#undef TARGET_BITS
#undef TO_DEGREES
#undef TRACK
#undef PAD
#undef PLAYER
#undef AIM



extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern s8 D_800E0BD0;
extern s16 D_80087320[];
extern s8 D_800872E8[];
extern f32 D_8009DA8C;
s32 func_1508EB90(s32, s32, s32);
f32 func_150ADA68(void);

/* Publish the target and update its distance timer and probability flag.
 * Only the negative-target path defines a C result; preserve retail fallthrough. */
s32 func_1508D850(s32 slot) {
    s32 *targets = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    s32 *timers = (s32 *)((u8 *)D_800D23B0 + 0x29C);
    s32 *timer;
    u8 *actor = D_800CC2D0 + slot * 0x32C;
    u8 *targetActor;
    s32 target;
    s32 distanceClass;
    f32 dx;
    f32 dz;
    f32 distance;

    (*(u8 **)(actor + 0x31C))[0x129] = targets[slot];
    target = targets[slot];
    if (target < 0) {
        return 0;
    }
    targetActor = D_800CC2D0 + target * 0x32C;
    dx = *(f32 *)(targetActor + 0x14) - *(f32 *)(actor + 0x14);
    dz = *(f32 *)(targetActor + 0x1C) - *(f32 *)(actor + 0x1C);
    distance = sqrtf(dx * dx + dz * dz);
    if (D_8009DA8C < distance) {
        distanceClass = 0;
    } else {
        distanceClass = distance > 2000.0f ? 1 : 2;
    }
    timer = timers + slot;
    if (D_80087320[D_800E0BD0 * 3 + distanceClass] < *timer) {
        *timer = 0;
        if ((0x10000U << targets[slot]) & *(u32 *)((u8 *)D_800D23B0 + slot * 4 + 0x16C0)) {
            func_1508EB90(slot, 0x61, 0x2000);
        }
    }
    if (*timer == 0) {
        (*(u8 **)(actor + 0x31C))[0x12A] = 0;
        distance = func_150ADA68();
        if (D_800872E8[D_800E0BD0] < (s32)(distance * 100.0f)) {
            (*(u8 **)(actor + 0x31C))[0x12A] = 1;
        }
    }
}

extern s32 D_800D23B0;

/* Reset the cached arrays while reloading their current context bounds. */
void func_1508DA1C(void) {
    u8 *state = (u8 *)D_800D23B0;
    s32 *resetEB0 = (s32 *)(state + 0xEB0);
    s32 *resetF70 = (s32 *)(state + 0xF70);
    s32 *resetFF0 = (s32 *)(state + 0xFF0);
    s32 *reset1070 = (s32 *)(state + 0x1070);
    s32 *reset10F0 = (s32 *)(state + 0x10F0);
    s32 i = 0;
    s32 *reset12F4 = (s32 *)(state + 0x12F4);

    for (; i < *(s32 *)(state + 0x10); i++) {
        resetEB0[i] = -1;
        state = (u8 *)D_800D23B0;
    }
    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0xEA4); i++) {
        resetF70[i] = -1;
        resetFF0[i] = 0;
        reset10F0[i] = -1;
        reset1070[i] = 1;
        reset12F4[i] = 0;
    }
}

extern s32 D_800D23B0;
extern u8 D_800CC2D0[];

/* Query or release a selected record, optionally capturing actor position. */
s32 func_1508DAEC(s32 slot, s32 mode) {
    s32 record;
    s32 nextState;
    u8 *actor;

    if (D_800D23B0 == 0) {
        return 0;
    }
    record = *(s32 *)((u8 *)D_800D23B0 + slot * 4 + 0xEB0);
    if (record >= 0) {
        if (mode < 0) {
            return 1;
        }
        *(s32 *)((u8 *)D_800D23B0 + slot * 4 + 0xEB0) = -1;
        if (!(*(u32 *)((u8 *)D_800D23B0 + record * 4 + 0x11F4) & 2)) {
            *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0xF70) = -1;
            *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x10F0) = -1;
            nextState = *(s32 *)((u8 *)D_800D23B0 + 0xEAC);
            if (mode == 1) {
                *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x12F4) = 300;
                actor = D_800CC2D0 + slot * 0x32C;
                *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x1374) = (s32)*(f32 *)(actor + 0x14);
                *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x13F4) = (s32)(*(f32 *)(actor + 0x18) + 50.0f);
                *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x1474) = (s32)*(f32 *)(actor + 0x1C);
                nextState = 4;
            }
            *(s32 *)((u8 *)D_800D23B0 + record * 4 + 0x1070) = nextState;
        }
    }
    return 0;
}

extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern u8 D_800D121C[];
extern s8 D_80087340;
extern s32 D_800BE9E4;
extern f32 D_8009DA90;
s32 func_1508E780(s32);
s32 func_1508EB90(s32, s32, s32);
void func_1502EA50(u8 *);
void func_1502EA0C(u8 *, s32, s32, s32, s32, s32);
void func_15080620(s32, s32, s32, s32);
s32 func_15033E28(u8 *, u8 **);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_15030158(u8 *, s32);
void func_151027E8(u8 *);
void func_15060F28(u8 *, s32);
u8 *func_151149AC(u8);
f32 func_150ADA68(void);
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_1508DAEC(s32, s32);

/* Update player item states, attached effects and pickup respawns. */
void func_1508DC24(void) {
    s32 count;
    s32 player;
    s32 desired;
    s32 previous;
    s32 animation;
    s32 found;
    s32 attachedCount;
    s32 i;
    s32 index;
    f32 x;
    f32 y;
    f32 z;
    s32 owner;
    s32 node;
    s32 chosen;
    s32 *owners;
    u8 *selectors;
    s32 *held;
    s32 *overrides;
    s32 *timers;
    s16 mode;
    s32 *kinds;
    s32 *flags;
    s32 *fixedTargets;
    s32 *grace;
    s32 *savedX;
    s32 *savedY;
    s32 *savedZ;
    u8 *attached[10];
    f32 scale;
    s32 *targets;
    u8 *state;
    u8 *actor;
    u8 *data;
    u8 *item;
    u8 *scan;
    u8 **cursor;

    state = (u8 *)D_800D23B0;
    player = 0;
    owners = (s32 *)(state + 0xEB0);
    selectors = state + 0xEF0;
    held = (s32 *)(state + 0xF70);
    overrides = (s32 *)(state + 0xFF0);
    timers = (s32 *)(state + 0x1070);
    kinds = (s32 *)(state + 0x1174);
    flags = (s32 *)(state + 0x11F4);
    fixedTargets = (s32 *)(state + 0x1274);
    grace = (s32 *)(state + 0x12F4);
    savedX = (s32 *)(state + 0x1374);
    savedY = (s32 *)(state + 0x13F4);
    savedZ = (s32 *)(state + 0x1474);
    count = *(s32 *)(state + 0x10);
    actor = D_800CC2D0;
    targets = (s32 *)(state + 0x10F0);
    if (count > 0) {
        scale = 1.0f;
        do {
            mode = *(s16 *)(state + 0x16BC);
            if (mode == 0xB9 && actor[0x128] != 0) {
                /* Keep this player unchanged, including the cached count. */
            } else {
                data = *(u8 **)(actor + 0x31C);
                previous = data[0x75] & 0x7F;
                desired = overrides[player];
                if (data[0x19B] >= 5) {
                    desired = 0x3A;
                } else if (data[0x19B] > 0) {
                    desired = 0x26;
                }
                if (desired == 0) {
                    index = owners[player];
                    if (index != -1) {
                        desired = kinds[index];
                    } else {
                        desired = *(s32 *)(state + 0x1170);
                    }
                } else if (desired == 0x457) {
                    desired = 0;
                }
                if (mode == 0xB8) {
                    previous = data[0x128] & ~0x20;
                }
                if (desired != previous) {
                    animation = func_1508E780(previous);
                    if (animation != -1) {
                        animation &= ~0x1000;
                        func_1508EB90(player, 0x4C, animation);
                        if (animation == 0x1D) {
                            func_1508EB90(player, 0x4C, 0x1E);
                        }
                        (*(u8 **)(actor + 0x31C))[0x11A] = 0;
                    }
                    animation = func_1508E780(desired);
                    if (animation >= 0x1001) {
                        func_1508EB90(player, 0x4B, animation & ~0x1000);
                    }
                    if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) == 0xB8) {
                        if (previous == 0x80) {
                            func_1502EA50(actor);
                            actor[0x125] = 0;
                        }
                        (*(u8 **)(actor + 0x31C))[0x128] = desired;
                        if (desired == 1) {
                            *(s16 *)(*(u8 **)(actor + 0x31C) + 0x12C) = 600;
                        } else if (desired == 0x80) {
                            *(s16 *)(*(u8 **)(actor + 0x31C) + 0x12C) = 1800;
                            func_1502EA0C(actor, 0, 0, 255, 191, 4);
                        } else if (desired == 0x10) {
                            *(s16 *)(*(u8 **)(actor + 0x31C) + 0x12C) = 3;
                        }
                    } else {
                        func_15080620(player, 1, desired, 0);
                        if (desired == 0 && previous != 3) {
                            (*(u8 **)(actor + 0x31C))[0x78] = 0;
                        }
                        if (previous == 0x20) {
                            func_1508EB90(player, 0x45, 4);
                        }
                        if (desired == 0x20) {
                            func_1508EB90(player, 0x45, 3);
                        }
                    }
                }
                state = (u8 *)D_800D23B0;
                if (D_80087340 == player && *(s16 *)(state + 0x16BC) != 0xB8) {
                    found = 0;
                    animation = func_1508E780(desired);
                    attachedCount = func_15033E28(actor, attached);
                    if (attachedCount == 0 && (*(u8 **)(actor + 0x31C))[0x11A] == 2 &&
                        animation != 0x55 && animation != 0x2E) {
                        func_15083568(actor, animation, scale, 0);
                        if (animation == 0x1D) {
                            func_15083568(actor, 0x1E, scale, 0);
                        }
                    }
                    if (attachedCount != 0 && desired != 0x20) {
                        i = 0;
                        if (animation != -1) {
                            animation &= ~0x1000;
                            cursor = attached;
                            if (attachedCount > 0) {
                                do {
                                    item = *cursor;
                                    index = item[6];
                                    if ((index != 0x1E || animation != 0x1D) && animation != index &&
                                        index != 0x2A && index != 0x22 && index != 0x2D &&
                                        index != 0x72 && index != 0x73 && index != 0x76 &&
                                        index != 0x77 && index != 0x78 && index != 7) {
                                        func_15030158(item, 0);
                                        (*(u8 **)(actor + 0x31C))[0x11A] = 0;
                                    } else if (animation == index) {
                                        found = 1;
                                    }
                                    i++;
                                    cursor++;
                                } while (i != attachedCount);
                            }
                            if (found == 0 && (*(u8 **)(actor + 0x31C))[0x11A] == 2 &&
                                animation != 0x55 && animation != 0x2E) {
                                func_15083568(actor, animation, scale, 0);
                                if (animation == 0x1D) {
                                    func_15083568(actor, 0x1E, scale, 0);
                                }
                            }
                        } else {
                            cursor = attached;
                            if (attachedCount > 0) {
                                do {
                                    item = *cursor;
                                    index = item[6];
                                    if (index != 0x2A && index != 0x22 && index != 0x2C &&
                                        index != 0x64 && index != 0x2D && index != 0x72 &&
                                        index != 0x73 && index != 0x76 && index != 0x77 &&
                                        index != 0x78 && index != 7) {
                                        func_15030158(item, 0);
                                        (*(u8 **)(actor + 0x31C))[0x11A] = 0;
                                    }
                                    i++;
                                    cursor++;
                                } while (i != attachedCount);
                            }
                        }
                    }
                    if (animation != 0x55) {
                        index = *(s32 *)((u8 *)D_800D23B0 + 0x10);
                        if (index < 25) {
                            scan = D_800CC2D0 + index * 0x32C;
                            do {
                                if (*(s32 *)scan != 0 && scan[0x65] == player + 1 && scan[4] == 0x6E) {
                                    func_151027E8(scan);
                                    func_15060F28(scan, 0);
                                    break;
                                }
                                scan += 0x32C;
                            } while ((u32)scan < (u32)D_800D121C);
                        }
                    }
                    state = (u8 *)D_800D23B0;
                }
                count = *(s32 *)(state + 0x10);
            }
            player++;
            actor += 0x32C;
        } while (player < count);
        player = 0;
    }
    chosen = (s8)(D_80087340 + 1);
    D_80087340 = chosen;
    if (chosen >= count) {
        D_80087340 = 0;
    }
    index = 0;
    if (*(s32 *)(state + 0xEA4) > 0) {
        scale = D_8009DA90;
        scan = selectors;
        do {
            item = func_151149AC(scan[3]);
            if (item != 0) {
                if ((*(s32 *)((u8 *)grace + index)) != 0) {
                    (*(s32 *)((u8 *)grace + index)) -= D_800BE9E4;
                    if ((*(s32 *)((u8 *)grace + index)) <= 0) {
                        (*(s32 *)((u8 *)timers + index)) = 4;
                        (*(s32 *)((u8 *)grace + index)) = 0;
                    }
                }
                if ((*(s32 *)((u8 *)timers + index)) > 0) {
                    (*(s32 *)((u8 *)timers + index)) -= D_800BE9E4;
                    if ((*(s32 *)((u8 *)timers + index)) <= 0) {
                        (*(s32 *)((u8 *)timers + index)) = 0;
                        item[0x6E] = 0;
                        if ((*(s32 *)((u8 *)grace + index)) != 0) {
                            *(s16 *)(item + 0x10) = (*(s32 *)((u8 *)savedX + index));
                            *(s16 *)(item + 0x12) = (*(s32 *)((u8 *)savedY + index));
                            *(s16 *)(item + 0x14) = (*(s32 *)((u8 *)savedZ + index));
                        } else if (!((*(s32 *)((u8 *)flags + index)) & 4)) {
                            if ((*(s32 *)((u8 *)flags + index)) & 1) {
                                x = (f32)*(s32 *)((u8 *)D_800D23B0 + 0xEA8);
                                do {
                                    chosen = (s32)(func_150ADA68() * scale * x);
                                    for (i = 0; i < *(s32 *)((u8 *)D_800D23B0 + 0xEA8); i++) {
                                        if (chosen == targets[i]) {
                                            chosen = -1;
                                            i = 1000;
                                        }
                                    }
                                } while (chosen == -1);
                            } else {
                                chosen = (*(s32 *)((u8 *)fixedTargets + index));
                            }
                            (*(s32 *)((u8 *)targets + index)) = chosen;
                            node = func_15086D48(*(s32 *)((u8 *)D_800D23B0 + chosen * 4 + 0x14F4));
                            if (node != -1) {
                                func_15086CBC(node, &x, &y, &z);
                                *(s16 *)(item + 0x10) = (s32)x;
                                *(s16 *)(item + 0x12) = (s32)y + 60;
                                *(s16 *)(item + 0x14) = (s32)z;
                            }
                        }
                    }
                } else if ((*(s32 *)((u8 *)timers + index)) == 0) {
                    owner = *(s32 *)(item + 0x80) - 1;
                    if (owner != -1) {
                        *(s32 *)(item + 0x80) = 0;
                        if ((*(s32 *)((u8 *)kinds + index)) == 0x8AE) {
                            actor = D_800CC2D0 + owner * 0x32C;
                            data = *(u8 **)(actor + 0x31C);
                            data[0x19A] += 3;
                            data = *(u8 **)(actor + 0x31C);
                            if (data[0x19A] >= 7) {
                                data[0x19A] = 6;
                            }
                            (*(s32 *)((u8 *)timers + index)) = *(s32 *)((u8 *)D_800D23B0 + 0xEAC);
                        } else {
                            func_1508DAEC(owner, 0);
                            if ((*(s32 *)((u8 *)flags + index)) & 2) {
                                (*(s32 *)((u8 *)timers + index)) = *(s32 *)((u8 *)D_800D23B0 + 0xEAC);
                            } else {
                                (*(s32 *)((u8 *)timers + index)) = -1;
                                (*(s32 *)((u8 *)held + index)) = owner | 0x2000;
                                (*(s32 *)((u8 *)targets + index)) = -1;
                            }
                            (*(s32 *)((u8 *)grace + index)) = 0;
                            owners[owner] = player;
                            *(s32 *)((u8 *)D_800D23B0 + owner * 4 + 0x5C) = 1;
                        }
                        mode = *(s16 *)((u8 *)D_800D23B0 + 0x16BC);
                        if (mode == 0xB9) {
                            *(s16 *)(*(u8 **)(D_800CC2D0 + owner * 0x32C + 0x31C) + 0x12C) = 600;
                            mode = *(s16 *)((u8 *)D_800D23B0 + 0x16BC);
                        }
                        if (mode == 0xB8) {
                            data = *(u8 **)(D_800CC2D0 + owner * 0x32C + 0x31C);
                            chosen = (*(s32 *)((u8 *)kinds + index));
                            if (chosen == data[0x128]) {
                                if (chosen == 1) {
                                    *(s16 *)(data + 0x12C) = 600;
                                } else if (chosen == 0x80) {
                                    *(s16 *)(data + 0x12C) = 1800;
                                } else if (chosen == 0x10) {
                                    *(s16 *)(data + 0x12C) = 3;
                                }
                            }
                        }
                    }
                }
            }
            index += 4;
            scan += 4;
            player++;
            state = (u8 *)D_800D23B0;
        } while (player < *(s32 *)(state + 0xEA4));
    }
}


void func_1508E6C8() {
}

/* Return the limit for the selected route type. */
s32 func_1508E6D0(s32 type) {
    switch (type) {
        case 63: return 1800;
        case 20: return 3200;
        case 34: return 500;
        case 35: return 10000;
        case 22: return 100000;
        case 21: return 500;
        case 33: return 500;
        case 36: return 100000;
        case 25:
        case 64: return 500;
        case 9: return 5000;
        case 56: return 5000;
        case 24:
        case 65: return 100000;
        case 3: return 750;
        case 55: return 1500;
        default: return 100000;
    }
}

/* Return the mode-dependent code for the selected type. */
s32 func_1508E780(s32 type) {
    if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB8) {
        switch (type) {
            case 20: return 0x28;
            case 63: return 0x2F;
            case 34: return 0x56;
            case 35: return 0x16;
            case 22: return 0x24;
            case 21: return 0x4B;
            case 33: return 0x58;
            case 36: return 0x63;
            case 25: return 0x57;
            case 64: return 0x21;
            case 9: return 0x1D;
            case 56: return 0x7B;
            case 57: return 0x82;
            case 55: return 0x85;
            case 24: return 0x55;
            case 65: return 0x2E;
            case 37: return 0x1060;
            default: return -1;
        }
    } else {
        switch (type) {
            case 8: return -1;
            case 1: return 0x105C;
            case 16: return 0x1019;
            case 2: return 0x1059;
        }
    }
    return -1;
}

extern u8 D_800D18A4[];
extern u16 D_800D18A2;
extern u16 D_800D18A0;
extern s32 D_800D23B0;
extern u8 D_800CC2D0[];
extern s32 D_800BE9F0;
extern s32 D_800D2E48;
extern s8 D_8008FD94;
s32 func_150859AC(s16, s16);
void func_15085710(s16 slot, s16 field, s32 value);
struct struct127;
void func_15062800(struct struct127 *, struct struct127 *);
u8 *func_1509B570(s32);
void func_15128774(u8 *, u8 *);

typedef struct { u8 bytes[0x32C]; } SlotTransferActor;
/* Transfer slot state and restore the destination actor's control fields. */
s32 func_1508E89C(s32 destinationSlot, s32 sourceSlot) {
    s32 actorIndex;
    s32 savedHalfword;
    u8 *script;
    s32 scriptOffset;
    u8 linkedSlot;
    u8 *destination;
    u32 sourceBit;
    u32 inverseDestination;

    if (D_800D18A4[destinationSlot] >= 0x33 &&
        !(D_800D18A2 & (1U << destinationSlot))) {
        inverseDestination = ~(1U << destinationSlot);
        sourceBit = 1U << sourceSlot;
        D_800D18A0 &= inverseDestination;
        D_800D18A2 |= 1U << destinationSlot;
        D_800D18A0 |= sourceBit;
        func_15085710((s16)destinationSlot, 2, func_150859AC((s16)sourceSlot, 3));
        func_15085710((s16)sourceSlot, 2, 0);
        if (*(s32 *)((u8 *)D_800D23B0 + 0x18) != 0) {
            *(s32 *)((u8 *)D_800D23B0 + 0x18) &= inverseDestination;
            *(s32 *)((u8 *)D_800D23B0 + 0x18) |= sourceBit;
        }
        if ((u8 *)D_800D23B0 + 0x9C != 0) {
            ((s32 *)((u8 *)D_800D23B0 + 0x9C))[destinationSlot] =
                ((s32 *)((u8 *)D_800D23B0 + 0x9C))[sourceSlot];
        }
        if ((u8 *)D_800D23B0 + 0x39C != 0) {
            ((s32 *)((u8 *)D_800D23B0 + 0x39C))[destinationSlot] =
                ((s32 *)((u8 *)D_800D23B0 + 0x39C))[sourceSlot];
        }
        if ((u8 *)D_800D23B0 + 0x3DC != 0) {
            ((s32 *)((u8 *)D_800D23B0 + 0x3DC))[destinationSlot] =
                ((s32 *)((u8 *)D_800D23B0 + 0x3DC))[sourceSlot];
        }
        if ((u8 *)D_800D23B0 + 0xEB0 != 0) {
            ((s32 *)((u8 *)D_800D23B0 + 0xEB0))[destinationSlot] =
                ((s32 *)((u8 *)D_800D23B0 + 0xEB0))[sourceSlot];
            if (((s32 *)((u8 *)D_800D23B0 + 0xEB0))[destinationSlot] >= 0) {
                ((s32 *)((u8 *)D_800D23B0 + 0xF70))[
                    ((s32 *)((u8 *)D_800D23B0 + 0xEB0))[destinationSlot]] = destinationSlot;
            }
        }
        ((s32 *)((u8 *)D_800D23B0 + 0x16C0))[destinationSlot] =
            ((s32 *)((u8 *)D_800D23B0 + 0x16C0))[sourceSlot];
        destination = ((SlotTransferActor *)D_800CC2D0)[destinationSlot].bytes;
        savedHalfword = *(s16 *)(*(u8 **)(destination + 0x31C) + 0x1AA);
        func_15062800((struct struct127 *)((SlotTransferActor *)D_800CC2D0)[sourceSlot].bytes,
                      (struct struct127 *)destination);
        if (D_800BE9F0 == 0x3F && destination[0x13C] >= 100) {
            linkedSlot = destination[0x13C] - 100;
            script = func_1509B570(D_800D2E48);
            if (script != 0) {
                scriptOffset = ((SlotTransferActor *)D_800CC2D0)[linkedSlot].bytes[0x3B] - 20;
                actorIndex = (SlotTransferActor *)destination - (SlotTransferActor *)D_800CC2D0;
                ((s32 *)(script + 0x24B8))[scriptOffset] = actorIndex | 0x2000;
                ((s32 *)(script + 0x24DC))[scriptOffset] = actorIndex;
            }
        }
        (*(u8 **)(destination + 0x31C))[0x84] = 0;
        destination[0x125] = 0x5A;
        *(s16 *)(*(u8 **)(destination + 0x31C) + 0x1AA) = savedHalfword;
        (*(u8 **)(destination + 0x31C))[0x1AF] = 0x40;
        func_15128774(*(u8 **)(destination + 0x318), destination);
        D_8008FD94++;
    }
    return 0;
}

s32 func_1508EB90(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0 = D_800CC40F[arg0 * 0x32C];

    return func_1509BFB0(1, temp_v0 | 0x2000, arg1, arg2);
}

void func_1508EBF8(s32 arg0, s32 arg1) {
    s32 temp_v0 = D_800CC40F[arg0 * 0x32C];

    func_1509BFB0(1, temp_v0 | 0x2000, 0x14, arg1);
}

void func_1508EC5C(s32 arg0, s32 arg1) {
    s32 temp_v0 = D_800CC40F[arg0 * 0x32C];

    func_1509BFB0(1, temp_v0 | 0x2000, 0x61, arg1);
}

typedef struct {
    u16 unk0;
    u16 count;
    u32 unk4;
    u16 entries[8];
} PackedPeerRow;
/* Find a different group entry in the first row containing the packed key. */
s32 func_1508ECC0(u32 group, u32 value, u16 peerGroup) {
    u32 rowIndex;
    u32 keyIndex;
    u32 peerIndex;
    u16 key;

    group = (u16)group;
    value = (u16)value;
    for (rowIndex = 0; rowIndex < D_80087380; rowIndex++) {
        for (keyIndex = 0; keyIndex < ((PackedPeerRow *)D_800D23C0)[rowIndex].count; keyIndex++) {
            key = (group << 12) + value;
            if (((PackedPeerRow *)D_800D23C0)[rowIndex].entries[keyIndex] == key) {
                for (peerIndex = 0; peerIndex < ((PackedPeerRow *)D_800D23C0)[rowIndex].count; peerIndex++) {
                    if ((((PackedPeerRow *)D_800D23C0)[rowIndex].entries[peerIndex] >> 12) == peerGroup && peerIndex != keyIndex) {
                        return ((PackedPeerRow *)D_800D23C0)[rowIndex].entries[peerIndex] & 0xFFF;
                    }
                }
                return -1;
            }
        }
    }
    return -1;
}

void func_1508EDBC(u32 arg0) {
    if (arg0 < D_80087380) {
        s32 off = arg0 * 24;

        *(u16 *) (D_800D23C0 + off + 2) = 0;
        *(u32 *) (D_800D23C0 + off + 4) = 0;
        *(u16 *) (D_800D23C0 + off) = 0;
    }
}

extern u8 *D_800D23C0;
extern u32 D_80087380;
void func_15114B94(s32);
void func_1503DDD0(s32);
void func_1508EDBC(u32);

/* Dispatch typed entries in the first matching packed row, then clear it. */
void func_1508EE0C(u16 group, u16 value) {
    u32 rowIndex;
    u32 entryIndex;
    u16 key;
    u16 packed;

    for (rowIndex = 0; rowIndex < D_80087380; rowIndex++) {
        for (entryIndex = 0; entryIndex < ((PackedPeerRow *)D_800D23C0)[rowIndex].count; entryIndex++) {
            key = (group << 12) + value;
            if (((PackedPeerRow *)D_800D23C0)[rowIndex].entries[entryIndex] == key) {
                for (entryIndex = 0; entryIndex < ((PackedPeerRow *)D_800D23C0)[rowIndex].count; entryIndex++) {
                    packed = ((PackedPeerRow *)D_800D23C0)[rowIndex].entries[entryIndex];
                    switch (packed >> 12) {
                        case 2:
                            func_15114B94(packed & 0xFFF);
                            break;
                        case 3:
                            func_1503DDD0(packed & 0xFFF);
                            break;
                    }
                }
                func_1508EDBC(rowIndex);
                return;
            }
        }
    }
}
