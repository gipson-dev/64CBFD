# Radial sprite callback guarded match - 2026-12-11

`func_151B9964` now matches its complete **163-word / 112-byte-frame** retail
routine. Its semantic C emits **110 words directly**; **53 relocation-aware,
expected-word guards** recover the checked scalar roles and instruction
schedule. There are no inserted or omitted instructions and no alignment tail.

The fresh production recount is **4,947 / 5,527 (89.51%)** total, Game
**4,274 / 4,854 (88.05%)**, Init 492/492 and Debugger 181/181. Address drift
is zero; 580 converted functions remain different. The current threshold is
4,975 exact functions, so **28 more** reach 90%. Conversion rows are unchanged.
This supersedes the private source/interface boundary in
[Note 2984](2984-game-radial-sprite-callback-private-recovery-and-build-cleanup-20261211.md).

## Recovered behavior and actual callback API

The owner is `conker/src/game/generated_1E6B40.c`, with original assembly in
`conker/asm/1E6B40.s`. VA `151B9964..151B9BF0` corresponds to ROM
`1E6E14..1E70A0`. The original complete routine SHA-256 is
`d8a61c7a511c1c551fc63a9371fe72a0ca90f1b712291e4a8a7795651fc28b8d`.

The routine is index 0 in the 22-entry `D_8008C9C8` table. The existing caller's
`SpriteFrameState` typedef is copied verbatim into this independent C owner;
the public callback is `void func_151B9964(SpriteFrameState *base)`, then decodes
the compact 64-byte sprite prefix. No shared header, caller, table or compiler
profile is changed. SDK checks pin the actual 184-byte callback view, compact
record fields and provider declarations. A separately compiled caller invokes
the real typed registry, with fatal LTO type-mismatch diagnostics.

Mode 1 advances the angle byte by six ticks, decays signed radius by float
`0x3F7D70A4` (0.99), and computes width/height with the two byte-angle trig
providers, a captured decayed radius, `+3.0f` and separate `0x3EAAAAAB` factors.
Other modes shrink dimensions toward the signed upper half of the packed
settings using defined unsigned word subtraction and signed clamping.

Contact with the signed packed ground height clears remaining time. Mode 0
submits particles when the first RNG low byte is below 64 and sound when the
second is below 15; sound still advances the third RNG. Ground is captured
across these calls, while coordinates, view and owner are reread afterward.
Descending sprites less than 64 units above the ground update alpha to four
times the positive distance. The private homes retain angle at `SP+4F`, mode
at `SP+50`, ground at `SP+5A`, and float radius at `SP+5C`.

## Guard derivation and qualified boundaries

The selected source is private `candidate-v72.c`, SHA-256
`bbb05a151121fc18d15c23c9b5f37f80078b9cef89b2d40a1f3e2970dc6663f0`.
Its raw function payload SHA-256 is
`386593c0f8c25592e800fbb100c0c4883e1ab3a434471a94510b2d0540d43792`.
The derivation pins that payload before applying a bijective 163-word schedule,
closed GPR role changes, equivalent low-byte argument preparation, a common
packed-word copy, and independent field/private-byte scheduling. It adjusts
one branch displacement and one equality operand order. The early radius load
is disjoint from the angle-byte store; the packed-settings load is disjoint
from the height store. All 15 floating arithmetic words retain their order and
operands; all seven external calls retain their positions and named bindings.

The old guard CSV is preserved byte-for-byte and exactly 53 derived rows are
appended. Both padders independently reject every stale expected word and a
stale named binding. Corrupted replacements and placeholder inputs are also
effective controls. The complete normalized owner equals an independent
substitution of original assembly, including every relocation and pool; the
other three complete functions remain unchanged. Sixteen real GNU rebased
links cover all nine named bindings and signed HI/LO carries.

## Verification and production image

- SDK: 41 layout/type pins and 100 effective incompatible IDO/native rejects.
- Native: 1,361 independent cases at O0/O2/O3, UBSan, strict aliasing and LTO
  at O2/O3. Eight wrong C bodies and two wrong typed dispatchers fail.
- Guest: 1,361 cases / 4,083 executions across original, raw C and normalized
  streams. Public bytes/calls/observations agree; normalized CPU, memory,
  private stack, trace and register states are identical. All 92 sampled
  access-prefix cuts fire and agree. A publicly invisible private-home defect
  and an unreachable-word mutation are effective separate controls. 162 of
  163 original words are reached; duplicate word 65 remains literally pinned.
- Caller: 108 cases / 324 executions through the complete original 195-word
  parent. 126 parent words are reached, with 36 callback calls and 68
  retirements. Wrong registration and forwarded-record controls fail.
- Both tool namespaces: six fresh focused tests before adoption and six after
  adoption, using separate owned outputs. The dirty real sibling is preserved
  and checked through an independent overlay. Unchanged broad receipts are
  reused only after exact dependency fingerprints; they are not fresh suites.
- Actual private Make and independent original-substitution link agree with
  a complete image prediction. Production runs the normal 704-IDOs dependency
  plan with no force-old overrides; the ready build needs zero additional
  IDOs. Every one of the 1,455 recorded objects is audited; the other 1,454
  remain whole-byte identical, and 5,947 other named functions keep their
  bodies, addresses and extents. Protected data is exact across 189,088 bytes
  and 720 owners. Five image-corruption controls fail; image exclusions are zero.

The entire ELF change is 568 bytes: 499 code bytes in the declared routine and
69 explicitly predicted symbol/string-table metadata bytes, including eight
symbol permutations. ELF length stays fixed. Production ELF SHA-256 is
`dd1b19e4b43fca7188a6fe6b4e046e29550a475cdfc6f146b146bdd7264432b6`;
padded owner SHA-256 is
`d0786f19f43ff6241bdbb8c56239e96f62f701c12f795d147cc3ef501774465c`.

Receipts and the independently read-back private bank are in
`conker/build/game-next-function-151b9964-n341-private`. Input and sibling
audits protect frozen banks, all earlier failed probes and the real tools
sibling's 358 dirty states. The earlier 101.6 MB closed-build retirement is
already documented in Note 2984; this adoption does not claim another cleanup.

This is instruction/ABI/model and linked-image evidence. It does not establish
hardware FCSR behavior, deep provider execution, full-parent branch coverage,
or gameplay acceptance. A fresh read-only `64CBFDOGL` applicability audit finds
this callback still a scene stub; its configuration reads ROM words rather
than this decomp C owner. The sibling is not a current Git checkout, and no
active host integration follows automatically. Host Release and saves remain
untouched. No additional Claude call was
needed after the one bounded advisory documented in Note 2984.

Graphify is queried before source work. Publication uses the final scoped
retention receipt, preserving all old IDs and 33 N327 annotations; it is not a
full-corpus extraction claim. Tools are committed before the consumer pin.
No push is performed. N339/N332/N330 remain private and uncredited, and the
final27 assembly inventory stays closed. The next ordinary target is
`func_151B9408` in `generated_1E6260.c`: its original 150-word routine builds a
scaled matrix, transforms a point and updates actor/attached geometry. Its
Graphify query and complete assembly were inspected, but it has no private
candidate or new matching credit yet. The 90% goal remains active.
