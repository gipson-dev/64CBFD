#include <ultra64.h>
#include "string.h"

#include "functions.h"
#include "variables.h"


void func_16000000(void) {
    func_160012B0(278, &D_160046AC);
}

s32 func_16000028(void) {
    if (D_16003890 & 0xC000) {
        D_16003AF4 = 1;
        return 3;
    }
    return 0;
}

void func_16000058(void) {
    s32 i;
    s32 phi_s2;

    func_16001338(255, 255, 255);
    func_160012B0(44, &D_160046D0); // "MAIN MENU"
    phi_s2 = 108;
    for(i = 0; i < 2; i++) {
        if (D_16003B1C == i) {
            func_16001338(255, 0, 0);     // red
        } else {
            func_16001338(255, 255, 255); // white
        }
        func_160012B0(phi_s2, D_16003B20[i]);
        phi_s2 += 32;
    }
    if (D_16003B1C == 2) {
        func_16001338(255, 0, 0);     // red
    } else {
        func_16001338(255, 255, 255); // white
    }
    if (D_16003AF0 != 0) {
        if ((D_1600389C->unk120 == 32) && (D_160038A4 == 0)) {
            func_160012B0(phi_s2, &D_160046DC);
        } else if (D_16003AF0 != 0) {
            func_160012B0(phi_s2, &D_160046E8);
        }
    } else {
        func_160012B0(phi_s2, &D_160046F4); // "RETRY CODE"
    }
    func_16001338(255, 255, 255);
    func_160012B0(611, &D_16004700); // "Version"
    func_16001044(619, 1, 163);
    func_160012B0(643, &D_16004708); // "Built"
    func_160012B0(651, &D_16004710); // "Dec 19 2000"
    func_160012B0(663, &D_1600471C); // "09:57:42"
}

s32 func_16000224(void) {
    s32 res = 0;

    if (D_16003890 & 0x40000) { // D_JPAD is 0x0400
        D_16003B1C -= 1;
        res = 1;
    }
    if (D_16003890 & 0x80000) { // U_JPAD is 0x0800
        D_16003B1C += 1;
        res = 1;
    }
    if (D_16003B1C >= 3) {
        D_16003B1C = 0;
    }
    if (D_16003B1C < 0) {
        D_16003B1C = 2;
    }
    if (D_16003890 & A_BUTTON) {
        switch(D_16003B1C) {
            case 0:
                res = 3;
                D_16003AF4 = 2;
                break;
            case 1:
                res = 3;
                D_16003AF4 = 3;
                break;
            case 2:
                res = 4;
                break;
        }
    }
    return res;
}

void func_16000304(void) {
}

void func_1600030C(void) {
}

void func_16000314(void) {
    switch(D_16003B28) {
        case 0:
            func_16000424(D_1600389C);
            func_160006CC(D_1600389C);
            break;
        case 1:
        case 2:
            func_16000590(D_1600389C);
            break;
    }
}

s32 func_16000384(void) {
    s32 res = 0;

    if (D_16003890 & (R_CBUTTONS | D_CBUTTONS)) {
        D_16003B28 += 1;
        if (D_16003B28 >= 3) {
            D_16003B28 = 0;
        }
        return 3;
    }
    if (D_16003890 & (L_CBUTTONS | U_CBUTTONS)) {
        D_16003B28 -= 1;
        if (D_16003B28 < 0) {
            D_16003B28 = 2;
        }
        return 3;
    }
    if (D_16003890 & B_BUTTON) {
        D_16003AF4 = 1;
        res = 3;
    }
    return res;
}

void func_16000424(struct118 *arg0) {
    // TODO is this a RGB struct?
    u32 tmp0;
    u32 tmp1;
    s32 pad;

    func_16001338(255, 255, 255);
    func_160012B0(35, &D_16004728);     // "Pc"
    func_16001044(43, 0, arg0->unk11C);
    func_160012B0(67, &D_1600472C);     // "Cause"
    func_16001044(75, 0, arg0->unk120);
    func_16001338(128, 128, 255);
    tmp0 = arg0->unk120;
    tmp1 = (tmp0 >> 2) & 0xF;

    func_160012B0(107, D_16003848[tmp1]);
    if (tmp1 == 11) {
        func_16001044(111, 1, (tmp0 >> 28) & 3);
    }
    func_16001338(255, 255, 255);
    func_160012B0(131, &D_16004734);      // "Sr"
    func_16001044(139, 0, arg0->unk118);
    func_160012B0(163, &D_16004738);      // "Badvadr"
    func_16001044(171, 0, arg0->unk124);
    func_160012B0(195, &D_16004740);      // "Thread"
    func_16001044(203, 1, arg0->unk14);
    if (D_160038A4 != 0) {
        func_160012B0(52, &D_16004748);   // "Lockup_Now"
    }
}

void func_16000590(void *savedContext) {
    register s32 *context = savedContext;
    s32 firstRegister = 0;
    s32 status = context[0x4B]; /* FPCSR at byte offset 0x12C. */
    s32 row;
    s32 i;
    s32 wordOffset;

    func_160012B0(3, D_160047A4);
    func_16001044(0xA, 0, status);

    /* FPCSR bits 12 through 17 select the six exception labels. */
    status = (u32)status >> 12;
    row = 0x2C;
    for (i = 0; i < 6; i++) {
        if (status & 1) {
            func_160012B0(row, D_16003B30[i]);
            row += 0x20;
        }
        status = (u32)status >> 1;
    }

    i = 0;
    row = 0xC3;
    if (D_16003B28 == 1) {
        wordOffset = 0x4C;
    } else {
        wordOffset = 0x6C;
        firstRegister = 0x10;
    }
    /* Each page shows the low words of 16 big-endian register slots. */
    do {
        func_160012B0(row, D_160047AC);
        func_16001044(row + 2, 1, i + firstRegister);
        func_16001044(row + 5, 2, context[wordOffset + 1]);
        wordOffset += 2;
        row += 0x20;
        i++;
    } while (i < 16);
}

typedef struct {
    s32 value;
} DebugLabel;

void func_160006CC(void *arg0) {
    struct {
        DebugLabel label;
    } storage;
    u8 *label;
    u8 *entry;
    s32 pos;
    register s32 next;

    storage.label = *(DebugLabel *)&D_16003B48;
    label = (u8 *)&storage.label;
    pos = 0x123;
    entry = D_160037F0;
    func_16001338(0xC0, 0xC0, 0xFF);
    next = *(u8 *)(u32)D_160037F0;
    do {
        label[0] = next;
        label[1] = entry[1];
        func_160012B0(pos, label);
        {
            u8 index = entry[2];
            pos += 3;
        func_16001044(pos, 0, ((s32 *) arg0)[index + 1]);
        }
        pos += 0xD;
        next = entry[3];
        entry += 3;
    } while (next != 0);
}

void func_1600078C(void) {
    u32 stackPointer;
    u8 prefix;
    u32 address;
    s32 row;

    /* The saved register is 64-bit. The viewer walks its low 32-bit address. */
    stackPointer = (u32)((OSThread *)D_1600389C)->context.sp;
    func_16001338(0, 255, 0);
    func_160012B0(11, &D_160047B0);
    address = ((u32)D_16003B4C * 4) + stackPointer;
    if (((address & 3) == 0) && (address >= 0x80000000U) && (address < 0x80800001U)) {
        /* Highlight the saved stack pointer in red. Scrolling does not move the color ranges. */
        if (D_16003B4C == 0) {
            func_16001338(255, 0, 0);
        } else {
            if ((address >= (u32)&D_8002D4B0) && (address < ((u32)&D_8002D4B0 + 0x400))) {
                func_16001338(128, 128, 255);
            } else if ((address >= (u32)&D_8002D8B0) && (address < ((u32)&D_8002D8B0 + 0x4000))) {
                func_16001338(255, 128, 128);
            } else {
                func_16001338(255, 255, 255);
            }
        }
        row = 97;
        {
            s32 value;
            u32 i = 0;

            do {
                func_16001044(row, 0, address);
                func_160012B0(row + 8, &D_160047BC);
                value = *(s32 *)address;
                prefix = ((u32)value >> 24);
                if (prefix == 0x80) {
                    func_16001338(128, 128, 255);
                } else if (prefix == 0x15) {
                    func_16001338(255, 0, 0);
                } else if (prefix == 0x16) {
                    func_16001338(128, 255, 128);
                } else if (prefix == 0x10) {
                    func_16001338(255, 0, 0);
                } else {
                    func_16001338(255, 255, 255);
                }
                func_16001044(row + 0xC, 0, value);
                func_160012B0(row + 0x16, &D_160047C0);
                func_16001338(255, 255, 255);
                func_16001044(row + 0x16, 1, value);
                if ((address >= (u32)&D_8002D4B0) && (address < ((u32)&D_8002D4B0 + 0x400))) {
                    func_16001338(128, 128, 0xFF);
                } else if ((address >= (u32)&D_8002D8B0) && (address < ((u32)&D_8002D8B0 + 0x4000))) {
                    func_16001338(255, 128, 128);
                } else {
                    func_16001338(255, 255, 255);
                }
                i += 1;
                row += 0x20;
                address += 4;
            } while (i != 22);
        }
    }
}

s32 func_16000A5C(void) {
    s32 res = 0;

    if ((D_160036F3 >= 41) || (D_16003890 & U_CBUTTONS)) {
        D_16003B4C -= 1;
        if (D_16003B4C < 0) {
            D_16003B4C = 0;
        } else {
            res = 3;
        }
    } else if ((D_160036F3 < -40) || (D_16003890 & D_CBUTTONS)) {
        D_16003B4C += 1;
        if (D_16003B4C >= 201) {
            D_16003B4C = 200;
        }
        res = 3;
    }
    if ((D_16003890 & B_BUTTON)) {
        D_16003AF4 = 1;
        res = 3;
    }
    return res;
}

/* The handwritten TLB reader fills the debugger tables and returns no value. */
void func_16003650(void);

/* Called from func_10007DAC with the saved exception context. */
s32 func_16000B14(struct118 *arg0) {
    s32 state = 0;
    s32 pageBase;
    s32 oddPageBit;
    s32 firstPass = 1;
    s32 i;
    void (*drawFunc)(void);
    s32 (*inputFunc)(void);

    if (D_8002AC5C != 0) {
        return 0;
    }
    D_16003888 = 0;
    if ((D_8002AAE8[0] == 0) || (D_8002AAE8[1] == 0)) {
        D_8002AAE8[0] = 0x80350000;
        D_8002AAE8[1] = 0x80350000;
        return 0;
    }

    func_16003650();
    D_160038AC[15] = D_8003C8E8[0];
    D_1600392C[15] = D_8003C8E8[1];
    D_160039E8 = D_8003C8E8[2];
    D_16003A68 = D_8003C8E8[3];

    if ((arg0->unk11C & 0xFF000000) != 0x15000000) {
        D_16003AF0 = 1;
    } else {
        /* Select the even or odd page, then compare the base of the 8 KiB pair. */
        pageBase = arg0->unk11C & ~0xFFF;
        oddPageBit = pageBase & 0x1000;
        pageBase &= ~0x1000;
        D_16003AF0 = 0;
        for (i = 0; i < 32; i++) {
            if ((pageBase == D_160039AC[i]) && ((oddPageBit ? D_1600392C[i] : D_160038AC[i]) & 2)) {
                D_16003AF0 = 1;
            }
        }
    }

    if ((u8)((u32)D_8003C8E0 >> 24) == 0xC) {
        arg0 = (struct118 *)&D_80031AE0;
    }
    {
        s32 activeBuffer = D_8002BDE0[1];
        if (activeBuffer == D_8002AAE8[1]) {
            /* Signed byte stores let IDO reuse the page scan's constant one. */
            *(s8 *)&D_16003888 = 1;
        }
    }
    D_1600389C = arg0;
    /* Clear the exception flag even when the saved PC matches. */
    D_160038A4 = 0;
    if ((arg0->unk120 == 0x20) && (arg0->unk11C == (s32)func_150AD770)) {
        *(s8 *)&D_160038A4 = 1;
    }

    do {
        if ((firstPass == 0) && (state & 2)) {
            func_16001678();
        }
        drawFunc = D_16003AF8[D_16003AF4];
        if (drawFunc != NULL) {
            drawFunc();
        }
        osWritebackDCacheAll();
        do {
            state = 0;
            D_16003898 = D_16003894;
            func_16001700();
            func_16001830(&D_160036F0);
            if (firstPass != 0) {
                D_16003898 = D_16003894;
            }
            D_16003894 = D_160036F0.unk0;
            if (D_160036F0.unk2 >= 0x33) {
                D_16003894 |= 0x20000;
            }
            if (D_160036F0.unk2 < -0x32) {
                D_16003894 |= 0x10000;
            }
            if (D_160036F0.unk3 >= 0x33) {
                D_16003894 |= 0x40000;
            }
            if (D_160036F0.unk3 < -0x32) {
                D_16003894 |= 0x80000;
            }
            D_16003890 = (D_16003894 ^ D_16003898) & D_16003894;
            inputFunc = D_16003B08[D_16003AF4];
            if (inputFunc != NULL) {
                state = inputFunc();
            }
        } while ((state & 5) == 0);
        firstPass = 0;
    } while ((state & 4) == 0);

    if (D_16003AF0 == 0) {
        arg0->unk10 = 4;
        arg0->unk12 = 0;
        return 1;
    }
    if ((arg0->unk120 == 0x20) && (D_160038A4 == 0)) {
        arg0->unk11C += 4;
        return 1;
    }
    return 0;
}

// Matched with guarded register-allocation normalization.
void func_16000F8C(s32 row, f32 value) {
    struct F8Storage {
        u8 tmp[0x2C];
        union {
            f32 f;
            u32 bits;
        } value;
    };
    struct F8Storage storage;

    if ((row >= (D_160038A0 << 5)) && (row < 833)) {
        u32 bits;
        storage.value.f = value;
        bits = storage.value.bits;
        /* Retail prints NaN for subnormals and infinities too. Both zeros use %f. */
        if ((((bits & 0x7F800000U) >> 23) == 0) ||
            (((bits & 0x7F800000U) >> 23) >= 0xFFU)) {
            /* Unsigned doubling discards only the sign bit, including for -0. */
            /* IDO folds both divisions and keeps the input in v1 for the mask. */
            bits = (bits / 1U) + (bits / 1U);
            if (bits != 0) {
                func_160012B0(row, D_160047D0);
                return;
            }
        }
        func_16001B34(storage.tmp, D_160047D4, D_160047DC, D_160047E0, (f64) value);
        func_160012B0(row, storage.tmp);
    }
}

void func_16001044(s32 row, s32 format, s32 number) {
    s32 cursor;
    u8 glyph;
    s32 i;
    s32 printed;
    s32 remainder;
    s32 part; /* Rightmost column, decimal digit or float exponent. */
    DebugDecimalDivisors divisors;
    /* The float is promoted before formatting, so the text can reuse its slot. */
    union {
        u8 buf[48];
        struct {
            u8 prefix[36];
            union {
                s32 bits;
                f32 f;
            } value;
        } input;
    } scratch;

    divisors = D_16003B50;

    if (row >= (D_160038A0 << 5) && row < 0x341) {
        cursor = func_1600160C(row);
        switch (format) {
        case 0:
            /* Draw hex right to left. Reuse row as the digit count. */
            part = cursor + 0x70;
            cursor = part;
            row = 0;
            do {
                glyph = number & 0xF;

                if (glyph >= 10) {
                    glyph += 7;
                }
                glyph += '0';
                func_160014F0(cursor, glyph);
                number >>= 4;
                row++;
                cursor -= 0x10;
            } while (row != 8);
            break;
        case 1: {
            if (number < 0) {
                cursor = func_160014F0(cursor, '-');
                /* Preserve the MIPS wrap for INT_MIN. */
                number = (s32)(0U - (u32) number);
            }
            printed = 0;
            for (i = 9; i >= 0; i--) {
                s32 divisor = divisors.powers[i];
                part = number / divisor;

                remainder = number % divisor;
                number = remainder;
                if (part > 0 || printed || i == 0) {
                    cursor = func_160014F0(cursor, (u8) (part + '0'));
                    printed = 1;
                }
            }
            break;
        }
        case 2: {
            /* Subnormals, infinities and NaNs share the same label. */
            part = (number & 0x7F800000) >> 23;

            if ((part <= 0 || part >= 0xFF) && (part != 0 || ((u32) number << 9) != 0)) {
                func_160012B0(row, D_160047E4);
            } else {
                scratch.input.value.bits = number;
                func_16001B34(scratch.buf, D_160047E8, D_160047F0, D_160047F4, (f64) scratch.input.value.f);
                func_160012B0(row, scratch.buf);
            }
            break;
        }
        }
    }
}

void func_160012B0(s32 arg0, u8 *arg1) {
    if (arg1 && (arg0 >= (D_160038A0 << 5)) && (arg0 < 833)) {
        s32 fb = func_1600160C(arg0);
        while (*arg1 != 0) {
            fb = func_160014F0_wide(fb, *arg1 & 0xFF);
            *arg1++;
        }
    }
}
// convert rgb to rgba16
void func_16001338(u8 arg0, u8 arg1, u8 arg2) {
    D_1600388C = ((arg0 & 0xF8) << 8) | ((arg1 & 0xF8) << 3) | ((arg2 & 0xF8) >> 2) | 1;
}

// Fill a rectangle with the current color (D_1600388C).
void func_16001390(s16 x0, s16 y0, register s16 x1, s16 y1) {
    s16 *dst;

    if ((x1 < x0) || (y1 < y0)) {
        return;
    }
    if ((x0 < 0) || (y0 < 0)) {
        return;
    }

    x1++;
    y1++;
    dst = (s16 *)func_1600160C(0);
    dst += x0 + (y0 * D_160038A8);
    x1 -= x0;
    y1 -= y0;
    while (y1 > 0) {
        {
            s32 count = x1;

            if (x1 > 0) {
                do {
                    *dst++ = D_1600388C;
                    count--;
                } while (count != 0);
            }
        }
        y1--;
        dst += D_160038A8 - x1;
    }
}

// Draw one 8x8 glyph and return the address of the next character cell.
s32 func_160014F0(s32 framebuffer, u8 character) {
    s16 *dst = (s16 *) framebuffer;
    s32 color;
    u32 code;
    u8 *glyph;
    s32 row;
    s32 col;
    u16 bits;

    color = D_1600388C;
    code = character;
    if (character < 0x20) {
        code = 0x20;
    }
    /* Keep the counters and glyph pointer on one line for IDO scheduling. */
    row = col = 0, glyph = &D_16003CE0[(code - 0x20) << 3];
    for (; row < 8; dst += D_160038A8 - 8, glyph++, row++) {
        col = 0;
        bits = *glyph;
        do {
            *dst++ = (u16)((bits & 0x80) ? (color & 0xFFFF) : 1);
            bits <<= 1;
            col++;
        } while (col < 8);
    }
    return framebuffer + 0x10;
}

// text position -> framebuffer address
s32 func_1600160C(s32 arg0) {
    s32 pos = arg0 & 0xFFE0;

    if (D_160038A8 != 0x124) {
        pos = (pos >> 2) + pos;
    }
    pos >>= 2;
    pos *= D_160038A8 << 1;
    pos += (arg0 & 0x1F) * 0x10;
    pos += D_160038A8 * 4;
    pos += 0x10;
    return D_8002AAE8[D_16003888] + pos;
}

// clear the framebuffer to 0x0001 pixels (4x-unrolled fill); retail is void
// (the sole caller, func_16000B14, ignores v0) - a returned value costs 4
// extra instructions for the merged exit and breaks the section layout
void func_16001678(void) {
    s32 fb;
    s32 end;
    s32 width;

    fb = D_8002AAE8[D_16003888];
    if (D_160038A8 == 0x124) {
        width = 0xD7;
    } else {
        width = 0x108;
    }
    end = fb + ((D_160038A8 >> 1) * width * 4);
    if ((u32) fb < (u32) end) {
        do {
            fb += 0x10;
            *(u32 *)(fb - 0x10) = 0x10001;
            *(u32 *)(fb - 0xC) = 0x10001;
            *(u32 *)(fb - 0x8) = 0x10001;
            *(u32 *)(fb - 0x4) = 0x10001;
        } while ((u32) fb < (u32) end);
    }
}

s32 func_160016F4(s32 arg0) {
    return arg0;
}
