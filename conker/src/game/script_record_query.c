#include <ultra64.h>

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
    s32 actorIndex;
    s32 slot;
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
            actorIndex = func_15084000(args[2] & ~0xF000);
            return func_15114050(record, actorIndex);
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
            slot = args[2];
            if (slot == 0) {
                return ((ScriptRecordValue *)(record + 0x7C))[0].word;
            }
            if (slot == 1) {
                return ((ScriptRecordValue *)(record + 0x7C))[1].word;
            }
            if (slot == 2) {
                return ((ScriptRecordValue *)(record + 0x7C))[2].word;
            }
            break;
        case 34:
            slot = args[2];
            if (slot == 0) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[0].value;
            }
            if (slot == 1) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[1].value;
            }
            if (slot == 2) {
                return (s32)((ScriptRecordValue *)(record + 0x7C))[2].value;
            }
            break;
        case 35:
            return (record[0x73] & 4) != 0;
    }
    return 0;
}
