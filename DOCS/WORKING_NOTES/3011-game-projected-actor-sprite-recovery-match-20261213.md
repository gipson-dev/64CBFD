# Game projected actor sprite recovery and match

Verified: 2026-12-13. Target `func_1502C408`, VA `0x1502C408..0x1502C608`,
ROM `0x598B8..0x59AB8`, owner `generated_58F80`.
The recovered minimum API is `Gfx *(Gfx *commands, s32 slot)`.

The old zero-return placeholder is replaced with the complete semantic
projected actor sprite renderer. Local actor fields have recovered names;
the shared Source, Descriptor and Packet views are literally compatible with
the existing helper owner. The same owner's forward declaration now describes
the two arguments and returned cursor. No shared header or compiler profile
changes. All 37 neighboring bodies, including the EA98 assembly body, remain
unchanged. This is a guarded compiled-C recovery, not a natural unguarded match.

## Behavior and real caller

The global enable byte gates the routine before actor access. The actor table
uses a 0x32C stride. Alpha at +7, unsigned width at +0x122 and signed frame at
+0x60 are loaded before the zero-alpha return. Cached extents are width times
19, or times 15 for active word 3. The definition-byte helper caps values at
70 or above to index 11. The routine emits the opening display list and pipe
sync, then calls the original nine-argument packet preparation interface.

After preparation, x/y/z are reloaded from actor +0x14/+0x18/+0x1C, allowing
callback effects on position while retaining the earlier width/alpha/extents.
Y includes half the cached width. Retail truncates each float to a signed
word before retaining the low halfword; explicit `(s16)(s32)` conversions
preserve this behavior for finite coordinates outside signed-halfword range.
The renderer sets both extents, alpha and zero flip flags, passes the packet
to the projector, appends the closing display list at its returned cursor,
and returns the advanced cursor.

The single actual aligned JAL is ROM `0x59130`, VA `0x1502BC80`. The complete
173-word, 72-byte-frame parent `func_1502BAD0` is ROM-pinned. Its authentic
10-word state/argument/JAL/delay/return window forwards root V0 into S2 and
reaches `0x1502BCB8`; JAL return is `0x1502BC88`. All 25 ordinary caller slots,
four unused incoming A2 values and both stack phases are tested. This proves
the minimum two-argument interface and consumed result, not all original
unused formals or execution of the complete parent.

## Packet and helper boundaries

The 20-byte packet starts at SP+0x6C in original and raw compiled bodies.
It contains three signed coordinates, two extents, alpha, animation bytes,
flip flags, two padding bytes and the descriptor pointer at +16.
Bytes 11, 12, 14 and 15 are not initialized by the root or descriptor helper.
Production C does not invent initialization for them.

Five complete original helper images are independently pinned to both ROM
and the frozen production ELF, then executed in the guest oracle: C3BC
(19 words), 94F70 (30), 95060 (29), 9563C (73), and 95760 (84).
Preparation returns a signed 32-bit cursor through its actual API; the asset
table contains pointers, not scalar texture IDs. Descriptor copying preserves
the live store/read sequence when Source aliases Descriptor. Signed frame
selection addresses the centered frame table. Projection preserves the exact
IEEE single-precision expression order and live view/frame reloads.
The complex 950D4 emitter, A7A00 transform and 95A90 drawing implementation
remain explicitly opaque leaves with bounded effects and return contracts.

Native checks compile the actual root, index helper and projector/renderer
C fragments. Native preparation/descriptor logic is an explicitly typed
contract provider with a canonical big-endian alias codec. Its fixture seeds
only packet bytes 11/12/14/15, then compares all 20 defined packet bytes at
render/draw boundaries. It does not read native preinitialization bytes or
claim physical stack identity. Guest checks independently compare all 20
bytes even before the first helper. No public-output or observed-packet masks.

## Compiled match and private layout limits

The unchanged default O2/g3/mips2/o32 profile emits 118 raw words in the
retail 128-byte frame. The complete original slot is 128 words. Seventy-nine
new expected-word/relocation rows preserve all 2,001 previous owner rows,
for 2,080 applicable rows. Thirty-nine raw words remain untouched; 20 bound
words agree at the same ordinal and 40 under the audited instruction map.

Twelve inserted retail words at indices 27,48,50,52,54,56,58,60,62,64,79,81
and two omitted compiler MFC1 latency NOPs at raw indices 83/96 account for
the ten-word body difference. There is no slot growth or retired placeholder
guard. The opening seven words, saved-register homes, packet SP+0x6C and
epilogue match. Other private scalar homes and lifetimes differ. Retail has
38 private SP memory instructions versus 28 raw, adding ten private accesses.
This normalization is not described as pure independent register scheduling.
Raw physical private aliases or complete raw fault-state identity are not
claimed. Original/fitted literal-state comparisons qualify the fitted binary.

The actual five-stage Make recipe retains both ASM-processor stages, one
IDO invocation, `jtbl_80096DF8_game`, and GNU assembly. All 38 owner functions,
37 neighbors, bindings and pools are audited. Both padders equal an
independent whole-owner original substitution. The generic padder's 11
missing jlabel exports are separately audited; the actual generated recipe
preserves all 11. Sixteen GNU links exercise eight external bindings and 13
relocations at true offsets/carry boundaries. All 160 stale expected/binding
checks reject. Three replacement/stale-stub controls, 48 insertion controls,
four missing-omission overflow checks, two extra-omission controls and two
extra-insertion overflow checks are effective.

## Validation and installed evidence

- Independent byte model: 277 cases / 554 original-and-raw runs, all 256 width
  and definition bytes, signed frame boundaries, Source/Descriptor aliasing,
  cached dimensions, post-callback positions, helper arguments, all 28,536
  public bytes at every boundary, all packet bytes, cursor and saved ABI.
  Ordinary fixtures visit 126/128 retail words; the two remaining words are
  negative-width rounding unreachable from the unsigned width source.
- Symbolic proof: 277 bounded paths / 554 runs, independent scalar and finite
  signed-word-convertible float expressions, five original helpers, exact
  IEEE order, explicit word truncation before low-halfword extraction.
  Addresses, topology and frame/definition selection remain concrete.
- Whole-owner SDK32: 43 pins, two quiet positive compiles, 86 bad-pin and 16
  bad-API rejections. The SDK wrapper alone reproduces an old implicit-int
  declaration and suppresses unused locals in unchanged legacy bodies.
- Authentic caller: 126 cases / 378 original, raw and fitted runs, including
  parent frame, returned-cursor forwarding, public memory and saved ABI.
- Native SDK32: 277 vectors / 2,493 calls across O0, O2 LTO and O3 LTO, four
  typed translation units, strict aliasing, UBSan plus float-cast-overflow
  traps, fatal LTO mismatch, canaries and explicit codecs. All 11 defined-C
  negative controls reject. Shared read-only vector loading avoids embedding
  repeated large binary data. The fixture boundary above remains explicit.
- Literal binary: 724 actual instruction-memory access cuts, 112 private
  cursor/table aliases (102 returns / 10 assertion outcomes) and two bounded
  emitter cursor-alias cases. Across these cases all 128 original instructions
  are visited. Complete original/fitted states agree. Private corrupted-RA
  assertion outcomes are retained rather than presented as successful calls.
  No raw private-fault, native physical-alias, FCSR/hardware/gameplay claim.

The 16-file `game_projected_actor_sprite_1502c408_match` family has eight
tests and 11 real cold qualification roles in each namespace before and after
installation. The independent overlay owns
2,972 copies of
identical real-sibling files and 8,011
frozen dependency links. All 358 unrelated sibling dirty states are preserved.
Shared checks pass in both namespaces, with
10,810
unchanged helpers/fixtures freshly fingerprinted; unchanged broad suites are
explicitly reused. Zero Claude model calls were needed.

The required ordinary AST-only Graphify update refused a shrink from 105,113
to 32,726 nodes and left the prior graph hash unchanged. The checkpoint's
scoped refresh covers the 37 current C definitions, unchanged ASM reference
and 15 task Python AST files, retains all 105,113 old IDs and all 33 N327
annotations, and validates current source locations before publication. This
is scoped AST reconciliation, not a full-corpus re-extraction. Existing
Graphify version/scan/legacy-edge warnings are preserved in its receipt.

Actual private Make, independent original substitution and complete image
prediction agree: 397 changed bytes, including
395 code and 2 symbol-size
metadata; zero growth, permutations or exclusions. All 1,455 objects, the
other 1,454 whole objects, 5,947 other functions and 189,088 protected bytes
across 720 owners are audited. Ordinary production Make runs all 705 planned
compiler invocations in 501.09 seconds, matches the entire
prediction, preserves conversion rows and leaves zero ready compiler jobs.
Existing duplicate-recipe warnings are retained in the Make logs; the full
build is not described as warning-free.

Selected C SHA-256: `3d4af92ccb44df5b76169420ef1df9d1b9cfe1f29764eded07e2787ca11216ca`.
Padded owner SHA-256: `d892d54d6491aee3692c98f686f8567683819c590e27bcd6b7e623b2a816744f`.
Production ELF SHA-256: `7899a194da57d345f2930fb1fe6adea7ee97c08524e6f1c729ba82f94136a9f4`.
Pre-install read-back bank `private-bank-v35.zip`:
`d9e925b48064231d39673ffc002a714cbfe52c0c2784994bf32966737d4fc187`. Frozen baselines, failed probes, compiler stages,
contexts and replay outputs are retained. The private preprocessed source
differs only in the expected first `#line` path.

Fresh totals: **4,972 / 5,527 (89.96%)**, Game **4,299 / 4,854 (88.57%)**,
Init 492/492, Debugger 181/181, zero drift and 555 still different. Three more
matches reach intermediate 90%; 279 reach active 95% (5,251). The sampled
host target is an empty stub with no established active-build provenance;
host files, frozen Release and saves are untouched. N330/N332/N339/N344 remain
private and uncredited, and the final 27 ASM boundary audit remains open.
Root README changes are only its two aggregate progress rows.

## Continue the wider goal

- [x] Qualify, bank, adopt and recount `func_1502C408`.
- [ ] Query and qualify the next ordinary Game function from this checkpoint.
- [ ] Continue the private holds and original ASM boundary audit.

Next-function candidates receive no credit before all acceptance gates pass.
