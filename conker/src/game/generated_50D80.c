#include "game/angular_trail.h"
#include <ultra64.h>
#include "structs.h"

/* Retail C recoveries and remaining placeholders for asm/50D80.s. */

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9;
    u16 unkA;
} Struct15024130;

typedef Struct15024130 DispatchTable15024130[];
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
    SequenceSearchRecord50D80 *current;
    u32 count;
    s32 time;
    s32 delta;
    s32 offset;

    if (D_800C3688[slot][index] != NULL) {
        time = D_800C3688[slot][index]->value;
        current = D_800C3688[slot][index] + 4;
        offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
        count = D_800C35D8[slot][index];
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
    if (D_800C3688[slot][index] != NULL) {
        count = D_800C35D8[slot][index];
        current = D_800C3688[slot][index] + 4;
        offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
        time = D_800C3688[slot][index]->value;
        while ((u32)(offset >> 3) < count) {
            if (current->delta == 0 && current->tag == 0) {
                /* Absolute time marker. Keep the explicit delta reset for IDO scheduling. */
                delta = 0;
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
                offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                count = D_800C35D8[slot][index];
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
                        offset = (s32)((u8 *)current - (u8 *)D_800C3688[slot][index]);
                        count = D_800C35D8[slot][index];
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
        Struct15024130 *entry = &(*(DispatchTable15024130 *)D_800C3D50)[i];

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
                /* Keep the clock comparison explicit for IDO register allocation. */
                if ((D_800C35B8[group] != now) != 0) {
                    count = D_800C35D8[group][channel];
                    event = base + 4;
                    offset = (s32)((u8 *)event - (u8 *)base);
                    indexOrDelta = offset >> 3;
                    /* Markers are signed halfwords; accumulated event time is 32 bits. */
                    time = base->value;
                    if ((u32)indexOrDelta < count) {
                        do {
                            if (event->delta == 0 && event->tag == 0) {
                                time = event->value;
                            } else {
#if defined(__sgi) && !defined(__GNUC__)
                                /* Keep the marker path separate from the time-window test. */
checkEventWindow:
#endif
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

/* The owner helpers copy these packets in full, including reserved bytes. */
typedef struct {
    u8 kind;
    u8 reserved1;
    s16 duration;
    u8 level;
    u8 playerMask;
    s8 parameter;
    u8 reserved7;
} SequencePlayerPacket50D80;

typedef struct {
    u8 *owner;
    u8 ownerId;
    u8 reserved5;
    s16 duration;
    s8 enabled;
    s8 parameter;
    s8 variant;
    u8 reservedB;
} SequenceOwnerPacket50D80;

typedef struct {
    s16 count;
    u8 pad2[2];
    f32 position[3];
    s16 duration;
    u8 pad12[2];
    f32 radius;
    s16 angle0, range0, angle1, range1;
    f32 speed, speedRange;
    f32 unk28, unk2C;
    f32 direction[3];
    f32 scale, scaleRange;
    f32 unk44, unk48, unk4C, unk50;
    u8 unk54, unk55;
    s16 unk56, unk58;
    u8 pad5A[2];
} ActorBurstPacket97AA0;

typedef struct {
    s16 firstAngleBase;
    s16 firstAngleRange;
    s16 secondAngleBase;
    s16 secondAngleRange;
} AngularTrailInput;

typedef struct {
    struct { f32 x, y, z; } position;
    f32 timeBase;
    f32 timeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 radiusBase;
    f32 radiusRange;
    s16 countBase;
    s16 countRange;
    s16 requestSelectorBase;
    s16 requestSelectorRange;
    s16 durationBase;
    s16 durationRange;
    s16 modeBase;
    s16 modeRange;
    u8 selector;
    u8 private35[3];
    f32 opaqueChance;
    s16 firstValue;
    s16 secondValue;
    s32 requestValue;
} LocalizedTrailInput;

/* Only the origin and completion flag are accessed by the debris helper. */
typedef struct {
    u8 reserved00[0x10];
    s16 origin[3];
    u8 reserved16[0x58];
    u8 complete;
    u8 reserved6F;
} SequenceDebrisActor50D80;

/* The helper reads all three pointed-to coordinates and copies 0x1C bytes. */
typedef struct {
    u8 *x;
    u8 *y;
    u8 *z;
    f32 period;
    f32 scale;
    s16 duration;
    u8 flags;
    u8 mode;
    u8 reserved18[4];
} SequenceMotion50D80;

typedef struct {
    s32 animation;
    s16 phase;
    s16 increment;
    s16 position[3];
    s16 field0E;
    s16 field10;
    s8 rate;
    u8 countdown;
    u8 callback;
    u8 reserved15[3];
} SequenceAnimation50D80;

typedef char SequenceBurstSize50D80[(sizeof(ActorBurstPacket97AA0) == 0x5C) ? 1 : -1];
typedef char SequenceTrailSize50D80[(sizeof(LocalizedTrailInput) == 0x44) ? 1 : -1];
typedef char SequenceAnglesSize50D80[(sizeof(AngularTrailInput) == 8) ? 1 : -1];
typedef char SequenceDebrisSize50D80[(sizeof(SequenceDebrisActor50D80) == 0x70) ? 1 : -1];
typedef char SequenceMotionSize50D80[(sizeof(SequenceMotion50D80) == 0x1C) ? 1 : -1];
typedef char SequenceAnimationSize50D80[(sizeof(SequenceAnimation50D80) == 0x18) ? 1 : -1];

void func_1001263C(s32, s32, s32);
s32 func_15046C80(f32 *, u16, f32, u8 *);
void func_1504715C(u8 *, u8 *);
f32 func_150489B0(u8);
f32 func_15048A40(u8);
void func_1507DE4C(u8 *);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_150AF738(s16, u8, s32);
void func_150B0094(u8 *, u8 *, u8, s32);
void func_150B2494(u8 *, s32, s32);
void func_150BA4C0(u8 *, u8, s32);
void func_150BAA14(u8 *, s32, s32);
void func_150BEF7C(s32);
void func_150C1F60(u8);
void func_150C2290(u8);
void func_150C2424(u8);
void func_150C2804(f32 *, f32 *, f32 *, s16, u8, s32);
void func_150C4120(u8 *, s16, u8, s32);
void func_150C7020(u8 *, s16, u8, s32);
void func_150CA930(SequencePoint50D80 *);
void *func_150CE150(u8 *owner, s16 duration, u8 selector, s32 category);
void func_150CF680(s16, u8, s32);
s32 func_150CFC38(f32);
void func_150D0134(u8, u8 *, s16, u8, s32);
void func_150D02B4(u8, u8 *, s16, u8, s32);
void func_150D04C4(u8, u8 *, s16, u8, s32);
void func_150DAE70(u8 *, s32, u8, s32);
void func_150DB518(u8 *, u8 *, u8 *, u8 *, u8 *, s16, u8, s32);
void func_150DB9E0(u8 *, s32, u8);
void func_150E06D8(u8 *, u8, u8, s32);
void func_150E0870(u8 *, u8, s32);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, u16, s8, s16, s16, u8 *, u8, u8, s32, u8, u8, f32, f32, f32, f32, f32, f32);
void func_150E2DB4(u8 *, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, u8);
void func_150E3340(f32 *, s32 *, s32, s16);
void func_150F16DC(u8 *, u8, u8, u8, s32);
void func_150F5C08(u8 *, s16, u8, s32);
void *func_150F6890(u8 *owner, s16 lifetime, s32 unusedSelector, s32 unusedContext);
void func_150F802C(u8 *, s16, u8, s32);
void func_150F97EC(u8 *, u8, s32);
void func_150F9950(u8 *, u8, s32);
void func_150FAE18(s16, u8, s32);
void func_150FB324(u8 *, u8, s32);
void *func_15107700(u8 *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void func_15108FFC(s32, s32, u8);
void func_151090DC(void);
void *func_15109410(u8 *owner, s16 lifetime, s8 first, s8 second, f32 value, u32 extraBytes, u8 selector, s32 category);
void *func_15109ED4(u8 *owner, s16 lifetime, s8 updateCallback, s8 emitCallback, f32 rate, u32 extraBytes, u8 selector, s32 category);
void *func_1510A344(u8 *owner, s16 lifetime, u8 priority, s32 category);
u8 * func_15131EE4(u8 *, f32, u8, s32);
void *func_15134908(void *, s32, u8, s32);
void func_15136A50(s32, s32, s32, s16, u8, s32);
void func_15136C3C(u8 *, u8, u8, u8, u8, u8, u8, s32);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_1514654C(u8 *, u8 *, s32, f32 **, f32 **, s32);
u8 * func_15148F1C(u8, f32, f32, f32, s32, s32, s32, f32, s16, f32, f32, u8);
u8 * func_15149130(s16, s8, s8, s8, u8, u8, u8 *, u8, s32);
s32 func_1514D4B8(s16, s16);
u8 * func_151619A0(s32, s16, u8, s32);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);
void func_15167AD8(void *, u8, s32);
void func_1516D99C(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, s16, s16, s16, s16, u16, u8, u8, u8, u8, s16, u16, u16, u8, u8, u8, u8, u8, s32, u8, u8, s32, s32);
void func_1516E778(u32, s32, s32, s32, s32);
void func_1516ED68(s32, s32, s32, s32);
void func_1516F1C0(s32, s32, s32, s32);
void func_1516F2F8(s32, s32, s32, s32, s32, s32);
void func_1516F548(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15170B90(u8 *, s32, s32, s32, u8, s32);
void func_15170EC4(u8 *, u8, s32);
void func_151711C4(u8 *);
void func_15171600(u8 *, u8, s32);
void func_15171BF4(u8 *, u8);
void func_15177F90(u8, u8 *, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1518B264(f32 *, f32, f32, s32, u8);
void func_1518B2A8(f32 *, f32, f32, s32, u16, s32, u8);
void func_1518B6B0(f32, f32, f32, u8, s32);
void *func_15190770(SequenceOwnerPacket50D80 *, s32, u8, s32);
void *func_151925C4(u8 *owner, s16 lifetime, u8 priority, s32 context);
void *func_15192D48(u8 * owner, s16 lifetime, u8 selector, s32 parameter);
void func_15193660(u8 *, s32, s32);
u8 * func_1519E970(s16, u8 *, u8, u8 *, u8 *, u8, s32);
void func_1519EA78(SequencePoint50D80 *, u16, f32, u8, s32);
void func_1519EB8C(u8 *, u16, s16, u8, s32);
void func_1519ED84(u8 *, s32, s16, u8, s32);
void func_151A0A10(u8 *, s16, u8, s32);
void func_151A3390(u8 *, u8);
void func_151A6F00(ActorBurstPacket97AA0 *, u8, u8, s32);
u8 * func_151B09BC(u8 *, u8 *, s16, u8, s32);
void *func_151B5240(s16 effect, u8 variant, s32 flags);
void func_151B9BF0(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, u32, u8, s32);
u8 * func_151C5588(u8 *, f32 *, s16, u8, s32);
void func_151C56A4(f32 *, u8, s32);
void func_151CC290(u8 *);
void func_151CFA4C(u8 *, u8, s32);
void func_151D5648(f32 *, u8, s32);
u8 * func_151D8868(u8 *, s32, u8, s32);
void func_151DBAA8(struct17 *, s32, u8, u8, s32);
void func_151DC8BC(u8 *, s16, u8, u8, u8, s32);
void func_151F2BA8(void);
void func_151F2BE8(void);
void func_151F2C4C(void);
void func_151F2D6C(s32, s32);
void func_15107B78(u8 *,s16,s16,u8,s32);
void func_151C329C(f32 *, u8, s32);
void *func_15136698(f32, f32, u8, u8, s16, s16 *, SequencePoint50D80 *, s32, s32, u8, s32);
void *memcpy(void *,const void *,u32);
typedef union { s32 words[6]; f32 xyz[2][3]; } SequencePoints2_50D80;
typedef struct { f32 xyz[8][3]; } SequencePoints8_50D80;
typedef union { s32 words[2]; u8 index[8]; } SequenceMatrices50D80;
typedef struct { f32 xyz[6][3]; } SequencePoints6_50D80;
typedef struct { f32 xyz[4][3]; } SequencePoints4_50D80;
typedef struct { f32 xyz[3][3]; } SequencePoints3_50D80;
typedef struct { f32 height; s16 vertices[9],pad; u32 metadata; u8 flags,state; u16 pad1E; s32 value; } HeightResult71820;
u8 *func_150E9FE0(u8 *, s16, u8, s32);
void func_150EA500(u8 *, s16, u8, s32);
typedef struct { f32 x, y; } BloodPoint50D80;
u8 *func_151356D4(BloodPoint50D80 *, f32, f32, f32, u8, u8, s16, s16, s16, s16, u8, s32);
void func_15136404(u8 *, f32, u8, s32);
void func_15138C80(u8 *, u8, s32);
void func_151AF4D0(u8 *, u8, u8, s32);
/* Retail passes promoted argument words. The callee reads the low bytes. */
#if defined(__sgi) && !defined(__GNUC__)
void *func_151C62D0(u8 *, s32, s32, u8 *, s16, s32, s32);
#else
void *func_151C62D0(u8 *, u8, u8, u8 *, s16, u8, s32);
#endif
typedef struct { u8 colors[3][6]; } EffectPalette;
extern EffectPalette D_80084148;
extern u8 *D_8008ABE8[];
extern s32 D_8008CA50;
extern u8 D_80096A3C;
extern SequencePoints3_50D80 D_80096A48;
extern SequencePoints4_50D80 D_80096A6C;
extern SequencePoints6_50D80 D_80096A9C;
typedef struct { s32 items[3]; } SequenceTable418;
extern SequenceTable418 D_80096AE4;
typedef struct { s32 items[4]; } SequenceTable3F8;
extern SequenceTable3F8 D_80096AF0;
extern SequencePoints2_50D80 D_80096B00;
extern SequencePoints8_50D80 D_80096B18;
extern SequenceMatrices50D80 D_80096B78;
extern f32 D_80096BF8;
extern f32 D_80096BFC;
extern f32 D_80096C68;
extern f32 D_80096C6C;
extern f32 D_80096C70;
extern f32 D_80096C74;
extern f32 D_80096C78;
extern f32 D_80096C7C;
extern f32 D_80096C80;
extern f32 D_80096C84;
extern f32 D_80096C88;
extern f32 D_80096C8C;
extern f32 D_80096D80;
extern f32 D_80096D84;
extern f32 D_80096D88;
extern f32 D_80096D8C;
extern f32 D_80096D90;
extern f32 D_80096D94;
extern f32 D_80096D98;
extern f32 D_80096D9C;
extern f32 D_80096DA0;
extern f32 D_80096DA4;
extern f32 D_80096DA8;
extern f32 D_80096DAC;
extern f32 D_80096DB0;
extern f32 D_80096DB4;
extern f32 D_80096DB8;
extern f32 D_80096DBC;
extern f32 D_80096DC0;
extern f32 D_80096DC4;
extern f32 D_80096DC8;
extern f32 D_80096DCC;
extern f32 D_80096DD0;
extern f32 D_800AAA90[3];
extern s16 *D_800C3868[][30];
extern u8 *D_800C3960[][30];
/* Middle sequence handler. Return zero to pass an unhandled event to func_15029BB8. */
s32 func_150265CC(SequenceSearchRecord50D80 *event, s32 channel, s32 parameter, s32 time, s32 group, u8 *primary, u8 *secondary, u8 *record, s32 flags) {
    s32 fadeTicks;
    s32 gain;
    s32 targetGain;
    struct {

        s32 sp734;
        SequenceEvent49D30 *sp738;
        s32 sp73C;
        SequenceEvent49D30 *nextAudio;

    } header;

    s32 startRed;
    s32 startGreen;
    s32 startBlue;
    s32 endRed;
    s32 endGreen;
    s32 endBlue;
    s32 paletteIndex;
    u8 extraSpace[8];
    EffectPalette colors;
    struct {
        f32 *attachmentPoint;
        f32 burstPosition[3];
        u8 gap4D0[4];
        SequencePoint50D80 trackPoint;
        f32 *attachmentOutput;
        f32 *attachmentInput;
        f32 attachmentPosition[3];
        u8 gap4F4[4];
        SequencePoint50D80 impactPoint;
        HeightResult71820 sp504;
        f32 actorProbe[3];
        SequenceEvent49D30 *sp534;
        u8 gap538[4];
        SequenceEvent49D30 *sp53C;
        u8 gap540[4];
        void *sp544;
        u8 gap548[2];
        u8 actorIndex;
        u8 gap54B[1];
        SequenceEvent49D30 *sp54C;
        s32 actorDuration;
        SequenceEvent49D30 *sp554;
        u8 gap558[4];
        SequenceEvent49D30 *sp55C;
        u8 gap560[4];
        SequenceEvent49D30 *sp564;
        s32 sp568;
        BloodPoint50D80 particleOffset;
        SequenceEvent49D30 *sp574;
        u8 gap578[4];
        SequenceEvent49D30 *sp57C;
        u8 gap580[4];
        SequenceMotion50D80 motion;
        SequenceEvent49D30 *sp5A0;
        u8 gap5A4[4];
        s32 sequenceLength;
        u8 gap5AC[4];
        SequenceEvent49D30 *nextSequenceEvent;
        s32 sp5B4;
        SequenceEvent49D30 *sp5B8;
        u8 gap5BC[4];
        SequenceEvent49D30 *sp5C0;
        u8 gap5C4[4];
        SequenceEvent49D30 *sp5C8;
        u8 gap5CC[4];
        SequencePlayerPacket50D80 timedPulse;
        s32 effectOrigin[3];
        f32 effectTarget[3];
        u8 gap5F0[4];
        HeightResult71820 sp5F4;
        f32 heightProbe[3];
        SequencePoint50D80 surfacePoint;
        u8 gap630[16];
        s16 fadeReset[2];
        SequenceOwnerPacket50D80 ownerNotice;
        SequencePoint50D80 markerPoint;
        SequenceEvent49D30 *nextEffectEvent;
        s32 effectDuration;
        u8 gap664[4];
        s8 filterParameter;
        u8 gap669[3];
        SequenceEvent49D30 *nextOwnerEvent;
        u8 gap670[4];
        SequenceEvent49D30 *nextPositionEvent;
        u8 gap678[8];
        f32 sp680;
        f32 sp684;
        u8 gap688[16];
        f32 sp698;
        f32 sp69C;
        f32 sp6A0;
        SequenceEvent49D30 *sp6A4;
        s32 sp6A8;
        u8 gap6AC[4];
        SequencePoint50D80 trackStart;
        SequencePoint50D80 trackTarget;
        u8 gap6C8[4];
        SequenceEvent49D30 *sp6CC;
        u8 gap6D0[4];
        SequenceAnimation50D80 animation;
        SequenceEvent49D30 *sp6EC;
        u8 gap6F0[4];
        SequenceEvent49D30 *sp6F4;
        u8 gap6F8[4];

    } local;
    SequencePoints3_50D80 points3;
    SequencePoints4_50D80 points4;
    SequencePoints6_50D80 points6;
    struct {
        SequenceTable3F8 sp3F8;
        u8 gap408[3];
        u8 sp40B;
        f32 transformedPoint[3];
        SequenceTable418 sp418;
    } ids;
    struct {
        struct17 effectOrigin;
        AngularTrailInput angles;
        LocalizedTrailInput trail;
        ActorBurstPacket97AA0 burst78;
        ActorBurstPacket97AA0 burst77;
        SequenceDebrisActor50D80 debris;
        u8 gap308[0x30];
        SequenceMatrices50D80 matrices;
        SequencePoints8_50D80 points8;
        f32 jointPosition[3];
        SequencePoints2_50D80 points2;
        f32 basePosition[3];
        SequencePlayerPacket50D80 fixedPulse;
        u8 gap3D8[4];
        f32 trailSize;
        struct { u8 red; s8 green, blue, alpha; } trailColor;
        u8 gap3E4[8];
        SequencePoint50D80 soundPosition;
    } lower;

    f32 temp_f18;
    f32 temp_f0;
    f32 var_f2;
    s32 temp_t6;
    s32 var_a0;
    s32 temp_v1_7;
    s32 temp_t1;
    s32 temp_v1_19;
    s32 temp_v0_19;
    s32 var_v0_5;
    s32 var_a1_4;
    SequenceEvent49D30 *sp158;
    u8 *temp_v0_10;
    u8 *temp_v0_16;
    u8 *temp_v0_17;
    void *temp_v0_3;
    void *temp_v0_5;
    void *temp_v0_12;
    void *temp_v0_24;
    SequenceEvent49D30 *sp138;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_14;
    s16 temp_v1_17;
    s16 temp_v1_29;
    u16 temp_t9;
    u8 temp_s0;
    u8 temp_v0_9;
    u8 var_v0_6;
    s8 temp_v0;
    s8 var_s0;
    s8 temp_v1_20;
    s8 var_a1_5;
    s8 temp_v0_22;
    s8 var_a3_2;
    s8 var_a3_3;
    s32 randomAngle;
    s32 effectIndex;

    SequenceEvent49D30 *sp114;
    struct {
        f32 offsetSample;
        f32 speedSample;
        f32 scaleSample;
        u8 gapF4[4];
        s32 spF8;
        struct17 alternateOrigin;
        SequenceEvent49D30 *sp10C;
        u8 gap110[4];
    } low;

    /* Tag 11 uses 16.16 gain. A zero mode selects unity. */
    if (0xB == event->tag) {
        temp_v0 = event->filter4;
        if (temp_v0 == 0) {
            if (event->mode == 0) {
                gain = 0x10000;
            } else {
                gain = (event->mode * 65536) / 255;
            }
            func_1001263C(event->value, gain, 64);
        } else if (temp_v0 == 1) {
            fadeTicks = func_15023BB0((u8 *)event, event->tag, channel, &header.nextAudio, 1, event->value, 1, 2, 0, 0, group) - time;
            if (event->mode == 0) {
                targetGain = 0x10000;
            } else {
                targetGain = (event->mode * 65536) / 255;
            }
            fadeTicks = (s32)((u32)fadeTicks * 22020U) / 60;
            func_151F2D6C(targetGain, fadeTicks);
        } else if (temp_v0 == 3) {
            func_151F2BA8();
        } else if (temp_v0 == 4) {
            func_151F2BE8();
        } else if (temp_v0 == 5) {
            func_151F2C4C();
        }
        goto block_374;
    }
    if (event->tag == 0x11) {
        if (event->filter4 != 0) {
            D_800C3960[group][channel][event->value] = (u8)parameter;
        } else {
            D_800C3960[group][channel][event->value] = 0xFF;
        }
        goto block_374;
    }
    if (event->tag == 5) {
        temp_v1 = event->value;
        if (temp_v1 == 0x11) {
            colors = D_80084148;
            header.sp73C = func_15023BB0((u8 *) event, (s32) event->tag, channel, &header.sp738, 1, (s32) event->value, 0, 0, 0, 0, group) - time;
            if (event->filter4 == 0) {
                temp_v1_3 = event->mode;
                if (temp_v1_3 == 0) {
                    header.sp734 = 0x1000;
                } else if (temp_v1_3 >= 0xC9) {
                    header.sp734 = (s32) temp_v1_3;
                } else {
                    header.sp734 = 0xC8;
                }
                temp_v0 = event->filter5;
                if (temp_v0 >= 3) {
                    paletteIndex = 0;
                } else {
                    paletteIndex = temp_v0;
                }
                temp_v0_3 = (paletteIndex * 6) + (u8 *)&colors;
                temp_t6 = header.sp734 >> 3;
                var_a0 = ((s32) (header.sp734 * 0x28) / 4096) & 0xFF;
                startRed = ((u8 *)temp_v0_3)[0];
                startGreen = ((u8 *)temp_v0_3)[1];
                startBlue = ((u8 *)temp_v0_3)[2];
                endRed = ((u8 *)temp_v0_3)[3];
                endGreen = ((u8 *)temp_v0_3)[4];
                endBlue = ((u8 *)temp_v0_3)[5];
                func_1516D99C((s16) ((s32) record >> 0x10), (s16) (s32) record, 0, 0x1BU, 0U, startRed, startGreen, startBlue, endRed, endGreen, endBlue, 0U, 1U, 6U, 0U, 0U, 0U, 0U, 0U, (u8) (temp_t6 >> 8), (u8) (temp_t6 & 0xFF), 0U, 0U, 0xAU, 0U, 0U, 0U, 0, 0, 0, 0, (u16) header.sp73C, (u8) var_a0, (u8) var_a0, 0xFFU, 0xEU, 8, 8U, 0x25U, 0U, 0xFFU, 8U, 0U, 0U, group, 0U, 0U, flags, 0);
            }
            goto block_374;
        }
        if (temp_v1 == 0xA) {
            var_a0 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp6F4, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
            if (event->filter4 == 0) {
                func_151B9BF0(3, 3, 0, 0, 0, 0x320, 0x4B0, 0x190, 0xC8, 0x66, 0x1C7, 2, (s16) var_a0, (u32) record, (u8) flags, 0);
            }
            goto block_374;
        }
        if (temp_v1 == 0xB) {
            var_a0 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp6EC, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
            if (event->filter4 == 0) {
                func_151B9BF0(0x2F, 1, 0, 0, 0, 0x7D0, 0x3E8, 0x190, 0xC8, 0x400, 0x400, 6, (s16) var_a0, (u32) record, (u8) flags, 0);
            }
            goto block_374;
        }
        if (temp_v1 == 0xC) {
            local.animation.phase = 0;
            local.animation.increment = 0x100;
            local.animation.animation = D_8008CA50;
            local.animation.position[0] = (s16) (s32) (*(f32 *)((u8 *)record+0x0));
            local.animation.position[1] = (s16) (s32) ((*(f32 *)((u8 *)record+0x4)) + (f32) event->filter4);
            local.animation.position[2] = (s16) (s32) (*(f32 *)((u8 *)record+0x8));
            local.animation.field0E = 0x5DC;
            local.animation.field10 = 0x5DC;
            local.animation.rate = -0xA;
            local.animation.callback = 0;
            func_15167AD8(&local.animation, (s32) (u8) flags, 1);
            goto block_374;
        }
        if (temp_v1 == 0x19) {
            temp_v1_7 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp6CC, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
            if (event->filter4 == 0) {
                temp_v0 = event->filter5;
                if (temp_v0 == 0) {
                    temp_v0 = 0xC;
                }
                func_15177F90((u8) temp_v0, record, 0xFFU, (s32) (*(f32 *)((u8 *)record+0x0)), (s32) (*(f32 *)((u8 *)record+0x4)), (s32) (*(f32 *)((u8 *)record+0x8)), 0, temp_v1_7, flags, 0, (s32) event->mode);
            }
            goto block_374;
        }
        if (temp_v1 == 0x1A) {
            temp_v0 = event->filter4;
            if (temp_v0 == 1) {
                temp_v0_3 = D_800C3868[group][channel];
                local.trackTarget.x = (f32) (*(s16 *)((u8 *)temp_v0_3+0x0));
                local.trackTarget.y = (f32) (*(s16 *)((u8 *)temp_v0_3+0x2));
                temp_v0_5 = D_800C3958[group] + (channel * 0x44);
                local.trackTarget.z = (f32) (*(s16 *)((u8 *)temp_v0_3+0x4));
                local.trackStart.x = (*(f32 *)((u8 *)temp_v0_5+0x0));
                local.trackStart.y = (*(f32 *)((u8 *)temp_v0_5+0x4)) + (*(f32 *)((u8 *)temp_v0_5+0x38));
                local.trackStart.z = (*(f32 *)((u8 *)temp_v0_5+0x8));
                func_150B0094((u8 *) &local.trackTarget, (u8 *) &local.trackStart, (u8) flags, 1);
            } else {
                temp_v0_3 = D_800C3868[group][channel];
                temp_v0_5 = D_800C3958[group] + (channel * 0x44);
                func_150E1AB0(0, (f32) (*(s16 *)((u8 *)temp_v0_3+0x0)), (f32) (*(s16 *)((u8 *)temp_v0_3+0x2)), (f32) (*(s16 *)((u8 *)temp_v0_3+0x4)), (*(f32 *)((u8 *)temp_v0_5+0x0)), (*(f32 *)((u8 *)temp_v0_5+0x4)) + (*(f32 *)((u8 *)temp_v0_5+0x38)), (*(f32 *)((u8 *)temp_v0_5+0x8)), 40.0f, 0.0f, 8.0f, 60.0f, 0x258, 0x23U, 0, 0, 0, 0, 0U, 0U, 0, 0U, 0U, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            goto block_374;
        }
        if (temp_v1 == 0x1C) {
            if (primary == 0) {
                return 1;
            } else {
                var_s0 = event->filter4;
                switch (var_s0) {                /* switch 1; irregular */
                case 0:                             /* switch 1 */
                    temp_v1_3 = 3;
block_58:
                    func_150E2DB4(primary, (*(u8 *)((u8 *)primary+0x3B)), temp_v1_3, -1, 0.0f, 0.0f, 156.0f, 0.0f, 0.0f, 636.0f, 3, 0xA, 0xF0U, 0U);
                    break;
                case 1:                             /* switch 1 */
                    temp_v1_3 = 2;
                    goto block_58;
                default:
                    return 1;
                }
            }
            goto block_374;
        }
        if (temp_v1 == 0x1B) {
            local.sp6A8 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp6A4, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
            if (event->filter4 == 0) {
                temp_t9 = (u16) event->mode;
                switch (temp_t9) {                  /* switch 2 */
                case 0:                             /* switch 2 */
                    func_1516E778((u32) record, local.sp6A8, (s32) event->filter5, (s32) (u8) flags, 0);
                    break;
                case 1:                             /* switch 2 */
                    func_150BEF7C(local.sp6A8);
                    break;
                case 2:                             /* switch 2 */
                    local.sp6A0 = (*(f32 *)((u8 *)primary+0x14));
                    local.sp69C = (*(f32 *)((u8 *)primary+0x18));
                    local.sp698 = (*(f32 *)((u8 *)primary+0x1C));
                    temp_s0 = ((s32) (*(u16 *)((u8 *)primary+0x7A)) >> 8) & 0xFF;
                    local.sp684 = func_15048A40(temp_s0);
                    local.sp680 = func_150489B0(temp_s0);
                    temp_t6 = (s32)local.sp698;
                    func_1516F548((s32) (local.sp6A0 + 20.0f), (s32) (local.sp69C + D_80096BF8), temp_t6, local.sp6A8, (s32) (14.0f * local.sp684), 0xB00, (s32) (14.0f * local.sp680), 0xC8, 0x32, 0xA, 6, 7, 0xBE, 0xBE, 0xBE, (s32) (u8) flags, 0);
                    func_1516F548((s32) (local.sp6A0 - 24.0f), (s32) (local.sp69C + 476.0f), temp_t6, local.sp6A8, (s32) (-23.0f * local.sp684), 0x800, (s32) (-23.0f * local.sp680), 0xC8, 0x32, 0xA, 6, 7, 0xBE, 0xBE, 0xBE, ((u8)flags), 0);
                    break;
                case 3:                             /* switch 2 */
                    func_151DC8BC(record, ((s16)local.sp6A8), 1U, 1U, (u8) flags, 0);
                    break;
                case 4:                             /* switch 2 */
                    func_151DC8BC(record, ((s16)local.sp6A8), 0U, 0U, (u8) flags, 0);
                    break;
                }
            }
            goto block_374;
        }
        if (temp_v1 == 0x1F) {
            s32 cmdFlags = (u8)flags;
            if (primary == 0) {
                return 1;
            } else {
                func_150BA4C0(primary, cmdFlags, 1);
            }
            goto block_374;
        }
        if (temp_v1 == 0) {
            if (primary == 0) {
                return 1;
            } else {
                func_151A3390(primary, (u8) flags);
            }
            goto block_374;
        }
        if (temp_v1 == 0x20) {
            func_15165F80(-1, (s32) (*(f32 *)((u8 *)record+0x0)), (s32) (*(f32 *)((u8 *)record+0x4)), (s32) (*(f32 *)((u8 *)record+0x8)), 0x14, 0x14, 1, (u8) flags, 1);
            goto block_374;
        }
        if (temp_v1 != 6) {
            if (temp_v1 == 7) {
                func_150B2494(primary, 9, -1);
                goto block_374;
            }
            if (temp_v1 == 0x21) {
                if (event->filter4 == 0) {
                    func_15136A50((s32) record, (s32) (record + 4), (s32) (record + 8), (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.nextPositionEvent, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x60) {
                if (event->filter4 == 0) {
                    func_150CE150(primary, (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.nextOwnerEvent, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x65) {
                if (event->filter4 == 2) {
                    var_s0 = event->filter5;
                    switch (var_s0) {
                    case 17: case 18: case 21:
                        /* Opcode 0x51 passes the low mode byte by address. */
                        local.filterParameter = (s8) event->mode;
                        func_151494E0((s32) &local.filterParameter, 0x51U);
                        break;
                    case 19:
                        func_150CFC38(((f32) event->mode * D_80096BFC * 300.0f) - 150.0f);
                        break;
                    }
                }
                if (event->filter4 == 0) {
                    /* End at the next marker with filter4 set and the same effect selector. */
                    temp_v1_7 = func_15023BB0((u8 *) event, (s32) event->tag, channel, &local.nextEffectEvent, 1, (s32) event->value, 1, 1, 1, (s32) event->filter5, group) - time;
                    local.effectDuration = temp_v1_7;
                    var_s0 = event->filter5;
                    switch (var_s0) {            /* switch 3 */
                    case 1:                         /* switch 3 */
                        func_15109410(primary, ((s16)local.effectDuration), -1, 0, D_80096C68, 0U, (u8) flags, 1);
                        break;
                    case 2:                         /* switch 3 */
                        func_15109410(primary, ((s16)local.effectDuration), -1, 1, D_80096C6C, 0U, (u8) flags, 1);
                        break;
                    case 3:                         /* switch 3 */
                        func_15109ED4(secondary, ((s16)local.effectDuration), -1, 0, D_80096C70, 0U, (u8) flags, 1);
                        break;
                    case 4:                         /* switch 3 */
                        func_15109ED4(secondary, ((s16)local.effectDuration), -1, 1, D_80096C74, 0U, (u8) flags, 1);
                        break;
                    case 5:                         /* switch 3 */
                        func_1510A344(primary, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 6:                         /* switch 3 */
                        func_151619A0(channel, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 7:                         /* switch 3 */
                        func_15108FFC(channel, local.effectDuration, (u8) flags);
                        break;
                    case 8:                         /* switch 3 */
                        temp_v0_3 = D_800C3958[group] + (channel * 0x44);
                        local.markerPoint.x = (*(f32 *)((u8 *)temp_v0_3+0x0));
                        local.markerPoint.y = (*(f32 *)((u8 *)temp_v0_3+0x4));
                        local.markerPoint.z = (*(f32 *)((u8 *)temp_v0_3+0x8));
                        func_151A9390(5U, 1U, 0, &local.markerPoint, D_80096C78, 100.0f, (s16) local.effectDuration, (u8) flags, 1);
                        break;
                    case 9:                         /* switch 3 */
                        local.ownerNotice.owner = primary;
                        local.ownerNotice.duration = (s16) temp_v1_7;
                        local.ownerNotice.enabled = 1;
                        local.ownerNotice.parameter = 0;
                        local.ownerNotice.ownerId = (*(u8 *)((u8 *)primary+0x3B));
                        temp_v0_9 = (*(u8 *)((u8 *)primary+0x4));
                        switch (temp_v0_9) {        /* switch 4; irregular */
                        default:                    /* switch 4 */
                            local.ownerNotice.variant = 0;
                            break;
                        case 0x57:                  /* switch 4 */
                        case 0x71:                  /* switch 4 */
                            local.ownerNotice.variant = 1;
                            break;
                        case 0x96:                  /* switch 4 */
                            local.ownerNotice.variant = 3;
                            break;
                        }
                        func_15190770(&local.ownerNotice, 0, (u8) flags, 1);
                        break;
                    case 10:                        /* switch 3 */
                        func_150F802C(D_800C3958[group] + (channel * 0x44), ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 11:                        /* switch 3 */
                        fadeTicks = (s16)local.effectDuration;
                        func_150AF738(fadeTicks, (u8) flags, 1);
                        local.fadeReset[0] = 0;
                        local.fadeReset[1] = 0;
                        temp_v0_10 = func_15149130(fadeTicks, -1, 0x4B, -1, 1U, 0U, (u8 *)4, (u8) ((u8)flags), 1);
                        if (temp_v0_10 != 0) {
                            memcpy(temp_v0_10 + 0x28, local.fadeReset, sizeof(local.fadeReset));
                        }
                        break;
                    case 12:                        /* switch 3 */
                        func_150F5C08(primary, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 13:                        /* switch 3 */
                        temp_t9 = (u16) event->mode;
                        if ((s32) temp_t9 >= 0xE9) {
                            temp_t9 = 0;
                        }
                        func_1519EB8C(D_800C3958[group] + (channel * 0x44), temp_t9, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 15:                        /* switch 3 */
                        if ((primary != 0) && (temp_v1_7 > 0)) {
                            (*(s32 *)((u8 *)primary+0x2EC)) = 1;
                            temp_f18 = (f32) local.effectDuration * 0.5f;
                            (*(f32 *)((u8 *)primary+0x2D8)) = temp_f18;
                            (*(f32 *)((u8 *)primary+0x2DC)) = (f32) (1.0f / temp_f18);
                            func_150C4120(primary, ((s16)local.effectDuration), (u8) flags, 1);
                        }
                        break;
                    case 16:                        /* switch 3 */
                        if ((primary != 0) && (temp_v1_7 > 0)) {
                            func_150F6890(primary, ((s16)local.effectDuration), (s32) (u8) flags, 1);
                        }
                        break;
                    case 17:                        /* switch 3 */
                        temp_v1_3 = event->mode;
                        func_150D0134(temp_v1_3, D_800C35E0[group][temp_v1_3], ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 18:                        /* switch 3 */
                        temp_v1_3 = event->mode;
                        func_150D02B4(temp_v1_3, D_800C35E0[group][temp_v1_3], ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 19:                        /* switch 3 */
                        func_150CF680(((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 20:                        /* switch 3 */
                        func_151925C4(primary, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 21:                        /* switch 3 */
                        temp_v1_14 = event->mode;
                        func_150D04C4(temp_v1_14, D_800C35E0[group][temp_v1_14], ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 22:                        /* switch 3 */
                        effectIndex = (u16) event->mode;
                        if ((s32) effectIndex >= 0xCF) {
                            effectIndex = 0;
                        }
                        func_1519ED84(D_800C3958[group] + (channel * 0x44), (s32) effectIndex, ((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 23:                        /* switch 3 */
                        func_150FAE18(((s16)local.effectDuration), (u8) flags, 1);
                        break;
                    case 24:                        /* switch 3 */
                        temp_v0_5 = D_800C3958[group] + (channel * 0x44);
                        local.surfacePoint.x = (*(f32 *)((u8 *)temp_v0_5+0x0));
                        local.surfacePoint.y = (*(f32 *)((u8 *)temp_v0_5+0x4)) + 100.0f;
                        local.heightProbe[0] = local.surfacePoint.x;
                        local.surfacePoint.z = (*(f32 *)((u8 *)temp_v0_5+0x8));
                        local.heightProbe[1] = local.surfacePoint.y + 100.0f;
                        local.heightProbe[2] = local.surfacePoint.z;
                        if (func_15046C80(local.heightProbe, 0U, local.surfacePoint.y - 1000.0f, (u8 *)&local.sp5F4) != 0) {
                            if (local.sp5F4.state != 3) {
                                effectIndex = 1;
                                local.surfacePoint.y = local.sp5F4.height;
                            } else {
                                effectIndex = 0;
                            }
                        } else {

                            effectIndex = 0;
                        }
                        if (effectIndex != 0) {
                            low.speedSample = func_150ADA68();
                            low.scaleSample = func_150ADA68();
                            func_15136698((low.speedSample * D_80096C7C) + D_80096C80, (low.scaleSample * D_80096C84) + D_80096C88, ((func_150ADA20() % 101U) + 0x9B) & 0xFF, 0xFFU, (s16) local.effectDuration, local.sp5F4.vertices, &local.surfacePoint, (u8)(event->mode == 0), 1, (u8) flags, 1);
                        }
                        break;
                    case 25:                        /* switch 3 */
                        temp_v0_5 = D_800C3868[group][channel];


                        temp_v0_12 = D_800C3958[group] + channel * 0x44;
                        local.effectTarget[0] = (f32) (*(s16 *)((u8 *)temp_v0_5+0x0));
                        local.effectTarget[1] = (f32) (*(s16 *)((u8 *)temp_v0_5+0x2));
                        local.effectTarget[2] = (f32) (*(s16 *)((u8 *)temp_v0_5+0x4));
                        local.effectOrigin[0] = (s32) (*(f32 *)((u8 *)temp_v0_12+0x0));
                        local.effectOrigin[1] = (s32) (*(f32 *)((u8 *)temp_v0_12+0x4));
                        local.effectOrigin[2] = (s32) (*(f32 *)((u8 *)temp_v0_12+0x8));
                        func_150E3340(local.effectTarget, local.effectOrigin, (s32)((u32)D_800C3958[group] + channel * 0x44), ((s16)local.effectDuration));
                        break;
                    case 26:                        /* switch 3 */
                        local.timedPulse.kind = 1;
                        local.timedPulse.level = 8;
                        local.timedPulse.playerMask = 1;
                        local.timedPulse.parameter = -1;
                        local.timedPulse.duration = (s16) local.effectDuration;
                        func_151D8868((u8 *)&local.timedPulse, 0, (u8) flags, 1);
                        break;
                    }
                }
                goto block_374;
            }
            if (temp_v1 == 0x5B) {
                if (event->filter4 == 0) {
                    temp_t1 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp5C8, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                    if (event->filter4 != 0) {
                        var_a1_4 = 0x1388;
                    } else {
                        var_a1_4 = temp_t1;
                    }
                    func_151B5240((s16)var_a1_4, (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x5D) {
                if (event->filter4 == 0) {
                    func_15192D48(primary, (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.sp5C0, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x5E) {
                if (event->filter5 == 1) {
                    func_151B09BC(primary, 0, 0x3E8, (u8) flags, 0);
                } else if (event->filter4 == 0) {
                    func_151B09BC(primary, 0, (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.sp5B8, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x4C) {
                if (event->filter4 == 0) {
                    temp_v0_19 = func_15023BB0((u8 *) event, event->tag, channel, &local.nextSequenceEvent, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                    temp_v0_9 = primary[4];
                    if ((temp_v0_9 == 0x49) || (temp_v0_9 == 0x58)) {
                        temp_v0_10 = func_1519003C(primary, &local.sequenceLength);
                        if (temp_v0_10 != 0) {
                            temp_v1_3 = event->mode;
#if !defined(__sgi)
                            /* Retail tests only the upper bound. A negative mode
                             * would read before the preset array on the host. */
                            if (temp_v1_3 < 0) {
                                goto block_374;
                            }
#endif
                            if (temp_v1_3 < local.sequenceLength) {
                                func_1518F51C(primary, temp_v0_10[temp_v1_3], temp_v0_19, -1, -1, -1, 0U, 0, (u8) flags, 1);
                            }
                        }
                    } else {
                        func_1518D1C0(primary, (s16) event->filter5, temp_v0_19, 0U, (u8) flags, 1U, &D_80096A3C);
                    }
                }
                goto block_374;
            }
            if (temp_v1 == 0x53) {
                if (event->filter4 == 0) {
                    temp_t1 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp5A0, 1, (s32) temp_v1, 0, 0, 0, 0, group);
                    local.motion.y = record + 4;
                    local.motion.z = record + 8;
                    local.motion.x = record;
                    local.motion.duration = temp_t1 - time;
                    local.motion.flags = 1;
                    local.motion.mode = 2;
                    local.motion.period = 2.0f;
                    local.motion.scale = 1.0f;
                    func_15134908(&local.motion, 0, (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x50) {
                if (event->filter4 == 0) {
                    func_150E9FE0(primary, (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.sp57C, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x51) {
                if (event->filter4 == 0) {
                    func_150EA500(primary, (s16) (func_15023BB0((u8 *) event, event->tag, channel, &local.sp574, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                }
                goto block_374;
            }
            if (temp_v1 == 0x48) {
                if (event->filter4 == 0) {
                    local.sp568 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp564, 1, (s32) temp_v1, 0, 0, 1, (s32) event->filter5, group) - time;
                    local.particleOffset.x = (func_150ADA68() * 200.0f) + -100.0f;
                    local.particleOffset.y = (func_150ADA68() * 300.0f) + -150.0f;
                    low.offsetSample = func_150ADA68();
                    low.speedSample = func_150ADA68();
                    low.scaleSample = func_150ADA68();
                    temp_t1 = func_150ADA20();
                    func_151356D4(&local.particleOffset, (low.offsetSample * 20.0f) + 10.0f, ((low.speedSample * 65.0f) + 35.0f) * D_80096C8C, ((low.scaleSample * 160.0f) + 200.0f) * D_80096C8C, ((u32) temp_t1 % 101U) + 0x64, 0xFF, (func_150ADA20() % 3U) + 4, local.sp568, 4, 0x40, flags, 1);
                }
                goto block_374;
            }
            if (temp_v1 == 0xF) {
                effectIndex = func_15023BB0((u8 *) event, event->tag, channel, &local.sp55C, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                if (event->filter4 == 0) {
                    func_150C7020(primary, effectIndex, (u8) flags, 1);
                }
                goto block_374;
            }
            if ((temp_v1 != 0x3E) && (temp_v1 != 0x3F)) {
                if (temp_v1 == 0x32) {
                    temp_v1_19 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp554, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                    if (event->filter4 == 0) {
                        temp_v0_10 = D_800C3958[group] + (channel * 0x44);
                        func_150DB518(record, temp_v0_10 + 0x10, temp_v0_10 + 0x18, temp_v0_10 + 0x1C, temp_v0_10 + 0x20, (s16) temp_v1_19, (u8) flags, 0);
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x34) {
                    local.actorDuration = func_15023BB0((u8 *) event, event->tag, channel, &local.sp54C, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                    if (event->filter4 == 0) {
                        temp_v1_20 = event->filter5;
                        if (temp_v1_20 <= 0) {
                            temp_v1_19 = temp_v1_20 & 0xFF;
                        } else {
                            temp_v1_19 = 0;
                        }
                        if (temp_v1_19 == 0) {
                            local.actorIndex = 0xD;
#if !defined(__sgi)
                        } else {
                            /* Negative filters leave the guest stack byte untouched.
                             * Native builds use the same actor index as other filters. */
                            local.actorIndex = 0xD;
#endif
                        }
                        temp_v0_12 = (*(u8 * *)((u8 *)primary+0x2F4));
                        if (temp_v0_12 != 0) {

                            do {
                                temp_v1_14 = (*(s16 *)((u8 *)temp_v0_12+0x1C));
                                if ((local.actorIndex == temp_v1_14) || (local.sp544 = temp_v0_12, (func_1514D4B8(*(s16 *)(D_8008ABE8[local.actorIndex]+4), temp_v1_14) != 0))) {
                                    temp_v0_16 = D_800C3958[group] + (channel * 0x44);
                                    local.sp544 = temp_v0_12;
                                    temp_v0_17 = func_1519E970(((s16)local.actorDuration), (*(u8 * *)((u8 *)temp_v0_12+0x10)), 0U, temp_v0_16 + 0x30, temp_v0_16 + 0x20, (u8) flags, 0);
                                    *(u8 **)(*(u8 **)((u8 *)temp_v0_12+16)+48) = temp_v0_17;
                                }
                                temp_v0_12 = (*(u8 * *)((u8 *)temp_v0_12+0x14));
                            } while (temp_v0_12 != 0);
                        }
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x23) {
                    if (primary == 0) {
                        return 1;
                    } else {
                        temp_v1_19 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp53C, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                        if (event->filter4 == 0) {
                            func_1516F2F8((s32) (primary - D_800CC2D0) / 812, temp_v1_19, temp_v1_19, 0, flags, 0);
                        }
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x22) {
                    if (primary == 0) {
                        return 1;
                    } else {
                        temp_v1_19 = func_15023BB0((u8 *) event, event->tag, channel, &local.sp534, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time;
                        if (event->filter4 == 0) {
                            func_1516F1C0((s32) (primary - D_800CC2D0) / 812, temp_v1_19, (s32) (u8) flags, 0);
                        }
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x52) {

                    if (primary != 0) { func_15136404(primary, 90.0f, (u8) flags, 1); } else return 1;
                    return 1;
                }
                if (temp_v1 == 0x5F) {
                    temp_v0_9 = (u8) event->filter4;
                    switch (temp_v0_9) {            /* switch 5 */
                    case 0:                         /* switch 5 */
                        if (primary != 0) {
                            func_1504715C((u8 *)&local.sp504, primary);
                            local.actorProbe[0] = (*(f32 *)((u8 *)primary+0x14));
                            local.actorProbe[1] = (*(f32 *)((u8 *)primary+0x18)) + 100.0f;
                            local.actorProbe[2] = (*(f32 *)((u8 *)primary+0x1C));
                            if (func_15046C80(local.actorProbe, 0U, (*(f32 *)((u8 *)primary+0x18)) - 300.0f, (u8 *)&local.sp504) != 0) {
                                local.impactPoint.x = local.actorProbe[0];
                                local.impactPoint.y = local.sp504.height;
                                local.impactPoint.z = local.actorProbe[2];
                                func_150CA930(&local.impactPoint);
                            }
                        }
                        break;
                    case 1:                         /* switch 5 */
                        func_151090DC();
                        break;
                    case 2:                         /* switch 5 */
                        if (primary != 0) {
                            switch (primary[4]) {
                            case 0x5A:
                            case 0x74:
                            case 0x75:
                            case 0x7A:
                                    temp_v0_19 = func_1503195C(primary, 0x46, 0U);
                                    if (temp_v0_19 != 0) {
                                        local.attachmentInput = D_800AAA90;
                                        local.attachmentOutput = local.attachmentPosition;
                                        if (func_1514654C(primary, (u8 *) temp_v0_19, 0, &local.attachmentInput, &local.attachmentOutput, 1) != 0) {
                                            func_151C5588(primary, local.attachmentPosition, 0x46, (u8) flags, 1);
                                            func_151C56A4(local.attachmentPosition, ((u8)((u8)flags)), 1);
                                        }
                                    }
                                break;
                            case 0x86:
                                func_150FB324(primary, (u8) flags, 1);
                                break;
                            case 0x4A:
                                func_150E06D8(primary, (u8) event->filter5, (u8) flags, 1);
                                break;
                            case 0x97:
                                func_150F97EC(primary, (u8) flags, 1);
                                break;
                            case 0x98:
                                func_150F9950(primary, (u8) flags, 1);
                                break;
                            }
                        }
                        break;
                    case 3:                         /* switch 5 */
                        temp_v0_5 = D_800C3958[group] + (channel * 0x44);
                        local.trackPoint.x = (*(f32 *)((u8 *)temp_v0_5+0x0));
                        local.trackPoint.y = (*(f32 *)((u8 *)temp_v0_5+0x4));
                        local.trackPoint.z = (*(f32 *)((u8 *)temp_v0_5+0x8));
                        func_151BE850(&local.trackPoint, (*(f32 *)((u8 *)temp_v0_5+0x10)), 1U, 0U, 2U, (u8) flags, 1U);
                        break;
                    case 4:                         /* switch 5 */
                        func_151CFA4C(primary, (u8) flags, 1);
                        break;
                    case 5:                         /* switch 5 */
                        if (primary != 0) {
                            effectIndex = 0;
                            if (event->mode != 0) {
                                if (event->filter5 != 0) {
                                    var_v0_5 = 0xA4;
                                } else {
                                    var_v0_5 = 0xA5;
                                }
                                effectIndex = func_1503195C(primary, var_v0_5, 0U);
                            }

                            if (event->filter5 != 0) {
                                var_v0_5 = 0xA4;
                            } else {
                                var_v0_5 = 0xA5;
                            }
                            func_151C62D0(primary, event->filter5 & 0xFF, 1, (u8 *)effectIndex, var_v0_5, flags, 1);
                        }
                        break;
                    case 6:                         /* switch 5 */
                        func_150BAA14(primary, 9, -1);
                        break;
                    case 7:                         /* switch 5 */
                        func_150E0870(primary, (u8) flags, 1);
                        break;
                    case 8:                         /* switch 5 */
                        local.burstPosition[0] = (*(f32 *)((u8 *)record+0x0));
                        local.burstPosition[1] = (*(f32 *)((u8 *)record+0x4));
                        local.burstPosition[2] = (*(f32 *)((u8 *)record+0x8));
                        func_151D5648(local.burstPosition, (u8) flags, 1);
                        break;
                    case 9:                         /* switch 5 */
                        func_15136C3C(primary, 1U, 1U, 1U, 1U, 0U, (u8) flags, 1);
                        break;
                    case 10:                        /* switch 5 */
                        if ((*(u8 * *)((u8 *)primary+0x1D4)) != 0) {
                            points3 = D_80096A48;
                            points4 = D_80096A6C;
                            points6 = D_80096A9C;
                            ids.sp418 = D_80096AE4;
                            switch (event->filter5) {   /* switch 7; irregular */
                            case 0:                 /* switch 7 */
                                local.attachmentPoint = *(points3.xyz + (func_150ADA20() % 3U));
                                break;
                            case 1:                 /* switch 7 */
                                local.attachmentPoint = *(points4.xyz + (func_150ADA20() & 3));
                                break;
                            case 2:                 /* switch 7 */
                                local.attachmentPoint = *(points6.xyz + (func_150ADA20() % 6U));
                                break;
#if !defined(__sgi)
                            default:
                                /* Only the three attachment sets have matrix indices. */
                                return 1;
#endif
                            }
#if !defined(__sgi)
                            /* The random helper runs before the second selector read. */
                            if ((u8)event->filter5 >= 3) {
                                return 1;
                            }
#endif
                            func_15143134(local.attachmentPoint, ids.transformedPoint, (ids.sp418.items[event->filter5] << 6) + (*(u8 * *)((u8 *)primary+0x1D4)));
                            func_151C329C(ids.transformedPoint, (s32) (u8) flags, 1);
                        }
                        break;
                    case 11:                        /* switch 5 */
                        temp_v1_19 = 0;
                        ids.sp3F8 = D_80096AF0;
                        do {
                            func_151C970C(1, (ids.sp3F8.items[temp_v1_19] * 0x34) + D_800D3098);
                            temp_v1_19 = (temp_v1_19 + 1) & 0xff;
                        } while (temp_v1_19 < 4);
                        break;
                    case 12:                        /* switch 5 */
                        temp_t6 = func_150ADA20();
                        func_15107B78(primary, (s16) (temp_t6 & 0xFF), (s16) ((func_150ADA20() & 0x7F) - 0x40), (u8) flags, 1);
                        break;
                    case 13:                        /* switch 5 */
                        func_151CC290(D_800DBFF0);
                        break;
                    case 14:                        /* switch 5 */
                        lower.soundPosition.x = (*(f32 *)((u8 *)record+0x0));
                        lower.soundPosition.y = (*(f32 *)((u8 *)record+0x4));
                        lower.soundPosition.z = (*(f32 *)((u8 *)record+0x8));
                        temp_t9 = (u16)event->filter5;
                        if (temp_t9 >= 0xE9) {
                            temp_t9 = 0;
                        }

                        if (event->mode != 0) {
                            var_f2 = (f32) event->mode * D_80096D80;
                        } else {
                            var_f2 = 1.0f;
                        }
                        func_1519EA78(&lower.soundPosition, (u16) temp_t9, var_f2, (u8) flags, 1);
                        break;
                    case 15:                        /* switch 5 */
                        lower.trailColor.red = 0xAE;
                        lower.trailColor.green = 0xD2;
                        lower.trailColor.blue = 0xFF;
                        lower.trailColor.alpha = (func_150ADA20() % 61U) + 0x96;
                        temp_f18 = (func_150ADA68() * 20.0f) + 25.0f;
                        temp_f0 = temp_f18;
                        if (event->filter5 != 0) {
                            temp_f0 = temp_f18 * D_80096D84;
                        }
                        lower.trailSize = temp_f0;
                        randomAngle = func_150ADA20();
                        var_v0_5 = func_150ADA20();
                        func_15107700(primary, (s16) (randomAngle & 0xFF), (s16) (((u32) var_v0_5 % 129U) - 0x3F), (s16) ((func_150ADA20() % 21U) + 0xA), 4, 40.0f, lower.trailSize, 0, 2, (u8 *)&lower.trailColor, (u8) flags, 1);
                        break;
                    case 16:                        /* switch 5 */
                        func_150F16DC(primary, (u8) event->filter5, (*(u8 *)((u8 *)event+0x7)), (u8) flags, 1);
                        break;
                    case 17:                        /* switch 5 */
                        lower.fixedPulse.kind = 1;
                        lower.fixedPulse.duration = 0x32;
                        lower.fixedPulse.level = 8;
                        lower.fixedPulse.playerMask = 1;
                        lower.fixedPulse.parameter = -1;
                        func_151D8868((u8 *)&lower.fixedPulse, 0, (s32) (u8) flags, 1);
                        break;
                    case 18:                        /* switch 5 */
                        if ((*(u8 * *)((u8 *)primary+0x1D4)) != 0) {
#if defined(__sgi)
                            lower.points2.words[0] = D_80096B00.words[0];
                            lower.points2.words[1] = D_80096B00.words[1];
                            lower.points2.words[2] = D_80096B00.words[2];
                            lower.points2.words[3] = D_80096B00.words[3];
                            lower.points2.words[4] = D_80096B00.words[4];
                            lower.points2.words[5] = D_80096B00.words[5];
#else
                            lower.points2 = D_80096B00;
#endif
#if !defined(__sgi)
                            if ((u8)event->filter5 >= 2) {
                                return 1;
                            }
#endif
                            func_15143134(lower.points2.xyz[event->filter5], lower.basePosition, (*(u8 * *)((u8 *)primary+0x1D4)));
                            func_15131EE4((u8 *) lower.basePosition, 0.646f, (s32) (u8) flags, 0);
                        }
                        break;
                    case 19:                        /* switch 5 */
                        if ((*(u8 * *)((u8 *)primary+0x1D4)) != 0) {
                            lower.points8 = D_80096B18;
#if defined(__sgi)
                            lower.matrices.words[0] = D_80096B78.words[0];
                            lower.matrices.words[1] = D_80096B78.words[1];
#else
                            lower.matrices = D_80096B78;
#endif
                            temp_v1_20 = event->filter5;
#if !defined(__sgi)
                            if ((u8)temp_v1_20 >= 8) {
                                return 1;
                            }
#endif
                            func_15143134(lower.points8.xyz[temp_v1_20], lower.jointPosition, (lower.matrices.index[temp_v1_20] << 6) + (*(u8 * *)((u8 *)primary+0x1D4)));
                            func_15131EE4((u8 *) lower.jointPosition, 6.9900002f, (u8) flags, 0);
                        }
                        break;
                    case 20:                        /* switch 5 */
                        temp_v0_12 = D_800C3958[group] + (channel * 0x44);
                        lower.debris.origin[0] = (s16) (s32) (*(f32 *)((u8 *)temp_v0_12+0x0));
                        lower.debris.origin[1] = (s16) (s32) ((*(f32 *)((u8 *)temp_v0_12+0x4)) + 50.0f);
                        lower.debris.origin[2] = (s16) (s32) (*(f32 *)((u8 *)temp_v0_12+0x8));
                        func_15170B90((u8 *)&lower.debris, 1, 1, 2, (u8) flags, 0);
                        break;
                    case 21:                        /* switch 5 */
                        if (primary != 0) {
                            func_1507DE4C(primary);
                            func_15138C80(primary, (u8) flags, 0);
                        }
                        break;
                    case 22:                        /* switch 5 */
                        if (primary != 0) {
                            func_15193660(primary, (s32) (u8) flags, 0);
                        }
                        break;
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x40) {
                    func_151A0A10(primary, 0x28, (u8) flags, 1);
                    goto block_374;
                }
                if (temp_v1 == 0x4D) {
                    lower.burst77.count = (func_150ADA20() % 5U) + 5;
                    lower.burst77.position[0] = (*(f32 *)((u8 *)record+0x0));
                    lower.burst77.position[1] = (*(f32 *)((u8 *)record+0x4));
                    lower.burst77.position[2] = (*(f32 *)((u8 *)record+0x8));
                    lower.burst77.radius = D_80096D88;
                    lower.burst77.speed = D_80096D8C;
                    lower.burst77.speedRange = 15.5f;
                    lower.burst77.scale = D_80096D90;
                    lower.burst77.duration = 0x5A;
                    lower.burst77.angle0 = -7;
                    lower.burst77.range0 = 0x2D;
                    lower.burst77.angle1 = -0x34;
                    lower.burst77.range1 = 0x20;
                    lower.burst77.unk54 = 0;
                    lower.burst77.unk55 = 0;
                    lower.burst77.unk56 = 0x32;
                    lower.burst77.unk58 = 0x19;
                    lower.burst77.scaleRange = D_80096D94;
                    lower.burst77.unk44 = D_80096D98;
                    lower.burst77.direction[0] = 0.0f;
                    lower.burst77.direction[1] = 0.0f;
                    lower.burst77.direction[2] = 0.0f;
                    lower.burst77.unk4C = -3.0f;
                    lower.burst77.unk48 = 0.0;
                    lower.burst77.unk50 = 6.0f;
                    func_151A6F00(&lower.burst77, 1U, (u8) flags, 1);
                    goto block_374;
                }
                if (temp_v1 == 0x4E) {
                    lower.burst78.count = (func_150ADA20() % 6U) + 6;
                    lower.burst78.position[0] = (*(f32 *)((u8 *)record+0x0));
                    lower.burst78.position[1] = (*(f32 *)((u8 *)record+0x4));
                    lower.burst78.position[2] = (*(f32 *)((u8 *)record+0x8));
                    lower.burst78.radius = D_80096D9C;
                    lower.burst78.speed = D_80096DA0;
                    lower.burst78.speedRange = D_80096DA4;
                    lower.burst78.scale = D_80096DA8;
                    lower.burst78.duration = 0x5A;
                    lower.burst78.range0 = 0xFF;
                    lower.burst78.angle0 = 0;
                    lower.burst78.angle1 = -0x40;
                    lower.burst78.range1 = 0x28;
                    lower.burst78.unk54 = 0;
                    lower.burst78.unk55 = 0;
                    lower.burst78.unk56 = 0x32;
                    lower.burst78.unk58 = 0x19;
                    lower.burst78.scaleRange = D_80096DAC;
                    lower.burst78.unk44 = D_80096DB0;
                    lower.burst78.direction[0] = 0.0f;
                    lower.burst78.direction[1] = 0.0f;
                    lower.burst78.direction[2] = 0.0f;
                    lower.burst78.unk4C = -4.0f;
                    lower.burst78.unk48 = 0.0;
                    lower.burst78.unk50 = 8.0f;
                    func_151A6F00(&lower.burst78, 1U, (u8) flags, 1);
                    goto block_374;
                }
                if (temp_v1 == 0x4F) {
                    lower.trail.position.x = (*(f32 *)((u8 *)record+0x0));
                    lower.trail.position.y = (*(f32 *)((u8 *)record+0x4));
                    lower.trail.position.z = (*(f32 *)((u8 *)record+0x8));
                    lower.angles.firstAngleBase = -0x14;
                    lower.angles.firstAngleRange = 0x31;
                    lower.angles.secondAngleBase = -0x34;
                    lower.angles.secondAngleRange = 0x2B;
                    lower.trail.timeBase = D_80096DB4;
                    lower.trail.timeRange = 17.0f;
                    lower.trail.scaleBase = 2.5f;
                    lower.trail.scaleRange = D_80096DB8;
                    lower.trail.radiusBase = 25.0f;
                    lower.trail.radiusRange = D_80096DBC;
                    lower.trail.countBase = 0xF;
                    lower.trail.countRange = 0xA;
                    lower.trail.requestSelectorBase = 3;
                    lower.trail.requestSelectorRange = 4;
                    lower.trail.durationBase = 0x28;
                    lower.trail.durationRange = 0x1E;
                    lower.trail.modeBase = 0x64;
                    lower.trail.modeRange = 0x64;
                    lower.trail.selector = 0;
                    lower.trail.opaqueChance = 0.5f;
                    lower.trail.firstValue = 0x10;
                    lower.trail.secondValue = 0xF;
                    lower.trail.requestValue = 0;
                    func_15153F18(&lower.angles, &lower.trail, 0, (s32) (u8) flags, 1);
                    goto block_374;
                }
                if (temp_v1 == 0x24) {

                    lower.effectOrigin.unk0 = (*(f32 *)((u8 *)record+0x0));
                    lower.effectOrigin.unk4 = (*(f32 *)((u8 *)record+0x4));
                    lower.effectOrigin.unk8 = (*(f32 *)((u8 *)record+0x8));
                    temp_v0_22 = event->filter4;
                    if (temp_v0_22 != 0) {
                        var_a1_4 = temp_v0_22;
                    } else { var_a1_4 = 0xA; }
                    var_v0_6 = (u8) event->filter5;
                    if ((s32) var_v0_6 >= 0xD) {
                        var_v0_6 = 0;
                    }
                    func_151DBAA8(&lower.effectOrigin, (s32) var_a1_4, var_v0_6, (u8) flags, 0);
                    goto block_374;
                }
                if (temp_v1 == 0x10) {
                    var_v0_6 = (u8) event->filter4;
                    if ((s32) var_v0_6 >= 0x1B) {
                        var_v0_6 = 0;
                    }
                    func_151AF4D0(primary, var_v0_6, (u8) flags, 0);
                    goto block_374;
                }
                if (temp_v1 == 0x47) {
                    func_151925C4(primary, 0x32, (u8) flags, 0);
                    goto block_374;
                }
                if (temp_v1 == 0x2E) {
                    temp_v1_19 = (u8)flags;
                    func_150C1F60((u8) flags);
                    func_150C2290(temp_v1_19);
                    func_150C2424(temp_v1_19);
                    goto block_374;
                }
                if (temp_v1 == 0x31) {
                    func_150DAE70(primary, 0, (u8) flags, 0);
                    goto block_374;
                }
                if (temp_v1 == 0x33) {
                    var_a1_5 = event->filter4;
                    if (var_a1_5 >= 0x10) {
                        var_v0_6 = 0xF;
                    } else {
                        var_v0_6 = var_a1_5 & 0xFF;
                    }
                    temp_v0_24 = D_800C3958[group] + (channel * 0x44);
                    var_a1_5 = event->filter5;
                    temp_v1_17 = 0x64;
                    if (var_a1_5 != 0) {
                        temp_v1_17 = (s16) var_a1_5;
                    }
                    func_15148F1C(var_v0_6, (*(f32 *)((u8 *)record+0x0)), (*(f32 *)((u8 *)record+0x4)), (*(f32 *)((u8 *)record+0x8)), (s32) ((*(f32 *)((u8 *)temp_v0_24+0x20)) * D_80096DC8), (s32) (((*(f32 *)((u8 *)temp_v0_24+0x10)) + 180.0f) * D_80096DC0), (s32) ((*(f32 *)((u8 *)temp_v0_24+0xC)) * D_80096DC0), ((*(f32 *)((u8 *)temp_v0_24+0x38)) * D_80096DC4) + 0.5f, (s16) (s32) temp_v1_17, ((*(f32 *)((u8 *)temp_v0_24+0x18)) * D_80096DC4) + 1.0f, (*(f32 *)((u8 *)temp_v0_24+0x1C)) * D_80096DC4, (u8) flags);
                    goto block_374;
                }
                if (temp_v1 == 0x35) {
                    var_a1_5 = event->filter4;
                    effectIndex = var_a1_5;
                    if (var_a1_5 >= 2) {
                        effectIndex = 1;
                    }
                    func_150DB9E0(primary, (s32) effectIndex, (u8) flags);
                    goto block_374;
                }
                if (temp_v1 == 0x26) {
                    if (primary == 0) {
                        return 1;
                    } else {
                        var_v0_5 = func_15023BB0((u8 *) event, event->tag, channel, &sp158, 1, (s32) temp_v1, 0, 0, 0, 0, group);
                        if (event->filter4 == 0) {
                            (*(s8 *)((u8 *)primary+0x276)) = 1;
                            (*(s16 *)((u8 *)primary+0x282)) = (s16) (var_v0_5 - time);
                        }
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x27) {
                    temp_v0_22 = event->filter4;
                    temp_f0 = 1.0f;
                    var_f2 = 30.0f;

                    if (temp_v0_22 != 0) {
                        effectIndex = temp_v0_22;
                    } else { effectIndex = 1; }
                    temp_v0_22 = event->filter5;
                    if (temp_v0_22 != 0) {
                        temp_f0 = (f32) temp_v0_22 * D_80096DCC;
                    }
                    temp_v1_17 = event->mode;
                    if (temp_v1_17 >= 0) {
                        var_f2 = (f32) temp_v1_17;
                    }
                    func_1518B264((f32 *) record, var_f2, temp_f0, (s32) effectIndex, (u8) flags);
                    goto block_374;
                }
                if (temp_v1 == 2) {
                    var_a3_2 = event->filter4;
                    temp_f0 = 1.0f;
                    var_f2 = 30.0f;
                    effectIndex = 1;
                    if (var_a3_2 != 0) {
                        effectIndex = var_a3_2;
                    }
                    var_a3_2 = event->filter5;
                    if (var_a3_2 != 0) {
                        temp_f0 = (f32) var_a3_2 * D_80096DD0;
                    }
                    temp_v1_29 = event->mode;
                    if (temp_v1_29 >= 0) {
                        var_f2 = (f32) temp_v1_29;
                    }
                    func_1518B2A8((f32 *) record, var_f2, temp_f0, (s32) effectIndex, 0x1EU, 0x64, (u8) flags);
                    goto block_374;
                }
                if (temp_v1 == 0x28) {
                    if (secondary != 0) {
                        func_15171600(secondary, (s32) (u8) flags, 0);
                    } else if (primary != 0) {
                        func_15171BF4(primary, (u8) flags);
                    }
                    goto block_374;
                }
                if (temp_v1 == 0x29) {
                    if (secondary != 0) {
                        func_15170EC4(secondary, (u8) flags, 0);
                    } else if (primary != 0) {
                        func_151711C4(primary);
                    }
                    goto block_374;
                }
                if (temp_v1 != 0x2A) {
                    if (temp_v1 == 0x2B) {
                        func_1518B6B0((*(f32 *)((u8 *)record+0x0)), (*(f32 *)((u8 *)record+0x4)), (*(f32 *)((u8 *)record+0x8)), (u8) flags, 0);
                        goto block_374;
                    }
                    if (temp_v1 == 0x2C) {
                        func_15023BB0((u8 *) event, event->tag, channel, &sp138, 1, (s32) temp_v1, 0, 0, 0, 0, group);
                        if (event->filter4 == 0) {

                        }
                        goto block_374;
                    }
                    if (temp_v1 == 0x2F) {
                        if (primary == 0) {
                            return 1;
                        } else if (event->filter4 == 0) {
                            func_1516ED68((s32) (primary - D_800CC2D0) / 812, func_15023BB0((u8 *) event, event->tag, channel, &sp114, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time, (s32) (u8) flags, 0);
                        }
                        goto block_374;
                    }
                    if (temp_v1 == 0x39) {
                        if (event->filter4 == 0) {
                            func_150C2804((f32 *) record, (f32 *) (record + 4), (f32 *) (record + 8), (s16) (func_15023BB0((u8 *) event, event->tag, channel, &low.sp10C, 1, (s32) temp_v1, 0, 0, 0, 0, group) - time), (u8) flags, 0);
                        }
                        goto block_374;
                    }
                    if (temp_v1 == 0x3A) {

                        low.alternateOrigin.unk0 = (*(f32 *)((u8 *)record+0x0));
                        low.alternateOrigin.unk4 = (*(f32 *)((u8 *)record+0x4));
                        low.alternateOrigin.unk8 = (*(f32 *)((u8 *)record+0x8));
                        temp_v0_22 = event->filter4;
                        if (temp_v0_22 != 0) {
                            var_a1_4 = temp_v0_22;
                        } else {
                            var_a1_4 = 0xA;
                        }
                        func_151DBAA8(&low.alternateOrigin, (s32) var_a1_4, 6U, (u8) flags, 0);
                        goto block_374;
                    }
                    return 0;
                }
                goto block_374;
            }
            goto block_374;
        }
        return 1;
    }
    return 0;
block_374:
    return 1;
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
    s32 ticks, isZeroMode;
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
                sound->channel = channel;
                sound->remaining = duration;
                sound->duration = duration;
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
                isZeroMode = SEQ_EVENT->mode == 0;
                func_1517EE40(D_80084110[SEQ_EVENT->filter5][0], D_80084110[SEQ_EVENT->filter5][1],
                              D_80084110[SEQ_EVENT->filter5][2], colorTicks, isZeroMode, 0);
                /* Retail reads the mode again after applying the fade. */
                isZeroMode = SEQ_EVENT->mode == 0;
                D_800C3C8A = isZeroMode;
            } else if (seek) {
                func_15023DE0(&before, &after, NULL, &afterTime, channel, SEQ_EVENT->tag, 1,
                              SEQ_EVENT->value, 1, 0, D_800C35B0[group], group);
                if (before) {
                    isZeroMode = before->mode == 0;
                    func_1517EE40(D_80084110[before->filter5][0], D_80084110[before->filter5][1],
                                  D_80084110[before->filter5][2], 0, isZeroMode, 0);
                    isZeroMode = before->mode == 0;
                    D_800C3C8A = isZeroMode;
#if defined(__sgi) && !defined(__GNUC__)
                    /* Keep the restored fade state store before IDO sets the return value. */
finishFadeSeek:
#endif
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
        if (func_150265CC((SequenceSearchRecord50D80 *)value, channel, parameter, priority, group,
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

