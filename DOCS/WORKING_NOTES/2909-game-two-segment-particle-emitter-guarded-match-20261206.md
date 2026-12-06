# 2909 - Two-segment particle emitter recovered and matched

Date: 2026-12-06. Function: `func_1510A40C`, owner
`conker/src/game/generated_1368C0.c`, original `conker/asm/1368C0.s`.
VA `0x1510A40C..0x1510A870`, ROM `0x1378BC..0x137D20`.

The former zero-return placeholder is now a complete semantic
`void func_1510A40C(u8 *effect)`. All **281 retail words** match after four
instruction-derived, expected-word guards. IDO emits **277 words directly**,
with the original **328-byte frame**, 29 bindings and no inserted or omitted
target words. This is guarded matching C; raw C byte identity is not claimed.

The accepted production count is **4,882 / 5,525 (88.36%)**, Game
**4,209 / 4,852 (86.75%)**, Init 492/492 and Debugger 181/181. There is
zero address drift and 643 different functions. **91 more** matches are needed
to reach at least 90% (4,973/5,525). Conversion rows are unchanged.

## Recovered behavior and types

The routine validates its captured owner identity, advances a live emission
phase, and expires the effect on an invalid owner. When a matrix is available
and phase exceeds one, it transforms two origin/end-point pairs once, derives
two direction vectors, and initializes one real 112-byte particle descriptor
and one extra float. Each emission chooses a side, generates speed, lifetime
and size, allocates a particle, conditionally copies the extra float, and
reloads/decrements phase after the calls. The null-matrix path consumes phase
units without emitting. The first iteration is a do/while iteration.

`OwnerParticleEmissionState1368C0` names the shared 20-byte payload fields
`owner`, `ownerId`, `phase`, `baseRate` and `rateRange`. Its constructor
`func_1510A344` received corresponding field and category argument names and
a purpose comment. The constructor's machine body and bindings, and all nine
raw and padded owner neighbors, remain fixed. The actual union vector arrays
and existing descriptor layout are retained. There are no unused padding
locals, physical register bindings or optimization attributes on the target.

The original 45-word lifecycle dispatcher `func_15149264` reaches this
one-argument callback through `D_8008A4E8[28]` at `0x8008A558`; its sole aligned
ROM pointer literal is at `0x22F018`. Six complete provider windows and all
148 geometry bytes were checked against retail ROM and the frozen ELF.
The external source checkout was inspected only as a semantic lead; its
incorrect pointer/scalar forms were not imported as a byte-exact donor.

## Four guards and their exact boundary

- Words 53/54 exchange the matrix-base update and origin output-address
  setup. The non-null path has identical complete machine state at helper
  entry. On the raw null-matrix path, return A1 can differ: it is a proved
  dead o32 caller-saved clobber. A complete 26-state null-tail CFG checks
  that neither differing input is read before S0 restoration, and the
  original dispatcher has no A1 reads. Raw all-return-GPR identity on this
  path is explicitly not claimed. The actual padded body is literal retail.
- Words 192/193 normalize the low-bit Boolean selector. An arbitrary-32-bit
  input proof establishes range {0,1}; after the unchanged real call word
  194 and its overwrite delay word 195, all helper-entry GPR/FPR/RAM/HILO/
  FCSR/PC states agree. This is a closed Boolean identity, not a static
  instruction bijection or floating-point operand commutation.

Five effective proof controls reject mask-three, reversed Boolean testing,
missing common delay overwrite, wrong matrix offset and a null-tail A1 read.
Earlier candidates that left a different S0 visible at an actual FP helper
entry were rejected. Both complete padders reproduce an independent original
whole-owner substitution. Four stale-word/binding controls reject altered
inputs. The entire 7,216,335-byte old guard prefix is retained; four rows are
appended. Raw `.reginfo` adds F24..F31, justified by decoded instructions;
all other raw metadata/pools are fixed. Both padded register masks retain
their prior zero form. Metadata corruptions are rejected in all three forms.

## Validation and practical limits

The public packet has six groups, replayed freshly both before and after
installation in the embedded tools namespace and an independent overlay.
The real dirty `64CBFD Tools` checkout stays unchanged. `make tools-check`
passes. The overlay uses 372 identical real-sibling files and 4,243 frozen
fallbacks; it is not a claim that the old sibling checkout has been updated.

- Guest: 528 cases / 1,584 original, raw and actual-padded executions;
  all 281 target words, both sides, four FP rounding modes, two stack
  phases, live mutations, signed identity cases and allocation outcomes.
  Full helper-entry machine states match. Raw return differences are
  limited to the proved dead A1 cases; padded return registers all match.
  Eight effective semantic controls fail as intended. Eight quiet-NaN cases
  are guest-only; the finite native corpus contains 520 cases.
- SDK32: 520 cases, direct and volatile routes, O0/O2/O3/LTO, totaling
  4,160 executions. Each profile compares all 23,706,560 transcript bytes,
  including 3,176 public bytes, arguments, escaped defined private objects
  and FP flags. Only the 14 unwritten descriptor bytes are masked by the
  native observer; all guest private RAM is strictly checked. Eight wrong
  source controls finish normally with unequal transcripts. Strict aliasing,
  UBSan traps and LTO type checks remain enabled.
- LTO applies to target and caller with modeled providers opaque to IPA;
  disassembly confirms calls to all five providers. Earlier fully transparent
  modeled-provider LTO failures are retained as fixture evidence. Adding
  compiler-visible CSR intrinsics alone did not fix them. The recovered
  source and expected transcript were unchanged by the selected fixture fix.
- Complete caller: 128 scenarios / 384 runs, all 45 dispatcher words and
  281 child words, 112 child / 16 skip outcomes, 57 destroy and 51 release
  paths. Timer wrapping and signed selectors are checked, with two effective
  caller/source controls.
- Fault boundaries: 200 access-cut pairs; 286 sparse pairs with 238 faults;
  nine invalid effect/stack/owner pairs and three invalid-matrix bounded
  provider frontiers. Full boundary state, accesses and call prefixes agree
  for the actual padded body. Provider frontiers are not CPU memory faults;
  raw instruction-fault parity or portable C fault semantics are not claimed.
- Relocations: 32 actual GNU links across eight independent address routes,
  eight globals and five helpers. All 29 raw and normalized bindings retain
  their positions, including signed HI/LO carries and JAL seams.

The opcode inventory and scenario coverage were corrected when the private
oracle exposed missing instruction forms and correlated mutations. Failed
experiments are preserved. Production C was not changed to accommodate those
fixture defects. Providers and SSE FP are bounded models; this is not new
hardware, gameplay or pixel acceptance. No Claude calls were used.

## Production and retained evidence

One actual production IDO compile and three owner stages reproduce the
qualified object; all 712 production objects were audited. Independent
baseline and original-substitution links predict every byte of the result,
with zero exclusions and no ELF growth. The 1,120-byte delta is 896 code
bytes plus 224 metadata bytes, including one 12-to-1,124-byte target extent
and 13 closed symbol/string permutation positions. All 5,948 other named
functions and 189,088 protected bytes across 720 owners remain fixed.

ELF SHA-256:
`e377d7e0d4af5baaa5bf60302366cbc3c2810e6c1622e9398f3bf5d4be0d39cb`.
Source SHA-256:
`af5e6dc9034acc8a99547d6d8827b0276ef9bb45c5fc344af0e1332d417fe1c9`.
Padded owner SHA-256:
`30f1aec02be93b76190c0fe389d12fb77baded5fcf0f5c1f424c6b4a84b9bf56`.

The local evidence directory is
`conker/build/game-next-function-1510a40c-n261-private/`. Its sealed checkpoint,
snapshot fingerprints and independent compressed private bank preserve the
qualification receipts. Tools are committed before the consumer source,
guard rows, documentation and submodule pin; no remote push is requested.
Graphify receives a scoped AST refresh with every old ID and neighbor
qualification retained, rather than a full-corpus extraction claim. The
root README changes only its two aggregate status rows.

The former host-port path has no Git checkout available here. This N64
recovery is decomp-local; no host files, builds or launches are changed,
and Release remains frozen. All old evidence banks and parked candidates
are retained. The storage cleanup compressed completed scratch in place,
recovering about 1.60 GiB without deleting baseline or evidence paths.

Next read-only lead: `func_1511D9E4`, owner `generated_142560.c`, 120 words /
48-byte frame, VA `0x1511D9E4..0x1511DBC4`, ROM `0x14AE94..0x14B074`.
It remains an uncredited zero placeholder pending a fresh frozen baseline,
full recovery and qualification. Preserve parked `func_150A6760`.
