# Game sequence-event dispatch guarded match

Verified: 2026-12-13. Target `func_150242F8`, VA `0x150242F8..0x1502460C`,
ROM `0x517A8..0x51ABC`, owner `generated_50D80`.

The zero-return placeholder is replaced by the complete event traversal and
queue dispatch routine. Its retail address name is retained and the source
comments identify the two passes, time width, live reloads and overflow behavior.
The recovered API is `void func_150242F8(s32 pass, s32 group)`.
Two forward declarations in `generated_49D30.c` now state that exact API.
All other function bodies, shared headers and the Makefile are unchanged.

## Behavior and original interface

The routine requires inhibit != 2, group enabled == 1 and nonzero queue
capacity. It clears the busy byte, initializes a private signed word queue
count, and traverses each nonnull stream whose previous and current clocks
differ. Each stream begins at event index four. Initial and marker times are
signed halfwords; accumulated time remains a full modular 32-bit word.
Event byte deltas are unsigned. Counts are unsigned halfwords and channel
counts unsigned bytes. Empty rows, null streams, unchanged clocks, future
events and both endpoint comparisons retain their original boundaries.

Pass zero submits tags other than 0x11; pass one submits only tag 0x11.
Other full-word pass values submit neither. Same-time zero-delta events are
drained together. A marker reached inside that drain can be submitted before
being recognized; the routine preserves this original ordering. Clock,
sequence-table, count, delta, tag and channel-count cells reload at the actual
dispatch boundaries. The trailing byte lookahead remains before the logical
count exit, with real sentinel storage in the native fixtures.

Both actual helpers are connected during qualification. `func_150241B4`
inserts a 12-byte queue entry before the first equal-or-larger priority and
copies all 12 bytes, including pad byte nine, during shifts. At capacity it
flushes the existing queue, resets the private count and drops the event that
triggered the flush. `func_15024130` reloads the live queue and dispatches the
five record fields through `func_1502A8A0`. The latter is an explicitly opaque
provider with tested mutations. Its poisoned return is ignored. Finally the
root flushes, sets busy to one, and sets the group completion byte in pass zero.

All seven original JAL sites are frozen at ROM 4667C, 46690, 4AEF4,
4B314, 4B328, 4B854 and 4B868. Five C calls discard the result; two ASM
calls also proceed directly to another JAL without observing V0. The loader
supplies the group from S5, and one parent supplies mode one from S2 with its
actual original constant definition pinned. Complete parent images are
`func_15019130` (185 words), `func_1501D348` (473), `func_1501DE18`
(59) and `func_1501E2F8` (66). Full parent execution is not claimed.

## Compiled match and owner audit

The semantic C naturally emits 197 words with the retail 152-byte frame,
opening 13 words, entire saved-register lifetime and private count at SP+0x88.
Sixty words emit directly; 137 expected-word and relocation guards normalize
register allocation and branch scheduling. No words are inserted or omitted.
There is no invented frame field, source padding, new pool, retired guard,
profile change or slot growth. All 194 prior owner rows remain an identical
prefix, for 331 applicable rows. This is a guarded compiled-C match.

Both complete root profiles preserve all ten raw neighbors, bindings and
pools. The root uses the default profile; the existing `func_150241B4`
no-unroll override remains the only auxiliary selection in that owner.
Both complete caller profiles preserve all 57 functions and their bindings,
and the whole padded caller object is byte-identical. Its existing FFE8 and
20878 unrolled selections are unchanged.

Both padders equal their independent whole-owner original substitution.
The generic padder omits 82 original jlabel exports; their exact attributes
are audited separately. The actual generated-padder recipe retains all 82.
Sixteen GNU links qualify all 13 external bindings and 26 relocation records
across carry boundaries. All 276 stale expected-word/binding checks reject;
replacement/stub controls and both slot-overflow controls are effective.

## Validation and retained evidence

- The independent byte model passes 91 cases / 182 original-and-raw runs,
  checking every one of 30,952 public bytes, all helper arguments, callback
  snapshots, root flag writes and saved ABI, with both real queue helpers.
  Cases cover live callback mutation, signed and unsigned limits, both passes,
  aliased streams, empty paths and high channel counts with an early callback
  shrink before any out-of-row access.
- Independent symbolic byte/halfword inputs and modular-word expressions
  agree on 91 measured control paths with both actual helpers connected.
  Control and addresses remain concrete; this is not all-input enumeration.
  Additional controls reach 193 original words. The redundant taken-only
  delay at 119 and dead fallthroughs 126/140/152 are pinned and retained.
- Eighteen SDK32 layout pins compile quietly through actual IDO and GCC.
  All 48 bad pin/API compiles reject (24 variants through two compilers).
- All seven authentic argument/JAL/delay windows pass 192 cases / 576
  original, raw and fitted runs, checking actual return PCs, complete public
  bytes, helper arguments, snapshots, parent frame and saved ABI.
- Native SDK32 passes 38 original-derived vectors / 342 root calls under
  O0, O2 LTO and O3 LTO. Four separate root, real-helper, typed-caller and
  driver translation units use strict aliasing, UBSan traps and fatal LTO
  type mismatch. Full endian/pointer codecs, bank canaries, private count
  pointer identity and all command snapshots are checked. Ten defined C
  mutants fail. No output masks or native private-alias claim are used.
- Original and fitted binary literal states agree at 812 actual access cuts
  and 156 private stream/queue/count-table aliases (132 returns, 24 assertion
  outcomes). These binary checks do not claim raw-C fault-state or hardware
  equivalence.

The 15-file tool family `game_sequence_event_dispatch_150242f8_match` has
nine tests and ten actual cold qualification roles in each namespace before
and after installation. The independent overlay owns
2,972 copies of
identical real-sibling files and 7,980
frozen dependency links, preserving all 358 unrelated dirty states. Shared
checks pass in both namespaces with
10,779
old helpers/fixtures freshly fingerprinted. Unchanged broad suites are
explicitly reused. Zero Claude calls were needed. Failed diagnostic,
scheduling and fixture probes remain retained.

The actual private Make compiles both owners through four IDO invocations
and eight recipe stages. Its full image equals the independent original
substitution and predictor: 594 changed bytes,
592 code and 2 metadata,
zero growth, symbol permutation or exclusions. All 1,455 objects, the other
1,454 whole objects, 5,947 other named functions, and 189,088 protected bytes
across 720 owners are audited. Ordinary 705-invocation production Make passes
in 500.64 seconds, equals the prediction byte for byte,
preserves conversion rows and leaves zero ready compiler invocations.

Selected root SHA-256: `d15d75047ceb8c91c0c448f5720a008b48a47dc572c4aba6ed2c15f681ffe088`.
Selected caller SHA-256: `3d2a6810572967811bdb34679a07e3beecac38e9c7b743ee9e36dd25f2c2cdb6`.
Padded root SHA-256: `633323311b23decf1eb751c2c7cb23c9488438f4434b04722efbb2cc1939e38f`.
Production ELF SHA-256: `c076af0b932e9b2779a51656d7afa82a3f3f2fb56893ca0a50a190c905a77a12`.
The independently read-back pre-install bank is `private-bank-v41.zip`,
SHA-256 `b4617e7366be522ebcb359da11f6df097b5274987a4c5b1e1164b58edbeacf28`. Frozen baselines, compiler contexts,
failed probes and all post-install replay files are retained and banked.

Fresh totals: **4,970 / 5,527 (89.92%)**, Game **4,297 / 4,854 (88.52%)**,
Init 492/492, Debugger 181/181, zero drift and 557 converted functions still
different. Five more matches reach intermediate 90%; 281 reach the active
95% threshold of 5,251. The sampled host target is an empty stub with no
established active-build provenance; host, Release and saves remain untouched.
N330/N332/N339/N344 remain private and uncredited; the final 27 ASM boundaries
remain open. Root README changes are aggregate progress rows only.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_150242F8`.
- [ ] Query and qualify `func_1502BEE4` from a fresh committed baseline.
- [ ] Continue ordinary Game matching, private holds and the ASM inventory audit.

The next candidate receives no credit before all acceptance gates pass.
