#include <ultra64.h>
/* This owner reads the retail record-base pointer, not the legacy array type. */
#define D_800D3098 D_800D3098_legacy_array
#include "variables.h"
#undef D_800D3098
extern struct178 *D_800D3098;

s32 func_15080738(s32);
extern u8 D_800BE580[];
extern u8 D_800D1941;
extern u8 *D_800D199C;

/* Non-matching placeholders for the text-only asm slice asm/AD9B0.s. */

/* Select an actor-state command while honoring protected status bytes.
 * The trigger caller supplies field18, but the selector never reads it. */
void func_15080500(struct127 *actor, struct178 *record, s32 secondary, s32 command, s32 unusedField18) {
    if ((actor != NULL) && (actor->interaction_state != 0) && (actor->unk127 != 0xFF)) {
        if ((command == 0x2B) || (command == 0x2C)) {
            D_800D1940 = command;
            D_800D199C = (u8 *)record;
            command = 0x2A;
        } else if (func_15080738(command)) {
            D_800D1940 = command;
            if (!(D_800D2E60[command >> 3] & (1 << (command & 7)))) {
                command = 0x1A;
            }
        }
        if (secondary == 0) {
            if (!(((u8 *)actor->unk31C)[0x74] & 0x80)) {
                ((u8 *)actor->unk31C)[0x74] = command;
            }
        } else {
            if (!(((u8 *)actor->unk31C)[0x75] & 0x80)) {
                ((u8 *)actor->unk31C)[0x75] = command;
                ((u8 *)actor->unk31C)[0x7A] = record - D_800D3098;
            }
        }
    }
}

/* D_800CC5EC names the state pointer at offset 0x31C in the first actor. */
typedef struct {
    u8 *state;
    u8 padding[0x328];
} ActorStateSlot15080620;

extern ActorStateSlot15080620 D_800CC5EC[];

/* Mark nonzero commands as pending in the selected player channel. */
void func_15080620(s32 index, s32 secondary, s32 command, s32 unused) {
    if (command) {
        command |= 0x80;
    }
    if (secondary == 0) {
        D_800CC5EC[index].state[0x74] = command;
    } else {
        D_800CC5EC[index].state[0x75] = command;
    }
}

void func_150806A8(s32 index) {
    struct127 *object = &D_800CC2D0[index];
    u8 *state = (u8 *) object->unk31C;
    u8 first_value = state[0x74];
    u8 second_value;

    if ((first_value != 0) && !(first_value & 0x80)) {
        state[0x74] = 0;
        state = (u8 *) object->unk31C;
    }

    second_value = state[0x75];
    if ((second_value != 0) && !(second_value & 0x80)) {
        state[0x75] = 0;
    }
}

void func_15080718(register s32 arg0, s32 *arg1, s32 *arg2) {
    *arg2 = 1 << (arg0 & 7);
    *arg1 = arg0 >> 3;
}

s32 func_15080738(arg0)
s32 arg0;
{
    s32 spA;
    s32 spB;

    func_15080718(arg0, &spA, &spB);
    if (D_800BE580[spA] & spB) {
        return 1;
    }
    return 0;
}

void func_15080784(void) {
    u16 *sequence = (u16 *)D_800D1998;

    if ((sequence != NULL) && (D_800D1994 != D_800D1995)) {
        s32 value = sequence[D_800D1994];

        if (value != 0) {
            func_1001263C(value, 0x7FFF, 0x40);
        }
        D_800D1994++;
    }
}

void func_150807F4(u8 arg0, u8 arg1, s32 arg2) {
    if (arg2 == 0x20) {
        func_15080784();
    }
}

extern u8 D_800D2E40;
void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
s32 allocate_memory(s32, s32, s32, s32);
u32 strlen(const char *);
u8 *func_1516A7B0(u32, s32, s32, u32, void *, s32);

typedef struct {
    char *text;
    u32 reserved;
    u16 *sequence;
    u32 bytes;
} CommandText15080828;
typedef struct {
    u32 flags;
    char *text;
    u8 count, pad[15];
    f32 *x, *y, *z;
    s16 start, duration;
    u8 red, green, blue, alpha;
} TextRequest15080828;

/* Build the command text and its parallel 16-bit event sequence.
 * Normal requests can prepend entry 67 until its seen bit is set. */
void func_15080828(s32 special) {
    s32 pad;
    s32 prefix;
    s32 introLength;
    s32 textLength;
    char *text;
    s32 total;
    s32 introCount;
    TextRequest15080828 *request;

    if (!special) {
        if (!(D_800D2E68 & 0x10)) prefix = 1;
        else prefix = 0;
    } else prefix = 0;
    D_800D1944 = (s32)func_1502B6BC(NULL, 0, NULL, 3, 26, D_800BEAAB, D_800D1940);
    if (!D_800D1944) return;
    D_800D1994 = 0;
    D_800D1998 = (s32)((CommandText15080828 *)D_800D1944)->sequence;
    D_800D1995 = ((CommandText15080828 *)D_800D1944)->bytes >> 1;
    if (prefix) {
        D_800D1948 = (s32)func_1502B6BC(NULL, 0, NULL, 3, 26, D_800BEAAB, 67);
        /* Retail rechecks the primary resource and assumes the prefix exists. */
        if (!D_800D1944) return;
        introLength = strlen(((CommandText15080828 *)D_800D1948)->text) + 1;
        textLength = strlen(((CommandText15080828 *)D_800D1944)->text) + 1;
        D_800D194C = allocate_memory(introLength + textLength + 1, 1, 0, 0);
        bcopy(((CommandText15080828 *)D_800D1948)->text, (void *)D_800D194C, introLength);
        /* Replace the first terminator with the inline separator. */
        ((u8 *)D_800D194C)[introLength - 1] = 0xBD;
        bcopy(((CommandText15080828 *)D_800D1944)->text, (u8 *)D_800D194C + introLength, textLength);
        introCount = ((CommandText15080828 *)D_800D1948)->bytes >> 1;
        total = D_800D1995 + introCount;
        D_800D1998 = allocate_memory(total * 2, 1, 0, 0);
        bcopy(((CommandText15080828 *)D_800D1948)->sequence, (void *)D_800D1998, introCount * 2);
        bcopy(((CommandText15080828 *)D_800D1944)->sequence, introCount + (u16 *)D_800D1998, D_800D1995 * 2);
        D_800D1995 = total;
    } else D_800D1948 = 0;
    D_800D1941 = 1;
    text = prefix ? (char *)D_800D194C : ((CommandText15080828 *)D_800D1944)->text;
    request = (TextRequest15080828 *)(u32)D_800D1958;
    request->flags = 0x38013;
    if (prefix || special || !(D_800D2E60[D_800D1940 >> 3] & (1 << (D_800D1940 & 7)))) {
        if (!D_800D2E40) request->flags |= 0x60;
    }
    if (special || D_800D1940 == 66) request->flags |= 0x80;
    D_800D1988 = 78.0f;
    D_800D198C = 48.0f;
    D_800D1990 = 9.0f;
    request->text = text;
    request->duration = 100;
    request->count = 1;
    request->start = 0;
    request->alpha = 0;
    request->x = &D_800D1988;
    request->y = &D_800D198C;
    request->z = &D_800D1990;
    request->red = 255; request->green = 255; request->blue = 255;
    D_800D1950 = (s32)func_1516A7B0(0, 0, 0, (u32)func_150807F4, request, 0);
    ((u8 *)D_800D1950)[0x14] = 0;
}

void func_15080BE8(void) {
    s32 introAddress;
    D_800D1941 = 0;
    func_1516D2E0(D_800D1950);
    func_10004074((void *)D_800D1944);

    if (D_800D1948 != 0) {
        introAddress = D_800D1948;
        func_10004074((void *)introAddress);
        func_10004074((void *)D_800D194C);
        func_10004074((void *)D_800D1998);
        D_800D1948 = 0;
    }

    func_151F2D6C(0, 0x5622);
}

void func_15080C64(void) {
    if (D_800D1941 == 0) {
        return;
    }

    if (((u8 *)D_800D1950)[0x15] != 0) {
        return;
    }

    func_15080BE8();
    if ((D_800BE9F0 != 0x29) && (D_800BE9F0 != 0x2E)) {
        D_800D2E60[8] |= 0x10;
    }

    if (D_800D199C != NULL) {
        D_800D199C[0x14] = 1;
        D_800D199C = NULL;
    }
}

s32 func_15080CF4(void) {
    if (D_800D1941 == 0) {
        return 1;
    }
    return 0;
}
