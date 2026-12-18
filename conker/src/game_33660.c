#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void func_150061B0(void) {
    osCreateMesgQueue(&D_800BE900, &D_800BE2D0, 8);
    osSetEventMesg(OS_EVENT_SI, &D_800BE900, D_800BE9E0);
    D_800BE730.unk0 = &D_800BE748;
    D_800BE730.unk4 = &D_800BE74E;
    D_800BE730.unk8 = &D_800BE754;
    D_800BE730.unkC = &D_800BE75A;
    func_15007644();
}

/* The retail SDK calls the standalone motor stop routine. */
#undef osMotorStop
extern s32 osMotorStop(OSPfs *);
extern OSContStatus D_800BE2C0[];
extern s32 D_800BE72C;
extern u8 D_800BE740;
extern s32 _MakeMotorData(OSMesgQueue *, OSPfs *, s32);

/* Reset all four ports, count responsive controllers and probe attached accessories. */
void func_15006234(void) {
    s32 i;
    s32 result;
    u8 connected;

    while (osContInit(&D_800BE900, &connected, D_800BE2C0) != 0) {
    }

    D_800BE72C = 0;
    for (i = 0; i < 4; i++) {
        D_800BE944[i] = 0;
        D_800BE93C[i] = 0;
        D_800BE940[i] = 0;
        D_800BE948[i] = 0;
        D_800BE950[i] = 0.0f;
        D_800BE960[i] = 1.0f;
        D_800BE970[i] = 1.0f;
        D_800BE980[i] = D_800BE960[i] + D_800BE970[i];
        D_800BE720[i] = 0;

        if ((connected & (1 << i)) && !(D_800BE2C0[i].errno & CONT_NO_RESPONSE_ERROR)) {
            D_800BE740 |= 1 << i;
            D_800BE72C++;
            if ((D_800BE2C0[i].type & CONT_JOYPORT) && (D_800BE2C0[i].status & CONT_CARD_ON)) {
                result = osPfsInit(&D_800BE900, (OSPfs *)&D_800BE760[i], i);
                /* Only probe for a motor when the accessory fails the Pak ID or device check. */
                if ((result == PFS_ERR_ID_FATAL || result == PFS_ERR_DEVICE) &&
                    !_MakeMotorData(&D_800BE900, (OSPfs *)&D_800BE760[i], i)) {
                    D_800BE944[i] = 1;
                    osMotorStop((OSPfs *)&D_800BE760[i]);
                }
            }
        }
    }
    D_8002AAE4 = 1;
}
