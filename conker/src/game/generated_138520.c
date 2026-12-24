#include <ultra64.h>

extern u8 *D_800BE628;
extern s32 D_80082FA0;

extern s16 D_800DD2F2, D_800DD2F4;
extern f32 D_800D3670, D_800A2C20;
extern Mtx D_800D9B28;
void func_151EF954(Mtx *matrix, f32 left, f32 right, f32 bottom, f32 top,
                  f32 nearPlane, f32 farPlane, f32 scale);

typedef struct {
    u8 padding0[0xC];
    f32 extentX, extentY, axisScaleX, axisScaleY, projectionX, projectionY;
    u8 padding24[0x48];
    f32 baseFovX, baseFovY, fovX, fovY, projectionScaleX, projectionScaleY;
    f32 matrixScale;
    u8 padding88[0xF8];
} ViewProjection138520;
#define PROJECTION_VIEWS_138520 ((ViewProjection138520 *)D_800BE628)
extern f32 D_800A2C24, D_800A2C28;
extern f32 D_800C3648, D_800C364C, D_800C3650, D_800D9B1C, D_800D9B20;
f32 sinf(f32);
f32 cosf(f32);
void func_1510B5F8(s32 index, u16 *normalization, f32 fovY, f32 fovX,
                  f32 nearPlane, f32 farPlane, f32 scale);
extern u8 D_80089470[];
extern u8 D_800BE9C0;
extern u8 *D_800DC2A0[];
extern f32 D_800D35E0;
extern f32 D_800D35E4;
extern f32 D_800D9AC0[][3];
extern u8 D_800D9AF0;
extern f32 D_800D9AF8[][2];
extern u8 D_800D9B18;
extern u8 *D_800DBFF0;
extern u8 D_800C35EA, D_800C3662, D_800BEBA0, D_800BEAAA, D_800DBE62;
extern u16 D_800D18A0;
extern s32 D_800BE9F0, D_800DCD7C;
extern u8 D_800D9B90[], D_800D9BD0[], D_800D9C10[];
extern f32 D_800D9D10[][4][4];
void func_150A7A48(f32 left[4][4], f32 right[4][4], f32 product[4][4]);
void func_1501B22C(s32 index);
extern s32 D_800D9E10[];
extern u8 D_800D9E20, D_800D9E21, D_800D9E28[];
extern Gfx *D_800B0E00, *D_800B0E04, *D_800B0E08;

extern void func_1510CB10(s32);
extern Gfx *func_1510CDB8(Gfx *, s32, s32, s32);
extern Gfx *func_151733D8(Gfx *, s32);
extern Gfx *func_150C8600(Gfx *);
extern Gfx *func_15100464(Gfx *);
extern Gfx *func_150DFBD0(Gfx *);
extern Gfx *func_150CF5E8(Gfx *);
extern Gfx *func_150D765C(Gfx *);
extern void func_1510F800(s32);
extern Gfx *func_1515D914(Gfx *, s32, s32, s32, s32, s32, u8 *, s32,
                         u8 *, u8 *, s32, u8 *, s32, u8 **);
extern Gfx *func_150A50C0(Gfx *, Gfx *, u8 *, s32, s32, u32);
extern Gfx *func_150A5378(Gfx *, Gfx *, u8 *, s32, s32, u32);
extern Gfx *func_1512E5F0(Gfx *, u8 *);
extern Gfx *func_1515E544(Gfx *, s32, u8, u8, u8 *);
extern Gfx *func_151742EC(Gfx *, s16);

/* Non-matching placeholders for the text-only asm slice asm/138520.s. */

/* Initialize clip defaults and build the shared orthographic projection. */
void func_1510B070(s32 unused) {
    D_800D9B20 = D_800DD2F2;
    D_800D9B1C = D_800DD2F4;
    D_800D3670 = 100.0f - D_800D9B1C;
    func_151EF954(&D_800D9B28,
        -PROJECTION_VIEWS_138520[0].extentX, PROJECTION_VIEWS_138520[0].extentX,
        -PROJECTION_VIEWS_138520[0].extentY, PROJECTION_VIEWS_138520[0].extentY,
        1.0f, D_800A2C20, 1.0f);
}

/* Update effective FOVs, projection scales and the selected view's matrix. */
void func_1510B128(s32 index, f32 offsetX, f32 offsetY, f32 scale, f32 nearFallback) {
    f32 farOverride;
    f32 nearOverride;
    f32 halfAngle, cosineX, cosineY, focalExtent, nearPlane, farPlane;

    PROJECTION_VIEWS_138520[index].fovX =
        PROJECTION_VIEWS_138520[index].baseFovX + offsetX + D_800C3648;
    PROJECTION_VIEWS_138520[index].fovY =
        PROJECTION_VIEWS_138520[index].baseFovY + offsetY + D_800C3648;
    halfAngle = PROJECTION_VIEWS_138520[index].fovX * D_800A2C24;
    cosineX = cosf(halfAngle);
    cosineY = cosineX;
    focalExtent = sinf(halfAngle);
    focalExtent = cosineY * PROJECTION_VIEWS_138520[index].extentX / focalExtent;
    PROJECTION_VIEWS_138520[index].projectionX = (PROJECTION_VIEWS_138520[index].axisScaleX * focalExtent) * PROJECTION_VIEWS_138520[index].projectionScaleX * scale;
    halfAngle = PROJECTION_VIEWS_138520[index].fovY * D_800A2C28;
    cosineY = cosf(halfAngle);
    focalExtent = sinf(halfAngle);
    focalExtent = cosineY * PROJECTION_VIEWS_138520[index].extentY / focalExtent;
    PROJECTION_VIEWS_138520[index].projectionY = (PROJECTION_VIEWS_138520[index].axisScaleY * focalExtent) * PROJECTION_VIEWS_138520[index].projectionScaleY * scale;
    nearOverride = D_800C364C;
    if (nearOverride != 0.0f) { nearPlane = nearOverride; }
    else if (nearFallback != 0.0f) { nearPlane = nearFallback; }
    else { nearPlane = D_800D9B20; }
    farOverride = D_800C3650;
    farPlane = farOverride != 0.0f ? farOverride : D_800D9B1C;
    func_1510B5F8(index, (u16 *)(D_800BE628 + index * 0x180 + 0xB8),
        PROJECTION_VIEWS_138520[index].fovY, PROJECTION_VIEWS_138520[index].fovX,
        nearPlane, farPlane, scale);
}

/* Forward FOV offsets and remember the requested view settings. */
void func_1510B32C(s32 index, f32 offsetX, f32 offsetY, f32 scale) {
    func_1510B128(index, offsetX, offsetY, scale, 0.0f);
    D_800D9AC0[index][0] = scale;
    D_800D9AC0[index][1] = offsetX;
    D_800D9AC0[index][2] = offsetY;
    D_800D9AF0 = 1;
}

/* Apply pending view settings and mark each submitted row consumed. */
void func_1510B3B0(void) {
    f32 *pending;
    s32 index;

    index = 0;
    if (D_80082FA0 >= 0) {
        pending = D_800D9AC0[0];
        do {
            if (pending[0] != -1.0f) {
                func_1510B128(index, pending[1], pending[2], pending[0], 0.0f);
                pending[0] = -1.0f;
            }
            pending += 3;
        } while (++index <= D_80082FA0);
    }
    D_800D9AF0 = 0;
}

/* Rebuild one view with defaulted clip planes and remember the request. */
void func_1510B458(s32 index, f32 nearPlane, f32 farPlane) {
    if (nearPlane == 0.0f) {
        nearPlane = D_800D9B20;
    }
    if (farPlane == 0.0f) {
        farPlane = D_800D9B1C;
    }
    func_1510B5F8(index, (u16 *)(D_800BE628 + index * 0x180 + 0xB8),
        PROJECTION_VIEWS_138520[index].fovY, PROJECTION_VIEWS_138520[index].fovX,
        nearPlane, farPlane, PROJECTION_VIEWS_138520[index].matrixScale);
    D_800D9AF8[index][0] = nearPlane;
    D_800D9AF8[index][1] = farPlane;
    D_800D9B18 = 1;
}

/* Consume pending clip planes using each view's current projection. */
void func_1510B51C(void) {
    f32 *pending = D_800D9AF8[0];
    f32 farPlane;
    s32 index;

    for (index = 0; index <= D_80082FA0; index++, pending += 2) {
        if (pending[0] != -1.0f) {
            farPlane = pending[1];
            func_1510B5F8(index, (u16 *)(D_800BE628 + index * 0x180 + 0xB8),
                PROJECTION_VIEWS_138520[index].fovY, PROJECTION_VIEWS_138520[index].fovX,
                pending[0], farPlane, PROJECTION_VIEWS_138520[index].matrixScale);
            pending[0] = -1.0f;
        }
    }
    D_800D9B18 = 0;
}

typedef u8 TableBytes138520[];

/* Rebuild the float projection and convert it into the live matrix page. */
void func_1510B5F8(s32 index, u16 *normalization, f32 fovY, f32 fovX,
                  f32 nearPlane, f32 farPlane, f32 scale) {

    guPerspectiveF((f32 (*)[4])(&(*(TableBytes138520 *)D_800BE628)[index * 0x180] + 0xBC), normalization,
        fovY, fovX, nearPlane, farPlane, scale);
    guMtxF2L((f32 (*)[4])(&(*(TableBytes138520 *)D_800BE628)[index * 0x180] + 0xBC),
        (Mtx *)(&(*(TableBytes138520 *)D_800BE628)[index * 0x180] + D_800BE9C0 * 0x40 + 0x100));
}

/* Combine each view's live fixed matrix pair and refresh its side planes. */
void func_1510B690(void) {
    f32 (*products)[4][4] = D_800D9D10;
    f32 projection[4][4];
    s16 index;

    for (index = 0; index <= D_80082FA0; index++) {
        guMtxL2F(projection, (Mtx *)(D_800BE628 + (index * 4 - index) * 0x80 +
            D_800BE9C0 * 0x40 + 0x100));
        guMtxL2F((f32 (*)[4])(D_800D9C10 + index * 0x40),
            ((Mtx *)D_800DC2A0[D_800BE9C0]) + index);
        func_150A7A48((f32 (*)[4])(D_800D9C10 + index * 0x40),
            projection, products[index]);
        func_1501B22C(index);
    }
}

Gfx *func_1510B7B4(Gfx *arg0, s32 arg1) {
    gDPPipeSync(arg0++);
    gDPSetBlendColor(arg0++, 0, 0, 0, 1);
    gSPMatrix(arg0++, D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(arg0++, *(u16 *)(((u8 (*)[0x180])D_800BE628)[arg1] + 0xB8));
    gSPClipRatio(arg0++, FRUSTRATIO_3);
    gSPClearGeometryMode(arg0++, G_LOD);
    gSPMatrix(arg0++, (u32) D_800BE628 + (((u32)arg1 * 3U) << 7) + D_800BE9C0 * 0x40 + 0x100,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(arg0++, D_800DC2A0[D_800BE9C0] + arg1 * 0x40,
              G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
    gDPSetOtherMode(arg0++, 0x082C3F, 0x552230);
    return arg0;
}

void func_1510B958(s32 arg0) {
    u8 *record = D_800BE628 + arg0 * 0x180;

    D_800D35E0 = *(f32 *) (record + 0x64) +
                 ((*(f32 *) (record + 0x74) /
                   *(f32 *) (record + 0x6C)) - 1.0f) * -1.0f;
    D_800D35E4 = *(f32 *) (record + 0x68) +
                 ((*(f32 *) (record + 0x78) /
                   *(f32 *) (record + 0x70)) - 1.0f) * -1.0f;
}

/* IDO emits sllv, whose count is the low five bits of the slot. */
#if defined(__sgi)
#define VIEW_SLOT_BIT_1510B9D0(slot) (1U << (slot))
#else
#define VIEW_SLOT_BIT_1510B9D0(slot) (1U << ((u32)(slot) & 31))
#endif

/* The selector depends on the caller's 0x98-byte frame for its initial distance. */
Gfx *func_1510B9D0(Gfx *arg0, s16 arg1) {
    typedef struct {
        u8 pad00[0x2F8];
        f32 x, y, z;
        u8 pad304[0x69C];
    } ViewActor;

    /* Capture the actor now for the later effect, even if a callback changes the base. */
    u8 *actor = D_800DBFF0 + arg1 * 0x9A0;
    s32 suppressed = 0;

    D_800BEBA0 = 1;
    if (D_800C35EA == 1 && D_800C3662) {
        suppressed = 1;
    }
    if (D_800D18A0 & VIEW_SLOT_BIT_1510B9D0(arg1)) {
        suppressed = 1;
    }
    arg0 = func_1510B7B4(arg0, arg1);
    gSPLookAtX(arg0++, D_800D9B90 + D_800BE9C0 * 0x20);
    gSPLight(arg0++, D_800D9B90 + D_800BE9C0 * 0x20 + 0x10, 1);
    func_1510CB10(arg1);
    arg0 = func_1510CDB8(arg0, 255, 255, arg1);
    arg0 = func_151733D8(arg0, 1);
    gSPMatrix(arg0++, D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (!suppressed) {
        switch (D_800BE9F0) {
            case 0x14:
                arg0 = func_150C8600(arg0);
                break;
            case 0x1A:
                arg0 = func_15100464(arg0);
                break;
            case 0x13:
                arg0 = func_150DFBD0(arg0);
                break;
            case 0x35:
                arg0 = func_150CF5E8(arg0);
                break;
            case 0x33:
                arg0 = func_150D765C(arg0);
                break;
        }
    }
    func_1510F800(0);
    if (D_800DCD7C == 0) {
        gDma2p(arg0++, G_MOVEMEM, D_800D9BD0 + arg1 * 0x10 + D_800BE9C0 * 8,
               48, G_MV_LIGHT, 96);
    }
    /* Read the current coordinates from the possibly updated actor table. */
    arg0 = func_1515D914(arg0, arg1, (s32)((ViewActor *)D_800DBFF0)[arg1].x,
                         (s32)((ViewActor *)D_800DBFF0)[arg1].y,
                         (s32)((ViewActor *)D_800DBFF0)[arg1].z, 0,
                         (u8 *)D_800D9E10[arg1], D_800D9E20,
                         D_800D9BD0 + arg1 * 0x10 + D_800BE9C0 * 8,
                         &D_800D9E21, 1, 0, 0x25, (u8 **)D_800D9E28);
    if (!suppressed) {
        if (D_800BE9F0 != 5) {
            if (D_800BEAAA != 0) {
                gDPPipeSync(arg0++);
                if (D_800DBE62 != 0) {
                    if (D_800BE9F0 != 0x14 && D_800BE9F0 != 0x33 && D_800BE9F0 != 0x32) {
                        arg0 = func_150A5378(D_800B0E00, arg0, D_800D9C10 + arg1 * 0x40,
                                            0, 0, VIEW_SLOT_BIT_1510B9D0(arg1));
                    } else {
                        gSPDisplayList(arg0++, D_800B0E00);
                    }
                    if (D_800B0E04 != 0) {
                        gDPPipeSync(arg0++);
                        arg0 = func_1510CDB8(arg0, 255, 255, arg1);
                        arg0 = func_151733D8(arg0, 1);
                        if (D_800BE9F0 == 0x35) {
                            arg0 = func_150CF5E8(arg0);
                        }
                        gSPDisplayList(arg0++, D_800B0E04);
                    }
                    D_800BEBA0 = 0;
                    if (actor[0x8B8] != 0 && (*(u32 *) (actor + 0x84) & 8)) {
                        arg0 = func_1512E5F0(arg0, actor);
                        gDPPipeSync(arg0++);
                    }
                } else {
                    gSPDisplayList(arg0++, D_800B0E00);
                }
            } else if (D_800BEAAA) {
                /* Retail tests the same captured byte again. This branch is unreachable. */
                arg0 = func_150A50C0(D_800B0E00, arg0, D_800D9C10 + arg1 * 0x40,
                                    0, 0, 0);
            } else {
                gSPDisplayList(arg0++, D_800B0E00);
            }
        }
        arg0 = func_1515E544(arg0, D_800D9E10[arg1], D_800D9E20, D_800D9E21,
                            D_800D9BD0 + arg1 * 0x10 + D_800BE9C0 * 8);
        if (D_800B0E08 != 0) {
            gDPPipeSync(arg0++);
            arg0 = func_1510CDB8(arg0, 255, 255, arg1);
            gSPDisplayList(arg0++, D_800B0E08);
        }
    }
    arg0 = func_151742EC(arg0, arg1);
    gDPPipeSync(arg0++);
    return arg0;
}

#undef VIEW_SLOT_BIT_1510B9D0

extern u32 D_800B0E58[];
u32 func_1510D0EC(s32, s32 *, s32, s32);
#define SCROLL_OPCODE(p) (*(s8 *)(p))
#define SCROLL_TRIANGLE(x) ((x) == 5 || (x) == 6 || ((x) >> 4) == 1)

/* Find the vertex span for one texture occurrence in a valid display list. */
s32 func_1510BF60(Gfx *dl, s32 id, Vtx **out, s32 skip) {
    s32 stage, extent;
    s32 max, depth;
    Vtx *base;
    s32 i, count, unused, indices[12];
    s32 trim;
    s32 seen;
    s32 min;
    s8 op;
    Vtx *last;
    func_1510D0EC(id, &extent, 3, 0);
    *out = NULL;
    stage = 0;
    max = 0;
    depth = 0;
    trim = 0;
    while (1) {
        op = SCROLL_OPCODE(dl);
        if (stage == 0) {
            if (op == -33)
                return 0;
            if (op == -3) {
                if (dl->words.w1 == D_800B0E58[id]) {
                    if (skip-- <= 0) {
                        stage++;
                        dl++;
                        continue;
                    }
                }
            }
        } else if (stage == 1) {
            seen = 0;
            while (!SCROLL_TRIANGLE(op)) {
                if (op == 1) {
                    seen = 1;
                    break;
                }
                dl++;
                op = SCROLL_OPCODE(dl);
            }
            stage++;
            /* A triangle before a load reuses vertices from the previous run. */
            if (!seen) {
                trim = 1;
                while (op != 1) {
                    if (op == -3)
                        depth--;
                    dl--;
                    op = SCROLL_OPCODE(dl);
                }
            }
            dl--;
            continue;
        } else if (stage == 2) {
            if (op == -33) {
                last = &base[max + 1];
                goto done;
            }
            if (op == -3) {
                depth++;
                if (depth > 0) {
                    last = &base[max + 1];
                    goto done;
                }
            } else if (op == 1) {
                base = (Vtx *)dl->words.w1;
                max = 0;
                if (!*out || base < *out)
                    *out = base;
            } else if (SCROLL_TRIANGLE(op)) {
                if (op == 5) {
                    count = 3;
                    indices[0] = (dl->words.w0 >> 16) & 255;
                    indices[1] = (dl->words.w0 >> 8) & 255;
                    indices[2] = (dl->words.w0 >> 0) & 255;
                    for (i = 0; i < count; i++)
                        indices[i] >>= 1;
                } else if (op == 6) {
                    count = 6;
                    indices[0] = (dl->words.w0 >> 16) & 255;
                    indices[1] = (dl->words.w0 >> 8) & 255;
                    indices[2] = (dl->words.w0 >> 0) & 255;
                    indices[3] = (dl->words.w1 >> 16) & 255;
                    indices[4] = (dl->words.w1 >> 8) & 255;
                    indices[5] = (dl->words.w1 >> 0) & 255;
                    for (i = 0; i < count; i++)
                        indices[i] >>= 1;
                } else {
                    count = 12;
                    indices[0] = (dl->words.w1 >> 25) & 31;
                    indices[1] = (dl->words.w1 >> 20) & 31;
                    indices[2] = (dl->words.w1 >> 15) & 31;
                    indices[3] = (dl->words.w1 >> 10) & 31;
                    indices[4] = (dl->words.w1 >> 5) & 31;
                    indices[5] = (dl->words.w1 >> 0) & 31;
                    indices[6] = (dl->words.w0 >> 10) & 31;
                    indices[7] = (dl->words.w0 >> 5) & 31;
                    indices[8] = (dl->words.w0 >> 0) & 31;
                    indices[9] = (dl->words.w0 >> 23) & 31;
                    indices[10] = (dl->words.w0 >> 18) & 31;
                    indices[11] = ((dl->words.w1 >> 30) & 3) + (((dl->words.w0 >> 15) & 7) << 2);
                }
                for (i = 0; i < count; i++)
                    if (indices[i] > max)
                        max = indices[i];
                /* Only the first triangle group sets the lower bound. */
                if (depth == 0 && trim) {
                    min = indices[0];
                    for (i = 1; i < count; i++)
                        if (indices[i] < min)
                            min = indices[i];
                    min = (u8)min;
                    *out += min;
                    trim = 0;
                }
            }
        }
        dl++;
        continue;
    }
done:
    return last - *out;
}
#undef SCROLL_OPCODE
#undef SCROLL_TRIANGLE

typedef struct {
    s16 s, t;
} BaseTexCoord1510C8A8;

typedef struct {
    BaseTexCoord1510C8A8 *first;
    BaseTexCoord1510C8A8 *second;
    u8 firstCount, secondCount;
    u8 firstStart, secondStart;
    u8 mode;
    u8 reserved0D;
    u16 phase, step, radius;
} VertexScroll1510C8A8;

extern VertexScroll1510C8A8 *D_800D9E60[];
extern u8 D_800D9E64;
extern Vtx *D_800B0E10[4];
extern s32 D_800BE9E4;

extern s32 D_800917B8;
extern Vtx *D_800B0E14;
extern s32 allocate_memory(s32, s32, s32, s32);

/* Preserve the base texture coordinates for the paired scroll update. */
VertexScroll1510C8A8 *func_1510C4AC(s32 id, s32 mode, s32 step, s32 radius) {
    Vtx *vertices;
    s32 count;
    s32 i;
    VertexScroll1510C8A8 *scroll;

    if (D_800D9E64 > 0) return NULL;
    scroll = (VertexScroll1510C8A8 *)allocate_memory(sizeof(*scroll), 1, 0, 0);
    if (!scroll) return NULL;
    /* Retail publishes the record before looking up either run. Absent runs
     * leave the corresponding count and start bytes untouched. */
    D_800D9E60[D_800D9E64++] = scroll;
    scroll->first = NULL;
    scroll->second = NULL;
    scroll->phase = 0;
    scroll->mode = mode;
    scroll->step = step;
    scroll->radius = radius;
    count = func_1510BF60(D_800B0E00, id, &vertices, 0);
    if (count) {
        scroll->firstCount = count;
        scroll->firstStart = vertices - D_800B0E10[0];
        scroll->first = (BaseTexCoord1510C8A8 *)allocate_memory(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            scroll->first[i].s = vertices[i].v.tc[0];
            scroll->first[i].t = vertices[i].v.tc[1];
        }
    }
    /* The second list uses the global selection independently of the input ID. */
    count = func_1510BF60(D_800B0E04, D_800917B8, &vertices, 0);
    if (count) {
        scroll->secondCount = count;
        scroll->secondStart = vertices - D_800B0E14;
        scroll->second = (BaseTexCoord1510C8A8 *)allocate_memory(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            scroll->second[i].s = vertices[i].v.tc[0];
            scroll->second[i].t = vertices[i].v.tc[1];
        }
    }
    return scroll;
}

/* Apply a circular texture offset to the saved coordinates of both vertex runs.
 * Only the primary run advances the phase and supplies the shared offsets. */
void func_1510C8A8(void) {
    s32 i;
    s32 j;
    VertexScroll1510C8A8 *scroll;
    Vtx *vertices;
    f32 angle;
    /* A secondary run without a primary inherits the preceding offsets.
     * On the first entry retail reads unwritten stack halfwords in this case. */
    s16 offsetS;
    s16 offsetT;
    f32 sine;
    f32 cosine;

    for (i = 0; i < D_800D9E64; i++) {
        scroll = D_800D9E60[i];
        if (scroll->mode == 0) {
            if (scroll->first != NULL) {
                scroll->phase += scroll->step * (u32) D_800BE9E4;
                vertices = D_800B0E10[0];
                vertices += scroll->firstStart;
                angle = scroll->phase * (6.283185307179586f / 65536.0f);
                sine = sinf(angle);
                cosine = cosf(angle);
                offsetS = (s16) (s32) (scroll->radius * sine);
                offsetT = (s16) (s32) (scroll->radius * cosine);
                for (j = 0; j < scroll->firstCount; j++) {
                    vertices[j].v.tc[0] = scroll->first[j].s + offsetS;
                    vertices[j].v.tc[1] = scroll->first[j].t + offsetT;
                }
            }
            if (scroll->second != NULL) {
                vertices = D_800B0E10[1];
                vertices += scroll->secondStart;
                for (j = 0; j < scroll->secondCount; j++) {
                    vertices[j].v.tc[0] = scroll->second[j].s + offsetS;
                    vertices[j].v.tc[1] = scroll->second[j].t + offsetT;
                }
            }
        }
    }
}
