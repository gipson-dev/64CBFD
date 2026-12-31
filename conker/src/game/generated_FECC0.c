#include <ultra64.h>

typedef struct {
    u8 pad[0xB8];
    u16 norm;
    u16 reserved;
    f32 matrix[4][4];
    u8 tail[0x84];
} View150D1810;

typedef struct {
    void *image;
    s16 count, width;
    u8 x, y, flags;
} Texture150D1810;

extern s32 D_800BE9F0, D_80082FA4;
extern u8 D_800BE9C0;
extern void *D_800DBE80;
extern View150D1810 *D_800BE628;
extern Mtx *D_800DBEB0, D_80089470;
extern Vtx *D_800DBE88[][2];
s32 func_1501A490(Gfx *, s16, s32, s32, s32, s32);
Gfx *func_1501A680(Gfx *);
Gfx *func_150950D4(Gfx *, Texture150D1810 *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_151102CC(f32 [4][4], f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);

/* Draw the scrolling quad with the current view and frame buffer.
 * The two pairs of vertices share their vertical texture coordinates. */
Gfx *func_150D1810(Gfx *dl, f32 unused1, f32 unused2, f32 unused3, f32 scroll, f32 unused5, f32 angle, s32 unused7) {
    f32 rotation[4][4], combined[4][4];
    s32 top, bottom;
    Vtx *v;
    s32 offset;
    Texture150D1810 texture;

    if (D_800BE9F0 == 0x33 || D_800BE9F0 == 0x32 || D_800BE9F0 == 0x3F) {
        top = -98;
        bottom = 39;
    } else {
        top = -19;
        bottom = 101;
    }
    texture.image = D_800DBE80;
    texture.count = 4;
    texture.width = 256;
    texture.x = 0;
    texture.y = 3;
    texture.flags = 0;

    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(dl++);
    gDPSetOtherMode(dl++, 0x82C0F, 0xF0A4004);
    gDPSetCombine(dl++, 0xFFFFFF, 0xFFFCF279);
    dl = (Gfx *)func_1501A490(dl, (s16)D_80082FA4, 0, 0, 0, 0);
    dl = func_1501A680(dl);
    dl = func_150950D4(dl, &texture, 0, 0, 0, 0, 2, 256, 256, 3);

    func_151102CC(rotation, 0.0f, 0.0f, angle);
    func_150A7A48(rotation, D_800BE628[D_80082FA4].matrix, combined);
    /* Convert the scroll to a signed texture offset once for all four vertices. */
    offset = scroll * 81.0f;
    guMtxF2L(combined, &D_800DBEB0[D_80082FA4 * 2 + D_800BE9C0]);
    gSPMatrix(dl++, &D_800DBEB0[D_80082FA4 * 2 + D_800BE9C0], G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(dl++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(dl++, D_800BE628[D_80082FA4].norm);

    v = D_800DBE88[D_80082FA4][D_800BE9C0];
    v[0].v.tc[1] = v[1].v.tc[1] = ((top + 256) << 5) + offset;
    v[2].v.tc[1] = v[3].v.tc[1] = ((bottom + 511) << 5) + offset;
    gSPVertex(dl++, v, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    return dl;
}
