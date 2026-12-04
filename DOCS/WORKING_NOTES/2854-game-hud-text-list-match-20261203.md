# 2854 - Fading HUD text list reconstructed and matched

Accepted 2026-12-03. `func_151EB96C` in `game/generated_215960.c` occupies
VA 0x151EB96C..0x151EBB50, prepared offsets 0x218E1C..0x219000. Its complete
121-word body, 72-byte frame, and all bindings match with **34 checked
scratch-register replacement rows**, zero insertions, and zero omissions.
The existing O2/g3/mips2/o32 profile, shared headers, Makefile, layout,
all 26 neighboring bodies/bindings, and normalized pools are preserved.

Baseline consumer: `9308cc74b6e71bd06b3e3e957ac137f00091f642`.
Baseline tools: `f84cfb9f15d445db08dc286594c930f5fd79ac03`.
Selected source SHA-256:
`aa80a40d0cdcc088459f6522e54b91c666317537dba7f788e47d1e588f8a4eb9`.

## Recovered interface and behavior

The zero-argument, zero-return placeholder becomes
`Gfx *func_151EB96C(Gfx *commands)`. The original callback table
`D_8008FFF4[8]` supplies the only aligned prepared entry literal, at
0x80090014 (prepared 0x234AD4). The original `func_151E84B0` passes the
producer's graphics cursor to this callback and uses its returned cursor.

A negative signed halfword at `D_800E0A80` suppresses the list. Otherwise
the signed timer `D_800E0A90` selects a rising or falling opacity, with
retail signed-halfword narrowing before the cap and low-byte conversion.
Unsigned arithmetic preserves the original wrap for every timer word.
The rising branch deliberately has no lower clamp. The table scan increments
a signed 16-bit cursor until the pointed-to string begins with `'*'`.

Fourteen or more rows select spacing 11; shorter lists select 17. The first
color is red. The routine reloads the index and table after that helper,
centers the list using `(208 - rows * spacing) >> 1`, and submits each row
at X = 148. It changes subsequent text to white, inserts an additional
12-pixel gap after the first row, and reloads the table after helpers.
Cursor increments retain signed-halfword wrap. Explicit unsigned additions
also retain Y wrap if helper mutations extend the list.

The owner's previously implicit text/color declarations now agree with their
existing definitions: `void (u8,u8,u8,u8)` and
`void (s32,s32,u8,s32,...)`. Four neighboring format-address arguments gain
explicit `s32` casts in three definitions. These type corrections introduce
no diagnostics and change none of the 26 neighboring instruction bodies,
bindings, pools, or linked bytes. The existing header's CRLF diagnostic
stream remains pinned rather than rewriting shared input.

## Allocation, ABI, and execution qualification

The raw C has the complete 121-word shape and 72-byte frame; 34 words differ
only in scratch-register operands. A finite dataflow relation checks every
architectural use, definition, memory address/value, branch/delay edge, ABI
argument, saved state, and return. Joins intersect proved equalities. RAM
stays pointwise equal. An independent allocation passes the relation; changed
operations fail. Guards preserve all opcodes, immediates, shifts, bindings,
frame offsets, branches, and instruction order. Only T1..T7/T8/T9 fields
change; the existing ledger is an unchanged byte prefix.

The real SDK and native32 compilers pass eight width/sign/layout pins and
typed callback/helper checks; two wrong graphics-command sizes fail.
Guest tests run 3,364 cases and 13,456 executions across original, raw C,
and both padded streams. Every target word is visited. Cases cover negative
gates, empty and threshold lists, signed-halfword cursor wrap,
20 full-word timer boundaries, mutable helper globals, and incoming-home
mutations. Eight semantic corruptions fail checked comparisons.

The original 22-word color helper and 42-word text helper execute in the
connected guest cases. The latter unconditionally copies sixteen additional
o32 words, even when this caller supplies no explicit variadic payload.
All 18,240 observed copies agree exactly, including the retained target
frame contents. Another 191 literal padded memory-access fault prefixes
agree across original and both padded streams. Unpassed varargs and private
home mutations are guest ABI evidence, not portable native C behavior.

Native32 executes 1,262 cases at each of O0/O2/O3: 3,786 executions with
strict aliasing and trapping UBSan. Another 1,262 separate-TU LTO cases pass;
the wrong-arity interface is rejected and six semantic C corruptions fail.
Native text services do not read missing varargs. Decoder behavior remains
a bounded service in these fixtures; its 252-word body is preserved but
is not claimed as executed or restored by this change.

The complete original 92-word/frame-32 dispatcher and 47-word producer run
512 cases/2,048 executions, including 1,024 target entries. Null callbacks,
both producer branches, graphics writes, callback arguments, and forwarded
returns agree. A further 128 controls prove that the dispatcher observes
the callback's return word. The later optional HUD text branch is gated off
(38 caller words visited); the producer's rectangle service is bounded.
All 47 producer words execute. Full gameplay and native caller execution
are separate acceptance boundaries.

## Linked production evidence

Both complete padders equal the independent before-C/original-ASM reference.
Actual five-stage Make recipes reproduce the baseline and final complete
owner, including all 27 raw bodies and bindings. All 121 word mutations are
rejected or remain visible through both padders (68 guard rejections and
174 visible mutations). Eleven binding-site mutations remain visible through
both padders. All 34 operation corruptions fail the allocation relation.
Twenty independent GNU links and 60 guest rebase executions qualify original
placements and low-half carries at 0, 0x7FF8, 0x8000, and 0xFFF8.

The independent original-ASM reference, candidate, predicted, and production
ELF are byte-identical with SHA-256
`1107ba3d793934dc61e4aceb14fb41a7c7b15846a028d5a598b73d7549241d8f`.
Every one of 362 changed bytes is accounted for: 360 code bytes and two
symbol-extent bytes (12 -> 484). There are zero exclusions and zero symbol
permutations. All 5,948 other named functions and all 189,088 protected Game
bytes across 720 owners retain their bytes and addresses. Production invokes
one compiler, changes one padded object, and audits all 712 pinned objects
and other inputs. Conversion rows are unchanged.

The explicit-wrap source was qualified after the initial word-identical
source. The original private receipts remain in `initial-word-qualification`.
Fresh Make proves all 27 raw bodies/bindings/pools unchanged; identical padded
objects justify the explicitly recorded initial linked-receipt reuse. Fresh
packaged replays independently rebuild and relink the final source.

Shared tools-check, fresh primary/isolated-sibling pre-install and installed
replays, retained-ID Graphify reconciliation, tools-first local commits, and
the immutable committed bank are recorded in the private evidence directory.
The real dirty sibling tools checkout remains intact. No push. The host
sibling currently has no source checkout, so no host edits, builds, launches,
or gameplay acceptance are claimed. Release remains frozen. No Claude call
was needed.

Actual recount: **4,829 / 5,525 (87.40%) total**, Game **4,156 / 4,852 (85.66%)**,
Init 492 / 492, Debugger 181 / 181, zero drift, 696 different. **144 more**
accepted matches are needed for 4,973 / 5,525 and 90%. Root README receives
only two aggregate-row changes. Preserve all historical banks and parked,
shared, and handwritten exclusions; the wider goal remains active.

Evidence: `conker/build/game-hud-text-list-151eb96c-n205-private/`.
