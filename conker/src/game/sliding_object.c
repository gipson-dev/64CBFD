#include <ultra64.h>

extern u8 *D_800DBEF4;
extern u8 D_800C35EA;
s32 func_15022B08(s32 recordIndex, s32 category);
void func_100111C8(u16);
void func_15114D24(void *, s32, s32, s16, s16, s32);
void func_1511F990(u8 *record, s32 action);
extern f32 D_800A31B8;

/* Move a sliding object between its saved origin and its configured endpoint. */
void func_1511B07C(u8 *actor) {
    f32 speed;
    f32 limit = 7.0f;
    s32 phaseOrStep;
    s32 pattern;
    s32 x;
    s32 z;
    s32 pad; /* Keep the retail stack slot for the sound request. */
    s32 xFirst = 0;
    s32 zFirst = 0;
    s32 sound = 0;

    if (D_800C35EA == 1 && func_15022B08((actor - D_800DBEF4) / 0xA0, 0)) {
        return;
    }
    if (!*(s32 *)(actor + 0x7C)) {
        *(s32 *)(actor + 0x7C) = *(s16 *)(actor + 0x10) | 0x80000000;
        *(s32 *)(actor + 0x80) = *(s16 *)(actor + 0x14);
    }
    x = (s16)*(s32 *)(actor + 0x7C);
    z = *(s32 *)(actor + 0x80);
    pattern = *(s32 *)(actor + 0x3C) & 0x3FF;
    if (pattern >= 4 && pattern < 7) {
        func_1511F990(actor, 1);
    }
    phaseOrStep = actor[0x73] & 3;
    if (phaseOrStep == 3 || phaseOrStep == 2) {
        switch (pattern) {
            case 0:
                x = -69;
                z = -120;
                if (phaseOrStep == 2) sound = 78;
                xFirst = 1;
                break;
            case 1:
                x = -69;
                z = 120;
                xFirst = 1;
                break;
            case 2:
                x = 100;
                if (phaseOrStep == 2) sound = 78;
                break;
            case 3:
                x = 0;
                break;
            case 4:
                limit = 15.0f;
                x = 270;
                z = -1878;
                zFirst = 1;
                if (phaseOrStep == 2) sound = 78;
                break;
            case 5:
                z = 140;
                if (phaseOrStep == 2) sound = 1217;
                break;
            case 6:
                z = -140;
                break;
            case 7:
                limit = 15.0f;
                x = -4100;
                z = 422;
                xFirst = 1;
                if (phaseOrStep == 2) sound = 78;
                break;
        }
    } else {
        switch (pattern) {
            case 4:
                limit = 15.0f;
                xFirst = 1;
                if (phaseOrStep == 1) sound = 78;
                break;
            case 7:
                limit = 15.0f;
                zFirst = 1;
                if (phaseOrStep == 1) sound = 78;
                break;
        }
    }
    if (sound) {
        func_15114D24(actor, sound, 32000, 100, 2500, 1);
    }
    speed = *(f32 *)(actor + 0x84);
    if (phaseOrStep == 0 || phaseOrStep == 3) {
        speed = 0.0f;
        *(s16 *)(actor + 0x10) = x;
        *(s16 *)(actor + 0x14) = z;
    }
    if (speed < limit) {
        speed += (limit - speed) * D_800A31B8;
    }
    /* Once an axis is selected the phase is dead, so reuse its slot for the step. */
    if ((xFirst || z == *(s16 *)(actor + 0x14)) && x != *(s16 *)(actor + 0x10) &&
        (!zFirst || z == *(s16 *)(actor + 0x14))) {
        phaseOrStep = x - *(s16 *)(actor + 0x10);
        if (phaseOrStep < -speed) {
            phaseOrStep = -speed;
        } else if (phaseOrStep > speed) {
            phaseOrStep = speed;
        }
        *(s16 *)(actor + 0x10) += phaseOrStep;
        if (x == *(s16 *)(actor + 0x10)) {
            speed = 0.0f;
            if (pattern == 0) {
                func_15114D24(actor, 78, 32000, 100, 2500, 1);
            }
        }
    } else if (z != *(s16 *)(actor + 0x14)) {
        phaseOrStep = z - *(s16 *)(actor + 0x14);
        if (phaseOrStep < -speed) {
            phaseOrStep = -speed;
        } else if (phaseOrStep > speed) {
            phaseOrStep = speed;
        }
        *(s16 *)(actor + 0x14) += phaseOrStep;
    } else if (phaseOrStep == 2 || phaseOrStep == 1) {
        if (phaseOrStep == 2) {
            phaseOrStep = 3;
        } else {
            phaseOrStep = 0;
        }
        actor[0x73] &= ~3;
        actor[0x73] |= phaseOrStep;
        if (*(u16 *)(actor + 0x74)) {
            func_100111C8(*(u16 *)(actor + 0x74));
            *(u16 *)(actor + 0x74) = 0;
            func_15114D24(actor, 1224, 32000, 100, 2500, 1);
        }
    }
    *(f32 *)(actor + 0x84) = speed;
}
