# 2846 - Framebuffer outline natural C match

Accepted 2026-12-03.

`func_15040FCC` in `conker/src/game_6E240.c` replaces its zero-return
placeholder with the complete framebuffer outline. VA `15040FCC..1504129C`,
prepared `6E47C..6E74C`: **180 words /720 bytes**, frame16. All180 words and
named bindings emit naturally from the original O2/g3/mips2/o32 profile.
**Zero guards, inserted words or omissions.** This is one source proposal;
the Makefile, all shared headers, guard CSV and retail layout stay fixed.

Production: **4,821 /5,525 (87.26%) total**, **4,148 /4,852 (85.49%) Game**;
Init492/492, Debugger181/181, zero drift,704 different. Required4,973:
**152 more** to the active90% goal.

The routine captures both framebuffer pointers and the scratch pointer once
at entry. It draws eight top pixels at row225, then the left/right sides on
rows226..231, clears the6x6 interior in all three buffers, and draws eight
bottom pixels at row232. Border stores writeF800 to both framebuffers and
zero to scratch. The phases touch64 pixels /192 halfword stores. Their order
matters when narrow or zero widths cause rows to overlap.

Each pixel captures one index using the current width before its three
stores. Width changes after a store affect the next pixel; changes to the
selector, framebuffer table or scratch global after entry do not retarget
the captured pointers. Canonical declarations remain s32 width, two s32
framebuffer addresses, s32 scratch address and u8 selector. Explicit u32
index arithmetic preserves32-bit wrapping before a valid pixel index forms.

The C uses readable column_index,row_index,pixel_row,pixel_index names.
Each pixel_index is scoped to its own phase. The named row bias is assigned
inside the pixel bodies so IDO hoists it after induction initialization.
Widening the index lifetime produces115 differences; separate scopes reduce
that to15, and placing the row-bias assignment outside the inner loop still
leaves11. The selected scoped source matches every word without patching.
Alternate integer-return and compiler-profile screens remain private and
uncredited. Original machine V0 is column+8 modulo32; the exact C instruction
stream preserves it without inventing a portable return-value contract for
the recovered `void(u32 column)` interface.

There are no prepared direct JAL/J entry references or aligned literal
pointers to any target word. Scanning518,220 original Game words finds no
external branch to the entry or interior. The preceding marker returns
before this entry. Unknown runtime-computed callers are not asserted absent;
no original caller window is invented. The200-state register CFG proves
every180 operation uses defined inputs, S0/S1 are saved before overwrite and
restored from their original slots, and SP returns from frame16 to its
original value. There are no calls or other saved-register writes.

Guest qualification runs368 cases /1,472 executions across original, raw C
and both padded streams. It visits every180 word, compares all192 stores,
retained bytes, full registers and access traces, and checks exactly64 width
loads plus one selector read and entry-only pointer capture. All54 legal
buffer/selector combinations pass, including coincident buffers and width0/1
row overlap. Sixteen guest-only cases let stores alter the globals; those
qualify machine reload/capture order rather than portable C type-punning.
Sixteen additional legal cases use columns nearUINT32_MAX to exercise the
wrapped machine result and valid wrapped pixel indices. There are240
access-cut prefix executions and four effective word controls.

SDK32 tests run352 legal cases /1,056 executions at O0/O2/O3, with strict
aliasing and trapping UBSan. The independent fixture runs at O2 in a separate
translation unit. It checks all480,000 retained pixel halfwords per case,
guards and globals, using expected sparse writes from the independent guest
reference. All ten wrong-source controls execute and exit20. Five additional
ABI controls reject undefined inputs or broken saved-register/stack lifetime.

The complete owner has four functions. Both old/new actual three-stage Make
recipes (IDO,padder,assembler) pass; the old padded object reproduces the
frozen production object. All three neighbors, including N196's recovered
marker, and pools stay fixed. Both complete padding APIs equal each other
and independent original-target substitution. The generated inventory is
explicitly ROM/layout-derived, not described as recovered original assembly.

Four independent global placements with lows7FFC,8000,FFFC,10000 exercise20
actual GNU links. All180 original/raw/padded words agree, and56 executions
of the actual linked original/raw streams cover captured aliases, global
overlaps and unsigned wrap. Both isolated tools roots replay the sealed
source/ABI, owner, guest/native, rebases and every-byte image checks with
closed selected-root dependencies.

Independent substitution and selected C predict the identical complete ELF:
`cbac17e8cd760cdcf19a170d7360dfb48e63fe78cc02e71fd83d49c2a5a10954`.
All501 differing bytes are explained:499 target code bytes and two
symbol-extent bytes (12->720), with zero symbol reordering or exclusions.
All720 protected data owners /189,088 bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
The production build uses one original compiler command and must equal this
prediction exactly. Unchanged broad header/debugger evidence is reused by
fingerprint; no shared-header rebuild is claimed.

The baseline has6,151 inputs /5,849 copies plus its immutable graph archive;
37 independent qualified artifacts retain replay provenance. Tools are
committed before the consumer, followed by committed-bank two-root replay
and six effective drift controls. Scoped graph reconciliation retains prior
IDs and updates current source/task AST metadata. Held candidates, dirty real
sibling tools, saves, private inputs and frozen host Release are preserved.
No push or host edit/build/launch is part of this change.

Next audit `func_15071FDC` (game_981E0,114 words,frame0x40,one outgoing call)
after fresh graph and full original/input/caller qualification. No credit yet.
