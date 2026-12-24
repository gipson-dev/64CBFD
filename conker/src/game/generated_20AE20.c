#include <ultra64.h>

extern s8 D_80087260, D_8008FD8C, D_8008FD90, D_800BE3DF;
extern s8 D_80087270[];
extern u8 D_800BE618, D_800D23A8, D_800E0B94;
extern u8 D_800D2E40, D_800BE3E0, D_800E0B99, D_800E0BB1;
extern u16 D_8008FDBC;
extern s8 D_8008FD94;
extern u32 D_800E9D00;
void func_1501C730(s32, s32, s32, s32, s32);
void func_151E7EF8(void);

extern u8 D_800C35EA;
s32 func_151F2CDC(void);
void func_151F2D6C(s32, s32);
#include "structs.h"
extern s8 D_8008FD90;
extern s8 D_8008FD8C;
extern s8 D_800E0BEB;
extern s8 D_800E0C00[];
extern u8 D_800BE616;
extern s8 D_8008FE28;
extern u8 D_800E0B98;
extern u8 D_800E0B97;
extern s32 D_800E0A90;
extern s32 D_80000300;
extern s32 D_800E0AF0;
extern u8 D_800E0B96;
extern u8 D_8008FD74;
extern s8 D_8008FE30;
extern u8 D_8008FD80;
extern u8 D_8008FD84;
typedef union {
    struct127 *slots[4];
    struct {
        struct127 *unk0;
        struct127 *unk4;
        struct127 *unk8;
        struct127 *unkC;
    } named;
} Unk800E0BA0;
extern Unk800E0BA0 D_800E0BA0;
extern u8 D_80084060[];

typedef struct {
    f32 scale;
    s8 y_offset;
    u8 object_id;
    u8 setup_id;
    u8 pad7;
} Unk800AB57C;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 unk6;
    u8 pad7;
} Unk800AB940;

extern Unk800AB57C D_800AB57C[];
extern Unk800AB940 D_800AB940[];
extern u8 *D_800D20FC;
extern struct127 D_800CC2D0[];
extern u8 **D_800E0BD8;

/* Non-matching placeholders for the text-only asm slice asm/20AE20.s. */

void func_151E43DC(void);
void func_151E530C(void);
void func_151DE85C(void);
void func_1501D348(s32 scene, s32 sequence, s32 slot, s32 hook, s32 parameter);

extern s16 D_800E0B9A;
extern u8 D_800E0B94;

extern s8 D_8008FDC8;
extern s32 D_8008FDD8;
extern u8 D_800E0A8C;
extern u8 D_800E0B94;
extern s8 D_800E0BD3;
extern s32 D_800E0BD4;

extern u8 D_800D2E40;
extern u8 D_800D2E43;
extern u8 D_8008FDA4;
extern u8 D_800BEAC1;
extern s16 D_8008FDCC;
extern s16 D_800E0A80;
extern s32 D_800BE9E4;
extern s32 D_800E0A88;
extern s8 D_800E0BE9;
extern s8 *D_8008FDD4;
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s16 unk20;
    u8 pad22[8];
    u8 unk2A;
    u8 unk2B;
    u8 pad2C[0x12];
    u8 unk3E;
    u8 unk3F;
    u8 pad40;
    u8 unk41;
    u8 pad42;
    u8 unk43;
    u8 unk44;
} StatusReset20AE20;
extern s8 D_8008FE54[23];
s8 D_800E0BE0[28]; // Persisted settings span; reset initializes the first 23 bytes.
extern u8 D_800AB570[];
extern u8 D_800E0B95;

extern s8 D_800AB690[];
extern s8 *D_80082BBC;
void func_150076A0(void);

void func_151E557C(void);
void func_151E6BFC(void);
void func_151E55A8(void);
s32 func_1517EFDC(void);
s32 func_15082A44(u8 *, s32, s32, s32, s32);
void func_15083384(struct127 *, s32);
void func_1505E650(struct127 *, u16, f32, f32, f32, f32, s32);

void func_1500764C(void);

void func_151DD970(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        D_800E0BE0[i] = D_8008FE54[i];
    }
}

/* Signed per-setting bounds and reset defaults occupy separate retail tables. */
extern s8 D_8008FE6C[23];
extern s8 D_8008FE84[23];
s32 func_151DD9E4(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        if (D_800E0BE0[i] < D_8008FE6C[i] || D_800E0BE0[i] > D_8008FE84[i]) {
            D_800E0BE0[i] = D_8008FE54[i];
        }
    }
    return 23; /* Retail leaves the completed loop index in the return register. */
}

s32 func_151DDB94(s32 arg0) {
    return ~arg0;
}

void func_151DDBA0(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    D_800E0B94 = 3;
    D_8008FDA4 = 0;
    D_800BEAC1 = 0;
    func_151E557C();
    func_1000F1A8();
    func_1000E934();
    D_8008FD8C = 1;
    D_8008FD90 = 1;
}

extern s32 D_800BE9F0, D_80082FA0, D_800D2E48, D_800BE3E8, D_8008FD78, D_800BEA08;
extern u8 D_8008FDB8, D_800C35E8, D_800C3683, D_800BEAC3, D_800E0A98, D_8008FDCD;
extern u8 D_800BEAC0;
extern s8 D_8008FEEC, D_8008FE2C, D_8008FEF4, D_800E0A99, D_800E0BE3;
extern s8 D_8008FEF0, D_800E0A85, D_8008FD98, D_8008FD9C, D_8008FDA8;
extern u16 D_800BE930[], D_800D18A0;
extern OSContPad D_800BE918[];
extern OSIoMesg D_800388E0;
extern OSMesgQueue gMessageQueue[];
extern u8 D_800AB7D4[], D_800AB7DC[], D_800AB7E0[], D_800AB7E4[], D_800AB7F8[], D_800AB7FC[];
extern char D_800AB7E8[], D_800AB7EC[], D_800AB7F0[], D_800AB7F4[];
s32 func_1517EFDC(void);
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
void func_150432FC(s16, s16);
void func_15042E3C(char *, ...);
void func_151E2834(void);
void func_15007718(s32);
s32 func_150ADA20(void);
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Poll for a pause request, then handle the active player's pause menu. */
void func_151DDC20(void) {
    s16 pad96;
    u8 blocked;
    u8 resumeOnly;
    s32 i;
    s32 y;
    s32 count;
    s32 sound = 0;
    s32 pad80;
    s8 stickX, stickY;
    s32 seconds;
    s32 timerY;

    D_800E0B96 = 0;
    resumeOnly = D_8008FDB8;
    blocked = 0;
    if (D_800BE9F0 == 34) resumeOnly = 1;
    if (!(D_800C35EA == 1 && D_800BE9F0 == 24 && D_800C35E8 == 1)) {
        if (func_1517EFDC()) blocked = 1;
    }
    if (D_800C35EA == 1 && D_800C3683) blocked = 1;
    if (D_8008FEEC > 0) D_8008FEEC--;
    if (!D_800BEAC0 && !D_800BEAC1 && !blocked && !D_8008FEEC) {
        for (i = 0; i <= D_80082FA0 && !D_800BEAC1; i++) {
            if ((D_800BE930[i] & START_BUTTON) && !(D_800D18A0 & (1 << i))) {
                D_800BEAC1 = 1;
                D_800BEAC3 = 1;
                D_800E0A98 = i;
                D_8008FE2C = 0;
                /* Retail seeds the horizontal latch from the vertical axis. */
                D_8008FEF4 = D_800BE918[i].stick_y;
                D_8008FEEC = 10;
            }
        }
    }
    if (!D_800BEAC0 && D_800D2E48 != 199) {
        D_800E0A99 += D_800BE9E4;
        if (D_800E0A99 >= 60) {
            D_800E0A99 -= 60;
            D_800BE3E8++;
        }
    }
    if (D_800BE616 && !D_800BEAC1 && D_800E0BE3 >= 3) {
        timerY = 198;
        if (D_80082FA0 > 0) timerY = 100;
        if (D_8008FD78 > 0) D_8008FD78 -= D_800BEA08;
        else D_8008FD78 = 0;
        seconds = D_8008FD78 / 60;
        func_1504332C(255, 255, 255, 255);
        func_15042D94(135, timerY, 128, D_800AB7D4, seconds / 60, seconds % 60);
    }
    if (D_8008FEF0 > 0) {
        D_8008FEF0--;
        if (D_8008FEF0 < 2) D_800BEAC1 = 0;
        return;
    }
    if (!D_800BEAC0) return;
    if (D_800BE616) {
        y = -36;
        count = 3;
    } else {
        y = 5;
        count = 2;
    }
    D_800E0B9A = D_800BE930[D_800E0A98];
    if (D_8008FEEC) D_800E0B9A = 0;
    stickX = D_800BE918[D_800E0A98].stick_x;
    stickY = D_800BE918[D_800E0A98].stick_y;
    if (D_8008FE2C < count) {
        if ((D_8008FEF4 <= 30 && stickX > 30) || (D_8008FEF4 >= -30 && stickX < -30)) {
            if (D_8008FE2C == 2) D_8008FE2C = 0;
            else D_8008FE2C = 1 - D_8008FE2C;
            sound = 0x62D;
        }
        if (D_8008FE2C && count == 3) {
            if ((D_800E0A85 >= -30 && stickY < -30) || (D_800E0A85 <= 30 && stickY > 30)) {
                sound = 0x62D;
                if (D_8008FE2C == 2) D_8008FE2C = 1;
                else D_8008FE2C = 2;
            }
        }
    } else if ((D_8008FEF4 >= -30 && stickX < -30) || (D_8008FEF4 <= 30 && stickX > 30)) {
        D_8008FD98 = 1 - D_8008FD98;
        sound = 0x62D;
    }
    D_8008FEF4 = stickX;
    D_800E0A85 = stickY;
    func_1504332C(255, 255, 255, D_8008FDCD);
    if (resumeOnly) {
        D_8008FE2C = 0;
        func_15042D94(148, y + 115, 1, D_800AB7DC, 13);
    } else {
        func_15042D94(148, y + 115, 1, D_800AB7E0, 26);
        if (D_8008FE2C < count) func_15042D94(213, y + 115, 1, D_800AB7E4, 12 + (D_8008FE2C == 0));
        func_150432FC(148, y + 85);
        if (D_8008FE2C == count) func_15042E3C(D_800AB7E8, 50);
        else if (D_8008FE2C > count) func_15042E3C(D_800AB7EC, 51);
    }
    func_150432FC(83, y + 115);
    if (D_8008FE2C < count) {
        if (!resumeOnly) {
            i = 1;
            if (count == 3) {
                func_150432FC(83, y + 99);
                func_15042E3C(D_800AB7F0, 33 + (D_8008FE2C == 1));
                i++;
                func_150432FC(83, y + 130);
            }
            func_15042E3C(D_800AB7F4, 14 + (i == D_8008FE2C));
        }
        if (D_800E0B9A & START_BUTTON) {
            D_8008FEF0 = 5;
            D_8008FEEC = 10;
        } else if (!D_8008FE2C || (D_800E0B9A & B_BUTTON)) {
            if (D_800E0B9A & (A_BUTTON | B_BUTTON)) {
                D_8008FEF0 = 5;
                D_8008FEEC = 10;
            }
        } else if (D_800E0B9A & A_BUTTON) {
            D_8008FD98 = 0;
            D_8008FE2C += count - 1;
            if (count == 2) D_8008FE2C++;
            sound = 0x500;
        }
    } else {
        func_15042D94(108, y + 115, 1, D_800AB7F8, 31 + D_8008FD98);
        func_15042D94(188, y + 115, 1, D_800AB7FC, 30 - D_8008FD98);
        if (D_800E0B9A & A_BUTTON) {
            if (D_8008FD98) {
                D_800E0B94 = 7;
                D_800E0A88 = (s32)func_151DDBA0;
                D_8008FD74 = 8;
                if (D_800BE616) {
                    D_8008FDD4[0x3F] = 4;
                    if (count == D_8008FE2C) {
                        D_8008FD9C = 1;
                        D_800E0A88 = (s32)func_151E2834;
                    }
                } else if (D_8008FDA8 >= 0) func_15007718(D_8008FDA8);
                D_8008FE2C = 0;
                D_80087270[0] = 0;
            } else {
                /* The cartridge check uses a 16-byte aligned DMA destination. */
                u32 buffer[8];
                u32 address;
                u32 pad4C;
                u32 *data = buffer;
                while ((u32)data & 15) data++;
                address = func_151DDB94(~0xF80);
                osWritebackDCache(data, 16);
                osPiStartDma(&D_800388E0, 0, OS_READ, address, data, 16, gMessageQueue);
                osRecvMesg(gMessageQueue, NULL, OS_MESG_BLOCK);
                osInvalDCache(data, 16);
                data[0] -= 0x3E0EF0F0;
                data[1] -= 0x3E0EF0F0;
                if (data[0] != 0x3050A14A || data[1] != 0xBCFCF506) {
                    u32 source = func_150ADA20();
                    osPiStartDma(&D_800388E0, 0, OS_READ, source & 0xFFFF,
                                 (void *)(0x80300000 + (func_150ADA20() & 0xFFFFE)), 256, gMessageQueue);
                    osRecvMesg(gMessageQueue, NULL, OS_MESG_BLOCK);
                }
                D_8008FE2C -= 2;
            }
            sound = 0x500;
        } else if (D_800E0B9A & B_BUTTON) D_8008FE2C -= 2;
    }
    if (sound) func_10010F30(sound, 24000, 64, 0, 0);
}

/* Advance the boot-logo phase and request the opening scene. */
void func_151DE6D4(void) {
    s32 timer;

    func_151E530C();
    D_800CC2D0[0].unk25C |= 0x200;
    D_800CC2D0[0].y_position = 1000.0f;
    if (D_80000300 == 0) {
        D_800E0A90 = 0;
    }
    timer = D_800E0A90;
    if ((timer >= 0x14B) && (D_800E0B9A & 0x8000)) {
        if (timer < 0x1E0) {
            timer = D_800E0A90 = 0x1E0;
        }
        if ((timer >= 0x259) && (timer < 0x2D0)) {
            timer = D_800E0A90 = 0x2D0;
        }
    }
    if (timer >= 0x349) {
        D_8008FE28 = 2;
        D_800E0B94 = 1;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
        D_800E0B96 = 0xFF;
    }
}

void func_151DE7D4(void) {
    D_800E0A90 = 0;
    D_800E0B97 = 0;
    D_800E0B98 = 0;
    D_800E0A8C = 0;
    D_8008FE28 = 2;
    func_151DE85C();
}

void func_151DE81C(void) {
    D_8008FD74 = 4;
    D_800E0B96 = 0;
    if (D_8008FE30 == 0) {
        func_1500764C();
    }
}

void func_151DE85C(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    D_800E0B94 = 3;
    D_8008FD80 = 1;
    D_8008FE28 = 2;
    D_8008FDA4 = 0;
    D_8008FDD4[0x3E] = 0;
    D_8008FDD4[0x2B] = 5;
    D_8008FDD4[0x2C] = D_8008FDD4[0x2B];
}

void func_151DE8E8() {
}

/* Title input callback for mode 3 of the menu dispatcher. */
extern s8 *D_8008FDD4, D_8008FE30, D_800E0C00[];
extern u8 D_8008FDA4, D_8008FD80, D_8008FD84, D_800E0B96, D_800C35EA;
extern u8 **D_800E0BD8;
extern s32 D_800BE9E4, D_800E0A90;
void func_1501D348(s32, s32, s32, s32, s32);
void func_151E530C(void);
extern s8 D_8008FDA8, D_8008FD70, D_8008FE44[], D_8008FDDC, D_8008FE40, D_8008FEF8;
extern s8 D_8008FE2C, D_800E0A96;
extern u8 D_800E0A94, D_800E0A95, D_8008FE34;
extern s8 D_8008FDE4;
extern s16 D_8008FEFC;
extern s32 *D_800DBFF0, D_800BE9F0, D_8008FE24;
extern f32 D_8008FE38, D_8008FE3C, D_8008FDE8;
extern OSContPad D_800BE918[];
extern u16 D_800BE930[];
void func_151EDF4C(void);
void func_15007778(void);
void func_151E7DC0(void);
void func_151E81EC(void);
void func_150076BC(s32);
void func_15007684(void);
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
void func_1000E7A0(u32, s32);
void func_151DF1BC(void);
void func_151DF574(void);
void func_151DFF38(void);
void func_151E0424(void);
void func_151E09DC(void);
void func_151E0B70(void);
void func_151E1744(void);
void func_151E2284(void);
void func_151E1214(void);

/* Partial view of the shared title state. Offsets are checked in the native test. */
typedef struct {
    s8 reserved00[8];
    f32 fade;
    s8 reserved0C[20];
    u16 actions[5];
    s8 reserved2A[2];
    s8 page, reserved2D;
    s8 stickX[4], stickY[4], repeatX[4], repeatY[4];
    s8 mode, submenu, previousSubmenu, field41;
} TitleInputView;

#define TITLE_MENU ((TitleInputView *)D_8008FDD4)
#define TITLE_ACTIONS(port) (TITLE_MENU->actions[port])

/* Convert stick crossings and button presses into per-port menu actions. */
void func_151DE8F0(void) {
    s32 i;
    s32 portMask;
    s32 alpha;
    s32 opacity;
    s32 rosterIndex;
    s16 countdown;

    if (D_8008FDA4 >= 5) goto ready;
    if (D_8008FDA4 == 0) {
        func_151EDF4C();
        func_15007778();
        func_151E7DC0();
        func_151E81EC();
    }
    if (D_8008FDA4 < 4) func_150076BC(D_8008FDA4);
    else func_15007684();
    D_8008FDA4++;
    goto checkExit;

ready:
    if (D_8008FE30 == 0) {
        func_1500764C();
    }

checkExit:
    if (!D_8008FD80) goto shiftRoster;
    D_800DBFF0[11] = 0x80000;
    func_1501D348(D_800BE9F0, 1, 0, 0, 0);
    D_8008FD80 = 0;
    return;

shiftRoster:
    if (D_8008FD70) {
        for (i = D_8008FD70; i < 16 - D_8008FD70; i++) {
            rosterIndex = i + D_8008FD70;
            D_8008FE44[i] = D_8008FE44[rosterIndex];
            D_800E0C00[i] = D_800E0C00[rosterIndex];
        }
        D_8008FD70 = 0;
    }
    if (D_8008FDA4 >= 5) func_151E530C();

    /* The first halfword holds the shared actions. The next four are
     * per-port actions. Horizontal repeat can be disabled per port. */
    for (i = 0; i != 4; i++) {
        TITLE_ACTIONS(i + 1) = 0;
        if (!D_800E0B96) {
            if (TITLE_MENU->stickY[i] > -50 && D_800BE918[i].stick_y <= -50) TITLE_ACTIONS(i + 1) |= 2;
            if (TITLE_MENU->stickY[i] < 50 && D_800BE918[i].stick_y >= 50) TITLE_ACTIONS(i + 1) |= 1;
            if (TITLE_MENU->stickX[i] > -50 && D_800BE918[i].stick_x <= -50) TITLE_ACTIONS(i + 1) |= 4;
            if (TITLE_MENU->stickX[i] < 50 && D_800BE918[i].stick_x >= 50) TITLE_ACTIONS(i + 1) |= 8;
            if (D_800BE930[i] & 0x1000) TITLE_ACTIONS(i + 1) |= 0x10;
            if (D_800BE930[i] & 0x8000) TITLE_ACTIONS(i + 1) |= 0x10;
            if (D_800BE930[i] & 0x4000) TITLE_ACTIONS(i + 1) |= 0x20;
            if (D_800BE930[i] & 2) TITLE_ACTIONS(i + 1) |= 0x40;
            if (D_800BE930[i] & 1) TITLE_ACTIONS(i + 1) |= 0x80;
            TITLE_MENU->stickY[i] = D_800BE918[i].stick_y;
            TITLE_MENU->stickX[i] = D_800BE918[i].stick_x;
        } else {
            TITLE_MENU->stickX[i] = 0;
            TITLE_MENU->stickY[i] = 0;
        }
        portMask = 1 << i;
        if (TITLE_MENU->stickX[i] > -50 && TITLE_MENU->stickX[i] < 50) {
            TITLE_MENU->repeatX[i] = 0;
            /* Clear only this port in the eight-bit horizontal inhibit mask. */
            D_8008FDDC &= ~portMask;
        } else if (!(portMask & D_8008FDDC)) {
            TITLE_MENU->repeatX[i] += D_800BE9E4;
            if (TITLE_MENU->repeatX[i] > 50) {
                TITLE_MENU->repeatX[i] = 40;
                TITLE_MENU->stickX[i] = 0;
            }
        }
        if (TITLE_MENU->stickY[i] > -50 && TITLE_MENU->stickY[i] < 50) {
            TITLE_MENU->repeatY[i] = 0;
        } else {
            TITLE_MENU->repeatY[i] += D_800BE9E4;
            if (TITLE_MENU->repeatY[i] > 50) {
                TITLE_MENU->repeatY[i] = 40;
                TITLE_MENU->stickY[i] = 0;
            }
        }
    }
    /* Player zero drives the common menu. A and Start both confirm. */
    TITLE_ACTIONS(0) = TITLE_ACTIONS(1);
    if (D_800C35EA != 1) goto timer;
    D_8008FE24 = 0;
    if (D_800E0A90 < 1350 && D_800BE930[0]) {
        D_8008FD84 = D_800C35EA;
    }
    return;

timer:
    /* Fade the timed message and shorten its hold on confirm. */
    countdown = D_8008FEFC;
    if (countdown > 0) {
        countdown -= D_800BE9E4;
        D_8008FEFC = countdown;
        if (countdown > 60) {
            if (countdown > 180) {
                alpha = 255 - ((D_8008FEFC - 180) << 3);
                if (alpha < 0) alpha = 0;
            } else {
                alpha = (s16)(D_8008FEFC - 60) << 3;
                if (alpha > 255) alpha = 255;
                if (alpha == 255 && countdown > 120) D_8008FEFC = 140;
                if (TITLE_ACTIONS(0) & 0x10) D_8008FEFC = 120;
            }
            func_1504332C(255, 50, 50, alpha - (alpha >> 2));
            func_15042D94(148, 192, 129, D_800E0BD8[143]);
        }
    }
    D_800DBFF0[11] = 0x80000;
    func_1000E7A0(4, TITLE_MENU->mode);
    if (D_8008FDD4 && D_8008FDA4 >= 5) {
        TITLE_MENU->previousSubmenu = TITLE_MENU->submenu;
        opacity = (TITLE_MENU->fade + (-0.5f)) * 512.0f;
        if (opacity < 0) opacity = 0;
        else if (opacity > 255) opacity = 255;
        D_800E0A94 = opacity;
        /* Allow navigation during the fade, but suppress confirmation. */
        if (TITLE_MENU->fade >= 0.5f) {
            if (TITLE_MENU->fade < 1.0f) TITLE_ACTIONS(0) &= ~0x10;
            switch (TITLE_MENU->mode) {
            case 0:
                if (TITLE_MENU->page != 1) D_8008FEF8 = 0;
                switch (TITLE_MENU->page) {
                case 1: func_151DF1BC(); break;
                case 2: func_151DF574(); break;
                case 3:
                case 4:
                case 5: func_151DFF38(); break;
                case 6: break;
                }
                break;
            case 1:
                D_8008FDA8 = -1;
                switch (TITLE_MENU->submenu) {
                case 0: func_151E0424(); break;
                case 2: func_151E09DC(); break;
                case 3: func_151E2284(); break;
                case 4: func_151E0B70(); break;
                case 1: func_151E1744(); break;
                case 5: func_151E1214(); break;
                }
            }
        } else {
            D_800E0A96 = -1;
            D_800E0A95 = 255;
            TITLE_MENU->submenu = 0;
            TITLE_MENU->field41 = 0;
            D_8008FE40 = 1;
            D_8008FE44[0] = 0;
            D_8008FE2C = 0;
            /* Keep the first roster slot active and clear all paired state. */
            for (rosterIndex = 1; rosterIndex < 16; rosterIndex++) {
                D_8008FE44[rosterIndex] = -1;
            }
            for (rosterIndex = 0; rosterIndex < 16; rosterIndex++) {
                D_800E0C00[rosterIndex] = 0;
            }
            D_8008FE34 = 0;
            D_8008FE38 = 0.0f;
            D_8008FE3C = 0.0f;
            D_8008FDE8 = 0.0f;
            D_8008FDE4 = 0;
        }
    }
}
#undef TITLE_MENU
#undef TITLE_ACTIONS

u16 func_10010F30(s32, u16, u8, s16, u8);
extern s8 D_8008FF00, D_8008FDB0, D_800BE91B;
extern s8 D_800AB804[];
extern u8 D_8008FF04, D_8008FF08[], D_800BE3DE, D_800AB810[];
extern u8 **D_800E0B88;
s32 func_1509CF28(s32, u32 *);
s32 func_1509D08C(s32, s32, s32 *, s32 *);
void func_1509D054(void);
void func_151E30C4(void);

/* Chapter selector. Keep the visible cursor separate from the saved scene index. */
void func_151DF574(void) {
    /* Persistent state at 8008FF24, 8008FF28, 8008FF2C and 8008FF30. */
    static s8 scrollOffset = 0, previousRow = -1, chapterStep = 1;
    static u8 pulsePhase = 0;
    s32 red, repeat, row, scan, mask, count, base, green, alpha, y, height;
    s32 loadedOrPulse, brightness, opacity, sound = 0;
    s8 previous;
    s8 pass;
    s32 color, blue;
    s32 fade = D_800E0A94;
    s8 scenes[24];

    do {
        previous = D_8008FF00;
        repeat = 0;
        if (D_800E0A96 == 1) {
            if (--D_8008FF00 < 0) D_8008FF00 = 8;
            chapterStep = -1;
        } else if (D_800E0A96 == 2) {
            if (++D_8008FF00 >= 9) D_8008FF00 = 0;
            chapterStep = 1;
        }
        do {
            base = 1;
            row = 0;
            mask = 0;
            count = 0;
            for (; row < D_8008FF00; row++) base += D_800AB804[row];
            if (D_800E9D00 & 0x8000) mask = -1;
            if (D_8008FF00 == 8 && (D_800E9D00 & 2)) mask |= 1;
            if (D_8008FF00 == 7 && (D_800E9D00 & 4)) mask |= 1;
            if (D_8008FF00 == 6 && (D_800E9D00 & 0x1000)) mask |= 1;
            if (D_8008FF00 == 5 && (D_800E9D00 & 0x4000)) mask |= 1;
            if (D_8008FF00 == 4 && (D_800E9D00 & 0x1000000)) mask |= 1;
            if (D_8008FF00 == 3 && (D_800E9D00 & 0x2000000)) mask |= 1;
            if (D_8008FF00 == 2 && (D_800E9D00 & 0x4000000)) mask |= 1;
            loadedOrPulse = func_1509CF28(D_8008FF00, (u32 *)&row);
            if (!D_8008FF00) mask |= 1;
            if (loadedOrPulse) {
                for (row = 0; row < D_800AB804[D_8008FF00] - 1; row++) {
                    if (func_1509D08C(D_8008FF00, row, &scan, 0)) mask |= 1 << row;
                    if ((1 << row) & mask) count++;
                }
                func_1509D054();
                if (D_8008FF00 == 8 && D_800BE3DE && !(mask & 8)) {
                    mask |= 8;
                    count++;
                }
            } else {
                mask |= 1 << row;
                count = 1;
            }
            if (!count) {
                D_8008FF00 += chapterStep;
                if (D_8008FF00 >= 9) D_8008FF00 = 0;
                if (D_8008FF00 < 0) D_8008FF00 = 8;
            }
        } while (!count);

        /* Probe the destination first, then draw the old chapter during fade-out. */
        if (D_800E0A96 == 1 || D_800E0A96 == 2) {
            if (previous == D_8008FF00) D_800E0A96 = -1;
            else {
                D_800E0A96 += 2;
                D_8008FF00 = previous;
            }
            repeat = 1;
        }
    } while (repeat);

    if (D_800E0A96 > 0) {
        alpha = D_800E0A95 - D_800BE9E4 * 32;
        if (alpha <= 0) {
            alpha = 0;
            if (D_800E0A96 == 3) {
                D_800E0A96 = -1;
                if (--D_8008FF00 < 0) D_8008FF00 = 8;
                chapterStep = -1;
            } else {
                D_800E0A96 = -1;
                if (++D_8008FF00 >= 9) D_8008FF00 = 0;
                chapterStep = 1;
            }
        }
    } else {
        alpha = D_800E0A95 + D_800BE9E4 * 32;
        if (alpha > 255) alpha = 255;
    }
    D_800E0A95 = alpha;
    alpha = (alpha * fade) >> 8;
    if (alpha >= 254) alpha = 255;
    if (scrollOffset > 0) scrollOffset -= 2;
    else if (scrollOffset < 0) scrollOffset += 2;
    if (!scrollOffset && D_800E0A95 == 255) {
        if (D_800BE91B <= -50) {
            previousRow = D_8008FDB0;
            D_8008FDB0++;
            scrollOffset = -10;
            sound = 0x4FF;
        } else if (D_800BE91B >= 50) {
            previousRow = D_8008FDB0;
            D_8008FDB0--;
            scrollOffset = 10;
            sound = 0x4FF;
        }
    }
    if (D_8008FDB0 < 0) {
        D_8008FDB0 = 0;
        scrollOffset = 0;
        sound = 0;
    }
    if (D_8008FDB0 >= count) {
        D_8008FDB0 = count - 1;
        scrollOffset = 0;
        sound = 0;
    }
    func_1504332C(255, 255, 255, alpha);
    func_15042D94(148, 77, 129, D_800AB810, D_8008FF00 + 66);
    scan = 0;
    for (row = 0; row < count; row++) {
        while (!((1 << scan) & mask)) scan++;
        scenes[row] = scan++;
    }
    color = D_8008FF00 + D_8008FF00 + D_8008FF00;
    func_1504332C(255, 0, 0, alpha);
    if (count < 6) {
        y = 47;
        height = count * 11;
    } else {
        y = -(D_8008FDB0 * 11) - scrollOffset + 69;
        height = 55;
        if (y > 47) y = 47;
    }
    /* Walk three extra rows at each end. Only the middle pass draws text. */
    pass = -1;
    row = count - 3;
    for (scan = -3; scan < count + 3; scan++) {
        brightness = scrollOffset * 12;
        if (brightness < 0) brightness = -brightness;
        if (row == D_8008FDB0) {
            brightness = 255 - brightness;
            if (brightness == 255) {
                loadedOrPulse = (pulsePhase * 2) & 127;
                if (loadedOrPulse >= 64) loadedOrPulse = 127 - loadedOrPulse;
                brightness = loadedOrPulse + 192;
                pulsePhase += D_800BE9E4;
            } else pulsePhase = 31;
        } else if (previousRow == row) brightness += 128;
        else brightness = 128;
        if (row == D_8008FDB0) D_8008FF04 = scenes[row];
        if (y < 80) opacity = (y - 70) * 25;
        else if (y > height + 70 && y < height + 80) opacity = (10 - (y - height)) * 25 + 1750;
        else opacity = 255;
        if (opacity < 0) opacity = 0;
        if (opacity >= 250) opacity = 255;
        if (alpha < opacity) opacity = alpha;
        red = (D_8008FF08[color + 0] * brightness) >> 8;
        green = (D_8008FF08[color + 1] * brightness) >> 8;
        blue = (D_8008FF08[color + 2] * brightness) >> 8;
        func_1504332C(red, green, blue, opacity);
        if (y >= 70 && y < height + 80 && pass == 0)
            func_15042D94(148, y + 15, 129, D_800E0B88[scenes[row] + base]);
        y += 11;
        if (++row >= count) {
            pass++;
            row = 0;
        }
    }
    if (D_800E0A95 == 255) {
        if (((TitleInputView *)D_8008FDD4)->actions[0] & 4) {
            D_800E0A96 = 1;
            sound = 0x4FF;
        } else if (((TitleInputView *)D_8008FDD4)->actions[0] & 8) {
            D_800E0A96 = 2;
            sound = 0x4FF;
        }
        if ((((TitleInputView *)D_8008FDD4)->actions[0] & 16) && D_8008FF04 != 255) {
            D_800E0B94 = 7;
            D_800E0A88 = (s32)func_151E30C4;
            D_8008FD74 = 3;
            sound = 0x500;
        }
    }
    if (sound) func_10010F30(sound, 18000, 64, 0, 0);
}

/* Save-slot menu. Choices 0/1 select play/erase, 2/3 confirm erasure. */
typedef struct {
    u32 seconds;
    s32 cash;
    s32 progress;
    u8 state, unused;
    s8 chapter, pad;
} SaveSlotView;

extern SaveSlotView D_800BE3F8[];
extern s8 D_8008FE2C;
extern s8 D_8008FDA8;
extern u8 D_8008FDA4;
extern u8 D_800E0A94, D_80082BC0;
extern s16 D_800BE3DC;
extern s32 D_800BE3E4;
extern s32 D_800E0A88;
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
extern char D_800AB814[], D_800AB818[], D_800AB828[], D_800AB82C[], D_800AB830[];
extern char D_800AB834[], D_800AB838[], D_800AB83C[], D_800AB840[];
void func_151E327C(void);
void func_150076BC(s32);
void func_15007750(s32);
void func_15017790(void);
void func_150432FC(s16, s16);
void func_150432BC(f32);
void func_15042E3C(char *format, ...);
u16 func_10010F30(s32, u16, u8, s16, u8);

void func_151DFF38(void) {
    s32 index;
    u8 alpha;
    s32 sound;
    s32 amount;
    s32 offset;
    u32 elapsed, seconds;
    u32 pad; /* Preserve the retail stack layout. */
    SaveSlotView *slot;

    alpha = D_800E0A94;
    index = D_8008FDD4[44] - 3;
    sound = 0;
    if (D_8008FE2C < 2) {
        if (*(u16 *)(D_8008FDD4 + 32) & 12) {
            D_8008FE2C = 1 - D_8008FE2C;
            sound = 1581;
        }
    } else if (*(u16 *)(D_8008FDD4 + 32) & 12) {
        D_8008FE2C = 5 - D_8008FE2C;
        sound = 1581;
    }
    func_150432FC(148, 70);
    slot = &D_800BE3F8[index];
    if (slot->progress == -1) D_8008FE2C = 0;
    if (index == 2) func_1504332C(255, 55, 55, alpha);
    else if (index == 1) func_1504332C(120, 255, 22, alpha);
    else func_1504332C(32, 85, 255, alpha);
    if (slot->progress != -1) {
        amount = slot->cash;
        offset = 0;
        if (amount == 32000) {
            amount = 1000000;
            func_150432BC(0.75f);
            offset = 2;
        }
        func_15042D94(112, 51 + offset, 0, (u8 *)D_800AB814, amount);
        func_150432BC(1.0f);
        elapsed = slot->seconds;
        seconds = elapsed % 60;
        elapsed /= 60;
        func_15042D94(164, 51, 0, (u8 *)D_800AB818,
                      elapsed / 60, elapsed % 60, seconds);
    }
    func_1504332C(255, 255, 255, alpha);
    if (slot->progress >= 0) {
        func_15042D94(148, 175, 1, (u8 *)D_800AB828, 26);
        func_150432FC(88, 175);
        if (D_8008FE2C < 2) func_15042E3C(D_800AB82C, 22 + (D_8008FE2C == 0));
        else func_15042D94(148, 145, 1, (u8 *)D_800AB830, 25);
    } else func_15042D94(148, 110, 1, (u8 *)D_800AB834, 49);
    func_150432FC(208, 175);
    if (D_8008FE2C < 2) {
        if (slot->progress >= 0) func_15042E3C(D_800AB838, 24 + (D_8008FE2C != 0));
        if (D_8008FE2C == 0) {
            if (*(u16 *)(D_8008FDD4 + 32) & 16) {
                D_800E0B94 = 7;
                D_800E0A88 = (s32)func_151E327C;
                D_8008FD74 = 3;
                D_8008FDA8 = index;
                D_800BE3DC = -1;
                D_80082BC0 = 0;
                sound = 1280;
                func_150076BC(slot->chapter);
            }
        } else if (*(u16 *)(D_8008FDD4 + 32) & 16) {
            D_8008FE2C = 2;
            sound = 1280;
        }
    } else {
        func_15042D94(108, 175, 1, (u8 *)D_800AB83C, 31 + (D_8008FE2C == 3));
        func_15042D94(188, 175, 1, (u8 *)D_800AB840, 29 + (D_8008FE2C == 2));
        if (*(u16 *)(D_8008FDD4 + 32) & 16) {
            if (D_8008FE2C == 3) {
                D_8008FE2C = 0;
                func_15007750(index);
                D_800BE3DF = 41;
                D_800BE3E0 = 0;
                D_800BE3E4 = 0;
                func_15017790();
                slot->state = 24;
                slot->cash = 0;
                slot->progress = -1;
                D_8008FDA4 = 0;
            } else D_8008FE2C = 1;
            sound = 1280;
        } else if (*(u16 *)(D_8008FDD4 + 32) & 32) D_8008FE2C = 1;
        *(u16 *)(D_8008FDD4 + 32) &= ~32;
    }
    if (sound) func_10010F30(sound, 18000, 64, 0, 0);
}


extern u8 D_800E0A95, D_8008FE34, D_800E0B8C;
extern s8 D_800E0A96, D_8008FDE0, D_8008FDDC, D_8008FDA0, D_8008FDC4, D_8008FE2C, D_800E0B90[],
    D_8008FE40;
extern s8 D_8008FE9B[], D_8008FE9C[], D_800AB691[], D_8008FEC4[];
extern s8 D_800AB68C[];
extern s32 D_800AB844, D_800AB848;
extern char D_800AB84C[];
extern f32 D_8008FDE8, D_800AB990;
s32 func_151E22BC(void);

void func_15042D94(s32, s32, u8, u8 *, ...);

#define CHAPTER_INPUT (*(u16 *)(D_8008FDD4 + 32))
/* Navigate chapter entries and fade to the selected game or the previous menu. */
void func_151E0424(void) {
    s32 alpha;
    s8 key;
    s32 offset;
    s32 choice;
    f32 step;
    s32 label;
    s32 index;
    s32 opacity;
    s32 y;
    s8 count;

    opacity = D_800E0A94;
    if (D_8008FDD4[44]) {
        alpha = opacity;
        if (D_800E0A96 != -1) {
            CHAPTER_INPUT &= ~32;
            index = D_800E0A95 - D_800BE9E4 * 32;
            if (index <= 0) {
                D_800E0A95 = 0;
                D_8008FDD4[63] = D_800E0A96;
                if (D_800E0A96 == 2) {
                    D_8008FDE0 = 0;
                    D_8008FDDC = 1;
                    D_8008FE34 = 0;
                }
                func_151E22BC();
                D_800E0A96 = -1;
                return;
            }
            D_800E0A95 = index;
            opacity = D_800E0A95;
            if (D_800E0A96 != 2) {
                alpha = opacity;
            }
        } else {
            index = D_800E0A95 + D_800BE9E4 * 32;
            if (index > 255) {
                index = 255;
            }
            D_800E0A95 = index;
            opacity = (opacity * index) >> 8;
            if (opacity >= 254) {
                opacity = 255;
            }
        }

        count = D_8008FE9B[D_8008FDD4[44]];
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        D_800E0B8C = 0;

        if (CHAPTER_INPUT & 12) {
            D_8008FE2C = 1 - D_8008FE2C;
            func_10010F30(1581, 18000, 64, 0, 0);
        }
        func_1504332C(255, 255, 255, alpha);
        func_15042D94(148, 126, 1, (u8 *)&D_800AB844, 26);
        func_1504332C(255, 255, 255, opacity);
        func_15042D94(213, 126, 1, (u8 *)&D_800AB848, 27 + (D_8008FE2C == 1));
        if (opacity == 255 && !D_8008FE2C && (count != 5 || (count == 5 && D_8008FDE8 == 0.0f))) {
            if (CHAPTER_INPUT & 1) {
                D_8008FDE8 = 1.0f;
                D_8008FDD4[65]--;
                func_10010F30(1581, 18000, 64, 0, 0);
            } else if (CHAPTER_INPUT & 2) {
                D_8008FDE8 = -1.0f;
                D_8008FDD4[65]++;
                func_10010F30(1581, 18000, 64, 0, 0);
            }
        }
        if (D_8008FDD4[65] < 0) {
            D_8008FDD4[65] += count;
        }
        if (D_8008FDD4[65] >= count) {
            D_8008FDD4[65] -= count;
        }
        choice = D_8008FDD4[65];
        offset = 0;
        for (index = 0; index < D_8008FDD4[44] - 1; index++) {
            offset += D_8008FE9C[index];
        }
        D_8008FDD4[66] = D_8008FDD4[65] + offset;

        /* Five-entry pages animate the selection instead of drawing text rows. */
        if (count != 5) {
            y = 140 - ((count * 28) >> 1);
            for (index = 0; index < count; index++) {
                func_150432FC(83, y);
                label = ((s16(*)[5])D_800AB68C)[offset + index][0];
                if (index == choice && !D_8008FE2C) {
                    label++;
                }
                func_15042E3C(D_800AB84C, label);
                y += 28;
            }
        } else {
            step = D_800BE9E4 * D_800AB990;
            if (D_8008FDE8 < 0.0f) {
                D_8008FDE8 += step;
                if (D_8008FDE8 > 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            } else if (D_8008FDE8 > 0.0f) {
                D_8008FDE8 -= step;
                if (D_8008FDE8 < 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            }
            if (!D_8008FE2C && D_8008FDE8 != 0.0f) {
                CHAPTER_INPUT &= ~16;
            }
        }

        if (opacity == 255 && CHAPTER_INPUT & 16) {
            CHAPTER_INPUT &= ~32;
            if (!D_8008FE2C) {

                D_800E0A96 = 4;
                D_800E0BE0[0] = D_8008FDD4[65];
                key = D_800AB691[D_8008FDD4[66] * 10];
                if (key < 0) {
                    D_800E0B90[0] = D_8008FEC4[(0xFFFFFFFFU - key) << 2];
                } else {
                    D_800E0B90[0] = 0;
                }
                D_8008FE40 = 1;
            } else {
                D_800E0A96 = 2;
                CHAPTER_INPUT &= ~32;
            }
        }
    }
}
#undef CHAPTER_INPUT

extern s8 D_800AB690[];
extern u32 D_800AB754[];
extern char D_800AB850[];
extern u8 D_800E0A95;
extern s8 D_800E0A96, D_8008FDE0;
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
void func_15042D78(u8);
void func_151E2404(void);
void func_151E3344(u32, s32, s32, u8, s8);

/* Draw and advance the menu fade; retain the full wrapped opacity value. */
void func_151E09DC(void) {
    u32 mask;
    s32 value;
    s8 *menu;

    func_1504332C(255, 255, 255, 255);
    func_15042D94(148, 126, 1, (u8 *)D_800AB850, 26);
    func_15042D78(0x81);
    menu = D_8008FDD4;
    mask = D_800AB754[D_800AB690[menu[0x42] * 10]];
    if (D_800E0A96 == 0) {
        *(u16 *)(menu + 0x20) &= 0xFFDF;
        value = (s32)((u32)D_800E0A95 - ((u32)D_800BE9E4 << 5));
        if (value <= 0) {
            D_8008FDD4[0x3F] = 0;
            if (D_8008FDE0 != 0) {
                func_151E2404();
            }
            D_8008FDE0 = 0;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = value;
    } else {
        value = (s32)((u32)D_800E0A95 + ((u32)D_800BE9E4 << 5));
        if (value >= 256) {
            value = 255;
        }
    }
    D_800E0A95 = value;
    if (value != 255) {
        *(u16 *)(D_8008FDD4 + 0x20) = 0;
    }
    func_151E3344(mask, 1, 0, (u8)value, 0);
    menu = D_8008FDD4;
    if (*(u16 *)(menu + 0x20) & 0x20) {
        D_800E0A96 = 0;
    }
    *(u16 *)(menu + 0x20) &= 0xFFDF;
}

extern s8 D_8008FE44[];
extern u32 D_8008FEA4[];
extern s32 D_800AB854;
extern u16 D_800BE930[];
void func_15060F28(struct127 *, s32);
void func_151E7F60(s32, s32);

/* Maintain the multiplayer roster and each controller's character selection. */
#define MENU_KEYS (*(u16 *)(D_8008FDD4 + 32))
void func_151E0B70(void) {
    s32 fade;
    s32 slot;
    s32 index;
    s32 other;
    s32 direction;

    s32 removed;
    s32 nextMenu;
    s8 *defaults = NULL;
    u32 available = -1;
    s8 portLimit;
    s8 refresh = 0;

    if (D_800E0A96 != -1) {
        MENU_KEYS &= ~32;
        fade = D_800E0A95 - D_800BE9E4 * 32;
        if (fade <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[63] = D_800E0A96;
            D_800E0A96 = -1;
            for (index = 0; index < 4; index++) {
                if (D_800E0BA0.slots[index]) {
                    func_15060F28(D_800E0BA0.slots[index], 1);
                    D_800E0BA0.slots[index] = NULL;
                }
            }
            return;
        }
        D_800E0A95 = fade;
    } else {
        fade = D_800E0A95 + D_800BE9E4 * 32;
        if (fade > 255) {
            fade = 255;
        }
        D_800E0A95 = fade;
    }
    func_1504332C(255, 255, 255, fade);

    /* Negative chapter keys index the default characters and unlock masks. */
    if (D_800AB68C[D_8008FDD4[66] * 10 + 5] < 0) {
        nextMenu = 5;
        index = 0xFFFFFFFFU - D_800AB68C[D_8008FDD4[66] * 10 + 5];
        defaults = &D_8008FEC4[index << 2];
        available = D_8008FEA4[index];
        if (D_800E9D00 & 0x20) {
            available |= 0x8000;
        }
        if (D_800E9D00 & 0x10) {
            available |= 0x10000;
        }
        if (D_800E9D00 & 0x40) {
            available |= 0x30;
        }
        if (D_800E9D00 & 0x80) {
            available |= 0x43C0;
        }
        if (D_800E9D00 & 0x100) {
            available |= 0xE0800;
        }
        if (D_800E9D00 & 0x10000) {
            available |= 0xA;
        }
        if (D_800E9D00 & 0x20000) {
            available |= 0x300000;
        }
    } else {
        nextMenu = 1;
    }
    if (D_8008FDD4[44] == 7) {
        portLimit = 2;
    } else {
        portLimit = 4;
    }
    D_800E0B8C = 0;
    if (nextMenu == 5 && D_800AB68C[D_8008FDD4[66] * 10 + 8] != 8) {
        if (!D_800E0BA0.named.unk0) {
            func_151E7F60(0, D_800E0B90[0]);
        }
        func_15042D94(148, 155, 1, (u8 *)&D_800AB854, 26);
        D_800E0B8C = 1;
    }

    /* Keep controller IDs sorted and move their selections with them. */
    for (index = 1; index < 4; index++) {
        if (index < portLimit && fade == 255 && (D_800BE930[index] & 0x1000)) {
            removed = 0;
            for (slot = 0; slot < D_8008FE40; slot++) {
                if (D_8008FE44[slot] == index) {
                    D_8008FE40--;
                    removed = 1;
                    for (other = slot; other < D_8008FE40; other++) {
                        D_8008FE44[other] = D_8008FE44[other + 1];
                        D_800E0B90[other] = D_800E0B90[other + 1];
                    }
                }
            }
            if (!removed) {
                for (slot = 0; slot < D_8008FE40 && D_8008FE44[slot] < index; slot++) {
                }
                for (other = D_8008FE40; other > slot; other--) {
                    D_8008FE44[other] = D_8008FE44[other - 1];
                    D_800E0B90[other] = D_800E0B90[other - 1];
                }
                D_8008FE44[slot] = index;
                if (defaults) {
                    D_800E0B90[slot] = defaults[index];
                } else {
                    D_800E0B90[slot] = index;
                }
                D_8008FE40++;
                if (D_800E0BA0.slots[index]) {
                    refresh = 1;
                }
            }
        }
    }

    /* Cycle through the 22 characters, skipping locked entries. */
    for (index = 0; index < D_8008FE40; index++) {
        D_800E0C00[index] = index;
        if (D_800E0B8C) {
            slot = D_8008FE44[index];
            other = D_800E0B90[index];
            direction = 1;
            if (((u16 *)(D_8008FDD4 + 34))[slot] & 8) {
                D_800E0B90[index]++;
                if (D_800E0B90[index] >= 22) {
                    D_800E0B90[index] = 0;
                }
            }
            if (((u16 *)(D_8008FDD4 + 34))[slot] & 4) {
                D_800E0B90[index]--;
                direction = -1;
                if (D_800E0B90[index] < 0) {
                    D_800E0B90[index] = 21;
                }
            }
            while (!((1 << D_800E0B90[index]) & available)) {
                D_800E0B90[index] += direction;
                if (D_800E0B90[index] < 0) {
                    D_800E0B90[index] = 21;
                }
                if (D_800E0B90[index] >= 22) {
                    D_800E0B90[index] = 0;
                }
            }
            if (other != D_800E0B90[index] || refresh) {
                func_151E7F60(slot, D_800E0B90[index]);
            }
        }
    }
    for (index = D_8008FE40; index < 16; index++) {
        D_8008FE44[index] = -1;
    }
    if (fade == 255) {
        if (MENU_KEYS & 16) {
            D_8008FD74 = 8;
            func_10010F30(1280, 32000, 64, 0, 0);
            D_800E0A96 = nextMenu;
        }
        if (MENU_KEYS & 32) {
            D_800E0A96 = 0;
            D_8008FE2C = 0;
        }
    }
    MENU_KEYS &= ~32;
}
#undef MENU_KEYS

extern s8 D_8008FE40, D_8008FE44[], D_8008FDA0;
extern s8 D_800AB691[], D_800AB692[], D_8008FEE3[];
extern s8 D_800AB74C[][4];
extern char D_800AB858[], D_800AB85C[], D_800AB860[];
void func_151E2834(void);
void func_151E4314(void);

void func_151E1214(void) {
    s32 alpha, i, slotCount, x;
    s8 *slotLimits;
    if (D_800E0A96 != -1) {
        *(u16 *)(D_8008FDD4 + 32) &= ~32;
        alpha = (s32)((u32)D_800E0A95 - ((u32)D_800BE9E4 << 5));
        if (alpha <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[63] = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = (s32)((u32)D_800E0A95 + ((u32)D_800BE9E4 << 5));
        if (alpha > 255)
            alpha = 255;
        D_800E0A95 = alpha;
    }
    func_1504332C(255, 255, 255, alpha);
    /* Player counts are one-based. Each mode supplies four limits. */
    slotLimits = D_800AB74C[D_8008FEE3[-D_800AB691[D_8008FDD4[66] * 10]]];
    slotCount = *(s8 *)((unsigned long)slotLimits + D_8008FE40 - 1);
    for (i = 0; i < D_8008FE40; i++) {
        if (D_8008FE44[i] >= 0) {
            if (((u16 *)(D_8008FDD4 + 34))[D_8008FE44[i]] & 9) {
                D_8008FDA0++;
                if (D_8008FE40 + D_8008FDA0 <= slotCount)
                    func_10010F30(1279, 18000, 64, 0, 0);
            }
            if (((u16 *)(D_8008FDD4 + 34))[D_8008FE44[i]] & 6) {
                D_8008FDA0--;
                if (D_8008FDA0 >= 0)
                    func_10010F30(1279, 18000, 64, 0, 0);
            }
            if (D_8008FDA0 < 0)
                D_8008FDA0 = 0;
        }
    }
    if (D_8008FE40 + D_8008FDA0 > slotCount)
        D_8008FDA0 = slotCount - D_8008FE40;
    slotCount = D_8008FE40 + D_8008FDA0;
    if (slotCount < 2)
        slotCount = 2;
    D_8008FDA0 = slotCount - D_8008FE40;
    /* Fill extra slots with -2 and clear the unused tail to -1. */
    for (i = D_8008FE40; i < slotCount; i++) {
        D_8008FE44[i] = -2;
        D_800E0C00[i] = 0;
    }
    for (i = slotCount; i < 16; i++) D_8008FE44[i] = -1;
    if (alpha == 255 && (*(u16 *)(D_8008FDD4 + 32) & 16)) {
        D_800E0B94 = 7;
        D_8008FD74 = 8;
        func_10010F30(1280, 32000, 64, 0, 0);
        if (D_800AB692[D_8008FDD4[66] * 10] == -1)
            D_800E0A88 = (s32)func_151E2834;
        else
            D_800E0A88 = (s32)func_151E4314;
    }
    func_15042D94(148, 85, 1, (u8 *)D_800AB858, 26);
    x = -(D_8008FE40 * 13) - D_8008FDA0 * 10 + 161;
    for (i = 0; i < slotCount; i++) {
        func_150432FC(x, 130);
        if (D_8008FE44[i] >= 0) {
            func_15042E3C(D_800AB85C, D_8008FE44[i] + 1);
            x += 26;
        } else {
            func_15042E3C(D_800AB860, 5);
            x += 20;
        }
    }
    if (alpha == 255 && (*(u16 *)(D_8008FDD4 + 32) & 32))
        D_800E0A96 = 4;
    *(u16 *)(D_8008FDD4 + 32) &= ~32;
}

extern s8 D_800E0BB0, D_800E0BC8[];
extern s8 D_800AB710[][12];
extern u8 D_800AB62C[];
extern char D_800AB864[], D_800AB868[], D_800AB86C[], D_800AB870[], D_800AB874[], D_800AB878[];
extern char D_800AB87C[], D_800AB880[], D_800AB884[], D_800AB88C[];
extern u8 D_800AB890[], D_800AB894[], D_800AB898[];
s32 func_151E24F0(s32 *output);

#define TEAM_KEYS (*(u16 *)(D_8008FDD4 + 0x20))
#define TEAM_SIZE (*(s8 *)&D_800E0BB1)

/* Configure team membership and fill vacant roster positions with CPU players. */
void func_151E1744(void) {
    s32 alpha;
    s32 i;
    s32 minPlayers, maxPlayers;
    s32 numbers[4];
    s8 *rules;
    s8 count[4];
    s32 team;
    s16 step, x, y;
    s16 column[4], row[4];
    s8 offset[4] = { -12, -12, -12, -12 };
    s8 limit[4], size[4];
    s32 sound;
    s8 cap, secondCap;
    s16 total;
    s32 numbered;

    sound = 0;
    if (D_800E0A96 != -1) {
        TEAM_KEYS &= ~0x20;
        alpha = D_800E0A95 - D_800BE9E4 * 32;
        if (alpha <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[0x3F] = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + D_800BE9E4 * 32;
        if (alpha > 255) alpha = 255;
        D_800E0A95 = alpha;
    }
    func_1504332C(255, 255, 255, alpha);
    rules = D_800AB710[D_800AB691[D_8008FDD4[0x42] * 10]];
    /* The first and second triples are the limits for 1-2 and 3-4 controllers. */
    secondCap = rules[7];
    D_800E0BB0 = rules[0];
    D_800E0BC8[0] = rules[8];
    D_800E0BC8[1] = rules[9];
    D_800E0BC8[2] = rules[10];
    D_800E0BC8[3] = rules[11];

    if (D_8008FE40 < 3) {
        minPlayers = rules[1];
        maxPlayers = rules[2];
        cap = rules[3];
    } else {
        minPlayers = rules[4];
        maxPlayers = rules[5];
        cap = rules[6];
    }
    for (i = 0; i < 4; i++) {
        limit[i] = cap;
        if (secondCap && i >= 1) limit[i] = secondCap;
    }

    for (i = 0; i < D_800E0BB0; i++) {
        count[i] = 0;
        row[i] = 110;
    }
    for (i = 0; i < D_8008FE40; i++) count[D_800E0C00[i]]++;
    for (i = D_8008FE40; i < 16; i++) D_8008FE44[i] = -1;
    for (i = 0; i < D_8008FE40; i++) {
        if (D_8008FE44[i] >= 0) {
            team = D_800E0C00[i];
#define PLAYER_KEYS (((u16 *)(D_8008FDD4 + 0x22))[D_8008FE44[i]])
            if (PLAYER_KEYS & 15) sound = 1279;
            if (PLAYER_KEYS & 8) D_800E0C00[i]++;
            if (PLAYER_KEYS & 4) D_800E0C00[i]--;
            if (PLAYER_KEYS & 2) D_8008FDA0++;
            if (PLAYER_KEYS & 1) D_8008FDA0--;
#undef PLAYER_KEYS
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
                sound = 0;
            }
            D_800E0C00[i] &= D_800E0BB0 - 1;
            if (count[D_800E0C00[i]] >= limit[D_800E0C00[i]]) D_800E0C00[i] = team;
            count[D_800E0C00[i]]++;
            count[team]--;
        }
    }
    TEAM_SIZE = 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (TEAM_SIZE < count[i]) TEAM_SIZE = count[i];
    }
    TEAM_SIZE += D_8008FDA0;
    while (TEAM_SIZE * D_800E0BB0 < minPlayers) {
        TEAM_SIZE++;
        D_8008FDA0++;
    }
    while (TEAM_SIZE * D_800E0BB0 > maxPlayers) {
        TEAM_SIZE--;
        D_8008FDA0--;
        if (D_8008FDA0 < 0) D_8008FDA0 = 0;
    }
    if (secondCap && TEAM_SIZE == 1) secondCap = 1;
    for (i = 0; i < 4; i++) {
        team = TEAM_SIZE;
        if (i == 1 && secondCap) team = secondCap;
        size[i] = team;
    }
    if (D_800E0BB0 == 2) {

        if (TEAM_KEYS & 0x40) D_8008FDC4++;
        else if (TEAM_KEYS & 0x80) D_8008FDC4--;
        if (D_8008FE40 >= 3) D_8008FDC4 = 0;
        cap = TEAM_SIZE;
        if (D_8008FDC4 < -cap) D_8008FDC4 = -cap;
        else if (D_8008FDC4 > cap) D_8008FDC4 = cap;
        else if (TEAM_KEYS & 0xC0) sound = 1279;
        size[0] += D_8008FDC4;
        size[1] -= D_8008FDC4;
        for (i = 0; i < 2; i++) {
            cap = (i == 1 && secondCap) ? secondCap : 8;
            if (size[i] < 1) size[i] = 1;
            if (size[i] > cap) size[i] = cap;
        }
    }
    /* Negative slots distinguish unused positions (-1) from CPU entries (-2). */
    step = 296 / D_800E0BB0;
    x = step >> 1;
    total = D_8008FE40;
    for (i = 0; i < D_800E0BB0; i++) {
        column[i] = x;
        x += step;
        while (count[i] < size[i]) {
            D_8008FE44[total] = -2;
            D_800E0C00[total] = i;
            count[i]++;
            total++;
        }
    }
    if (alpha == 255) {
        if (TEAM_KEYS & 0x10) {
            D_800E0B94 = 7;
            D_800E0A88 = (s32)func_151E4314;
            D_8008FD74 = 8;
            sound = 1280;
        } else if (TEAM_KEYS & 0x20) D_800E0A96 = 4;
    }
    TEAM_KEYS &= ~0x20;
    func_1504332C(255, 255, 0, alpha);
    func_150432FC(148, 120 + (D_800E0BB0 == 4) * 32);
    func_15042E3C(D_800AB864, 26);
    for (i = 0; i < D_800E0BB0; i++) {
        x = column[i];
        func_1504332C(((u8 *)D_800AB62C)[D_800E0BC8[i] * 3],
                      ((u8 *)D_800AB62C)[D_800E0BC8[i] * 3 + 1],
                      ((u8 *)D_800AB62C)[D_800E0BC8[i] * 3 + 2], alpha);
        func_150432FC(x, 80);
        if (D_800E0BC8[i] == 4) func_15042E3C(D_800AB868, 9);
        else if (D_800E0BC8[i] == 5) func_15042E3C(D_800AB86C, 8);
        else if (D_800E0BC8[i] == 7) func_15042E3C(D_800AB870, 10);
        else if (D_800E0BC8[i] == 8) func_15042E3C(D_800AB874, 11);
        else if (D_800E0BC8[i] == 9) func_15042E3C(D_800AB878, 52);
        else func_15042E3C(D_800AB87C, (D_800E0BC8[i] < 4 ? 89 : 76) + D_800E0BC8[i]);
    }
    numbered = func_151E24F0(numbers);
    func_1504332C(255, 255, 255, alpha);
    for (i = 0; i < total; i++) {
        team = D_800E0C00[i];
        if (total == D_800E0BB0) offset[team] = 0;
        x = column[team] + offset[team];
        y = row[team];
        offset[team] = -offset[team];
        if (offset[team] < 0) row[team] += 24;
        func_150432FC(x, y);
        if (D_8008FE44[i] >= 0) {
            func_15042E3C(D_800AB880, D_8008FE44[i] + 1);
            if (numbered) func_15042E3C(D_800AB884, numbers[i] + 1);
        } else func_15042E3C(D_800AB88C, 5);
    }
    if (sound) func_10010F30(sound, sound == 1279 ? 18000 : 32000, 64, 0, 0);
    if (D_800E0BB0 == 2) {
        func_15042D94(148, 180, 129, D_800AB890, 58);
        func_15042D94(123, 180, 129, D_800AB894, 59);
        func_15042D94(173, 180, 129, D_800AB898, 60);
    }
}
#undef TEAM_KEYS
#undef TEAM_SIZE



void func_151E2284(void) {
    D_8008FD80 = 3;
    func_151E530C();
    func_151E43DC();
    D_8008FD80 = 0;
}


/* Load the selected menu record, then validate the active settings. */
s32 func_151E22BC(void) {
    s32 index;
    s8 *record;
    s8 value;
    u8 clamped;
    index=D_800AB690[D_8008FDD4[0x42]*10];
    record=D_80082BBC+index*10;
    clamped=(u8)record[3];
    if (clamped>=5) { record[3]=4; clamped=4; }
    if (clamped<0) record[3]=0; /* Retain retail's redundant signed check. */
    value=record[1];
    if (value<=0) { record[1]=1; value=record[1]; }
    D_800E0BE0[2]=value;
    value=record[2];
    D_800E0BE0[0xb]=0;
    D_800E0BE0[3]=value;
    D_800E0BE0[0x10]=record[3];
    D_800E0BE0[0x11]=record[4];
    switch(index) {
    case 0: D_800E0BE0[4]=record[5]; break;
    case 1: case 2: D_800E0BE0[0xd]=record[5];D_800E0BE0[0xe]=record[6];break;
    case 5: D_800E0BE0[0x11]=0;D_800E0BE0[0x12]=record[5];break;
    case 7: D_800E0BE0[0x12]=record[5];break;
    case 8: case 9: D_800E0BE0[7]=record[5];value=record[6];D_800E0BE0[0x11]=1;D_800E0BE0[3]=2;D_800E0BE0[0x13]=value;break;
    }
    D_800E0BE0[0x16]=record[8];
    D_800E0BE0[6]=record[9];
    return func_151DD9E4();
}


/* Copy the selected menu settings into its ten-byte record, then submit it. */
void func_151E2404(void) {
    s32 index;
    volatile s8 *source;
    s8 *record;

    source = D_800E0BE0;
    index = D_800AB690[D_8008FDD4[0x42] * 10];
    record = D_80082BBC + index * 10;
    record[0] = 0;
    record[1] = source[2];
    record[2] = source[3];
    record[3] = source[0x10];
    record[4] = source[0x11];
    switch (index) {
        case 0:
            record[5] = source[4];
            break;
        case 1:
        case 2:
            record[5] = source[0xD];
            record[6] = source[0xE];
            break;
        case 5:
        case 7:
            record[5] = source[0x12];
            break;
        case 8:
        case 9:
            record[5] = source[7];
            record[6] = source[0x13];
            break;
    }
    record[8] = source[0x16];
    record[9] = source[6];
    func_150076A0();
}

extern s8 D_800E0BCE[], D_800AB694[], D_800E0BEE;
extern u8 D_800BE740;

/* List available slots, or insert them into both menu tables. */
s32 func_151E24F0(s32 *output) {
    s32 count, i, index;
    u8 mask;
    s8 taken[4];
    s8 allowed[4];
    s32 slotValue;

    if (output == NULL) {
        D_800E0BCE[0] = 0;
        D_800E0BCE[1] = 0;
    }
    /* The menu entry stride and the new slot marker both use 10. */
    slotValue = 10;
    if (D_800AB694[D_8008FDD4[0x42] * slotValue] == 8 && D_800E0BEE) {
        mask = 0;
        count = 0;
        for (index = 0; index < 4; index++) taken[index] = 0;
        for (index = 0; index < 4; index++) {
            i = D_8008FE44[index];
            if (i >= 0) {
                taken[i] = 1;
                mask |= 1 << i;
                count++;
            }
        }
        mask = D_800BE740 & ~mask;
        if (count < 3 && mask != 0) {
            for (index = 0; index < 4; index++) {
                allowed[index] = 1;
                if (count == 1 && !(D_800BE740 & (1 << index))) allowed[index] = 0;
            }
            /* Shift from the end so source and destination may overlap. */
            if (output == NULL) {
                for (index = 16; index >= count * 2; index--) {
                    D_8008FE44[index] = D_8008FE44[index - count];
                    D_800E0C00[index] = D_800E0C00[index - count];
                }
                index = 0;
                for (i = count; index < 4 && i < count * 2; index++) {
                    if (!taken[index] && allowed[index]) {
                        D_8008FE44[i] = index;
                        D_800E0C00[i] = D_800E0C00[i - count];
                        D_800E0BCE[i - count] = i;
                        D_80087270[i] = slotValue;
                        i++;
                    }
                }
            } else {
                index = 0;
                for (i = 0; index < 4 && i < count; index++) {
                    if (!taken[index] && allowed[index]) {
                        output[i++] = index;
                    }
                }
            }
            return count;
        }
    }
    return 0;
}

extern s8 D_80087264;
extern s8 D_80087268;
extern s32 D_8008FD78;
extern s8 D_8008FD7C;
extern s8 D_8008FD88;
extern s8 D_8008FD9C;
extern s8 D_8008FE48[]; /* Roster slots 4 through 15. */
extern s8 D_8008FF37[];
extern s16 D_800AB77C[];
extern s16 D_800AB790[];
extern u8 D_800BEAC0;
extern s8 D_800D2130;
extern s16 D_800D2132;
extern s16 D_800E0AA0[];
extern u8 D_800E0AA8;
extern s8 D_800E0AA9;
extern s8 D_800E0AAA;
extern s8 D_800E0AB0[];
extern s8 D_800E0AD0[32];
extern s8 D_800E0BB8[16];
extern s8 D_800E0BD0;
extern s16 D_800E0C10[];
extern s32 D_800E0C18[];
extern s8 D_800E0C20;
extern u16 D_8008FDC0;
extern s8 D_8008FD70, D_800E0AC0[];
s32 func_150ADA20(void);

/* Apply the selected rules, assign characters and teams, then launch the match. */
void func_151E2834(void) {
    s32 index;
    s32 mask;
    s32 limit;
    s32 scene;
    s32 startSlot;
    s32 playerMask;
    s32 value;
    s8 *rules;
    s8 *roster;
    s8 *teams;
    rules = (D_8008FDD4[66] * 0xA) + D_800AB68C;
    if (D_800E0BE0[3] < 3) {
        D_800E0BE0[3] = 0;
    }
    /* Move the roster and team entries together when removing temporary slots. */
    if (D_8008FD9C != 0) {
        index = D_8008FD70;
        if (index) {
            limit = 16 - index;
            roster = D_8008FE44;
            teams = D_800E0C00;
            value = index + index;
            for (; index < limit; value++, index++) {
                D_8008FE44[index] = roster[value];
                teams[index] = D_800E0C00[value];
            }
        }
    }
    D_8008FD9C = 0;
    D_8008FD70 = 0;
    func_15017790();
    D_800BE3E4 = 0;
    bzero(D_8008FDD4 + 0x66, 0x30);
    bzero(D_8008FDD4 + 0x46, 0x20);
    bzero(D_800E0AD0, 0x20);
    D_800BEAC1 = 0;
    D_800BEAC0 = 0;
    D_800E0B94 = 0;
    D_8008FDA8 = -1;
    D_80084060[1] = 255;
    D_80084060[2] = 255;
    D_80084060[3] = 255;
    scene = (s32)(*(s16 *)((char *)(rules) + 0x2));
    D_8008FDC8 = rules[5] < 0;

    /* Apply the rule flags before setting up the four local controllers. */
    index = D_800AB754[rules[4]];
    D_8008FDC0 = D_800AB77C[rules[4]];
    D_8008FDBC = D_800AB790[rules[4]] | 1;
    if (index & 0x80000) {
        D_800D23A8 = D_800E0BE0[19];
    } else {
        D_800D23A8 = 0;
    }
    if (index & 8) {
        D_8008FD78 = D_800E0BE0[3] * 0xE10;
    } else {
        D_8008FD78 = 0;
    }
    if (index & 0x10000) {
        D_800E0BD0 = D_800E0BE0[16];
    } else {
        D_800E0BD0 = 2;
    }
    if ((index & 4) && (D_8008FD78 == 0)) {
        D_8008FDC0 = (u16)D_8008FDC0 | 2;
        D_8008FDBC = (u16)D_8008FDBC & 0xFFFE;
    }
    if (D_8008FDC0 & 0x80) {
        D_8008FDC0 |= 0x1000;
    }
    if ((index & 0x20000) && D_800E0BE0[17]) {
        D_8008FDC0 |= 0x20;
    }
    if ((D_8008FDC0 & 0x100) && D_8008FD78) {
        D_8008FDC0 &= 0xFEFF;
        D_8008FDC0 |= 0x200;
    }
    D_80087260 = D_800E0BE0[2];
    D_800D2130 = 3;
    D_80087264 = 0;
    D_800D2132 = 0;
    D_80087268 = D_800E0BE0[4];
    if (D_800E0BE0[3] >= 3) {
        D_80087260 = 0x63;
    }
    if (rules[8] == 8) {
        for (index = 0; index < 16; index++) D_80087270[index] = 8;
        D_8008FD70 = func_151E24F0(0);
    }
    /* The first four slots also supply local controller assignments. */
    playerMask = 1;
    D_8008FD88 = 1;
    value = D_8008FE44[1];
    if (value != -1) {
        playerMask = 3;
        D_80084060[1] = (s8)value;
        D_8008FD88 += 1;
    }
    index = 4; roster = D_8008FE48;
    mask = D_8008FE44[2];
    if (mask != -1) {
        playerMask |= 4;
        D_8008FD88 += 1;
        D_80084060[2] = (s8)mask;
    }
    value = D_8008FE44[3];
    if (value != -1) {
        playerMask |= 8;
        D_80084060[3] = (s8)value;
        D_8008FD88 += 1;
    }
    for (; index < 16; index++, roster++) {
        if (*roster != -1) {
            playerMask |= 1 << index;
            D_8008FD88 += 1;
        }
    }
    if (rules[8] != 8) {
        startSlot = 0;
        if (D_800E0B8C) {
            for (index = 0; D_8008FE44[index] >= 0 && index != 4; index++) {
                D_80087270[index] = D_800AB57C[D_800E0B90[index]].setup_id;
            }
            startSlot = index;
        } else {
            startSlot = 0;
        }
        for (index = startSlot; index < 16; index++) {
            D_80087270[index] = rules[8];
            value = D_8008FDD4[66];
            if (value == 7) {
                if (D_8008FE44[index] < -1) {
                    D_80087270[index] = 0xB;
                }
            } else {
                if (value == 2) {
                    if (D_800E0C00[index] == 0) {
                        D_80087270[index] = 0xB;
                    }
                } else if (8 == value) {
                    if (D_800E0C00[index] != 0) {
                        D_80087270[index] = 3;
                    } else {
                        D_80087270[index] = (func_150ADA20() & 0xF) + 0x11;
                    }
                } else if ((D_800E0C00[index] != 0) && (rules[8] == 4)) {
                    D_80087270[index] = 3;
                } else if ((D_8008FE44[index] < -1) && (rules[8] == 0xB)) {
                    D_80087270[index] = (index & 3) + 0xC;
                }
            }
        }
    }
    D_800E0B99 = 2;
    D_8008FD90 = 0;
    D_800E0AA8 = 0;
    /* Count human players and collect their team bits. */
    index = 0;
    D_8008FD8C = D_8008FD88;
    if (D_8008FD88 > 0) {
        do {
            if (D_8008FE44[index] >= 0) {
                D_8008FD90 += 1;
                D_800E0AA8 |= 1 << (s32)(D_800E0C00[index]);
            }
            index += 1;
        } while (index < D_8008FD88);
    }
    D_8008FD94 = D_8008FD90;
    D_800BE618 = D_8008FD8C;
    bzero(D_800E0BB8, 0x10);
    D_800E0AAA = -1;
    D_800E0AA9 = 4;
    for (index = 0; index < 16; index++) {
        D_800E0AB0[index] = -1;
        D_800E0AC0[index] = 0;
    }
    /* Reserve human teams and give CPU players the next unused team. */
    mask = 0;
    if (D_8008FDC8 != 0) {
        limit = 0;
        D_800E0AA9 = D_8008FD8C;
        for (index = 0; index < D_8008FD88; index++) {
            if (D_8008FE44[index] >= 0) {
                D_800E0C00[index] = D_8008FE44[index];
                mask |= 1 << D_800E0C00[index];
            } else {
                while (mask & (1 << limit)) {
                    limit++;
                }
                D_800E0C00[index] = limit;
                mask |= 1 << limit;
                limit++;
            }
        }
    }
    D_800E0C10[0] = -1;
    D_800E0C10[1] = -1;
    D_800E0C18[0] = -1;
    D_800E0C18[1] = -1;
    D_800E0AA0[0] = 0;
    D_800E0AA0[1] = 0;
    func_151E7EF8();
    D_800E0C20 = 0;
    D_800D2E40 = 0;
    D_8008FD7C = (s8)D_80087270[0];
    func_1501C730(6, scene, 0U, D_8008FF37[D_8008FD88], playerMask);
}

extern u8 D_8008FDB4, D_8008FF04, D_800DD2C0, D_800E0BD1;
extern s8 D_8008FF00, D_8008FDA8;
extern u8 D_800D18A8;
extern s16 D_8008FDAC;
extern s32 D_800BE9F4, D_800BE3E4;
s32 func_1509CF28(s32 resource, u32 *lastIndex);
s32 func_1509D08C(s32 resource, s32 index, s32 *first, s32 *second);
void func_1509D054(void);
void func_15017790(void);
void func_1509CC94(s32 resource);
void func_1509CDDC(s32 resource);
u16 func_1509CA30(s32 resource);
s32 func_1509CA50(s32 resource);
void func_15085710(s16 player, s16 command, s32 value);

/* Load the selected scene resources and publish its single-player transition. */
void func_151E30C4(void) {
    u32 lastIndex;
    s32 resource;
    s32 parameter = 0;

    if (D_8008FDB4 != 0) {
        resource = D_8008FDAC;
    } else {
        func_1509CF28(D_8008FF00, &lastIndex);
        func_1509D08C(D_8008FF00, D_8008FF04, &resource, &parameter);
        func_1509D054();
    }
    func_15017790();
    func_1509CC94(resource);
    func_1509CDDC(resource);
    D_800BE9F4 = func_1509CA30(resource);
    func_15085710(0, 9, parameter);
    D_800BE3E4 = parameter;
    D_800DD2C0 = func_1509CA50(resource);
    if (D_8008FDB4 == 2) {
        D_800DD2C0 = D_800E0BD1;
    }
    D_8008FD70 = 0;
    D_800D23A8 = 0;
    D_8008FDBC = 0;
    D_8008FDA8 = -1;
    D_800E0B94 = 0;
    D_800E0B99 = 1;
    D_8008FD8C = 1;
    D_8008FD90 = 1;
    /* Retail changes only the first representation byte of this word. */
    D_8008FD94 = 1;
    *(s8 *)&D_800BE618 = 1;
    D_80087260 = 3;
    if (D_800E9D00 & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270[0] = 0;
    D_800D18A8 = 0;
    *(s8 *)&D_800E0BB1 = 1;
    func_151E7EF8();
    D_800D2E40 = 1;
    func_1501C730(6, D_800BE9F4, func_1509CA50(resource), 0, 1);
}

/* Reset scene flags, submit the saved transition, then run the integrity check. */
void func_151E327C(void) {
    D_80087260 = 3;
    if (D_800E9D00 & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270[0] = 0;
    D_8008FD8C = 1;
    D_8008FD90 = 1;
    /* Retail changes only the first representation byte of this word. */
    D_8008FD94 = 1;
    D_8008FDBC = 0;
    *(s8 *)&D_800BE618 = 1;
    D_800D23A8 = 0;
    D_800E0B94 = 0;
    D_800D2E40 = 0;
    func_1501C730(6, D_800BE3DF, D_800BE3E0, 0, 1);
    D_800E0B99 = 1;
    *(s8 *)&D_800E0BB1 = 1;
    func_151E7EF8();
}

extern s8 D_800AB64C[], D_800E0A84;
extern s16 D_800E0A82;
extern char D_800AB89C[], D_800AB8A0[], D_800AB8A4[], D_800AB8A8[], D_800AB8AC[];
extern char D_800AB8B0[], D_800AB8B4[], D_800AB8B8[], D_800AB8BC[];
extern u8 D_800AB8C4[], D_800AB8C8[];
extern f32 D_800AB9E4, D_800AB9E8, D_800ABA1C, D_800ABA20, D_800ABA24, D_800ABA28;
f32 sinf(f32);
f32 func_150497E0(f32 *, s32, f32);

#define SETTING_KEYS (((TitleInputView *)D_8008FDD4)->actions[0])
#define SETTING_TEXT(index) ((char *)D_800E0BD8[index])

/* Draw the enabled settings, then apply directional input and advance the cursor. */
void func_151E3344(u32 mask, s32 carousel, s32 arrows, u8 opacity, s8 fade) {
    s32 count;
    s32 i;
    s32 x, y;
    s32 visible;
    s32 top;
    s32 cursor;
    s32 pad0;
    s32 forward;
    s32 pad1;
    s32 half;
    s32 rows;
    s32 spacing;
    s32 value;
    s32 kind;
    s32 highlight;
    s32 alpha;
    s32 next;
    f32 xs[14], ys[14];
    f32 fraction;
    s8 fadedValue;
    s32 oldIndex;
    s32 oldValue;
    s32 pad2[2];

    /* Both callers supply a nonempty mask. The carousel uses three wrap points. */
    count = 0;
    for (i = 0; i < 23; i++) {
        if (mask & (1 << i))
            count++;
    }
    half = count >> 1;
    if (arrows && D_8008FDE8 != 0.0f)
        SETTING_KEYS &= ~3;
    top = 70;
    if (carousel) {
        rows = half;
        if (count >= 4 && (count & 1))
            rows++;
        spacing = 130 / (rows + 1);
        if (count >= 4)
            spacing -= 5;

        /* Close the spline at both ends for the four-point interpolator. */
        for (i = 0; i < count; i++) {
            next = i + 1;
            ys[i + 1] = top;
            if (i == 0) {
                xs[next] = 148;
                top += spacing;
            } else if (i < half) {
                xs[next] = 222;
                top += spacing;
                if (i + 1 != half || (count & 1))
                    top += 16;
            } else if (i == half) {
                if (count & 1) {
                    xs[next] = 222;
                } else {
                    xs[next] = 148;
                    top -= spacing;
                }
            } else {
                xs[next] = 74;
                top -= spacing + 16;
            }
        }
        top = 70;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        fraction = sinf(D_8008FE38 * D_800AB9E4 - D_800AB9E8) * 0.5f + 0.5f;
        half = 0;
        for (i = 0; i < 23; i++) {
            if (i < D_8008FE34 && (mask & (1 << i)))
                half++;
        }
        if (half >= count)
            half = 0;
    }
    if (fade) {
        D_800E0A82 += 92;
        if (D_800E0A82 > 255)
            D_800E0A82 = 255;
        alpha = D_800E0A82;
        if (alpha < 0)
            alpha = -alpha;
        alpha = (opacity * alpha) >> 8;
        if (alpha >= 254)
            alpha = 255;
        if (D_800E0A82 < 0)
            fadedValue = D_800E0A84;
        else
            fadedValue = D_800E0BE0[D_8008FE34];
    } else {
        D_800E0A82 = 255;
        alpha = opacity;
    }

    highlight = 0;
    cursor = 0;
    visible = 0;
    for (i = 0; i < 23; i++) {
        kind = D_800AB64C[cursor + 1];
        if (mask & (1 << i)) {
            value = D_800E0BE0[i];
            if (i == D_8008FE34)
                highlight = visible;
            if (carousel) {
                x = func_150497E0(xs, half, fraction);
                y = func_150497E0(ys, half, fraction);
                if (--half < 0)
                    half += count;
            } else {
                x = 148;
                y = top;
                top += 34;
            }
            func_1504332C(255, 255, 255, alpha);
            func_150432FC(x, y);
            if (D_800AB64C[cursor] >= 0) {
                func_15042E3C(SETTING_TEXT(D_800AB64C[cursor]));
            } else if (D_800AB64C[cursor] < -1) {
                func_150432FC(x, y + 9);
                func_15042E3C(D_800AB89C, -D_800AB64C[cursor]);
                func_150432FC(x, y + 22);
            }
            if (i == D_8008FE34 && D_8008FE38 <= 0.0f) {
                func_1504332C(255, 255, 255, alpha);
                if (fade)
                    value = fadedValue;
            } else if (fade) {
                func_1504332C(255, 255, 255, opacity);
            } else {
                func_1504332C(255, 255, 255, opacity >> 2);
            }
            if (kind < 0) {
                if (kind < -1)
                    func_15042E3C(D_800AB8A0, value - kind);
            } else {
                switch (kind) {
                case 127:
                    func_15042E3C(SETTING_TEXT(value != 0));
                    break;
                case 126:
                    func_15042E3C(D_800AB8A4, value);
                    break;
                case 122:
                    if (value == 0)
                        func_15042E3C(D_800AB8A8, SETTING_TEXT(115));
                    else
                        func_15042E3C(D_800AB8AC, value);
                    break;
                case 123:
                    if (D_800E0BE3 >= 3)
                        func_15042E3C(D_800AB8B0, SETTING_TEXT(45));
                    else
                        func_15042E3C(D_800AB8B4, value);
                    break;
                case 124:
                    func_15042E3C(D_800AB8B8, value * 1000);
                    break;
                case 125:
                    if (value >= 3)
                        func_15042E3C(D_800AB8BC, value, SETTING_TEXT(114));
                    else
                        func_15042E3C(SETTING_TEXT(115));
                    break;
                default:
                    func_15042E3C(SETTING_TEXT(D_800AB64C[cursor + value + 1]));
                    break;
                }
            }
            visible++;
        }

        /* Only enumerated values carry additional string indices. */
        switch (kind) {
        case 122:
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
            cursor += 2;
            break;
        default:
            if (kind >= 0)
                cursor += D_8008FE84[i] + 2;
            else
                cursor += 2;
            break;
        }
        if (D_800E0BE0[i] < D_8008FE6C[i]) {
            D_800E0BE0[i] = D_8008FE6C[i];
            D_8008FDE0 = 1;
        }
        if (D_800E0BE0[i] > D_8008FE84[i]) {
            D_800E0BE0[i] = D_8008FE84[i];
            D_8008FDE0 = 1;
        }
    }
    /* The descriptor walk is complete. Reuse its cursor for the selected setting. */
    cursor = D_8008FE34;
    forward = 1;
    if (D_800E0A82 != 255)
        SETTING_KEYS = 0;
    oldIndex = cursor;
    oldValue = D_800E0BE0[cursor];
    if (D_8008FE38 <= 0.0f) {
        i = 0;
        if (carousel) {
            if (SETTING_KEYS & 1) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 2) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 8) {
                D_8008FE3C = D_800ABA1C;
            } else if (SETTING_KEYS & 4) {
                if (--cursor < 0)
                    cursor += 23;
                D_8008FE3C = D_800ABA20;
                forward = 0;
                D_8008FE38 = 1.0f;
            }
            if (i && cursor == 2)
                D_800E0BE0[3] = 2;
        } else {
            if (SETTING_KEYS & 4) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 8) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 2) {
                D_8008FE3C = 1.0f;
            } else if (SETTING_KEYS & 1) {
                if (--cursor < 0)
                    cursor += 23;
                D_8008FE38 = 0.0f;
                forward = 0;
            }
            if (i && cursor == 2)
                D_800E0BE0[3] = 2;
        }
        if (SETTING_KEYS & 15)
            func_10010F30(0x4FF, 18000, 64, 0, 0);
        if (D_800E0BE0[cursor] < D_8008FE6C[cursor]) {
            D_800E0BE0[cursor] = D_8008FE84[cursor];
            D_8008FDE0 = 1;
        }
        if (D_800E0BE0[cursor] > D_8008FE84[cursor]) {
            D_800E0BE0[cursor] = D_8008FE6C[cursor];
            D_8008FDE0 = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * D_800BE9E4;
    if (D_8008FE38 >= 1.0f) {
        if (++cursor >= 23)
            cursor -= 23;
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    } else if (D_8008FE38 <= 0.0f) {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    while (forward && !(mask & (1 << cursor))) {
        if (++cursor >= 23)
            cursor -= 23;
    }
    while (!forward && !(mask & (1 << cursor))) {
        if (--cursor < 0)
            cursor += 23;
    }
    if (cursor == oldIndex && oldValue != D_800E0BE0[cursor]) {
        D_800E0A82 = -255;
        D_800E0A84 = oldValue;
    }
    D_8008FE34 = cursor;
    /* The two arrow widths coincide even while the row changes. */
    if (arrows) {
        x = 100;
        y = 100;
        i = (x + D_8008FDE8 * (y - x)) * 0.5f;
        value = (70 + D_8008FDE4 * 34) + D_8008FDE8 * ((highlight - D_8008FDE4) * 34);
        i += 20.0f * sinf(D_8008FDE8 * D_800ABA24);
        func_1504332C(255, 255, 255, opacity);
        func_15042D94(i + 148, value, 1, D_800AB8C4, 26);
        func_15042D94(148 - i, value, 1, D_800AB8C8, 26);
        if (highlight != D_8008FDE4) {
            D_8008FDE8 += D_800ABA28 * D_800BE9E4;
            if (D_8008FDE8 >= 1.0f) {
                D_8008FDE4 = highlight;
                D_8008FDE8 = 0.0f;
            }
        }
    }
}
#undef SETTING_KEYS
#undef SETTING_TEXT



/* Consume the one-shot flag or advance the callback/audio transition state. */
void func_151E4264(void) {
    if (D_8008FD80 != 0) {
        D_8008FD80 = 0;
        return;
    }
    func_151E530C();
    if (((s16) D_800E0B9A != 0) || (D_800C35EA != 1)) {
        if ((D_800C35EA == 1) && (func_151F2CDC() == 1)) {
            func_151F2D6C(0, 0x2DE0);
        }
        D_800E0B94 = 7;
        D_800E0A88 = (s32)func_151E2834;
        D_8008FD74 = 8;
    }
}

typedef struct {
    s16 scene;
    s8 sequence;
    s8 alternateSequence;
} MenuSceneChoice20AE20;
extern s8 D_800AB692[];
extern MenuSceneChoice20AE20 D_800AB7A4[];

/* Start the selected menu scene, or use the fallback transition. */
void func_151E4314(void) {
    s32 choiceIndex;
    s32 sequence;
    MenuSceneChoice20AE20 *choice;

    choiceIndex = D_800AB692[D_8008FDD4[0x42] * 10];
    if (choiceIndex >= 0) {
        if (D_800E0C00[0]) {
            choice = &D_800AB7A4[choiceIndex];
            sequence = choice->alternateSequence;
        } else {
            choice = &D_800AB7A4[choiceIndex];
            sequence = choice->sequence;
        }
        func_1501D348(choice->scene, sequence, 0, 0, 0);
        D_8008FD80 = 1;
        D_800E0B94 = 5;
        D_8008FD8C = 1;
        D_8008FD90 = 1;
    } else {
        func_151E2834();
    }
}

extern char D_800AB8CC[], D_800AB8D0[], D_800AB8D4[], D_800AB8E0[], D_800AB8E4[], D_800AB8E8[], D_800AB8EC[],
    D_800AB8F0[], D_800AB8F4[], D_800AB8F8[], D_800AB8FC[], D_800AB900[], D_800AB904[];
extern s8 *D_8008FDD4, D_800AB693[], D_800AB691[], D_8008FE44[], D_8008FD88, D_800E0C00[], D_800E0AC0[],
    D_800E0BC8[], D_8008FF3C, D_800BE91A, D_8008FE2C, D_8008FD70;
extern s8 D_8008FD8C, D_8008FD90;
extern u8 **D_800E0BD8;
extern u8 D_8008FD80, D_800E0BDC, D_800C35EA, D_800E0B94, D_8008FD74, D_800C3C8C;
extern s32 D_800BE9E4, *D_800DBFF0, D_800E0C18[], D_800E0A90, D_800E0A88;
extern s16 D_8008FDCC, D_800E0C10[], D_800E0B9A;
typedef struct {
    s16 id;
    s8 first, second;
} ResultCue;
extern s16 D_800AB7BC[];
void func_151E2834(void), func_151E4E00(void);
void func_1504332C(u8, u8, u8, u8);
void func_150916B4(s32, s32, s32, s32);
void func_151E530C(void);
void func_151E557C(void);

/* Select the result sequence, draw standings and handle replay or exit. */
void func_151E43DC(void) {
    s32 index, rowY, value;
    s8 *teams, *characters;
    ResultCue *cue;
    s8 winners, axis;
    s8 sequence;
    s32 destination;
    s32 selection;
    if (D_8008FD80 == 1) {
        value = D_800AB693[D_8008FDD4[66] * 10];
        cue = ((ResultCue *)D_800AB7BC) + value;
        sequence = cue->first;
        if (D_8008FDD4[66] == 0) {
            selection = 1;
            for (index = 0; index < D_8008FD88; index++)
                if (D_8008FE44[index] >= 0 && D_800E0AC0[D_800E0C00[index]] == 1)
                    selection = 0;
            if (selection)
                sequence = cue->second;
        } else if (D_800E0AC0[0] != 1)
            sequence = cue->second;
        func_1501D348(cue->id, sequence, 0, 0, 0);
        D_8008FD80 = 0;
    } else {
        if (D_8008FDD4[66] != 11 && D_8008FDD4[66] != 12)
            func_151E530C();
        if (D_8008FD80 == 2 || D_8008FD80 == 3 || D_8008FD80 == 4) {
            D_8008FDCC += D_800BE9E4 * 4;
            if (D_8008FDCC > 255)
                D_8008FDCC = 255;
            D_800E0BDC = 255 - D_8008FDCC;
            func_1504332C(255, 255, 0, D_8008FDCC);
            func_15042D94(148, 20, 129, (u8 *)D_800AB8CC, 75);
            func_15042E3C(D_800AB8D0);
            func_1504332C(255, 255, 255, D_8008FDCC);
            func_150432FC(148, 50);
            if (D_8008FD80 == 4)
                D_800DBFF0[11] = 0x80000;
            if (D_800AB691[D_8008FDD4[66] * 10] < 0) {
                if (D_8008FDD4[66] == 11 || D_8008FDD4[66] == 12) {
                    for (rowY = 72, index = 0; index < D_8008FD88; index++)
                        if (D_8008FE44[index] >= 0) {
                            value = D_800E0AC0[index];

                            func_15042D94(88, rowY, 129, (u8 *)D_800AB8D4, D_800E0BD8[93 + value]);
                            func_150916B4(138, rowY, D_800E0C18[index], 128);
                            func_150916B4(188, rowY, D_800E0C10[index], 128);
                            func_15042D94(168, rowY, 128, (u8 *)D_800AB8E0);
                            func_15042D94(214, rowY, 128, (u8 *)D_800AB8E4);
                            rowY += 18;
                        }
                }
            } else {
                value = 0;
                for (index = 0; index < D_8008FD88; index++)
                    if (D_8008FE44[index] >= 0)
                        value++;
                winners = 0;
                for (selection = 0; selection < 4; selection++)
                    if (D_800E0AC0[selection] == 1)
                        winners++;
                winners = winners >= 2;
                if (winners)
                    func_15042D94(148, 50, 129, (u8 *)D_800AB8E8, 88);
                else if (value == 1) {
                    func_15042D94(118, 50, 129, (u8 *)D_800AB8EC, 82);
                    selection = D_800E0AC0[D_800E0C00[0]] == 1 ? 86 : 87;
                    func_15042D94(178, 50, 129, (u8 *)D_800AB8F0, selection);
                } else
                    for (index = 0; index < 4; index++)
                        if (D_800E0AC0[index] == 1) {
                            func_15042D94(113 - (D_800E0BC8[index] == 4 ? -12 : 0), 50, 129, (u8 *)D_800AB8F4,
                                          D_800E0BC8[index] + 76);
                            func_15042D94(183 + (D_800E0BC8[index] == 4 ? 21 : 0), 50, 129, (u8 *)D_800AB8F8,
                                          86);
                            index = 4;
                        }
            }

            /* Toggle only on a new horizontal threshold crossing. */
            teams = D_800E0C00;
            axis = D_800BE91A;
            if ((D_8008FF3C >= -30 && axis < -30) || (D_8008FF3C <= 30 && axis > 30)) {
                D_8008FE2C = 1 - D_8008FE2C;
                func_10010F30(1581, 18000, 64, 0, 0);
            }
            selection = D_8008FE2C;
            D_8008FF3C = axis;
            func_15042D94(83, 180, 1, (u8 *)D_800AB8FC, (selection == 0) + 33);
            func_15042D94(213, 180, 1, (u8 *)D_800AB900, (D_8008FE2C == 1) + 14);
            func_15042D94(148, 180, 1, (u8 *)D_800AB904, 26);
            if ((D_800E0B9A & 0x8000) || D_800E0A90 > 2400) {
                if (D_800C35EA == 1 && func_151F2CDC() == 1)
                    func_151F2D6C(0, 11744);
                if (D_800E0A90 > 2400)
                    D_8008FE2C = 1;
                D_800E0B94 = 7;
                if (!D_8008FE2C) {
                    /* With n temporary characters, copy [2n, 16) down to [n, 16-n). */
                    destination = D_8008FD70;
                    if (destination) {
                        selection = 16 - destination;
                        characters = D_8008FE44;
                        index = destination + destination;
                        for (; destination < selection; index++, destination++) {
                            D_8008FE44[destination] = characters[index];
                            D_800E0C00[destination] = teams[index];
                        }
                        D_8008FD70 = 0;
                    }
                    D_800E0A88 = (s32)func_151E2834;
                } else {
                    D_8008FDD4[63] = 4;
                    if (D_8008FD80 == 3)
                        D_800E0B94 = 3;
                    else
                        D_800E0A88 = (s32)func_151E4E00;
                }
                D_8008FD74 = 8;
                D_8008FD80 = 0;
                func_151E557C();
                D_8008FD8C = 1;
                D_8008FD90 = 1;
            }
        } else if (D_800E0B9A || D_800C3C8C == 2) {
            D_8008FDCC = 0;
            D_8008FD80 = 2;
        }
        *(u16 *)(D_8008FDD4 + 32) &= 0xffdf;
    }
}

extern u8 D_800E0A86;
extern s8 D_800AB68C[];
extern u16 D_8008FDC0;
extern s8 D_800E0AC0[], D_800E0AC1, D_800E0AC2, D_800E0AC3;
extern s16 D_800AB7BC[];
/* Resolve the selected menu action after checking the active player slots. */
void func_151E4BD8(void) {
    s8 *menu;
    s8 action;
    s8 multiplePlayers = 0;
    s32 sequence;

    D_8008FE2C = 0;
    D_800BEAC1 = 0;
    D_8008FDA4 = 0;
    menu = D_8008FDD4;
    D_800E0A90 = 0;
    action = D_800AB68C[menu[0x42] * 10 + 7];
    D_8008FDC0 &= 0xF369;
    if (D_800AB68C[menu[0x42] * 10 + 5] >= 0) {
        if (D_800E0AC0[0] == 1) multiplePlayers++;
        if (D_800E0AC1 == 1) multiplePlayers++;
        if (D_800E0AC2 == 1) multiplePlayers++;
        if (D_800E0AC3 == 1) multiplePlayers++;
        multiplePlayers = multiplePlayers >= 2;
    }
    if (action < 0 || multiplePlayers != 0) {
        if (action == -2 && (s8)D_800E0A86 == 0) {
            D_800E0B94 = 6;
            D_8008FD80 = 2;
            D_8008FDC0 = 0;
            return;
        }
        sequence = 29;
        if (multiplePlayers == 0) {
            D_800E0B94 = 3;
        } else {
            D_800E0B94 = 6;
            D_8008FD80 = 4;
        }
    } else {
        D_800E0B94 = 6;
        sequence = D_800AB7BC[action * 2];
        D_8008FD80 = 1;
    }
    D_800D2E40 = 0;
    func_1501C730(6, sequence, 0, 0, 1);
    func_151E557C();
    D_8008FD8C = 1;
    D_8008FD90 = 1;
}

void func_151E4DC4() {
    D_800E0B94 = 10;
}

void func_151E4DD8() {
    if (D_800E0B9A & 0x8020) {
        D_800E0B94 = 4;
    }
}

void func_151E4E00(void) {
    D_8008FDCC = 0;
    func_151E557C();
    D_800E0B94 = 3;
    D_8008FDA4 = 0;
    D_8008FD80 = 0;
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
}

void func_151E4E64(void) {
    func_151E530C();
    func_151E55A8();

    if (D_800E0A90 >= 0x4B1) {
        D_800E0B9A |= 0x8000;
    }
    if (D_800E0B9A != 0) {
        D_800E0B94 = 7;
        D_800E0A88 = (s32)func_151E4E00;
        D_8008FD74 = 8;
    }
}

extern f32 D_8008FDD0, D_800DDDC8, D_800DDDD8;
extern f32 D_800ABA2C, D_800ABA30, D_800ABA34;
/* Update the scene fade and dispatch its completion callback. */
void func_151E4EE8(void) {
    u8 alpha = D_800E0B96;
    D_8008FDD0 = 1.0f - ((f32)alpha / 255.0f);
    if (D_8008FD74 == 255) {
        if (D_800DDDC8 > D_800ABA2C) {
            D_800E0B96 = alpha + (u32)D_800BE9E4;
            alpha = D_800E0B96;
            if (alpha < 0x55) {
                D_800DDDD8 = D_800ABA30;
            } else {
                D_800DDDD8 = D_800ABA34;
            }
        }
        if (D_800DDDC8 < 1.0f || alpha < 0x6E) {
            return;
        }
    } else if (alpha != 255) {
        s32 next = (s32)(alpha + (u32)D_800BE9E4 * D_8008FD74);
        if (next >= 256) {
            next = 255;
        }
        D_800E0B96 = next;
        return;
    }
    D_800E0B96 = 255;
    D_8008FD74 = 8;
    D_8008FDD0 = 1.0f;
    ((void (*)(void))D_800E0A88)();
}

void func_151E5034(void) {
    ((StatusReset20AE20 *)D_8008FDD4)->unk0 = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk4 = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk2B = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk20 = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk3E = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk3F = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk41 = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk43 = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk44 = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk10 = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk2A = 0;
    ((StatusReset20AE20 *)D_8008FDD4)->unk14 = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk18 = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk1C = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unkC = 0.0f;
    ((StatusReset20AE20 *)D_8008FDD4)->unk8 = 0.0f;
}

void func_151E50C8(void) {
    s32 i;

    for (i = 0; i < 23; i++) { D_800E0BE0[i] = D_8008FE54[i]; }

    D_800E0A90 = 0;
    func_151E6BFC();

    if (D_8008FDD4 == NULL) {
        D_8008FDD4 = (s8 *)&D_800E0AF0;
        func_151E5034();

        if ((D_8008FDD4[0x3E] == 1) ^ 0) {
            D_8008FDD4[0x2C] = D_800AB570[D_8008FDD4[0x2C]];
        }
    }

    func_15017790();
    D_800E0B94 = 11;
    D_800D2E40 = 0;
    func_1501C730(6, 0x25, 0, 0, 1);
    D_800E0B95 = D_800E0B94;
}

extern s32 D_8003C8E0;
extern u8 D_800E0BDC;

extern void (*D_8008FDEC[])(void);
void func_15042D78(u8);
void func_151E6964(s32);

/* Run the live mode callback and account for time outside mode 7. */
void func_151E51EC(void) {
    u8 previous = D_800E0B94;

    D_8003C8E0 = 0x08000000;
    D_800E0BDC = 255;
    func_15042D78(0x81);
    D_800E0B9A = D_800BE930[0];
    if (D_8008FE28 != 0) {
        D_8008FE28--;
        D_800E0B9A = 0;
    }
    if (D_800E0B94 == 0) {
        func_151E6964(2);
    } else if (D_800E0B94 == 8) {
        func_151E6964(4);
    } else {
        func_151E6964(1);
    }
    D_8008FDEC[D_800E0B94]();
    if (D_800E0B94 != 7) {
        D_800E0A90 = (u32)D_800E0A90 + (u32)D_800BE9E4;
        if (D_800E0B94 != previous) {
            D_800E0B95 = previous;
            D_800E0A90 = 0;
        }
    }
    D_8003C8E0 = 0;
}

/* Decay the status intensity, then derive a replacement from an active record. */
void func_151E530C(void) {
    s32 intensity;
    s8 *record;

    if (D_800E0B94 != 2) {
        if (D_800E0B96 != 0) {
            intensity = (s32)((u32)D_800E0B96 - (u32)D_800BE9E4 * D_8008FD74);
            if (intensity < 0) {
                intensity = 0;
            }
            D_800E0B96 = intensity;
        }
        record = D_8008FDD4;
        if (record != NULL && record[0x2B] == 0 &&
            *(f32 *)(record + 0xC) > 0.0f && *(f32 *)(record + 8) > 0.5f) {
            intensity = (s32)((*(f32 *)(record + 8) - 0.5f) * 524.0f);
            if (intensity >= 256) {
                intensity = 255;
            }
            D_800E0B96 = intensity;
        }
    }
}

extern s8 D_800AB68C[];
extern u16 D_8008FDC0;
extern u8 D_800E0A86;

/* Prepare menu transition state and capture actor values. The full defer word
 * controls the immediate call, even when its stored low byte is zero. */
void func_151E53E8(s32 defer) {
    s32 index;

    D_800E0A90 = 0;
    D_8008FE2C = 0;
    D_80087270[0] = 0;
    if (D_800BE616 != 0) {
        D_800E0B94 = 7;
        D_8008FD74 = 8;
        if (D_800AB68C[D_8008FDD4[0x42] * 10 + 7] != -1) {
            D_8008FDD4[0x3F] = 4;
            D_800E0A88 = (s32)func_151E4BD8;
        } else {
            D_8008FDD4[0x3F] = 3;
            D_800E0A88 = (s32)func_151DDBA0;
        }
        for (index = 0; index < D_8008FD90; index++) {
            *(s16 *)((u8 *)D_8008FDD4 + index * 12 + 0x6C) = D_800CC2D0[index].unk31C->unk1AA;
        }
        D_8008FDC0 &= 0xE35F;
        D_800E0A86 = defer;
        if (D_800AB68C[D_8008FDD4[0x42] * 10 + 7] == -2) {
            if (defer == 0) {
                func_151E4BD8();
            } else {
                D_800E0A88 = (s32)func_151DDBA0;
                D_8008FDD4[0x3F] = 3;
            }
        }
    } else {
        D_800E0B94 = 4;
    }
}


void func_151E557C(void) {
    D_80084060[0] = 0;
    D_80084060[1] = 1;
    D_80084060[2] = 2;
    D_80084060[3] = 3;
}

void func_151E55A8(void) {
    s32 direction = D_800E0B98;
    s32 offset;
    s32 position;

    if (direction == 0) {
        offset = D_800BE9E4 << 3;
    } else {
        offset = (-D_800BE9E4) << 3;
    }

    position = D_800E0B97;
    position += offset;
    if (position >= 0x100) {
        position = 0x1FE - position;
        D_800E0B98 = direction ^ 1;
    } else if (position < 0) {
        position = -position;
        D_800E0B98 = direction ^ 1;
    }
    D_800E0B97 = position;
}

void func_151E562C(void) {
    if (D_800E0A8C != 0) {
        D_800E0A8C = 0;
    }
}

s32 func_151E564C() {
    return D_8008FDC8;
}

extern s8 D_800E0BB0, D_800E0BE6;
extern u16 D_800D18A0;
extern s32 D_80082FA0;
extern s8 *D_800872A0;
s32 func_150859AC(s16, s16);

#define ROUND_POINTS(i) (*(s16 *)(D_8008FDD4 + 0x46 + (i) * 2))
#define ROUND_TEAM(i) (*(u8 *)((u8 *)&D_800CC2D0[i] + 0x128))
#define ROUND_TIE(i) (D_800CC2D0[i].unk31C->unk1AA)

/* Refresh individual or team placements and latch the end-of-round result. */
s32 func_151E565C(void) {
    s32 i, j;
    s16 slot;
    s32 metric, team;
    s32 active, eligible;
    s32 bonus;
    s32 finished = 0;
    s32 scores[16];
    s32 limit;
    s16 points, rival, threshold;
    s8 mask;

    if (D_800E0C20) return 1;
    if (D_800E0BE0[3] >= 3 && D_8008FD78 <= 0) {
        D_800E0AAA = -1;
        finished = 1;
    }

    if (D_8008FDC8) {
        threshold = -1;
        for (i = 0; i < D_8008FD8C; i++) {
            if (D_800E0BE6 && ROUND_POINTS(i) >= D_800E0BE6) {
                finished = 1;
                threshold = D_800E0BE6;
            }
            if ((D_800D18A0 & (1 << i)) && D_800E0AB0[i] == -1) {
                D_800E0AB0[i] = D_800E0AA9--;
            }
        }
        D_800E0AAA = -1;
        if (*(s8 *)&D_800BE618 - D_8008FD70 < 2 || D_8008FD94 - D_8008FD70 <= 0) finished = 1;
        if (D_8008FDC0 & 0x80) {
            for (j = 0; j < D_8008FD90; j++) {
                if (D_800E0AB0[j] != -1) {
                    D_800E0AC0[j] = D_800E0AB0[j];
                } else if (D_800872A0[j * 0x84 + 0x2A] == 127) {
                    D_800E0AC0[j] = D_800872A0[j * 0x84 + 0x29];
                } else {
                    D_800E0AC0[j] = D_800872A0[j * 0x84 + 0x2A];
                }
            }
        } else {
            for (i = 0; i < D_8008FD90; i++) {
                if (D_80087270[i] == 10) continue;
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                    continue;
                }
                D_800E0AC0[i] = 1;
                points = ROUND_POINTS(i);
                if (points >= threshold) points += 1000;
                points -= ((s16 *)D_800E0AD0)[i];
                for (j = 0; j < D_8008FD8C; j++) {
                    if (j == i || D_800E0AB0[j] != -1 || D_80087270[j] == 10) continue;
                    rival = ROUND_POINTS(j);
                    if (rival >= threshold) rival += 1000;
                    rival -= ((s16 *)D_800E0AD0)[j];
                    if (points < rival) D_800E0AC0[i]++;
                    else if (points == rival) {
                        if (ROUND_TIE(j) < ROUND_TIE(i)) D_800E0AC0[i]++;
                        else if (ROUND_TIE(i) == ROUND_TIE(j) && j < i && j > D_80082FA0)
                            D_800E0AC0[i]++;
                    }
                }
            }
        }
        D_800E0C20 = finished;
        return finished;
    }

    for (i = 0; i < 16; i++) scores[i] = 0;
    for (i = 0; i < D_8008FD8C; i++) {
        team = ROUND_TEAM(i);
        scores[team] += ROUND_POINTS(i);
        slot = i;
        /* Query field 4 before field 3 to preserve the retail call order. */
        bonus = func_150859AC(slot, 4);
        scores[team + 4] = scores[team + 4] + func_150859AC(slot, 3) * 6 + bonus;
        scores[team + 8] = func_150859AC(team, 6);
        scores[team + 12] += ROUND_TIE(i);
    }
    metric = 8;
    limit = -1;
    switch (((u8 *)D_8008FDD4)[0x42]) {
    case 0:
        limit = D_800E0BE0[4];
        break;
    case 2:
    case 8:
    case 10:
        limit = D_800E0BE0[0x12];
        break;
    case 9:
        metric = D_800E0BE0[3] < 3 ? 4 : 0;
        break;
    }
    if (limit > 0) {
        for (i = 0; i < D_800E0BB0; i++) {
            if (scores[i + metric] >= limit) {
                finished = 1;
                D_800E0AAA = i;
            }
        }
    }
    func_150432FC(20, 20);
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0AB0[i] != -1) {
            D_800E0AC0[i] = D_800E0AB0[i];
            continue;
        }
        D_800E0AC0[i] = 1;
        for (j = 0; j < D_800E0BB0; j++) {
            if (j == i || D_800E0AB0[j] != -1) continue;
            if (scores[i + metric] < scores[j + metric]) D_800E0AC0[i]++;
            else if (scores[i + metric] == scores[j + metric]) {
                if (scores[i] < scores[j]) D_800E0AC0[i]++;
                else if (scores[i] == scores[j] && scores[j + 12] < scores[i + 12])
                    D_800E0AC0[i]++;
            }
        }
    }
    mask = 0;
    active = 0;
    for (i = 0; i < D_8008FD8C; i++) {
        if (D_80087270[i] == 10) continue;
        team = ROUND_TEAM(i);
        if (!(D_800D18A0 & (1 << i))) mask |= 1 << team;
    }
    eligible = 0;
    /* Count the four team bits and assign places to eliminated teams.
     * Keep the index explicit so IDO reuses the ranking loop registers. */
#define ROUND_COUNT_TEAM(index) { \
    i = (index); \
    if (mask & (1 << i)) { \
        active++; \
        if (D_800E0AA8 & (1 << i)) eligible++; \
    } else if (D_800E0AB0[i] == -1) { \
        D_800E0AB0[i] = D_800E0AA9--; \
    } \
}

    ROUND_COUNT_TEAM(0);
    ROUND_COUNT_TEAM(1);
    ROUND_COUNT_TEAM(2);
    ROUND_COUNT_TEAM(3);
#undef ROUND_COUNT_TEAM

    if (!eligible || active < 2) {
        finished = 1;
        D_800E0AAA = -1;
    }
    D_800E0C20 = finished;
    return finished;
}
#undef ROUND_POINTS
#undef ROUND_TEAM
#undef ROUND_TIE

s32 func_151E5F64(s32 arg0) {
    s8 temp_v1;

    if ((D_800BE616 != 0) || (D_800E0B94 != 0)) {
        temp_v1 = D_800E0C00[arg0];
        if (temp_v1 < 0) {
            temp_v1 = 0;
        }
        return temp_v1;
    }
    return arg0;
}

s32 func_151E5FAC(void) {
    if (D_800E0BEB != 0) {
        s8 temp_v1 = D_8008FD8C;

        if (temp_v1 >= 5) {
            return D_8008FD90;
        }
        return temp_v1;
    }
    return D_8008FD90;
}

s32 func_1000F568(s32, u32);
void func_10010558(u16, struct127 *, s32, s16, u16, s32);
void func_10010630(u16, struct127 *, s32, s16, u16);

#define HIT_STAT(i, offset) (*(s16 *)(D_8008FDD4 + (offset) + (i) * 12))

/* Credit a hit to the player or the owner of a projectile, then choose a voice line. */
void func_151E5FF4(struct127 *source, struct127 *target, s32 event) {
    struct127 *player = source;
    s32 slot;
    s32 attacker;
    s32 weapon;
    s32 sound;
    s32 delay;
    s32 variants;
    s32 choice; /* Projectile subtype for 0x80, random voice index for 0x3B. */
    s32 pad[2];
    s32 victim;
    s32 unused;

    slot = source - D_800CC2D0;
    attacker = slot;
    if (slot >= D_8008FD8C) {
        attacker = source->unk124 - 1;
        if (attacker >= 0) {
            player = &D_800CC2D0[attacker];
        }
    }
    if (attacker < 0 || attacker >= D_8008FD8C) {
        return;
    }
    /* Retail checks the resolved slot again before indexing the round tables. */
    if (attacker < D_8008FD8C) {
        victim = target - D_800CC2D0;
        D_800E0BB8[victim] = attacker | 0x80;
        if (attacker < D_8008FD90) {
            if (D_800E0C00[attacker] != D_800E0C00[victim]) {
                HIT_STAT(attacker, 0x66)++;
                if (event == 0x2E) {
                    HIT_STAT(attacker, 0x6A)++;
                }
            }
            if (target->health <= 0 && D_800E0C00[attacker] == D_800E0C00[victim] && event != 0x2D) {
                HIT_STAT(attacker, 0x70)++;
            }
        }
        if (target->health <= 0 && *(s16 *)(D_8008FDD4 + 0x46 + attacker * 2) < 9999 &&
            D_800E0C00[attacker] != D_800E0C00[victim]) {
            (*(s16 *)(D_8008FDD4 + 0x46 + attacker * 2))++;
            if (D_8008FDBC & 0x200) {
                func_15085710(D_800E0C00[attacker] != 0, 10, 1);
            }
        }
        if (victim < D_8008FD90) {
            HIT_STAT(victim, 0x6E)++;
        }
        if (player != target && target->unk31C != NULL && player->health != 0) {
            sound = 0;
            player->unk31C->pad98[0xAF - 0x98] = 0;
            delay = 0;
            variants = 0;
            if (event == 0x33) {
                if (target->unk31C->unk78 == 0x21 || target->unk31C->unk78 == 0x22) {
                    func_10010630(0x510, target, 25000, 300, 400);
                }
            } else if (player->id == 0x75 && target->health <= 0) {
                if (player->id == target->id) {
                    if (victim < D_8008FD90 && HIT_STAT(victim, 0x70) >= 4) {
                        sound = 0x665;
                        variants = 4;
                    }
                } else if (event == 0x34) {
                    if ((func_150ADA20() & 3) == 3) {
                        sound = 0x52A;
                    }
                } else {
                    sound = 0x4D1;
                    variants = 3;
                }
                if (sound) {
                    if (variants) {
                        sound = func_1000F568(sound, variants);
                    }
                    func_10010558(sound, player, 28000, 800, 3000, 0);
                }
            } else if (player->id == 0x80) {
                choice = -1;
                if (source != player && source->interaction_state == 4) {
                    choice = (u16)source->unk278;
                }
                if (player->id == target->id) {
                    if (victim < D_8008FD90 && HIT_STAT(victim, 0x70) >= 4) {
                        variants = 8;
                        sound = 0x65A;
                    }
                } else if (choice == 2) {
                    if (target->health <= 0 || (func_150ADA20() & 7) == 0) {
                        variants = 3;
                        sound = 0x571;
                    }
                } else if (((u8 *)target->unk31C)[0x1AC]) { /* Byte following the known control fields. */
                    if (event != 0x21 && (target->health <= 0 || (func_150ADA20() & 3) == 3)) {
                        variants = 4;
                        sound = 0x582;
                        delay = 30;
                    }
                } else if (event == 0x2E) {
                    delay = 30;
                    if (player->unk31C->unk78 == 0x23 && (func_150ADA20() & 3) == 0) {
                        sound = 0x587;
                    } else {
                        sound = 0x579;
                        variants = 3;
                    }
                } else if (event == 0x2F) {
                    if (func_150ADA20() & 1) {
                        sound = 0x588;
                        delay = 30;
                    }
                } else if (event == 0x2C) {
                    sound = 0x56D;
                    variants = 7;
                    delay = 60;
                } else if (event == 0x21 || event == 0x20 || event == 0x31) {
                    if (target->health <= 0 || (func_150ADA20() & 7) == 3) {
                        sound = 0x571;
                        variants = 3;
                        delay = 30;
                    }
                }
                if (sound) {
                    if (variants) {
                        sound = func_1000F568(sound, variants);
                    }
                    func_10010558(sound, player, 32000, 600, 2000, delay);
                }
            } else if (player->id == 0x3B) {
                weapon = -1;
                if (source != player && source->interaction_state == 4) {
                    weapon = (u16)source->unk278;
                }
                if (weapon == 2) {
                    if (target->health <= 0 || (func_150ADA20() & 7) == 7) {
                        sound = 0x538;
                        variants = 3;
                    }
                } else if (event == 0x2E) {
                    sound = 0x52F;
                    variants = 3;
                    delay = 30;
                } else if (event == 0x2C || event == 0x2F) {
                    sound = 0x540;
                    variants = 2;
                    delay = 60;
                } else if (event == 0x25 || event == 0x26) {
                    if (attacker & 1) {
                        if (target->health >= 2) {
                            sound = 0x55F - target->health;
                            delay = 30;
                        }
                    } else {
                        sound = 0x565 - target->health;
                        delay = 30;
                    }
                } else if (event == 0x21) {
                    if ((func_150ADA20() & 3) == 3) {
                        sound = 0x52C;
                        delay = 30;
                    }
                } else if (event == 0x20) {
                    choice = func_150ADA20() & 15;
                    if (choice) {
                        choice++;
                    }
                    if (choice < 4) {
                        sound = choice + 0x52B;
                        delay = 30;
                    }
                }
                if (sound) {
                    if (variants) {
                        sound = func_1000F568(sound, variants);
                    }
                    func_10010558(sound, player, 32000, 600, 2000, delay);
                }
            } else if (player->id == 0x88 && target->health <= 0) {
                if (event == 0x34) {
                    if ((func_150ADA20() & 3) == 3) {
                        sound = 0x52A;
                    }
                } else if (event == 0x21) {
                    sound = 0x41A;
                } else {
                    sound = 0x415;
                    delay = 30;
                    variants = 5;
                }
                if (sound) {
                    if (variants) {
                        sound = func_1000F568(sound, variants);
                    }
                    func_10010558(sound, player, 28000, 800, 3000, delay);
                }
            }
        }
    }
}

#undef HIT_STAT

extern u8 D_800BEAAB;
extern s8 D_800E0BEA;
extern u8 **D_800E0B88;
void func_10004074(void *);
void *func_1502B5C8(s32 *, u32, ...);
s32 allocate_memory(s32, s32, s32, s32);

/* Rebuild the text indices when the selection or resource group changes. */
void func_151E6964(s32 selection) {
    u8 *cursor;
    u8 *end;
    s32 count;
    s32 size;

    if (D_800E0BEA != D_800BEAAB) {
        D_800BEAAB = D_800E0BEA;
        D_800E0BD3 = 0;
    }
    if (selection != D_800E0BD3) {
        if (D_800E0BD4 != 0) {
            func_10004074((void *)D_800E0BD4);
            D_800E0BD4 = 0;
            if (D_8008FDD8 != 0) {
                func_10004074((void *)D_8008FDD8);
                func_10004074(D_800E0B88);
                func_10004074(D_800E0BD8);
                D_8008FDD8 = 0;
            }
        }
        D_800E0BD3 = selection;
        if (D_800E0BD3 != 0) {
            D_800E0BD4 = (s32)func_1502B5C8(&size, 3, 28, D_800BEAAB, selection - 1);
            cursor = (u8 *)D_800E0BD4;
            end = cursor + size;
            /* Each run of NULs ends at the next nonzero byte, including
             * the sentinel beyond the last string. */
            count = 0;
            do {
                while (*cursor != 0) cursor++;
                while (*cursor == 0) cursor++;
                count++;
            } while (cursor < end);
            /* The primary table reserves one additional pointer. */
            D_800E0BD8 = (u8 **)allocate_memory((count + 1) << 2, 1, 0, 0);
            cursor = (u8 *)D_800E0BD4;
            end = cursor + size;
            count = 0;
            do {
                D_800E0BD8[count++] = cursor;
                while (*cursor != 0) cursor++;
                while (*cursor == 0) cursor++;
            } while (cursor < end);

            if (selection == 1) {
                D_8008FDD8 = (s32)func_1502B5C8(&size, 3, 28, D_800BEAAB, 2);
                D_800E0B88 = (u8 **)allocate_memory(80 * sizeof(u8 *), 1, 0, 0);
                cursor = (u8 *)D_8008FDD8;
                for (count = 0; count < 80; count++) {
                    D_800E0B88[count] = cursor;
                    while (*cursor != 0) cursor++;
                    while (*cursor == 0) cursor++;
                }
            }
        }
    }
}

void func_151E6BFC(void) {
    D_800E0BD3 = 0;
    D_800E0BD4 = 0;
    D_8008FDD8 = 0;
}

typedef struct {
    f32 turn, turnSpeed, zoom, zoomSpeed, blend, dx, dy, dz;
    u16 buttons;
    u8 pad22[8];
    s8 reverse, index, choice, rawChoice;
    u8 pad2E[16];
    s8 page, pad3F[4], advance, queued;
} MenuOrbitState;
typedef struct {
    f32 x, y, z;
} MenuOrbitPoint;
typedef struct {
    u8 pad0[0x19c];
    f32 width, height, width2, height2;
    u8 pad1ac[0xf8];
    MenuOrbitPoint eye;
    u8 pad2b0[12];
    MenuOrbitPoint copy;
    u8 pad2c8[48];
    MenuOrbitPoint focus;
    u8 pad304[0x8c];
    f32 roll;
    u8 pad394[60];
    u8 *actor;
    u8 pad3d4[0x5cc];
} MenuOrbitCamera;
typedef struct {
    u16 enter, leave;
} MenuOrbitSounds;
typedef struct {
    u8 pad[9], links[5], tail[2];
} MenuOrbitNode;

extern MenuOrbitNode *D_800D2350;
extern MenuOrbitSounds D_800AB908[], D_800AB920[];
extern u8 D_8008FF40[], D_8008FF88[], D_8008FFB0[][6], D_800E0A97;
extern f32 D_8008FF48[], D_8008FF90[], D_8008FF60[], D_8008FDD0;
extern s8 D_8008FF78[], D_8008FF80[];
extern f32 D_800ABA64, D_800ABA68, D_800ABA6C, D_800ABA70, D_800ABA74, D_800ABA78, D_800ABA7C, D_800ABA80,
    D_800ABA84, D_800ABA88;
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086D48(s32);
void func_1000D96C(s32, s32, s32);
u8 *func_151149AC(u8);

#define ORBIT ((MenuOrbitState *)D_8008FDD4)
/* Follow the selected menu route and blend the camera across page changes. */
void func_151E6C1C(s32 player) {
    s32 pad[2]; /* Retail frame spacing. */
    s32 j, n, base, count;
    f32 *rates;
    f32 turnT, zoomT;
    MenuOrbitCamera *camera;
    f32 turn, zoom;
    f32 x[16], y[16], z[16];
    s8 path[16];
    u8 *keys;
    MenuOrbitSounds *sounds;
    u8 *actor, *other;
    MenuOrbitNode *node, *next;
    s32 segment;
    f32 ax, ay, az;
    f32 nx, ny, nz, ox, oy, oz, bx, by, bz;
    s32 k, change;
    s32 i;
    u8 key;
    camera = &((MenuOrbitCamera *)D_800DBFF0)[player];
    if (!ORBIT->page) {
        base = 0;
        count = 6;
        keys = D_8008FF40;
        rates = D_8008FF48;
        sounds = D_800AB908;
    } else {
        base = 16;
        count = 8;
        keys = D_8008FF88;
        rates = D_8008FF90;
        sounds = D_800AB920;
    }
    func_15086CBC(func_15086D48(base), &camera->focus.x, &camera->focus.y, &camera->focus.z);
    if (ORBIT->turnSpeed != 0.0f) {
        ORBIT->turn += ORBIT->turnSpeed * D_800BE9E4;
        if (ORBIT->turn <= 0.0f) {
            ORBIT->turn = 0.0f;
            ORBIT->turnSpeed = 0.0f;
        }
        if (ORBIT->turn >= 1.0f) {
            ORBIT->turn = 0.0f;
            ORBIT->turnSpeed = 0.0f;
            ORBIT->index++;
            if (ORBIT->index >= count)
                ORBIT->index -= count;
        }
    } else if (ORBIT->zoomSpeed != 0.0f || ORBIT->zoom != 0.0f) {
        if ((ORBIT->buttons & 0x20) && (!ORBIT->page || ORBIT->index)) {
            ORBIT->zoomSpeed = -rates[ORBIT->index];
            func_1000D96C(sounds[ORBIT->index].leave, D_800E0A97, 0);
            D_800E0A97 = sounds[ORBIT->index].leave;
        }
        if (ORBIT->reverse && ORBIT->page == 1 && !ORBIT->index) {
            if (ORBIT->buttons & 0x20)
                ORBIT->zoomSpeed = rates[ORBIT->index];
        } else if (ORBIT->buttons & 0x10)
            ORBIT->zoomSpeed = rates[ORBIT->index];
        ORBIT->zoom += ORBIT->zoomSpeed * D_800BE9E4;
        if (ORBIT->zoom >= 1.0f) {
            ORBIT->zoom = 1.0f;
            ORBIT->zoomSpeed = 0.0f;
        } else if (ORBIT->zoom < 0.0f) {
            ORBIT->zoom = 0.0f;
            ORBIT->zoomSpeed = 0.0f;
            if (!ORBIT->choice && ORBIT->page == 1 && ORBIT->queued) {
                ORBIT->advance = 1;
                ORBIT->queued = 0;
            }
        }
    } else if (ORBIT->buttons & 0x10) {
        ORBIT->zoomSpeed = rates[ORBIT->index];
        func_1000D96C(sounds[ORBIT->index].enter, D_800E0A97, 0);
        D_800E0A97 = sounds[ORBIT->index].enter;
    } else {
        if (ORBIT->buttons & 4) {
            ORBIT->index--;
            ORBIT->turn = 1.0f;
            ORBIT->turnSpeed = D_800ABA64;
            if (ORBIT->index < 0)
                ORBIT->index += count;
        }
        if ((ORBIT->buttons & 8) || ORBIT->advance)
            ORBIT->turnSpeed = D_800ABA68;
        ORBIT->advance = 0;
        if (ORBIT->index < 0)
            ORBIT->index += count;
        if (ORBIT->index >= count)
            ORBIT->index -= count;
    }
    zoom = ORBIT->zoom;
    turn = ORBIT->turn;
    if (!ORBIT->page)
        zoom *= 1.0f - D_8008FF60[ORBIT->choice] * D_8008FDD0;
    else if (ORBIT->choice)
        zoom *= D_800ABA6C;
    turnT = sinf(turn * D_800ABA70 - D_800ABA74) * 0.5f + 0.5f;
    zoomT = sinf(zoom * D_800ABA78 - D_800ABA7C) * 0.5f + 0.5f;
    if (!ORBIT->page) {
        for (k = 0; k < 2; k++) {
            key = D_8008FFB0[k][ORBIT->choice];
            if (key != 255) {
                actor = func_151149AC(key);
                if (actor) {
                    if (ORBIT->zoomSpeed > 0.0f || D_8008FDD0 < 1.0f) {
                        if (D_8008FF78[ORBIT->choice] < (s32)(zoom * 100.0f))
                            *(s32 *)(actor + 0x80) = 1;
                    } else if (ORBIT->zoomSpeed < 0.0f) {
                        if (D_8008FF80[ORBIT->choice] >= (s32)(zoom * 100.0f))
                            *(s32 *)(actor + 0x80) = 0;
                    }
                }
            }
        }
    }
    *(s32 *)(camera->actor + 0x25c) |= 0x200;
    *(f32 *)(camera->actor + 0x18) = 1000.0f;
    /* The route tables supply an acyclic chain with room for two endpoint samples. */
    if (zoom > 0.0f) {
        path[0] = func_15086D48(base);
        path[1] = func_15086D48(keys[ORBIT->index]);
        next = &D_800D2350[path[1]];
        n = 1;
        /* Follow the first valid link that does not lead back to the previous node. */
        while (next) {
            node = next;
            next = 0;
            for (i = 0; i < 5; i++) {
                if (node->links[i] != 255 && node->links[i] != path[n - 1]) {
                    n++;
                    path[n] = node->links[i];
                    next = &D_800D2350[node->links[i]];
                    i = 5;
                }
            }
        }
        n++;
        if (n >= 4) {
            zoomT *= n - 2.0f;
            segment = (s32)zoomT;
            turnT = zoomT - segment;
            if (segment >= n - 2) {
                segment--;
                turnT = 1.0f;
            }
            for (i = 1; i <= n; i++)
                func_15086CBC(path[i - 1], &x[i], &y[i], &z[i]);
            x[0] = x[1] - (x[2] - x[1]);
            y[0] = y[1] - (y[2] - y[1]);
            z[0] = z[1] - (z[2] - z[1]);
            /* Preserve the original subtraction and addition at the far end. */
            x[n + 1] = x[n] + (x[n - 1] - x[n]);
            y[n + 1] = y[n] + (y[n - 1] - y[n]);
            z[n + 1] = z[n] + (z[n - 1] - z[n]);
            camera->focus.x = func_150497E0(x, segment, turnT);
            camera->focus.y = func_150497E0(y, segment, turnT);
            camera->focus.z = func_150497E0(z, segment, turnT);
            camera->eye.x = func_150497E0(x, segment + 1, turnT);
            camera->eye.y = func_150497E0(y, segment + 1, turnT);
            camera->eye.z = func_150497E0(z, segment + 1, turnT);
        } else {
            func_15086CBC(path[0], &x[0], &y[0], &z[0]);
            func_15086CBC(path[1], &x[1], &y[1], &z[1]);
            if (n == 3)
                func_15086CBC(path[2], &x[2], &y[2], &z[2]);
            else {
                x[2] = x[1] + (x[1] - x[0]);
                y[2] = y[1] + (y[1] - y[0]);
                z[2] = z[1] + (z[1] - z[0]);
            }
            camera->focus.x = x[0] + (x[1] - x[0]) * zoomT;
            camera->focus.y = y[0] + (y[1] - y[0]) * zoomT;
            camera->focus.z = z[0] + (z[1] - z[0]) * zoomT;
            camera->eye.x = x[1] + (x[2] - x[1]) * zoomT;
            camera->eye.y = y[1] + (y[2] - y[1]) * zoomT;
            camera->eye.z = z[1] + (z[2] - z[1]) * zoomT;
        }
    } else {
        j = ORBIT->index - 1;
        if (j < 0)
            j += count;
        for (i = 0; i < 4; i++) {
            func_15086CBC(func_15086D48(keys[j]), &x[i], &y[i], &z[i]);
            j++;
            if (j >= count)
                j -= count;
        }
        camera->eye.x = func_150497E0(x, 0, turnT);
        camera->eye.y = func_150497E0(y, 0, turnT);
        camera->eye.z = func_150497E0(z, 0, turnT);
    }
    if (ORBIT->reverse) {
        ax = camera->focus.x - camera->eye.x;
        ay = camera->focus.y - camera->eye.y;
        az = camera->focus.z - camera->eye.z;
        camera->eye.x = camera->focus.x + ax;
        camera->eye.y = camera->focus.y + ay;
        camera->eye.z = camera->focus.z + az;
    }
    camera->eye.x += ORBIT->blend * ORBIT->dx;
    camera->eye.y += ORBIT->blend * ORBIT->dy;
    camera->eye.z += ORBIT->blend * ORBIT->dz;
    if (ORBIT->reverse != 3)
        ORBIT->blend *= D_800ABA80;
    else
        ORBIT->blend = -((0.25f - ORBIT->zoom) * 4.0f);
    if (ORBIT->page == 1) {
        change = 0;
        func_15086CBC(func_15086D48(base), &bx, &by, &bz);
        j = ORBIT->index;
        if (j >= count)
            j = 0;
        func_15086CBC(func_15086D48(keys[j]), &ox, &oy, &oz);
        ox -= bx;
        oy -= by;
        oz -= bz;
        if (ORBIT->reverse) {
            ox = -ox;
            oy = -oy;
            oz = -oz;
        }
        if (ORBIT->zoom == 0.0f && (ORBIT->buttons & 0x20) && ORBIT->blend < D_800ABA84 &&
            ORBIT->turnSpeed == 0.0f) {
            ORBIT->index = 0;
            if (ORBIT->rawChoice >= 2 && ORBIT->rawChoice < 7)
                ORBIT->reverse = 2;
            ORBIT->zoomSpeed = rates[ORBIT->index];
            change = 1;
            func_1000D96C(sounds[ORBIT->index].enter, D_800E0A97, 0);
            D_800E0A97 = sounds[ORBIT->index].enter;
        }
        if (ORBIT->zoom < 0.25f && ORBIT->reverse == 1) {
            ORBIT->index = 4;
            ORBIT->reverse = 0;
            change = 2;
        }
        if (ORBIT->zoom == 0.0f && ORBIT->reverse == 3) {
            ORBIT->index = 4;
            ORBIT->reverse = 0;
            ORBIT->blend = 0.0f;
        }
        if (change) {
            func_15086CBC(func_15086D48(keys[ORBIT->index]), &nx, &ny, &nz);
            nx -= bx;
            ny -= by;
            nz -= bz;
            if (ORBIT->reverse) {
                nx = -nx;
                ny = -ny;
                nz = -nz;
            }
            ORBIT->blend = 1.0f;
            ORBIT->dx = ox - nx;
            ORBIT->dy = oy - ny;
            ORBIT->dz = oz - nz;
        }
        if (change == 2) {
            ORBIT->blend = 0.0f;
            ORBIT->index = 0;
            ORBIT->reverse = 3;
        }
    }
    if (ORBIT->zoom >= 1.0f && !ORBIT->index) {
        ORBIT->page = 1 - ORBIT->page;
        ORBIT->zoom = D_800ABA88;
        if (ORBIT->page)
            ORBIT->zoomSpeed = -D_8008FF90[0];
        else
            ORBIT->zoomSpeed = -D_8008FF48[0];
        if (ORBIT->page)
            ORBIT->reverse = 1;
        else
            ORBIT->reverse = 0;
    }
    ORBIT->choice = ORBIT->index;
    if (ORBIT->turn > 0.5f)
        ORBIT->choice++;
    if (ORBIT->choice < 0)
        ORBIT->choice += count;
    if (ORBIT->choice >= count)
        ORBIT->choice -= count;
    ORBIT->rawChoice = ORBIT->choice;
    if (ORBIT->page == 1)
        ORBIT->choice = D_800AB570[ORBIT->choice];
    camera->copy.x = camera->eye.x;
    camera->copy.y = camera->eye.y;
    camera->copy.z = camera->eye.z;
    camera->eye = camera->copy;
    camera->roll = 0.0f;
    camera->width = camera->width2 = 20.0f;
    camera->height = camera->height2 = 15.0f;
    other = func_151149AC(0xf8);
    if (other)
        other[0x6e] = 1;
    actor = func_151149AC(0xf6);
    other = func_151149AC(0xf7);
    if (actor && other) {
        if (!ORBIT->page) {
            actor[0x6e] = 0;
            other[0x6e] = 1;
        } else {
            actor[0x6e] = 1;
            other[0x6e] = 0;
        }
    }
}
#undef ORBIT



extern u8 D_8008FFB0[][6];
extern f32 D_800ABA8C;
u8 *func_151149AC(u8);

/* Mark the two status-selected actors for mode 2, using live state after each lookup. */
void func_151E7DC0(void) {
    s32 index;
    u8 key;
    u8 *actor;

    if (*(f32 *)(D_8008FDD4 + 8) < D_800ABA8C && D_8008FDD4[0x3E] == 0) {
        return;
    }
    for (index = 0; index < 2; index++) {
        if (D_8008FDD4[0x3E] == 0) {
            key = D_8008FFB0[index][D_8008FDD4[0x2C]];
        } else {
            key = D_8008FFB0[index][0];
        }
        actor = func_151149AC(key);
        if (actor != NULL) {
            *(s32 *)(actor + 0x80) = 2;
        }
    }
}

void func_151E7E9C(void) {
    if (D_800E0BE9 == 2) {
        func_10017870(1);
        return;
    }
    if (D_800E0BE9 == 0) {
        func_10017870(2);
        return;
    }
    func_10017870(4);
}

void func_151E7EF8(void) {
    s32 *ptr;
    s32 *end;
    s32 checksum;

    func_151E7E9C();
    ptr = (s32 *) func_151DDC20;
    end = (s32 *) func_151DE7D4;
    checksum = 0;
    while (ptr < end) {
        checksum += *ptr;
        ptr++;
    }
    if (checksum != 0xBFC924E3) {
        *(s32 *) osSpTaskLoad = 0;
    }
}

/* Replace a roster slot using the mode-specific spawn position. */
void func_151E7F60(s32 slot_index, s32 entry_index) {
    s32 object_index;
    struct127 *object;
    u8 *descriptor;
    s32 descriptor_index;
    s32 object_id;
    s32 position_index;

    if (D_800E0BA0.slots[slot_index] != NULL) {
        func_15060F28(D_800E0BA0.slots[slot_index], 1);
    }

    descriptor_index = func_15083E0C((slot_index + 0x10) & 0xFF);
    descriptor = D_800D20FC + descriptor_index * 0x30;
    object_id = D_800AB57C[entry_index].object_id;
    position_index = slot_index;
    if (D_8008FDD4[0x2C] == 7) {
        position_index++;
    }

    descriptor[4] = object_id;
    *(s16 *)(descriptor + 6) = D_800AB940[position_index].x;
    *(s16 *)(descriptor + 8) = D_800AB940[position_index].y;
    *(s16 *)(descriptor + 8) += D_800AB57C[entry_index].y_offset;
    *(s16 *)(descriptor + 0xA) = D_800AB940[position_index].z;
    descriptor[0xC] = D_800AB940[position_index].unk6;
    if (object_id == 0x53) {
        descriptor[0xD] = 0x24;
    } else {
        descriptor[0xD] = 0xE;
    }

    object_index = func_15082A44(descriptor, descriptor_index, 0, 0, 0);
    if (object_index != 0) {
        object = &D_800CC2D0[object_index - 1];
        D_800E0BA0.slots[slot_index] = object;
        object->unk5 = 7;
        object->unk2F8 |= 3;
        object->xz_scale = object->y_scale = D_800AB57C[entry_index].scale;

        if ((object->id == 0) || (object->id == 0x80)) {
            object->unk31C = (struct126 *)allocate_memory(0x1C0, 1, 0, 0);
            bzero(object->unk31C, 0x1C0);
        }
        if (object_id == 0x3B) {
            *(u8 *)&object->pad68 = slot_index + 1;
        }
        func_15083384(object, (u8)D_800AB57C[entry_index].setup_id);
        func_1505E650(object, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}

void func_151E81EC(void) {
    D_800E0BA0.named.unkC = D_800E0BA0.named.unk8 = D_800E0BA0.named.unk0 = D_800E0BA0.named.unk4 = 0;
    D_8008FD84 = 0;
}

void func_151E8214(void) {
    if (D_800E0B94 != 8) {
        if (func_1517EFDC() == 0) {
            D_800E0A90 = 0;
        }

        if (D_800E0A90 >= 0xA1) {
            D_8008FDCC = 0;
            D_800E0B94 = 8;
            D_8008FD8C = 1;
            D_8008FD90 = 1;
            D_8008FDA4 = 0;
            D_800E0A80 = -2;
            D_800E0A90 = 0;
            D_800D2E43 = 1;
        }
    }
}

void func_151E82B8(void) {
    s32 index;
    s32 idle;

    idle = -1;
    func_151E530C();
    index = D_800E0A80;

    if (idle == index) {
        if (D_800E0A90 >= 0x79) {
            D_800E0B94 = 9;
            D_800E0A90 = 0;
            D_8008FDCC = 0xFF;
            D_800E0A80 = 0;
            func_1501C730(6, 0x1D, 0, 0, 1);
            return;
        }
    }

    if (index == -2) {
        D_800E0A80 = 0;
    }

    if (D_800E0A90 < 0x1BE) {
        return;
    }
    index = D_800E0A80;
    if (index < 0) {
        return;
    }

    while (D_800E0BD8[index][0] != 0x2A) {
        D_800E0A80 = index + 1;
        index = D_800E0A80;
    }
    D_800E0A80 = index + 1;
    if (D_800E0BD8[D_800E0A80][0] == 0x3D) {
        D_800E0A80 = -1;
    }
    D_800E0A90 = 0;
}

void func_151E83E8(void) {
    if (D_800E0A80 == 0) {
        D_800E0A80 = -1;
        func_1501D348(0x1D, 6, 0, 0, 0);
    }

    func_151E530C();
    if (func_1517EFDC() == 0) {
        D_800E0A90 = 0;
    }

    if (D_800E0A90 >= 0x65) {
        func_151E5034();
        D_8008FDA4 = 0;
        D_800E0B94 = 1;
        D_800E0A90 = 0;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
    }
}

extern u8 D_800E0A94, D_800E0A97, D_8008FE34, D_800BE9EC, D_800C3E78;
extern s8 D_8008FEF8;
extern f32 D_8008FDE8;
extern u8 D_800AB800[];
extern struct127 *D_800D154C;
u8 *func_15083E90(u8 selector);
s32 func_150ADA20(void);
void func_1001263C(s32, s32, s32);
s32 func_1507BB28(s32, s32);
void func_1000DE1C(s32, s32);
u16 func_1000EA94(s32);
void func_15007668(void);

/* Fade between the menu and the alternate panel, changing the actor animation at zero opacity. */
void func_151DF1BC(void) {
    s32 opacity;
    s32 animation;
    struct127 *actor;
    struct127 *volatile found;

    found = (struct127 *)func_15083E90(9);
    if (D_800E0A96 != -1) {
        opacity = D_800E0A95 - ((u32)D_800BE9E4 << 5);
        if (opacity <= 0) {
            opacity = 0;
            D_8008FEF8 = (D_8008FEF8 == 0);
            if (!D_8008FEF8) {
                animation = 14;
                func_1001263C(((u32)func_150ADA20() % 2) + 200, 32000, 64);
            } else {
                animation = 15;
                func_1001263C(((u32)func_150ADA20() % 3) + 190, 32000, 64);
            }
            actor = found;
            if (actor != NULL) {
                actor->unk232 = animation;
                D_800D154C = actor;
                D_800C3E78 = D_800D154C - D_800CC2D0;
                /* The animation ID slot now holds the resolved animation. */
                animation = func_1507BB28(0, actor->unk232);
                actor = found;
                actor->unk218 = (struct216 *)animation;
                actor->unk21C = 0;
                actor->pad201[0] = 20;
            }
            D_800E0A96 = -1;
        }
        *(u16 *)(D_8008FDD4 + 0x20) &= ~0x30;
    } else {
        opacity = D_800E0A95 + ((u32)D_800BE9E4 << 5);
        if (opacity > 255) {
            opacity = 255;
        }
    }
    D_800E0A95 = opacity;
    opacity = (D_800E0A94 * opacity) >> 8;
    if (opacity >= 254) {
        opacity = 255;
    }
    if (!D_8008FEF8) {
        func_151E3344(0x200200, 0, 1, (u8)opacity, 1);
        if (D_8008FE34 == 9 && (*(u16 *)(D_8008FDD4 + 0x20) & 0xC)) {
            func_151E7E9C();
            func_1000DE1C(D_800E0A97, 0);
            D_800E0A97 = func_1000EA94(D_800E0BE9);
        }
        if ((*(u16 *)(D_8008FDD4 + 0x20) & 0x10) && D_8008FE34 == 21 && D_8008FDE8 == 0.0f) {
            D_800E0A96 = 1;
            *(u16 *)(D_8008FDD4 + 0x20) &= ~0x30;
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
            func_15007668();
        }
    }
    if (found != NULL) {
        if (func_151F2CDC() == 1) {
            actor = found;
            if (!actor->unk1FF) {
                actor->unk1FF = 1;
            }
        } else {
            actor = found;
            actor->unk1FF = 0;
        }
    }
    if (D_8008FEF8) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) D_800E0A96 = 1;
        *(u16 *)(D_8008FDD4 + 0x20) &= ~0x20;
        if (D_8008FEF8) {
            func_1504332C(255, 0, 0, opacity);
            func_15042D94(148, 20, 129, (u8 *)D_800AB800, 16);
        }
        D_800BE9EC = 0;
        if (D_800E9D00 & 0x400000) D_800BE9EC = 1;
        if (D_800E9D00 & 0x800000) D_800BE9EC = 2;
    }
}
