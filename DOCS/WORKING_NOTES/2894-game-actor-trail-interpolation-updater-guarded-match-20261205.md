# Actor trail interpolation updater guarded match

Date: 2026-12-05. `func_151B65D4` replaces its false zero-return placeholder
in `conker/src/game/generated_1E37D0.c`, VA `0x151B65D4..0x151B6928`, ROM
`0x1E3A84..0x1E3DD8`. The complete retail body is **213 words / 852 bytes**.
Semantic C emits **210 words / 840 bytes**, with the retail **184-byte frame**
and six saved FPR pairs. **66 expected-word rows and three guarded insertions**
recover every retail word and all seven relocation positions. No words are
omitted; there is no compiler-profile or source-padding workaround.

The signed-32 status function accepts one owner pointer and returns one.
The observed owner prefix is 156 bytes: position `0x10`, flags `0x1E`, unsigned
capacity `0x25`, signed count/tail/head `0x2C/0x2D/0x2E`, callback state `0x30`,
record pointer `0x94`, payload pointer `0x98`. Each record is 28 bytes, with
position, lifetime, opacity, texture coordinate and accumulated distance.
The linked payload is 44 bytes; its actor prefix is 64 bytes. Names describe
observed uses; the name `speed` for the actor float at `0x3C` is inferred from
the threshold/movement behavior, not an independently identified gameplay type.

An inactive linked actor, identity-byte mismatch, or float below 15 disables
the owner callback and sets flag bit 3. Ordered comparison is preserved: an
unordered value does not satisfy the less-than rejection. Otherwise the
function copies the actor position and passes a real three-float difference
array to `func_15143E64`. It captures payload and record pointers before that
call, then updates the fractional emission count and texture endpoint using
the returned distance, mutable global coefficients and mutable delta time.

When the fraction exceeds one, it computes reciprocal-weighted position,
age, texture and distance steps. Each iteration copies a point, sets opacity
155 and lifetime `13 - age`, wraps only texture values above 16384 by repeated
32768 subtraction, advances the signed-byte ring and evicts its oldest point
when head catches tail. Fraction is reloaded and decremented each iteration.
Final position/texture/distance/age values are written back to the captured
payload. Helper-side changes to the owner's current pointers do not replace
the captured pointers.

The texture-gap local recovers the real frame naturally. Ten bounded source
screens retain complete measured sources: initial candidates have 176-byte
frames; the selected gap form has 184 bytes. The remaining logical codegen
additions are a private denominator SWC1/LWC1 pair and a MOV.S copy. The
[contributor policy](../CONTRIBUTING.md) permits measured guarded scheduling
insertions. The flat CSV uses insertion output positions 81/83/103, transporting
the existing address calculation to encode the adjacent spill/reload pair.
All 210 compiler words are transported once. The private point cells move
`0x94 -> 0x84`, texture-step `0x54 -> 0x50`, and distance-step `0x4C -> 0x48`;
retail's unpassed `SP+0x58` denominator spill has no C ABI observation.

The independent normal-execution proof closes 62 symbolic segments across
entry, an arbitrary outer iteration, and the nested texture-wrap back edge.
Every public store/call and ordered FP/FCSR operation agrees. Quiet public
read counters commute only within an unchanged memory epoch; every public
store and provider call invalidates that epoch, retaining public aliases.
Private cells are bijected and the unpassed spill excluded. All 212 reachable
retail words and 209 reachable compiler words execute. Duplicate load index
33 is unreachable and remains independently byte-qualified. Eight meaningful
corruptions fail. This is not raw physical fault-PC or hardware FP parity.

Fresh focused evidence:

- Guest: **456 cases / 1,368 executions**, 533 outer iterations and 694
  texture-wrap iterations. Full owner/payload/actor/record/alternate arenas,
  return, saved GPR/FPR/SP/RA, FP operand/status traces, all four rounding
  modes, helper mutation of the exposed difference/globals and cached-pointer
  redirects agree. Raw mapped private frames agree except the unpassed spill;
  normalized literal memory/register/access state agrees.
- Native: **8,192 executions** at SDK32 O0/O2/O3/LTO, separate target/provider/
  one-word caller, direct and volatile function routes, strict aliasing,
  trapping UBSan and LTO type checks. Independent binary32 wire cases check
  complete typed arenas, canaries, pointer identities, return and MXCSR.
  Eight wrong variants complete with comparison exit 42. Native capacities
  are 1/2/3/4/7/8/10/12, including producer `func_151B6320`'s actual capacity
  ten. Inputs are finite, terminating and within twelve allocated records;
  arbitrary invalid guest aliases do not become portable C claims.
- Caller: aligned whole-ROM census finds one literal at ROM `0x22ED28`, no
  direct J/JAL patterns. This is **`D_8008A23C[11]`**. The complete original
  100-word/frame-32 `func_15147740` is pinned to its frozen linked body and
  table. 288 cases / 864 executions include 60 connected children per stream
  and the real JALR at `0x15147820` plus its result consumer. The qualified
  paths reach 63 parent words, with first selector zero and third callback
  disabled or -1; other callbacks/whole-parent path coverage are not claimed.
  A forced-zero child result changes expiration as expected. Expiration is
  an opaque provider; no extra caller matching credit is added.
- The original **12-word distance helper** matches its frozen linked bytes;
  all words execute in 24 cases, including ordered squares/adds/sqrt, four
  rounding modes and masked-backend special values. Helper FP scheduling was
  corrected in the fixture after the first reference comparison exposed the
  actual first-add-before-Z-square order. The candidate's provider contract
  remains conservative; no helper matching credit is added.
- Both complete padders equal independent original ASM substitution and
  preserve all 16 neighboring bodies/bindings, including K&R `func_151B8370`.
  Raw data pools are fixed. Only the explicitly measured CPR1 mask changes
  in raw `.reginfo`, `0xD3FF5 -> 0xFFFF7FFD`; all other fields are fixed.
  Four stale word/binding controls and six inserted-word image controls pass.
- Sixteen GNU links across four carry seams preserve seven bindings for
  four movable symbols. Literal normalized fault checks pass 213 first-access
  pairs, 213 sparse pairs and 12 invalid saved-home aliases (four reach
  faults), across 122 sites, including paired FPR eight-byte accesses. These
  are first-site cases, not every dynamic access cut.

Actual three-stage complete-owner recipes and independent links pass.
The zero-exclusion image predictor accounts for **683 changed ELF bytes:
645 code and 38 metadata**, no growth. Only the target extent changes from
12 to 852 bytes. Seven closed symbol/string permutation positions derive
from the original ASM link. All **5,948 other named functions** and all
**189,088 protected data bytes** remain fixed. Predicted/production ELF SHA:
`2f43ae02622ab794ae82e99ab28eee7c05cddbe42e32ea0b0a96707a8bef87a6`.

The accepted production rebuild uses one compiler invocation, three owner
stages and a 712-object audit. An earlier eight-record qualification trial
was restored to the exact committed baseline before expanding the arenas and
rerunning all gates; both production attempts are retained (two total compiler
invocations), with identical candidate body/guards/image. Fresh total: **4,868 / 5,525 (88.11%)**; Game **4,195 / 4,852 (86.46%)**;
Init 492/492; Debugger 181/181; zero drift, 657 different. Another **105**
accepted matches reach 4,973, the 90% threshold. Conversion rows are unchanged.

The expanded twelve-record six-group task is replayed before installation
(pre4), after installation (installed2) and after commit in embedded and isolated sibling tools namespaces. Shared tools
checks, actual committed-byte/guard-prefix audits and scoped Graphify retention
pass. Frozen banks, the dirty real tools sibling and parked N243/N192 cache
work are preserved. Tools commit precedes consumer pin adoption. Root README
changes only its aggregate rows. No push or host edits/builds/launches occur.

The concrete FP backend is masked SSE, with 48 known-bit checks, not R4300
NaN-payload/trap, interrupt, timing or gameplay acceptance. Claude model calls:
zero; local help/auth discovery did not invoke a review or change routing.
The wider 90% goal remains active. The next untouched lead is banked separately.
