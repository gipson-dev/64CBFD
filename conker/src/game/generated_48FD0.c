#include <ultra64.h>
#include "structs.h"
extern u8 D_80084064;
extern u64 D_8002BD10;
extern OSTimer D_800BE6E0;
extern OSMesgQueue D_8003B218;
extern u8 D_800BE93C[];
extern u8 D_80084060[];

/* Controller polling and Rumble Pak support. */

void func_1501BB20(void) {
    if (D_80084064 != 0) {
        osSetTimer(&D_800BE6E0, (25 * D_8002BD10) / 1000000, 0,
            &D_8003B218, (OSMesg)6);
        D_80084064 = 0;
    }
}

extern u16 D_800BE700[], D_800BE708[], D_800BE710[], D_800BE718[], D_800BE720[], D_800BE930[];
extern OSContPad D_800BE748[], D_800BE918[];
extern struct14 D_800BE730;
extern u8 D_800BE740, D_800E0B94, D_800E0B95;
extern s8 D_8008FD90;
extern s32 D_800BE9F0;
extern OSMesgQueue D_800BE900;
extern OSMesg D_800BE990;
void func_1501C57C(void);
void func_151DD8C0(void);

#define FILTER_AXIS(x) (((x) < 0 ? -(x) : (x)) > 7 ? (x) - ((x) < 0 ? -1 : 1) * 7 : 0)

/* Read physical pads, map them to player slots, and track new button presses
 * separately before and after the recorded-input override. */
s32 func_1501BBB8(void) {
    s32 i, j;
    s32 playback;
    s8 count;
    /* Keep the post-playback mask separate from the physical snapshot. */
    u16 buttons;
    OSContPad pads[4];

    for (i = 0; i < 4; i++) {
        D_800BE718[i] = D_800BE748[i].button;
    }
    osRecvMesg(&D_800BE900, &D_800BE990, OS_MESG_BLOCK);
    osContGetReadData(pads);
    func_1501C57C();
    D_80084064 = 1;
    D_800BE740 = 0;
    for (i = 0; i < 4; i++) {
        if (pads[i].errno) {
            pads[i].button = 0;
            pads[i].stick_x = 0;
            pads[i].stick_y = 0;
        } else {
            D_800BE740 |= 1 << i;
        }
    }
    if (D_800BE9F0 != 0x1D) {
        count = D_8008FD90;
    } else {
        count = 4;
    }
    /* Consume pending buttons once, even when ports are mapped twice. */
    for (j = 0; j < 4; j++) {
        i = D_80084060[j];
        if (i < 4 && j < count) {
            D_800BE748[j].button = pads[i].button;
            D_800BE748[j].stick_x = pads[i].stick_x;
            D_800BE748[j].stick_y = pads[i].stick_y;
            D_800BE748[j].button |= D_800BE720[i];
            D_800BE720[i] = 0;
        } else {
            D_800BE748[j].button = 0;
            D_800BE748[j].stick_x = 0;
            D_800BE748[j].stick_y = 0;
        }
    }
    /* Save filtered physical input before recorded playback replaces slot zero. */
    for (i = 0; i < 4; i++) {
        u16 physicalButtons;
        D_800BE930[i] = (physicalButtons = D_800BE748[i].button) & ~D_800BE708[i];
        D_800BE708[i] = D_800BE918[i].button = (s32)physicalButtons;
        D_800BE918[i].stick_x = FILTER_AXIS(D_800BE748[i].stick_x);
        D_800BE918[i].stick_y = FILTER_AXIS(D_800BE748[i].stick_y);
    }

    if (D_800E0B94 == 2 || D_800E0B95 == 2) {
        playback = 1;
        func_151DD8C0();
    } else {
        playback = 0;
    }
    for (i = 0; i < 4; i++) {
        buttons = D_800BE748[i].button;
        D_800BE710[i] = ~D_800BE700[i] & buttons;
        D_800BE700[i] = (s32)buttons;
        if (!playback) {
            D_800BE748[i].stick_x = FILTER_AXIS(D_800BE748[i].stick_x);
            D_800BE748[i].stick_y = FILTER_AXIS(D_800BE748[i].stick_y);
        }
    }
    return (s32)&D_800BE730;
}

#undef FILTER_AXIS

extern u8 D_800BE938, D_800BE940[], D_800BE944[], D_800BE948[];
extern f32 D_800BE950[], D_800BE960[], D_800BE970[], D_800BE980[], D_800BE9A4;
extern f32 D_80096960;
void func_1501C0F0(u8, f32, f32);

/* Convert a rumble level to motor on and off times. */
void func_1501C010(u8 player, u8 level) {
    f32 onTime;
    f32 offTime;
    f32 amount;

    if (level > 8) {
        level = 8;
    }
    if (level == 8) {
        onTime = 20.0f;
        offTime = 0.0f;
    } else if (level == 0) {
        onTime = 0.0f;
        offTime = 99.0f;
    } else {
        amount = ((f32)level - 1.0f) * D_80096960 * 5.0f;
        onTime = amount + 2.0f;
        offTime = 7.0f - amount;
    }
    func_1501C0F0(player, onTime, offTime);
}

/* Restart the cycle only for a mapped controller with a detected motor. */
void func_1501C0F0(u8 player, f32 onTime, f32 offTime) {
    u8 port = D_80084060[player];

    if (port < 4 && D_800BE944[port]) {
        D_800BE93C[port] = 1;
        D_800BE950[port] = 0.0f;
        D_800BE960[port] = onTime;
        D_800BE970[port] = offTime;
        D_800BE980[port] = onTime + offTime;
    }
}

void func_1501C17C(arg0)
u8 arg0;
{
    u8 idx = D_80084060[arg0];

    if (idx < 4) {
        D_800BE93C[idx] = 0;
    }
}

extern OSMesgQueue D_800BE900;
extern struct156 D_800BE760[];
extern u8 D_800BEAC0, D_800BEAC1, D_800BEAC2, D_800BEAC3, D_800E0A00;
s32 _MakeMotorData(OSMesgQueue *, OSPfs *, s32);
#undef osMotorStart
#undef osMotorStop
s32 osMotorStart(OSPfs *);
s32 osMotorStop(OSPfs *);

/* Probe each Rumble Pak on request and drive the motor on pulse transitions. */
void func_1501C1B0(void) {
    s32 i;
    s32 on;

    for (i = 0; i < 4; i++) {
        if (D_800BE938) {
            if (!_MakeMotorData(&D_800BE900, (OSPfs *)&D_800BE760[i], i)) {
                if (!D_800BE944[i]) {
                    D_800BE944[i] = 1;
                    D_800BE93C[i] = 0;
                    D_800BE940[i] = 0;
                    D_800BE948[i] = 0;
                    D_800BE950[i] = 0.0f;
                    D_800BE960[i] = 1.0f;
                    D_800BE970[i] = 1.0f;
                    D_800BE980[i] = 2.0f;
                    osMotorStop((OSPfs *)&D_800BE760[i]);
                }
            } else {
                D_800BE944[i] = 0;
            }
        }
        if (D_800BE944[i]) {
            if (D_800BEAC3 || D_800E0A00) {
                _MakeMotorData(&D_800BE900, (OSPfs *)&D_800BE760[i], i);
                osMotorStop((OSPfs *)&D_800BE760[i]);
                D_800BE948[i] = 0;
                D_800BE93C[i] = 0;
            }
            if (!D_800BEAC1 && !D_800BEAC0 && !D_800BEAC2 && !D_800BEAC3 && !D_800E0A00) {
                switch (D_800BE93C[i]) {
                case 0:
                    if (D_800BE940[i] == 1) {
                        _MakeMotorData(&D_800BE900, (OSPfs *)&D_800BE760[i], i);
                        osMotorStop((OSPfs *)&D_800BE760[i]);
                        D_800BE948[i] = 0;
                    }
                    break;
                case 1:
                    D_800BE950[i] += D_800BE9A4;
                    while (D_800BE950[i] > D_800BE980[i]) {
                        D_800BE950[i] -= D_800BE980[i];
                    }
                    if (D_800BE950[i] >= D_800BE960[i]) {
                        on = 0;
                    } else {
                        on = 1;
                    }
                    if (on) {
                        if (!D_800BE948[i]) {
                            osMotorStart((OSPfs *)&D_800BE760[i]);
                        }
                    } else if (D_800BE948[i] == 1) {
                        osMotorStop((OSPfs *)&D_800BE760[i]);
                    }
                    D_800BE948[i] = on;
                    break;
                }
            }
            D_800BE940[i] = D_800BE93C[i];
        }
    }
    D_800BE938 = 0;
    D_800BEAC3 = 0;
    D_800E0A00 = 0;
}

void func_1501C53C(void) {
    s32 i = 0;

    do {
        func_1501C17C(i & 0xFF);
        i += 1;
        i = i & 0xFF;
    } while (i < 4);
}

extern s8 D_80082BB4, D_800BE3EC;
extern u8 D_80084068;
extern OSMesgQueue D_800BE900;
extern u8 *D_800BE3F0;
s32 func_151DCFD8(s32);
s32 func_151DD460(OSMesgQueue *);
void func_150064E0(void);
void func_15006590(s32 page);
void func_15006BEC(s32);
void func_1500707C(s32);
void func_15007168(void);
void func_1500727C(void);
void func_15007360(void);
void func_15007440(void);
void func_15007558(void);
void func_10004074(void *);

/* Poll EEPROM work, dispatch a pending request and release its staging buffer. */
void func_1501C57C(void) {
    s32 delay;
    func_151DCFD8(0);
    if (D_80082BB4 != 0) {
        if (D_80084068 != EEPROM_TYPE_16K) {
            D_80084068 = func_151DD460(&D_800BE900);
        }
        if (D_80084068 != EEPROM_TYPE_16K) {
            switch (D_80082BB4) {
                case 1: break;
                case 2: break;
                case 3: break;
                case 4: break;
                case 5: break;
                case 6: break;
                case 7: break;
            }
            delay = 19;
            while (1) {
                if (delay <= 0) break;
                delay--;
            }
            if (D_80082BB4 == 1) {
                func_150064E0();
            } else if (D_80082BB4 == 4) {
                func_15007168();
            }
            D_80082BB4 = 0;
            /* Keep the fallback exit separate so IDO restores ra in the branch delay slot. */
            goto fallbackDone;
fallbackDone:
            return;
        } else {
            switch (D_80082BB4) {
                case 1: func_15006590(D_800BE3EC); break;
                case 2: func_15006BEC(D_800BE3EC); break;
                case 3: func_1500707C(D_800BE3EC); break;
                case 4: func_1500727C(); break;
                case 5: func_15007360(); break;
                case 6: func_15007440(); break;
                case 7: func_15007558(); break;
            }
            D_80082BB4 = 0;
            if (D_800BE3F0 != NULL) {
                func_10004074(D_800BE3F0 - 8);
                D_800BE3F0 = NULL;
            }
        }
    }
}

