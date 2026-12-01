# Owner segment sphere query guarded match - 2026-11-30

`s32 func_151C87E0(u8 *actor, u8 *owner)` in
`conker/src/game/generated_1F4650.c` replaces its zero-return placeholder.
Its complete **111-word / 444-byte slot** is exact at
0x151C87E0..0x151C899C, prepared offsets 0x1F5C90..0x1F5E4C, with its original
**176-byte frame**. **86 words emit directly**; **25 expected-word guards**
normalize two closed compiler schedules. There are no inserted, omitted or
alignment words, instruction literals in C, inline assembly, dummy stores or
artificial padding. Canonical names and a concise semantic comment are retained.

Fresh accepted production is **4,768/5,525 (86.30%) total**, Game
**4,095/4,852 (84.40%)**, Init 492/492 and Debugger 181/181. There is zero
address drift and 757 different. This earns one new exact C function;
**205 more** reach 4,973/5,525 and at least 90%. Conversion rows and denominator
are unchanged. Previous checkpoint: [Note 2792](2792-game-surface-effect-spawn-direct-match-20261130.md).

## Recovered source and interfaces

The actor's unsigned identity at +4 selects `D_800D1C90` only below 0xBB and
not 0xFF. Its signed model halfword at +0x1A multiplies actor+0x14C; other tags
use radius 50. The second tag condition is redundant but exists in retail.
`D_800D1C90` is an absolute linked symbol. This ELF supplies neither loaded
table contents nor an allocated extent for it. The existing declaration has
187 pointers; tests populate valid runtime entries rather than inventing
original pointer values.

`func_1507C3E0` fills three 16-bit dimensions. A zero signed height returns 0.
Otherwise the height becomes a float and is halved. The actor position and
half-height define a center; radius/half-height scales both segment endpoints
along Y about that center. The routine normalizes their difference in place,
obtaining length and reciprocal. A nonzero nine-argument sphere-query result
becomes exactly 1. Local vectors are genuine 12-byte `struct17` objects.

The dimension provider's declaration now agrees with its existing definition:
`void (struct127 *, u16 *, u16 *, u16 *)`. The actor cast preserves the opaque
caller interface; corresponding unsigned views write the signed local output
objects legally, after which the caller reads their original signed meaning.
This repair changes none of the 46 raw functions or their bindings/pools.
The normalizer and sphere-wrapper declarations also agree with their existing
four- and nine-argument definitions. No shared header changes are needed.

The prepared-code census finds exactly one direct call, 0x151C8714, in
`func_151C86AC`, and no loaded literal target entries. Its complete 64-word
event handler uses the Boolean result to gate `func_151C899C`. The declaration
and the query argument is explicitly converted from the existing integer event
word to a pointer. This preserves the two-s32-word record produced by
`func_151C8674`, without introducing a pointer-typed load through that integer
storage. The caller's entire raw code and relocations remain unchanged. The
event pointer is reloaded after the query before action
dispatch, including when a provider has changed that event record.

## Scheduling, owner and image proof

The first schedule region moves independent a2/a3 private argument-address
setup across the height test and adjusts the corresponding unconditional
branch displacement. Removing those two address definitions leaves the same
operations and logical branches. The second region moves a1 preparation into
the normalizer JAL delay slot and completes the final direction store before
entry. Floating operations and private memory operations retain their order
before the callee observes them. Calls and HI16/LO16 bindings do not move.

The contract is normal o32 calls, mapped records, actor/owner storage disjoint
from the active private frame, and providers that do not inspect unpassed
private registers or instruction PCs. Early-return volatile a2/a3 differences
are not ABI observations. Raw fault-prefix equivalence is not claimed; the
normalized literal stream is separately checked against original instructions.

Both complete before/proposed five-stage Make recipes use unchanged O2/g3,
mips2/o32 flags. The baseline object equals frozen production byte for byte.
The proposed object agrees with both padders and the independently assembled
original-target replacement owner. All **45 other raw/padded functions**, literal
pools and bindings remain unchanged. The generic padder restores seven
`jlabel` definitions from original ASM using the existing label-retention
helper; complete symbol/string/relocation tables then agree without exclusions.
Sixteen actual GNU links cover four independent code/data placements and five
relocation sites, including the HI16/LO16 carry pair and three calls.

Independent original-ASM and C links equal a predictor reconstructing **every
ELF byte with zero exclusions** and zero growth. Exactly **334 target-code
bytes and two extent-metadata bytes change**, 336 total. The only definition
delta is the target extent from 12 to 444. No symbol or string ordering changes.
All other loaded bytes, definitions, addresses, 189,088 protected GameData bytes
and 720 data owners agree. Original ASM, layout, compiler profile, conversion
rows and the entire prior guard-file prefix remain unchanged; only this target
receives 25 appended rows. Other cached owners consume identical guard rows.

## Behavioral checks and their limits

- **16,902 cases per stream / 84,510 executions** compare original, raw C,
  both padded streams and independent original assembly. They cover all 256
  tags, signed model/height extrema, zero and negative height, signed zero,
  four rounding modes, valid actor/owner aliases, mutable dimension/normalizer/
  intersection providers, Boolean normalization, all public bytes and all
  nine wrapper arguments. The arithmetic model uses exact rational rounding
  for its finite normal-result domain and rejects unsupported nonfinite,
  overflow and nonzero-subnormal results. This is not an R4300 exception or
  denormal-emulation claim. All 109 reachable target words execute; words 44
  and 105 are unreachable compiler duplicates. There are 128 positively fired
  literal-stream access-cut quads and six effective instruction controls.
- **1,024 cases per stream / 5,120 executions** connect the complete original
  event caller. All 256 narrowed event bytes, both event families, state/flag
  gates, selectors, aliases and post-query event changes qualify. Sixty-three
  of 64 words execute. Word 50 is the unreachable duplicate load left behind
  a preceding unconditional exit; original branch destinations prove that
  boundary. Three effective caller controls fail.
- **960 cases at each O0/O2/O3 / 2,880 SDK32 executions** compile the actual
  qualified body with strict aliasing, no inlining and UBSan traps. Expected
  vectors come from the independently guest-checked protocol. Public bytes,
  boundary hashes, vectors, scalar argument positions, all tags, signed
  dimensions/model values and valid actor/owner aliases agree. Native stack
  addresses are not compared; guest-only private-home changes and nondefault
  rounding are excluded. Nine source controls fail at runtime. The fixture
  explicitly writes every initialized provider-output byte, including bytes
  equal to the seeded guest stack; changed-byte diffs alone were insufficient.
- **65,536 actual SDK32 event-caller cases per profile / 196,608 executions**
  exercise the real caller body at O0/O2/O3 with declared integer event words,
  strict aliasing, no inlining and UBSan traps. All event bytes, flag/state/
  selector/Boolean combinations and post-query event reloads agree. The
  unrelated action boundary is replaced by a width-preserving recording macro;
  no production action implementation or extra matching credit is claimed.
- **504 cases per stream / 2,520 executions** connect original 317-word
  dimension, 50-word normalizer, 53-word wrapper, 126-word sphere solver and
  13-word dot-product bodies. Bounded axis-aligned shapes use perfect square
  roots and an independent closed geometry reference. State-0/state-4
  dimensions, zero/negative height, zero vectors, inside/outside/behind cases,
  endpoint equality and original nine-to-eight forwarding qualify. Observed
  provider-word coverage is 64/317, 41/50, 43/53, 126/126 and 13/13; the
  remaining dimension modes are covered by broader provider contracts and
  separately fingerprinted semantic regressions, not this integration sample.

The dimension provider remains an existing unmatched production routine:
312 of its 317 original words differ in the frozen baseline. The four geometry
helpers are already exact. Original-provider integration is reference evidence;
it does not claim that production's entire dimension routine now matches.
Twenty-five fresh unchanged-provider tests passed before packaging and are
explicitly reused by fingerprint, rather than counted as fresh root replays.

The 16-file packet runs before and after adoption in the primary tools root
and a separately populated sibling overlay. Import/data closure and all JSON
report rows are compared without exclusions. Shared tools-check passes.
Credit requires both roots, production's exact predicted image and a fresh
actual-ELF recount; isolated words or native checks alone are insufficient.

## Documentation and continuation

The root README changes only its two aggregate matching rows. Function detail
stays here, with concise current/index entries. The graph refresh preserves
all prior IDs, retains the unchanged C definitions and records one new match;
it is a scoped AST refresh, not a full-corpus extraction claim. Tools commit
precedes the consumer commit. Frozen inputs, real dirty sibling work and all
private candidates are preserved. No Claude call was attempted or completed.

The sibling host path has only `.codex` and archived `recomp_scene` outputs,
with no active root Git/CMake project. Both named archived target outputs have
SHA-256 `e46e5dff2ffeb7e2d771c8180dae40a01fd8aee81aa087ffd90dba1ce7b01632`.
They are semantic references; no host transfer or runtime parity is qualified.
No host edit, Release build or launch occurred.

Continue the unmatched Game queue toward 90%, preserving unresolved
`func_1517F564`, `func_151895F4` and all other private candidates. The next
concrete target is selected from the unchanged retail queue after this bank's
final committed replay. Keep the wider goal active.
