#include <ultra64.h>
#include "structs.h"
#include "resource_slots.h"
extern u32 D_800DDD58;


/* Non-matching placeholders for the text-only asm slice asm/1A89B0.s. */

extern s16 D_800DD470[];
extern u8 D_8008CEB0[];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
    f32 unkC;
} PositionQueueEntry;

extern PositionQueueEntry D_800DDD28[];
extern struct108 *D_800DBFF0;
extern u8 D_800DDD1C;

typedef struct {
    s16 position[3];
    u8 channelFlags, phaseIndex;
    u8 tableIndex;
    u8 pad9, selector, effect;
    s8 width, unkD;
} PositionRecord1A89B0;

extern u8 D_80095CE1[];
s32 func_151EF610(void);

/* Advance the wrapped counter and perturb the record's signed byte near 41. */
s32 func_1517B500(PositionRecord1A89B0 *input, s16 *output, s32 *counter, u8 *unused) {
    s32 range;
    s32 value;
    s32 firstRandom;
    s32 secondRandom;

    *counter = (s32)((u32)*counter * 3u) / 2;
    value = *counter;

    /* Compare and subtract the same table threshold scaled by 256. */
    if (value >= (D_80095CE1[input->tableIndex * 10] << 8)) {
        *counter = value - (D_80095CE1[input->tableIndex * 10] << 8);
    }
    output[0] = input->position[0];
    output[1] = input->position[1];
    output[2] = input->position[2];
    range = 41 - input->unkD;
    if (range == 0) {
        firstRandom = func_151EF610();
        input->unkD = input->unkD - firstRandom % 8 + 4;
    } else if (range < 0) {
        firstRandom = func_151EF610();
        secondRandom = func_151EF610();
        input->unkD = input->unkD - ((secondRandom % -range) >> 1) - firstRandom % 8 + 4;
    } else {
        firstRandom = func_151EF610();
        secondRandom = func_151EF610();
        input->unkD = input->unkD + ((secondRandom % range) >> 1) + firstRandom % 8 - 4;
    }
    output[0] = input->position[0];
    output[1] = input->position[1];
    output[2] = input->position[2];
    return 0;
}

/* Adjust the position and attenuate vertex alpha after the counter reaches 0x600. */
s32 func_1517B6E8(s16 *input, s16 *output, s32 *counter, u8 *alpha) {
    s32 current = *counter;
    s32 scaled;

    if (current >= 0x600) {
        /* Use the initial count for Y, then re-read the counter after each store. */
        output[1] = input[1] + (scaled = current >> 6) - 24;
        output[0] = input[0] + (*counter >> 8) - 6;
        scaled = ((*alpha << 7) / ((*counter >> 6) - 23)) >> 4;
        if (scaled < *alpha) {
            *alpha = scaled;
        }
        *counter = 0x600;
    } else {
        output[0] = input[0];
        output[1] = input[1];
    }
    output[2] = input[2];
    return 0;
}

s32 func_1517B7A8(s16 *arg0, s16 *arg1, s32 *arg2, s32 arg3) {
    s32 temp_v0 = *arg2;

    if (temp_v0 >= 0x300) {
        if (temp_v0 >= 0x501) {
            *arg2 = temp_v0 - 0x200;
        } else {
            *arg2 = 0x300;
        }
    }
    arg1[0] = arg0[0];
    arg1[1] = arg0[1];
    arg1[2] = arg0[2];
    return 0;
}

/* Apply the quadratic Y offset and advance the position callback counter. */
s32 func_1517B7F8(s16 *input, s16 *output, s32 *counter, s32 unused) {
    s32 offset;

    if (*counter >= 0xD00) {
        return 1;
    }
    if (*counter >= 0x100) {
        offset = *counter - 0x600;
        offset = 0x190000 - offset * offset;
        output[1] = input[1] + offset / 0x1E00;
        if (*counter >= 0x200) {
            if (*counter >= 0xA01) {
                *counter -= 0x800;
            } else {
                *counter = 0x200;
            }
        }
    } else {
        output[1] = input[1];
    }
    output[0] = input[0];
    output[2] = input[2];
    return 0;
}

extern PositionRecord1A89B0 *D_800DDD18;
extern s32 D_8008CEB4;

/* Partition the channel vertices by x or z, using the last record as pivot. */
void func_1517B89C(s32 first, s32 last) {
    s32 left, right, pivot;

    if (first < last) {
        left = first;
        right = last;
        for (;;) {
            if (D_8008CEB4 == 0) {
                pivot = D_800DDD18[last].position[0];
                while (D_800DDD18[left].position[0] < pivot && left < last) left++;
                while (D_800DDD18[right].position[0] > pivot && right > first) right--;
            } else {
                pivot = D_800DDD18[last].position[2];
                while (D_800DDD18[left].position[2] < pivot && left < last) left++;
                while (D_800DDD18[right].position[2] > pivot && right > first) right--;
            }
            if (left >= right) break;
            {
                PositionRecord1A89B0 tmp = D_800DDD18[left];
                D_800DDD18[left] = D_800DDD18[right];
                D_800DDD18[right] = tmp;
            }
            left++;
            right--;
        }
        {
            PositionRecord1A89B0 swap = D_800DDD18[left];
            D_800DDD18[left] = D_800DDD18[last];
            D_800DDD18[last] = swap;
        }
        func_1517B89C(first, left - 1);
        func_1517B89C(left + 1, last);
    }
}

/* Consume pending pointers from the shared resource-slot table. */
/* Destinations are the first word in fifteen records at a 0x68-byte stride. */
typedef union {
    void *destination;
    u8 *frames[26];
} ResourceDestination1A89B0;
extern ResourceDestination1A89B0 D_800DD478[15];
extern u32 D_8003809C;
s32 func_10006240(void *, void *, u32);
void func_10004074(void *);

extern s32 D_800DDD20;
extern u32 D_800DDD0C;
extern Vtx *D_800DDD10[];
extern u8 D_800BE9C0, D_800BEAC0;
extern s32 D_800BE9E4;
extern f32 D_800A7240, D_800A7244;
extern u32 D_800DDC40[];
extern u8 D_800DDBC0[], D_800DDBD0[], D_800DDBE0[], D_800DDBF0[], D_800DDC80[], D_800DDC10[];
extern u32 D_800DDC04, D_800DDC08;
extern s16 D_800DDC90[];
extern s16 D_800DD472, D_800DD474;
extern u8 D_800DDB80[];
extern u16 D_80095CE2[];
typedef struct {
    u8 mode, frames;
    u16 size;
    u8 rest[6];
} PositionTexture;
extern PositionTexture D_80095CE0[];
typedef struct {
    s16 callback, parameter;
} PositionRule;
extern PositionRule D_8008CF00[][8];
typedef s32 (*PositionUpdate)(PositionRecord1A89B0 *, s16 *, s32 *, u8 *);
typedef struct {
    PositionUpdate update;
    u32 rest[2];
} PositionHandler;
extern PositionHandler D_8008CEBC[];
s32 allocate_memory(s32, s32, s32, s32);
s32 func_10003C6C(s32, s32, s32, s32, s32);
void func_100043B4(s32 *, u32);
s32 func_10004514(s32, void *, u32, s32);
s32 func_150AD9A0(s32, s32, s32);
void func_15170500(s16, s32, s16, s32, s32, u8, s32);
f32 cosf(f32);
f32 sinf(f32);
#define REC D_800DDD18[i]
/* Retail indexes the same 26 pointers both as a base and as frame addresses. */
#define CHANNEL_BASE(ch) (((void **)&D_800DD478)[(ch) * 26])
#define CHANNEL_FRAMES(ch) (&((u8 **)&D_800DD478)[(ch) * 26])

#define V(n) D_800DDD10[D_800BE9C0][(n)].v
#define SCAN(bound, component)                                                                               \
    if ((bound) < D_800DDD18[firstRecord].position[component])                                               \
        last = firstRecord - 1;                                                                              \
    else if (D_800DDD18[firstRecord].position[component] < (bound))                                          \
        first = firstRecord + 1;                                                                             \
    else if ((bound) == D_800DDD18[firstRecord].position[component])                                         \
    break
#define WITHIN                                                                                               \
    ((!sortZ && ((step == 1 && i < D_800DDD20 && REC.position[0] < maxX) ||                                  \
                 (step == -1 && i >= 0 && REC.position[0] > minX))) ||                                       \
     (sortZ && ((step == 1 && i < D_800DDD20 && REC.position[2] < maxZ) ||                                   \
                (step == -1 && i >= 0 && REC.position[2] > minZ))))
#define EMIT() func_15170500(REC.position[0], REC.position[1] + 68, REC.position[2], 0, 0, 255, 0)

/* Traverse position records in view order and expand accepted centers into billboards. */
void func_1517BBAC(s32 x, s32 y, s32 z, s32 radius, f32 angle, s32 viewX, s32 viewY, s32 viewZ) {
    register s32 i;

    s32 last, first;
    register s32 count;
    s32 distance, viewDistanceOrIndex;
    s32 frame;
    s32 step, sortZ;
    s32 firstRecord;
    s16 maxX, minX, maxZ, minZ;
    s32 channel;
    s32 speed;
    s16 cosine, sine;
    s32 dz, dx;
    s32 frameSpan;
    Vtx *quad;
    PositionUpdate update;

    D_800DDD58 = 0;
    step = 1;
    sortZ = 1;
    maxX = x + radius;
    last = D_800DDD20 - 1;
    minZ = z - radius;
    minX = x - radius;
    maxZ = z + radius;
    first = 0;
    firstRecord = 0;
    if ((angle > 45.0f && angle < 135.0f) || (angle > 225.0f && angle < D_800A7240)) {
        sortZ = 0;
        if (angle > 180.0f)
            step = -1;
    } else if (angle > 90.0f && angle < 270.0f)
        step = -1;
    if (sortZ != D_8008CEB4) {
        D_8008CEB4 = sortZ;
        func_1517B89C(0, D_800DDD20 - 1);
    }
    /* Start at the last midpoint probed, including when no exact bound exists. */
    while (first <= last) {
        firstRecord = (first + last) / 2;
        if (!sortZ) {
            if (step == 1) {
                SCAN(minX, 0);
            } else {
                SCAN(maxX, 0);
            }
        } else {
            if (step == 1) {
                SCAN(minZ, 2);
            } else {
                SCAN(maxZ, 2);
            }
        }
    }
    {
        u32 *p;
        for (p = D_800DDC40; p < D_800DDC40 + 15; p++)
            *p = 32767;
    }
    i = firstRecord;
    if (((!sortZ && ((step == 1 && firstRecord < D_800DDD20 && D_800DDD18[firstRecord].position[0] < maxX) ||
                     ((step == -1) != 0 && firstRecord >= 0 && D_800DDD18[firstRecord].position[0] > minX))) ||
         (sortZ && ((step == 1 && firstRecord < D_800DDD20 && D_800DDD18[firstRecord].position[2] < maxZ) ||
                    (step == -1 && firstRecord >= 0 && D_800DDD18[firstRecord].position[2] > minZ))))) {
        count = (u32)D_800DDD20 < D_800DDD0C ? (u32)D_800DDD20 : D_800DDD0C;
        D_800DDD10[D_800BE9C0] = (Vtx *)allocate_memory(count * 4 * sizeof(Vtx), 4, 2, 0);
        if (D_800DDD10[D_800BE9C0] == NULL)
            return;
    } else {
        D_800DDD10[D_800BE9C0] = NULL;
        return;
    }
    for (count = 0; (u32)count < D_800DDD0C && WITHIN; i += step) {
        distance = func_150AD9A0(REC.position[0] - x, REC.position[1] - y, REC.position[2] - z);
        if (distance < radius) {
            channel = REC.channelFlags & 15;
            if ((u32)distance < D_800DDC40[(u32)channel])
                D_800DDC40[(u32)channel] = distance;
            viewDistanceOrIndex =
                func_150AD9A0(REC.position[0] - viewX, REC.position[1] - viewY, REC.position[2] - viewZ);
            if (viewDistanceOrIndex > 140) {
                /* Fade from the near exclusion zone to the normal radial falloff. */
                if (viewDistanceOrIndex < 240)
                    distance = radius - (radius - distance) * (viewDistanceOrIndex - 140) / 100;
                if (!CHANNEL_BASE(channel)) {
                    if (D_800DDA90[channel].address) {
                        frameSpan =
                            D_80095CE0[D_800DDBC0[channel]].frames * D_80095CE0[D_800DDBC0[channel]].size;
                        D_800DDA90[channel].pending =
                            (void *)func_10003C6C(D_800DDA90[channel].alignedSize, 1, 2, 1, 0);
                        if (D_800DDA90[channel].pending) {
                            CHANNEL_BASE(channel) = (void *)func_10003C6C(frameSpan, 4, 1, 0, 0);
                            if (CHANNEL_BASE(channel)) {
                                func_10004514(D_800DDA90[channel].address, D_800DDA90[channel].pending,
                                              D_800DDA90[channel].alignedSize, 1);
                                D_800DDA90[channel].state = 1;
                                frameSpan = D_80095CE2[D_800DDBC0[channel] * 5];
#if defined(__sgi) && !defined(__GNUC__)
populateChannelFrames: ;
#endif
                                for (viewDistanceOrIndex = 1; viewDistanceOrIndex != 26;
                                     viewDistanceOrIndex++)
                                    CHANNEL_FRAMES(channel)
                                    [viewDistanceOrIndex] =
                                        (u8 *)((u32)CHANNEL_FRAMES(channel)[viewDistanceOrIndex - 1] +
                                               frameSpan);
                            } else
                                func_10004074(D_800DDA90[channel].pending);
                        }
                    }
                } else if (!D_800DDA90[channel].state) {
                    D_800DDA90[channel].state = 1;
                    func_100043B4((s32 *)CHANNEL_BASE(channel), 4);
                }
                quad = &D_800DDD10[D_800BE9C0][(u32)(count << 2)];
                frame = D_800DDC90[REC.phaseIndex];
                if (frame < 0)
                    frame = 0;
                if (D_800DD470[0] &&
                    func_150AD9A0(REC.position[0] - D_800DD470[0], REC.position[1] - D_800DD472,
                                  REC.position[2] - D_800DD474) < 80 &&
                    D_800DDBC0[channel] == 0 && REC.effect != 33) {
                    REC.effect = 33;
                    EMIT();
                }
                if (REC.effect >= 33) {
                    if (REC.effect > 33)
                        REC.effect--;
                    quad[3].v.flag = REC.unkD;
                } else {
                    if (distance < 48 && D_800DDBC0[channel] == 0) {
                        REC.effect = 34;
                        EMIT();
                    }
                    quad[3].v.flag = REC.unkD;
                }
                quad[2].v.flag = REC.width;
                distance = (u32)(radius - distance) >> 1;
                if (distance > 255)
                    distance = 255;
                quad[0].v.cn[3] = distance;
                update = D_8008CEBC[D_8008CF00[D_800DDC80[channel]][REC.selector].callback].update;
                /* Rejected records leave this vertex slot available for the next center. */
                if (update) {
                    if (update(&REC, quad->v.ob, &frame, &quad->v.cn[3]))
                        continue;
                } else {
                    quad->v.ob[0] = REC.position[0];
                    quad->v.ob[1] = REC.position[1];
                    quad->v.ob[2] = REC.position[2];
                }
                quad[3].v.cn[0] = quad[3].v.cn[1] = quad[3].v.cn[2] = quad[2].v.cn[0] = quad[2].v.cn[1] =
                    quad[2].v.cn[2] = quad[1].v.cn[0] = quad[1].v.cn[1] = quad[1].v.cn[2] = quad[0].v.cn[0] =
                        quad[0].v.cn[1] = quad[0].v.cn[2] = REC.channelFlags | 0x9F;
#if defined(__sgi) && !defined(__GNUC__)
                /* Finish the RGB stores before copying the first vertex alpha. */
copyBillboardAlpha: ;
#endif
                quad[1].v.cn[3] = quad[2].v.cn[3] = quad[3].v.cn[3] = quad[0].v.cn[3];
                if (REC.effect >= 33)
                    quad[0].v.flag = channel * 26 + D_800DDBE0[channel];
                else
                    quad[0].v.flag = channel * 26 + (frame >> 8);
                quad++;
                quad->v.flag = D_800DDBF0[channel];
                V(((u32)count << 2) + 1).tc[0] = V(((u32)count << 2) + 2).tc[0] =
                    ((s16(*)[2])D_800DDB80)[(s32)channel][0];
                V(((u32)count << 2) + 2).tc[1] = V(((u32)count << 2) + 3).tc[1] =
                    ((s16(*)[2])D_800DDB80)[(s32)channel][1];
                count++;
            }
        }
    }
    D_800DDD58 = count;

    /* Update four phase counters per channel, bouncing or wrapping at the limit. */
    if (!D_800BEAC0) {
        for (i = 0; i < 15; i++) {
            frameSpan = (D_800DDBD0[i] << 8) - 1;
            if (frameSpan > 256) {
                if (D_800DDC04 & (1 << i)) {
                    if (D_800DDC08 & (1 << i)) {
                        speed = func_151EF610() % 10;
                        if (speed == 0)
                            D_800DDC10[i] |= func_151EF610() % 16;
                        else if (speed == 1)
                            D_800DDC10[i] &= func_151EF610() % 16;
                        else
                            speed = D_800BE9E4 * 32;
                    } else
                        speed = D_800BE9E4 * 64;
                    viewDistanceOrIndex = (u32)i << 2;
                    for (count = 0; count < 4; count++) {
                        if (D_800DDC10[i] & (1 << count)) {
                            D_800DDC90[viewDistanceOrIndex] -= speed;
                            if (D_800DDC90[viewDistanceOrIndex] <= 0) {
                                D_800DDC90[viewDistanceOrIndex] = -D_800DDC90[viewDistanceOrIndex];
                                D_800DDC10[i] ^= 1 << count;
                            }
                        } else {
                            D_800DDC90[viewDistanceOrIndex] += speed;
                            if (D_800DDC90[viewDistanceOrIndex] >= frameSpan) {
                                D_800DDC90[viewDistanceOrIndex] =
                                    frameSpan * 2 - D_800DDC90[viewDistanceOrIndex];
                                D_800DDC10[i] ^= 1 << count;
                            }
                        }
                        viewDistanceOrIndex++;
                    }
                } else {
                    speed = D_800BE9E4 * 48;
#if defined(__sgi) && !defined(__GNUC__)
advanceBillboardPhases: ;
#endif
                    viewDistanceOrIndex = (u32)i << 2;
                    count = 0;
                    do {
                        D_800DDC90[viewDistanceOrIndex] += speed;
                        if (D_800DDC90[viewDistanceOrIndex] >= frameSpan)
                            D_800DDC90[viewDistanceOrIndex] -= frameSpan;
                        viewDistanceOrIndex++;
                        count++;
                    } while (count != 4);
                }
            }
        }
    }
    i = func_151EF610() % D_800DDD0C;
    if ((u32)i < D_800DDD58) {
        i *= 4;
        firstRecord = V(i).flag;
        if (firstRecord % 26 == 0 && !D_800DDBC0[firstRecord / 26])
            func_15170500(V(i).ob[0], V(i).ob[1] + 68, V(i).ob[2], 0, 1, 255, 0);
    }

#define Q(n) (((Vtx *)((u8 *)D_800DDD10[D_800BE9C0] + (i << 6)))[n].v)
    /* Expand each stored center using the horizontal rotation and signed half-width. */
    angle *= D_800A7244;
    cosine = cosf(angle) * 128.0f;
    sine = sinf(angle) * 128.0f;
    for (i = 0; (u32)i < D_800DDD58; i++) {
        quad = ((Vtx *)((u8 *)D_800DDD10[D_800BE9C0] + (i << 6)));
        x = quad[0].v.ob[0];
        y = quad[0].v.ob[1];
        z = quad[0].v.ob[2];
        dz = (s16)quad[2].v.flag;
        dx = (dz * cosine) >> 5;
        dz = (dz * sine) >> 5;

        viewDistanceOrIndex = quad[3].v.flag << 2;
        Q(0).ob[0] = Q(3).ob[0] = dx + x;
        Q(0).ob[1] = Q(1).ob[1] = y;
        Q(0).ob[2] = Q(3).ob[2] = z - dz;
        Q(1).ob[0] = Q(2).ob[0] = x - dx;
        Q(2).ob[1] = Q(3).ob[1] = viewDistanceOrIndex + y;
        Q(1).ob[2] = Q(2).ob[2] = dz + z;
        Q(0).tc[0] = Q(0).tc[1] = 0;
        Q(1).tc[1] = Q(3).tc[0] = 0;
    }
    D_800DD470[0] = 0;
}
#undef REC
#undef CHANNEL_BASE
#undef CHANNEL_FRAMES
#undef V
#undef SCAN
#undef WITHIN
#undef EMIT
#undef Q



/* Process present destinations, then consume each nonempty pending slot. */
void func_1517CFC4(void) {
    ResourceSlot *record;
    s32 index;
    void *destination;

    for (record = D_800DDA90, index = 0; index != 15; index++) {
        if (record->pending != NULL) {
            destination = ((void **)&D_800DD478)[index * 26];
            if (destination != NULL) {
                func_10006240(record->pending, destination, D_8003809C);
                func_10004074(record->pending);
            }
            record->pending = NULL;
        }
        record++;
    }
}

extern Vtx *D_800DDD10[];
extern u8 D_800BE9C0;
extern u32 D_800DDD0C;
extern Gfx D_8008CFA0[];
extern f32 D_800A7248;
f32 cosf(f32);
f32 sinf(f32);

/* Draw a vertical quad with RGBA16 color followed by a packed I4 alpha plane. */
Gfx *func_1517D074(Gfx *dl, s16 x, s16 y, s16 z, f32 angle,
                   s32 halfWidth, s32 halfHeight, u8 w, u8 h, u16 *pixels) {
    u32 index;
    s16 dx, dz;
    Vtx *v;

    index = D_800DDD58;
    v = &D_800DDD10[D_800BE9C0][index * 4];
    if (D_800DDD58 >= D_800DDD0C) return dl;
    gSPDisplayList(dl++, D_8008CFA0);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(dl++, G_CULL_BACK);
    gDPSetOtherMode(dl++, 0x182C3F, 0x0C184B50);

    angle *= D_800A7248;
    dx = cosf(angle) * halfWidth;
    dz = sinf(angle) * halfWidth;
    v[0].v.ob[0] = v[3].v.ob[0] = x + dx;
    v[0].v.ob[1] = v[1].v.ob[1] = y;
    v[0].v.ob[2] = v[3].v.ob[2] = z - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = x - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = y + halfHeight + halfHeight;
    v[1].v.ob[2] = v[2].v.ob[2] = z + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (w << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (h << 5) - 1;

    gSPVertex(dl++, &D_800DDD10[D_800BE9C0][index * 4], 4, 0);
    gDPLoadTextureBlock(dl++, pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
        G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    /* Tile 1 reads the alpha plane immediately after the color texels. */
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
        G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
    gDPSetTileSize(dl++, 1, 0, 0, (w - 1) << 2, (h - 1) << 2);

    D_800DDD10[D_800BE9C0][index * 4].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 1].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 2].v.flag =
    D_800DDD10[D_800BE9C0][index * 4 + 3].v.flag = 0;
    gSP1Triangle(dl++, 0, 2, 1, 0);
    gSP1Triangle(dl++, 0, 3, 2, 0);
    gSPSetGeometryMode(dl++, G_SHADING_SMOOTH);
    D_800DDD58++;
    return dl;
}

void func_1517D578(s16 positionX, s16 positionY, s16 positionZ, f32 value, s32 field8, s32 fieldA, u8 flags) {
    register s16 x;
    register s16 y;
    register s16 z;
    PositionQueueEntry *entry;
    s16 index;

    x = positionX;
    y = positionY;
    z = positionZ;
    index = D_8008CEB0[0];
    if (index < 3) {
        entry = &D_800DDD28[index];
        entry->unk0 = x;
        entry->unk2 = y;
        entry->unk4 = z;
        entry->unkC = value;
        entry->unk8 = field8;
        entry->unkA = fieldA;
        entry->unk6 = flags;
        D_8008CEB0[0] = index + 1;
    }
}

void func_1517D5FC(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_1517D578(arg0, arg1, arg2, D_800DBFF0[arg3].unk380,
                 arg4, arg5, D_800DDD1C >> 3);
}

/* Drain queued position draws in reverse order and preserve the allocation index. */
Gfx *func_1517D690(Gfx *displayList, u16 *pixels) {
    u32 savedIndex;
    PositionQueueEntry *entry;

    savedIndex = D_800DDD58;
    D_800DDD1C += 5;
    if (D_800DDD1C >= 200) D_800DDD1C -= 200;
    while (D_8008CEB0[0] != 0) {
        D_8008CEB0[0]--;
        if (pixels != NULL) {
            entry = &D_800DDD28[D_8008CEB0[0]];
            displayList = func_1517D074(displayList, D_800DDD28[D_8008CEB0[0]].unk0, entry->unk2,
                                      entry->unk4, entry->unkC,
                                      (u16)entry->unk8, (u16)entry->unkA,
                                      16, 32, pixels + entry->unk6 * 640);
        }
    }
    D_800DDD58 = savedIndex;
    return displayList;
}

extern s32 D_800DDD20;
extern u16 *D_800DDD24;
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);

/* Draw matching quads in groups of four, reusing the current texture when possible. */
void func_1517D7B0(Gfx **dl, s32 pass) {
    u32 count;
    s32 base;
    u32 cursor;
    u32 i;
    u32 mask;
    s32 texture;
    s16 w, h;

    texture = 0xFFFF;
    if (D_800DDD10[D_800BE9C0] == NULL) return;
    *dl = func_1517D690(*dl, D_800DDD24);
    if (D_800DDD20 == 0) return;
    cursor = 0;
    if (D_800DDD58 == 0) return;
    gSPDisplayList((*dl)++, D_8008CFA0);
    *dl = func_1510CDB8(*dl, 255, 255, 0);
    base = 0;
    while ((u32)base < D_800DDD58) {
        count = D_800DDD58 - base > 4 ? 16 : (D_800DDD58 - base) * 4;
        /* One bit per quad, indexed by its first vertex. */
        mask = 0;
        for (i = 0; i < count; i += 4) {
            if (pass != D_800DDD10[D_800BE9C0][base * 4 + i + 1].v.flag) {
                mask |= 1 << i;
            }
        }
        if (mask != 0x1111) {
            gSPVertex((*dl)++, &D_800DDD10[D_800BE9C0][base * 4], count, 0);
            for (i = 0; i < count; i += 4) {
                while (cursor < count && (texture != D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag ||
                                           (mask & (1 << cursor)))) {
                    cursor += 4;
                }
                if (cursor >= count && mask != 0x1111) {
                    cursor = 0;
                    while (mask & (1 << cursor)) cursor += 4;
                    /* Retail reads the flag before checking the partial batch limit. */
                    if (texture != D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag && cursor < count) {
                        texture = D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag;
                        w = (D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.tc[0] + 1) >> 5;
                        h = (D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.tc[1] + 1) >> 5;
                        gDPLoadTextureBlock((*dl)++, ((void **)&D_800DD478)[texture], G_IM_FMT_RGBA, G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
                            G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                        /* Tile 1 reads the alpha plane immediately after the color texels. */
                        gDPSetTile((*dl)++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
                            G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                        gDPSetTileSize((*dl)++, 1, 0, 0, (w - 1) << 2, (h - 1) << 2);
                    }
                }
                if (cursor < count && !(mask & (1 << cursor))) {
                    D_800DDD10[D_800BE9C0][base * 4 + cursor].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 1].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 2].v.flag =
                    D_800DDD10[D_800BE9C0][base * 4 + cursor + 3].v.flag = 0;
                    gSP1Triangle((*dl)++, cursor, cursor + 2, cursor + 1, 0);
                    gSP1Triangle((*dl)++, cursor, cursor + 3, cursor + 2, 0);
                    mask |= 1 << cursor;
                }
            }
        }
        base += 4;
    }
    /* Retail advances the list, then writes the shading mask before the opcode. */
    {
        Gfx *command = (*dl)++;
        command->words.w1 = G_SHADING_SMOOTH, command->words.w0 = _SHIFTL(G_GEOMETRYMODE, 24, 8) | _SHIFTL(~0U, 0, 24);
    }
    gDPPipeSync((*dl)++);
}

extern struct127 D_800CC2D0[];
extern u8 D_800DDB80[];

/* Clear activity before the position pass, then retire inactive slot references. */
void func_1517DE5C(void) {
    ResourceSlot *record;
    s32 index;

    if (D_800DDD20 != 0) {
        record = D_800DDA90;
        do {
            record->state = 0;
            record++;
        } while ((u32)record < (u32)D_800DDB80);
        func_1517BBAC((s32)D_800CC2D0[0].x_position,
                     (s32)D_800CC2D0[0].y_position,
                     (s32)D_800CC2D0[0].z_position, 1500,
                     D_800DBFF0->unk380,
                     (s32)D_800DBFF0->unk2F8,
                     (s32)D_800DBFF0->unk2FC,
                     (s32)D_800DBFF0->unk300);
        for (index = 0; index < 15; index++) {
            if (D_800DD478[index].destination != NULL && D_800DDA90[index].state == 0) {
                D_800DD478[index].destination = NULL;
                D_800DDA90[index].pending = NULL;
            }
        }
    }
}

void func_1517E05C(s32 arg0, s32 arg1, s32 arg2) {
    D_800DD470[0] = arg0;
    D_800DD470[1] = arg1;
    D_800DD470[2] = arg2;
}
