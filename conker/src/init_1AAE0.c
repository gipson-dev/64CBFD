
#include <n_libaudio.h>
#include "n_seqp.h"

/* Generated placeholder declarations. */
u8 func_1001ADA4(N_ALSeqPlayer *, N_ALVoice *, ALMicroTime);
ALSound *func_1001B07C(N_ALSeqPlayer *, u8, u8, u8);
s32 func_1001B310();
s32 func_1001B7D0(N_ALSeqPlayer *, s32, s32);
s32 func_1001BD34(void *, void *, s32);
/* End generated placeholder declarations. */

void __n_resetPerfChanState(N_ALSeqPlayer *seqp, s32 chan);

#define CONKER_AL_TREM_OSC_EVT 0x17
#define CONKER_AL_VIB_OSC_EVT  0x18

void func_1001AAE0(N_ALSeqPlayer *seqp, N_ALVoice *voice)
{
    N_ALVoiceState *prev = 0;
    N_ALVoiceState *vs;

    /*
     * we could use doubly linked lists here and save some code and
     * execution time, but time spent here in negligible, so it won't
     * make much difference.
     */
    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (&vs->voice == voice) {
            if (prev) {
                prev->next = vs->next;
            } else {
                seqp->vAllocHead = vs->next;
            }

            if (vs == seqp->vAllocTail) {
                seqp->vAllocTail = prev;
            }

            vs->next = seqp->vFreeList;
            seqp->vFreeList = vs;
            seqp->usedVoices--;
            return;
        }
        prev = vs;
    }
}

/* Non-matching C placeholders for asm/nonmatchings/init_1AAE0/__n_seqpReleaseVoice.s. */
void __n_seqpReleaseVoice(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime deltaTime)
{
    N_ALEvent evt;
    N_ALVoiceState *vs;
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    N_ALEventListItem *nextItem;
    ALLink *element;
    ALLink *linkElement;
    ALLink *after;

    vs = (N_ALVoiceState *)voice->unk10;

    /*
     * if in attack phase, remove all pending volume
     * events for this voice from the queue
     */
    if (vs->envPhase == AL_PHASE_ATTACK) {
        thisNode = seqp->evtq.allocList.next;

        while (thisNode != 0) {
            nextNode = thisNode->next;
            thisItem = (N_ALEventListItem *)thisNode;
            nextItem = (N_ALEventListItem *)nextNode;

            if (thisItem->evt.type == AL_SEQP_ENV_EVT) {
                if (thisItem->evt.msg.vol.voice == voice) {
                    if (nextItem) {
                        nextItem->delta += thisItem->delta;
                    }

                    /* inlined alUnlink(thisNode) */
                    element = thisNode;
                    if (element->next != 0) {
                        element->next->prev = element->prev;
                    }
                    if (element->prev != 0) {
                        element->prev->next = element->next;
                    }

                    /* inlined alLink(thisNode, &seqp->evtq.freeList) */
                    linkElement = thisNode;
                    after = &seqp->evtq.freeList;
                    linkElement->next = after->next;
                    linkElement->prev = after;
                    if (after->next != 0) {
                        after->next->prev = linkElement;
                    }
                    after->next = linkElement;
                }
            }

            thisNode = nextNode;
        }
    }

    vs->velocity = 0;
    vs->envPhase = AL_PHASE_RELEASE;
    vs->envGain = 0;
    vs->envEndTime = seqp->curTime + deltaTime;

    n_alSynSetPriority(voice, 0); /* make candidate for stealing */
    n_alSynSetVol(voice, 0, deltaTime);

    evt.type = AL_NOTE_END_EVT;
    evt.msg.note.voice = voice;

    deltaTime += AL_USEC_PER_FRAME * 2;

    n_alEvtqPostEvent(&seqp->evtq, &evt, deltaTime, 0);
}
// void __n_seqpReleaseVoice(void *arg0, void *arg1, s32 arg2) {
//     void *sp3C;
//     s16 sp38;
//     void *sp34;
//     void *sp30;
//     void *sp2C;
//     void *sp28;
//     void *sp24;
//     void *sp20;
//     void *sp1C;
//     void *sp18;
//
//     sp34 = arg1->unk10;
//     if (sp34->unk38 == 0) {
//         sp30 = arg0->unk50;
//         if (sp30 != 0) {
// loop_2:
//             sp2C = *sp30;
//             sp28 = sp30;
//             sp24 = sp2C;
//             if ((sp28->unkC == 6) && (sp28->unk10 == arg1)) {
//                 if (sp24 != 0) {
//                     sp24->unk8 = (s32) (sp24->unk8 + sp28->unk8);
//                 }
//                 sp20 = sp30;
//                 if (sp20->unk0 != 0) {
//                     sp20->unk0->unk4 = (s32) sp20->unk4;
//                 }
//                 if (sp20->unk4 != 0) {
//                     *sp20->unk4 = (s32) sp20->unk0;
//                 }
//                 sp1C = sp30;
//                 sp18 = arg0 + 0x48;
//                 sp1C->unk0 = (s32) *sp18;
//                 sp1C->unk4 = sp18;
//                 if (*sp18 != 0) {
//                     (*sp18)->unk4 = sp1C;
//                 }
//                 *sp18 = sp1C;
//             }
//             sp30 = sp2C;
//             if (sp30 != 0) {
//                 goto loop_2;
//             }
//         }
//     }
//     sp34->unk37 = (u8)0;
//     sp34->unk38 = (u8)3;
//     sp34->unk34 = (u8)0;
//     sp34->unk28 = (s32) (arg0->unk1C + arg2);
//     n_alSynSetPriority(arg1, 0);
//     n_alSynSetVol(arg1, 0, arg2);
//     sp38 = 5;
//     sp3C = arg1;
//     arg2 = arg2 + 0x7D00;
//     n_alEvtqPostEvent(arg0 + 0x48, &sp38, arg2, 0);
// }

u8 func_1001ADA4(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime killTime) {
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    ALMicroTime itemTime = 0;
    u8 needsNoteKill = TRUE;
    ALLink *element;
    ALLink *linkElement;

    thisNode = seqp->evtq.allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (N_ALEventListItem *)thisNode;
        itemTime += thisItem->delta;

        if (thisItem->evt.type == AL_NOTE_END_EVT) {
            if (thisItem->evt.msg.note.voice == voice) {
                if (itemTime > killTime) {
                    if ((N_ALEventListItem *)nextNode != 0) {
                        ((N_ALEventListItem *)nextNode)->delta += thisItem->delta;
                    }

                    element = thisNode;
                    if (element->next != 0) {
                        element->next->prev = element->prev;
                    }
                    if (element->prev != 0) {
                        element->prev->next = element->next;
                    }

                    linkElement = thisNode;
                    {
                        ALLink *after = &seqp->evtq.freeList;
                        linkElement->next = after->next;
                        linkElement->prev = after;
                        if (after->next != 0) {
                            after->next->prev = linkElement;
                        }
                        after->next = linkElement;
                    }
                } else {
                    needsNoteKill = FALSE;
                }
                break;
            }
        }
        thisNode = nextNode;
    }

    return needsNoteKill;
}

N_ALVoiceState *__n_mapVoice(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 channel)
{
    N_ALVoiceState  *vs = seqp->vFreeList;

    if (seqp->usedVoices > seqp->maxVoices) {
        return NULL;
    }

    if (vs) {

        seqp->vFreeList = vs->next;

        vs->next = 0;

        if (!seqp->vAllocHead)
            seqp->vAllocHead = vs;
        else
            seqp->vAllocTail->next = vs;

        seqp->vAllocTail = vs;

        vs->channel             = channel;
        vs->key                 = key;
        vs->velocity            = vel;
        vs->voice.unk10         = vs; // this isn't right

        seqp->usedVoices++;
    }

    return vs;
}

N_ALVoiceState *func_1001AFEC(N_ALSeqPlayer *seqp, u8 key, u8 channel) {
    N_ALVoiceState *vs;

    vs = seqp->vAllocHead;
    if (vs != NULL) {
        do {
            if ((vs->key == key) && (vs->channel == channel) && (vs->phase != 3) && (vs->phase != 4)) {
                return vs;
            }
            vs = vs->next;
        } while (vs != NULL);
    }
    return NULL;
}

ALSound *func_1001B07C(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 chan) {
    ALInstrument *inst = seqp->chanState[chan].instrument;
    s32 l = 1;
    s32 r;
    s32 i;
    ALKeyMap *keymap;

    if (inst == NULL) {
        return NULL;
    }

    r = inst->soundCount;

    while (r >= l) {
        i = (l + r) / 2;

        keymap = inst->soundArray[i - 1]->keyMap;

        if (key >= keymap->keyMin && key <= keymap->keyMax &&
            vel >= keymap->velocityMin && vel <= keymap->velocityMax) {
            return inst->soundArray[i - 1];
        } else if (key < keymap->keyMin ||
                   (vel < keymap->velocityMin && key <= keymap->keyMax)) {
            r = i - 1;
        } else {
            l = i + 1;
        }
    }

    return NULL;
}

s16 __n_vsVol(N_ALVoiceState *vs, N_ALSeqPlayer *seqp)
{
    u32     t1,t2;

    t1 = (vs->tremelo*vs->velocity*vs->envGain) >> 6;
    t2 = (vs->sound->sampleVolume*seqp->vol*
          seqp->chanState[vs->channel].vol) >> 14;

    if (seqp->chanState[vs->channel].unkD != 0xFF) {
        t2 = ((seqp->chanState[vs->channel].unkD * t2) + 1) >> 8;
    }

    t1 *= t2;
    t1 >>= 15;

    return t1;
}

/* Non-matching C placeholders for asm/nonmatchings/init_1AAE0/func_1001B310.s. */
s32 func_1001B310(N_ALVoiceState *arg0, N_ALSeqPlayer *arg1) {
    s32 sp14;
    s32 sp10;

    sp14 = arg1->chanState[arg0->channel].fxmix & 0x80;
    sp10 = (s32)(*(f32 *)((s32)arg1 + 0x80) * ((s32)(*(f32 *)((s32)arg1 + 0x7C) * 127.0f) + (arg1->chanState[arg0->channel].fxmix & 0x7F)));
    return (MAX(0, MIN(0x7F, sp10)) | sp14) & 0xFF;
}
// NON-MATCHING: missing a move
// s32 func_1001B310(struct25 *arg0, struct26 *arg1) {
//     s32 sp14;
//     s32 sp10;
//
//     sp14 = arg1->unk60[arg0->unk35].unkA & 0x80;
//     sp10 = ((arg1->unk60[arg0->unk35].unkA & 0x7F) + (s32) (arg1->unk7C * 127.0f)) * arg1->unk80;
//
//     return (MAX(0, MIN(127, sp10)) | sp14) & 0xff;
// }

ALMicroTime __n_vsDelta(N_ALVoiceState *vs, ALMicroTime t) {
  /*
   * If we are interrupting a previously set envelope segment, we
   * need to recalculate the segment end time given the current
   * time. Note: this routine assumes that the voice is currently
   * playing.
   */

  s32 delta = vs->envEndTime - t;

  if (delta >= 0) {
      return delta;
  } else {
      return AL_GAIN_CHANGE_TIME;
  }
}

ALPan __n_vsPan(N_ALVoiceState *vs, N_ALSeqPlayer *seqp)
{
    s32 tmp;

    tmp = seqp->chanState[vs->channel].pan - AL_PAN_CENTER +
        vs->sound->samplePan;
    tmp = MAX(tmp, AL_PAN_LEFT);
    tmp = MIN(tmp, AL_PAN_RIGHT);

    return (ALPan) tmp;
}

// not vanilla
/* Non-matching C placeholders for asm/nonmatchings/init_1AAE0/__n_initFromBank.s. */
void __n_initFromBank(N_ALSeqPlayer *seqp, ALBank *b)
{
    s32 i;
    ALInstrument *inst = 0;

    for (i = 1; !inst; i++) {
        inst = b->instArray[i];
    }

    for (i = 0; i < seqp->maxChannels; i++) {
        __n_resetPerfChanState(seqp, i);
    }

    if (b->percussion) {
        __n_resetPerfChanState(seqp, i);
    }
}

void __n_initChanState(N_ALSeqPlayer *seqp)
{
    int i;

    for (i = 0; i < seqp->maxChannels; i++)
    {
        seqp->chanState[i].instrument = 0;
        __n_resetPerfChanState (seqp, i);
    }
}

void __n_resetPerfChanState(N_ALSeqPlayer *seqp, s32 chan) {
    seqp->chanState[chan].fxmix = 0;
    seqp->chanState[chan].pan = AL_PAN_CENTER;
    seqp->chanState[chan].vol = AL_VOL_FULL;
    seqp->chanState[chan].priority = AL_DEFAULT_PRIORITY;
    seqp->chanState[chan].sustain = 0;
    seqp->chanState[chan].bendRange = 200;
    seqp->chanState[chan].pitchBend = 1.0f;
    seqp->chanState[chan].unk17 = 0;
    seqp->chanState[chan].unkD = 255;
    seqp->chanState[chan].unkE = 255;
    seqp->chanState[chan].unkF = 0;
    seqp->chanState[chan].unkB = 0;
    seqp->chanState[chan].unk16 = 0;
    seqp->chanState[chan].unk15 = 0;
    seqp->chanState[chan].unk14 = 0;
    seqp->chanState[chan].unk8 = 0;
}

typedef struct {
    ALInstrument *instrument;
    s16 bendRange;
    u8 pan;
    u8 priority;
    u8 unk8;
    u8 vol;
    u8 fxmix;
    u8 unkB;
    u8 sustain;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    u8 unk14;
    s8 unk15;
    u8 unk16;
    u8 unk17;
    f32 pitchBend;
    ALMicroTime attackTime;
    ALMicroTime decayTime;
    ALMicroTime releaseTime;
    u8 unk28;
    u8 attackVolume;
    u8 decayVolume;
    u8 unk2B;
    u8 tremType;
    u8 tremRate;
    u8 tremDepth;
    u8 tremDelay;
    u8 vibType;
    u8 vibRate;
    u8 vibDepth;
    u8 vibDelay;
    u8 pad34;
    u8 unk35;
    u8 missingInstrument;
    u8 pad37;
    s16 program;
    u8 pad3A[2];
} ConkerALChanState;

s32 func_1001B7D0(N_ALSeqPlayer *seqp, s32 program, s32 chan)
{
    ALSound *sound;
    ALInstrument *inst;
    s32 i;

    inst = (ALInstrument *)func_1001BD34(seqp->drvr, &seqp->bank->instArray[program], -1);

    if (((ConkerALChanState *)seqp->chanState)[chan].instrument != NULL) {
        ((void (*)(void *))seqp->drvr->unk34)(
            seqp->bank->instArray[((ConkerALChanState *)seqp->chanState)[chan].program]);
        ((ConkerALChanState *)seqp->chanState)[chan].instrument = NULL;
    }

    if (inst != NULL) {
        for (i = 0; i < inst->soundCount; i++) {
            sound = inst->soundArray[i];
            if ((u32)sound->envelope < 0x100000) {
                func_10012C5C(sound, (s32)inst, (s32)seqp->drvr->unk38);
            }
        }
        sound = inst->soundArray[0];
    }

    if (inst != NULL) {
        if (inst->soundCount == 0) {
            return 0;
        }

        if (sound != NULL) {
            ((ConkerALChanState *)seqp->chanState)[chan].attackTime = sound->envelope->attackTime;
            ((ConkerALChanState *)seqp->chanState)[chan].decayTime = sound->envelope->decayTime;
            ((ConkerALChanState *)seqp->chanState)[chan].releaseTime = sound->envelope->releaseTime;
            ((ConkerALChanState *)seqp->chanState)[chan].attackVolume = sound->envelope->attackVolume;
            ((ConkerALChanState *)seqp->chanState)[chan].decayVolume = sound->envelope->decayVolume;
        }

        ((ConkerALChanState *)seqp->chanState)[chan].pan = inst->pan;
        ((ConkerALChanState *)seqp->chanState)[chan].vol = inst->volume;
        ((ConkerALChanState *)seqp->chanState)[chan].priority = inst->priority;
        ((ConkerALChanState *)seqp->chanState)[chan].bendRange = inst->bendRange;
        ((ConkerALChanState *)seqp->chanState)[chan].tremType = inst->tremType;
        ((ConkerALChanState *)seqp->chanState)[chan].tremRate = inst->tremRate;
        ((ConkerALChanState *)seqp->chanState)[chan].tremDepth = inst->tremDepth;
        ((ConkerALChanState *)seqp->chanState)[chan].tremDelay = inst->tremDelay;
        ((ConkerALChanState *)seqp->chanState)[chan].vibType = inst->vibType;
        ((ConkerALChanState *)seqp->chanState)[chan].vibRate = inst->vibRate;
        ((ConkerALChanState *)seqp->chanState)[chan].vibDepth = inst->vibDepth;
        ((ConkerALChanState *)seqp->chanState)[chan].vibDelay = inst->vibDelay;
        ((ConkerALChanState *)seqp->chanState)[chan].missingInstrument = FALSE;
        ((ConkerALChanState *)seqp->chanState)[chan].instrument = inst;
    } else {
        ((ConkerALChanState *)seqp->chanState)[chan].missingInstrument = TRUE;
    }

    ((ConkerALChanState *)seqp->chanState)[chan].unk2B = 0;
    ((ConkerALChanState *)seqp->chanState)[chan].unk28 = 0;
    ((ConkerALChanState *)seqp->chanState)[chan].unk35 = 0;
    ((ConkerALChanState *)seqp->chanState)[chan].program = program;

    if (inst == NULL) {
        return 1;
    }
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/init_1AAE0/func_1001BD34.s. */
s32 func_1001BD34(void *arg0, void *arg1, s32 arg2) {
    void *sp1C;
    s32 sp18;

    sp18 = 0;
    sp1C = (*(void *(**)(void))((s32)arg0 + 0x28))();
    if (sp1C != NULL) {
        if (arg2 == -1) {
            sp18 = ((s32 (*)(void *, s32))sp1C)(arg1, 1);
        } else {
            sp18 = ((s32 (*)(s32, s32))sp1C)(*(s32 *)arg1 + (arg2 * 4) + 0x10, 0);
        }
        if ((sp18 != 0) && ((sp18 & 0xFF000003) != 0x80000000)) {
            return 0;
        }
        goto return_sp18;
    }
    return 0;
return_sp18:
    return sp18;
}
// s32 func_1001BD34(void *arg0, void *arg1, s32 arg2) {
//     void *sp1C;
//     s32 sp18;
//     s32 phi_v0;
//
//     sp18 = 0;
//     sp1C = arg0->unk28();
//     if (sp1C == 0) {
//         return 0;
//     }
//     if (arg2 == -1) {
//         phi_v0 = sp1C(arg1, 1);
//     } else {
//         phi_v0 = sp1C(*arg1 + (arg2 * 4) + 0x10, 0);
//     }
//     sp18 = phi_v0;
//     if ((sp18 != 0) && ((sp18 & 0xFF000003) != 0x80000000)) {
//         return 0;
//     }
//     return sp18;
// }

void func_1001BE1C(void *arg0, s32 *arg1, s32 arg2) {
    if (arg2 == -1) {
        (*(void (**)(s32 *))((s32)arg0 + 0x30))(arg1);
    } else {
        (*(void (**)(s32))((s32)arg0 + 0x30))(arg1[arg2 + 4]);
    }
}

/* Non-matching C placeholders for asm/nonmatchings/init_1AAE0/__n_seqpStopOsc.s. */
void __n_seqpStopOsc(N_ALSeqPlayer *seqp, N_ALVoiceState *vs)
{
    N_ALEventListItem *thisNode;
    N_ALEventListItem *nextNode;
    s16 evtType;
    ALLink *element;
    ALLink *linkElement;
    ALLink *after;

    thisNode = (N_ALEventListItem *)seqp->evtq.allocList.next;

    while (thisNode) {
        nextNode = (N_ALEventListItem *)thisNode->node.next;
        evtType = thisNode->evt.type;

        if (evtType == CONKER_AL_TREM_OSC_EVT || evtType == CONKER_AL_VIB_OSC_EVT) {
            if (thisNode->evt.msg.osc.vs == vs) {
                (*seqp->stopOsc)(thisNode->evt.msg.osc.oscState);

                /* inlined alUnlink */
                element = (ALLink *)thisNode;
                if (element->next != 0) {
                    element->next->prev = element->prev;
                }
                if (element->prev != 0) {
                    element->prev->next = element->next;
                }

                if (nextNode) {
                    nextNode->delta += thisNode->delta;
                }

                /* inlined alLink to freeList */
                linkElement = (ALLink *)thisNode;
                after = &seqp->evtq.freeList;
                linkElement->next = after->next;
                linkElement->prev = after;
                if (after->next != 0) {
                    after->next->prev = linkElement;
                }
                after->next = linkElement;

                if (evtType == CONKER_AL_TREM_OSC_EVT) {
                    vs->flags &= 0xfe;
                } else { /* must be a AL_VIB_OSC_EVT */
                    vs->flags &= 0xfd;
                }

                if (!vs->flags) {
                    return;  /* there should be no more events */
                }
            }
        }

        thisNode = nextNode;
    }
}
