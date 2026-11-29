# Coordinate bounds pair guarded byte match - 2026-11-29

`func_15039A78` and `func_15039ED0` in
`conker/src/game/generated_64120.c` replace their zero-return placeholders with
complete semantic coordinate-bound routines. Production now measures
**4,734 /5,528 (85.64%) total**, **4,061 /4,855 (83.65%) Game**, Init
**492/492**, Debugger **181/181**, zero address drift and **794 different**.
Two new matches; conversion rows and denominators are unchanged. **242 more**
reach 90% at **4,976 /5,528**. Tools `332c9dfd5ab05200a578914fbef094b430fcfcf6` was committed before source
installation; previous consumer `b5950f848c28674cfdd1f2356b692f3c860d10a1`.

| Function | VA / ROM | Retail words | Raw words | Frame | Checked rows | Omissions | Mapped direct bound words |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `func_15039A78` | `15039A78..15039CC8` / `66F28..67178` | 148 | 150 | 32 | 43 | 2 | 107 |
| `func_15039ED0` | `15039ED0..1503A08C` / `67380..6753C` | 111 | 113 | 48 | 19 | 2 | 94 |

Both complete normalized bodies match retail: **259 words /1,036 bytes**,
no alignment words. Raw compiler output is not byte-exact. The unchanged retail
profile emits all semantic operations; **62 appended expected-word rows**
normalize register roles, independent bounds-load scheduling and branch layout
after removing four redundant pointer-return copies. No instruction insertion,
frame guard, fixed-register binding, volatile or production flag change is used.

## Recovered behavior and actual interface

The provider uses an 812-byte `CoordinateBoundsActorSlot` view over
`D_800CC5E8`, reading its object pointer and the object's category at +0x2C.
The unchanged nine-word `func_15039A54` resolves a six-float record from
`D_80098068 + mode*24`. Its fields hold first/second upper and lower bounds
and their two margins. With an object present and category other than **0x100**,
the provider first checks expanded first-coordinate bounds. Outside selects
both fallback coordinates. Inside, optional outputs receive the original
coordinates before ordinary clamping; the second coordinate then independently
uses its expanded interval and fallback. Absent objects and category 0x100 use
ordinary clamping without output stores. The wrapper delegates mode zero to
the provider and otherwise applies the selected record directly. Repeated
loads after output stores preserve coordinate, output and bounds aliases.

The recovered interfaces return **`f32 *`**, preserving the actual lookup
pointer left in V0. The provider takes seven argument words. The wrapper
accepts all **nine original caller words**, uses eight and explicitly documents
the unused ninth. Pointer return is an explicit portable interface consistent
with the observed machine result; the historical C return spelling is unproven.
The original 1,293-word parent `func_15038620` remains a placeholder. Three pinned
original call windows supply the arguments, then execute the 14-word return
continuation plus three epilogue restores, forwarding V0 before the final JR.
This does not establish full-parent execution or a later caller's use of V0.

Local order recovers the provider's original object spill at SP+0x18 and both
frames naturally. A void/cast call form retained different indirect-call code;
a typed placeholder provider added four home stores and failed the neighbor
gate. Restoring both full routines resolves that dependency without hiding it.
The explicit returns add two copies per function: provider raw indices 28/145
and wrapper 31/107. Mechanical liveness checks show their carriers are unused
between copies and V0 is unchanged. The provider's first copy occupies a branch
delay slot; the existing home load/branch schedule is normalized before omission.
Branch targets are remapped, then closed FP register roles and adjacent loads
are normalized. All five external binding sites remain unchanged.

## Qualification and evidence limits

- **Native SDK32:** 1,499 fixtures at each O0/O2/O3 with separately compiled
  source/harness, strict aliasing, trapping UBSan, LTO type checks and four SSE
  rounding modes. Each fixture compares all **6,696 public bytes** literally,
  with typed object and float storage and endian-aware numeric expectations.
  Finite inputs, modes 0/1/2, indices 0..7 and valid whole-float aliases define
  this native domain. Ten compiled behavior controls reject with exit 42;
  three further controls fail specifically for provider first-argument, wrapper
  return and wrapper stack-float LTO type mismatches. Alias fixture nine makes
  the stale-first-after-output control effective.
- **Connected guest:** 1,808 fixtures across original, raw and projected
  streams, **5,424 executions**, nine alias classes and sparse full-word
  indices/modes. Complete public/private memory, calls, pointer results,
  ordered FP operands and FCSR agree. All **139 provider, 106 wrapper and nine
  lookup CFG-reachable words** execute. Nine provider and five wrapper
  unreachable words are retained and covered by literal normalized equality.
- **Closed symbolic paths:** **552 terminal pair comparisons**, 52 provider
  and 86 wrapper cases across raw/projected streams and two stack phases.
  Arbitrary public aliases are represented using the entire write history;
  older syntactically equal reads are never substituted across newer possibly
  aliasing writes. Public/private effects, calls, V0, preserved ABI state and
  ordered FP operations/FCSR correspond within a private-frame-disjoint scope.
  The only allowed read reorder is adjacent nonvolatile bounds+8/+20 loads
  with a stable base and no intervening effects. Six effective controls reject
  wrong return, spill, stride, delay-home, subtraction or output store.
  Proof SHA256 `acc8dceb8f150ca7c01340619d11b4f14a499299e767b4669602cf950aca5d3e`. Literal raw scratch GPR/FPR/EPC parity is not claimed.
- **Original callers:** 1,008 fixtures across four connected streams,
  **4,032 executions**, with actual nine-word wrapper calls, stack floats and
  the forwarded pointer result. The third call's gate skips 252 cases. Window
  preconditions include the parent's saved SP+0x70 word and output boundaries;
  the continuation's `D_80098658` binding is pinned independently in ROM/ELF.
  No full 1,293-word parent restoration or extra match is claimed.
- **Faults:** **2,182 fault groups /8,728 executions**, six required-storage
  faults and three absent-storage gates. Original and normalized complete
  fault states agree literally. Raw/projected memory, calls, V0, FP/FCSR and
  preserved GPR effects agree; **224 raw read-prefix differences** are measured.
  Raw access-order, scratch-register or EPC parity is expressly not claimed.
- **Owner/padders/Make:** both complete padders preserve all 17 other raw and
  padded functions and pools. The generic CSV padder requires a separate
  frozen adapter for **49 exported global jump labels**; the adapter adds
  labels/splits padding and does not borrow generated instructions. Both
  baseline objects equal the frozen original, and both after objects equal
  the actual three-command Make recipe and an independent original-target
  GNU-assembly whole-owner reference. Four stale-word controls reject.
- **Real GNU relocation links:** **32 links**, two functions, four streams
  and four entry-delta groups (0, 0x01000000, 0x02000000, 0x03000000). Data
  HI16/LO16 seams are 0x80007FFC, 0x80008000, 0x8000FFFC and 0x80010000.
  Four unexpected-relocation controls reject while retaining neighbor bindings.
- **Strict production image:** original-assembly reference, private prediction
  and actual production ELF are identical, **zero exclusions**. Exactly
  **648 bytes** change: 644 target-code bytes and four target symbol-size bytes
  in `.game`/`.symtab`. Sizes 12 become 592/444 at fixed addresses. Every other
  named definition/address/extent/string multiplicity and all 49 labels remain
  fixed. **720 protected data owners /189,088 bytes** are exact, SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
  Padded owner `99809cead665cc1e72734b79337ef27f916fc4691f6e05366410dafc9a9c6846`;
  ELF `ff3d51efcf354c8308b6700523a3fe008ae215c7f77c599421b829691cf44df0`.
- **Packaged replay:** five tests in primary and independently copied tools
  before and after installation, **20 fresh tests**. All semantic report rows (excluding recorded linker wall-clock durations) and
  selected-root import/data closures agree; **2,579 frozen dependencies**,
  **15 task files** and **57 sealed private qualification files**. Shared
  `make tools-check` passes. Unchanged neighbor evidence is reused by exact
  identity rather than reported as fresh execution.

One existing CFE Warning 712 in a neighboring allocation wrapper remains;
these changes add no compiler warning. One focused Claude Code **Pro** review
was completed after current authentication was verified: one attempt, one
completion, no tools/MCP, no subagents and Codex as sole writer. Its distinction
between machine V0 survival and historical type proof was accepted; its opinion
did not substitute for caller, emitted-object or production gates. Review
packet `f6dac103a73895bb7671a0c2206b65886fb3e58c210da8d7311cff72154b4de5`;
answer `5a79cfe2a04b6ecdd9f5e1166a8bf43762a6234586f787a4da65261377724dbd`.
The final unused ninth formal leaves all 19 emitted bodies/bindings/pools equal.

## Documentation, graph and continuation

The root README changes only its verified date and two aggregate matching rows.
Five concise indexes link here. A retaining scoped Graphify AST refresh covers
this owner and fourteen Python files, preserving all **81,221 old IDs** and
qualification metadata, including unchanged neighbors whose source lines move.
This is not full-corpus extraction. Actual commit-hook termination, atomic
graph publication and the immutable accepted-bank receipts are under
`conker/build/game-coordinate-bounds-update-15039ed0-private/`.

Read-only host samples `64CBFDOGL/recomp_scene/intro_effect_dispatch_out/`
`func_15039A78.c` and `func_15039ED0.c` contain only initialized locals and null
statements. Active host build selection remains unverified; these samples do
not establish active host implementation. No host edits/builds/launches were
performed; Release remains frozen. The real dirty `64CBFD Tools` sibling is
preserved. Local tools and consumer commits are retained without a push.

The 90% goal remains active. `next-read-only-target.json` pins the next candidate
from the sealed N100 bank with zero additional credit. Keep `func_1514EECC`
parked and retain the `func_150AE280`/`func_150A6760` mixed-boundary handoffs.
Each next function needs its own complete qualification gates.
