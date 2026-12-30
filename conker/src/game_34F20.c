#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void func_150000B0(void);
void func_150039E0(s32 scene, s32 unused);
void func_15013000(void);
void func_1501D044(s32 slot);
void func_1501D348(s32 scene, s32 sequence, s32 slot, s32 hook, s32 parameter);


void func_15007A70(s16 arg0, s16 arg1, s16 arg2) {

    D_800BE9B4 = 2;
    func_1503FB08();
    D_800BE9F0 = D_800BE9F4 = arg2;

    func_15172C50(D_800DD2C0);
    func_15008230();
    func_15005270();
    func_15017300(arg0, arg1);

    func_15015F40(D_80087280[D_800D2138], arg2);
    func_150175E0();
    func_150177F8();
    func_15089BB0();
    func_15000090();
    D_800BE938 = 1;
    D_800D18A8 = 0;
    D_800BE9ED = 0;
}

extern u8 D_800E0A00, D_800BE619, D_800BE61A, D_800BEA0C, D_800E0BD1, D_800E0B99;
extern s32 D_800E0920, D_800BE3E4;
s32 func_1507E114(s32 *);
s32 func_1509C2A4(void);
s32 func_151E5FAC(void);
void func_1507DFE4(s32 selection, s32 index);
void func_150A11C4(struct127 *actor);
void func_15181E18(s32 channel);

/* Prepare the requested scene, then initialize its subsystems in retail order. */
void func_15007B3C(void) {
    s32 i, selection, savedSelection;
    s32 sceneSetting;
    s32 channel, channelCount;
    struct127 *actor;
    if (!D_800BE9B4)
        D_800BE9B4 = 1;
    func_10004308();
    func_15002FB4((s32)D_800BE9F4);
    /* The shared header declares the requested scene word as a pointer. */
    switch ((s32)D_800BE9F4) {
    case 26:
    case 36:
    case 43:
    case 45:
    case 48:
    case 51:
    case 52:
    case 63:
        sceneSetting = 259;
        if ((s32)D_800BE9F4 == 36)
            sceneSetting = 243;
        if ((s32)D_800BE9F4 == 51)
            sceneSetting -= 8;
        if ((s32)D_800BE9F4 == 63)
            sceneSetting -= 8;
        if ((s32)D_800BE9F4 == 52)
            sceneSetting += 8;
        break;
    case 19:
        sceneSetting = 235;
        if (!(((u8 *)D_800D2E4C)[17] & 4))
            sceneSetting += ((s8 *)D_800B0DF0)[17];
        break;
    default:
        sceneSetting = 235 + ((s8 *)D_800B0DF0)[17];
        break;
    }
    func_100014C4(sceneSetting);
    D_800E0A00 = 0;
    func_1500E738();
    func_1500C2A0();
    D_800DC9F0 = 0;
    D_800E0920 = 0;
    func_15008840();
    D_8003E384 = 1;
    selection = D_800DD2C0;
    savedSelection = func_1507E114(&selection);
    if (D_800E0B94 == 2)
        selection = D_800E0BD1;
    /* Retain the outgoing scene before switching to the requested one. */
    D_800BE9F8 = D_800BE9F0;
    D_800BE9F0 = (s32)D_800BE9F4;
    func_150091D0();
    func_15187F90();
    D_800BE619 = 0;
    D_800BE61A = 0;
    D_800BEA0C = 0;
    func_150081E4();
    if (D_800BE9ED) {
        func_10003ACC(255, 255, 255);
        D_800BE9ED = 0;
    } else
        func_10003ACC(0, 0, 0);
    if (!D_800BE616 && !(((u8 *)D_800D2E4C)[24] & 1)) {
        D_800D2457 = D_800D2456 = 3;
        func_15085710(0, 5, 3);
    }
    func_15002F40(D_800BE9F0);
    func_1501C53C();
    func_15015E80();
    func_150162B0();
    func_15017930(D_800BE9F0);
    func_15016500();
    func_1501A220(D_800BE9E8, 1);
    func_15012F90();
    func_15008A60();
    func_15000AC0();
    func_15012780();
    func_1500BE68();
    func_15044370();
    func_15016670();
    func_15004F00();
    func_15004E80();
    func_15017868();
    func_151732E0(D_800BE9F0);
    func_1502AAF0();
    func_1502AAF8(D_800BE9F0);
    func_150031EC(D_800BE9F0);
    func_150039E0(D_800BE9F0, 1);
    func_15004574();
    func_1511F980();
    func_15003668(D_800BE9F0);
    func_150038A0();
    func_150039B0(D_800BE9F0);
    func_15017578(D_800BE9F0);
    func_150045C4(D_800BE9F0);
    func_15008248(D_800BE9F0);
    func_150000B0();
    func_1000F248(D_800BE9F0);
    func_100125CC(D_800BE9F0);
    func_10011FEC();
    func_1501BB20();
    func_15008870(1);
    func_15008930(1);
    func_15016690(D_800BE9F0);
    func_150169A0(D_800BE9F0);
    func_15005290(D_800BE9F0, selection);
    func_15016370();
    func_150006E0(D_800BE9F0);
    func_1510B070(0);
    for (i = 0; i <= D_80082FA0; i++)
        func_15125690(&D_800DBFF0[i], 1);
    func_1500E70C(D_800BE9F0);
    func_150163D0(D_800BE9F0);
    func_150092DC();
    func_15000AD0(D_800BE9F0);
    /* Explicit scene test preserves IDO register allocation through setup. */
    if ((D_800BE9F0 == 29) != 0)
        func_151E81EC();
    func_1500E470(D_800BE9F0);
    func_15009150(D_800BE9F0);
    func_15085B70(D_800BE9F0);
    func_15008DD0();
    func_1501B640(0);
    func_15080200();
    D_800BE9E4 = 2;
    func_15015910();
    func_15004F10();
    func_1501748C(D_800D2340);
    func_1500C1E0();
    func_15004E00();
    func_15004D50();
    func_150082CC();
    if (!D_800BE616)
        func_15085710(0, 9, D_800BE3E4);
    /* Only the selection write is conditional. */
    if (func_1509C2A4()) {
        D_800BE3E0 = selection;
    }
    D_800D2E43 = 1;
    func_1509BBA0(4);
    func_1509BBA0(1);
    func_15013000();
    if (savedSelection)
        func_1507DFE4(selection, savedSelection - 1);
    func_151E562C();
    i = 1;
    if (D_800E0B99 || D_800DDE38 == 2) {
        if (D_800C35EA == 1 || D_800DDE38 == 1)
            i = 0;
        if (i) {
            channelCount = func_151E5FAC();
            for (channel = 0; channel < channelCount; channel++)
                func_15181E18(channel);
        }
        D_800E0B99 = 0;
    }
    func_15017640();
    func_1501CC3C();
    /* D_800D121C marks the end of the first 25 actor slots. */
    actor = D_800CC2D0;
    do {
        if (*(s32 *)actor && ((u8 *)actor)[295] != 255)
            func_150A11C4(actor);
        actor++;
    } while (actor != (struct127 *)&D_800D121C);
    if (D_800D18A8 && D_800BE9F0 != 34) {
        D_800D18A8 = 0;
        func_151BF340(255, 1);
    }
    func_1509C3A0();
    D_800BE9F4 = (u16 *)D_800BE9F0;
    func_151D8DE8();
}
void func_150081E4(void) {
    s32 i;

    D_800D3668 = 0;
    D_800CBE00 = 0;
    D_800DDD64 = 0;

    for (i = 0; i < 2; i++)
    {
        D_800DF7C8[i] = 0;
    }

    D_800D245C = 0;
    D_800D2548 = 0;
}


void func_15008230(void) {
    D_800C35C4 = (u8)0;
    D_800C3C88 = (u8)0;
}

void func_15008248(s32 arg0) {
    s32 i;

    D_800C3638 = 0;
    D_800C3671 = 0;
    D_800C3670 = 0;
    func_1501D044(0);
    func_1501D044(1);
    D_800C3663 = 0;

    for (i = 0; i < 3; i++)
    {
        D_800C3CA0[i].unk0 = 0;
        D_800C3CA0[i].unkC = 0;
    }

    D_800C3681 = 0;
    D_800C3682 = 0;
    D_800C3683 = 0;
}

void func_150082CC(void) {
    s32 tmp = D_800C35C4 - 1;

    if (D_800C35C4 != 0) {
        if (D_800C35C5 == 0) {
            D_800C35EA = 2;
        }
        D_800C35C4 = 0;
        func_1501D348(D_800BE9F0, tmp, 0, D_800C3C90, D_800C3C94);
    }
}
