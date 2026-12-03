# 2853 - Object angle modes reconstructed and matched directly from C

Accepted 2026-12-03. `func_1511DBC4` in `game/generated_142560.c` occupies
VA 0x1511DBC4..0x1511DD98, prepared offsets 0x14B074..0x14B248. The complete
117-word body and 40-byte frame emit directly from ordinary semantic C,
including all relocations. There are **zero guards, insertions, or omissions**.
The existing O2/g3/mips2/o32 profile, shared headers, Makefile, layout, guard
ledger, and conversion rows stay fixed.

Baseline consumer: `86bcec7a8041dc78909577bc7a561e388ca4479f`.
Baseline tools: `0e1c27c0ee2d6f6414ad4b8c8dbb0d923ae88dd4`.
Selected source SHA-256:
`a9c50b398c5cf82d02086fd6b81242e7560ff4a8d36ba4395d2217e0fb2356a1`.

## Recovered interface and behavior

The zero-argument, zero-return placeholder becomes
`void func_1511DBC4(u8 *object)` with a role comment. It keeps the original
address name and changes only this definition and its local declarations.
All 83 neighboring functions, bindings, and normalized pools remain fixed.

The routine retains the state pointer from object + 0x7C. When it is null,
`allocate_memory(16, 1, 0, 0)` supplies a four-float state, which is stored
back and initialized to three positive zeros and `D_800A3210`. The original
does not check for allocation failure; the exact null-write fault prefix
is preserved. The low two flag bits at object + 0x73 choose four modes:

- Mode 0 clears the angle float at object + 8.
- Mode 3 starts at 90, adds `cosf(state[0] * D_800A3214) * 0.5f`, and advances
  the retained phase by `3.0f * (f32)D_800BE9E4`. Post-helper reloads stay intact.
- Mode 2 resets its two accumulated floats when angle equals zero, advances
  both accumulators and angle, and clamps to 90 while selecting mode 3.
- Mode 1 subtracts the converted signed tick value when that value is less
  than angle; otherwise it clears angle and selects mode 0.

The routine reloads the flag byte, clears its low bits with one byte store,
then ORs in the mode with a second byte store. The compiler emits both
ordered writes. Declaring the mode before the two pointer locals and assigning
the retained pointer in each allocation branch recovers the retail frame and
branch structure. No asm, volatile, filler, or compiler-profile change is used.

The actor matrix consumer `func_1511490C` forwards the first three floats to
`func_151148A8`, which supplies +0x08 as the third rotation argument to
`func_150A8050`. `D_800A3214` is the degree-to-radian factor 0.01745329238.
These establish an orientation-angle role. Historical private paths and test
fixture names retain the earlier height mnemonic; the source comment and
published explanation use angle. This comment-only correction preserves
the complete C token stream and emitted owner/image bytes.

The allocator declaration also agrees with its existing Init C definition:
`s32 allocate_memory(s32, s32, s32, s32)`. The Game body explicitly casts
that 32-bit address to `f32 *`. A fresh complete-owner compile preserves all
84 bodies, bindings, and pools while aligning the C types across the two
translation units. The final native32/LTO fixtures use this same scalar return.

## Focused qualification

Nine scalar, pointer, object-view, and state-size pins pass real SDK IDO and
native32 compilation. Two deliberately wrong state-pointer offsets fail.
The callback table's only aligned prepared entry literal is entry 39 in
`D_80088C90`, at 0x80088E64. The original registration path copies its first
word to object + 0x38. This registration evidence is a static trace.

The complete original 127-word, 64-byte-frame `func_15113E54` executes on
both indirect call paths and the inactive flag/dead-record gates: 1,024 cases,
4,096 executions, and 2,048 target entries across four literal streams. Each
call passes A0 = object. Another 128 controls vary the target's return register
without changing the caller's result, supporting the recovered void interface.
The unfinished native C dispatcher is not executed in this fixture.

Guest execution covers 4,096 cases and 16,384 executions of original, raw,
and both padded streams. It checks disjoint state, aliases into object + 8
and +0x70, and a state alias of the signed tick global. All public memory,
saved state, helper observations, ordered FP results, and masked-SSE status
agree in four rounding modes with helper memory/FP-environment mutations.
Eight semantic instruction corruptions fail the independent model. All four
streams also agree at 58 memory-access fault prefixes and four null-allocation
fault cases. Execution visits all 116 reachable words. Delay-aware conservative
control-flow analysis identifies 0x1511DD6C as the sole unreachable word;
literal equality preserves that word too, covering all 117 words.

Native32 runs 1,024 cases at each of O0/O2/O3 (3,072 executions) with strict
aliasing, rounding support, and trapping UBSan. A further 1,024 separate-TU
LTO cases pass; a wrong-arity interface is rejected. Seven semantic C
corruptions fail through checked comparisons. Native fixtures use disjoint,
properly typed object/state views; adversarial aliases are guest-only.
Native cosine-provider returns quiet NaNs for the native32 x87 return ABI.
Guest tests retain arbitrary return bits. Allocation and cosine bodies are
bounded services in these execution fixtures; their actual implementations
are unchanged. Masked SSE results/status do not claim R4300 hardware trap,
cause-register, NaN-payload, or denormal acceptance. Literal raw/retail
instruction equality is established independently of that FP model.

Both complete padders equal an independent before-C/original-ASM substitution.
The generic comparison restores only 42 original jump exports, splitting zero
gaps where necessary to export names at their existing offsets. It changes
no words. Actual five-stage Make recipes reproduce both complete owners and
all 84 raw function bodies/bindings/pools. Every one of 117 word corruptions
and ten binding corruptions remains visible through both padders (234 and
20 observations). Twenty GNU links and 60 rebased guest executions check
original bindings and low-half carry placements 0, 0x7FF8, 0x8000, and 0xFFF8.

## Production evidence and continuation

The independent ASM, private candidate, predicted, and production ELF are
byte-identical with SHA-256
`b49e3f4a6cbc0cbb90e57fbd81609ca6df2e496058f808ee3308651d9842af0e`.
All 338 changed bytes are accounted for: 336 target-code bytes and two extent
bytes (12 -> 468). There are zero exclusions and zero symbol-order permutations.
All 5,948 other named functions and 189,088 protected Game bytes across 720
owners keep their bytes and addresses. The final production build invokes one compiler,
changes one padded object, and audits all 712 pinned objects and other inputs.
The CSV guard ledger is completely unchanged. An earlier identical production
build predates the comment-only role correction; the original, comment-only, and ABI-declaration builds are retained, for three
production compiler invocations in the adoption history.

Shared tools-check and fresh primary/isolated sibling target replays pass.
The real dirty sibling tools checkout is preserved. The retained-ID Graphify
update, tools-first local commits, immutable committed bank, committed replays,
and six drift controls are recorded in the private evidence bank. No push.
The corresponding host source tree is unavailable in the current sibling;
no host edits, builds, launches, 64-bit layout, or gameplay acceptance are claimed.
Release remains frozen. No Claude call was needed for this direct match.

Actual recount: **4,828 / 5,525 (87.38%) total**, Game **4,155 / 4,852 (85.63%)**,
Init 492 / 492, Debugger 181 / 181, zero drift, and 697 different. **145 more**
accepted matches are needed for 4,973 / 5,525 and 90%. README receives only
its two aggregate rows. Preserve historical banks and all parked, shared,
and handwritten exclusions; the wider goal remains active.

Evidence: `conker/build/game-object-height-modes-1511dbc4-n204-private/`.
