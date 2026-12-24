#include <ultra64.h>
#include "structs.h"
s32 func_1505D024(struct127 *, s32, u16, s32);
s32 func_10003C6C(s32, s32, s32, s32, s32);
f32 func_1514462C(struct134 *);
f32 func_15144598(struct134 *);
s32 func_150A1DA0(struct127 *, s32, s32);

typedef struct ShapeMeasureNode {
    u8 *descriptor;
    f32 volume;
    f32 area;
    struct ShapeMeasureNode *next;
} ShapeMeasureNode;


extern void (*D_8008B0C0[])(u8 *, u8 *);
extern s32 D_800DCD7C;
extern u8 D_800DCD20[];
extern u8 D_800DCD27;
extern void (*D_8008B090[])();
extern u8 *D_800DCD78;
extern f32 D_800A6520;
extern f32 D_800A6524;
extern s32 D_800DCD10[];
extern u8 D_800CC2D0[];

typedef struct LinkedNode {
    struct LinkedNode *next;
    u8 data[0x30];
} LinkedNode;

extern LinkedNode *D_800DCD84;
extern u8 D_800DCD24[], D_800DCD28[];
extern u8 D_800DCD3C, D_800DCD3D;
u8 *func_1515EB84(s32, s32, s32, s32, LinkedNode *);

/* Non-matching placeholders for the text-only asm slice asm/18A8F0.s. */

struct226 *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
f32 func_1515F008(u8 *arg0, s32 arg1);
void func_1515F040(f32 arg0, s32 arg1);
void func_1515F0AC(f32 arg0, s32 arg1);

u8 *func_1515D440(void) {
    u8 *temp_v0 = (u8 *) allocate_memory(0x10, 1, 2, 0);

    bzero(temp_v0, 0x10);
    return temp_v0;
}

// Matched with guarded frame and local-slot normalization.
/* The allocator and clear both use the same 0x60-byte record stride. */
u8 *func_1515D480(s32 count) {
    u8 *records = (u8 *)allocate_memory(count * 0x60, 1, 2, 0);

    bzero(records, count * 0x60);
    return records;
}

void func_1515D4D4(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    if (arg3 >= D_800DCD27) {
        D_800DCD20[0] = arg0;
        D_800DCD20[1] = arg1;
        D_800DCD20[2] = arg2;
        D_800DCD7C = 1;
        D_800DCD27 = arg3;
    }
}

u8 *func_1515D520(void) {
    LinkedNode *node = (LinkedNode *) allocate_memory(0x34, 1, 2, 2);
    LinkedNode *ptr;
    LinkedNode *prev;
    LinkedNode *head;
    LinkedNode * volatile saved;

    if (node != 0) {
        saved = node;
        bzero(node, 0x34);
        node = saved;
        head = (LinkedNode *) D_800DCD78;
        if (head != 0) {
            ptr = head->next;
            prev = head;
            if (ptr != 0) {
                do {
                    prev = ptr;
                    ptr = ptr->next;
                } while (ptr != 0);
            }
            prev->next = node;
        } else {
            D_800DCD78 = (u8 *) node;
        }
        node->next = 0;
    }
    return (u8 *) node;
}

struct226 *func_1515D5AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, u8 arg9) {
    return func_1515D5F8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
}

/* Initialize the linked effect. The three halfwords may also encode an owner address. */
struct226 *func_1515D5F8(s32 x, s32 y, s32 z, s32 kind, s32 red, s32 green,
                  s32 blue, s32 alpha, s32 mode, u8 flags) {
    struct226 *node = (struct226 *)func_1515D520();

    if (node != NULL) {
        ((u8 *)node)[4] = 0;
        node->unk5 = red;
        node->unk6 = green;
        node->unk7 = blue;
        ((u8 *)node)[8] = alpha;
        node->unk9 = mode;
        ((u8 *)node)[11] = flags;
        ((u8 *)node)[10] = 0;
        node->unkE = x;
        node->unk10 = y;
        node->unk12 = z;
        node->unk2F = kind;
        ((u8 *)node)[44] = 127;
        ((u8 *)node)[45] = 0;
        ((u8 *)node)[46] = 0;
    }
    return node;
}

void func_1515D69C(void) {
    u8 *ptr = D_800DCD78;

    if (ptr != 0) {
        do {
            ptr[0xC] = 0;
            ptr[0x30] = 0;
            ptr = *(u8 **) ptr;
        } while (ptr != 0);
    }
}

void func_1515D6C8() {
}

extern s32 D_800BE628;
extern u8 D_800BE9C0;
void func_1515EF74(u8 *);

/* Append the view's matrix coefficients to the display list.
 * Reload each coefficient after the command-word store for guest alias order. */
Gfx *func_1515D6D0(Gfx *gfx, s32 view) {

    gSPNumLights(gfx++, 0);
    gSPSetGeometryMode(gfx++, G_LIGHTING);
    func_1515EF74((u8 *)((u32)D_800BE628 + (u32)view * 0x180U +
                         D_800BE9C0 * 0x40U + 0x100U));
    /* Index 0x10 is the retail microcode's coefficient command index. */
    gMoveWd(gfx++, 0x10, 0, ((u32)(D_800DCD10[0] >> 16) << 16) | ((D_800DCD10[1] >> 16) & 0xFFFF));
    gMoveWd(gfx++, 0x10, 8, ((u32)(D_800DCD10[0] >> 16) << 16) | ((D_800DCD10[1] >> 16) & 0xFFFF));
    gMoveWd(gfx++, 0x10, 4, (u32)(D_800DCD10[2] >> 16) << 16);
    gMoveWd(gfx++, 0x10, 12, (u32)(D_800DCD10[2] >> 16) << 16);
    gMoveWd(gfx++, 0x10, 16, ((u32)D_800DCD10[0] << 16) | (D_800DCD10[1] & 0xFFFF));
    gMoveWd(gfx++, 0x10, 24, ((u32)D_800DCD10[0] << 16) | (D_800DCD10[1] & 0xFFFF));
    gMoveWd(gfx++, 0x10, 20, (u32)D_800DCD10[2] << 16);
    gMoveWd(gfx++, 0x10, 28, (u32)D_800DCD10[2] << 16);
    gMoveWd(gfx++, 0x10, 32, 0);
    gMoveWd(gfx++, 0x10, 36, (u32)D_800DCD10[3] << 16);
    gMoveWd(gfx++, 0x10, 40, 0);
    gMoveWd(gfx++, 0x10, 44, (u32)D_800DCD10[3] << 16);
    return gfx;
}

extern u8 *D_800DBFF0;
extern s8 D_800DCD30[];
extern u8 D_800DCD40[];
struct PacketLight1515EC78;
void func_1515E278(volatile s32, volatile s32, volatile s32, volatile s32,
                   u8 *volatile, s32, u32);
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
void func_1515EC78(struct PacketLight1515EC78 *, s32, u8 *, s32, s32, s32, u32);

/* Match the guest's low-word arithmetic and variable shifts. */
#if defined(__sgi)
#define LIGHT_VIEW_BIT(view) (1U << (view))
#define LIGHT_MARK_BIT(view) (1 << (view))
#define LIGHT_SQUARED_DELTA(a, b) (((a) - (b)) * ((a) - (b)))
#else
#define LIGHT_VIEW_BIT(view) (1U << ((u32)(view) & 31))
#define LIGHT_MARK_BIT(view) LIGHT_VIEW_BIT(view)
#define LIGHT_SQUARED_DELTA(a, b) (((u32)(a) - (u32)(b)) * ((u32)(a) - (u32)(b)))
#endif

/* Select nearby lights, blend ambient history and append the view's light commands. */
Gfx *func_1515D914(Gfx *commands, s32 slot, s32 x, s32 y, s32 z, s32 mode,
                    u8 *lightData, s32 capacity, u8 *ambientData, u8 *countOut,
                    s32 channels, u8 *history, s32 flags, u8 **nodesOut) {
    s32 i;
    s32 j;
    s32 found;
    s32 odd;
    u8 *node;
    s16 query[3];
    u8 ambient[3];
    u8 extra[3];
    u32 slotMask;
    u8 *selected[11];
    s32 distances[11];
    /* Retail carries the last positional distance. A directional light first
     * reads the pre-existing word at the caller's SP - 0x84 on IDO. */
    s32 distance;
    u8 secondary[3];
    u8 environment[3];
    u8 secondaryAlpha;
    u8 environmentAlpha;
    f32 length;
    f32 direction[3];
    s32 position[3];

    func_1515E278(x, y, z, channels, ambient, mode, flags);
    if (flags & 2) {
        func_1515E43C(x, y, z, channels, secondary, environment,
                      &secondaryAlpha, &environmentAlpha);
        for (i = 0; i < 3; i++) {
            u8 factor = (((255 - ambient[i]) * secondaryAlpha) >> 8) + ambient[i];
            extra[i] = (secondary[i] * factor) >> 8;
            factor = (((255 - ambient[i]) * environmentAlpha) >> 8) + ambient[i];
            ambient[i] = (environment[i] * factor) >> 8;
        }
    }
    for (i = 0; i < 3; i++) {
        if (history != 0) {
            if (!(flags & 8)) {
                ambient[i] = (ambient[i] + history[i] * 3) >> 2;
            }
            history[i] = ambient[i];
        }
        ambientData[i] = ambientData[i + 4] = ambient[i];
    }
    for (i = 0; i < capacity; i++) {
        distances[i] = 0x7FFFFFFF;
    }
    /* The view query can be projected 1000 units in front of the actor. */
    if (!(flags & 1)) {
        query[0] = x;
        query[1] = y;
        query[2] = z;
    } else {
        typedef struct {
            u8 pad[0x2BC];
            f32 focus[3];
            u8 pad2C8[0x30];
            f32 origin[3];
            u8 pad304[0x69C];
        } LightView;

        direction[0] = ((LightView *) D_800DBFF0)[slot].focus[0] -
                       ((LightView *) D_800DBFF0)[slot].origin[0];
        direction[1] = ((LightView *) D_800DBFF0)[slot].focus[1] -
                       ((LightView *) D_800DBFF0)[slot].origin[1];
        direction[2] = ((LightView *) D_800DBFF0)[slot].focus[2] -
                       ((LightView *) D_800DBFF0)[slot].origin[2];
        length = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);

        if (length != 0.0f) {
            length = 1000.0f / length;
            query[0] = (s32) (direction[0] * length + (f32) x);
            query[1] = (s32) (direction[1] * length + (f32) y);
            query[2] = (s32) (direction[2] * length + (f32) z);
        } else {
            query[0] = x;
            query[1] = y;
            query[2] = z;
        }
    }
    /* Keep one slot for the final light. Equal distances retain list order. */
    slotMask = LIGHT_VIEW_BIT(slot);
    found = 0;
    node = D_800DCD78;
    while (node != 0) {
        if (((node[0xC] & slotMask) || (flags & 0x20) || !(node[8] & 1)) &&
            (node[8] & channels) && node[9] == 0 && !(node[0xA] & slotMask)) {
            if (node[4] == 0) {
                position[0] = *(s16 *) (node + 0xE);
                if (position[0] != -32768) {
                    position[1] = *(s16 *) (node + 0x10);
                    position[2] = *(s16 *) (node + 0x12);
                } else {
                    f32 *coordinates = (f32 *) (((u32) *(s16 *) (node + 0x10) << 16) |
                                                (*(s16 *) (node + 0x12) & 0xFFFF));
                    position[0] = (s32) coordinates[0];
                    position[1] = (s32) coordinates[1];
                    position[2] = (s32) coordinates[2];
                }
                distance = LIGHT_SQUARED_DELTA(query[0], position[0]) +
                           LIGHT_SQUARED_DELTA(query[1], position[1]) +
                           LIGHT_SQUARED_DELTA(query[2], position[2]);
                if (!(flags & 4) && (node[0x2F] << 17) < distance) {
                    distance = 0x7FFFFFFF;
                }
            }
            for (i = 0; i < capacity - 1; i++) {
                if (distance < distances[i]) {
                    for (j = capacity - 2; j > i; j--) {
                        distances[j] = distances[j - 1];
                        selected[j] = selected[j - 1];
                    }
                    distances[i] = distance;
                    selected[i] = node;
                    if (found != capacity - 1) {
                        found++;
                    }
                    break;
                }
            }
        }
        node = *(u8 **) node;
    }
    /* An odd count needs an extra packet. Bit 7 reports this to the caller. */
    if (capacity != 0) {
        if (found & 1) {
            odd = 1;
            if (nodesOut != 0) {
                nodesOut[found] = 0;
            }
        } else {
            odd = 0;
        }
        if (countOut != 0) {
            if (odd) {
                *countOut = (found + odd + 1) | 0x80;
            } else {
                *countOut = found + odd + 1;
            }
        }
        gMoveWd(commands++, G_MW_NUMLIGHT, G_MWO_NUMLIGHT, (found + odd + 1) * 48);
    } else {
        if (countOut != 0) {
            *countOut = found;
        }
        gMoveWd(commands++, G_MW_NUMLIGHT, G_MWO_NUMLIGHT, found * 48);
    }
    if (capacity != 0) {
        u8 *data = lightData + (D_800BE9C0 * capacity + found) * 48;
        data[8] = D_800DCD30[slot * 3];
        data[9] = D_800DCD30[slot * 3 + 1];
        data[10] = D_800DCD30[slot * 3 + 2];
        if (flags & 2) {
            data[0] = data[4] = extra[0];
            data[1] = data[5] = extra[1];
            data[2] = data[6] = extra[2];
        } else {
            data[4] = 0;
            data[0] = 0;
            data[5] = 0;
            data[1] = 0;
            data[6] = 0;
            data[2] = 0;
        }
        data -= found * 48;
        for (i = 0; i < found; i++) {
            node = selected[i];
            if (nodesOut != 0) {
                nodesOut[i] = node;
            }
            if (flags & 0x20) {
                node[0xC] = (u16)(node[0xC] | LIGHT_MARK_BIT(slot));
            }
            if (node[4] == 0) {
                func_1515EC78((struct PacketLight1515EC78 *)node, slot, data, x, y, z, flags);
            }
            gDma2p(commands++, G_MOVEMEM, data, 48, G_MV_LIGHT, 96U + i * 48U);
            data += 48;
        }
        if (odd) {
            gDma2p(commands++, G_MOVEMEM, D_800DCD40, 48, G_MV_LIGHT, 96U + i * 48U);
        }
        gDma2p(commands++, G_MOVEMEM, lightData + (D_800BE9C0 * capacity + i) * 48,
               48, G_MV_LIGHT, 48U + (i + odd + 1) * 48U);
        gDma2p(commands++, G_MOVEMEM, ambientData, 48, G_MV_LIGHT, 48U + (i + odd + 2) * 48U);
    }
    return commands;
}

#undef LIGHT_VIEW_BIT
#undef LIGHT_MARK_BIT
#undef LIGHT_SQUARED_DELTA

extern LinkedNode *D_800DCD80;
extern u8 D_800DCD23;

/* Resolve a point's base RGB, then apply optional primary/secondary shading. */
void func_1515E278(volatile s32 x, volatile s32 y, volatile s32 z, volatile s32 mask,
                   u8 *volatile rgb, s32 shade, u32 options) {
    s32 value;
    s32 scale;
    s32 i;
    u8 temporary[3];
    u8 primary[3];
    u8 secondary[3];
    u8 secondaryExtra;
    u8 primaryExtra;
    u8 factor;
    u8 *record;
    u8 *source;
    u8 *end;
    u8 *output;

    record = func_1515EB84(x, y, z, mask, D_800DCD80);
    /* Both branch paths reload the homed output pointer. */
    output = rgb;
    if (record != 0) {
        output = rgb;
        output[0] = (*(u32 *)(record + 0x18)) & 0xFF;
        output[1] = (*(u32 *)(record + 0x18) >> 8) & 0xFF;
        output[2] = (*(u32 *)(record + 0x18) >> 16) & 0xFF;
    } else {
        scale = 256 - ((((u32)shade >> 5) & 3) << 6);
        source = D_800DCD20;
        end = &D_800DCD23;
        do {
            *output++ = (*source++ * scale) >> 8;
        } while (source != end);
    }
    /* Sample all three homed coordinates even when shading is disabled.
     * Reuse the scalar scratch after the base-color phase. */
    i = x;
    scale = y;
    value = z;
    if (options & 0x10) {
        func_1515E43C(i, scale, value, mask, primary, secondary,
                      &secondaryExtra, &primaryExtra);
        output = rgb;
        for (i = 0; i != 3; i++) {
            factor = (((255 - *output) * secondaryExtra) >> 8) + *output;
            temporary[i] = (primary[i] * factor) >> 8;
            factor = (((255 - *output) * primaryExtra) >> 8) + *output;
            *output = (secondary[i] * factor) >> 8;
            value = *output + ((temporary[i] * 7) >> 3);
            if (value >= 256) {
                value = 255;
            }
            *output++ = value;
        }
    }
}

/* Resolve packed record colors or copy the live default colors in byte order. */
void func_1515E43C(s32 x, s32 y, s32 z, s32 unused,
                   u8 *primary, u8 *secondary, u8 *secondaryExtra, u8 *primaryExtra) {
    u8 *record = func_1515EB84(x, y, z, 0, D_800DCD84);

    if (record != 0) {
        primary[0] = (*(u32 *)(record + 0x18)) & 0xFF;
        primary[1] = (*(u32 *)(record + 0x18) >> 8) & 0xFF;
        primary[2] = (*(u32 *)(record + 0x18) >> 16) & 0xFF;
        secondary[0] = (*(u32 *)(record + 0x1C)) & 0xFF;
        secondary[1] = (*(u32 *)(record + 0x1C) >> 8) & 0xFF;
        secondary[2] = (*(u32 *)(record + 0x1C) >> 16) & 0xFF;
        *secondaryExtra = (*(u32 *)(record + 0x1C) >> 24) & 0xFF;
        *primaryExtra = (*(u32 *)(record + 0x18) >> 24) & 0xFF;
    } else {
        primary[0] = D_800DCD24[0];
        primary[1] = D_800DCD24[1];
        primary[2] = D_800DCD24[2];
        secondary[0] = D_800DCD28[0];
        secondary[1] = D_800DCD28[1];
        secondary[2] = D_800DCD28[2];
        *secondaryExtra = D_800DCD3C;
        *primaryExtra = D_800DCD3D;
    }
}

/* Replay the view's light packets. Bit 7 adds the fixed light for odd lists. */
Gfx *func_1515E544(Gfx *commands, s32 lightDataAddress, u8 recordsPerBuffer,
                    u8 packedCount, u8 *trailingRecord) {
    s32 count = packedCount & 0x7F;
    s32 fixedLight;
    s32 i;

    if (count != packedCount) {
        fixedLight = 1;
    } else {
        fixedLight = 0;
    }
    gSPNumLights(commands++, count * 2);
    for (i = 0; i < count - fixedLight - 1; i++) {
        gDma2p(commands++, G_MOVEMEM,
            (D_800BE9C0 * recordsPerBuffer + i) * 48 + (u32)lightDataAddress,
            48, G_MV_LIGHT, (i + 2) * 48U);
    }

    if (fixedLight) {
        gDma2p(commands++, G_MOVEMEM, D_800DCD40, 48, G_MV_LIGHT, (i + 2) * 48U);
    }
    gDma2p(commands++, G_MOVEMEM,
        (D_800BE9C0 * recordsPerBuffer + i) * 48 + (u32)lightDataAddress,
        48, G_MV_LIGHT, 48U + (i + fixedLight + 1) * 48U);
    gDma2p(commands++, G_MOVEMEM, trailingRecord, 48, G_MV_LIGHT,
        48U + (i + fixedLight + 2) * 48U);
    return commands;
}

typedef struct PointLight1515E888 {
    u8 pad00[5];
    u8 color[3];
    u8 pad08[6];
    s16 x, y, z;
    u8 pad14[0x1B];
    u8 strength;
} PointLight1515E888;

extern u8 D_800D9E21;
extern u8 D_800D9E28[];

/* Add local lights to the point's base color. */
void func_1515E888(s32 unused, s32 x, s32 y, s32 z, s32 mask, u8 *rgb,
                   s32 shade, u32 options) {
    u8 stackPad[8]; /* Unused top of the original 0x70-byte frame. */
    f32 position[3];
    f32 color[3];
    f32 strength;
    f32 distanceSquared;
    f32 dx, dy, dz;
    f32 lightZ;
    f32 weight;
    s32 i;
    s32 count;
    s32 value;
    PointLight1515E888 *light;

    func_1515E278(x, y, z, mask, rgb, shade, options);
    color[0] = rgb[0];
    color[1] = rgb[1];
    color[2] = rgb[2];

    /* The table starts at index zero, with one fewer light than the count. */
    count = D_800D9E21 & 0x7F;
    for (i = 0; i < count - 1; i++) {
        light = ((PointLight1515E888 **)D_800D9E28)[i];
        if (light != 0) {
            position[0] = light->x;
            position[1] = light->y;
            position[2] = light->z;
            strength = light->strength * 2048.0f;
            dx = position[0] - x;
            dy = position[1] - y;
            lightZ = position[2];
            dz = lightZ - z;
            /* Keep the original single-precision grouping and upper clamp. */
            distanceSquared = dz * dz + (dx * dx + dy * dy);
            weight = strength / distanceSquared;
            if (weight > 1.0f) {
                weight = 1.0f;
            }
            color[0] += weight * light->color[0];
            color[1] += weight * light->color[1];
            color[2] += weight * light->color[2];
        }
    }

    value = color[0];
    if (value >= 256) {
        value = 255;
    }
    rgb[0] = value;
    value = color[1];
    if (value >= 256) {
        value = 255;
    }
    rgb[1] = value;
    value = color[2];
    if (value >= 256) {
        value = 255;
    }
    rgb[2] = value;
}

/* Find the first enabled record accepting the supplied point. */
u8 *func_1515EB84(s32 x, s32 y, s32 z, s32 mask, LinkedNode *node) {
    struct127 query;
    u8 *record;

    query.y_position = y;
    query.unk180 = y;
    query.old_y_position = y;
    query.x_position = x;
    query.old_x_position = x;
    query.z_position = z;
    query.old_z_position = z;

    if (node != 0) {
        do {
            record = *(u8 **)&node->data[0];
            if (record[0x14] == 0 &&
                (mask == 0 || ((*(u32 *)(record + 0x18) >> 24) & mask) != 0) &&
                ((record[0x15] >> 2) == 24 ||
                 (*(u32 *)(record + 0x18) >> 31) == 0) &&
                func_150A1DA0(&query, (s32)record, 0) == 0) {
                return *(u8 **)&node->data[0];
            }
            node = node->next;
        } while (node != 0);
    }
    return 0;
}

typedef struct PacketLight1515EC78 {
    u8 pad00[5];
    u8 color[3];
    u8 pad08[6];
    s16 x, y, z;
    s16 cache[4][3];
    u8 pad2C[3];
    u8 strength;
    u8 validViews;
} PacketLight1515EC78;

extern u8 D_800D9C10[];
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);

/* Build a light packet, caching the transformed position for each view. */
void func_1515EC78(PacketLight1515EC78 *light, s32 view, u8 *packet,
                   s32 x, s32 y, s32 z, u32 flags) {
    f32 length;
    f32 transformed[3];
    s32 i;
    f32 dx, dy, dz;
    s32 direction[3];
    s32 position[3];

    position[0] = light->x;
    if (position[0] != -32768) {
        position[1] = light->y;
        position[2] = light->z;
    } else {
        /* The sentinel turns Y and Z into the high and low halves of a guest pointer. */
        f32 *coords = (f32 *)(((u32)light->z & 0xFFFF) |
                              ((u32)light->y << 16));
        position[0] = coords[0];
        position[1] = coords[1];
        position[2] = coords[2];
    }

    /* Compute direction in world space before replacing the position. */
    if (flags & 2) {
        dx = (s32)((u32)position[0] - (u32)x);
        dy = (s32)((u32)position[1] - (u32)y);
        dz = (s32)((u32)position[2] - (u32)z);
        length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (length != 0.0f) {
            length = 127.0f / length;
            dx *= length;
            dy *= length;
            dz *= length;
        } else {
            dy = 0;
            dx = 127.0f;
            dz = dy;
        }
        direction[0] = dx;
        direction[1] = dy;
        direction[2] = dz;
    } else {
        direction[0] = 0;
        direction[1] = 0;
        direction[2] = 127;
    }

    /* Only the position is cached. Direction depends on the sample point. */
    i = 1 << view;
    if (light->validViews & i) {
        position[0] = light->cache[view][0];
        position[1] = light->cache[view][1];
        position[2] = light->cache[view][2];
    } else {
        func_150A7960((f32 *)(D_800D9C10 + view * 64),
                      position[0], position[1], position[2],
                      &transformed[0], &transformed[1], &transformed[2]);
        position[0] = transformed[0];
        position[1] = transformed[1];
        position[2] = transformed[2];
        light->cache[view][0] = position[0];
        light->cache[view][1] = position[1];
        light->cache[view][2] = position[2];
        light->validViews |= i;
    }

    for (i = 0; i < 3; i++) {
        packet[i] = light->color[i];
        packet[4 + i] = light->color[i];
        packet[8 + i] = direction[i];
        ((s16 *)(packet + 0x20))[i] = position[i];
        ((s16 *)(packet + 0x28))[i] = position[i];
    }
    packet[0xC] = light->strength;
}

void func_1515EF74(u8 *arg0) {
    func_1515F040(1.0f / func_1515F008(arg0, 0), 0);
    func_1515F040(1.0f / func_1515F008(arg0, 5), 1);
    func_1515F040(1.0f / func_1515F008(arg0, 10), 2);
    func_1515F0AC(-func_1515F008(arg0, 14), 3);
}

// Matched with guarded pointer/value register normalization.
f32 func_1515F008(u8 *arg0, s32 arg1) {
    s32 temp_v0;
    u8 *temp_v1 = arg0 + arg1 * 2;

    temp_v0 = *(s16 *) temp_v1;
    temp_v0 = *(u16 *) (temp_v1 + 0x20) | (temp_v0 << 16);
    return temp_v0 * 1.52587890625e-05f;
}

void func_1515F040(f32 arg0, s32 arg1) {
    if (D_800A6520 <= arg0) {
        arg0 = D_800A6520;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    arg0 *= 65536.0f;
    D_800DCD10[arg1] = (s32) arg0;
}

void func_1515F0AC(f32 arg0, s32 arg1) {
    if (D_800A6524 <= arg0) {
        arg0 = D_800A6524;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    D_800DCD10[arg1] = (s32) arg0;
}

void *func_15105C24(s32 key);
void func_10004074(void *);

/* The caller supplies a live list member. Unlink it before freeing it. */
void func_1515F10C(void *member) {
    LinkedNode *node = (LinkedNode *)D_800DCD78;
    LinkedNode *previous = NULL;

    while (node != member) {
        previous = node;
        node = node->next;
    }
    if (previous != NULL) {
        previous->next = node->next;
    } else {
        D_800DCD78 = (u8 *)node->next;
    }
    func_10004074(node);
}

void func_1515F170(s32 arg0, u8 arg1) {
    u8 *ptr = D_800DCD78;

    if (ptr != 0) {
        do {
            if (arg0 == *(ptr + 0xB)) {
                *(ptr + 9) = arg1;
            }
            ptr = *(u8 **) ptr;
        } while (ptr != 0);
    }
}

/* Allocate a linked shape record with its volume and area measurements. */
u8 *func_1515F1B0(u8 *descriptor) {
    ShapeMeasureNode *node = (ShapeMeasureNode *)func_10003C6C(0x10, 1, 2, 0, 1);

    if (node == NULL) {
        return NULL;
    }
    node->descriptor = descriptor;
    if (descriptor != NULL) {
        node->volume = func_1514462C((struct134 *)descriptor);
    } else {
        node->volume = 0.0f;
    }
    if (descriptor != NULL) {
        node->area = func_15144598((struct134 *)descriptor);
    } else {
        node->area = 0.0f;
    }
    node->next = NULL;
    return (u8 *)node;
}

void func_1515F25C(u8 **arg0, u8 *arg1) {
    *(u8 **)(arg1 + 0xC) = *arg0;
    *arg0 = arg1;
}

void func_1515F270(u8 *arg0, u8 *arg1) {
    s32 idx = *(s32 *) (arg1 + 0x18);

    if (idx >= 0) {
        if (idx < 0xC) {
            if (D_8008B090[idx] != 0) {
                D_8008B090[idx](arg0, arg1);
            }
        }
    }
}

void func_1515F2B8(u8 *arg0, s32 arg1) {
    func_1505D024((struct127 *)arg0, 0x6001D, *(u16 *) (arg0 + 0x7A), -1);
}

/* Forward both incoming pointers through the three-entry color table. */
void func_1515F2E8(u8 *arg0, u8 *arg1) {
    if (*(arg0 + 0x3B) == 1) {
        s32 idx = *(s32 *) (arg1 + 0x1C);

        if (idx >= 0) {
            if (idx < 3) {
                D_8008B0C0[idx](arg0, arg1);
            }
        }
    }
}

extern f32 D_800DCD94, D_800DCD98, D_800DCD9C, D_800DCDA0;
extern f32 D_800A6530, D_800BE9A4;
f32 func_15144B68(f32);

/* Each channel moves halfway toward its target. If the floating value is
 * already there, keep the published byte. Submit all three at priority zero. */
void func_1515F338(u8 *actor, u8 *settings) {
    u8 red, green, blue;

    red = D_800DCD20[0];
    green = D_800DCD20[1];
    blue = D_800DCD20[2];

    if (D_800DCD94 != 97.0f) {
        D_800DCD94 += (97.0f - D_800DCD94) * 0.5f;
        red = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 96.0f) {
        D_800DCD98 += (96.0f - D_800DCD98) * 0.5f;
        green = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 98.0f) {
        D_800DCD9C += (98.0f - D_800DCD9C) * 0.5f;
        blue = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(red, green, blue, 0);
}

void func_1515F5C4(u8 *actor, u8 *settings) {
    u8 red, green, blue;

    red = D_800DCD20[0];
    green = D_800DCD20[1];
    blue = D_800DCD20[2];

    if (D_800DCD94 != 229.0f) {
        D_800DCD94 += (229.0f - D_800DCD94) * 0.5f;
        red = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 253.0f) {
        D_800DCD98 += (253.0f - D_800DCD98) * 0.5f;
        green = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 160.0f) {
        D_800DCD9C += (160.0f - D_800DCD9C) * 0.5f;
        blue = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(red, green, blue, 0);
}

/* Sample the current phase before advancing it for the next update. */
void func_1515F850(u8 *actor, u8 *settings) {
    f32 wave;
    f32 targetRed, targetGreen, targetBlue;
    u8 color[3];

    color[0] = D_800DCD20[0];
    color[1] = D_800DCD20[1];
    color[2] = D_800DCD20[2];

    wave = sinf(D_800DCDA0);
    targetRed = wave * 29.5f + 127.5f;
    targetGreen = wave * 71.0f + 109.0f;
    targetBlue = wave * 26.0f + 26.0f;
    D_800DCDA0 += D_800A6530 * D_800BE9A4;
    D_800DCDA0 = func_15144B68(D_800DCDA0);

    if (D_800DCD94 != targetRed) {
        D_800DCD94 += (targetRed - D_800DCD94) * 0.5f;
        color[0] = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != targetGreen) {
        D_800DCD98 += (targetGreen - D_800DCD98) * 0.5f;
        color[1] = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != targetBlue) {
        D_800DCD9C += (targetBlue - D_800DCD9C) * 0.5f;
        color[2] = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(color[0], color[1], color[2], 0);
}

/* Retail only probes these fields. The short circuit keeps IDO's sign
 * branch even though both paths return without updating either record. */
void func_1515FB70(u8 *actor, u8 *settings) {
    if (actor[0x3B] == 1) {
        s32 value = *(const volatile s32 *)(settings + 0x1C);
        if (value >= 0 && value != 0) {
            return;
        }
    }
}

void func_1515FB94(u8 *arg0, s32 arg1) {
    func_1505D024((struct127 *)arg0, 0x6002D, *(u16 *) (arg0 + 0x7A), -1);
}

void func_1515FBC4(u8 *arg0, s32 arg1) {
    s32 index;
    s32 temp_v1 = 0;
    void *node = func_15105C24(arg1);

    if (node != NULL) {
        temp_v1 = *(s32 *) ((u8 *)node + 0x98);
    }
    if (temp_v1 != 0) {
        index = (temp_v1 - (s32) D_800CC2D0) / 0x32C;
    } else {
        index = -1;
    }
    func_1505D024((struct127 *)arg0, 0x6002E, *(u16 *) (arg0 + 0x7A), index);
}

void func_1515FC34(s32 arg0, u8 arg1) {
    func_1505D024((struct127 *)arg0, 0x33, 0xC000, -1);
}

typedef struct {
    u8 retained00[0x120];
    u8 disabled;
} TriggerGate1515FC60;

typedef struct {
    u8 retained00[0x14];
    f32 positionX;
    u8 retained18[4];
    f32 positionZ;
    u8 retained20[0xC4];
    s16 comparisonOffset;
    u8 retainedE6[0x236];
    TriggerGate1515FC60 *condition;
} TriggerActor1515FC60;

typedef struct {
    s16 originX;
    u8 retained02[2];
    s16 originZ;
    s16 thresholdUnits;
    u8 retained08[0x10];
    s32 handlerIndex;
    u32 scaleUnits;
} TriggerDescription1515FC60;

extern f32 D_800A6534;
s32 func_150AD960(s32, s32, s32, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(struct127 *);
void func_1507CD64(struct127 *, s32);

/* IDO rounds the signed word first, then adds 2^32 for a negative word.
 * A direct native unsigned cast can round differently near 0x80000000. */
#if defined(__sgi)
#define triggerUnsignedFloat1515FC60(value) ((f32)(value))
#else
static f32 triggerUnsignedFloat1515FC60(u32 value) {
    volatile f32 converted = (f32)(s32)value;

    if ((s32)value < 0) {
        converted += 4294967296.0f;
    }
    return converted;
}
#endif

/* Apply the activation sequence when the linked gate and scaled distance pass. */
void func_1515FC60(u8 *actorArg, u8 *trigger) {
    TriggerActor1515FC60 *actor = (TriggerActor1515FC60 *)actorArg;
    s32 measured;
    f32 scale;
    f32 threshold;

    if (actor->condition == NULL || actor->condition->disabled != 0) {
        return;
    }
    if (((TriggerDescription1515FC60 *)trigger)->scaleUnits != 0) {
        scale = triggerUnsignedFloat1515FC60(((TriggerDescription1515FC60 *)trigger)->scaleUnits) * D_800A6534;
        measured = func_150AD960(((TriggerDescription1515FC60 *)trigger)->originX, ((TriggerDescription1515FC60 *)trigger)->originZ,
                                (s32)actor->positionX, (s32)actor->positionZ);
        threshold = (f32)((TriggerDescription1515FC60 *)trigger)->thresholdUnits * scale -
                    (f32)actor->comparisonOffset;
        if ((f32)measured < threshold) {
            return;
        }
    }
    func_1505D024((struct127 *)actorArg, 0x2F, 0, -1);
    func_15136C3C(actorArg, 1, 1, 1, 1, 0, 255, 1);
    func_15145A50((struct127 *)actorArg);
    func_1507CD64((struct127 *)actorArg, 6);
}
