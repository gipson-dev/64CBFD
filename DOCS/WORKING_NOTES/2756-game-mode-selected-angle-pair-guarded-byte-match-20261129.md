# Mode-selected angle pair guarded byte match - 2026-11-29

`func_15038468` in `conker/src/game/generated_64120.c` now has its complete
semantic C body and matches all **110 retail words**. Accepted production is
**4,736 /5,528 (85.67%) total**, **4,063 /4,855 (83.69%) Game**, Init **492/492**,
Debugger **181/181**, zero drift and **792 different**. This adds one match;
conversion rows and denominators remain unchanged. **240 more** reach 90% at
**4,976 /5,528**. Tools `27da8a9d6695d5d92360dadeb0f968b7563fccad` was committed before source installation.

## Recovered behavior and interface

The six O32 words are two `f32 *` outputs, three `f32` components and an `s32`
`mode`. A matching prototype is local to this owner; no shared header changes.
Known original callers overwrite V0/F0 before reading or forwarding either
return channel, supporting the current `void` contract. Historical C spelling
and absence of computed call routes remain unproven.

| Mode | First helper arguments | Second helper arguments |
| --- | --- | --- |
| 0 | x, z | y, sqrt(x*x + z*z) |
| 1 | -z, x | y, sqrt(x*x + z*z) |
| 2 | z, -x | y, sqrt(x*x + z*z) |
| 3 | z, -y | -x, sqrt(y*y + z*z) |

Each helper result is stored in order. After both calls, the routine snapshots
the writable `D_80098648` coefficient once (retail bits `0x42652EE0`, approximately
57.295776). It scales first then second, reloads first and conditionally
subtracts 360 when greater than 180, then does the same for second. Unknown
modes skip helper calls and scale/wrap the existing output cells. Output/output,
output/coefficient and guest-only parameter-home aliases remain observable.

The selected raw body is **110 words, frame 0x38, 97 direct bound words**.
Thirteen relocation-aware expected-word guards normalize the late constant/
coefficient schedule and scratch FP allocation; four rows move HI/LO binding
presence from words 74/75 to 72/73. The invalid-mode branch joins the shared
setup, retiring its duplicated LUI. **No insertions, omissions or frame guards**.
The branch-likely annulment remains essential. Literal raw fault PCs and scratch
FPR values differ; those differences are recorded rather than hidden.

## Qualification

- **Whole leaf:** 1,212 cases, **3,636 executions**, all 110 reachable words,
  six mode values, four rounding modes and ten public alias classes. Callback
  mutations cover coefficient, outputs, incoming homes and rounding state.
  Complete memory, GPRs, V0/F0/F1, preserved FPRs, modeled FCSR/CC/HI/LO, calls,
  ordered accesses and FP operations correspond. Normalized full state agrees.
- **Closed FP proof:** **720 terminal comparisons**, 20 control paths, two
  stack phases and nine alias classes. Functional public reads retain complete
  write/call histories; only the actual 56-byte unpassed frame is private.
  Arithmetic values and status transitions depend on incoming FCSR. Nine
  effective controls include lost branch-likely annulment. An independent
  12-case/48-execution numeric probe yields -179 correctly versus -343 for the
  ordinary-branch mutant. All eight helper call sites and valid-mode prefixes
  are literal raw/retail matches before the changed late block.
- **Own-access faults:** **609 groups /1,857 executions** across 25 paths and
  ten sparse/alignment cases. Paired register saves/restores use atomic
  eight-byte events with the qualified big-endian register-word order.
  Raw fault prefixes preserve complete memory, GPRs, preserved FPRs and modeled
  status/effects. Fifty fault-PC and 310 scratch-FPR differences are observed.
  Normalized literal complete fault states agree. This is not portable C fault
  semantics or hardware MMU/unmasked-trap validation.
- **Original callers:** four aligned ROM JALs are pinned in complete 122-word
  and 1,293-word parents. The entire 122-word `func_15037698` executes in 432
  cases /1,296 runs, covers every word and both bypass gates, and independently
  checks matrix-vector preparation, all six call words, angle gate and output
  stores. The other three routes execute bounded 57/51/47-word windows in
  144 cases /432 runs. Full execution of the 1,293-word parent is not claimed.
- **Native source:** real SDK32 C at O0/O2/O3, **924 cases per profile /2,772
  executions**, four rounding modes and six defined native alias classes.
  All 17 public float words and helper operands/public snapshots/rounding are
  compared literally. Nine behavior controls and two specific ABI controls
  reject. Strict aliasing, trapping UBSan, separate translation units and LTO
  remain enabled. Guest-only parameter-home aliases are excluded from native C.
  The masked SSE binary32 primitive passes 40 independent known-bit checks.
  It does not establish R4300 NaN/denormal/unmasked-trap or gameplay acceptance.
- **Owner and integration:** 18 neighbors, all pools and 49 exported labels
  remain unchanged. Both complete padders equal actual GNU Make output and an
  independently assembled original-target whole-owner reference. Four stale
  word/binding controls and two unexpected-relocation controls reject. Sixteen
  real GNU links cover four entry deltas and four HI16/LO16 data seams.
- **Complete image:** original reference, proposal, independent prediction and
  installed production ELF are byte-identical, **zero exclusions**. Exactly
  **317 bytes** change: 315 target-code bytes and two symbol-size bytes (12 to
  440). No string-table shuffle or other metadata change. All other objects,
  definitions, addresses and extents remain fixed. **720 protected data owners
  /189,088 bytes** stay exact. Owner SHA256
  `c6df3b4aa3aa4e3a057487b542eeec4f3648fe3cf6b0fd303424916434281ada`;
  ELF `9e3368cabec299cf8a098ba6e164c2fbe928ee359fbdebe91a098f37f1a1f6bc`.

Seven packaged tests run freshly in each selected tools root before and after
installation (**28 fresh tests**). Their semantic reports and import/data
closures agree; only recorded temporary directory names and linker wall times
are excluded from report comparison. There are **2,613 frozen dependencies,
21 task files and 46 sealed qualification snapshots**. Shared `make tools-check`
passes. One canceled preinstall run exposed redundant per-operation integrity
hashing in the test adapter; moving that check behind the already-loaded FP
backend guard preserves all inputs and arithmetic and the completed replays
use the corrected adapter. A frontend-only ABI control also needed its consumer
working directory specified for SDK include paths; its failed full run is
retained and not counted as passing. The completed pairs include both corrected
controls. Git's already committed LF manifest was then applied to both working
copies with exact parsed-JSON equality; `manifest-EOL-reconciliation.json`
preserves the original bytes and preinstall receipt hash. All semantic modules
and fixtures remain unchanged, and the installed pair uses the committed bytes.

Production uses unchanged compiler flags and hash-verified existing objects.
Make's `-o include/functions.h -o include/structs.h` avoids timestamp-only
rebuilds left by N101's independent debugger derivations; every header's bytes
are unchanged and every resulting object is audited. The source and CSV are
the only production edits; all prior guard bytes are preserved. No warning is
added; the existing neighboring Warning 712 remains.

## Review, graph and continuation

One current-auth Claude Pro packet-only review was attempted and completed,
with no tools, MCP, other agents or retries. Codex verified its findings, added
the explicit annulment control/probe and preserved the raw fault-state limits.
The reviewed source later received only the neutral `mode` name and local
prototype; all 19 raw bodies/bindings/pools remained identical. The strengthened
proof and all later native, caller and integration gates were independently run
by Codex. No further review is attributed to Claude.

The root README changes only two aggregate rows; five concise indexes link
here. The scoped AST Graphify refresh retains all **81,478 prior graph IDs**
and qualification metadata, updates current definitions/prototypes and records
this exact guarded match. It is not full-corpus extraction. Hook termination,
atomic graph publication, source fingerprints and immutable bank receipts are
retained under `conker/build/game-axis-angle-outputs-15038468-private/`.

The read-only host sample
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_15038468.c` contains only
initialized locals and a null statement. Active host selection is unverified;
this sample proves no active host implementation. No host edit, build or launch
was performed; Release remains frozen. The real dirty `64CBFD Tools` sibling
is preserved. Both commits remain local, with no push.

The 90% goal remains active. `next-read-only-target.json` pins the next candidate
without installation or credit. Keep `func_1514EECC` parked and retain the
`func_150AE280`/`func_150A6760` mixed-boundary handoffs. The common external
`func_150484A0` helper is modeled with matched opaque ABI effects; its original
implementation is not claimed as executed by these N102 suites.
