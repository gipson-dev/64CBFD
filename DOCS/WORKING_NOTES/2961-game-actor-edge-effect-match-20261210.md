# Actor edge-effect C match - 2026-12-10

`func_150BD740` in [`generated_E8C10.c`](../../conker/src/game/generated_E8C10.c)
now matches all **133 retail body/slot words**, frame **312**, with no alignment
tail. Complete semantic C replaces its three-word zero-return placeholder.
The raw compiler emits **133 words / frame 288**, including **89 direct bound
words**. **44 expected-word/binding rows** restore the measured private frame,
real object addresses and integer scheduling. No words are inserted or omitted.
There are no padding locals, register hints or new compiler profiles. Every FP
operation, FP register operand and instruction position stays fixed; FP stack
address immediates receive only the independently measured object mapping.
Raw C word identity and complete raw physical stack identity are not claimed.

Fresh production is **4,930 / 5,527 (89.20%)**, Game **4,257 / 4,854 (87.70%)**,
Init **492 / 492**, Debugger **181 / 181**, zero drift and **597** still different.
The current 90% threshold is **4,975**, leaving **45 accepted matches**. The final
**27 absolute-C symbols / progress-span inventory audit**, quaternion hold and
inherited-SP-4 deferral remain open. Only this helper receives new credit.

## Behavior and recovered interface

The minimum root interface is **void(u8 *, u8, s32)**. It returns immediately
for a NULL actor or a NULL actor matrix pointer at **0x1D4**. The third incoming
word is homed by retail and otherwise unused; the source preserves that lane
as `unusedMode`. The byte flag is reloaded for both final submissions.

The three existing point arrays, **D_8009FF40**, **D_8009FF70** and **D_8009FFA0**,
each contain four three-float points. Their complete **144 bytes** are captured
from allocated frozen ELF data. For each of four iterations, the routine calls
`func_15143134` for the first, second and third point set in that order. It
reloads the actor's matrix pointer before every call. All twelve transformed
points occupy real local arrays with a 12-byte element stride.

The first direction is third[2] minus second[2]. A random float then supplies
the sample count **random * 6.0f + 14.0f**. The first line submission connects
first[2] to first[3]. The second direction is third[3] minus second[3], and a
second random draw supplies the same count expression before connecting
first[3] to first[0]. Both calls use selector **13**, zero auxiliary arguments,
the corresponding direction address and the live byte flag. The final source
names the floating value `sampleCount` and describes the unused incoming lane.

The full-ROM census finds one direct caller, the **43-word func_15171BF4**, and
no unowned literal JALs or aligned pointer literals. Its existing declaration
agrees with the recovered three-argument API; its call delay slot supplies
unusedMode=1. The following shared integer epilogue consumes neither V0 nor F0.
This static caller audit does not claim execution of that parent in the new
tests; computed callers are not excluded.

The three direct providers are already retail-exact and remain unchanged:
the **98-word point-transform wrapper**, **25-word float RNG wrapper** and
**130-word line dispatcher**. The actual 28-entry **D_8008AA00** table,
**VA8008AA00 / ROM22F4C0**, selects the unchanged **122-word func_150BD954** at
index 13. Its incoming direction pointer is loaded once, at original word 46;
the three float components are read at words **47 / 53 / 56**, offsets **0 / 4 / 8**.
The table and its assembly source are checked against the ROM and frozen ELF.

## Real private objects and normalization

The private arrays and two direction objects have the following measured homes:

| Object | Raw entry-relative address | Retail entry-relative address |
| --- | ---: | ---: |
| First four-point array | -48 | -48 |
| Second four-point array | -96 | -96 |
| Third four-point array | -144 | -144 |
| First direction | -168 | -172 |
| Second direction | -156 | -160 |
| Saved RA | -204 | -228 |

The checked stream expands the frame by **24 bytes**. Array addressing and
incoming homes move by 24 in SP-relative encodings, preserving the arrays'
absolute entry-relative addresses. Direction encodings move by 20, restoring
their separate four-byte displacement. Saved-register slots retain their
retail SP offsets. All saved-register lifetimes and all real object values are
qualified at their call boundaries. The extra original reservation does not
establish additional original C declarations; no dummy locals were added.

Both whole-owner padders equal an independent original-assembly substitution,
SHA256 **241a86f8b4528579b260932c5e7b7afa024ea95509934ce6be509abb8198255b**.
All **eight neighbors**, **42 previous guards** and pools stay unchanged.
The raw section audit accounts for every text byte, zero gap, relocation,
named and unnamed symbol, string, object/section header and register-mask
field. The raw object has zero/eight gap bytes before/after compilation;
these are accounted alignment bytes, not extra target instructions. No pools
or sections are added. GPR-mask changes follow actual operands; FP masks stay fixed.

## Focused qualification and its limits

- **Guest:** 552 cases / 1,656 executions cover all 133 retail words. Original
  and normalized complete states and access traces agree. Raw C agrees on
  defined public state and all five private object values, using the explicit
  direction address mapping. Tests observe all twelve point inputs/outputs,
  matrix reloads, both mixed-float 12-lane calls, flags, NULL gates, zero/sign
  cases, provider changes and output views retained during the parent lifetime.
- **Native:** 282 cases at each of O0/O2/O3, 846 executions, in separate SDK32
  root/caller units with strict aliasing, LTO and trapping UBSan. Point arrays
  and the actor pointer field are real typed objects. Retained output views are
  used only while the root's objects are alive. Physical stack identity is not
  a portable C assertion.
- **Actual line calls:** 122 cases / 366 executions enter the original line
  dispatcher **720 times** and observe **1,602 bounded callback entries**.
  All 15 callback lanes and both escaped vectors are checked at every line
  return. NULL callbacks, table changes, vector mutations and early stops pass.
  All 133 root words and 129 reachable dispatcher words execute. Dispatcher
  word 52 remains preserved and structurally unreachable. Original/normalized
  complete connected states agree; raw values use the explicit address mapping.
- **Semantic controls:** 19 ordinary, defined C changes compile and fail
  explicit checks. They cover input sets, delta signs/indices, counts,
  endpoints, selector, flags, direction selection and caching the live matrix.
  A first wrong-direction mutation was rejected by unused-variable warnings;
  it was not credited. The accepted conditional mutation uses both initialized
  objects and fails an actual observed value check.
- **ABI:** eight SDK layout pins and 12 effective type/layout/arity rejects
  under IDO and native32. The actual caller contract, unused lane, low-byte
  flag loads, mixed-float line ABI and constructor direction loads are pinned.
- **Objects:** 264 guard controls through both padders, 20 actual GNU links,
  four independent layouts, six symbols and signed HI/LO carry seams. There
  are 125 access-cut pairs, maximum 81 accesses, with complete original/final
  prefix state and instruction/delay identity. Portable C fault ordering and
  hardware/gameplay acceptance are not claimed.

The transform, RNG and final constructor callbacks are explicit bounded
contracts in these new behavior suites. The original constructor, caller and
handwritten 18-word RNG core are captured, unchanged and uncredited; their
transitive matrix/resource/hardware subtrees are not claimed as newly executed.
Earlier partial fixture attempts are retained. The corrected fixture observes
one constructor pointer load and three component loads; it does not invent
three incoming pointer loads. The final naming/comment change preserves all
nine raw function payloads, all bindings and both complete padded owners.

## Whole image and repeatability

Actual isolated Make, an independent **1,454-input original-substitution link**
and the literal whole-ELF predictor agree. **476 changed bytes = 454 code + 22
accounted metadata bytes**, including four exact symbol permutations. There
are zero exclusions or growth. All **1,454 other objects**, **5,947 other named
functions**, conversion rows, addresses and protected **189,088 bytes / 720 owners**
stay fixed. Production reproduces SHA256:

`2bd6acd4254343aadb508cbba75a2c48f079ce0422238c1b3f3dfebfdfde44c2`

The public task contains **16 canonical-LF files / nine tests**. Fresh embedded
and owned second-tools namespace suites run before and after adoption. They
recompile the full owner and repeat section, ABI/table, guest/native, semantic
control, actual-line, guard, relocation and access-cut gates. The image
predictor is recomputed; actual Make and the independent link are explicit
pinned receipt reuse. Both shared 32-check smokes pass; **10,191** unchanged
helper/fixture fingerprints are fresh. Prior broader unchanged suites are
explicitly reused.

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_ACTOR_EDGE_EFFECT_150BD740_OUT="$PWD/conker/build/game-next-function-150bd740-n319-private/new-replay" \
python3 -B -m unittest tools.tests.test_game_actor_edge_effect_150bd740_match -v
```

The private readback bank contains **446 members**, SHA256
**7c16a4b5786f9fbee240ade6e01f679ab2de0b3588d8e22fb2f13d65e8a9eac6**.
Later banks retain production, namespace, graph and commit evidence. Preserve
baselines, selected candidates, original captures, recovery banks, ROM and saves.
The real tools sibling's HEAD, dirty status and 358 protected hashes remain
unchanged. No host build, launch or Release change occurs. Commit tools before
the consumer pin, without pushing. README receives aggregate rows only;
Graphify reconciliation retains all earlier IDs and annotations and is scoped.

Continue with untouched **func_150AEEB0** in `generated_DC360`. It remains
uncredited until its own complete qualification and production gates pass.
Keep the 90% goal and final symbol/span inventory audit open.
