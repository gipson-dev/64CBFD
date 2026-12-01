# Note 2813: Paired oscillation emitter match

Accepted 2026-12-01. `func_1515AB88` in
`conker/src/game/generated_185560.c` replaces its zero-return placeholder
with a complete accumulator-driven paired oscillator emitter. Its **257
instruction words and one retail alignment NOP** match, with the original
**272-byte frame**. The stock O2/g3/mips2/o32 compiler profile is retained.
Thirteen expected-word/relocation guards cover six literal-binding sites
and one proved seven-word caller-saved register cycle. There are **no
insertions, omissions or arithmetic/scheduling replacements**.

Production is **4,788 / 5,525 (86.66%) total**, Game **4,115 / 4,852 (84.81%)**.
Init remains 492/492 and Debugger 181/181. Conversion rows are unchanged;
zero address drift, 737 functions still different, and **185 more** matches
to the 90% threshold of 4,973/5,525.

## Recovered callback and emission contract

Retail body VA1515AB88..1515AF8C, alignment word to1515AF90; prepared slot
188038..188440 (1,032 bytes), SHA-256
`aca063915862d49b46d8c36d917e51961dffc47a263706fdff857089d37e0ca1`.
The ABI is `void func_1515AB88(struct260 *record)`. Its only aligned pointer
literal is prepared22F0A4, **D_8008A4E8[63]** at VA8008A5E4. There are no
direct Game JAL callers. The authentic 45-word `func_15149264` dispatcher
passes the record pointer through the existing void callback table and
ignores its return. No caller source repair or extra matching credit is needed.

State starts at record+28hex. It contains the accumulator, position, vertical
limit, base/random emission rates, center/scalar base and range, maximum
height, height scale, channel minimum/range and three color bytes. One float
draw always updates the accumulator by
`(baseRate + random * randomRate) * D_800BE9A4`. Both entry and continuation
tests are strictly **greater than one**. Exactly one is retained. Allocation
failure still drains one unit per attempt.

Inside the emission branch, position, colors, the three height parameters and
zero phases/vectors are initialized once. Each iteration draws two signed-byte
oscillator velocities, a shared center/scale, two radii, two unsigned-byte
offset velocities and radii, a scalar, a channel and two independent option
bits. The arithmetic grouping and original binary32 operations are retained.
Unsigned modulo five produces velocities4..8. The channel expression uses
the full unsigned byte range: divisor is range+1, including256 for range255,
and the final byte store wraps the sum. Options are F006 plus independently
selected40/80 bits. There are **seven integer and six float draws per attempt**,
plus the prefix float draw: **1+13*n** real seed advances.

The request retains flags200005, secondary flags9F0600, kind4403,
random size300, duration1, count255, control1, intensity1, alpha255,
style2F and six variant bytes6/9/4/FF/FF/00. The existing
`OscillationPayload151596BC` is reused for the 40-byte payload.

The emitter calls `func_15130280` directly with
`(&request, 2, NULL, 40, record[0xC], record[1])`. Its two owner bytes remain
unsigned loads and occupy the original outgoing stack argument slots.
The original core allocates208 bytes, copies **all112 descriptor bytes** to
child+10hex and clears child+9C for the absent optional vector. On success
the emitter copies all40 payload bytes to child+A8. It skips that copy on failure.

## Stack layout, literals and guarded equivalence

The conditional typed workspace contains the adjacent payload and request.
They occupy **SP+74 and SP+9C** in the 272-byte frame, matching the physical
retail addresses. The request's word5C and tail66..6F remain untouched:
**14 escaping bytes** are checked with arbitrary seeded stack values through
the full112-byte guest copy. All40 payload bytes are initialized.
Native C checks all98 initialized request bytes and all40 payload bytes;
it does not assign portable values to the14 indeterminate bytes. This native
boundary is not an object or full-image comparison exclusion.

The compiler emits the complete257-word routine. After value-derived literal
binding,250 words are identical. Words219/220/221/222/225/226/229 differ in
one closed allocation cycle among caller-saved registers. Symbolic execution
proves equal option and stack-argument store events and all six factory
arguments. Other registers, control edges, addresses and all arithmetic are
unchanged. Original helper execution confirms that the differing scratch
registers do not affect the observed factory/copy behavior. Raw equivalence is
qualified for ordinary disjoint state/private stack and providers that do not
observe unrelated caller-saved registers; no raw volatile-register-return,
fault-state or timing equivalence is claimed. The guarded stream matches every
original instruction and all24 relocation sites.

The compact owner pool grows from32 to48 bytes. The prior radial emitter's
32-byte prefix stays identical. The new12 bytes are
`3DA3D70A 3DCCCCCD 3E19999A`, matching D_800A6414/6418/641C at prepared24AED4..
24AEE0, followed by four zero alignment bytes. Six guards transfer the verified
HI16/LO16 references at174/178,17C/180 and184/188hex. The **new pool gate** pins
the complete owner text, all37 function extents/bodies, all text relocations,
all22 literal-reference sites, the44 literal bytes and four zero padding bytes.
The Makefile selects this new gate; the previous32-byte gate and its manifest
remain intact. All five stock build commands and the compiler profile are unchanged.

## Validation

- 1,296 guest executions across324 cases compare the independent model with
  original, raw and both padded streams. They cover no emission, strict boundary,
  repeated emissions, failed/alternating allocations, channel ranges0/1/255,
  signed-boundary random words and two stack phases. Four semantic controls fail.
- 981 SDK32 C executions across327 cases pass at O0/O2/O3 with UBSan,
  strict aliasing and no inlining. Six wrong variants fail: inclusive threshold,
  signed remainder, wrong channel range, wrong owner byte, half drain and short payload.
- 384 original-helper and384 registered-dispatcher executions run the authentic
  integer/float RNG,61-word core and11-word copy loop. Only the allocator leaf
  is bounded; its six arguments and allocation-failure behavior are checked.
  All guest bytes, registers and calls agree. The wrong-registration control fails.
- Both complete padders equal an independent original-ASM substitution in
  **every owner-object byte**. All36 raw/padded neighbors and padded pools
  remain unchanged; both stale expected-word controls fail.
- The complete48-byte pool passes15 corruption controls. The six-stage actual
  Make replay explains every compact-object byte, including40 source timestamp
  records. Sixteen GNU links cover four placements and HI16/LO16 carry boundaries.
- Independent original-ASM and actual-C full images are identical with **zero
  exclusions and no image growth**. Exactly751 bytes change:749 target-code
  bytes and two symbol-size bytes. The sole definition-size change is12 to1,028;
  there is no symbol reordering or string-table change. The alignment word stays zero.

Protected GameData remains exact across189,088 bytes and720 owners, SHA-256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
Production Make and recount match the independent ELF prediction:
`0b2af05cda42da243f6b55928de2ec05335b33cd97d3481dba8d1df646aec9f7`.

Fresh primary and isolated tools-root suites pass before and after installation.
Fifteen task files and64 independent qualification snapshots are pinned.
Tools commit before consumer. Unchanged broad-suite receipts are reused explicitly,
not presented as fresh. Frozen inputs, candidate/qualified snapshots, predictions,
root closures and committed replays remain under ignored
`conker/build/game-paired-oscillation-emitter-1515ab88-n163-private/`.

Graphify retains every old ID and reconciles all31 current C definitions and
six unchanged GLOBAL_ASM entries in this owner through a scoped update.
Root README changes only aggregate match rows. The dirty real tools sibling
is preserved. No host edits, builds or launches were performed; Release remains
frozen. Retail matching does not establish host/gameplay acceptance.

Next qualify `func_151582C8`, the remaining177-word C placeholder in this owner.
Requalify full-owner pool ownership before any further conversion. The 90% goal
remains active; this checkpoint earns one match only.
