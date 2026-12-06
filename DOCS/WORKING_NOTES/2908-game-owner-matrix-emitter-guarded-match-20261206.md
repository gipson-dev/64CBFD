# Game owner-matrix emitter recovered and matched - 2026-12-06

`func_15109FB8` now replaces its zero-return placeholder with the complete
weighted emitter using the live owner's rebuilt matrix. The 227-word,
908-byte body has its original 272-byte frame. Semantic C emits 219 words
literally; eight expected-word and relocation guards finish the retail body.
Both complete padders and the linked production body equal the independent
retail assembly. No target slots are inserted or omitted.

Fresh production recount: **4,881 / 5,525 total (88.34%)** and
**4,208 / 4,852 Game (86.73%)**, zero address drift, 644 different.
Init remains 492/492 and Debugger 181/181. The 90% threshold is 4,973:
**92 more exact functions** are required. This checkpoint adds one function.

## Identity, ABI and recovery

- Owner: `conker/src/game/generated_1368C0.c`, retail `conker/asm/1368C0.s`.
- VA `0x15109FB8..0x1510A344`, ROM `0x137468..0x1377F4`, no alignment tail.
- ABI `void func_15109FB8(u8 *effect)`. Sole aligned ROM function-pointer
  literal: `0x22F014`, `D_8008A4E8[27]` at `0x8008A554`; no direct J/JAL caller.
- Dispatcher `func_15149264` supplies the effect pointer through that table.
  Signed callback selectors use the shared `D_80088C60`/`D_80088C64` storage.

The 16-byte payload at effect+0x28 contains owner, phase, rate and signed
update/emit selectors. `OwnerMatrixEmissionState1368C0` is shared with the
already matched constructor `func_15109ED4`; constructor field and argument
names were clarified. The complete constructor machine body and bindings,
and all nine raw/padded owner neighbors, remain fixed.

Each emission rebuilds a real `f32 matrix[4][4]` from the current owner,
selects one of six weighted segments, interpolates a point, transforms
position/start/end/reference coordinates, constructs and normalizes a random
direction, and invokes the live emitter. Its five actual
`OwnerEffectVector1368C0` unions retain the common producer/callback ABI.
Phase is reloaded after the callback. A disabled emitter still consumes whole
phase units; the live signed update selector is tested after the loop.

The initial random draw is explicitly sequenced before the live total load.
There is no floating-point operand reversal or commutativity assumption.
The remainder declaration and real x/y/z locals recover the emitted frame
and homes without unused padding variables or physical-register bindings.
Earlier 225-, 229- and 230-word screens are retained as rejected experiments.

## Eight guards and their limits

Six words at indices 47..52 reconcile the compiler's two separate address
loads with retail's common base. The exact relation is
`D_800A251C == D_800A2504 + 24`. The six-word provenance mapping is
`[49,47,48,50,52,51]`; word 53 is common. The proof preserves two ordered
arbitrary public reads, arbitrary FPR bits, the ordered multiply operands,
FP status and private memory. Only dead AT/V1 scratch states differ before
the next helper. The suite checks 196,608 low-half translation/carry cases.
Raw 27 relocation sites become 25 after the two fused address sites;
unchanged counts are not claimed for this transformation.

Two words at 185/186 fold an inverse conditional delay-copy schedule.
Raw `BC1TL -> 42` with delay `move A0,S4` becomes retail
`BC1T -> 41` with a NOP. Word 41 is the same move at common entry.
For the false outcome, annul versus NOP reaches 187 with equal state.
For the true outcome, the raw delay copy and the retail entry copy both
reach 42 with equal GPR/FPR, memory, FP state and join PC. Both boolean
outcomes are proved symbolically; **a full static word bijection is not
claimed for this inverse delay-copy folding**. Raw intermediate PC,
retired instruction count and FP-trap identity are outside the claim.

The proof has eight effective corruptions covering offset, read order,
alias, scratch lifetime, annul, condition, branch target and matrix source.
All other 219 words are literally identical. The complete previous
7,214,997-byte guard CSV prefix is preserved, with exactly eight appended
rows. Stale expected-word and relocation guards reject in both padders.

## Complete owner and metadata gates

The selected raw and padded bodies, bindings and pools reproduce under the
actual three-stage Make recipe. All nine neighbors are unchanged in both
forms. The only raw register metadata addition is the F22/F23 saved pair:
FPR mask `0x003F7FFD -> 0x00FF7FFD`; other raw pools/metadata remain fixed.
Both padders retain their existing all-zero `.reginfo`. The instruction
decoder's masks are references for the audit, not a claim that the padded
metadata contains those masks. Effective F22, unexplained F30 and GP
metadata corruptions reject for raw/generic/generated objects.

The initial metadata fixture incorrectly required unchanged raw FPR metadata,
then incorrectly required decoded masks in the padded zero section. Those
failures and their correction to instruction-qualified raw changes plus
fixed padded zeros are retained. No source or retail metadata was altered
to accommodate the incorrect assumptions.

## Fresh semantic, native and caller checks

- Guest: 520 cases, 1,560 original/raw/padded executions; all 227 words and
  six segments reached. Full return memory, GPR/FPR, HI/LO, FP state, calls
  and root accesses agree with the independent semantic contract. The
  retained matrix and five vectors are observed at every helper. Cases
  cover four rounding modes, two stack phases and live owner/table/matrix/
  phase/callback mutations. Eight quiet-NaN phase skips are guest-only.
- SDK32 native: 512 finite cases through direct and volatile function-pointer
  routes at O0/O2/O3/LTO, 4,096 executions. Every profile matches the complete
  5,426,032-byte transcript, including 616 public bytes, arguments, defined
  private matrix/vector values and FP flags at each call. Strict aliasing,
  UBSan traps and LTO type checks are enabled. Six wrong-source controls
  complete without traps and produce unequal transcripts.
- Native observers mask only private objects not yet written; they retain
  previous iteration values after definition. Actual SDK declarations,
  union storage, matrix arrays and aliased geometry/callback tables are used.
  No initialization is added to the recovered target to satisfy an observer.
- Complete original 45-word `func_15149264`: 128 scenarios/384 executions
  over original/raw/padded children. All 45 caller and 227 child words are
  reached; 112 child dispatches, 16 skips, 51 destroy and 45 release paths.
  These outcomes can overlap. Timer low-half wrap, signed selectors,
  destruction, revival and release agree. Two caller/child corruptions reject.
- Fault boundaries: 238 access-cut pairs, 194 sparse-byte pairs (150 faults),
  and 14 invalid effect/stack/selector/target pairs (all fault). Complete
  boundary machine/FP state and access/call prefixes agree for original
  versus actual padded retail bodies. The effective shifted phase-store
  control uses valid rate offset +0x30. An earlier negative accidentally
  changed the owner field and violated the provider precondition; its
  failed receipt is retained separately.
- GNU rebases: 32 actual links, eight routes across original/raw/generic/
  generated forms. Six independent global groups, the total+24 alias and
  four helpers exercise signed HI/LO carries and JAL seams. Normalized
  bound words equal retail at every route, without fixed-address guards.

Providers are bounded contracts. The complete original matrix builder,
transform, RNG, normalizer and dispatcher slots are checked against the
licensed ROM/current baseline; target tests do not emulate unrestricted
provider internals, R4300 hardware, arbitrary invalid C behavior or gameplay.
The shared SSE backend separately passes 80 known-bit checks/four modes.

## Actual Make, production and whole image

The private baseline and selected owners each run the actual three-stage
recipe. Production uses one IDO O2/g3/mips2/o32 invocation and audits all
712 object inputs. The independently assembled original substitutes only
this target into the fixed owner. Its complete link equals the independently
predicted ELF: **805 changed bytes = 707 code + 98 metadata**, no growth,
only this symbol extent changes 12->908 bytes, six symbol/string permutation
positions, zero image exclusions. All 5,948 other named functions and
189,088 protected bytes across 720 owners remain fixed. Four image corruption
controls reject. Conversion rows and layout slots remain unchanged.

Both embedded tools and an independent sibling namespace pass all six fresh
test groups before and after installation. The sibling namespace uses 372
identical files from the real sibling plus 4,229 frozen dependency fallbacks;
the real sibling's pre-existing dirty state is preserved. `make tools-check`
passes. Committed-byte audits permit reuse of these exact installed receipts;
they do not call that a second committed test run.

## Reproduction, fingerprints and continuation

Owned evidence: `conker/build/game-next-function-15109fb8-n260-private/`.
Public entry: `tools/experiments/game_owner_matrix_emitter_15109fb8_match.py`.
Fresh child runs need the prepared immutable baseline and licensed retail ROM:

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_OWNER_MATRIX_EMITTER_15109FB8_OUT="$PWD/conker/build/game-next-function-15109fb8-n260-private/new-owned-replay" \
python3 -B -m unittest tools.tests.test_game_owner_matrix_emitter_15109fb8 -v
```

Before consumer/tools HEADs: `82d690e4ab643982ef52648d4052d27f931e0efa` /
`8972265bb61ea52e62cb9ea8e983ba62cacb8f95`.

| Artifact | SHA-256 |
| --- | --- |
| Selected complete source | `201623a2b44dac258a6e0a40b541080b8549db6d6a3b95a1b6b33a8274ea4445` |
| Selected padded owner | `e747a4c0387b861eaab7597e1ee88f7ddfcecada43cfc92487ea9be2fe8b43ff` |
| Guard manifest | `9f3ec557fe46a2aa7e260e3711a4a4a0371c670fd9eb7f72b83231eb511e55b6` |
| Predicted/production ELF | `42b874c232243446e4bf10d891bee3b6e23bfeccfb7525c71595474355fe9401` |
| Actual 264-byte geometry | `58bab103ba5e166f5b578c6a8932d3c56da6e14f16411ed23cd8395d3703463c` |
| Native transcript per profile | `a173b02c6966c57566fbee1e4ef19121f8eb0ee9bf49c95e4311e7bb7b6f1786` |

All 7,653 original live inputs, 7,581 snapshot copies and 1,312 predecessor
private artifacts are verified before installation. Previous sealed banks
are retained. Graphify refresh is a scoped current-owner/task AST extraction
with retained old IDs and neighbor annotations, not a full-corpus extraction.
Tools are committed before the consumer/pin; no remote push. Claude calls: 0.

The former host path has no current Git checkout, so a current host source
audit is unavailable there. This N64 recovery does not infer host behavior;
there are no host edits/builds/launches and Release remains frozen.

Next read-only lead: **`func_1510A40C`**, same owner, 281 words, frame 328,
VA `0x1510A40C..0x1510A870`, ROM `0x1378BC..0x137D20`. Its placeholder is
unchanged and no C candidate or credit is included. Recover its complete
producer contract, callback ABI and matrix/geometry lifetimes next.
