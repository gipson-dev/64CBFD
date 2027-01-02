
#include <ultra64.h>
#include "string.h"
#include "stdarg.h"

#include "functions.h"
#include "variables.h"

extern u8 D_8002AAF0[];
extern u8 D_8002AB14[];
extern u8 D_8002BF80[];
extern u8 D_8002BF84[];
extern s32 D_8002BF8C[];

typedef struct {
    union {
        s64 value;
        f64 fvalue;
        u16 halves[4];
    } num;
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

void func_10002718(PrintConversion *, s32 **, u8, u8 *);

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

/* Decode one conversion. The length modifier determines the argument
 * alignment. Pass the low format byte through _Litob's 32-bit code ABI. */
void func_10002718(PrintConversion *st, s32 **args, u8 code, u8 *buffer) {
    st->prefixLength = st->leadingZeroes = st->textLength = st->middleZeroes = st->suffixLength = st->trailingZeroes = 0;

    switch (code) {
        case 'c':
            buffer[st->prefixLength++] = va_arg(*(va_list *)args, s32);
            break;
        case 'd':
        case 'i':
            if (st->length == 'l') {
                st->num.value = va_arg(*(va_list *)args, long);
            } else if (st->length == 'L') {
                st->num.value = va_arg(*(va_list *)args, long long);
            } else {
                st->num.value = va_arg(*(va_list *)args, s32);
            }
            if (st->length == 'h') {
                st->num.value = (s16)st->num.value;
            }
            if (st->num.value < 0) {
                buffer[st->prefixLength++] = '-';
            } else if (st->flags & 2) {
                buffer[st->prefixLength++] = '+';
            } else if (st->flags & 1) {
                buffer[st->prefixLength++] = ' ';
            }
            st->text = &buffer[st->prefixLength];
            _Litob(st, (u32)code & 0xFF);
            break;
        case 'x':
        case 'X':
        case 'u':
        case 'o':
            if (st->length == 'l') {
                st->num.value = va_arg(*(va_list *)args, long);
            } else if (st->length == 'L') {
                st->num.value = va_arg(*(va_list *)args, long long);
            } else {
                st->num.value = va_arg(*(va_list *)args, int);
            }
            if (st->length == 'h') {
                st->num.value = (u16)st->num.value;
            } else if (st->length == 0) {
                st->num.value = (u32)st->num.value;
            }
            if (st->flags & 8) {
                buffer[st->prefixLength++] = '0';
                if (code == 'x' || code == 'X') {
                    buffer[st->prefixLength++] = code;
                }
            }
            st->text = &buffer[st->prefixLength];
            _Litob(st, (u32)code & 0xFF);
            break;
        case 'e':
        case 'f':
        case 'g':
        case 'E':
        case 'G':
            st->num.fvalue = st->length == 'L'
                ? va_arg(*(va_list *)args, long double)
                : va_arg(*(va_list *)args, double);
            if (st->num.halves[0] & 0x8000) {
                buffer[st->prefixLength++] = '-';
            } else if (st->flags & 2) {
                buffer[st->prefixLength++] = '+';
            } else if (st->flags & 1) {
                buffer[st->prefixLength++] = ' ';
            }
            st->text = &buffer[st->prefixLength];
            func_10001550((struct246 *)st, code);
            break;
        case 'n':
            if (st->length == 'h') {
                *va_arg(*(va_list *)args, unsigned short *) = st->emitted;
            } else if (st->length == 'l') {
                *va_arg(*(va_list *)args, unsigned long *) = st->emitted;
            } else if (st->length == 'L') {
                *va_arg(*(va_list *)args, unsigned long long *) = (u64)(u32)st->emitted;
            } else {
                *va_arg(*(va_list *)args, unsigned int *) = st->emitted;
            }
            break;
        case 'p':
            st->num.value = (long)va_arg(*(va_list *)args, void *);
            st->text = &buffer[st->prefixLength];
            _Litob(st, 'x');
            break;
        case 's':
            st->text = va_arg(*(va_list *)args, u8 *);
            st->textLength = strlen((char *)st->text);
            if (st->precision >= 0 && st->precision < st->textLength) {
                st->textLength = st->precision;
            }
            break;
        case '%':
            buffer[st->prefixLength++] = '%';
            break;
        default:
            buffer[st->prefixLength++] = code;
            break;
    }
}
