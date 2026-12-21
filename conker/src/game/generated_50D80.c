#include <ultra64.h>

/* Retail C recoveries and remaining placeholders for asm/50D80.s. */

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9;
    u16 unkA;
} Struct15024130;

extern Struct15024130 *D_800C3D50;
void func_1502A8A0(s32, s32, s32, s32, s32);

void func_150238D0() {
}

typedef struct {
    u8 group;
    u8 channel;
    u8 stopAtSequenceEnd;
    u8 retained03;
    u16 remaining;
    u16 duration;
    u16 fadeIn;
    u16 fadeOut;
    u16 volume;
    u8 sequenceId;
    u8 retained0F;
} SequenceSoundState50D80;

typedef struct {
    u16 soundId;
    s16 x, y, z;
    u16 range;
    s16 falloff;
    s32 volume;
    u32 flags;
    s32 callback;
    SequenceSoundState50D80 *state;
    s32 userData;
    s16 cents;
    u8 pan, mix;
    u16 handle, retained26;
    s32 retained28;
    f32 pitch;
} SequenceSoundRecord50D80;

typedef struct {
    f32 x, y, z;
    u8 retained0C[0x2C];
    f32 verticalOffset;
    u8 retained3C[8];
} SequenceSoundValues50D80;

extern s32 D_800C35B0[], D_800C3640[], D_800BE9E4;
extern u8 D_800C35E8[], D_800C3C88, D_800C3C89;
extern u8 *D_800C3958[];
void func_10004074(void *allocation);

/* func_1000FA64 registers this callback with the sound state at record+0x18.
 * func_10011624 supplies volume and sound-ID outputs in words three and seven.
 * Return one after releasing the state, asking that dispatcher to remove it.
 */
s32 func_150238D8(SequenceSoundRecord50D80 *record, s32 *callbackValue,
        s32 *volume, s32 *pan, s32 *cents, s32 *mix, u16 *soundId) {
    SequenceSoundState50D80 *state;
    SequenceSoundValues50D80 *values;
    s32 remaining;
    s32 fade;
    s32 duration;
    u32 baseVolume;

    state = record->state;
    if ((state->stopAtSequenceEnd != 0 &&
         D_800C35B0[state->group] >= D_800C3640[state->group]) ||
        (record->flags & 0x80) != 0) {
        *volume = 0;
        *soundId = 0;
        func_10004074(state);
        return 1;
    }
    /* D_800C35E8 holds the active sequence ID for each group. */
    if (state->sequenceId == D_800C35E8[state->group] &&
        D_800C3958[state->group] != NULL) {
        record->x = (s16)(s32)((SequenceSoundValues50D80 *)D_800C3958[state->group])[state->channel].x;
        values = &((SequenceSoundValues50D80 *)D_800C3958[state->group])[state->channel];
        record->y = (s16)(s32)(values->verticalOffset + values->y);
        record->z = (s16)(s32)((SequenceSoundValues50D80 *)D_800C3958[state->group])[state->channel].z;
    }
    remaining = state->remaining;
    if (remaining != 0xFFFF) {
        if (D_800BE9E4 < remaining) {
            /* The retail SUBU and SH wrap even for a negative frame step. */
            state->remaining = (u32)remaining - (u32)D_800BE9E4;
        } else {
            *volume = 0;
            *soundId = 0;
            func_10004074(state);
            return 1;
        }
    }
    baseVolume = state->volume;
    *volume = baseVolume;
    fade = state->fadeOut;
    remaining = state->remaining;
    if (remaining < fade) {
        if (remaining != 0) {
            *volume = (baseVolume * (u32)remaining) / (u32)fade;
        }
    } else {
        fade = state->fadeIn;
        if (fade != 0) {
            duration = state->duration;
            if (duration - fade < remaining) {
                *volume = ((u32)*volume * ((u32)duration - (u32)remaining)) / (u32)fade;
            }
        }
    }
    if (state->remaining != 0xFFFF && D_800C3C88 != 0) {
        *volume = ((u32)*volume * D_800C3C89) / 30U;
        if (D_800BE9E4 >= D_800C3C89) {
            *volume = 0;
            *soundId = 0;
            func_10004074(state);
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s8 tag;
    u8 delta;
    s16 value;
    s8 filter4;
    s8 filter5;
    s16 mode;
} SequenceSearchRecord50D80;
/* Keep the existing caller's output view and eleven-word function type. */
typedef struct {
    u8 pad00[5];
    s8 colorIndex;
    s16 mode;
} SequenceEvent49D30;
extern SequenceSearchRecord50D80 *D_800C3688[][30];
extern u16 *D_800C35D8[];
extern s32 D_800C3640[];

s32 func_15023BB0(u8 *previous, s32 tag, s32 index, SequenceEvent49D30 **output,
                 s32 check_value, s32 value, s32 check4, s32 value4,
                 s32 check5, s32 value5, s32 slot) {
    SequenceSearchRecord50D80 *base;
    SequenceSearchRecord50D80 *current;
    u32 count;
    s32 time;
    s32 delta;
    s32 offset;

    base = D_800C3688[slot][index];
    if (base != NULL) {
        count = D_800C35D8[slot][index];
        current = base + 4;
        offset = (s32)((u8 *)current - (u8 *)base);
        time = base->value;
        while ((u32)(offset >> 3) < count) {
            delta = current->delta;
            if (delta == 0 && current->tag == 0) {
                time = current->value;
            } else {
                if ((u32)previous < (u32)current && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4)) &&
                    (check5 == 0 || (check5 == 1 && current->filter5 == value5))) {
                    *output = (SequenceEvent49D30 *)current;
                    return time;
                }
                while (delta == 0) {
                    if (current->tag == 0) {
                        time = current->value;
                        break;
                    }
                    offset += 8;
                    current++;
                    if ((u32)(offset >> 3) >= count) {
                        delta = current->delta;
                        break;
                    }
                    if ((u32)previous < (u32)current && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4)) &&
                        (check5 == 0 || (check5 == 1 && current->filter5 == value5))) {
                        *output = (SequenceEvent49D30 *)current;
                        return time;
                    }
                    delta = current->delta;
                }
                time += delta;
            }
            offset += 8;
            current++;
        }
    }
    *output = NULL;
    return D_800C3640[slot];
}

extern s32 D_800C35B0[];

/* Publish the last matching event at/before time and the first later event. */
void func_15023DE0(SequenceSearchRecord50D80 **before,
                  SequenceSearchRecord50D80 **after, s32 *before_time,
                  s32 *after_time, s32 index, s32 tag,
                  s32 check_value, s32 value, s32 check4, s32 value4,
                  s32 current_time, s32 slot) {
    SequenceSearchRecord50D80 *base;
    SequenceSearchRecord50D80 *current;
    u32 count;
    s32 time;
    s32 delta;
    s32 offset;
    s32 inner_time;

    if (before != NULL) {
        *before = NULL;
    }
    *after = NULL;
    if (before_time != NULL) {
        *before_time = 0;
    }
    *after_time = D_800C3640[slot];
    base = D_800C3688[slot][index];
    if (base != NULL) {
        count = D_800C35D8[slot][index];
        current = base + 4;
        offset = (s32)((u8 *)current - (u8 *)base);
        time = base->value;
        while ((u32)(offset >> 3) < count) {
            delta = current->delta;
            if (delta == 0 && current->tag == 0) {
                time = current->value;
            } else {
                if (current_time >= time && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                    if (before != NULL) {
                        *before = current;
                    }
                    if (before_time != NULL) {
                        *before_time = time;
                    }
                }
                if (current_time < time && current->tag == tag &&
                    (check_value == 0 || (check_value == 1 && current->value == value)) &&
                    (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                    *after = current;
                    *after_time = time;
                    return;
                }
                count = D_800C35D8[slot][index];
                offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                delta = current->delta;
                while (delta == 0) {
                    if (current->tag == 0) {
                        time = current->value;
                        break;
                    }
                    offset += 8;
                    current++;
                    if ((u32)(offset >> 3) >= count) {
                        delta = current->delta;
                        break;
                    }
                    inner_time = D_800C35B0[slot];
                    if (inner_time >= time && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                        if (before != NULL) {
                            *before = current;
                        }
                        if (before_time != NULL) {
                            *before_time = time;
                        }
                        count = D_800C35D8[slot][index];
                        offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                    } else if (inner_time < time && current->tag == tag &&
                        (check_value == 0 || (check_value == 1 && current->value == value)) &&
                        (check4 == 0 || (check4 == 1 && current->filter4 == value4))) {
                        *after = current;
                        *after_time = time;
                        return;
                    }
                    delta = current->delta;
                }
                time += delta;
            }
            offset += 8;
            current++;
        }
    }
}

void func_15024130(s32 count, s32 arg1) {
    s32 i;

    for (i = 0; i < count; i++) {
        Struct15024130 *entry = &D_800C3D50[i];

        func_1502A8A0(entry->unk0, entry->unk8, entry->unkA, entry->unk4, arg1);
    }
}

extern u16 D_800C3C9A;

/* Insert a record before the first equal or greater sort key. */
void func_150241B4(Struct15024130 *entries, s32 *count, s32 value,
                   s32 tag, s32 parameter, s32 priority, s32 context) {
    s32 size = *count;
    s32 index = size;
    s32 i;
    if (size >= D_800C3C9A) {
        func_15024130(size, context);
        *count = 0;
        return;
    }
    for (i = 0; i < size; i++) {
        if (entries[i].unk4 >= priority) {
            index = i;
            break;
        }
    }
    for (i = size - 1; i >= index; i--) entries[i + 1] = entries[i];
    entries[index].unk0 = value;
    entries[index].unk8 = tag;
    entries[index].unk4 = priority;
    entries[index].unkA = parameter;
    *count = *count + 1;
}

extern u8 D_800C3C8C, D_800C35EA[], D_800C3638, D_800C363A[], D_800C35C0[];
extern s32 D_800C35B8[];

/* Submit crossed sequence events in the opcode-0x11 or ordinary-event pass.
 * A capacity flush drops the event that triggered it, as the original helper does.
 */
void func_150242F8(s32 pass, s32 group) {
    SequenceSearchRecord50D80 **streamCell;
    SequenceSearchRecord50D80 *base;
    SequenceSearchRecord50D80 *event;
    s32 queuedCount;
    s32 time;
    s32 now;
    s32 channel;
    /* The command index dies before the same word carries its next byte delta. */
    s32 indexOrDelta;
    s32 offset;
    u32 count;
    s32 channels;

    if (D_800C3C8C == 2 || D_800C35EA[group] != 1 || D_800C3C9A == 0) return;
    D_800C3638 = 0;
    queuedCount = 0;
    channels = D_800C363A[group];
    channel = 0;
    if (channels > 0) {
        streamCell = D_800C3688[group];
        do {
            base = *streamCell;
            if (base != NULL) {
                now = D_800C35B0[group];
                if (D_800C35B8[group] != now) {
                    event = base + 4;
                    count = D_800C35D8[group][channel];
                    offset = (s32)((u8 *)event - (u8 *)base);
                    indexOrDelta = offset >> 3;
                    /* Markers are signed halfwords; accumulated event time is 32 bits. */
                    time = base->value;
                    if ((u32)indexOrDelta < count) {
                        do {
                            if (event->delta == 0 && event->tag == 0) {
                                time = event->value;
                            } else {
                                if (now >= time && D_800C35B8[group] < time) {
                                    while ((u32)indexOrDelta < count) {
                                        if ((pass == 0 && event->tag != 0x11) ||
                                            (pass == 1 && event->tag == 0x11)) {
                                            func_150241B4(D_800C3D50, &queuedCount, (s32)event,
                                                channel, indexOrDelta, time, group);
                                        }
                                        indexOrDelta = event->delta;
                                        if (indexOrDelta != 0 || (indexOrDelta == 0 && event->tag == 0)) break;
                                        event++;
                                        offset = (s32)((u8 *)event - (u8 *)*streamCell);
                                        count = D_800C35D8[group][channel];
                                        indexOrDelta = offset >> 3;
                                    }
                                    /* Dispatch can change the live clock and sequence tables. */
                                    now = D_800C35B0[group];
                                }
                                if (now < time) break;
                                indexOrDelta = event->delta;
                                count = D_800C35D8[group][channel];
                                offset = (s32)((u8 *)event - (u8 *)*streamCell);
                                if (indexOrDelta == 0) {
                                    do {
                                        if (event->tag == 0) {
                                            time = event->value;
                                            break;
                                        }
                                        offset += 8;
                                        event++;
                                        indexOrDelta = event->delta;
                                        if ((u32)(offset >> 3) >= count) break;
                                    } while (indexOrDelta == 0);
                                }
                                time = (s32)((u32)time + indexOrDelta);
                            }
                            offset += 8;
                            indexOrDelta = offset >> 3;
                            event++;
                        } while ((u32)indexOrDelta < count);
                        channels = D_800C363A[group];
                    }
                }
            }
            channel++;
            streamCell++;
        } while (channel < channels);
    }
    func_15024130(queuedCount, group);
    D_800C3638 = 1;
    if (pass == 0) D_800C35C0[group] = 1;
}

s32 func_1502460C() {
    return 0;
}

s32 func_150265CC() {
    return 0;
}

extern u8 D_80084110[][3], D_800C3C8A, D_800C3E78;
extern u16 D_800C3C8E;
void *allocate_memory(s32, s32, s32, s32);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_1000E134(s32);
void func_1000D96C(s32, s32, s32);
s32 func_1000E588(s32, s32, s32);
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000DF68(s32, s32, s32);
s32 func_1000E654(s32, s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
void func_1517EE40(s32, s32, s32, s32, s8, s32);
void func_1503DE70(u8 *, s32, s32);
void func_15060F28(u8 *, s32);
void *func_150F5420(u32, u32, u32, s32);
void func_15178EFC(s32);
void func_151D66F0(s32, s32);
void func_1518894C(s32, s32, s32);
void func_15188810(u8 *, s32, s32);
void func_15188AD0(s32);
void func_151557FC(s32, s32, f32);
void func_15155F90(void);

#define NEXT_EVENT(out, match, key, check4, arg4, check5, arg5)                                            \
    func_15023BB0((u8 *)SEQ_EVENT, SEQ_EVENT->tag, channel, &(out), match, key, check4, arg4, check5,      \
                  arg5, group)
#define SEQ_EVENT ((SequenceSearchRecord50D80 *)value)
/* IDO uses SLLV, which only consumes the low five shift bits. */
#if defined(__sgi)
#define MUSIC_MASK (1U << (SEQ_EVENT->filter5 + 31))
#else
#define MUSIC_MASK (1U << ((SEQ_EVENT->filter5 + 31) & 31))
#endif

/* Final sequence handler. The router sets seek when restoring state at a later time. */
s32 func_15029BB8(s32 value, s32 channel, s32 parameter, s32 time, s32 group, u8 *primary, u8 *secondary,
                  u8 *record, s32 flags, s32 seek) {
    s32 volume, duration;
    SequenceSoundState50D80 *sound;
    s32 marker;
    SequenceEvent49D30 *nextSound;
    s32 range, fadeOut, fadeIn, soundFlags;
    s32 ticks, colorMode;
    SequenceEvent49D30 *music;
    f32 rate, blend, interval;
    SequenceEvent49D30 *motion;
    s32 loop, animation;
    SequenceSearchRecord50D80 *after;
    s32 colorTicks;
    SequenceSearchRecord50D80 *before;
    s32 afterTime;
    s32 entry;
    SequenceEvent49D30 *effect;
    s32 start, end, finish;
    s32 action, mode;
    SequenceEvent49D30 *nextAction;
    s32 remaining;
    SequenceEvent49D30 *timer;

    if (6 == SEQ_EVENT->tag || SEQ_EVENT->tag == 10) {
        nextSound = NULL;
        soundFlags = 0;
        if (SEQ_EVENT->filter4 == 0 || SEQ_EVENT->tag == 6) {
            if (SEQ_EVENT->mode == 0)
                volume = 255;
            else {
                volume = SEQ_EVENT->mode & 255;
                volume = volume < 0 ? 0 : (volume > 255 ? 255 : volume);
            }
            duration = NEXT_EVENT(nextSound, 1, SEQ_EVENT->value, 1, 1, 0, 0) - time;
            if (SEQ_EVENT->tag == 6)
                duration = 0xFFFF;
            else if (!nextSound)
                duration = 0xFFFF;
            if (seek && (SEQ_EVENT->tag != 10 || nextSound))
                return 1;
            /* Sound tags 6 and 10 share the callback but use different lifetimes. */
            range = SEQ_EVENT->filter5 * 50;
            fadeOut = 0;
            fadeIn = 0;
            if (SEQ_EVENT->tag == 10) {
                marker = NEXT_EVENT(nextSound, 1, SEQ_EVENT->value, 1, 2, 0, 0);
                if (nextSound && marker - time < duration)
                    fadeIn = marker - time;
                marker = NEXT_EVENT(nextSound, 1, SEQ_EVENT->value, 1, 3, 0, 0);
                if (nextSound) {
                    marker -= time;
                    if (marker < duration)
                        fadeOut = duration - marker;
                }
            } else if (SEQ_EVENT->filter4 == 2)
                soundFlags = 0x800;
            else
                soundFlags = 0x400;
            sound = allocate_memory(sizeof(*sound), 1, 0, 0);
            if (sound) {
                sound->sequenceId = D_800C35E8[group];
                sound->group = group;
                sound->remaining = duration;
                sound->duration = duration;
                sound->channel = channel;
                sound->fadeIn = fadeIn;
                sound->fadeOut = fadeOut;
                sound->volume = volume * 0x7FFF >> 8;
                sound->stopAtSequenceEnd = SEQ_EVENT->tag == 10;
                func_1000FA64((u16)SEQ_EVENT->value, (s16)(s32)((SequenceSoundValues50D80 *)record)->x,
                              (s16)(s32)((SequenceSoundValues50D80 *)record)->y,
                              (s16)(s32)((SequenceSoundValues50D80 *)record)->z, sound->volume, 32000,
                              31000, (s32)func_150238D8, sound, 0, soundFlags, range);
            }
        }
    } else if (8 == SEQ_EVENT->tag) {
        if (SEQ_EVENT->filter4 == 0) {
            if (seek && func_1000E134(SEQ_EVENT->value))
                return 1;
            func_1000D96C(SEQ_EVENT->value, 0, 0);
            /* Retail still checks the mode after starting playback. */
            if (SEQ_EVENT->mode != 0)
                return 1;
        } else if (SEQ_EVENT->filter4 == 1) {
            func_1000E588(SEQ_EVENT->value, SEQ_EVENT->mode * 100, MUSIC_MASK);
        } else if (SEQ_EVENT->filter4 == 2) {
            func_1000DF68(SEQ_EVENT->value, SEQ_EVENT->mode * 328, 1);
        } else if (SEQ_EVENT->filter4 == 3) {
            /* No operation for this marker. */
        } else if (SEQ_EVENT->filter4 == 4) {
            ticks = NEXT_EVENT(music, 1, SEQ_EVENT->value, 1, 5, 1, SEQ_EVENT->filter5) - time;
            if (seek)
                func_1000E588(SEQ_EVENT->value, SEQ_EVENT->mode, MUSIC_MASK);
            else
                func_1000E46C(SEQ_EVENT->value, SEQ_EVENT->mode, MUSIC_MASK, ticks);
        } else if (SEQ_EVENT->filter4 == 6) {
            ticks = NEXT_EVENT(music, 1, SEQ_EVENT->value, 1, 7, 0, 0) - time;
            if (ticks < 2)
                ticks = 1;
            func_1000DF68(SEQ_EVENT->value, SEQ_EVENT->mode * 328, ticks);
        } else if (SEQ_EVENT->filter4 == 8)
            func_1000E654(SEQ_EVENT->value, SEQ_EVENT->mode + 1, 0, -1);
        else if (SEQ_EVENT->filter4 == 9)
            func_1000DE1C(SEQ_EVENT->value, 0);
    } else if (SEQ_EVENT->tag == 2) {
        if (!primary)
            return 1;
        interval = NEXT_EVENT(motion, 0, 0, 0, 0, 0, 0) - time;
        if (!SEQ_EVENT->filter4) {
            if (!*(u8 **)(primary + 0x2D0))
                return 1;
            blend = 5.0f;
            animation = SEQ_EVENT->value;
            if (SEQ_EVENT->mode > 0)
                blend = SEQ_EVENT->mode - 1;
            if (time == D_800C3C8E)
                blend = 0;
            if (seek)
                blend = 0;
            if (motion) {
                loop = ((SequenceSearchRecord50D80 *)motion)->filter4 == 0;
                if (1 == ((SequenceSearchRecord50D80 *)motion)->filter4) {
                    if (1 == motion->colorIndex)
                        loop = 1;
                }
            } else
                loop = 1;
            if (animation != *(u16 *)(primary + 0x84))
                func_1505E650(primary, animation, 1.0f, blend, 0, 0, loop);
            /* Starting the animation can replace the active clip. */
            rate = interval > 0 ? 2.0f * (*(f32 *)(*(u8 **)(primary + 0x2D0) + 0x18) / interval) : 0;
            if (SEQ_EVENT->filter5)
                rate = 0;
            func_1505E650(primary, animation, rate, blend, 0, 0, loop);
        }
    } else if (SEQ_EVENT->tag == 5) {
        if (SEQ_EVENT->value == 1) {
            if (!SEQ_EVENT->filter4) {
                colorTicks =
                    func_15023BB0((u8 *)SEQ_EVENT, SEQ_EVENT->tag, channel, (SequenceEvent49D30 **)&after,
                                  1, SEQ_EVENT->value, 0, 0, 0, 0, group) -
                    time;
                if (seek)
                    colorTicks = 0;
                colorMode = SEQ_EVENT->mode;
                func_1517EE40(D_80084110[SEQ_EVENT->filter5][0], D_80084110[SEQ_EVENT->filter5][1],
                              D_80084110[SEQ_EVENT->filter5][2], colorTicks, colorMode == 0, 0);
                colorMode = SEQ_EVENT->mode;
                D_800C3C8A = colorMode == 0;
            } else if (seek) {
                func_15023DE0(&before, &after, NULL, &afterTime, channel, SEQ_EVENT->tag, 1,
                              SEQ_EVENT->value, 1, 0, D_800C35B0[group], group);
                if (before) {
                    colorMode = before->mode;
                    func_1517EE40(D_80084110[before->filter5][0], D_80084110[before->filter5][1],
                                  D_80084110[before->filter5][2], 0, colorMode == 0, 0);
                    colorMode = before->mode;
                    D_800C3C8A = colorMode == 0;
                    return 1;
                }
            }
        } else if (SEQ_EVENT->value == 4) {
            if (primary) {
                if (!seek) {
                    if (primary[4] == 0x4B)
                        action = 2;
                    else
                        action = -1;
                    if (action != -1) {
                        entry = SEQ_EVENT->filter4 == 0 ? -1 : SEQ_EVENT->filter4 - 1;
                        func_1503DE70(primary, action, entry);
                    }
                } else
                    func_15060F28(primary, 1);
            }
        } else if (SEQ_EVENT->value == 0x5C) {
            if (!SEQ_EVENT->filter4 && !seek) {
                finish = NEXT_EVENT(effect, 1, SEQ_EVENT->value, 1, 1, 1, SEQ_EVENT->filter5);
                start = NEXT_EVENT(effect, 1, SEQ_EVENT->value, 1, 2, 1, SEQ_EVENT->filter5) - time;
                if (!effect)
                    start = 0;
                end = finish - NEXT_EVENT(effect, 1, SEQ_EVENT->value, 1, 3, 1, SEQ_EVENT->filter5);
                if (!effect)
                    end = 0;
                func_150F5420(start, finish - time - end - start, end, SEQ_EVENT->filter5);
            }
        } else if (SEQ_EVENT->value == 0x56) {
            if (!SEQ_EVENT->filter4) {
                if (!seek)
                    func_15178EFC(3);
            } else if (seek)
                func_15178EFC(2);
            else if (!SEQ_EVENT->filter5)
                func_15178EFC(0);
            else
                func_15178EFC(1);
        } else if (SEQ_EVENT->value == 0x76) {
            if (SEQ_EVENT->filter4 == 1)
                mode = 0;
            else if (SEQ_EVENT->filter5 == 1)
                mode = 2;
            else
                mode = 1;
            func_151D66F0(SEQ_EVENT->mode, mode);
        } else if (SEQ_EVENT->value == 0x2D) {
            remaining = NEXT_EVENT(nextAction, 1, SEQ_EVENT->value, 0, 0, 0, 0) - time;
            if (secondary) {
                if (!SEQ_EVENT->filter4)
                    func_1518894C((s32)secondary, remaining, SEQ_EVENT->filter5);
                else if (seek)
                    return 1;
            } else if (primary) {
                if (!SEQ_EVENT->filter4)
                    func_15188810(primary, remaining, SEQ_EVENT->filter5);
                else if (seek)
                    func_15188AD0((s32)primary);
            }
        } else if (SEQ_EVENT->value == 0x57) {
            if (!SEQ_EVENT->filter4)
                func_151557FC(0, NEXT_EVENT(timer, 1, SEQ_EVENT->value, 0, 0, 0, 0) - time, (f32)0);
            else if (seek) {
                D_800C3E78 = 0;
                func_15155F90();
            }
        }
    } else
        return 0;
    return 1;
}
#undef MUSIC_MASK
#undef SEQ_EVENT
#undef NEXT_EVENT



typedef struct {
    u16 kind;
    u8 reference;
    u8 retained03[5];
} SequenceDispatchDescriptor50D80;

extern u8 *D_800C35F0[];
u8 *func_15083E90(u8 selector);
u8 *func_151149AC(u8 selector);

/* Resolve the channel's object and route one queued event through its handlers. */
void func_1502A8A0(s32 value, s32 channel, s32 parameter, s32 priority, s32 group) {
    u8 *primary = NULL;
    u8 *secondary = NULL;
    u8 *record = NULL;
    SequenceDispatchDescriptor50D80 *descriptor;
    /* Preserve the group flags across object lookup and handler callbacks. */
    s32 flags = D_800C35E8[group];

    descriptor = &((SequenceDispatchDescriptor50D80 *)D_800C35F0[group])[channel];
    if (descriptor->kind == 2) {
        primary = func_15083E90(descriptor->reference);
        if (primary == NULL) {
            return;
        }
        /* The primary object supplies its inline record. */
        record = primary + 0x14;
    } else if (descriptor->kind == 3) {
        secondary = func_151149AC(descriptor->reference);
        if (secondary == NULL) {
            return;
        }
    }
    if (record == NULL) {
        record = D_800C3958[group] + channel * 0x44;
    }
    /* State two skips the middle handler and selects the final special mode. */
    if (D_800C3C88 != 2) {
        if (func_1502460C(value, channel, parameter, priority, group,
                         primary, secondary, record, flags) != 0) {
            return;
        }
        if (func_150265CC(value, channel, parameter, priority, group,
                         primary, secondary, record, flags) != 0) {
            return;
        }
        if (func_15029BB8(value, channel, parameter, priority, group,
                         primary, secondary, record, flags, 0) != 0) {
            return;
        }
    } else {
        if (func_1502460C(value, channel, parameter, priority, group,
                         primary, secondary, record, flags) != 0) {
            return;
        }
        if (func_15029BB8(value, channel, parameter, priority, group,
                         primary, secondary, record, flags, 1) != 0) {
            return;
        }
    }
}

