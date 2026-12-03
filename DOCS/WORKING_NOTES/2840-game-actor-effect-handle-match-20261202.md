# 2840 - Actor effect-handle manager C match

Accepted 2026-12-02. `func_1502C1A4` in
`conker/src/game/generated_58F80.c` replaces its zero-return placeholder with
the complete per-actor effect-handle manager. Its final 119-word / 476-byte slot
is byte-exact at VA `1502C1A4..1502C380`, prepared `59654..59830`, with frame
`0x48` and no alignment tail. This is a guarded semantic C match: the existing
O2/g3/mips2/o32 profile emits 118 words, and ten derived replacements plus one
independent NOP recover the retail schedule. No instruction is omitted.

Production is **4,815 / 5,525 (87.15%) total**, **4,142 / 4,852 (85.37%) Game**,
with zero address drift and 710 different. Init remains 492/492 and Debugger
181/181 exact. The 90% goal requires 4,973 total: **158 more accepted matches**.

## Recovered behavior

Visit the first 25 actor records, stride `0x32C`, ending at `D_800D121C`.
Initially inactive actors are left alone, including their existing handles.
For each active actor, begin with a clear visibility flag and apply these gates
in the original order:

| Actor offset | Type | Qualifying condition |
| --- | --- | --- |
| `05` | u8 | State is not 3 |
| `04` | u8 | ID is not 255 |
| `123` | u8 | Zero |
| `66` | u8 | Bit `0x10` is clear |
| `160` | u16 | Nonzero, including values with only high bits set |
| `65` | u8 | Zero |
| `88`, `CC` | u8, s16 | Byte88 is zero, or signed CC is at least -150 |

Between the byte65 gate and the final signed-halfword gate, call
`func_150229E4(actor)` only when `D_800C3638` is nonzero and `D_800C3656` is zero,
and require its full-word result to be nonzero. Do not recheck earlier actor
fields after this provider mutates them.

For a qualifying actor, query every view from zero through the signed inclusive
maximum `D_80082FA0`. Reload that maximum after every `func_1506196C` call. A
nonzero full-word result sets a sticky local visibility flag; it does not end
the view loop. The explicit unsigned increment followed by an SDK32 signed cast
preserves retail's modulo-32-bit update without signed-overflow UB.

When visible, retain the current nonzero handle at offset2D4. If it is null,
reload the current ID and submit all five constructor words:
`(0, actor, ID == 0x4D ? 2 : 0, 0, ID == 0x4D ? 1 : 0)`. Store the constructor's
returned pointer after the call, even when the provider has changed that field.
When not visible, load the current handle, dispose it if nonzero, then clear
the field after disposal. Handle/ID snapshots from before callbacks are invalid.

The local `ActorDisplay58F80` view now exposes the observed byte, signed and
unsigned halfword, and pointer fields at their original offsets. Its existing
active/ID/state/flags fields and complete `0x32C` extent are unchanged. SDK32
tests assert every accessed offset and width. Existing opaque fields retain
offset names rather than speculative semantic names. The local predicate value
reuses the activity word and then the ID byte, matching retail's V0 role.

## ABI and source scope

The recovered signature is `void (void)`. The sole original JAL is prepared
`467DC`, VA `1501932C`, in `func_15019130`. Its next JAL calls `func_15113C88`
without consuming V0. No aligned literal pointer to the target appears in the
prepared image; the assembly references are the definition/end label and this
one direct call. The existing caller declaration in `game_45B80.c` changes from
`s32 (void)` to `void (void)`. All 16 raw caller functions, pools and the complete
padded caller object are byte-preserved.

The constructor's canonical recovered signature is
`void * (s32, void *, s32, s32, s32)`; disposal is `void (struct102 *)` and the
eligibility callback is `s32 (struct127 *)`. The existing local view-query
declaration is retained; actual code transports one actor pointer and a full
signed view word. Providers remain opaque in the behavioral tests. This work
does not recover their complete gameplay behavior. No shared header, Makefile,
layout or conversion-row change is needed.

## Scheduling proof and qualification

Four independent ADDIU low halves in words15..18 commute: they write distinct
registers whose LUI halves are already defined, with no intervening memory or
call. The constructor-result SW moves from an unconditional branch delay slot
to immediately before that branch; its new delay slot is a NOP. All branch
targets and relocation positions are mapped explicitly around that insertion.
Every other operation is unchanged. Ten expected-word/relocation guards perform
these derived changes; 108 raw instructions remain after position accounting.
There is no broad retail-word replacement or invented source padding.

- Both complete padding APIs equal independent original-function substitution
  within each API. All 37 neighboring bodies, bindings and pools are preserved.
  Stale expected words fail closed in both APIs. Five structural corruption
  controls reject wrong registers, store addresses, predicates and branch targets.
- Sixteen actual Make stages reproduce both original/proposed owners: five
  stages per generated owner and three per caller. Sixteen real GNU links place
  all five data symbols and four providers independently across carry boundaries;
  all 119 normalized words and 14 relocation sites remain exact.
- 2,840 guest cases / 11,360 executions compare original, raw and both padded
  streams. They cover all 256 values in six actor bytes and two global bytes,
  signed CC boundaries, high presence bits, negative/large/dynamically changing
  signed limits, null/self/cross/heap handles, provider mutations and five outgoing
  home clobbers. Calls, all five constructor words, public bytes and saved state
  agree. Original and both normalized complete machine states agree. The corpus
  visits 118/119 retail words and 117/118 raw words; the unvisited load is retained
  by the complete structural proof. The actual caller window adds 16 executions;
  instruction-access cuts add 1,626 executions for original/normalized streams.
- 8,520 native executions pass O0/O2/O3 with actual SDK32 layouts, separate
  translation units, strict aliasing and trapping UBSan. Real enclosing objects
  and pointer identities explicitly project guest word/endian representations.
  Every actor, heap, global and guard byte and ordered provider argument is
  checked. Nine bad source variants are rejected at runtime, including cached
  limits, early breaks, stale IDs, narrow loads/results and a wrong fifth word.
- Independent original/C whole-image links equal the every-byte prediction.
  Exactly 336 bytes change: 334 target code bytes and two target-size metadata
  bytes (12->476). There is no symbol permutation or comparison exclusion.
  All 720 protected owners / 189,088 bytes retain SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Fresh pre-install and installed checks pass under both tools copies with equal
reports and closed code/data dependencies. The packet freezes 5,947 inputs and
5,533 copies, 38 independent qualified artifacts, 3,808 twin dependencies and
seven task files. Replay-only references use the already sealed owner and census
anchor; all task files use LF serialization. The initial overlapping heap/stack
fixture and two failed packaging attempts remain retained. The corrected guest
fixture asserts disjoint regions. Failed compile-only negative fixtures are not
counted among the nine runtime controls. Shared tools-check passes.

Source SHA256 `4116da866120eb70c9a5293a3d9c0df1b75364b7c8e2b502ce18fc90515bc7b4`.
Padded owner SHA256 `799df8e649fd20b0a9c83866707391c0747ab890a27074b90e5229ee192af1c1`.
ELF SHA256 `aa5bc342d6c0f0280a8afce8c609ccc506bfffce612fa8aebc39a044d932a22c`.

Keep parked N138/N147, handwritten exclusions, real dirty sibling tools, saves
and frozen host Release preserved. No host changes or push; Claude calls zero.
Continue ordinary Game matching from the committed checkpoint. Goal active.
