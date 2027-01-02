
#include <ultra64.h>
#include "string.h"
#include "stdarg.h"

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
s32 func_10002718();
/* End generated placeholder declarations. */

extern u8 D_8002AAF0[];
extern u8 D_8002AB14[];
extern u8 D_8002BF80[];
extern u8 D_8002BF84[];
extern s32 D_8002BF8C[];

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 *text;
    s32 prefixLength;
    s32 leadingZeroes;
    s32 textLength;
    s32 middleZeroes;
    s32 suffixLength;
    s32 trailingZeroes;
    s32 precision;
    s32 width;
    s32 emitted;
    s32 flags;
    u8 length;
    u8 pad35[3];
} PrintConversion;

void _Litob(PrintConversion *arg0, s32 arg1);

s32 func_10002070(s32 state, u8 *bytes, s32 count) {
    return 1;
}
s32 func_100020D0(s32 (*arg0)(s32, u8 *, s32), s32 arg1, u8 *arg2,
                   s32 *arg3);

void func_10002088(u8 *format, ...) {
    va_list args;

    va_start(args, format);
    D_80035500 = 0;
    func_100020D0(func_10002070, 0, format, (s32 *)args);
    va_end(args);
}

/* The US formatter consumes 32-bit words at four-byte boundaries. */
#define READ_FORMAT_WORD(p) ((p) = (s32 *)(((u32)(p) + 3) & ~3U) + 1)[-1]
#define READ_DECIMAL(i, a)                                  \
    for (i = 0; *a >= '0' && *a <= '9'; a++)                \
        if (i < 999)                                        \
            i = *a + i * 10 - '0';
#define EMIT_CHUNK(dst, fmt, _size)                         \
    if (_size > 0) {                                        \
        dst = emit(dst, (u8 *) (fmt), _size);               \
        if (dst != 0)                                       \
            st.emitted += _size;                            \
        else                                                \
            return st.emitted;                              \
    }
#define EMIT_PADDING(i, m, c, src, extracond)               \
    if (extracond && m > 0)                                 \
        for (i = m; i > 0; i -= c) {                        \
            if ((u32) i > 32)                               \
                c = 32;                                     \
            else                                            \
                c = i;                                      \
            EMIT_CHUNK(dst, src, c);                        \
        }

/* Keep separate chunk counters for left, numeric and right padding.
 * Stop immediately on writer failure and return the accepted byte count. */
s32 func_100020D0(s32 (*emit)(s32, u8 *, s32), s32 dst, u8 *fmt, s32 *args) {
    PrintConversion st;
    u8 *cursor;
    u8 *flag;
    s32 leftChunk;
    u8 buf[0x20];
    s32 leftRemaining;
    s32 prefixChunk, prefixRemaining;
    s32 middleChunk, middleRemaining;
    s32 suffixChunk, suffixRemaining;
    s32 rightChunk, rightRemaining;
    u32 n;

    st.emitted = 0;
    while (1) {
        /* The retail emitter receives the final NUL as part of the last run. */
        u8 c = *fmt;
        cursor = fmt + 1;
        if ((s32) c > 0) {
            while (1) {
                if (c == '%') {
                    cursor -= 1;
                    break;
                }
                c = *cursor;
                cursor += 1;
                if ((s32) c <= 0) {
                    break;
                }
            }
        }
        if (cursor - fmt > 0) {
            n = cursor - fmt;
            dst = emit(dst, fmt, n);
            if (dst != 0)
                st.emitted += n;
            else
                return st.emitted;
        }
        if (c == 0) {
            return st.emitted;
        }
        cursor += 1;
        st.flags = 0;
        for (; (flag = (u8 *) strchr((char *) D_8002BF84, *cursor)) != NULL; cursor++) {
            st.flags |= D_8002BF8C[flag - D_8002BF84];
        }
        if (*cursor == '*') {
            st.width = READ_FORMAT_WORD(args);
            if (st.width < 0) {
                st.width = -st.width;
                st.flags |= 4;
            }
            cursor++;
        } else {
            READ_DECIMAL(st.width, cursor);
        }
        if (*cursor != '.') {
            st.precision = -1;
        } else {
            cursor++;
            if (*cursor == '*') {
                st.precision = READ_FORMAT_WORD(args);
                cursor++;
            } else {
                READ_DECIMAL(st.precision, cursor);
            }
        }
        if (strchr((char *) D_8002BF80, *cursor) != NULL) {
            st.length = *cursor++;
        } else {
            st.length = 0;
        }
        if (st.length == 'l' && *cursor == 'l') {
            st.length = 'L';
            cursor += 1;
        }
        func_10002718(&st, &args, *cursor, buf);
        st.width -= st.prefixLength + st.leadingZeroes + st.textLength + st.middleZeroes + st.suffixLength + st.trailingZeroes;
        EMIT_PADDING(leftRemaining, st.width, leftChunk, D_8002AAF0, !(st.flags & 4));
        EMIT_CHUNK(dst, buf, st.prefixLength);
        EMIT_PADDING(prefixRemaining, st.leadingZeroes, prefixChunk, D_8002AB14, 1);
        EMIT_CHUNK(dst, st.text, st.textLength);
        EMIT_PADDING(middleRemaining, st.middleZeroes, middleChunk, D_8002AB14, 1);
        EMIT_CHUNK(dst, &st.text[st.textLength], st.suffixLength);
        EMIT_PADDING(suffixRemaining, st.trailingZeroes, suffixChunk, D_8002AB14, 1);
        if (st.flags & 4) {
            EMIT_PADDING(rightRemaining, st.width, rightChunk, D_8002AAF0, 1);
        }
        fmt = cursor + 1;
    }
}
#undef READ_DECIMAL
#undef EMIT_PADDING
#undef EMIT_CHUNK
#undef READ_FORMAT_WORD

s32 func_10002718(arg0, arg1, arg2, arg3)
PrintConversion *arg0;
s32 **arg1;
u8 arg2;
u8 *arg3;
{
    s32 *cursor;
    s64 value;
    void *pointer;

    arg0->prefixLength = 0;
    arg0->leadingZeroes = 0;
    arg0->textLength = 0;
    arg0->middleZeroes = 0;
    arg0->suffixLength = 0;
    arg0->trailingZeroes = 0;

    switch (arg2) {
        case 'c':
            cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
            *arg1 = cursor + 1;
            arg3[arg0->prefixLength++] = *cursor;
            break;

        case 'd':
        case 'i':
            if (arg0->length == 'L') {
                cursor = (s32 *)(((u32)*arg1 + 7) & ~7);
                value = *(s64 *)cursor;
                *arg1 = cursor + 2;
            } else {
                cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
                value = *cursor;
                *arg1 = cursor + 1;
            }
            if (arg0->length == 'h') {
                value = (s16)value;
            }
            *(s64 *)&arg0->unk0 = value;
            if (value < 0) {
                arg3[arg0->prefixLength++] = '-';
            } else if ((arg0->flags & 2) != 0) {
                arg3[arg0->prefixLength++] = '+';
            } else if ((arg0->flags & 1) != 0) {
                arg3[arg0->prefixLength++] = ' ';
            }
            arg0->text = arg3 + arg0->prefixLength;
            _Litob(arg0, arg2);
            break;

        case 'x':
        case 'X':
        case 'u':
        case 'o':
            if (arg0->length == 'L') {
                cursor = (s32 *)(((u32)*arg1 + 7) & ~7);
                value = *(s64 *)cursor;
                *arg1 = cursor + 2;
            } else {
                cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
                value = *cursor;
                *arg1 = cursor + 1;
            }
            if (arg0->length == 'h') {
                value = (u16)value;
            } else if (arg0->length == 0) {
                value = (u32)value;
            }
            *(s64 *)&arg0->unk0 = value;
            if ((arg0->flags & 8) != 0) {
                arg3[arg0->prefixLength++] = '0';
                if ((arg2 == 'x') || (arg2 == 'X')) {
                    arg3[arg0->prefixLength++] = arg2;
                }
            }
            arg0->text = arg3 + arg0->prefixLength;
            _Litob(arg0, arg2);
            break;

        case 'e':
        case 'f':
        case 'g':
        case 'E':
        case 'G':
            cursor = (s32 *)(((u32)*arg1 + 7) & ~7);
            *(f64 *)&arg0->unk0 = *(f64 *)cursor;
            *arg1 = cursor + 2;
            if ((*(u16 *)&arg0->unk0 & 0x8000) != 0) {
                arg3[arg0->prefixLength++] = '-';
            } else if ((arg0->flags & 2) != 0) {
                arg3[arg0->prefixLength++] = '+';
            } else if ((arg0->flags & 1) != 0) {
                arg3[arg0->prefixLength++] = ' ';
            }
            arg0->text = arg3 + arg0->prefixLength;
            func_10001550((struct246 *)arg0, arg2);
            break;

        case 'n':
            cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
            pointer = (void *)*cursor;
            *arg1 = cursor + 1;
            if (arg0->length == 'h') {
                *(u16 *)pointer = arg0->emitted;
            } else if (arg0->length == 'L') {
                *(u64 *)pointer = (u32)arg0->emitted;
            } else {
                *(u32 *)pointer = arg0->emitted;
            }
            break;

        case 'p':
            cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
            value = *cursor;
            *arg1 = cursor + 1;
            *(s64 *)&arg0->unk0 = value;
            arg0->text = arg3 + arg0->prefixLength;
            _Litob(arg0, 'x');
            break;

        case 's':
            cursor = (s32 *)(((u32)*arg1 + 3) & ~3);
            arg0->text = (u8 *)*cursor;
            *arg1 = cursor + 1;
            arg0->textLength = strlen((char *)arg0->text);
            if ((arg0->precision >= 0) && (arg0->precision < arg0->textLength)) {
                arg0->textLength = arg0->precision;
            }
            break;

        case '%':
            arg3[arg0->prefixLength++] = '%';
            break;

        default:
            arg3[arg0->prefixLength++] = arg2;
            break;
    }
}
