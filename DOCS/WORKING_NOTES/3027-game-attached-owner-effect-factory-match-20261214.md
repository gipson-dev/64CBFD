# Attached owner effect factory match

Date: 2026-12-14. Consumer baseline `d7fd37dfd109a94c0a43025f3b55ea1b2b86f4c4`;
tools baseline `c11bb85cd4beba180bedb2f641aea0394a0d20fd`.

`func_150F0BEC` replaces its zero-return placeholder with the attached owner
effect factory in `conker/src/game/generated_11C2B0.c`. All **151 words /
604 bytes** match retail, VA **0x150F0BEC..0x150F0E48**, ROM
**0x11E09C..0x11E2F8**, with the original **176-byte frame**. Semantic C emits
**127 words directly**; **24 relocation-aware expected-word guards** derive
one closed scratch-register allocation cycle. No words are inserted, omitted
or added for alignment. This is a guarded match.

Fresh ordinary production recount: **4,987 / 5,527 (90.23%)** total,
**4,314 / 4,854 (88.88%)** Game, Init 492/492, Debugger 181/181. Drift is
zero; 540 functions remain different. Conversion rows and denominators stay
fixed. The active 95% threshold is 5,251: **264 further matches** are needed.

## Recovered behavior and actual caller

The recovered API is `void func_150F0BEC(struct127 *owner)`. It uses the same
shared actor type as its sole aligned direct caller, `func_15071764`. That
caller's source, `conker/src/game_981E0.c`, receives only the explicit void
prototype. Its body and entire 328-function padded owner remain unchanged.
The original caller looks up the actor, skips all emission on NULL, otherwise
calls this routine, performs the following actor operation and submits the
original ten-argument event. The return from this routine is ignored.

The root builds a 112-byte effect descriptor and 20-byte owner payload. The
descriptor copies the actor's three coordinates and the complete vector at
`D_800A5480`, fills the original flags, colours, modes, dimensions, callback
bytes and tuning fields, and consumes two integer random bits. The payload
retains the actor pointer and unique identity and creates three scaled random
floats. The existing type-1 factory receives the descriptor, NULL source,
payload size20 and original flags; on success the complete 20-byte payload is
copied into the created object's +0xA8 storage.

Exactly 109 descriptor bytes and 17 payload bytes are initialized. Descriptor
bytes +0x67/+0x6A/+0x6B and payload bytes +5/+6/+7 stay retained; the source
does not zero them. Native checks observe and transport these six bytes
without assigning fixed expected values or excluding output bytes. The
inline pair of integer RNG calls has the retail order under the pinned IDO
profile and tested native profiles. Arbitrary C compiler operand evaluation
order is not claimed.

## Register derivation, owner scope and complete image

The guard derivation maps ten scratch registers only within words88..135:
11->14->13->12->15->24->25->10->9->8->11. Every mapped read has a prior
definition, and no mapped live-in or live-out crosses this region. The three
zero-argument floating RNG calls execute their delay slots before clobbering
volatile registers. The structural induction permits arbitrary ordered
floating results, public-memory effects and ABI-conforming helper behavior;
helpers do not consume unpassed volatile registers. Seven controls reject
broken transports. Raw interrupted or caller-clobbered GPR identity is not
part of this proof. Opcodes, immediates, floating registers, branch/delay
structure, access widths, physical stack homes and all entry/exit saves stay
fixed.

Both padders agree with independent original substitution for the complete
44-function root owner. All **43 raw/padded neighbors**, **273 previous owner
guards**, pools, existing CSV bytes, compiler flags and Makefile stay fixed.
The global guard CSV receives only the 24 target rows. Its original timestamp
is retained after scope qualification; both changed C sources force their
actual owner rebuilds. The caller keeps its five-stage assembly-processor
route and all 13 existing GLOBAL_ASM providers. Two fresh caller IDO compiles
confirm identical raw/postprocessed/padded functions and pools.

Private and ordinary production Make each perform two IDO compiles: the
root's unchanged three-stage route and the caller's unchanged five-stage
route. All **1,455 objects** are audited; **1,454 other whole objects**,
including the rebuilt caller, and **5,947 other named functions** stay fixed.
The complete ELF equals an independent original-substitution link and a
byte-for-byte prediction: **612 changed bytes, 464 code and 148 metadata**,
nine closed symbol permutations, zero growth and zero exclusions. Five
predictor controls reject unrelated mutations. All **189,088 protected bytes /
720 owners** remain exact. Ordinary Make is ready with zero further compiles.

## Qualification evidence and limits

- Guest: **1,052 cases / 3,156 runs**, all 151 root words and complete 112-byte
  descriptor/20-byte payload observations. Raw memory, access order, calls and
  ordered FP/FCSR agree. Original/padded complete literal private and fault
  states agree across **581 access cuts / 1,743 runs**. All four rounding modes
  are covered. Seven semantic controls fail effectively.
- Connected helpers execute all 18 integer RNG, 25 floating RNG and 11 memcpy
  words, and 41 of the factory's 61 words. Only the actual type1/NULL-source
  factory paths are connected. The allocator is bounded. Hardware exception
  behavior, all factory paths and the allocator's original implementation are
  not newly qualified.
- Native32: **412 guest-checked vectors / 2,472 direct and indirect entries**,
  four source translation units, O0/O2-LTO/O3-LTO, SDK32, strict aliasing, UBSan,
  fatal LTO type checks and four rounding modes. Complete 4,096-byte owner,
  4,096-byte other actor and 512-byte output banks agree, including all helper
  arguments, views, globals and initialized packet bytes. All six retained
  bytes are provider-observed and transport-checked. Seven C controls fail
  explicitly in all three profiles (21 runs). Providers are bounded; private
  home writes and output aliases are qualified by guest cases only.
- Actual caller: **512 cases / 1,536 runs** execute all 31 original caller
  words with root connection, actor/NULL lookup, ignored void return and
  following ten-argument submission. Other providers remain bounded.
  Original/padded complete final states agree.
- Interfaces: **12 GNU links / four independent carry layouts**, two quiet
  SDK definition compiles and 80 effective ABI/member/offset rejections.
- Both embedded and independent tools namespaces pass **ten focused tests**,
  eight fresh roles and four fresh IDO compiles each. Fresh post-install
  complete-image and input gates reuse the cold semantic receipts explicitly.
  Shared checks pass; 11,007 unchanged helper/fixture inputs are freshly
  fingerprinted. Broad suites are reused, not claimed fresh.

Failed fixture outputs remain preserved. These include a stale owner count,
unscoped trial replacement rejected before selection, GNU function-vs-data
classification corrected using R_MIPS_26, an unused native constant, a guest
actor bank overlapping the physical stack, a missing stage-script import and
a production-plan compiler-order assumption. The overlapping bank moved to
a disjoint address with explicit overlap assertions; every affected guest,
connected, control and native check reran, followed by both cold namespaces.
These corrections did not change production C to accommodate fixture errors.
No routine Claude advisory was used for this target.

Root source SHA-256: `7162e8d30feb55c5547357e0b767d2c81d6beda1ea3d55853cec2081ce556c2b`.
Caller source SHA-256: `6d1cd6d6e581b0b553d5aebfcb34143747ccba78d9c8f0e6def11199d156f88a`.
Padded root SHA-256: `09eff3b7d1d0896bdca7a1dac085a66000a7cf39887d3235efae014e596fd2e6`.
ELF SHA-256: `c3596b7ae67844250781272b3360a0379a0bc4f3100d05435b5ccbfeddf12b65`.
Read-back private bank: `be21a7a731394dc5493dcccdeefda28320abd6abda39f87194b7de1923836c00`.

## Graph, preservation and continuation

Scoped Graphify reconciliation covers both changed C owners and 12 task AST
files, retains all 106,731 previous IDs and the 33 N327 annotations, and
classifies the caller's unchanged ASM providers separately from C definitions.
The prior fail-closed full-update receipt is explicitly reused; no full-corpus
extraction is claimed. Commit tools before the consumer and keep both local.
The root README receives only its two aggregate status rows.

The requested old-build cleanup has reclaimed approximately 17 GiB in this
continuation, plus 411,302,084 bytes by verified compression of sealed N380
outputs. Active candidates, frozen baselines and banks remain protected. All
seven formal private holds, the private N384 screen, C declaration deferrals,
27-function ASM audit and the real sibling tools checkout's 358 dirty states
remain preserved. The sampled host routine is an empty stub; host build
provenance is not established. Release, saves and host files stay frozen.
No new gameplay, rendering or hardware acceptance is claimed.

- [x] Qualify, bank, adopt and recount the attached owner effect factory.
- [ ] Continue ordinary Game matching toward 95%; retain private holds and the ASM audit.
