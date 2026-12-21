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

extern u8 *D_800B0DF0, *D_800DDE44, *D_800DDE48, *D_800DDE4C, *D_800D154C, *D_800D1C90[];
extern u8 D_800C3681, D_800C3682, D_800C3683, D_800DDE40, D_800C3662, D_800BEA0C;
extern u8 D_800C3C8C, D_800C3C8D, D_800C3680, D_800D18D0, D_800DBEAC, D_800BE9ED, D_800C3C9D;
extern f32 D_800C3674, D_800C3678;
extern s32 D_800C367C, D_80041FDC, D_800D2450;
extern s16 D_800C3C9E;
void *func_150F5420(u32, u32, u32, s32);
void *func_1510A930(u32, u32, u32);
void func_151DE7D4(void);
void func_151E53E8(s32);
void func_1505959C(u8 *, s32);
void func_15073F1C(void);
void func_15093818(s32);
extern s32 D_800BE9E8;
extern u8 D_800C3660[], D_800C3C8B, D_800C3E78, D_800CC2D0[];
extern s16 D_800DDE10, D_800DDE08;
void func_150B7220(s32, s32, s32, s32);
void *func_151A4FD0(s32, u32, s32, s32, s32, s32, u8, u32);
void func_10011FB0(s32);
void func_150C851C(s32);
void func_15052F9C(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);
void func_1517F720(s32, s32, s32, s32, s32);
extern u8 D_80096A30[], D_800D9890;
extern f32 D_800C364C, D_800C3650, D_800D9B20, D_800D9B1C;
u8 *func_1519003C(u8 *, s32 *);
void *func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
s32 func_1518D1C0(void *, s16, s16, u8, u8, u8, void *);
u8 *func_1519D030(u8 *, s32, s16, u8, u8, s32);
void func_15147D64(s32, u8);
s32 func_1514D3B0(u8 *, s16, s32, s32);
s32 func_150C5C74(s32);
s32 func_150C5C9C(s32);
void func_1510B458(s32, f32, f32);
s32 func_15083FB0(u8);
extern u8 D_800C35C2, D_800C35C3;
extern s32 D_800BE9F0, D_800D3098;
extern f32 D_80096BE0;
typedef struct { s32 index[4]; } SequenceEffects50D80;
extern SequenceEffects50D80 D_80096A20, D_8008412C;
typedef struct { f32 x, y, z; } SequencePoint50D80;
u8 *func_151149AC(u8);
void *func_151BE850(SequencePoint50D80 *, f32, u8, u8, u8, u8, u8);
void func_151A9390(u8, u8, s16 *, SequencePoint50D80 *, f32, f32, s16, u8, s32);
void func_151494E0(s32, u8);
void func_1515F170(s32, u8);
void func_151645C4(u8);
void func_151616D0(u8, u8, s32);
void func_151CD35C(s32);
void func_150B648C(u8);
void func_151C970C(s32, s32);
void func_151C9DE8(void *, u8, s8, u8, s32);
void func_151C9ED4(void *);
void func_150E0300(void);
void func_150FAD28(void);
void func_150F5340(void);
void func_150FAA40(u8, s32);
void func_15169040(s32, u8);
void func_151CD394(s32);
void func_15190518(u8 *);
void func_1518F45C(s32, u8);
void func_151937F4(u8 *, s32, s32);
void func_15191B8C(s32, u8);
extern s32 D_80090214[];
extern u8 *D_800C35F0[], D_800C35F8, *D_800DBFF0, D_800DBFF4;
extern u8 D_800C3654[], D_800C3656[], D_800C3658[], D_800C365A[], D_800C365C[], D_800C365E[];
extern u8 *D_800DDE18;
typedef struct { u8 rgb[2][3]; } SequenceTint50D80;
extern SequenceTint50D80 D_80084124;
void func_1507EB4C(u8 *, s32);
void func_1507E7E4(u8 *, u8, u8, u16, s32);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_150836CC(u8 *, s32);
s32 func_1503195C(u8 *, s32, u32);
s32 func_15053430(u8 *);
void func_15060F28(u8 *, s32);
void func_1501C730(s32, s32, s32, s32, s32);
typedef struct {
    s16 key;
    u16 reserved02;
    u32 flags;
    u8 *text;
    u8 count;
    u8 reserved0D[15];
    u8 *x, *y, *z;
    u16 elapsed, duration;
    u8 rgb[3], enabled;
    u32 reserved30;
    u8 *window;
} SequenceTextSlot50D80;
extern u8 D_800BEAAB;
extern s8 D_800E0BF4;
extern u8 **D_800C35E0[];
typedef struct { u8 rgb[3][3]; } SequencePalette50D80;
extern SequencePalette50D80 D_8008413C;
SequenceTextSlot50D80 *func_150234A4(u32, s32);
void func_15023440(SequenceTextSlot50D80 *, s32);
void func_1516D2E0(u8 *);
u8 *func_1516A7B0(u32, s32, s32, u32, void *, s32);
u8 *func_1516D378(u8 *);
u8 *func_1516D3C4(u8 *);

/* Dispatch one sequence event. Return one when consumed, including commands
 * skipped for a missing actor. Return zero to let the router try the next
 * handler. Tag 5 selects a command using the signed event value. */
s32 func_1502460C(s32 value, s32 channel, s32 parameter, s32 time, s32 group,
                  u8 *primary, u8 *secondary, u8 *record, s32 flags) {
#define event ((SequenceSearchRecord50D80 *)value)
    u8 *text;
    SequenceTextSlot50D80 *slot;
    s32 modeValue;
    SequencePalette50D80 colors;
    s32 reset;
    SequenceEvent49D30 *next;
    /* Signed event value or computed duration, depending on the command. */
    s32 commandValue;
    u8 *animation;
    SequenceEvent49D30 *nextFade;
    s32 selected;
    u8 *palette;
    SequenceTint50D80 tint;
    s32 channelValue;
    s32 filterValue;
    u8 *effectTrack;

    /* A text event for another selector is consumed without changing the window. */
    if (D_800E0BF4 && (event->tag == 7 || event->tag == 14 || event->tag == 15 ||
                        event->tag == 16 || event->tag == 18)) {
        {
            extern SequencePalette50D80 D_80084118;
            colors = D_80084118;
        }
        if ((event->tag == 7 && D_800BEAAB != 0) || (event->tag == 14 && D_800BEAAB != 4) ||
            (event->tag == 15 && D_800BEAAB != 2) || (event->tag == 16 && D_800BEAAB != 3) ||
            (event->tag == 18 && D_800BEAAB != 1)) {
            return 1;
        }
        reset = event->filter4 == 0 ? 1 : 0;
        slot = func_150234A4(channel, reset);
        if (slot == NULL)
            goto consumed;
        if (event->filter4 == 0) {
            if (slot->count != 0)
                func_1516D2E0(slot->window);
            text = D_800C35E0[group][event->value];
            if (*text == 0xBE) {
                slot->flags = 0x8013;
                text++;
            } else if (*text == 0xBF) {
                slot->flags = 0x8019;
                text++;
            } else {
                slot->flags = 0x8011;
            }
            slot->text = text;
            slot->duration = 100;
            slot->count = 1;
            slot->elapsed = 0;
            slot->x = D_800C3958[group] + channel * 0x44 + 0xC;
            slot->y = D_800C3958[group] + channel * 0x44 + 0x10;
            slot->enabled = 1;
            slot->z = D_800C3958[group] + channel * 0x44 + 0x14;
            slot->rgb[0] = colors.rgb[event->filter5][0];
            slot->rgb[1] = colors.rgb[event->filter5][1];
            slot->rgb[2] = colors.rgb[event->filter5][2];
            if (event->filter5 == 2)
                slot->flags |= 0x40000;
            slot->window = func_1516A7B0(0, 0, 0, 0, &slot->flags, flags);
            goto consumed;
        } else if (event->filter4 == 1) {
            func_15023440(slot, event->filter5);
        } else {
            if (event->filter5 == 0)
                slot->window = func_1516D378(slot->window);
            else
                slot->window = func_1516D3C4(slot->window);
            channelValue = event->mode;
            modeValue = channelValue - 1;
            if (channelValue == 0)
                goto consumed;
            palette = colors.rgb[modeValue];
            slot->rgb[0] = palette[0];
            slot->rgb[1] = palette[1];
            slot->rgb[2] = palette[2];
            if (modeValue == 2) {
                slot->flags |= 0x40000;
                goto consumed;
            }
            else
                slot->flags &= ~0x40000;
        }
        return 1;
    }

    /* The channel helper narrows the index and duration after the event search. */
    if (event->tag == 12) {
        if (event->value != 0) {
            if (event->mode != 0) {
                func_1507EB4C(primary, event->value);
            } else {
                if (event->filter5 != 0)
                    channelValue = 0xFFFF;
                else
                    channelValue = func_15023BB0((u8 *)event, event->tag, channel, &next, 0, 0, 0, 0, 0, 0, group) - time;
                func_1507E7E4(primary, event->value, 3, channelValue, event->filter4);
            }
        }
        goto consumed;
    }
    if (event->tag == 13) {
        if (primary == NULL)
            return 1;
        {
            if (event->filter4 == 0) {
                func_15083568(primary, event->value + 1, 1.0f, 0);
            } else if (event->filter4 == 1) {
                func_150836CC(primary, event->value + 1);
            } else {
                animation = (u8 *)func_1503195C(primary, event->value + 1, 0);
                if (animation != NULL) {
                    if (event->filter4 == 2)
                        *(s16 *)(animation + 0x18) = D_80090214[event->filter5];
                    else if (event->filter4 == 3) {
                        *(s16 *)(animation + 0x1A) = D_80090214[event->filter5];
                        return 1;
                    }
                }
            }
        }
        goto consumed;
    }
    if (event->tag == 4) {
        if (primary == NULL)
            return 1;
        {
            enum { MAX_FADE_TICKS = 255 };
            /* Signed division rounds toward zero even for events before this tick. */
            commandValue = (func_15023BB0((u8 *)event, event->tag, channel, &nextFade, 0, 0, 0, 0, 0, 0, group) - time) / 2;
            if (commandValue > MAX_FADE_TICKS)
                commandValue = MAX_FADE_TICKS;
            else if (commandValue == 0)
                commandValue = 1;
            if (event->filter4 != 0)
                goto consumed;
            primary[0x134] = event->value;
            primary[0x135] = commandValue;
        }
        return 1;
    }
    if (event->tag == 3) {
        selected = event->value;
        if (selected >= D_800C363A[group])
            return 1;
        if (*(u16 *)(D_800C35F0[group] + selected * 8) == 1 &&
            selected != D_800C35F8) {
            D_800C35F8 = selected;
            D_800DBFF4 = 4;
            *(u32 *)(D_800DBFF0 + 0x5F0) |= 4;
        }
        goto consumed;
    }
    if (event->tag == 9) {
        if (primary == NULL)
            return 1;
        else
            primary[0x6C + event->filter4] = event->value + 10;
        goto consumed;
    }
    if (event->tag == 1) {
        if (primary == NULL)
            return 1;
        else {
            commandValue = event->value;
            if (commandValue == 0)
                commandValue = 255;
            primary[0x1C9] = commandValue;
        }
        return 1;
    }
    /* Tag 5 carries the command in the signed value field. */
    if (event->tag != 5)
        goto unknown;

    if (event->value == 0x3B) {
        if (event->filter4 == 0)
            D_800DDE18 = D_800C3958[group] + channel * 0x44 + 0x28;
        else
            D_800DDE18 = NULL;
        goto consumed;
    }
    if (event->value == 8) {
        filterValue = event->filter4;
        D_800C3656[group] = filterValue == 0;
        goto consumed;
    }
    if (event->value == 9) {
        filterValue = event->filter4;
        D_800C3658[group] = filterValue == 0;
        goto consumed;
    }
    if (event->value == 13) {
        filterValue = event->filter4;
        D_800C3654[group] = filterValue == 0;
        goto consumed;
    }
    if (event->value == 18) {
        filterValue = event->filter4;
        D_800C365A[group] = filterValue == 0;
        goto consumed;
    }
    if (event->value == 19) {
        D_800C365C[group] = event->filter4;
        goto consumed;
    }
    if (event->value == 21) {
        filterValue = event->filter4;
        D_800C365E[group] = filterValue == 0;
        goto consumed;
    }
    if (event->value == 20) {
        if (primary == NULL)
            return 1;
        else {
            if (event->filter4 == 0)
                func_15053430(primary);
            else
                func_15060F28(primary, 0);
        }
        goto consumed;
    }
    if (event->value == 0x41) {
        tint = D_80084124;
        if (primary == NULL)
            return 1;
        else {
            if (event->filter4 == 0) {
                primary[0xA5] = tint.rgb[event->filter5][0];
                primary[0xA6] = tint.rgb[event->filter5][1];
                primary[0xA7] = tint.rgb[event->filter5][2];
                primary[0xA4] = 1;
                *(u8 **)(primary + 0xA0) = D_800C3958[group] + channel * 0x44 + 0x30;
                goto consumed;
            } else {
                primary[0xA4] = 0;
                *(u8 **)(primary + 0xA0) = NULL;
            }
        }
        return 1;
    }
    /* Both paths replace the incoming parameter with the effect selector. */
    if (event->value == 0x44) {
        commandValue = 0;
        if (event->filter5 != 0) {
            commandValue = event->mode;
            parameter = 2;
        } else
            parameter = 1;
        func_1501C730(parameter, event->filter4, commandValue, 0, 0);
        return 1;
    }
    if (event->value == 23) {
        if (primary == NULL)
            return 1;
        else {
            filterValue = event->filter4;
            primary[0x1FF] = filterValue == 0;
            if (primary[0x1FF] != 0)
                primary[0x1FF] += event->filter5;
            if (event->filter4 == 0)
                primary[0x201] = event->mode;
        }
        goto consumed;
    }
    if (event->value == 22) {
        if (primary == NULL)
            return 1;
        else {
            filterValue = event->filter4;
            primary[0x206] = filterValue == 0;
            if (primary[0x206] != 0)
                primary[0x206] += event->filter5;
            if (event->filter4 == 0)
                primary[0x208] = event->mode;
        }
        goto consumed;
    }
    if (event->value == 24)
        goto consumed;
    if (event->value == 29) {
        if (*(u16 *)(D_800C35F0[group] + channel * 8) == 3 && secondary != NULL)
        {
            if (event->filter4 == 0)
                secondary[0x6E] = 1;
            else
                secondary[0x6E] = 0;
        }
        goto consumed;
    }
    if (event->value == 30) {
        D_800C35C2 = event->filter4 + 1;
        D_800C35C3 = D_800BE9F0;
        goto consumed;
    }
    if (event->value == 3) {
        animation = func_151149AC((u8)event->mode);
        if (animation == NULL) return 1;
        {
            animation[0x73] &= ~3;
            if (event->filter5 == 0) {
                animation[0x73] |= 2;
                goto consumed;
            }
            else
                animation[0x73] |= 1;
        }
        return 1;
    }
    if (event->value == 0x6C) {
        /* Out-of-range effect selectors still consume the event. */
        switch (((u8 *)event)[4]) {
        case 0: {
            SequencePoint50D80 point;
            effectTrack = D_800C3958[group] + channel * 0x44;
            point.x = *(f32 *)effectTrack;
            point.y = *(f32 *)(effectTrack + 4);
            point.z = *(f32 *)(effectTrack + 8);
            func_151BE850(&point, *(f32 *)(effectTrack + 16), 1, 0, 2, 255, 1);
            break;
        }
        case 1: {
            SequencePoint50D80 point;
            effectTrack = D_800C3958[group] + channel * 0x44;
            point.x = *(f32 *)effectTrack;
            point.y = *(f32 *)(effectTrack + 4);
            point.z = *(f32 *)(effectTrack + 8);
            func_151A9390(5, 1, NULL, &point, D_80096BE0, 100.0f, -1, flags, 1);
            break;
        }
        case 2:
            if (!event->filter5)
                filterValue = 0x2C;
            else
                filterValue = 0x2B;
            func_151494E0(0, filterValue);
            break;
        case 3:
            if (event->filter5) {
                func_1515F170(1, 0);
                func_1515F170(2, 1);
            } else {
                func_1515F170(1, 1);
                func_1515F170(2, 0);
            }
            break;
        case 4: func_151645C4(event->filter5); break;
        case 5: func_151616D0(0x28, 0x17, 0); break;
        case 6: func_151CD35C(event->filter5); break;
        case 7: filterValue = event->filter5 ? 0 : 1; func_1515F170(3, filterValue); break;
        case 8: func_150B648C(event->filter5); break;
        case 9: {
            u8 i = 0;
            SequenceEffects50D80 effects = D_80096A20;
            do {
                func_151C970C(2, effects.index[i] * 0x34 + D_800D3098);
            } while (++i < 4);
            break;
        }
        case 10: func_151C9DE8(D_800DBFF0, 0, channel, flags, 1); break;
        case 11: func_151C9ED4(D_800DBFF0); break;
        case 12: func_150E0300(); break;
        case 13: func_150FAD28(); break;
        case 14: func_150F5340(); break;
        case 15: func_150FAA40(0xFF, 1); break;
        case 16: func_15169040(0, 0x4E); break;
        case 17: func_15169040(0, 0x4F); break;
        case 18: func_151CD394(event->filter5); break;
        case 19: func_1515F170(11, 0); break;
        case 20:
            if (primary != NULL) {
                func_15190518(primary);
                func_1518F45C(0, 0x49);
            }
            break;
        case 21: func_151494E0(0, event->filter5 ? 0x55 : 0x56); break;
        case 22:
            if (primary != NULL)
                func_151937F4(primary, 255, 1);
            break;
        case 23:
            if (primary != NULL) {
                struct { u8 *owner; u8 id; } packet;
                packet.owner = primary;
                packet.id = primary[0x3B];
                func_15191B8C((s32)&packet, 0x50);
            }
            break;
        }
        goto consumed;
    }
    {
        /* Command 110 selects an animation from the actor-specific list. */
        s32 padVariant;
        s32 count;
        s32 padList;
        if (event->value == 110) {
            animation = func_1519003C(primary, &count);
            if (animation != NULL) {
                modeValue = event->mode;
                if (modeValue < count)
                    func_1518F51C(primary, *(modeValue + animation), -1, -1, -1, -1, 0, 0, 255, 1);
            }
            goto consumed;
        }
    }
    {
        SequenceEvent49D30 *nextEffect;
        s32 intensity;
        SequenceEffects50D80 effects;
        if (event->value == 5) {
            effects = D_8008412C;
            if (event->filter4 == 0) {
                selected = event->filter5;
                if (selected >= 4)
                    selected = 3;
                commandValue = func_15023BB0((u8 *)event, event->tag, channel, &nextEffect, 1, event->value,
                                         0, 0, 1, event->filter5, group) - time;
                if (event->mode != 0) {
                    commandValue = 999;
                    intensity = 255;
                } else
                    intensity = (u8)flags;
                func_1518D1C0(primary, effects.index[selected], commandValue, 0, intensity, 0, D_80096A30);
            }
            goto consumed;
        }
    }
    if (event->value == 54) {
        s32 padRequest;
        if (event->filter4 == 0)
            func_1519D030(primary, 0, 300, 0, flags, 0);
        else if (event->filter4 == 1) {
            struct { u8 *owner; u8 id; } packet;
            packet.owner = primary;
            packet.id = primary[0x3B];
            func_15147D64((s32)&packet, 7);
        }
        goto consumed;
    }
    if (event->value == 48) {
        if (primary == NULL)
            return 1;
        {
            selected = event->filter4;
            switch (selected) {
            default: selected = 12; break;
            case 0: selected = 12; break;
            case 1: selected = 4; break;
            case 2: selected = 7; break;
            case 3: selected = 10; break;
            }
            func_1514D3B0(primary, 13, selected, 0);
        }
        goto consumed;
    }
    if (event->value == 70) {
        if (event->filter4 != 0)
            func_150C5C74((s32)primary);
        else
            func_150C5C9C((s32)primary);
        goto consumed;
    }
    if (event->value == 37) {
        commandValue = event->filter4;
        D_800C364C = commandValue ? (f32)commandValue : D_800D9B20;
        func_1510B458(0, D_800C364C, D_800C3650);
        goto consumed;
    }
    if (event->value == 88) {
        commandValue = event->mode;
        D_800C3650 = commandValue ? (f32)(commandValue * 10) : D_800D9B1C;
        func_1510B458(0, D_800C364C, D_800C3650);
        goto consumed;
    }
    if (event->value == 60) {
        if (primary == NULL)
            goto consumed;
        {
            u32 padMask; /* Preserve the IDO stack layout for later event locals. */
            filterValue = event->filter4;
            filterValue = ((u32)filterValue << 16) | event->mode;
            if (event->filter5 == 0)
                *(u32 *)(primary + 0x94) = filterValue;
            else if (event->filter5 == 1)
                *(u32 *)(primary + 0x94) |= filterValue;
            else
                *(u32 *)(primary + 0x94) &= ~(filterValue | 1);
        }
        goto consumed;
    }
    if (event->value == 61) {
        if (primary != NULL) {
            if (event->filter4 == 0) {
                selected = func_15083FB0((u8)event->mode);
                if (selected == -1)
                    goto lookupDone;
                primary[0x101] |= 4;
                primary[0x65] = selected + 1;
                *(s32 *)(primary + 0x5C) = event->filter5;
                goto consumed;
            } else {
                primary[0x65] = 0;
            }
        }
lookupDone:
        goto consumed;
    }
    if (event->value == 66) {
        if (event->filter4 == 0) D_800D9890 = 1;
        else if (event->filter4 == 1) D_800D9890 = 4;
        else if (event->filter4 == 3) D_800D9890 = 2;
        else if (event->filter4 == 4) D_800D9890 = 5;
        else if (event->filter4 == 5) D_800D9890 = 6;
        else if (event->filter4 == 6) D_800D9890 = 7;
        else if (event->filter4 == 7) D_800D9890 = 8;
        else if (event->filter4 == 8) D_800D9890 = 9;
        else if (event->filter4 == 9) D_800D9890 = 10;
        goto consumed;
    }
    if (event->value == 67) {
        if (event->filter4 == 0) {
            s32 padPosition[3];
            SequenceEvent49D30 *nextPosition;
            u8 *track;
            commandValue = func_15023BB0((u8 *)event, event->tag, channel, &nextPosition, 1, event->value, 0, 0, 0, 0, group) - time;
            track = D_800C3958[group] + channel * 0x44;
            func_150B7220((s32)*(f32 *)(track + 0x24), (s32)*(f32 *)(track + 0x28), commandValue, flags);
        }
        goto consumed;
    }
    if (event->value == 69) {
        if (event->filter4 == 0) {
            SequenceEvent49D30 *nextColor;
            commandValue = func_15023BB0((u8 *)event, event->tag, channel, &nextColor, 1, event->value, 0, 0, 0, 0, group) - time;
            func_151A4FD0(0, commandValue, 255, 0, 0, D_800BE9E8, 0, 0);
        }
        goto consumed;
    }
    if (event->value == 73) {
        if (primary != NULL && event->filter4 < 3)
            *(s32 *)(primary + 0x2E4 + event->filter4 * 4) = event->mode;
        goto consumed;
    }
    if (event->value == 75) {
        if (primary != NULL) {
            u32 low24 = ((event->filter5 & 0xFF) << 16) | (event->mode & 0xFFFF);
            *(u32 *)(primary + 0x9C) = low24 | ((u32)event->filter4 << 24);
            goto consumed;
        }
        goto consumed;
    }
    if (event->value == 74) {
        if (event->filter4 == 0)
            func_10011FB0(event->filter5);
        else
            func_10011FB0(0);
        goto consumed;
    }
    if (event->value == 84) {
        D_800C3660[group] = ~event->filter4;
        goto consumed;
    }
    if (event->value == 85) {
        func_150C851C(event->filter4);
        goto consumed;
    }
    if (event->value == 89) {
        D_800C3C8B = 1;
        goto consumed;
    }
    if (event->value == 90) {
        D_800C3E78 = ((s32)primary - (s32)D_800CC2D0) / 0x32C;
        if (primary[4] == 0x53) {
            primary[0x124] = 0;
            func_15052F9C(primary, 156.0f, 1, 4, 0, 10, 255, 0, 1, 0);
        } else if (primary[4] == 0x28) {
            primary[0x124] = 0;
            func_15052F9C(primary, 180.0f, 5, 0x44, 1, 1, 255, 0, 1, 0);
        } else if (primary[4] == 0x21) {
            primary[0x124] = 0;
            func_15052F9C(primary, 156.0f, 25, 4, 0, 15, 255, 0, 1, 0);
        }
        goto consumed;
    }
    if (event->value == 113) {
        *(s16 *)(D_800CC2D0 + 0xCC) = 0;
        (*(u8 **)(D_800CC2D0 + 0x31C))[0x4E] = 0;
        D_800CC2D0[0x65] = 0;
        (*(u8 **)(D_800CC2D0 + 0x31C))[0x27] = 0;
        *(u32 *)(D_800CC2D0 + 0xF8) &= 0xFEFFFFFF;
        if (primary != NULL)
            primary[0x13C] = 0;
        goto consumed;
    }
    if (event->value == 55) {
        SequenceEvent49D30 *nextTint;
        s32 shadeMode;
        SequencePalette50D80 shades = D_8008413C;
        commandValue = func_15023BB0((u8 *)event, event->tag, channel, &nextTint, 1, event->value, 0, 0, 0, 0, group) - time;
        if (event->filter4 == 0) {
            shadeMode = event->mode ? event->mode : 127;
            palette = shades.rgb[event->filter5];
            func_1517F488(palette[0], palette[1], palette[2], shadeMode, commandValue, 0);
        } else {
            D_800DDE10 = 0;
            return 1;
        }
        goto consumed;
    }
    if (event->value == 56) {
        s32 fadeTicks;
        SequenceEvent49D30 *nextIntensity;
        fadeTicks = func_15023BB0((u8 *)event, event->tag, channel, &nextIntensity, 1, event->value, 0, 0, 0, 0, group) - time;
        if (event->filter4 == 0) {
            modeValue = 4;
            if (event->mode != 0)
                modeValue = event->mode;
            func_1517F720(event->filter5, fadeTicks, modeValue, 127, 1);
        }
        else
            D_800DDE08 = 0;
        return 1;
    }
    if (event->value == 92) {
        if (event->filter4 == 0) {
            s32 padMarker;
            SequenceEvent49D30 *marker;
            s32 endTime, fadeIn, fadeOut;
            /* Missing inner markers leave the corresponding fade at zero. */
            endTime = func_15023BB0((u8 *)event, event->tag, channel, &marker, 1, event->value, 1, 1, 1, event->filter5, group);
            fadeIn = func_15023BB0((u8 *)event, event->tag, channel, &marker, 1, event->value, 1, 2, 1, event->filter5, group) - time;
            if (marker == NULL)
                fadeIn = 0;
            fadeOut = endTime - func_15023BB0((u8 *)event, event->tag, channel, &marker, 1, event->value, 1, 3, 1, event->filter5, group);
            if (marker == NULL)
                fadeOut = 0;
            if (D_800BE9F0 == 0x18)
                func_150F5420(fadeIn, endTime - time - fadeOut - fadeIn, fadeOut, event->filter5);
            else if (D_800BE9F0 == 0x21)
                func_1510A930(fadeIn, endTime - time - fadeOut - fadeIn, fadeOut);
        }
        goto consumed;
    }
    if (event->value == 98) {
        D_800B0DF0[8] = 0;
        goto consumed;
    }
    if (event->value == 124) {
        filterValue = event->filter4;
        D_800C3681 = filterValue == 0;
        goto consumed;
    }
    if (event->value == 132) {
        filterValue = event->filter4;
        D_800C3682 = filterValue == 0;
        goto consumed;
    }
    if (event->value == 133) {
        filterValue = event->filter4;
        D_800C3683 = filterValue == 0;
        goto consumed;
    }
    if (event->value == 99) {
        D_80041FDC = event->mode;
        goto consumed;
    }
    if (event->value == 100) {
        u8 *track;
        if (event->filter4 == 0) {
            D_800DDE40 = 1;
            track = D_800C3958[group] + channel * 0x44;
            D_800DDE44 = track + 0x28;
            D_800DDE48 = track + 0x24;
            D_800DDE4C = track + 0x2C;
            goto consumed;
        } else
            D_800DDE40 = 0;
        goto consumed;
    }
    /* Both branches consume command 102 without changing state. */
    if (event->value == 102) {
        if (event->filter4 == 0)
            return 1;
        goto consumed;
    }
    if (event->value == 103) {
        func_151DE7D4();
        goto consumed;
    }
    if (event->value == 115) {
        func_151E53E8(0);
        return 1;
    }
    if (event->value == 105) {
        if (primary != NULL) {
            if (event->filter4 == 0) {
                *(f32 *)(primary + 0x24) = 4.0f;
                *(f32 *)(primary + 0x20) = 20.0f;
            } else if (event->filter4 == 1) {
                *(f32 *)(primary + 0x24) = 0.0f;
                *(f32 *)(primary + 0x20) = 0.0f;
            } else if (event->filter4 == 2) {
                func_150836CC(primary, 17);
                primary[0xA9] = 0;
                goto consumed;
            } else if (event->filter4 == 3) {
                selected = ((s32)primary - (s32)D_800CC2D0) / 0x32C;
                D_800C3E78 = selected;
                D_800CC2D0[0x13C] = D_800C3E78 + 100;
                *(f32 *)(D_800CC2D0 + 0x3C) = 0.0f;
                *(s16 *)(*(u8 **)(D_800CC2D0 + 0x31C) + 0x18) = 0;
                func_1505959C(primary, 0);
                *(s32 *)(primary + 0x5C) = 9;
                primary[0x65] = 1;
                filterValue = primary[0x101];
                primary[0x101] = filterValue | 4;
            } else if (event->filter4 == 4)
                (*(u8 **)(D_800CC2D0 + 0x31C))[0x17] = 1;
            else if (event->filter4 == 5) {
                D_800D154C = primary;
                func_15073F1C();
            } else if (event->filter4 == 6)
                (*(u8 **)(primary + 0x31C))[0x4E] = 0;
        }
        goto consumed;
    }
    if (event->value == 106) {
        D_800C3674 = event->mode;
        goto consumed;
    }
    if (event->value == 122) {
        D_800C367C = event->filter5 * 60;
        D_800C3678 = event->mode;
        goto consumed;
    }
    if (event->value == 107)
        goto consumed;
    if (event->value == 109) {
        filterValue = event->filter4;
        D_800C3662 = filterValue == 0;
        goto consumed;
    }
    if (event->value == 116) {
        D_800BEA0C = event->filter5;
        goto consumed;
    }
    if (event->value == 111) {
        if (primary != NULL)
            primary[0x68 + event->filter4] = event->filter5;
        goto consumed;
    }
    if (event->value == 112) {
        D_800C3C8C = 1;
        goto consumed;
    }
    if (event->value == 114) {
        if (primary != NULL)
            *(f32 *)(primary + 0xC8) = *(s16 *)(D_800D1C90[primary[4]] + 6);
        goto consumed;
    }
    if (event->value == 120) {
        D_800C3C8D = 1;
        goto consumed;
    }
    if (event->value == 121) {
        if (secondary != NULL) {
            *(s32 *)(secondary + 0x84) = 0;
            *(s32 *)(secondary + 0x80) = 0;
            *(s32 *)(secondary + 0x7C) = 0;
        }
        goto consumed;
    }
    if (event->value == 123) {
        if (D_800BE9F0 == 29)
            D_800C3680 = 1;
        goto consumed;
    }
    if (event->value == 125) {
        if (primary != NULL && event->filter4 == 0)
            primary[5] = 1;
        goto consumed;
    }
    if (event->value == 126) {
        if (primary != NULL)
            D_800D18D0 = ((s32)primary - (s32)D_800CC2D0) / 0x32C;
        goto consumed;
    }
    if (event->value == 127) {
        D_800DBEAC = 1;
        goto consumed;
    }
    if (event->value == 128) {
        D_800BE9ED = event->filter4;
        goto consumed;
    }
    if (event->value == 129) {
        func_15093818(event->filter4 ^ 1);
        D_800D2450 = event->mode * 30;
        goto consumed;
    }
    if (event->value == 130) {
        D_800C3C9D = event->filter4;
        if (D_800C3C9D >= 101)
            D_800C3C9D = 100;
        goto consumed;
    }
    if (event->value == 131) {
        D_800C3C9E = event->mode;
        goto consumed;
    }
    /* A recognized event tag with an unknown command also returns zero. */
    return 0;
unknown:
    return 0;
consumed:
    return 1;
}
#undef event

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

