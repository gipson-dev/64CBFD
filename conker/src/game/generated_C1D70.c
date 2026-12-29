#include <ultra64.h>
typedef struct {
    u8 padding0;
    u8 slotRange;
    u8 padding2[2];
    s16 (*points)[8];
} PackedPointSource948C0;

extern f32 (*D_800D2C20)[4];
void func_1509499C(PackedPointSource948C0 *, s16 **);
void func_150A7960(f32 matrix[4][4], f32 x, f32 y, f32 z,
                   f32 *outX, f32 *outY, f32 *outZ);

extern s32 D_80082FA4;
extern u8 *D_800BE628;
extern u8 D_800BE9C0;
extern f32 D_8009DEC0;
extern f32 D_800380A0, D_800380A4;
extern f32 D_800D2C70, D_800D2C74, D_800D2C78, D_800D2C7C;
extern f32 D_800D2C80, D_800D2C84, D_800D2C88;
extern u8 D_800D2DA8, D_800D2DA9, D_800D2DAA, D_800D2DAB;
extern u8 D_800BE9A0;
extern f32 D_800D2CA8[][4][4];
extern f32 D_800D9B20;
extern Mtx *D_800DC2A0[];
void func_150A7A48(f32 left[4][4], f32 right[4][4], f32 product[4][4]);
void func_150A7A00(f32 matrix[4][4], f32 x, f32 y, f32 z,
                   f32 *outX, f32 *outY, f32 *outZ, f32 *outW);
s32 func_1509563C(f32 x, f32 y, f32 z, f32 *screenX, f32 *screenY,
                   f32 *depth, f32 *divisor, f32 maximum);

typedef struct {
    u8 prefix[0xC];
    f32 scaleX, scaleY;
    f32 flatScaleX, flatScaleY;
    f32 projectedScaleX, projectedScaleY;
    f32 clipTop, clipBottom, clipLeft, clipRight;
    f32 translateX, translateY;
    u8 padding3C[4];
    Vp viewports[20];
} ProjectedViewFrame95760;

s32 func_15095A90(s32, s32, f32, f32, f32, s32, s32, s32, s32);
void func_15095B08(s32, f32, f32, f32, s32, s32 *);
extern u32 D_800D2CA0;
extern u8 D_800873D0[];

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;

typedef struct {
    u32 image;
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u8 frames;
    u8 padB;
} structC1D70Descriptor;

typedef struct {
    s16 coordinates[3];
    s16 extentX, extentY;
    u8 alpha;
    u8 animationStep;
    u8 animationFrame;
    u8 flipFlags;
    u8 paddingE[2];
    structC1D70Descriptor *descriptor;
} ProjectedPacket95B08;

s32 func_15095D34(Gfx *, ProjectedPacket95B08 *, s32, s32, s32);

extern structC1D70Descriptor D_800D2C90;

void func_15095060(structC1D70Source *, s32, u8 *);
Gfx *func_150950D4(Gfx *, structC1D70Descriptor *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Non-matching placeholders for the text-only asm slice asm/C1D70.s. */

s32 func_15095D34();

/* Transform populated signed-coordinate slots; leave all other outputs intact. */
void func_150948C0(PackedPointSource948C0 *source, f32 output[][3]) {
    s16 *slots[16];
    s32 index;
    s16 *point;
    f32 *destination;

    func_1509499C(source, slots);
    for (index = 0; index != 16; index++) {
        point = slots[index];
        if (point != NULL) {
            destination = (f32 *)(index * 12 + (u8 *)output);
            func_150A7960(D_800D2C20, point[0], point[1], point[2],
                           destination, destination + 1, destination + 2);
        }
    }
}

/* Build sixteen point slots from the packed inclusive range; clear unused slots. */
void func_1509499C(PackedPointSource948C0 *source, s16 **slots) {
    s16 *point = (s16 *)source->points;
    s16 first = source->slotRange & 0xF;
    s32 index = 0;
    /* Convert the high nibble from an inclusive slot to an exclusive bound. */
    s16 end = (u16)(source->slotRange >> 4) + 1;

    for (; index < first; index++) {
        slots[index] = NULL;
    }
    for (index = first; index < end; index++) {
        slots[index] = point;
        point += 8;
    }
    for (; index < 16; index++) {
        slots[index] = NULL;
    }
}

extern f32 D_8009DEA0;
typedef s16 TexturePairC1D70[2];

/* Rotate packed texture coordinates about the tile center in 5-bit fractional units. */
void func_15094AB8(Vtx *vertices, s16 *uv, s32 count, f32 angle, s32 width, s32 height) {
    f32 cosine;
    f32 centerS;
    f32 sine;
    f32 centerT;
    s32 i;
    s32 pad;
    f32 radians = angle * D_8009DEA0;

    sine = sinf(radians);
    cosine = cosf(radians);
    for (i = 0; i < count; i++) {
        centerS = (width / 2) * 32;
        centerT = (height / 2) * 32;
        vertices[i].v.tc[0] = (((TexturePairC1D70 *)uv)[i][0] - centerS) * cosine
                            - (((TexturePairC1D70 *)uv)[i][1] - centerT) * sine + centerS;
        vertices[i].v.tc[1] = (((TexturePairC1D70 *)uv)[i][0] - centerS) * sine
                            + (((TexturePairC1D70 *)uv)[i][1] - centerT) * cosine + centerT;
    }
}

/* Convert the view's live fixed matrix pair, then combine them in order. */
void func_15094EA0(s32 index) {
    f32 model[4][4];
    f32 projection[4][4];

    guMtxL2F(model, D_800DC2A0[D_800BE9C0] + index);
    guMtxL2F(projection, (Mtx *)((u8 *)(((ProjectedViewFrame95760 *)D_800BE628) + index) +
        D_800BE9C0 * 0x40 + 0x100));
    func_150A7A48(model, projection, D_800D2CA8[index]);
}

/* Keep the legacy word and byte cursor interfaces. Like gSPDisplayList, emit
 * the command in one macro expansion so IDO schedules both stores together. */
#define APPEND_VIEW_LIST(commands, list)                              \
    {                                                       \
        u32 *packet = (u32 *)commands;                      \
        commands += sizeof(Gfx) / sizeof(*commands);        \
        packet[0] = (u32)G_DL << 24;                        \
        packet[1] = (u32)(list);                            \
    }

u32 *func_15094F40(u32 *commands) {
    APPEND_VIEW_LIST(commands, D_800873D0);
    D_800D2CA0 = 0;
    return commands;
}

s32 func_15094F70(s32 arg0, structC1D70Source *arg1, s32 arg2, u8 *arg3,
                  s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    func_15095060(arg1, arg2, arg3);
    return (s32)func_150950D4((Gfx *)arg0, &D_800D2C90, arg4, arg5, 0, arg6, arg7,
                         0x100, 0x100, arg8);
}

s32 func_15094FE8(s32 arg0, structC1D70Source *arg1, s32 arg2, u8 *arg3,
                  s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10) {
    func_15095060(arg1, arg2, arg3);
    return (s32)func_150950D4((Gfx *)arg0, &D_800D2C90, arg4, arg5, 0, arg6, arg7,
                         arg8, arg9, arg10);
}

void func_15095060(structC1D70Source *source, s32 frame, u8 *owner) {
    structC1D70Descriptor *descriptor;
    u32 value;

    descriptor = &D_800D2C90;
    if (owner != NULL) {
        *(structC1D70Descriptor **) (owner + 0x10) = descriptor;
    }

    value = source->unk0;
    if (value < 0x10000000) {
        D_800D2C90.image = value;
    } else {
        D_800D2C90.image = ((u32 *) value)[frame >> 8];
    }

    D_800D2C90.width = source->unk6;
    D_800D2C90.height = source->unk8;
    D_800D2C90.format = source->unkA;
    D_800D2C90.size = source->unkB;
    D_800D2C90.frames = source->unk4;
}

extern u8 D_8009DEB0[], D_8009DEB4[], D_8009DEB8[], D_8009DEBC[];
extern s32 D_800D2C9C;
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Load a texture frame into TMEM and configure its render tile. */
Gfx *func_150950D4(Gfx *out, structC1D70Descriptor *texture, s32 tmem, s32 tile,
                  s32 frame, s32 fractionS, s32 wrap, s32 originS, s32 originT, s32 bank) {
    s32 width;
    s32 count;
    s32 maskS, maskT, limit;
    s32 format;

    if (texture->frames == 0) {
        frame = 0;
    }

    count = D_8009DEB0[texture->size] + (texture->width * texture->height);
    if (texture->format == 5) {
        count += (texture->width * texture->height) / 4;
    }
    count >>= D_8009DEB4[texture->size];
    D_800D2CA0 = texture->image;
    if ((u32)D_800D2CA0 < 0x10000000) {
        D_800D2CA0 = func_1510D0EC(D_800D2CA0, NULL, bank, 0);
    }
    if ((u32)D_800D2CA0 != 0x80000000) {
        D_800D2CA0 += (count + count) * frame;
    }
    width = texture->size == 0 ? texture->width >> 1 : texture->width;
    for (maskS = 1, limit = 2; limit < texture->width; maskS++, limit <<= 1) {}
    for (maskT = 1, limit = 2; limit < texture->height; maskT++, limit <<= 1) {}
    format = texture->format != 5 ? texture->format : G_IM_FMT_RGBA;
    gDPPipeSync(out++);
    gDPSetTextureImage(out++, format, D_8009DEBC[texture->size], 1, D_800D2CA0);
    gDPSetTile(out++, format, D_8009DEBC[texture->size], 0, tmem, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(out++, G_TX_LOADTILE, 0, 0, count - 1, 0);
    gDPSetTile(out++, format, texture->size, (D_8009DEB8[texture->size] * width + 7) >> 3,
               tmem, tile, 0, wrap, maskT, 0, wrap, maskS, 0);
    gDPSetTileSize(out++, tile, (originS << 2) + fractionS, originT << 2,
                   ((texture->width + originS - 1) << 2) + fractionS, (texture->height + originT - 1) << 2);

    /* Format 5 stores a second intensity plane. Its upper T is already in tile units. */
    if (texture->format == 5) {
        gDPSetTile(out++, G_IM_FMT_I, G_IM_SIZ_4b, (D_8009DEB8[0] * (width >> 1) + 7) >> 3,
                   tmem + (width * texture->height) / 4, tile + 1, 0, wrap, maskT, 0, wrap, maskS, 0);
        gDPSetTileSize(out++, tile + 1, (originS << 2) + fractionS, originT,
                       ((texture->width + originS - 1) << 2) + fractionS, (texture->height + originT - 1) << 2);
    }

    /* Indexed textures carry the palette immediately after the image. */
    if (texture->format == G_IM_FMT_CI) {
        s32 bits, entries;
        if (texture->size == 0) {
            bits = 4;
            entries = 15;
        } else {
            bits = 8;
            entries = 255;
        }
        gDPSetTextureImage(out++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                           (texture->width * texture->height * bits) / 8 + D_800D2CA0);
        gDPLoadSync(out++);
        gDPLoadTLUTCmd(out++, 6, entries);
        D_800D2C9C = G_TT_RGBA16;
    } else {
        D_800D2C9C = G_TT_NONE;
    }
    return out;
}

/* Clip transformed coordinates, then map both outputs before either store. */
s32 func_1509563C(f32 x, f32 y, f32 z, f32 *screenX, f32 *screenY,
                   f32 *depth, f32 *divisor, f32 maximum) {
    f32 transformedW;
    f32 inverse;
    f32 valueX;
    f32 valueY;
    ProjectedViewFrame95760 *view;

    func_150A7A00(D_800D2CA8[D_80082FA4], x, y, z, screenX, screenY, depth, divisor);
    transformedW = *divisor;
    if (maximum <= transformedW || transformedW <= D_800D9B20) {
        return 0;
    }
    inverse = 1.0f / transformedW;
    view = (ProjectedViewFrame95760 *)D_800BE628 + D_80082FA4;
    valueX = *screenX;
    valueY = *screenY;
    valueX = (view->scaleX + 5.0f) * valueX * inverse;
    valueY = (view->scaleY + 5.0f) * valueY * inverse;
    valueX += view->translateX;
    valueY = view->translateY - valueY;
    *screenX = valueX;
    *screenY = valueY;
    return 1;
}

/* Project a signed coordinate packet, set depth, then draw its screen-space form. */
Gfx *func_15095760(Gfx *output, s16 *packet) {
    f32 screenX;
    f32 screenY;
    f32 depth;
    f32 divisor;

    if (func_1509563C(packet[0], packet[1], packet[2],
                      &screenX, &screenY, &depth, &divisor, 4000.0f) == 0) {
        return output;
    }
    gDPPipeSync(output++);
    gDPSetPrimDepth(output++, (s32)(((depth / divisor) * ((ProjectedViewFrame95760 *)D_800BE628)[D_80082FA4].viewports[D_800BE9C0].vp.vscale[2] + ((ProjectedViewFrame95760 *)D_800BE628)[D_80082FA4].viewports[D_800BE9C0].vp.vtrans[2]) * 32.0f), 0);
    return (Gfx *)func_15095A90((s32)output, (s32)packet, screenX, screenY, divisor, 1, 0, 0, 0);
}

/* Project the packet, update visibility, then emit unsigned primitive depth. */
Gfx *func_150958B0(Gfx *output, s16 *packet, s32 *visible) {
    f32 screenX;
    f32 screenY;
    f32 depth;
    f32 divisor;
    f32 scale;
    Gfx *command;

    if (func_1509563C(packet[0], packet[1], packet[2],
                      &screenX, &screenY, &depth, &divisor, 4000.0f) == 0) {
        *visible = 0;
        return output;
    }
    func_15095B08((s32)packet, screenX, screenY, divisor, 1, visible);
    if (*visible != 0) {
        scale = D_8009DEC0;
        command = output++;
        command->words.w0 = 0xE7000000;
        command->words.w1 = 0;
        command = output++;
        command->words.w0 = 0xEE000000;
        command->words.w1 = (u32)((depth / divisor) * scale + scale) << 16;
    }
    return output;
}

Gfx *func_15095A48(Gfx *output, ProjectedPacket95B08 *packet, f32 x, f32 y) {
    return (Gfx *)(u32)func_15095A90((s32)output, (s32)packet, x, y, 4096.0f, 0, 0, 0, 0);
}

s32 func_15095A90(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    s32 active;

    func_15095B08(arg1, arg2, arg3, arg4, arg5, &active);
    if (active != 0) {
        arg0 = func_15095D34((Gfx *)arg0, (ProjectedPacket95B08 *)arg1, arg6, arg7, arg8);
    }
    return arg0;
}

/* Scale the packet rectangle, test viewport overlap, and publish draw inputs. */
void func_15095B08(s32 packetAddress, f32 x, f32 y, f32 divisor, s32 projected, s32 *visible) {
    ProjectedPacket95B08 *packet = (ProjectedPacket95B08 *)packetAddress;
    ProjectedViewFrame95760 *view;
    structC1D70Descriptor *descriptor;
    s32 extentX;
    s32 extentY;
    f32 scaleX;
    f32 scaleY;
    f32 inverse;
    f32 width;
    f32 height;

    *visible = 0;
    extentX = packet->extentX;
    if (extentX != 0) {
        extentY = packet->extentY;
        if (extentY != 0) {
            scaleX = D_800380A0;
            scaleY = D_800380A4;
            scaleX = (f32)extentX * scaleX;
            scaleY = (f32)extentY * scaleY;
            if (projected != 0) {
                view = (ProjectedViewFrame95760 *)D_800BE628 + D_80082FA4;
                scaleX *= view->projectedScaleX;
                scaleY *= view->projectedScaleY;
            } else {
                view = (ProjectedViewFrame95760 *)D_800BE628 + D_80082FA4;
                scaleX *= view->flatScaleX;
                scaleY *= view->flatScaleY;
            }
            descriptor = packet->descriptor;
            inverse = 1.0f / divisor;
            width = (f32)(u32)descriptor->width * scaleX * inverse;
            height = (f32)(u32)descriptor->height * scaleY * inverse;
            x -= width * 0.5f;
            y -= height * 0.5f;
            if (view->clipLeft <= x + width && x < view->clipRight &&
                view->clipTop <= y + height && y < view->clipBottom) {
                *visible = 1;
            }
            D_800D2C70 = scaleX;
            D_800D2C74 = scaleY;
            D_800D2C78 = x;
            D_800D2C7C = y;
            D_800D2C80 = divisor;
            D_800D2C84 = width;
            D_800D2C88 = height;
        }
    }
}

s32 func_15095D0C(s32 arg0, s32 arg1) {
    func_15095D34((Gfx *)arg0, (ProjectedPacket95B08 *)arg1, 0, 0, 0);
}

/* Emit a scissored textured rectangle, then advance the packet animation byte. */
s32 func_15095D34(Gfx *output, ProjectedPacket95B08 *packet, s32 sOffset, s32 insetTOffset, s32 widthAdjust) {
    f32 width = D_800D2C70;
    f32 height = D_800D2C74;
    f32 left = D_800D2C78;
    f32 top = D_800D2C7C;
    f32 divisor = D_800D2C80;
    s32 integerScaleX = (s32)width;
    s32 integerScaleY = (s32)height;
    s32 numerator;
    s32 originalStepS;
    s32 stepS;
    s32 stepT;
    s32 integerX;
    s32 integerY;
    s32 textureS;
    s32 textureT;
    s32 fractionalT;
    s32 animationDelta;
    s32 flipFlags;

    if (insetTOffset != 0) {
        D_800D2C84 -= (width + width) / D_800D2C80;
        D_800D2C88 -= (height + height) / D_800D2C80;
        left += width / D_800D2C80;
        top += height / D_800D2C80;
    }
    width = D_800D2C84;
    height = D_800D2C88;
    numerator = (s32)((u32)(s32)divisor << 10);
    if (width < 2.0f) {
        width = 2.0f;
    }
    originalStepS = numerator / integerScaleX;
    stepS = originalStepS;
    stepT = numerator / integerScaleY;
    integerX = (s32)left;
    if (D_800D2DAB == 0) {
        gDPSetPrimColor(output++, 1, 0, D_800D2DA8, D_800D2DA9, D_800D2DAA, packet->alpha);
    }
    integerY = (s32)top;
    textureS = (s32)((u32)(s32)(((32.0f - (left - (f32)integerX) * 32) * divisor) /
        (f32)integerScaleX) + (u32)sOffset + 0x2000u);
    fractionalT = (s32)(((32.0f - (top - (f32)integerY) * 32) * divisor) / (f32)integerScaleY);
    textureT = (s32)((u32)fractionalT + (u32)insetTOffset + 0x2000u);
    if (packet->flipFlags != 0) {
        flipFlags = packet->flipFlags;
        if (flipFlags & 1) {
            textureS = (packet->descriptor->width + 255) << 5;
            stepS = (u16)(0u - (u32)originalStepS);
        }
        if (flipFlags & 2) {
            textureT = (s32)((u32)((packet->descriptor->height + 255) << 5) - (u32)fractionalT);
            stepT = (u16)(0u - (u32)stepT);
        }
    }
    gSPScisTextureRectangle(output++, (s32)((u32)integerX << 2), (s32)((u32)integerY << 2),
        (s32)((u32)((s32)((f32)widthAdjust + width - 1.0f) + integerX) << 2),
        (s32)((u32)((s32)(height - 1.0f) + integerY) << 2), 0, textureS, textureT, stepS, stepT);

    if (packet->descriptor->frames != 0) {
        animationDelta = packet->animationStep * D_800BE9A0;
        if (packet->descriptor->frames & 0x80) {
            if (packet->animationFrame & 0x80) {
                packet->animationFrame -= animationDelta;
                if (!(packet->animationFrame & 0x80)) {
                    packet->animationFrame = (packet->animationFrame + animationDelta) & 0x7F;
                }
            } else {
                packet->animationFrame += animationDelta;
                if (packet->animationFrame >= ((packet->descriptor->frames & 0x7F) << 3)) {
                    packet->animationFrame = (packet->animationFrame - animationDelta) | 0x80;
                }
            }
        } else {
            packet->animationFrame += animationDelta;
            if (packet->animationFrame >= (packet->descriptor->frames << 3)) {
                packet->animationFrame -= packet->descriptor->frames << 3;
            }
        }
    }
    return (s32)output;
}

/* Draw a tiled sprite from its center, clipping each scaled tile to the screen. */
Gfx *func_1509629C(Gfx *output, structC1D70Source *texture,
                   f32 scaleX, f32 scaleY,
                   f32 screenX, f32 screenY,
                   s32 sourceWidth, s32 sourceHeight, s32 flags,
                   s32 textureOffsetX, s32 textureOffsetY, s32 frame) {
    s32 width, height, fullWidth, firstHeight, fullHeight;
    s32 x0, y0, dx, dy, col, row, s, t;
    s32 stepX, stepY, columns, rows;
    f32 x, y;
    s32 startS, startT;
    f32 rowHeight, nextY, nextX;
    f32 pixels = 32.0f, unit = 4096, twice = 8192.0f;
    structC1D70Source tile;

    /* Bit 0 excludes a one-texel border on both sides of each tile. */
    width = texture->unk6;
    height = texture->unk8;
    if (flags & 1) {
        width -= 2;
        height -= 2;
    }

    fullWidth = width;
    fullHeight = height;

    /* Bits 1 and 2 reverse the S and T texture steps independently. */
    if (flags & 2) {
        stepX = (s32)(-4194304.0f / scaleX) & 0xffff;
        startS = (texture->unk6 + 255) << 5;
    } else {
        stepX = (s32)(4194304.0f / scaleX);
        startS = 8192;
    }
    if (flags & 4) {
        stepY = (s32)(-4194304.0f / scaleY) & 0xffff;
        startT = (texture->unk8 + 255) << 5;
    } else {
        stepY = 4194304.0f / scaleY;
        startT = 8192;
    }

    columns = (sourceWidth + width - 1) / width;
    rows = (sourceHeight + height - 1) / height;
    screenX -= sourceWidth * scaleX / twice;
    screenY -= sourceHeight * scaleY / twice;
    tile.unk0 = texture->unk0 + frame * columns * rows;
    tile.unk4 = 1;
    tile.unk6 = texture->unk6;
    tile.unkA = texture->unkA;
    tile.unkB = texture->unkB;

    /* Every column starts with the remainder row. Only the last column narrows. */
    firstHeight = sourceHeight - (rows - 1) * height;

    x = screenX;
    for (col = 0; col < columns;) {
        rowHeight = firstHeight * scaleY / unit;
        tile.unk8 = firstHeight;
        y = screenY;
        if (++col == columns) {
            width = sourceWidth - (col - 1) * fullWidth;
            tile.unk6 = width;
            if (flags & 1) tile.unk6 += 2;
        }
        nextX = x + width * scaleX / unit;
        s = startS;
        if (flags & 1) s += (s32)(32.0f - (x - (s32)x) * pixels * (4096.0f / scaleX));
        s += textureOffsetX;
        if (flags & 1) tile.unk8 = firstHeight + 2;
        for (row = 0; row < rows; row++) {
            nextY = y + rowHeight;
            t = startT;
            if (flags & 1) t += (s32)(32.0f - (y - (s32)y) * pixels * (4096.0f / scaleY));
            x0 = x;
            y0 = y;
            dx = (s32)nextX - (s32)x;
            dy = (s32)nextY - (s32)y;
            output = (Gfx *)func_15094F70((s32)output, &tile, 0, NULL, 0, 0, 0, 2, 3);
            tile.unk0++;
            gSPScisTextureRectangle(output++, x0 * 4, y0 * 4,
                (x0 + dx + textureOffsetY) * 4, (y0 + dy) * 4, 0, s, t, stepX, stepY);
            if (!row) {
                tile.unk8 = texture->unk8;
                rowHeight = fullHeight * scaleY / unit;
            }
            y = nextY;
        }
        x = nextX;
    }
    return output;
}

u8 *func_15096934(u8 *commands) {
    extern u32 D_80087408;
    extern u8 D_800D2DAB;
    APPEND_VIEW_LIST(commands, &D_80087408);
    D_800D2DAB = 0;
    return commands;
}

#undef APPEND_VIEW_LIST
