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

s32 func_150408CC(struct148 *arg0) {
    return func_1504072C(arg0->unk4);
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

void func_10007DA0(void);

/* Read the signed command byte on either host byte order. */
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define VALIDATOR_OPCODE(cmd) ((s8)((cmd)->unk0 >> 24))
#else
#define VALIDATOR_OPCODE(cmd) (*(s8 *)(cmd))
#endif

#define DL_REPORT() do { D_8003C8E0 = 0x0C00005B; func_150AD770(); } while (0)
#define DL_REFRESH() do { D_800BE9C0 = 1 - D_800BE9C0; func_10007DA0(); D_800BE9C0 = 1 - D_800BE9C0; } while (0)

/* With no end address, stop before G_ENDDL. A bounded walk checks every
 * command through the last full slot below the exclusive end address.
 * The parent argument identifies the calling command in a nested list. */
void func_150403C8(void *start, u32 end, s32 parent) {
    struct148 *cmd;
    struct {
        s32 failed;
        s32 pad[2];
    } state;
    u32 segment;
    s32 checkSync;
    u32 address;
    s32 offset;
    u32 header;
    u32 base;

    state.failed = 0;
    cmd = start;
    while ((!end && VALIDATOR_OPCODE(cmd) != -33) || (end && (u32)cmd < end)) {
        checkSync = 0;
        switch (VALIDATOR_OPCODE(cmd)) {
            case -34: /* G_DL */
                address = cmd->unk4;
                state.failed = func_150408CC(cmd);
                segment = (address >> 24) & 15;
                address &= 0xFFFFFF;
                address += D_800C6860[segment];
                address |= 0x80000000;
                if (++D_800C68A1 == 20) {
                    func_15040CC8((u8 *)cmd);
                    DL_REPORT();
                }
                if (address > 0x80000000 && address < 0xA0000000 && !(address & 7)) {
                    func_150403C8((void *)address, 0, (s32)cmd);
                } else {
                    func_15040CC8((u8 *)cmd);
                    DL_REPORT();
                    DL_REFRESH();
                }
                if (D_800C68A1 > 0) {
                    D_800C68A1--;
                } else {
                    DL_REPORT();
                    DL_REFRESH();
                }
                break;
            case -25: /* G_RDPPIPESYNC */
                D_800C68A0 = 0;
                break;
            case -28: case -27: case -10: case 6: case 7:
            case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
            case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
                D_800C68A0 = 1;
                break;
            case 5: /* G_TRI1 */
                state.failed = func_1504082C((u32 *)cmd);
                D_800C68A0 = 1;
                break;
            case 1: /* G_VTX */
                state.failed = func_15040754(cmd);
                break;
            case -3: /* G_SETTIMG */
                D_800848B0 = cmd->unk4;
                break;
            case -1:
                checkSync = 1;
                break;
            case -30: case -29: case -20: case -19: case -18:
            case -9: case -8: case -7: case -5: case -4: case -2:
                checkSync = 1;
                break;
            case -22: case -21:
                checkSync = 1;
                break;
            case -37: /* G_MOVEWORD, segment table */
                header = cmd->unk0;
                base = cmd->unk4;
                offset = header & 0xFFFF;
                if (((header >> 16) & 0xFF) == 6) {
                    D_800C6860[offset / 4] = base;
                }
                break;
            case -45: case -44: case -43: case -42: case -41: case -40: case -39:
            case -38: case -36: case -35: case -33: case -32: case -31: case -26:
            case -24: case -23: case -17: case -16: case -15: case -14: case -13:
            case -12: case -11: case -6: case 0: case 2: case 3: case 4: case 8:
                break;
            default:
                DL_REPORT();
                break;
        }
        if (checkSync && D_800C68A0) {
            func_15040CC8((u8 *)cmd);
            D_800C68A0 = 0;
            DL_REPORT();
            DL_REFRESH();
        }
        if (state.failed) {
            state.failed = 0;
            func_15040CC8((u8 *)cmd);
            DL_REPORT();
            DL_REFRESH();
        }
        cmd++;
    }
}

#undef VALIDATOR_OPCODE
#undef DL_REPORT
#undef DL_REFRESH
