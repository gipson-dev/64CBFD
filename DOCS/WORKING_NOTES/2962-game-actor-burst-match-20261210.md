# Actor burst C match - 2026-12-10

`func_150AEEB0` in [`generated_DC360.c`](../../conker/src/game/generated_DC360.c)
now matches all **196 body/slot words**, frame **288**, with no alignment tail.
Complete semantic C replaces its zero-return placeholder. The unchanged O2/g3
compiler profile emits **196 words / frame 304**, including **124 direct bound
words**. **72 checked word/binding rows** normalize the private frame, actual
packet homes, byte-angle/register allocation and integer/FP scheduling. No
instructions are inserted or omitted; there are no padding locals, register
hints or new profiles. Raw word identity and raw physical stack identity are
not claimed. FP temporary registers and a commutative addition order differ in
the raw stream; the normalized stream preserves every original word.

Fresh production is **4,931 / 5,527 (89.22%)**, Game **4,258 / 4,854 (87.72%)**,
Init **492 / 492**, Debugger **181 / 181**, zero address drift and **596** still
different. The current 90% threshold is **4,975**, leaving **44 accepted matches**.
The final **27 absolute-C symbols / progress-span inventory audit**, quaternion
hold and inherited-SP-4 deferral remain open. Only the recovered root earns
new matching credit.

## Recovered behavior and interfaces

The minimum API is **void(u8 *actor, u8 flags)**. A NULL actor returns without
submitting an effect. For a non-NULL actor, three real packets are initialized
once and retained across calls: a **28-byte request**, **32-byte payload** and
**32-byte render record**. Unknown fields retain offset names and unwritten
members remain unwritten. The source comments distinguish initial defaults,
the one-time alpha snapshot and positions reloaded inside the loop.

The render defaults are 0, 1, 0x160600, 3, 16, 128 and 32 in the seven word
fields, followed by bytes 0 and 9. Request active/mode begin at 1. The payload
begins with kind 8, flags 40 and terminal byte 255. Alpha snapshots the actor's
u32 at 0x184 as **255 - ((value >> 5) << 6)**, with 32-bit unsigned wrapping
and final byte narrowing.

Each attempt draws a wrapped byte yaw and pitch **(-40 - (random_u32 % 21))**.
Four `func_151423D8` calls evaluate pitch, pitch-64, yaw and yaw-64 as byte
angles. A float draw gives speed **random * 5 + 10**. Request X/Z are the live
actor coordinates at 0x14/0x1C plus **100 * yawCos/yawSin**; Y uses a second
float draw times 15 plus the live actor Y at 0x18. The request count is
**random_u32 % 7 + 3**, lifetime **random_u32 % 26 + 35**, payload field00
**random * 6 + 2**, and field10 **random + 1**. Velocity is
**(speed * pitchSin) * yawCos**, **(-speed) * pitchCos**, and
**(speed * pitchSin) * yawSin**, preserving the negation before multiplication.

The 15-lane factory call receives the three packet addresses, active=1,
selector=3, the byte flag and the remaining zero arguments. It is attempted
at most **30 times**, stops at the first NULL result, and decrements the
remaining counter on both success and failure. Packet defaults are not reset
between iterations; called services may modify the live objects.

The full-ROM census finds **two direct callers**, the 11-word
`func_1506F17C` and 43-word `func_15171BF4`, no unowned literal JALs and no
aligned pointer literals. Computed callers are not excluded. Both callers
ignore the root's result. The latter already declares void(u8*,u8), and its
0x13/0x23 actor cases call this root before the five-lane sound submission.
The former forwards D_800D154C and flag 255 but previously used an implicit
declaration. Its source now has the same local prototype and an explicit
byte view of the actor pointer.

The caller fix was qualified through its actual **five-stage asm-processor /
IDO / post-processor / padder / assembler** recipe. All **328 raw owner
functions**, words, relocations, pools, register masks and options stay fixed.
Only raw .mdebug changes; the complete padded caller object stays byte exact,
SHA256 **dc97c6f620ef25f76c267f2c8e7b736fdc8ab6672641a651bad0cfbf067fe294**.
The first caller probe expected a three-stage generated recipe and stopped at
the dry-run assertion. The corrected probe executes the actual five stages.

The four direct providers remain unchanged and already exact: 18-word integer
RNG, 27-word byte-angle helper, 25-word float RNG and 70-word factory. The
existing 11-word memcpy is likewise captured from the original ROM and frozen
ELF. Their bodies receive no additional credit. The factory sets request
active=1, calls its 11-lane allocator, returns NULL on failure, and on success
copies 32 payload bytes and the complete 32-byte render record.

## Real objects, normalization and owner audit

| Object | Raw entry-relative home | Retail entry-relative home |
| --- | ---: | ---: |
| Request | -28 | -28 |
| Payload | -60 | -60 |
| Render | -92 | -100 |
| Saved RA | -148 | -132 |

Both streams save and restore all six FPR pairs in the same instruction
positions and SP slots. Their entry-relative save locations differ with the
frame. Guest checks exercise complete saved GPR/FPR lifetimes, live byte-flag
reloads and the explicit packet-home mapping. The raw signed-16 yaw staging
is qualified for IDO/native32 two's-complement narrowing before its low-byte
mask, including full 32-bit RNG results.

Both whole-owner padders equal an independent original-assembly substitution,
SHA256 **2a67c73e4c5ba84190560333354e6e3b4b7cc685293826d49ea24c14cf9b8406**.
The other owner function and all previous guards/pools stay unchanged; this
owner previously had zero guards. Every raw text byte, zero gap, symbol,
string, header, relocation and register-mask field is accounted. The raw
alignment gaps are eight/four bytes before/after recovery. The only added
section is .rel.text, exactly **13 JAL26 entries** for the recovered calls.
No pools or tables are added. FP mask companion bits are recorded as
conservative allocation metadata rather than executed operands.

## Qualification and limits

- **Guest:** 622 cases / 1,866 executions, 15,267 bounded factory entries.
  All 193 reachable root words execute; the three fixed nonzero-divisor
  BREAK-7 words at indices 73/119/128 remain preserved and unreachable.
  Original and normalized complete state/access traces agree. Raw C agrees
  on defined public and persistent packet values with explicit address mapping.
  Tests include all 256 flags, full-word RNG values, signed zero, NULL actor,
  first/middle/last failures, the 30-attempt cap, live coordinate mutations,
  snapshot alpha and default mutations retained across attempts.
- **Native:** 437 cases at each of O0/O2/O3, **1,311 executions**, separate
  SDK32 root/caller units, strict aliasing, LTO and trapping UBSan. Actor
  coordinates/scale and all packets are real typed objects. All 15 factory
  lanes and 26 defined scalar/flag observations per packet pass. Callback
  packet views are used only while the root's objects are alive. Unwritten
  fields, padding and private physical stack addresses are not C assertions.
- **Actual callers and factory:** 146 cases / 438 executions run both original
  callers through this root, the original **70-word factory** and **11-word
  memcpy**. There are **6,912 actual factory entries / 6,588 copy entries**.
  All 70 factory, 11 memcpy and 11 short-caller words execute; 31 words of the
  43-word dispatcher cover the relevant root cases. Allocator/sound lanes,
  packet mutations before copying, NULL allocation and success-only output
  stores pass. Original/normalized complete connected states agree. Raw
  output comparison excludes the two copied render-padding residue bytes
  whose physical seed home differs; defined output remains qualified.
- **Controls:** 22 ordinary defined C changes compile and fail explicit
  checks for loop cap/stop, defaults, angles, scales, count/lifetime, velocity
  sign, selector, flags and unwanted reinitialization. No signal-only or
  invalid-memory result is credited. There are **33 SDK layout pins** and
  **14 effective ABI/type/layout/arity rejects** under IDO and native32.
- **Objects:** 432 guard-control runs across both padders, **20 GNU links**,
  four independent layouts and four symbols. This root uses JAL26 relocations,
  not HI/LO carry relocations. There are **234 access-cut pairs**, maximum 124
  accesses, with complete original/normalized prefix and instruction/delay
  identity. This does not establish portable C fault ordering.

RNG, sine, allocator and sound remain explicit bounded contracts in the new
behavior suites. Their full transitive/hardware/gameplay behavior, NaN payload
selection and FCSR exception state are not newly qualified. Initial private
fixture failures are retained: the inherited oracle lacked NEG.S support and
the first reference omitted the incoming flag home. The focused oracle now
models the emitted sign-bit negation and records the actual saved argument.

## Whole image, reproducibility and continuation

Actual isolated Make runs **two IDO compilations**, the root's three stages
and the caller's five. Its complete image equals a separate **1,454-input
original-substitution link** and the literal whole-ELF predictor:
**611 changed bytes = 609 code + two metadata bytes**, no symbol permutation,
growth or exclusion. All **5,947 other named functions**, **1,454 other object
files**, 189,088 protected data bytes across 720 owners, conversion rows and
the denominator stay fixed. The rebuilt caller object is included in this
audit and remains identical. Production is independently rebuilt and all
**13,878 frozen build inputs** are rehashed; exactly the two sources, ledger,
root owner object and ELF change.

The final ELF SHA256 is
**388eb27edbab96b0a170a18870ced7ff67f4da87d755cbb47a970f4a2b84cf85**.
The independently read-back private bank is `private-qualification-v31.zip`,
SHA256 **f42fb88ed7c8433563e999ccbdf2a37cc513359973b4a5789848973d5d8de459**.

Sixteen public task files expose nine focused tests:
`python3 -B -m unittest tools.tests.test_game_actor_burst_150aeeb0_match -v`.
Use a fresh owned child of the retained private task for each replay. Both the
embedded tools and an independently prepared sibling overlay pass all nine
tests before and after installation. The dirty real tools sibling is preserved.
Actual Make/reference-link receipts are explicitly reused; the full-image
predictor and focused checks run afresh. Both shared 32-smoke checks pass and
**10,207** unchanged helper/fixture fingerprints are refreshed. Unchanged broad
suites are receipt reuse, not fresh executions.

The initial public setup referenced a predecessor's task seal and ran zero
tests. Its files and failure log are retained in the publication bank. The
repair changes only the fingerprint helper's seal pointer and its manifest
digest in both owned copies, uses `task-seal-v36.json`, and fresh v37 replay
directories. Candidate and private qualification bytes are unchanged.

Graph reconciliation retains all **99,877 prior IDs**, preserves neighbor
annotations, updates both changed source files and adds this task's AST and
note. Ordinary updates that would drop corpus nodes are recorded rather than
forced. Final graph counts and old-ID retention are in the scoped receipt.
Tools are committed before the consumer's exact pin. No push, host build,
Release change, save/ROM modification or dependency upgrade is part of this work.

Next inspect **func_150B0094**, generated_DC6B0.c, **139 words / frame 208**,
VA150B0094..150B02C0 / ROM0DD544..0DD770. Its original body/slot and complete
zero-return placeholder are captured and remain uncredited. The external
effect-helper trio is now exact (Notes 2962/2961/2342); caller func_150265CC
and the wider Game queues remain open. Old-build cleanup retires only verified
redundant or banked copies, retaining candidates, originals, frozen baselines,
banks, real saves and private inputs.
