#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Selective display-list interpreter interface. */
void func_15040A78(Gfx *, Gfx *, Gfx *);


void func_15040350(void *arg0, u32 arg1) {
    s32 i;

    D_800C68A0 = D_800848B0 = 0;
    D_800C68A1 = 0;

    for (i = 0; i < 16; i++) {
        D_800C6860[i] = -1;
    }
    D_800C6860[0] = 0;
    func_150403C8(arg0, arg1, 0);
}

// contains jump relative
/* Non-matching C placeholders for asm/nonmatchings/game_6D800/func_150403C8.s. */
void func_150403C8(void *arg0, u32 arg1, s32 arg2) {
}

s32 func_1504072C(s32 arg0) {
    if ((arg0 & 7) != 0) {
        return 1;
    }
    return 0;
}

void func_15040748(s32 arg0) {
}

s32 func_15040754(struct148 *arg0) { // overly simple
    s32 temp_a2;
    s32 temp_a1;

    temp_a1 = (arg0->unk0 >> 1) & 0x7F;
    temp_a2 = (arg0->unk0 >> 12) & 0xFF;
    temp_a1 = temp_a1 - temp_a2;

    if (temp_a1 < 0) {
        return 1;
    }
    return func_1504072C(arg0->unk4);
}

void func_150407A0(void) {
}

void func_150407A8(s32 arg0) {
}

void func_150407B4(s32 arg0) {
}

void func_150407C0(s32 arg0) {
}

void func_150407CC(s32 arg0) {
}

void func_150407D8(s32 arg0) {
}

void func_150407E4(s32 arg0) {
}

void func_150407F0(s32 arg0) {
}

void func_150407FC(s32 arg0) {
}

void func_15040808(s32 arg0) {
}

void func_15040814(s32 arg0) {
}

void func_15040820(s32 arg0) {
}

s32 func_1504082C(u32 *arg0) {
    s32 tmp0 = (*arg0 >> 16) & 0xff;
    s32 tmp1 = (*arg0 >> 8) & 0xff;
    s32 tmp2 = (*arg0 >> 0) & 0xff;

    if ((tmp0 & 1) || (tmp1 & 1) || (tmp2 & 1)) {
        return 1;
    } else {
        return 0;
    }
}

void func_1504086C(s32 arg0) {
}

void func_15040878(s32 arg0) {
}

void func_15040884(s32 arg0) {
}

void func_15040890(s32 arg0) {
}

void func_1504089C(s32 arg0) {
}

void func_150408A8(s32 arg0) {
}

void func_150408B4(s32 arg0) {
}

void func_150408C0(s32 arg0) {
}

void func_150408CC(struct148 *arg0) {
    func_1504072C(arg0->unk4);
}

void func_150408F0(s32 arg0) {
}

void func_150408FC(s32 arg0) {
}

void func_15040908(s32 arg0) {
}

void func_15040914(s32 arg0) {
}

void func_15040920(s32 arg0) {
}

void func_1504092C(s32 arg0) {
}

void func_15040938(s32 arg0) {
}

void func_15040944(s32 arg0) {
}

void func_15040950(s32 arg0) {
}

void func_1504095C(s32 arg0) {
}

void func_15040968(s32 arg0) {
}

void func_15040974(s32 arg0) {
}

void func_15040980(s32 arg0) {
}

void func_1504098C(s32 arg0) {
}

void func_15040998(s32 arg0) {
}

void func_150409A4(s32 arg0) {
}

void func_150409B0(s32 arg0) {
}

void func_150409BC(s32 arg0) {
}

void func_150409C8(s32 arg0) {
}

void func_150409D4(s32 arg0) {
}

void func_150409E0(s32 arg0) {
}

void func_150409EC(s32 arg0) {
}

void func_150409F8(s32 arg0) {
}

void func_15040A04(s32 arg0) {
}

void func_15040A10(s32 arg0) {
}

void func_15040A1C(s32 arg0) {
}

void func_15040A28(s32 arg0) {
}

void func_15040A34(s32 arg0) {
}

void func_15040A40(s32 arg0) {
}

void func_15040A4C(void) {
}

void func_15040A54(s32 arg0) {
}

void func_15040A60(s32 arg0) {
}

void func_15040A6C(s32 arg0) {
}

/* Interpret nested display lists and dispatch the inclusive selected range. */
/* N64 commands store the opcode in their first big-endian byte. */
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define DISPLAY_LIST_OPCODE_6D800(command) ((u8)((command)->words.w0 >> 24))
#else
#define DISPLAY_LIST_OPCODE_6D800(command) (*(u8 *)(command))
#endif

void func_15040A78(Gfx *start, Gfx *executeFrom, Gfx *executeThrough) {
    /* Balanced nested calls use this bounded twenty-entry workspace. */
    Gfx *returns[20];
    Gfx *cursor;
    s32 depth = 0;
    u8 active;
    s32 opcode;
    u32 address;
    u32 offsetMask, virtualBase;
    u32 header0, header1;
    s32 segment;
    u8 fieldType;
    u16 byteOffset;
    s32 i, count;

    for (i = 0; i < 16; i++) {
        D_800C6860[i] = -1;
    }
    D_800C6860[0] = 0;
    active = 0;
    if ((u32)executeThrough < (u32)start) {
        return;
    }
    cursor = start;
    do {
        offsetMask = 0xFFFFFFU;
        virtualBase = 0x80000000U;
        if (cursor == executeFrom) {
            active = 1;
        }
        opcode = DISPLAY_LIST_OPCODE_6D800(cursor);
        if (active != 0) {
            D_800844B0[opcode]((s32)cursor);
        }
        if (cursor == executeThrough) {
            active = 0;
        }
        switch (opcode) {
            case 0:
                cursor++;
                break;
            case 0xDF:
                cursor = returns[--depth];
                break;
            case 0xDE:
                returns[depth++] = cursor + 1;
                address = cursor->words.w1;
                cursor++;
                segment = (address >> 24) & 15;
                if (D_800C6860[segment] != -1) {
                    cursor = (Gfx *)(((address & offsetMask) + ((u32 *)D_800C6860)[segment]) | virtualBase);
                } else {
                    depth--;
                }
                break;
            case 0xDB:
                header0 = cursor->words.w0;
                header1 = cursor->words.w1;
                fieldType = (header0 >> 16) & 255;
                byteOffset = header0 & 65535;
                if (fieldType == 6) {
                    D_800C6860[byteOffset >> 2] = header1;
                }
                cursor++;
                break;
            case 1:
                if (active != 0) {
                    count = (cursor->words.w0 >> 12) & 255;
                    /* Retain the empty retail vertex delay. */
                    for (i = 0; i < count; i++) {
                    }
                }
                cursor++;
                break;
            case 0xDA:
                cursor++;
                break;
            case 0xDC:
                cursor++;
                break;
            default:
                cursor++;
                break;
        }
    } while ((u32)cursor <= (u32)executeThrough || depth > 0);
}

#undef DISPLAY_LIST_OPCODE_6D800

void func_15040CC8(u8 *arg0) {
    s32 i;
    s32 record;

    /* Retail retains this short empty delay before dispatching the records. */
    for (i = 0; i < 16; i++) {
    }

    /* Inhibit pointer strength reduction without emitting a divide. */
    for (i = -20; i < 10; i = (i + 1) / 1) {
        record = (s32)(arg0 + i * 8);
        D_800844B0[*(u8 *)record]((s32)record);
    }
    if (D_800848B0 != 0) {
        func_1500390C(D_800848B0);
    }
}

void func_15040D60(s32 arg0) {
}

void func_15040D6C(s32 arg0) {
}

void func_15040D78(s32 arg0) {
}
