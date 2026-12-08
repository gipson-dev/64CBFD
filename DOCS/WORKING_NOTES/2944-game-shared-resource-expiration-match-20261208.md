# Shared-resource expiration C match - 2026-12-08

`func_15084A18` replaces its zero-return placeholder in
`conker/src/game/generated_AEB40.c`. Its complete **134-word / 536-byte**
retail slot is byte-exact. The recovered C naturally emits **135 words**
with the original **120-byte frame**. **51 aligned words remain direct**;
**84 expected-word and relocation rows** encode 82 replacements and two
omissions, with one inserted saved-register copy attached to a replacement.
No frame-size correction, synthetic padding or profile change is used.

The fresh production recount is **4,914 / 5,527 (88.91%)**, Game
**4,241 / 4,854 (87.37%)**, Init **492 / 492**, Debugger **181 / 181**,
with **zero address drift** and **613** still different. The present 90%
threshold is **4,975**, so **61 more** are needed. Conversion rows and the
denominator are unchanged. The goal remains active.

## Behavior and actual interface

VA `15084A18..15084C30`, ROM `B1EC8..B20E0`. The actual interface is
`void func_15084A18(void)`. No incoming argument or return-value contract is
invented. The sole direct caller is the complete 412-word frame driver,
`func_1501878C`, whose call at `15018C7C` is immediately followed by
`func_15125628`. The latter's independently inspected 26-word original
window does not read GP2. There are no aligned target-pointer literals or
unclassified Game/Init JAL references.

The routine walks all **187** unsigned-byte resource timers. Zero and 255
are skipped. Other values decrement, including a timer of one whose resource
is absent or still used. For timer one, a nonnull resource pointer and zero
use count trigger cleanup:

1. Walk **25** actor records, stride **0x32C**, from `D_800CC2D0` to
   `D_800D121C`. Each active record has a reloaded unsigned-byte slot count
   at +0x2C9. For each slot, compare both pointer words at +0x28C/+0x290
   with the currently reloaded resource pointer and clear matching words.
   Read the slot-ID byte through the pointer at +0x2C4 and call
   `func_150843AC(record, slot)` when it equals the resource identity.
   Helper changes to the slot count, ID pointer or resource are respected.
2. Capture `D_800C5338[identity]` once after the actor walk. Each release
   entry is **12 bytes**, with unsigned tag, signed handle and reserved word.
   Re-read the unsigned-halfword count after service calls. Tags at least
   `0x10000000` submit their handle to `func_1510D720`.
3. Free the **current** resource pointer minus **0x38**, clear its reference
   byte, clear its pointer, then re-read and decrement its timer. This keeps
   the original post-helper byte wrapping and store order.

The three providers are `void(u8 *,s32)`, `void(s32)` and `void(void *)`.
The caller's previous `s32 func_15084A18(void)` declaration is repaired to
`void` in `conker/src/game_45B80.c`. Both complete before/after caller
objects are byte-identical to the frozen production owner, including all
**16 raw functions**, padded functions and pools. No shared SDK header changes.

## Source recovery and normalization

All 134 original words are independently symbolized from the hash-pinned
retail ROM and reassembled through GNU tools. The result has eight HI/LO
pairs and three JAL relocations. Existing `m2c` output is diagnostic only;
its pseudocode is not installed.

Qualified owned-process IDO UOPT observations preserve the complete normal
driver output, all 31 owner functions, text, relocations and nondebug
sections. Both positive stream-buffer and suppressed-printer probes fire.
The compiler executables remain unchanged. Suppressed debug timing fields
are not measurements. A synthetic local holding literal 8 caused the frame
gap; using the actual literal pair-loop bound restores frame 120 naturally.
The timer's seventh declaration recovers its SP+0x5C lifetime. Cursor and
counter reuse preserve the real resource and entry loops.

The final raw owner has 135 words. Two private end-address spill operations
at raw indices 49 and 84 are omitted, and the original saved-register copy
at retail index 92 is inserted. The remaining rows normalize proved
register allocation, private reference/list slots and loop scheduling.
The **entire padded owner** equals an independent assembly substitution of
the original target. All **30 other owner functions**, pools and **295 prior
owner guards** remain fixed. This is a guarded compiled-C match; raw IDO
output alone is not claimed to be the original instruction stream.

## Qualification and its domain

| Gate | Fresh result |
| --- | --- |
| Symbolic blocks | Compositional bisimulation across 21 paired cutpoints and 37 paired paths per layout, covering all 134 original and 135 raw words. Five symbol layouts include signed HI/LO carries and aliased globals. Public RAM and typed helper effects are uninterpreted; saved registers, live roles, private spill relationships and the caller frame agree. Eleven wrong-instruction controls fail. Upper, lower and crossing frame-write controls qualify the corrected protection observer. |
| Guest/reference | **101 cases / 303 executions** cover all 134/135/134 original/raw/normalized words, all 256 initial timer bytes, 25 actor records, 187 timers and counts 0/32768/65535. Complete public bytes, provider arguments and call snapshots agree. Mutable count/ID/resource/list/timer effects and byte aliases are exercised, with 870 reference provider calls. Saved GP/FP and the live caller frame are checked. Void GP2 is not observed. |
| Access cuts | **56 original/normalized cut pairs** compare complete machine state at selected access boundaries. Raw private spills can differ. This is not a portable-C precise-fault or concurrent-memory claim. |
| Native SDK32 | **77 cases per O0/O2/O3 profile / 231 executions**, actual 32-bit pointers and SDK `struct127` size/count offset, separate typed caller, LTO, strict aliasing and trapping UBSan. Typed actor/resource storage occupies fixed sections at the original pointer addresses. Numeric fields are explicitly endian-canonicalized. Every public byte, provider argument and call snapshot agrees. Six compiled controls alter timer sentinel, slot bound, unsigned tag/count, release offset or decrement and each differs. Cross-type entry/actor aliasing is guest-only; byte ID/reference/timer aliases are native-tested. |
| Complete original caller | **316 cases / 948 executions**, all **412 frame-driver words**, all target words and **223 target entries**. Each target entry is independently checked against the semantic reference; the full driver public RAM and provider transcript also agree. Saved GP/FP and its 104-byte live frame remain fixed. Four shutdown cases execute one real self-loop iteration before a bounded halt observation. Three controls reject a wrong timer, saved restore and skipped cleanup call. Other driver services remain explicit bounded contracts. |
| Guard and rebase controls | **421 effective controls** cover every row's expected word, relocation, removal, replacement or insert/omit behavior, mutated source and a duplicate row. **16 independent GNU links**, four layouts and eleven symbols cover signed HI/LO carries. Original, normalized and independent-substitution target bytes agree at every layout. |

These checks concern completed ordinary execution with valid typed buffers,
the original resource-pointer preconditions and a disjoint private O32 frame.
Provider models do not establish transitive gameplay or hardware behavior.
Void volatile results and expired private spill bytes are not observations.

Failed probes remain separate. The first native harness needed a
freestanding variable-width memcpy at O0; the corrected harness passes.
Earlier caller corpora passed their semantic comparisons but missed branch
fixtures; the completed corpus covers all 412 words. An initial symbolic
frame observer had a boolean-precedence error; its corrected version adds
effective upper/lower/crossing controls and passes. No failed probe earns credit.

## Actual Make, linked image and production

The generated main owner uses its actual **five-stage / one-compiler**
recipe: preprocess, unchanged IDO 5.3 O2/g3/mips2/o32, GLOBAL_ASM postprocess,
pad with `asm/AEB40.s` and `jtbl_8009CC40_game`, then GNU assemble. The
prototype companion uses its original three-stage recipe. The isolated and
production builds each invoke the compiler exactly twice.

The audit covers **1,454 linked inputs** and **1,455 recorded objects**,
including the unchanged unlinked `21D1B0.s.o` Make prerequisite. All **1,454
other objects**, including the recompiled companion, remain byte-identical.
The actual candidate ELF equals the independent original-substitution link
and a complete byte prediction. Exactly **421 bytes** change: **419 target
code bytes** and **two symbol-size bytes**. There are zero symbol permutations,
zero ELF growth and **zero image exclusions**. All **5,947 other named
functions**, addresses/extents, conversion rows and **189,088 protected
Game-data bytes** stay fixed.

Production ELF SHA-256:

`c675823b281ab5147f42708f9e2a55a4bc078d83f4c63c72a7307bf7edd02e32`

All **eight focused tests** pass freshly in embedded and independently
prepared overlay tools namespaces, before and after installation. Shared
tool smoke checks pass in both. The first overlay replay exposed a missing
frame-driver dependency; a static 370-module closure audit pins the additional
unchanged Git-tracked helper text and independently supplies it to the owned
namespace. Frozen baselines remain unchanged. The earlier embedded eight-test
receipt is explicitly reused after adding only dependency fingerprint gates;
all qualification program bodies stay fixed. Unchanged broad padder checks are explicitly
reused through exact helper/fixture fingerprints. The real dirty tools sibling
is preserved. No host build or launch is performed; the historical
`64CBFDOGL` path currently holds `.codex` and archived recompilation outputs,
without an active Git checkout or build definition. No host applicability or
runtime acceptance is inferred from those archives. Release remains untouched.

## Handoff

Private evidence is under
`conker/build/game-next-function-15084a18-n301-private`; successful gates and
failed probes retain separate versioned files. Completed native output
compaction preserves every hash and deletes nothing. Closed qualification
evidence is independently sealed. Graph reconciliation retains historical
IDs and prior neighbor qualifications; it is explicitly scoped AST work,
not full-corpus re-extraction. Tools are committed before consumer source,
the exact tools pin and documents, with no remote push.

Continue by qualifying `func_150E42F8` in the ordinary Game queue; it is
**unconverted and uncredited** here. Retain the final **27 absolute-C symbol**
and progress-span inventory audit before closing the 90% goal.

Fresh focused replay (choose a new owned output child):

```sh
CBFD_SHARED_RESOURCE_EXPIRATION_15084A18_OUT="$PWD/conker/build/game-next-function-15084a18-n301-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_shared_resource_expiration_15084a18_match -v
```

Private ROM/compiler/build inputs stay outside Git. Root README updates
remain restricted to the two aggregate status rows.
