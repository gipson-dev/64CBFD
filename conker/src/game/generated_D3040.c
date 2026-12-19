#include <ultra64.h>

/* Recovered visibility decoding and retained routines from asm/D3040.s. */

s32 func_150A5B90() {
    return 0;
}

s32 func_150A5C88() {
    return 0;
}

typedef struct {
    f32 x, y, z;
    s16 first, second, third;
    u8 retained[2];
} ClipVertex;

/* ABI-only placeholder for the handwritten provider: matrix and limit are
 * pointer arguments, and the result is the output cursor. Body unrecovered. */
ClipVertex *func_150A5E44(s16 *indices, ClipVertex *out,
                         f32 transform[4][4], ClipVertex *limit) {
    return 0;
}

s32 func_150A5FA4() {
    return 0;
}

s32 func_150A60C4() {
    return 0;
}

/* Handwritten vertex transform/clip helper: T4 is the signed XYZ vertex;
 * F20..F31 hold the matrix, F16/F17 the projection scales, F18/F19 the
 * depth limits. Returns F13/F14/F15 and T3; updates the caller's S2 mask. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A613C.s")

/* Sky tile visibility. A0 is the matrix, A1..A3 carry center XYZ.
 * Stack arguments supply the two margins and far limit. Both exits
 * restore F20/F21 through func_150A6354 and return depth or zero. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A6210.s")

// Shared assembly epilogue entered by func_150A6210 with a non-linking jump.
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A6354.s")

/* Handwritten view test. A2/A3 carry X/Y, followed by Z, horizontal
 * and vertical margins and the far distance on the stack. Rejection
 * falls through to func_150A64B8. Accepted depths round under FCSR,
 * with zero promoted to one to keep the rejection sentinel distinct. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A6360.s")

/* Shared return for the entity scans, including the empty-list path. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A64B8.s")

s32 func_150A6568(s32 x, s32 z, s32 *secondaryCount, s32 selector,
                  s32 xEnd, s32 zEnd, s32 yMin, s32 yMax);

/* Scan one X/Z point with a fixed lower bound and caller-supplied upper bound. */
s32 func_150A64C8(s32 x, s32 z, s32 *secondaryCount, s32 yMax) {
    return func_150A6568(x, z, secondaryCount, 0, x, z, -10000, yMax);
}

s32 func_150A6500(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    return func_150A6568(arg0, arg1, arg2, arg3, arg0, arg1, -10000, 20000);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A6538.s")

/* Original register-save scan and its shared loop/cleanup entry. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A6568.s")
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D3040/func_150A66FC.s")

/* Per-category bitstream position: unsigned byte offset, signed bit count. */
typedef struct {
    u16 byteOffset;
    s16 remainingBits;
} VisibilityBitCursor;
typedef struct VisibilityOutputNode {
    s16 flags;
    u8 unidentified02[2];
    s16 alternateOffset;
    u8 unidentified06[6];
    s16 nextOffset;
    u8 unidentified0E[2];
} VisibilityOutputNode;
extern u8 *D_800BE5D0;
extern VisibilityBitCursor *D_800BE5D4;
extern u8 *D_800BE5D8;
extern s16 D_800DBE30[];
extern VisibilityOutputNode *D_800DBE48;
/* Decode one visibility plane across the signed-relative output-node chain. */
void func_150A6760(s32 plane) {
    u8 *stream;
    VisibilityOutputNode *output;
    u32 clearMask;
    s32 bit, symbol;
    u8 *tree, *cursor;
    u32 current;
    u32 remaining;
    s32 offset, next, alternate;
    VisibilityBitCursor *entry;

    stream = D_800BE5D0;
    if (stream == NULL) return;
    clearMask = ~(1U << (plane & 31));
    output = D_800DBE48;
    bit = 0;
    symbol = 0;
    entry = D_800BE5D4 + D_800DBE30[plane];
    offset = entry->byteOffset;
    /* Preserve the R4300 decrement and shift behavior for every signed count. */
    remaining = entry->remainingBits;
    stream += offset;
    current = *stream;
    tree = D_800BE5D8;
    if (output == NULL) return;

/* Each decoded nonnegative leaf supplies the next eight output bits. */
next_node:
    if (bit != 0) goto emit_bit;
    cursor = tree;
decode_symbol:
    symbol = *(s16 *)cursor;
    if (symbol >= 0) goto emit_bit;
    if (remaining-- == 0) {
        stream++;
        current = *stream;
        remaining = 7;
    }
    offset = *(s16 *)(cursor + 2 + (((current >> (remaining & 31)) & 1) << 1));
    cursor = tree + offset;
    goto decode_symbol;

emit_bit:
    output->flags = (output->flags & clearMask) | ((((u32)symbol >> bit) & 1) << (plane & 31));
    bit = (bit + 1) & 7;
    /* Read both links and prefer the primary signed displacement. */
    next = output->nextOffset;
    alternate = output->alternateOffset;
    if (next == 0) next = alternate;
    if (next != 0) {
        output = (VisibilityOutputNode *)((u8 *)output + next);
        goto next_node;
    }
}

/* The original loop export func_150A67D0 belongs to this complete decoder. */
