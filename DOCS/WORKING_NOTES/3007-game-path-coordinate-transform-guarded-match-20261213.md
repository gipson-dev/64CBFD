# Game path-coordinate transform guarded match

Verified: 2026-12-13. Target `func_15022BA4`, VA
`0x15022BA4..0x15023264`, ROM `0x50054..0x50714`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The zero-return placeholder is replaced by the complete path translation and
rotation routine. The recovered API is `void(s32 group)`. Its original address
name remains intact. The existing point, descriptor, actor and linked-object
views are reused. A minimum eight-byte angle-event view names its float at
offset zero and unsigned kind byte at offset five. The same owner's forward
declaration becomes typed void; no shared header or secondary C owner changes.

## Recovered behavior

The routine scans the captured unsigned group count and two-byte point gates.
The first active descriptor of kind six or seven commits the whole operation;
an unsupported source kind or failed lookup on that selected descriptor returns
without searching a later directive. Other kinds and empty gates are skipped.

Kind six optionally calls the original origin setter with the selected first
point and zero angle, then reloads the descriptor. Source mode zero uses the
unsigned actor lookup and its float XYZ fields at 0x14/0x18/0x1C. Mode one uses
the linked-object lookup with the reference's low byte and signed halfword XYZ
at 0x10/0x12/0x14. It captures three offsets from the selected first key, then
translates every live point track. Each coordinate truncates to a signed word
before its halfword store. Point-table cells reload before each coordinate;
point gates and the group count retain their observed live loop behavior.

Kind seven finds the first kind-seven angle event, defaulting to zero. The
optional origin setter receives that captured starting angle. The angular
change is `D_800C3594 - startingAngle` and is published at `D_800C35A4`.
The first point's base coordinates and a single radians product are captured
before `cosf` and `sinf`; both math calls receive the same saved product.
The immutable degree multiplier at `0x80096A18` is `3C8EFA35`.

After those calls, the routine captures vertical translation from the live
origin Y. Each point rotates in X/Z while retaining the exact negation before
the Z multiply. Origin X is read before the point components, origin Z after
the Y store, and the point cell reloads for each coordinate. Angle updates are
skipped only when a nonzero preferred count accompanies signed header byte
0x20 equal to seven. Otherwise kind-seven events gain the captured angular
change; their count reloads after an actual angle write. Group counts remain
live. The original 22-word origin setter is connected in the guest checks and
its unchanged C body is a separate native translation unit.

## Shape and guarded byte match

Complete semantic C naturally emits 418 words with the original 184-byte
frame and actual saved GPR/FPR homes under the existing main O2/g3 no-unroll
profile. The two existing FFE8/20878 auxiliary selections and Makefile remain
fixed. Both raw profiles preserve all 56 other function payloads and bindings;
the complete old literal pool is unchanged. There is no source padding,
invented frame field, compiler change, retired guard or retail-slot growth.

The padder reproduces all 432 retail words using 387 expected-word/binding
rows. Thirty-one raw words are untouched. Fourteen guarded inserted words
restore measured address, cursor and private-spill work: original indices
74, 76, 78, 82, 108, 129, 160, 188, 210, 230, 240, 264, 268 and 275.
None inserts a public access, floating arithmetic, call, comparison or branch.
The prior 2,111 owner rows remain an identical prefix, for 2,498 owner rows.
These are guarded compiled-C matches; the raw compiler output is not claimed
to equal all 432 retail words without normalization.

Both actual owner padders equal an independently assembled original-function
substitution, across the whole object and pools. Eighteen bindings and 44
relocations pass sixteen independent GNU rebased links while preserving the
shared global bank offsets and HI carry. All 776 stale expected-word/binding
checks reject, as do three replacement/stub checks. Fifty-six effective
insertion mutations change the expected body, and two extra-insertion controls
reject slot overflow. Fourteen instruction/API/access controls are effective.
Twenty-three real SDK pins pass quiet complete-owner IDO and native32 compiles;
54 invalid layout/interface cases fail. Cold runs recheck all positive pins
and explicitly reuse those unchanged negative receipts.

## Behavioral, caller and native evidence

There are 272 independent reference cases and 544 original/raw runs, comparing
all 18,352 public bytes, ordered writes, child-call arguments and saved ABI.
Every one of the 432 retail instructions is visited. Provider mutations check
base-point capture, table reloads, angular snapshots and live counts. Shared
point and event rows remain included. A further 512 runs cover every unsigned
count byte through a first active null lookup, without leaving the real row.
High-count nonempty out-of-row traversal is not claimed as portable C.

Symbolic checks give independent tags to signed-half coordinates and float
angles/positions. They retain expression association, negation placement,
opaque math arguments/results and per-byte write epochs on the qualified
concrete pointer/control paths. Only finite two-operand add/multiply commute.
These checks are not all-pointer/control enumeration or trapping FCSR proof.

The full 473-word original parent `func_1501D348` is ROM-verified. Its only
aligned direct call is ROM 0x4AE7C, with no pointer literals. The authentic
five-word call/continuation window passes 48 cases and 144 original/raw/fitted
runs. It checks the full-word group argument from S5 in the real delay slot,
the following live unsigned-count branch, parent canaries and saved ABI.
V0 is unused before the next child call. Full parent execution is not claimed.

Literal original/fitted checks cover 675 actual instruction-access cuts and
224 binary-only private table/track aliases, with complete states equal.
Those alias probes return in 158 cases and reject in 66. They do not claim
portable native stack aliases or physical hardware fault correspondence.

Native tests execute 96 original-derived vectors and 864 calls across actual
root, direct/indirect caller, unchanged setter and driver translation units.
O0, O2-LTO and O3-LTO retain strict aliasing, UBSan traps and fatal LTO type
checks. Explicit codecs compare every public byte and ordered helper argument,
with typed arrays and contiguous canaries, without masks. Six defined C
mutations return mismatch codes. Math and lookup providers remain explicit
typed interfaces, with the native bridges logging the real API arguments.
No hardware or gameplay result is inferred.

## Complete image and adoption

Actual isolated Make executes two IDO invocations and all four owner recipe
stages in 62.13 seconds. Its ELF equals the independent original substitution
and complete-image prediction: 1,310 changed bytes, comprising 1,308 code
bytes and two symbol-size metadata bytes. There are no symbol permutations,
image growth or exclusions. All other 5,947 named functions, every one of
1,455 objects (other 1,454 whole-byte fixed), and 189,088 protected bytes
across 720 owners are audited. Five corruption controls reject undeclared
changes. Normal production retains all 705 previous commands and reproduces
the complete prediction in 455.46 seconds. The next
ordinary build requires zero compiles; the conversion rows and map stay fixed.

The fifteen-file `game_path_coordinate_transform_15022ba4_match` family passes
eight tests in both namespaces before and after installation. Each cold run
executes nine real roles, including all 272 cases and all 256 count bytes.
Shared checks pass with 10,750
unchanged helpers/fixtures freshly fingerprinted; unchanged broad suites are
explicitly reused. The isolated second namespace uses
2,972 independent
identical-sibling copies and 7,951
frozen links. All 358 real sibling dirty states remain preserved.

The read-back private bank is `private-bank-v52.zip`, SHA-256
`8d62aa1ce96e838dc262bf37fbea564387965fee138f4d6266f52c30a174e65b`. Every reachable production output is detached
from frozen backings before atomic replacement. Source SHA-256:
`87c0adcb01e43b82c9ba3866bd7273f17437a22920539194356e7077f5bfed59`. Padded owner: `d70549a3f1bca3e124f800e1ab0ecb387dcc81ae32a2f8b420eb075b8d93595e`.
ELF: `8edf3232ea56ead3dee1c573aa5896c5eb9c6a303a7922650d3eb8a16d313c98`. The closing checkpoint records the graph,
tools-first local commits and an independently read-back final archive of all
fresh post replay files and all final task files. Nothing is pushed remotely.

One packet-only Claude advisory is reconciled independently. Its packet's
423-word count is corrected to the actual 419-word draft. Allocation
hypotheses and its broad equivalence claim were not treated as proof. Failed
screens, oracle/observer fixture corrections and the ineffective signed-X
public control are retained with reasons. A sign change by 65,536 is invisible
after the tested final halfword wrap; the effective control uses the adjacent
coordinate. Production C was never changed to repair a fixture.

Fresh totals are **4,968 / 5,527 (89.89%)** and Game
**4,295 / 4,854 (88.48%)**, with Init 492/492, Debugger 181/181 and zero
address drift. There are 559 converted functions still different, seven more
to intermediate 90%, and 283 more to the active 95% threshold of 5,251.
The sampled host target is an empty stub without established active build
provenance; automatic transfer is not applicable. Host, Release and saves are
untouched. N330/N332/N339/N344 stay private and uncredited; the final 27 ASM
boundaries remain open for the milestone audit.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_15022BA4`.
- [ ] Query and qualify `func_150238D8` from a fresh committed baseline.
- [ ] Continue ordinary Game matching, retaining private holds and the ASM inventory audit.

Preserve all banks, frozen baselines, failed probes, contexts and sibling work.
The next candidate receives no credit before the complete acceptance gates.
