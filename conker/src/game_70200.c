#include <ultra64.h>
#include "stdarg.h"

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
s32 func_15043384(s32 arg0);
s32 func_15043A20(u8 *ring, s32 capacity, s32 cursor, u8 *linear, s32 count);
s32 func_15043AC8(u8 *ring, s32 capacity, s32 cursor, u8 *linear, s32 count);
s32 func_15043CA4(struct105 *queue, u8 *output, s32 capacity);
/* End generated placeholder declarations. */

void func_15042D50(void) {
    D_800CBD64 = 0;
    func_15043384(0);
}

void func_15042D78(u8 arg0) {
    D_800CBD74 = arg0;
}

void func_15042ECC(u8 *, s32 *);

/* Copy sixteen o32 variadic payload words and submit the text command. */
void func_15042D94(s32 arg0, s32 arg1, u8 arg2, u8 *arg3, ...) {
    char *va;
    s32 buf[16];
    s32 i;

    D_800CBD74 = arg2;
    D_800CBD70 = arg0;
    D_800CBD72 = arg1;
    va = (char *) &arg3 + sizeof(arg3);
    for (i = 0; i < 16; i++) {
        va = (char *) (((int) va + 3) & ~3) + 4;
        buf[i] = *(s32 *) (va - 4);
    }
    func_15042ECC((u8 *)arg3, buf);
}

void func_15042E3C(s32 arg0, ...) {
    va_list args;
    s32 sp24[16];
    s32 i;

    va_start(args, arg0);
    for (i = 0; i < 16; i++) {
        sp24[i] = va_arg(args, s32);
    }
    va_end(args);
    func_15042ECC((u8 *)arg0, sp24);
}
typedef struct TextLine {
    u32 anchor;
    f32 scale;
    s16 x, y;
    u8 flags, highlight;
    u8 red, green, blue, alpha;
    u8 red2, green2, blue2, alpha2;
    u8 pad16[2];
    struct TextLine *next;
    u8 text[64];
} TextLine;

extern TextLine *D_800CBD68;
extern u8 D_800CBD6C, D_800CBD6D, D_800CBD6E, D_800CBD6F;
extern u8 D_80085CC0[], D_80085CC4[], D_80098B90[], D_80098B94[];
void *allocate_memory(s32, s32, s32, s32);
s32 func_151EFF94(u8 *, u8 *, ...);

/* Build a linked text line for each newline-delimited run of format bytes. */
void func_15042ECC(u8 *format, s32 *args) {
    u8 *specifier;
    s32 done;
    s32 length;
    TextLine *volatile savedLine;
    TextLine *line;
    u8 *out;
    s32 index;

    /* The writable conversion starts immediately after the four bytes of "%s%s". */
    specifier = D_80085CC0 + 4;
    index = 0;
    while (*format) {
        line = allocate_memory(sizeof(TextLine), 1, 0, 1);
        savedLine = line;
        if (line == NULL) {
            return;
        }
        line->next = NULL;
        done = 0;
        if (D_800CBD68 == NULL) {
            D_800CBD64 = (s32)line;
        } else {
            D_800CBD68->next = line;
        }
        out = line->text;
        line->highlight = 0;
        do {
            if (*format == '%') {
                format++;
                D_80085CC4[0] = '%';
                length = 1;
                do {
                    specifier[length] = *format;
                    specifier[length + 1] = 0;
                    switch (specifier[length]) {
                    case 'X':
                    case 'd':
                    case 'x':
                        func_151EFF94(out, specifier, args[index++]);
                        while (*out) {
                            out++;
                        }
                        length = -1;
                        break;
                    case 'F':
                    case 'f': {
                        f32 *value = (f32 *)args[index++];
                        f32 number = *value;
                        /* The two empty strings occupy the argument registers.
                         * The promoted float follows them on the o32 stack. */
                        func_151EFF94(out, D_80085CC0, D_80098B90, D_80098B94,
                                      number);
                        while (*out) {
                            out++;
                        }
                        length = -1;
                        break;
                    }
                    case 's':
                        func_151EFF94(out, specifier, (u8 *)args[index++]);
                        while (*out) {
                            out++;
                        }
                        length = -1;
                        break;
                    case '%':
                        *out++ = *format;
                        *out = 0;
                        length = -1;
                        break;
                    }
                    length++;
                    format++;
                } while (length);
            } else if (*format == '#') {
                savedLine->highlight = args[index++];
                format += 2;
            } else if (*format == '\n') {
                format++;
                done = 1;
            } else if (*format == 0) {
                done = 1;
            } else {
                *out = *format++;
                out++;
                *out = 0;
            }
        } while (!done);
        line = savedLine;
        line->flags = D_800CBD74;
        line->anchor = D_800CBD78;
        if (line->anchor) {
            line->y = D_800CBD7C;
            line->flags |= 1;
            /* Retail repeats the anchored flag store. */
            line->flags = line->flags;
            if (D_8008FD90 >= 2) {
                line->scale = D_800CBD80 * 2.0f;
            } else {
                line->scale = D_800CBD80;
            }
        } else {
            line->x = D_800CBD70;
            line->y = D_800CBD72;
            line->scale = D_800CBD80;
        }
        line->red = D_800CBD60;
        line->green = D_800CBD61;
        line->blue = D_800CBD62;
        line->alpha = D_800CBD63;
        line->red2 = D_800CBD6C;
        line->green2 = D_800CBD6D;
        line->blue2 = D_800CBD6E;
        line->alpha2 = D_800CBD6F;
        D_800CBD68 = line;
        if (line->highlight) {
            line->red = 255;
            line->green = 255;
            line->blue = 255;
        } else {
            D_800CBD72 += 11;
        }
    }
    D_800CBD78 = 0;
}

void func_150432BC(f32 arg0) {
    D_800CBD80 = arg0;
}

void func_150432CC(s32 arg0, s32 arg1) {
    D_800CBD74 = D_800CBD74 | 1;
    D_800CBD74 = D_800CBD74;
    D_800CBD7C = arg1;
    D_800CBD78 = arg0;
}

void func_150432FC(s16 arg0, s16 arg1) {
    D_800CBD70 = arg0;
    D_800CBD72 = arg1;
}

void func_1504332C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    D_800CBD60 = arg0;
    D_800CBD61 = arg1;
    D_800CBD62 = arg2;
    D_800CBD63 = arg3;
}

/* Non-matching C placeholders for asm/nonmatchings/game_70200/func_15043384.s. */
s32 func_15043384(s32 arg0) {
    return 0;
}

void func_15043A00(struct105 *arg0, s32 arg1, s32 arg2) {
    if (arg0 != 0) {
        arg0->unk0 = arg1; // are these structs?
        arg0->unk4 = arg2;
        arg0->unkC = 0;
        arg0->unk8 = 0;
    }
}

/* Copy linear bytes into the ring and return its updated cursor. */
s32 func_15043A20(u8 *ring, s32 capacity, s32 cursor, u8 *linear, s32 count) {
    s32 chunk;

    while (count != 0) {
        chunk = capacity < (s32)((u32)cursor + (u32)count) ? (s32)((u32)capacity - (u32)cursor) : count;
        memcpy(ring + cursor, linear, chunk);
        cursor = (s32)((u32)cursor + (u32)chunk);
        linear += chunk;
        count = (s32)((u32)count - (u32)chunk);
        if (cursor >= capacity) {
            cursor = 0;
        }
    }
    return cursor;
}
/* Copy linear bytes from the ring and return its updated cursor. */
s32 func_15043AC8(u8 *ring, s32 capacity, s32 cursor, u8 *linear, s32 count) {
    s32 chunk;

    while (count != 0) {
        chunk = capacity < (s32)((u32)cursor + (u32)count) ? (s32)((u32)capacity - (u32)cursor) : count;
        memcpy(linear, ring + cursor, chunk);
        cursor = (s32)((u32)cursor + (u32)chunk);
        linear += chunk;
        count = (s32)((u32)count - (u32)chunk);
        if (cursor >= capacity) {
            cursor = 0;
        }
    }
    return cursor;
}

s32 func_15043B70(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 tmp;

    while (arg3 != 0) {
        tmp = arg1 < arg2 + arg3 ? arg1 - arg2 : arg3;
        arg2 += tmp;
        arg3 -= tmp;
        if (arg2 >= arg1) {
            arg2 = 0;
        }
    }

    return arg2;
}
/* Write one aligned length-prefixed message when the ring has room. */
s32 func_15043BB8(struct105 *queue, u8 *input, s32 length) {
    s32 cursor;

    if (length != 0 && input != 0) {
        length += 4;
        length = (length + 3) & ~3;
        cursor = queue->unkC;
        if (cursor < queue->unk8) {
            if (cursor + length >= queue->unk8) {
                return 1;
            }
        } else if (cursor + length - queue->unk4 >= queue->unk8) {
            return 1;
        }
        length -= 4;
        cursor = func_15043A20((u8 *)queue->unk0, queue->unk4, cursor,
                              (u8 *)&length, 4);
        cursor = func_15043A20((u8 *)queue->unk0, queue->unk4, cursor,
                              input, length);
        queue->unkC = cursor;
    }
    return 0;
}

/* Receive one length-prefixed message; fields are ring, size, read and write cursors. */
s32 func_15043CA4(struct105 *queue, u8 *output, s32 capacity) {
    s32 cursor;
    s32 messageLength;

    messageLength = 0;
    if (queue->unk8 == queue->unkC) {
        return 0;
    }
    cursor = func_15043AC8((u8 *)queue->unk0, queue->unk4, queue->unk8,
                         (u8 *)&messageLength, 4);
    if (capacity < messageLength) {
        capacity = (s32)((u32)capacity - 1);
        cursor = func_15043AC8((u8 *)queue->unk0, queue->unk4, cursor,
                             output, capacity);
        output[capacity] = 0;
        cursor = func_15043B70(queue->unk0, queue->unk4, cursor,
                             (s32)((u32)messageLength - (u32)capacity));
    } else if (messageLength != 0) {
        cursor = func_15043AC8((u8 *)queue->unk0, queue->unk4, cursor,
                             output, messageLength);
    }
    queue->unk8 = cursor;
    return messageLength;
}
