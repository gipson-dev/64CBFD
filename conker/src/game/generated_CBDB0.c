#include <ultra64.h>
s32 func_1000F568(s32, u32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

extern s32 D_800D3840;
u16 func_10010F30();
u32 func_1509F354();
void func_15114D24(void *, s32, s32, s16, s16, s32);
void func_1509F47C();
u16 func_1509F4E8();
u16 func_1509F5A8();
void func_1509F5F4();
u16 func_1509F6B0();
s32 func_1509F6E8();
void func_15103C14();

/* These promoted interfaces preserve full O32 words at the script boundary;
 * each provider narrows its named byte/halfword parameters on entry.
 * Dispatch the sound record and wrap ordinary handles in the script tag. */
u32 func_1509EFF0(s32 sound, s32 *record) {
    u32 result;
    s32 pitch;
    s32 pan;
    s32 forced;

    if (D_800D3840 == 1) {
        result = func_1509F6B0(sound, 0x7FFF, 0, 0x40);
    } else {
        result = record[1];
        switch (result) {
            case 1:
                pan = 0x40;
                if (D_800D3840 >= 4) {
                    pitch = record[3];
                    if (D_800D3840 == 5) {
                        pan = record[4];
                    }
                } else {
                    pitch = 0;
                }
                result = func_1509F6B0(sound, record[2], pitch, pan);
                break;
            case 0:
                switch (record[5] & 0xF000) {
                    case 0x2000:
                        return func_1509F354(sound, record[2] & 0xFFF,
                            record[3], record[4], record[5] & 0xFFF,
                            record[6], record[7]);
                    case 0x3000:
                        func_1509F47C(sound, record[2] & 0xFFF, record[4],
                            record[5] & 0xFFF, record[6], record[7]);
                        return 0;
                    case 0x4000:
                        return func_1509F4E8(sound, record[2] & 0xFFF,
                            record[4], record[5] & 0xFFF, record[6]);
                    default:
                        result = func_1509F5A8(sound, record[2] & 0xFFF, record[4]);
                        break;
                }
                break;
            case 2:
                forced = 0;
                if (D_800D3840 >= 7) {
                    if (record[6] != 0) {
                        forced = 1;
                    }
                }
                func_1509F5F4(sound & 0xFFF, record[2], record[3] & 0xFFF,
                    record[4], record[5], forced);
                result = 0;
                break;
            case 3:
                result = func_1509F6E8(sound, record[3] & 0xFFF,
                    record[2], record[4], record[5]);
                break;
            case 4:
                func_15103C14(sound, record[3] & 0xFFF, record[2], record[4], record[5]);
                return 0x7000;
            default:
                return 0;
        }
    }
    if (result != 0) {
        result = (result << 16) | 0x7000;
    }
    return result;
}

extern u8 D_800CC2D0[];
u8 *func_151149AC(u8);
s32 func_15114050(u8 *, s32);
s32 func_151140C4(u8 *);
s32 func_15084000(s32);

typedef union {
    s32 word;
    f32 value;
} ScriptRecordValue;

/* Script table D_80088498, type 3. Look up the low byte of the ID.
 * Commands 33 and 34 interpret the same three slots as words or floats. */
s32 func_1509ED74(s32 id, s32 command, s32 *args) {
    u8 *record;
    s32 i;
    u8 *actor;
    s32 bit;

    record = func_151149AC(id);
    if (record == NULL) {
        return 0;
    }
    switch (command) {
        case 19:
            return func_15114050(record, -1);
        case 20:
            /* Strip the script type nibble before resolving the actor. */
            return func_15114050(record, func_15084000(args[2] & ~0xF000));
        case 21:
            /* Keep scanning after an unmarked ID match. */
            actor = D_800CC2D0;
            for (i = 0; i < 25; i++, actor += 0x32C) {
                if (*(s32 *)actor == args[2] && func_15114050(record, i)) {
                    return 1;
                }
            }
            return 0;
        case 22:
            if ((record[0x4F] & 4) == 4) {
                return 1;
            }
            return 0;
        case 23:
            bit = func_151140C4(record);
            if (bit < 0) {
                return 0;
            }
            return bit | 0x2000;
        case 24:
            return record[0x4F];
        case 25:
            if (*(s32 *)(record + 0x84) == *(s32 *)(record + 0x7C)) {
                return 1;
            }
            return 0;
        case 26:
            return *(s32 *)(record + 0x3C);
        case 27:
            return record[0x73] & 3;
        case 28:
            return record[0x6E] == 0;
        case 29:
            return *(s16 *)(record + 0x10);
        case 30:
            return *(s16 *)(record + 0x12);
        case 31:
            return *(s16 *)(record + 0x14);
        case 32:
            return (s32)*(f32 *)(record + 8);
        case 33:
            if (args[2] == 0) {
                return ((ScriptRecordValue *)(record + 0x7C))[0].word;
            }
            if (args[2] == 1) {
                return ((ScriptRecordValue *)(record + 0x7C))[1].word;
            }
            if (args[2] == 2) {
                return ((ScriptRecordValue *)(record + 0x7C))[2].word;
            }
            break;
        case 34:
            if (args[2] == 0) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[0].value;
            }
            if (args[2] == 1) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[1].value;
            }
            if (args[2] == 2) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[2].value;
            }
            break;
        case 35:
            return (record[0x73] & 4) != 0;
    }
    return 0;
}

typedef struct {
    s32 primary;
    s32 secondary;
    s32 mode;
} ScriptRecordPreset;
extern ScriptRecordPreset D_80088C90[];
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
/* The retail callee takes the record. Its result is ignored here. */
void func_150E4928(u8 *);
void func_15173C90(s32, s32, s32);

/* Script table D_800884D4, type 3. The return value is command-specific.
 * Integer triples skip INT_MAX. Fixed-point triples compare after conversion. */
s32 func_1509E900(s32 id, s32 command, s32 *args) {
    u8 *record;
    f32 x;
    f32 y;
    f32 z;
    s32 index;
    f32 unchanged;
    f32 scale;

    record = func_151149AC(id);
    if (record == NULL) {
        return 0;
    }
    switch (command) {
        case 0:
            record[0x6E] = 0;
            if (*(s32 *)(record + 0x38) != 0) {
                record[0x6F] |= 0xF;
            }
            return 1;
        case 1:
            record[0x6E] = 1;
            return 1;
        case 2:
            if (args[2] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x10) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x12) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x14) = args[4];
            }
            return 1;
        case 12:
            index = func_15086D48(args[2]);
            if (index != -1) {
                /* A missing key returns 255. Retail can consume the prior
                 * stack values if the coordinate lookup writes nothing.
                 * Native builds leave the coordinates unchanged on failure. */
#ifdef __GNUC__
                if (!func_15086CBC(index, &x, &y, &z)) {
                    return 1;
                }
#else
                func_15086CBC(index, &x, &y, &z);
#endif
                *(s16 *)(record + 0x10) = (s32)x;
                *(s16 *)(record + 0x12) = args[3] + (u32)(s16)y;
                *(s16 *)(record + 0x14) = (s32)z;
            }
            return 1;
        case 3:
            unchanged = (f32)0x78000000;
            scale = 65536.0f;
            if ((f32)args[2] != unchanged) {
                *(f32 *)(record + 0x7C) = (f32)args[2] / scale;
            }
            if ((f32)args[3] != unchanged) {
                *(f32 *)(record + 0x80) = (f32)args[3] / scale;
            }
            if ((f32)args[4] != unchanged) {
                *(f32 *)(record + 0x84) = (f32)args[4] / scale;
            }
            return 1;
        case 4:
            if (args[2] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x7C) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x80) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x84) = args[4];
            }
            return 1;
        case 5:
            *(s32 *)(record + 0x3C) = args[2];
            return 1;
        case 6:
            record[0x73] &= ~3;
            record[0x73] |= args[2] & 3;
            return 1;
        case 7:
            if (args[2]) {
                record[0x73] |= 4;
            } else {
                record[0x73] &= ~4;
            }
            return 1;
        case 8:
            *(u32 *)(record + 0x3C) &= 0xFFFF;
            *(u32 *)(record + 0x3C) |= (u32)args[2] << 16;
            *(s32 *)(record + 0x7C) = args[3];
            return 1;
        case 9:
            func_150E4928(record);
            return 0;
        case 10:
            *(s32 *)(record + 0x38) = D_80088C90[args[2]].primary;
            *(s32 *)(record + 0x78) = D_80088C90[args[2]].secondary;
            record[0x92] = D_80088C90[args[2]].mode;
            break;
        case 11:
            func_15173C90(args[2], args[3], record[0x72]);
            return 0;
        case 13:
            record[0x4F] = (record[0x4F] & ~args[3]) | args[2];
            break;
        case 14:
            if (args[2] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5A) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5C) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5E) = args[4];
            }
            break;
        case 15:
            if (args[2] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x60) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x64) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x68) = args[4];
            }
            break;
        case 16:
            if (args[2] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x00) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x04) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x08) = args[4];
            }
            break;
        case 17:
            *(s16 *)(record + 0x88) = args[2];
            break;
        case 18:
            record[0x8A] = args[2];
            break;
    }
    return 0;
}

// Matched with the explicit unsigned halfword narrowing used by retail.
s32 func_1509F248(s32 arg0, u8 *arg1) {
    if (arg0 != 0) {
        func_100111C8((u16) ((*(s32 *) (arg1 + 0x0) & 0xFFFF0000) >> 16));
    }
    return 1;
}

void func_1509F660(s32, s32);
/* Full-width call slots are narrowed inside this provider. */
s32 func_1509F77C(u32, s32, s32, s32, s32);

/* Decode the packed identifiers for the three recognized record commands. */
s32 func_1509F284(s32 unused, s32 command, u32 *record) {
    switch (command) {
        case 1:
            func_1509F660(record[2] & 0xFFF, 0);
            return 1;
        case 0:
            func_1509F660(record[2] & 0xFFF, 1);
            return 1;
        case 2:
            func_1509F77C((record[0] & 0xFFFF0000U) >> 16, record[2] & 0xFFF, record[3], record[4], record[5]);
            return 1;
    }
    return 0;
}

s32 func_1509F33C(s32 arg0, s32 arg1, s32 *arg2) {
    return 0;
}

struct struct127;
struct struct127 *func_1505EEF4(s32);
s32 func_10010894(struct struct127 *);
s32 func_150ADA20(void);
s32 func_10010344(u16, void *, s32, s16, u16);
/* Choose an enabled sound and consume its mask bit only if playback succeeds.
 * Sound offsets wrap to u16; shift indices follow the N64 modulo-32 rule.
 * A zero byte span retains the original divide trap; an unreachable mask retries.
 * Distance words remain live until the successful selection is submitted. */
u32 func_1509F354(first, last, mask, volume, actorKey, distance, farDistance)
u32 first;
u32 last;
u32 mask;
u32 volume;
s32 actorKey;
s16 distance;
u32 farDistance;
{
    struct struct127 *actor;
    u8 span;
    u8 selected;

    actor = func_1505EEF4(actorKey);
    if (volume >= 0x8000U) volume = 0x7FFF;
    if (actor == NULL) return mask;
    if (func_10010894(actor) == 0) {
        if (mask == 0) {
            mask = 0xFFFFFFFFU >> ((0U - (u8)(last - first + 1)) & 31);
        }
        span = last - first + 1;
        do {
            selected = (u32)func_150ADA20() % span;
        } while ((mask & (1U << (selected & 31))) == 0);
        if (func_10010344((u16)(first + selected), actor, volume, distance, farDistance) != 0) {
            mask ^= 1U << (selected & 31);
        }
    }
    return mask;
}

void func_1509F47C(arg0, arg1, arg2, arg3, arg4, arg5)
s32 arg0;
s32 arg1;
s32 arg2;
s32 arg3;
s16 arg4;
s32 arg5;
{
    u8 *record = func_151149AC((u8) arg3);
    func_15114D24(record, func_1000F568(arg0, (u8) (arg1 - arg0 + 1)), arg2, arg4, arg5, 0);
}

typedef struct {
    s16 x, y, z, distanceLimit;
    u8 pad8[0x2C];
} RecordSoundEntry;
extern RecordSoundEntry *D_800D3098;

/* Select a sound and submit it at the record position with a bounded distance. */
u16 func_1509F4E8(first, last, volume, index, distance)
s32 first;
s32 last;
u16 volume;
s32 index;
u32 distance;
{
    RecordSoundEntry *record = &D_800D3098[index];
    s32 limit = record->distanceLimit;
    s32 selected;

    if (distance >= (u32)limit) {
        distance = limit - 1;
    }
    selected = func_1000F568(first, (u8)((u32)last - (u32)first + 1));
    return func_10010F88(selected, volume, 0, 0, 0, record->x, record->y, record->z, distance, limit);
}

/* Forward the playback handle consumed by the script dispatcher. */
u16 func_1509F5A8(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
u16 arg2;
{
    return func_10010F30(func_1000F568(arg0, (u8) (arg1 - arg0 + 1)), arg2, 0x40, 0, 0);
}

void func_1509F5F4(arg0, arg1, arg2, arg3, arg4, arg5)
u16 arg0;
s32 arg1;
s32 arg2;
s16 arg3;
s32 arg4;
s32 arg5;
{
    void *object = (void *) func_1505EEF4(arg2);

    if (object != 0) {
        if ((arg5 != 0) || (func_10010894(object) == 0)) {
            func_10010344(arg0, object, arg1, arg3, arg4);
        }
    }
}

void func_1509F660(s32 arg0, s32 arg1) {
    void *temp_v0 = (void *)func_1505EEF4(arg0);

    if (temp_v0 != 0) {
        if (arg1 != 0) {
            func_10010A3C(temp_v0);
        } else {
            func_100109D0(temp_v0);
        }
    }
}

// Matched with guarded incoming-argument spill/reload scheduling.
/* Forward the playback handle consumed by the script dispatcher. */
u16 func_1509F6B0(arg0, arg1, arg2, arg3)
s32 arg0;
u16 arg1;
s16 arg2;
u8 arg3;
{
    /* Script order is sound, volume, pitch, pan. Keep pitch signed across the swap. */
    s32 pitch = arg2;

    return func_10010F30(arg0, arg1, arg3, (s16)pitch, 0);
}

s32 func_1509F6E8(arg0, arg1, arg2, arg3, arg4)
s32 arg0;
s32 arg1;
u16 arg2;
s32 arg3;
s32 arg4;
{
    u8 *object = (u8 *)func_1505EEF4(arg1);
    s32 x, y, z;

    if (object == 0) {
        return 0;
    }
    x = (s32)*(f32 *)(object + 0x14);
    y = (s32)*(f32 *)(object + 0x18);
    z = (s32)*(f32 *)(object + 0x1C);
    return func_10010F88(arg0, arg2, 0, 0, 0, x, y, z, arg3, arg4);
}

// Matches retail directly from the explicit coordinate temporaries.
/* Preserve full incoming words; narrow identifiers at the downstream call. */
s32 func_1509F77C(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *object = (u8 *)func_1505EEF4(arg1);
    s32 x = (s32)*(f32 *)(object + 0x14);
    s32 y = (s32)*(f32 *)(object + 0x18);
    s32 z = (s32)*(f32 *)(object + 0x1C);

    return func_1000F91C(
        (u16) arg0,
        0x7FFF,
        (s16) arg2,
        0,
        0,
        x,
        y,
        z,
        arg3,
        arg4);
}

s32 func_1509F800(s32 arg0, s32 arg1, s32 *arg2) {
    return 0;
}

s32 func_1509F818(u8 arg0, u8 arg1, u8 arg2) {
    func_150AD770();
    return 0;
}
