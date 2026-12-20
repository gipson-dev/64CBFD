#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_1000DEC4(void);
void func_150006E0(s32 category);
/* End generated placeholder declarations. */

void func_15000000(void) {
    OSMesgQueue *msgQueue;
    s32 i;

    for (i = 0; i < 3; i++)
    {
        msgQueue = &D_80041E58[i];
        osCreateMesgQueue(msgQueue, &D_80041EA0[i], 8);
        func_10008570(i, msgQueue);
    }

    func_100085A4(0, 6, 1); // stub function
    func_1000E934();
}

void func_15000090(void) {
    func_1000DEC4();
}


typedef struct {
    s16 first;
    u16 firstVolume, firstMask;
    s16 second;
    u16 secondVolume, secondMask;
    u8 mode, setting;
} SceneAudio;
s32 func_1000B548(s32 *);
void func_1000DE1C(s32, s32);

/* Reconcile the two requested scene tracks with up to three active tracks. */
void func_150000B0(void) {
    SceneAudio audio;
    s32 i;
    s32 indexOrExcess;
    s32 active[3];
    s32 count;
    s32 desired = 0;
    s32 restart = 0;

    D_80041F00 = 0;
    if (D_800B0DF0) {
        audio = *(SceneAudio *)((u8 *)D_800B0DF0 + 44);
    } else {
        audio.mode = 1;
        audio.firstVolume = 0;
        audio.secondVolume = 0;
        audio.setting = 2;
        audio.first = 0;
        audio.second = 0;
    }
    D_80041F04 = 0;
    D_80041F08 = 0;
    D_80041F0C = 0;
    if (audio.first == 1 && (((u8 *)D_800D2E4C)[4] & 128)) {
        audio.first = 70;
        audio.firstMask = 16;
    }
    switch (audio.mode) {
    case 2:
        restart = 1; /* fall through */
    case 0:
    case 4:
        func_1000DEC4();
        break;
    case 3:
        restart = 1; /* fall through */
    case 1:
        if (D_800BE9B4 == 2)
            func_1000DEC4();
        else if (D_800BE9F8 != 34) {
            audio.first = -1;
            audio.second = -1;
            restart = 0;
        }
        break;
    }
    i = func_1000B548(active);
    count = i;
    for (; i < 3; i++)
        active[i] = -1;
    /* Mode 4 can promote an already playing secondary track. */
    if (audio.mode == 4 && audio.second >= 0) {
        for (i = 0; i != 3; i++) {
            if (audio.second == active[i]) {
                if (audio.first >= 0) {
                    for (indexOrExcess = 0; indexOrExcess != 3; indexOrExcess++) {
                        if (audio.first == active[indexOrExcess])
                            audio.second = 0;
                    }
                }
                if (audio.second >= 0) {
                    audio.first = (s32)audio.second;
                    audio.firstMask = audio.secondMask;
                    audio.firstVolume = audio.secondVolume;
                }
            }
        }
        if (audio.second >= 0)
            audio.second = 0;
    }
    func_1000E2F4(0);
    /* Retain matching tracks and update both halves of the channel mask. */
    if (!restart) {
        for (i = 0; i != 3; i++) {
            if (active[i] != -1) {
                if (audio.first == active[i]) {
                    func_1000E46C(audio.first, 0, audio.firstMask, 0);
                    func_1000E46C(audio.first, 100, audio.firstMask ^ 65535, 0);
                    func_1000E40C(audio.first, audio.firstVolume);
                    func_1000DF68(audio.first, 32767, 0);
                    active[i] = -1;
                    audio.first = -1;
                    count--;
                } else if (audio.second == active[i]) {
                    func_1000E46C(audio.second, 0, audio.secondMask, 0);
                    func_1000E46C(audio.second, 100, audio.secondMask ^ 65535, 0);
                    func_1000E40C(audio.second, audio.secondVolume);
                    func_1000DF68(audio.second, 32767, 0);
                    active[i] = -1;
                    audio.second = -1;
                    count--;
                }
            }
        }
    }
    if (audio.first >= 0)
        desired++;
    if (audio.second >= 0)
        desired++;
    /* Retire extra tracks in reverse order before replacing any survivors. */
    if (count && desired < count) {
        indexOrExcess = count - desired;
        for (i = 2; i >= 0 && indexOrExcess; i--) {
            if (active[i] != -1) {
                func_1000DE1C(active[i], 4);
                active[i] = -1;
                indexOrExcess--;
            }
        }
    }
    if (audio.first >= 0) {
        indexOrExcess = -1;
        for (i = 0; i < 3; i++) {
            if (active[i] != -1)
                indexOrExcess = i;
        }
        if (indexOrExcess == -1) {
            if (audio.first > 0)
                func_1000D96C(audio.first, 0, 0);
        } else {
            if (audio.first > 0)
                func_1000D96C(audio.first, active[indexOrExcess], 5);
            else
                func_1000DE1C(active[indexOrExcess], 4);
            active[indexOrExcess] = -1;
        }
        if (audio.first > 0) {
            func_1000E46C(audio.first, 0, audio.firstMask, 0);
            func_1000E40C(audio.first, audio.firstVolume);
        }
    }
    if (audio.second >= 0) {
        indexOrExcess = -1;
        for (i = 0; i < 3; i++) {
            if (active[i] != -1)
                indexOrExcess = i;
        }
        if (indexOrExcess == -1) {
            if (audio.second > 0)
                func_1000D96C(audio.second, 0, 0);
        } else {
            if (audio.second > 0)
                func_1000D96C(audio.second, active[indexOrExcess], 5);
            else
                func_1000DE1C(active[indexOrExcess], 4);
            active[indexOrExcess] = -1;
        }
        if (audio.second > 0) {
            func_1000E46C(audio.second, 0, audio.secondMask, 0);
            func_1000E40C(audio.second, audio.secondVolume);
        }
    }
    func_10017944(1, audio.setting);
}
void func_15000940(s32 category);
u8 *func_1515D480(s32 mode);

/* Reset the player effect tables, allocation handles and inactive markers. */
void func_150006E0(s32 category) {
    s32 i;
    s32 j;

    D_800D9B20 = D_800B0DF0->unk2;
    D_800D9B1C = D_800B0DF0->unk0;
    D_800D3670 = 100.0f - D_800D9B1C;
    func_15000940(category);

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 3; i++) {
            D_800D9B68[j][i] = 0;
            D_800D9B78[j][i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        D_800D9B84[i] = 0;
        D_800D9B88[i] = 0;
    }
    D_800D9B8B = 255;
    D_800D9B8C = 255;
    D_800D9E20 = 11;
    for (i = 0; i <= D_80082FA0; i++) {
        D_800D9E10[i] = (s32)func_1515D480(D_800D9E20);
    }
    for (j = 0; j <= D_80082FA0; j++) {
        for (i = 0; i < 2; i++) {
            D_800D9BD0[j][i][4] = 255;
            D_800D9BD0[j][i][0] = 255;
            D_800D9BD0[j][i][5] = 255;
            D_800D9BD0[j][i][1] = 255;
            D_800D9BD0[j][i][6] = 255;
            D_800D9BD0[j][i][2] = 255;
        }
    }
    for (i = 0; i <= D_80082FA0; i++) {
        D_800D9AC0[i].unk0 = -1.0f;
    }
    D_800D9AF0 = 0;
    for (i = 0; i <= D_80082FA0; i++) {
        D_800D9AF8[i].unk0 = -1.0f;
    }
    D_800D9B18 = 0;
}
