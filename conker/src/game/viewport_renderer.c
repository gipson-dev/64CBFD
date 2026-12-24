#include <ultra64.h>

extern u8 D_80089470[];
extern u8 D_800BE9C0;
extern u8 *D_800DBFF0;
extern u8 D_800C35EA, D_800C3662, D_800BEBA0, D_800BEAAA, D_800DBE62;
extern u16 D_800D18A0;
extern s32 D_800BE9F0, D_800DCD7C;
extern u8 D_800D9B90[], D_800D9BD0[], D_800D9C10[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20, D_800D9E21, D_800D9E28[];
extern Gfx *D_800B0E00, *D_800B0E04, *D_800B0E08;

Gfx *func_1510B7B4(Gfx *, s32);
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
