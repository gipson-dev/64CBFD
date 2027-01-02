#include <ultra64.h>
#include <PR/n_libaudio.h>

#include "functions.h"
#include "variables.h"

#ifdef RETAIL_FUNC_10008F90
typedef struct {
    s32 bankControl;
    u32 bankCount;
    s32 bankTable;
} AudioResourceConfig;
#endif

/* Generated placeholder declarations. */
#ifdef RETAIL_FUNC_10008F90
void func_10008F90(ALSynConfig *arg0, OSPri arg1, AudioResourceConfig *arg2);
#else
s32 func_10008F90();
#endif
s32 func_100095A0(struct50 *arg0, struct51 *arg1);
s32 func_100099BC(void);
s32 func_1000A03C(void);
void func_1000A348(void);
extern s32 D_100291A0_pass2;
extern N_ALGlobals D_8003E640;
#ifdef RETAIL_FUNC_10008F90
extern N_ALGlobals *D_8003E380;
extern s32 D_8003E394;
extern s32 D_80040F94;
#endif
/* End generated placeholder declarations. */

#ifdef RETAIL_FUNC_10008F90
void func_10008F90(ALSynConfig *arg0, OSPri arg1, AudioResourceConfig *arg2) {
    u8 params[0x210];
    u8 *source;
    u8 *destination;
    u8 *record;
    u8 *nextRecord;
    u8 *oldHead;
    void *audioRecord;
    f32 samplesPerFrame;
    s32 samples;
    s32 i;

    func_10012588(&D_8003E370);
    arg0->dmaproc = (void *)func_10009980;
    arg0->outputRate = osAiSetFrequency(arg2->bankControl);
    arg0->unk14 = func_10009FFC;
    arg0->unk18 = func_10009B2C;
    arg0->unk1C = func_10009B90;
    arg0->unk20 = func_10009B4C;

    samplesPerFrame = ((f32)arg2->bankCount * (f32)arg0->outputRate) / 30.0f;
    samples = samplesPerFrame;
    D_80040F8C = samples;
    if ((f32)(u32)samples < samplesPerFrame) {
        samples++;
        D_80040F8C = samples;
    }
    samples = ((u32)samples / 184U) * 184 + 184;
    D_80040F8C = samples;
    D_80040F88 = samples - 184;
    D_80040F90 = samples + 84;
    D_80040F84 = 0;

    source = (u8 *)&D_8002AE54;
    destination = params;
    do {
        *(s32 *)(destination + 0) = *(s32 *)(source + 0);
        *(s32 *)(destination + 4) = *(s32 *)(source + 4);
        *(s32 *)(destination + 8) = *(s32 *)(source + 8);
        source += 0xC;
        destination += 0xC;
    } while (source != (u8 *)&D_8002AE54 + 0x210);

    arg0->params[0] = (s32 *)params;
    arg0->params[1] = (s32 *)(params + 0x108);
    n_alInit(&D_8003E640, arg0);
    D_8003E380 = &D_8003E640;

    record = &D_800406B8;
    nextRecord = record + 0x14;
    *(s32 *)(record + 4) = 0;
    *(s32 *)(record + 0) = 0;
    do {
        oldHead = *(u8 **)record;
        *(u8 **)(record + 0x18) = record;
        *(u8 **)(record + 0x14) = oldHead;
        if (oldHead != NULL) {
            *(u8 **)(oldHead + 4) = nextRecord;
        }
        *(u8 **)record = nextRecord;
        *(void **)(record + 0x10) = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x800);
        record += 0x14;
        nextRecord += 0x14;
    } while (nextRecord < (u8 *)&D_80040AC8);
    *(void **)(record + 0x10) = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x800);

    bzero(&D_80040AC8, 0x4B0);
    record = (u8 *)&D_80040AC8;
    nextRecord = record + 0x18;
    *(s32 *)(record + 4) = 0;
    *(s32 *)(record + 0) = 0;
    i = 0;
    do {
        oldHead = *(u8 **)record;
        *(u8 **)(record + 0x1C) = record;
        *(u8 **)(record + 0x18) = oldHead;
        if (oldHead != NULL) {
            *(u8 **)(oldHead + 4) = nextRecord;
        }
        *(u8 **)record = nextRecord;
        i++;
        record += 0x18;
        nextRecord += 0x18;
        *(s32 *)(record - 8) = 0;
    } while (i < 0x31);
    *(s32 *)(record + 0x10) = 0;

    for (i = 0; i < 2; i++) {
        D_8003E388[i] = (s32)alHeapDBAlloc(0, 0, arg0->heap, 1,
                                          arg2->bankTable * 8);
    }
    D_80040F94 = arg2->bankTable;
    for (i = 0; i < 2; i++) {
        audioRecord = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x90);
        D_8003E390[i] = audioRecord;
        *(u16 *)((u8 *)audioRecord + 0x70) = 2;
        *(void **)((u8 *)audioRecord + 0x74) = audioRecord;
        *(void **)audioRecord = alHeapDBAlloc(0, 0, arg0->heap, 1,
                                              D_80040F90 * 4);
    }

    osCreateMesgQueue(&D_8003E608, (OSMesg *)&D_8003E620, 8);
    osCreateMesgQueue(&D_8003E5D0, (OSMesg *)&D_8003E5E8, 8);
    osCreateMesgQueue((OSMesgQueue *)&D_80041298, (OSMesg *)&D_800412B0, 0x20);
    osCreateMesgQueue((OSMesgQueue *)&D_800416F0, (OSMesg *)&D_80041708, 0x28);
    osCreateThread(&D_8003E3A0, 4, (void *)func_10009400, 0,
                   &D_800406A0, arg1);
    D_8002AE40 = 1;
    osStartThread(&D_8003E3A0);
}
#else
s32 func_10008F90() {
    return 0;
}
#endif
// NON-MATCHING: so much to do
// void func_10008F90(struct15 *arg0, OSPri arg1, struct52 *arg2) {
//     // ? sp160;
//     s32 sp58;
//     // ? *temp_t4_2;
//     f32 temp_f0;
//     s32 temp_f8;
//     s32 temp_t4;
//     s32 temp_t7;
//     s32 temp_v0;
//     // u32 temp_a1;
//     // u32 temp_s0_2;
//     // void *temp_a0;
//     // void *temp_s0;
//     // void *temp_s0_3;
//     // void *temp_s1;
//     // void *temp_t0;
//     // void *temp_v0_2;
//     // void *temp_v0_3;
//     // void *temp_v0_4;
//     // void *temp_v1;
//     u32 phi_v1;
//     void *phi_t0;
//     s32 *phi_t4;
//     // void *phi_s0;
//     // void *phi_s1;
//     // void *phi_v0;
//     // s32 phi_v1_2;
//     // u32 phi_a1;
//     // u32 phi_s0_2;
//     // void *phi_s0_3;
//
//     func_10012588(&D_8003E370);
//     arg0->unk10 = func_10009980;
//     temp_v0 = osAiSetFrequency(arg2->unk0);
//     arg0->unk2C = temp_v0;
//     arg0->unk14 = func_10009FFC;
//     arg0->unk18 = func_10009B2C;
//     arg0->unk1C = func_10009B90;
//     arg0->unk20 = func_10009B4C;
//     temp_f0 = ((f32) (u32) arg2->unk4 * (f32) temp_v0) / 30.0f;
//     temp_f8 = (s32) temp_f0;
//     D_80040F8C = temp_f8;
//     phi_v1 = temp_f8;
//     if ((f32) (u32) temp_f8 < temp_f0) {
//         temp_t4 = temp_f8 + 1;
//         D_80040F8C = temp_t4;
//         phi_v1 = (u32) temp_t4;
//     }
//     temp_t7 = ((phi_v1 / 184) * 184) + 184;
//     D_80040F8C = temp_t7;
//     D_80040F88 = temp_t7 - 184;
//     D_80040F90 = temp_t7 + 84;
//     D_80040F84 = (u8)0;
//     phi_t0 = D_8002AE54;
//     phi_t4 = &sp58;
// // loop_3:
// //     temp_t0 = phi_t0 + 0xC;
// //     temp_t4_2 = phi_t4 + 0xC;
// //     temp_t4_2->unk-C = (s32) *phi_t0;
// //     temp_t4_2->unk-8 = (s32) temp_t0->unk-8;
// //     temp_t4_2->unk-4 = (s32) temp_t0->unk-4;
// //     phi_t0 = temp_t0;
// //     phi_t4 = temp_t4_2;
// //     if (temp_t0 != 0x8002B064) {
// //         goto loop_3;
// //     }
// //     arg0->unk34 = &sp58;
// //     arg0->unk38 = &sp160;
// //     n_alInit(0x8003E640, arg0, (void *)0x80040F8C, &sp58);
// //     *(void *)0x8003E380 = 0x8003E640;
// //     D_800406B8.unk4 = 0;
// //     D_800406B8.unk0 = 0;
// //     phi_s0 = &D_800406B8;
// //     phi_s1 = (void *)0x800406CC;
// // loop_5:
// //     temp_v0_2 = phi_s0->unk0;
// //     phi_s0->unk18 = phi_s0;
// //     phi_s0->unk14 = temp_v0_2;
// //     if (temp_v0_2 != 0) {
// //         temp_v0_2->unk4 = phi_s1;
// //     }
// //     phi_s0->unk0 = phi_s1;
// //     temp_s1 = phi_s1 + 0x14;
// //     temp_s0 = phi_s0 + 0x14;
// //     temp_s0->unk-4 = alHeapDBAlloc(0, 0, arg0->unk28, 1, 2048);
// //     phi_s0 = temp_s0;
// //     phi_s1 = temp_s1;
// //     if ((u32) temp_s1 < (u32) &D_80040AC8) {
// //         goto loop_5;
// //     }
// //     temp_s0->unk10 = alHeapDBAlloc(0, 0, arg0->unk28, 1, 2048);
// //     bzero(&D_80040AC8, 1200);
// //     D_80040AC8.unk4 = 0;
// //     D_80040AC8.unk0 = 0;
// //     phi_v0 = &D_80040AC8;
// //     phi_v1_2 = 0x80040AE0;
// //     phi_a1 = 0U;
// // loop_9:
// //     temp_a0 = phi_v0->unk0;
// //     phi_v0->unk1C = phi_v0;
// //     phi_v0->unk18 = temp_a0;
// //     if (temp_a0 != 0) {
// //         temp_a0->unk4 = phi_v1_2;
// //     }
// //     phi_v0->unk0 = phi_v1_2;
// //     temp_a1 = phi_a1 + 1;
// //     temp_v0_3 = phi_v0 + 0x18;
// //     temp_v0_3->unk-8 = 0;
// //     phi_v0 = temp_v0_3;
// //     phi_v1_2 = phi_v1_2 + 0x18;
// //     phi_a1 = temp_a1;
// //     if (temp_a1 < 0x31U) {
// //         goto loop_9;
// //     }
// //     temp_v0_3->unk10 = 0;
// //     phi_s0_2 = 0x8003E388U;
// // loop_13:
// //     temp_s0_2 = phi_s0_2 + 4;
// //     temp_s0_2->unk-4 = alHeapDBAlloc(0, 0, arg0->unk28, 1, arg2->unk8 * 8);
// //     phi_s0_2 = temp_s0_2;
// //     if (temp_s0_2 < 0x8003E390U) {
// //         goto loop_13;
// //     }
// //     *(void *)0x80040F94 = (s32) arg2->unk8;
// //     phi_s0_3 = (void *)0x8003E388;
// // loop_15:
// //     temp_v0_4 = alHeapDBAlloc(0, 0, arg0->unk28, 1, 0x90);
// //     phi_s0_3->unk8 = temp_v0_4;
// //     temp_v0_4->unk70 = (u16)2;
// //     temp_v1 = phi_s0_3->unk8;
// //     temp_v1->unk74 = temp_v1;
// //     temp_s0_3 = phi_s0_3 + 4;
// //     phi_s0_3->unk8->unk0 = alHeapDBAlloc(0, 0, arg0->unk28, 1, *(void *)0x80040F90 * 4);
// //     phi_s0_3 = temp_s0_3;
// //     if (temp_s0_3 != 0x8003E394) {
// //         goto loop_15;
// //     }
//
//     osCreateMesgQueue(&D_8003E608, &D_8003E620, 8);
//     osCreateMesgQueue(&D_8003E5D0, &D_8003E5E8, 8);
//     osCreateMesgQueue(&D_80041298, &D_800412B0, 32);
//     osCreateMesgQueue(&D_800416F0, &D_80041708, 40);
//     osCreateThread(&D_8003E3A0, 4, (void *) func_10009400, 0, &D_800406A0, arg1);
//     D_8002AE40 = (u8)1;
//     osStartThread(&D_8003E3A0);
// }

void func_100093CC(void) {
    if (D_8002AE40 != 0) {
        osStopThread(&D_8003E3A0);
    }
}

// audio thread
void func_10009400(s32 unused) {
    u32 frame;
    u32 finished;
    OSMesg msg;
    s32 shutdownType;
    RetraceClient client;
    s32 firstSubmission;
    struct51 *completedTask;

    finished = 0;
    msg = NULL;
    completedTask = NULL;
    frame = 0;
    firstSubmission = 1;
    client.flags = 0;
    func_100051C8(&client, &D_8003E5D0);
    shutdownType = 4;
    while (finished == 0) {
        osRecvMesg(&D_8003E5D0, &msg, OS_MESG_BLOCK);
        if (D_8002AC5C != 0) {
            ((struct53 *)msg)->unk0 = shutdownType;
        }
        switch (((struct53 *)msg)->unk0) {
        case 1:
            if (frame >= 2U) {
                frame = 0;
            }
            /* The first successful submission has no earlier completion to wait for. */
            if (frame == 0 && func_100095A0(D_8003E390[D_8002AE44 % 3U], completedTask) != 0) {
                if (firstSubmission == 0) {
                    osRecvMesg(&D_8003E608, &msg, OS_MESG_BLOCK);
                    completedTask = (struct51 *)((struct53 *)msg)->unk4;
                }
                firstSubmission = 0;
            }
            frame++;
            break;
        case 4:
            finished = 1;
            break;
        case 10:
            finished = 1;
            break;
        }
    }

    n_alClose(&D_8003E640);
    /* Keep the registered client alive and drain messages after shutdown. */
    for (;;) {
        osRecvMesg(&D_8003E5D0, &msg, OS_MESG_BLOCK);
    }
}

s32 func_100095A0(struct50 *arg0, struct51 *arg1) {
    s32 physical;
    s32 commandCount[3];
    Acmd *commands;
    s32 samples;

    physical = osVirtualToPhysical(arg0->unk0);
    func_100099BC();
    func_1000A03C();
    samples = IO_READ(AI_LEN_REG) >> 2;

    if (arg1 != NULL) {
        osAiSetNextBuffer((void *)arg1->unk4, arg1->unk8 * 4);
    }

    if ((samples >= 0xF9) && (D_80040F84 == 0)) {
        arg0->unk8 = D_80040F88;
        D_80040F84 = 2;
    } else {
        arg0->unk8 = D_80040F8C;
        if (D_80040F84 != 0) {
            D_80040F84--;
        }
    }

    if (((physical + (arg0->unk8 * 4)) & 0x1FFF) == 0) {
        arg0->unk4 = arg0->unk0 + 0x10;
        physical += 0x10;
    } else {
        arg0->unk4 = arg0->unk0;
    }

    commands = n_alAudioFrame((Acmd *)D_8003E388[D_8002AE4C],
                              &commandCount[1], (s16 *)physical, arg0->unk8);
    if (commandCount[1] == 0) {
        return 0;
    }

    arg0->unk10 = 0;
    arg0->unk68 = (s32)&D_8003E608;
    arg0->unk6C = (s32)&arg0->unk70;
    arg0->unk1C = 2;
    arg0->unk20 = 0;
    arg0->unk58 = D_8003E388[D_8002AE4C];
    arg0->unk5C = (((s32)commands - D_8003E388[D_8002AE4C]) >> 3) << 3;
    arg0->unk28 = 2;
    arg0->unk30 = (s32)&D_100290D0;
    arg0->unk34 = (s32)&D_100291A0 - (s32)&D_100290D0;
    arg0->unk2C = 0;
    arg0->unk38 = (s32)&D_100291A0_pass2;
    arg0->unk40 = (s32)&D_8002C960;
    arg0->unk44 = 0x800;
    arg0->unk60 = 0;
    arg0->unk64 = 0x400;

    osWritebackDCacheAll();
    osSendMesg(&D_8003B200, (OSMesg)&arg0->unk10, OS_MESG_BLOCK);
    D_8002AE4C ^= 1;
    return 1;
}
// NON-MATCHING: so far away
// s32 func_100095A0(struct50 *arg0, struct51 *arg1) {
//     s32 sp3C;
//     s32 sp34;
//     u32 sp30;
//     s32 temp_a2;
//     s32 temp_v1;
//     u32 temp_t7;
//     u8 temp_v0;
//     s32 phi_v1;
//     s32 phi_a2;
//
//     sp3C = osVirtualToPhysical(arg0->unk0);
//     func_100099BC();
//     func_1000A03C();
//     temp_a2 = sp3C;
//     temp_t7 = (u32) AI_A4500004 >> 2;
//     phi_v1 = (s32) temp_t7;
//     if (arg1 != 0) {
//         sp3C = temp_a2;
//         sp30 = temp_t7;
//         func_10002DB0(arg1->unk4, arg1->unk8 * 4, temp_a2);
//         phi_v1 =  sp30;
//     }
//     if ((phi_v1 >= 0xF9) && (D_80040F84 == 0)) {
//         arg0->unk8 = D_80040F88; // *
//         D_80040F84 = 2U;
//     } else {
//         arg0->unk8 = D_80040F8C; // *
//         temp_v0 = D_80040F84;
//         if (temp_v0 != 0) {
//             D_80040F84 = (u8) (temp_v0 - 1);
//         }
//     }
//     if (((temp_a2 + (arg0->unk8 * 4)) & 0x1FFF) == 0) {
//         arg0->unk4 = (s32) (arg0->unk0 + 16);
//         phi_a2 = temp_a2 + 16;
//     } else {
//         arg0->unk4 = (s32) arg0->unk0;
//         phi_a2 = temp_a2;
//     }
//     // temp_v1 = alAudioFrame(D_8003E388[D_8002AE4C], &sp34, phi_a2, arg0->unk8);
//     if (sp34 == 0) {
//         return 0;
//     }
//     arg0->unk10 = 0;
//     arg0->unk68 = 0x8003E608;
//     arg0->unk6C = arg0->unk70;
//     arg0->unk1C = 2;
//     arg0->unk20 = 0;
//     arg0->unk58 = (s32) D_8003E388[D_8002AE4C];
//     arg0->unk5C = (s32) (((s32) D_8003E388[temp_v1 - D_8002AE4C] >> 3) * 8);
//     arg0->unk28 = 2;
//     arg0->unk30 = 0x100290D0;
//     arg0->unk34 = (s32) (D_100291A0 - D_100290D0);
//     arg0->unk2C = 0;
//     arg0->unk38 = 0x100291A0;
//     arg0->unk40 = 0x8002C960;
//     arg0->unk44 = 2048;
//     arg0->unk60 = 0;
//     arg0->unk64 = 1024;
//     // D_8002AE4C, 0x8003E388, 2
//     osWritebackDCacheAll();
//     osSendMesg(&D_8003B200, &arg0->unk10, 1);
//     D_8002AE4C = D_8002AE4C ^ 1;
//     return 1;
// }

s32 func_100097CC(u32 arg0, s32 arg1, s32 arg2) {
    struct54 *current;
    struct54 *previous;
    s32 lowBit;
    s32 dramAddress;

    current = (struct54 *)D_80040F78.unk4;
    previous = NULL;
    while (current != NULL) {
        if (arg0 < current->unk8) {
            break;
        }
        previous = current;
        if ((s32)(current->unk8 + 0x800) >= (s32)(arg0 + arg1)) {
            current->unkC = D_8002AE44;
            return osVirtualToPhysical(current->unk10 + arg0 - current->unk8);
        }
        current = current->unk0;
    }

    current = (struct54 *)D_80040F78.unk8;
    if (current == NULL || D_8002AE48 >= 0x20U) {
        return 0;
    }

    D_80040F78.unk8 = (s32)current->unk0;
    if (current->unk0 != NULL) {
        current->unk0->unk4 = current->unk4;
    }
    if (current->unk4 != NULL) {
        current->unk4->unk0 = current->unk0;
    }

    if (previous != NULL) {
        current->unk4 = previous;
        current->unk0 = previous->unk0;
        if (previous->unk0 != NULL) {
            previous->unk0->unk4 = current;
        }
        previous->unk0 = current;
    } else {
        if (D_80040F78.unk4 != 0) {
            current->unk0 = (struct54 *)D_80040F78.unk4;
            D_80040F78.unk4 = (s32)current;
            current->unk4 = NULL;
            current->unk0->unk4 = current;
        } else {
            D_80040F78.unk4 = (s32)current;
            current->unk0 = NULL;
            current->unk4 = NULL;
        }
    }

    lowBit = arg0 & 1;
    dramAddress = current->unk10;
    arg0 -= lowBit;
    current->unk8 = arg0;
    current->unkC = D_8002AE44;
    arg2 = D_8002AE48;
    D_8002AE48 = arg2 + 1;
    osPiStartDma((OSIoMesg *)&D_80040F98[arg2], 1, 0, arg0,
                 dramAddress, 0x800, (OSMesgQueue *)&D_80041298);
    return osVirtualToPhysical(dramAddress) + lowBit;
}

s32 func_10009980(s32 *arg0) {
    if (D_80040F78.unk0 == 0) {
        D_80040F78.unk4 = (u8) 0;
        D_80040F78.unk8 = &D_800406B8;
        D_80040F78.unk0 = 1;
    }
    *arg0 = 0;
    return func_100097CC;
}

s32 func_100099BC(void) {
    OSMesg messages[2];
    struct54 *current;
    struct54 *next;
    struct54 *previous;
    struct54 *freeHead;
    struct54 *freeNext;
    u32 received;

    messages[0] = NULL;
    received = 0;
    if (D_8002AE48 != 0) {
        do {
            if (osRecvMesg((OSMesgQueue *)&D_80041298, &messages[0], OS_MESG_NOBLOCK) == -1) {
                osRecvMesg((OSMesgQueue *)&D_80041298, &messages[0], OS_MESG_BLOCK);
            }
            received++;
        } while (received < (u32)D_8002AE48);
    }

    current = (struct54 *)D_80040F78.unk4;
    while (current != NULL) {
        next = current->unk0;
        if ((u32)(current->unkC + 1) < D_8002AE44) {
            if (current == (struct54 *)D_80040F78.unk4) {
                D_80040F78.unk4 = (s32)next;
            }

            if (current->unk0 != NULL) {
                current->unk0->unk4 = current->unk4;
            }
            previous = current->unk4;
            if (previous != NULL) {
                previous->unk0 = current->unk0;
            }

            freeHead = (struct54 *)D_80040F78.unk8;
            if (freeHead != NULL) {
                current->unk4 = freeHead;
                current->unk0 = freeHead->unk0;
                freeNext = freeHead->unk0;
                if (freeNext != NULL) {
                    freeNext->unk4 = current;
                }
                freeHead->unk0 = current;
            } else {
                D_80040F78.unk8 = (s32)current;
                current->unk0 = NULL;
                current->unk4 = NULL;
            }
        }
        current = next;
    }

    D_8002AE48 = 0;
    D_8002AE44++;
    return (s32)current;
}

void func_10009B2C(struct54 *arg0) {
    if (((s32)arg0 & 1) == 0) {
        arg0->unk14--;
    }
}

void func_10009B4C(struct54 *arg0) { // struct147 unk14 is wrong type
    if (((s32)arg0 & 1) == 0) {
        arg0->unk14--;
        if (arg0->unk14 == 0) {
            func_10009BE4(arg0);
        }
    }
}

void func_10009B90(struct54 *arg0) {
    if (((s32)arg0 & 1) == 0) {
        if (1 == arg0->unk15) {
            if (1 == arg0->unk16) {
                arg0->unk14 += 1;
            }
            arg0->unk15 = 2;
            return;
        }
        arg0->unk14 += 1;
    }
}

void func_10009BE4(struct54 *arg0) {
    register volatile struct147 *manager;
    struct54 *next;
    struct54 *previous;
    struct54 *free;
    struct54 *free_head;
    struct54 *free_next;

    manager = &D_800406A0;

    if (((s32)arg0 & 1) != 0) {
        D_8003C8E0 = 0x0F000004;
        func_150AD770();
        return;
    }

    /* Return the retained value before unlinking the active node. */
    {
        u32 *release = (u32 *)arg0->unkC;
        *release = arg0->unk8;
    }
    if (arg0 == (struct54 *)manager->unk4) {
        D_800406A4 = arg0->unk0;
    }
    next = arg0->unk0;
    if (next != NULL) {
        next->unk4 = arg0->unk4;
    }
    previous = arg0->unk4;
    if (previous != NULL) {
        previous->unk0 = arg0->unk0;
    }

    free = manager->unk10;
    if (free != NULL) {
        arg0->unk4 = free;
        free_head = free;
        arg0->unk0 = free->unk0;
        free_next = free->unk0;
        if (free_next != NULL) {
            free_next->unk4 = arg0;
            free_head->unk0 = arg0;
        } else {
            free_head->unk0 = arg0;
        }
    } else {
        D_800406B0 = arg0;
        arg0->unk0 = NULL;
        arg0->unk4 = NULL;
    }
}
// void func_10009BE4(struct00 *arg0) {
//     struct00 *temp_a1;
//     struct00 *temp_v0;
//     struct00 *temp_v1;
//
//     if (((s32)arg0 & 1) != 0) {
//         D_8003C8E0 = 0x0F000004;
//         func_150AD770(); // 0x80040000
//         return;
//     }
//     arg0->unkC = (s32) arg0->unk8;
//     if ((s32)arg0 == D_800406A0.unk4) {
//         D_800406A4 = (struct54 *) arg0->unk0;
//     }
//     temp_v0 = arg0->unk0;
//     if (temp_v0 != 0) {
//         temp_v0->unk4 = (struct54 *) arg0->unk4;
//     }
//     temp_v0 = arg0->unk4;
//     if (temp_v0 != 0) {
//         temp_v0 = (struct54 *) arg0->unk0;
//     }
//     temp_v1 = D_800406A0.unk10;
//     if (temp_v1 != 0) {
//         arg0->unk4 = temp_v1;
//         arg0->unk0 = (struct54 *) &temp_v1;
//         temp_a1 = &temp_v1;
//         if (temp_a1 != 0) {
//             temp_a1->unk4 = arg0;
//         }
//         temp_v1 = arg0;
//         return;
//     }
//     D_800406B0 = arg0;
//     arg0->unk0 = NULL;
//     arg0->unk4 = NULL;
//     // return temp_v0;
// }

s32 func_10009CBC(u32 *arg0, s32 arg1) {
    struct54 *node;
    struct54 *candidate;
    struct54 *freeNext;
    volatile struct54 *freePrevious;
    struct54 *head;
    struct54 *headNext;
    struct54 *headStore;
    register s32 transferSize;
    register u32 encoded;
    s32 dmaIndex;
    s32 allocationSize;

    candidate = NULL;
    encoded = *arg0;
    if (encoded & 1) {
        if (arg1 == 0) {
            transferSize = (encoded & 0xFF) + 1;
        } else {
            transferSize = ((encoded & 0xFF) & ~1) << 6;
        }

        node = (struct54 *)D_800406A0.unk8;
        if (node == NULL) {
            node = (struct54 *)D_800406A0.unk4;
            while (node != NULL) {
                if ((node->unk14 == 0) && (node->unk16 == 0) &&
                    (node->unk15 == 2)) {
                    candidate = node;
                }
                node = node->unk0;
            }
            node = candidate;
            if (candidate != NULL) {
                *(u32 *)candidate->unkC = candidate->unk8;
                func_100043B4((s32 *)candidate->unk10, 4);
                candidate->unk10 = 0;
                candidate->unkC = 0;
                if (candidate == (struct54 *)D_800406A0.unk4) {
                    D_800406A4 = candidate->unk0;
                }
                freeNext = candidate->unk0;
                if (freeNext != NULL) {
                    freeNext->unk4 = candidate->unk4;
                }
                freePrevious = candidate->unk4;
                if (freePrevious != NULL) {
                    freePrevious->unk0 = candidate->unk0;
                }
            }
        } else {
            D_800406A0.unk8 = (s32)node->unk0;
            freeNext = node->unk0;
            if (freeNext != NULL) {
                freeNext->unk4 = node->unk4;
            }
            freePrevious = node->unk4;
            if (freePrevious != NULL) {
                freePrevious->unk0 = node->unk0;
            }
        }

        if (node != NULL) {
            node->unk0 = NULL;
            node->unk4 = NULL;
            head = D_800406A0.unkC;
            if (head != NULL) {
                node->unk4 = head;
                node->unk0 = head->unk0;
                headStore = head;
                headNext = head->unk0;
                if (headNext != NULL) {
                    headNext->unk4 = node;
                }
                headStore->unk0 = node;
            } else {
                D_800406A0.unkC = node;
                node->unk0 = NULL;
                node->unk4 = NULL;
            }

            node->unk8 = encoded;
            node->unk14 = 0;
            node->unk16 = arg1;
            node->unk15 = 0;
            node->unkC = (s32)arg0;
            if ((u32)D_8002AE50 < 0x28U) {
                allocationSize = (transferSize + 0xF) & ~0xF;
                node->unk10 = (s32)allocate_memory(allocationSize, 0xFF, 2, 0);
                bzero((void *)node->unk10, allocationSize);
            } else {
                node->unk10 = 0;
            }

            if (node->unk10 != 0) {
                osWritebackDCache((void *)node->unk10, allocationSize);
                osInvalDCache((void *)node->unk10, allocationSize);
                dmaIndex = D_8002AE50;
                D_8002AE50++;
                osPiStartDma(&D_80041330[dmaIndex], OS_MESG_PRI_HIGH, OS_READ,
                             (encoded >> 5) & ~7, (void *)node->unk10,
                             allocationSize, (OSMesgQueue *)&D_800416F0);
                *arg0 = (u32)node;
            }
        }
        return 0;
    }

    node = (struct54 *)encoded;
    *arg0 = encoded;
    if (node->unk15 != 0) {
        if (arg1 == 1) {
            if (node->unk15 == 1) {
                node->unk15 = 2;
            } else {
                node->unk14++;
            }
        }
        return node->unk10;
    }
    return 0;
}

s32 func_10009FFC(void) {
    if (D_800406A0.unk0 == 0) {
        D_800406A0.unk4 = NULL;
        D_800406A0.unk8 = &D_80040AC8;
        D_800406A0.unkC = 0;
        D_800406A0.unk10 = NULL;
        D_800406A0.unk0 = (u8)1U;
    }
    return func_10009CBC;
}

s32 func_1000A03C(void) {
    void *sp64;
    s32 resource;
    s32 resource2;
    s32 entry;
    s32 matched;
    s32 busy;
    s32 received;
    s32 cursor;
    s32 cursor2;
    register struct54 *current;
    register struct54 *next;
    struct54 *head;
    struct54 *head_next;
    struct54 *head_store;
    u32 attempted;
    u32 index;
    u32 index2;
    u8 *voice;

    received = 0;
    sp64 = NULL;
    attempted = 0;
    if (D_8002AE50 != 0) {
        do {
            if (osRecvMesg((OSMesgQueue *)&D_800416F0, &sp64,
                           OS_MESG_NOBLOCK) != -1) {
                current = D_800406A0.unkC;
                received++;
                matched = 0;
                if (current != NULL) {
                    do {
                        if (*(s32 *)((u8 *)sp64 + 8) == current->unk10) {
                            matched = 1;
                            if (current == D_800406A0.unkC) {
                                D_800406A0.unkC = current->unk0;
                            }
                            if (current->unk0 != NULL) {
                                current->unk0->unk4 = current->unk4;
                            }
                            if (current->unk4 != NULL) {
                                current->unk4->unk0 = current->unk0;
                            }
                            current->unk0 = NULL;
                            current->unk4 = NULL;
                            head = (struct54 *)D_800406A0.unk4;
                            if (head != NULL) {
                                current->unk4 = head;
                                current->unk0 = head->unk0;
                                head_store = head;
                                head_next = head->unk0;
                                if (head_next != NULL) {
                                    head_next->unk4 = current;
                                }
                                head_store->unk0 = current;
                            } else {
                                D_800406A0.unk4 = (s32)current;
                                current->unk0 = NULL;
                                current->unk4 = NULL;
                            }
                            if (current->unk16 == 1) {
                                resource = current->unk10;
                                index = 0;
                                cursor = resource;
                                if (*(s16 *)(resource + 0xE) != 0) {
                                    do {
                                        entry = *(s32 *)(cursor + 0x10);
                                        index++;
                                        cursor += 4;
                                        *(s32 *)(cursor + 0xC) = entry + current->unk10;
                                    } while (index < (u32)*(s16 *)(resource + 0xE));
                                }
                            }
                            current->unk15 = 1;
                            current->unk14++;
                        } else {
                            current = current->unk0;
                        }
                    } while ((current != NULL) && (matched == 0));
                }
            }
            attempted++;
        } while (attempted < (u32)D_8002AE50);
    }

    current = D_800406A0.unk10;
    D_8002AE50 -= received;
    if (current != NULL) {
        do {
            busy = 0;
            next = current->unk0;
            if (current->unk16 == 1) {
                resource2 = current->unk10;
                index2 = 0;
                cursor2 = resource2;
                if (*(s16 *)(resource2 + 0xE) != 0) {
                    do {
                        index2++;
                        voice = *(u8 **)(*(s32 *)(cursor2 + 0x10) + 8);
                        if (voice[0xA] != 0) {
                            voice[0xA] = 0;
                            busy = 1;
                        }
                        cursor2 += 4;
                    } while (index2 < (u32)*(s16 *)(resource2 + 0xE));
                }
            }
            if (busy == 0) {
                current->unk14 = 0;
                current->unk15 = 0;
                func_10004074((void *)current->unk10);
                current->unkC = 0;
                if (current == D_800406A0.unk10) {
                    D_800406A0.unk10 = next;
                }
                if (current->unk0 != NULL) {
                    current->unk0->unk4 = current->unk4;
                }
                if (current->unk4 != NULL) {
                    current->unk4->unk0 = current->unk0;
                }
                head = (struct54 *)D_800406A0.unk8;
                if (head != NULL) {
                    current->unk4 = head;
                    current->unk0 = head->unk0;
                    head_store = head;
                    head_next = head->unk0;
                    if (head_next != NULL) {
                        head_next->unk4 = current;
                    }
                    head_store->unk0 = current;
                } else {
                    D_800406A0.unk8 = (s32)current;
                    current->unk0 = NULL;
                    current->unk4 = NULL;
                }
            }
            current = next;
        } while (next != NULL);
    }

    if (D_8003E384 != 0) {
        func_1000A348();
        D_8003E384 = 0;
    }
}

/* Recycle only nodes with both state bytes clear. */
void func_1000A348(void) {
    struct54 *current;
    struct54 *next;
    struct54 *freeHead;
    struct54 *successor;
    struct54 *insertAfter;
    u32 *release;

    current = (struct54 *)D_800406A0.unk4;
    while (current != NULL) {
        next = current->unk0;
        if ((current->unk14 == 0) && (current->unk16 == 0)) {
            release = (u32 *)current->unkC;
            *release = current->unk8;
            current->unkC = 0;

            if (current == (struct54 *)D_800406A0.unk4) {
                D_800406A0.unk4 = (s32)next;
            }
            if (current->unk0 != NULL) {
                current->unk0->unk4 = current->unk4;
            }
            if (current->unk4 != NULL) {
                current->unk4->unk0 = current->unk0;
            }

            freeHead = D_800406A0.unk10;
            if (freeHead != NULL) {
                /* IDO folds the full-width mask but keeps the manager in a3.
                 * Native builds keep the full pointer width. */
#if defined(__sgi) && !defined(__GNUC__)
                insertAfter = (struct54 *)((u32)freeHead & ~0U);
#else
                insertAfter = freeHead;
#endif
                current->unk0 = insertAfter->unk0;
                current->unk4 = insertAfter;
                successor = insertAfter->unk0;
                if (successor != NULL) {
                    successor->unk4 = current;
                }
                insertAfter->unk0 = current;
                /* IDO folds this boundary into the splice's exit branch. */
                goto finishSplice;
finishSplice:
                ;
            } else {
                D_800406A0.unk10 = current;
                current->unk0 = NULL;
                current->unk4 = NULL;
            }
        }
        current = next;
    }
}
