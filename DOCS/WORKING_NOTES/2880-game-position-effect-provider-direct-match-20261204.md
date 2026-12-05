# Game position-effect provider direct match - 2026-12-04

`func_151BF0C8` is recovered from its typed zero-return placeholder as a
complete `void(struct17 *)` effect submission routine in
`conker/src/game/generated_1E73B0.c`. All **158 retail words and 22 relocation
bindings emit directly from C**, with the original **200-byte frame** and
zero target guards, insertions or omissions. VA `151BF0C8..151BF340`,
prepared ROM `1EC578..1EC7F0`.

The fresh production recount advances to **4,855 / 5,525 (87.87%)** total,
Game **4,182 / 4,852 (86.19%)**. Init 492/492 and Debugger 181/181 remain
exact, with zero address drift and 670 different functions. **118 more**
matches are needed for the 4,973-function 90% threshold. The wider goal
stays active; only this new routine receives additional matching credit.

## Behavior, layout and interface

The function constructs a **68-byte point-effect descriptor** at SP+132,
copies the input position into it and submits it with arguments `(1,255,1)`.
It then constructs a **108-byte emission preset** at SP+24 and submits it
with `(255,255,1)`. The second submission rereads the incoming position
pointer and its three values after the first callback. Its remaining
constants are likewise loaded after that callback. C preserves this live
behavior, rather than reusing the first position snapshot.

The two local typed views follow layouts already recovered for these
providers elsewhere in the project. The first packet retains three
unwritten bytes (0x3D,0x42,0x43); the second retains four (0x05,0x65..0x67).
No blanket initialization is introduced. Native SDK32 assertions cover
both complete extents and relevant field offsets.

The original function assigns no result after its final helper, whose
own original paths do not define a common return value. The sole incoming
caller ignores it. The former placeholder's `s32` declaration and definition
are therefore repaired to `void`, matching the submission interface already
used by other reconstructed routines. A census of **518,220 Game instructions**
found one direct caller, no external interior edge and no aligned entry
literal. No shared header or other source owner is changed.

## Direct recovery and the affected caller

The first complete candidate had 158 words/frame 200, with ten differing
words in one byte-field setup. Assigning emission field 0x1E after 0x1D
recovers the original temporary-register lifetime and store schedule.
The selected complete body then emits all 158 words directly, including
the two structure copies and both call delay slots. Other screened byte
orders are not installed.

The corrected `void` prototype also improves the existing caller
`func_151BECB8`: its mode byte now naturally uses retail's V0/V1 allocation.
Exactly **ten obsolete register-role guards are retired**. Its seven
independent scheduling guards remain. Raw caller agreement improves from
102 to **112 /119 words**; its final padded 119-word body stays identical.
This is an explicitly audited dependent change, not a neighbor exclusion
or additional matching credit.

Every other guard row is preserved **byte-for-byte**. The complete old
7,042,066-byte ledger is retained in the frozen bank and Git history;
only the ten proven-obsolete rows leave the live ledger. Both padders
reject an attempt to apply those old rows to the new natural allocation.

All **55 other raw neighbors** remain unchanged. Both generic and generated
complete padded objects equal independent substitution of just the original
target into the frozen owner. Consequently all **56 padded neighbors**,
pools, masks, diagnostics and complete owner metadata remain fixed.
No compiler-profile, original-assembly or conversion-inventory edits occur.

## Qualification and limits

- Guest: **1,712 cases /5,136 executions**, all 158 words reached. Original,
  raw and padded-normalized streams have identical complete physical RAM,
  registers, calls, packets and ordered access traces. Tests vary float bit
  carriers, arbitrary retained bytes, FP context, stack phase and opaque
  results. Callback mutations exercise live position/constant reloads,
  incoming-pointer homes and escaped first-packet bytes. Guest-only overlaps
  include private descriptors, argument homes and the constant table.
- Native SDK32: **3,072 executions** at O0/O2/O3/LTO, strict aliasing and
  trapping UBSan, direct and volatile void callbacks through a separate
  translation unit. All **144 public bytes** and **176 packet bytes** are
  compared, masking only the seven copied indeterminate packet bytes.
  Eight semantic controls and an incompatible return declaration are rejected.
- Changed caller: **320 cases /960 executions** of the complete original,
  selected raw and normalized **119-word** hit scan, using its independent
  reference and connected original predicate/bounds/distance helpers.
  All 119 words are reached; result, saved roles, public memory, FP context
  and callbacks agree. The position provider stays opaque in this full
  parent model. A separate **56-case /168-execution** test connects the
  complete new leaf through the actual two-word incoming call window.
  Full-parent execution with the new leaf connected is not claimed.
- **344 access-cut pairs /313 sparse-boundary pairs** establish direct
  literal fault-prefix correspondence. Sixteen GNU links cover all data
  and helper bindings across carry seams. Portable C fault/interrupt timing,
  signaling NaNs, hardware traps and gameplay acceptance are not claimed.

Both effect submission providers remain typed opaque contracts in this
qualification. Their original windows and incoming argument widths are
audited; their full spawning behavior is not newly reconstructed here.

## Actual build, image and committed custody

Before and selected owners each run all five actual Make stages. The frozen
baseline link reproduces exactly. Independently assembled original target
substitution, selected owner and complete image prediction agree with
**zero exclusions**. Exactly **632 bytes** change: 499 code bytes, two
target-size bytes and 131 symbol/string bytes in six explicit existing-name
permutations. Every named symbol keeps its attributes and definition apart
from the target's recovered extent. The caller's final body is unchanged.

All **5,948 other named functions** retain body/address/extent. All
**189,088 protected bytes across 720 owners** remain fixed. Production
uses one pinned compile and audits all **712 objects**, guard history,
conversion rows and full recorded inputs before the fresh recount.

Source SHA-256:
`922b25f7ae0e532aa8114b892de26437e18b4344190a72e2897343769978f385`.
Padded owner:
`64439595c5a3b67565fd945651a4d7b21394ca3df2de0277aac118be3697ad28`.
Production ELF:
`ae8f96f44e34f576957f1b486b8fb0ddf6ce9fa74ffcd99857c5f8821a3f03b6`.

Fresh six-test suites run in the primary and isolated second tools namespace
before installation, after installation and from committed files. Shared
project tool checks pass. Tools are committed before the consumer, with no
remote push. Existing frozen banks and the real dirty sibling are preserved.
Scoped Graphify AST reconciliation retains all old IDs, 43 unchanged
C-neighbor annotations and explicitly updates the changed caller's guard
metadata. This is not a full-corpus extraction. Actual commit-hook producers
are observed terminal before graph publication. Root README edits are limited
to its two aggregate status rows; the short indexes link this note.

No host edit, build or launch is applicable: the named `64CBFDOGL` directory
contains support/capture directories rather than a host source checkout.
Preserve the frozen Release and parked candidates.

Private evidence: `conker/build/game-position-effect-provider-151bf0c8-n232-private/`.
Next read-only lead: `func_151BE850`, the neighboring remaining effect
constructor. Its interface and complete original behavior still need audit.
