# Script-node dispatcher guarded byte match - 2026-11-29

Accepted production is **4,738 / 5,528 (85.71%) total**, **4,065 / 4,855
(83.73%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **790
different**. This adds one exact function, with conversion rows and denominators
unchanged. **238 more** reach 90% at **4,976 / 5,528**. Tools commit
`5bd2805e22d5ba2636bfeefda6c6369afc8c4114` preceded source installation. The 90% goal remains active.

`func_1509BA04` in `conker/src/game_C8950.c` replaces its zero-return placeholder
with the semantic script-node dispatcher. Its retail slot is **103 words / 412
bytes**, at VA `0x1509BA04..0x1509BBA0`, ROM `0xC8EB4..0xC9050`. The full owner
keeps its retail compiler and ABI profile, all 16 other raw/padded functions,
literal pools and preexisting diagnostics. No warning is added.

The recovered list count and head are snapshotted before an optional reset.
The dirty byte is cleared after that helper. Each iteration masks the unsigned
node kind to its 10-bit key, caches `next` at offset `0x18` before callbacks,
and either finalizes an already active node or dispatches a forced/flagged/stale
node. Handler mode is 3; the temporary `0x06000001` context is cleared before
finalization. The bitmap pointer and byte are read again after callbacks to
select the final per-key state, 0 or 3. The node timestamp is unsigned16 at +2.

The local node type now names `stamp` and keeps its 32-byte size and +24/+28
links. The target accesses the actual shared `struct250` count/head fields.
All three known original direct JAL routes pass a single 32-bit argument and
kill V0 and F0 at the next call before reading or forwarding either return.
The target and two caller owners now use explicit `void func_1509BA04(s32)`
declarations. All six raw functions in `game_44C40` and all 16 in `game_45B80`
are unchanged; both entire padded caller objects equal the frozen baseline.
This supports the current contract, without claiming historical C spelling or
the absence of computed routes. Shared headers are unchanged.

The raw compiler produces the original **80-byte frame**, register lifetimes,
control flow and **101 / 103 directly matching words**. Only words 38 and 78
reverse the operands of untrapped `ADDU`. Two expected-word rows restore the
retail order; no relocation, frame, scheduling, insertion or omission changes
are involved. Pointwise commutation modulo 2^32 preserves every machine-state
component. Negative controls reject changed destinations, trapping ADD, wrong
inputs and unrelated words. Original unreachable word 85 emits naturally from
the zero-first final conditional; it is preserved without executable padding.
The CFG proves the other 102 words reachable. The snapshotted unsigned16 count
bounds normal traversal to at most 65,535 iterations under the helper contract.

Qualification receipts per complete selected-root replay include:

- **14,484 guest executions**: 987 opaque-helper cases and 3,841 connected
  original reset/unlink cases, each on retail, raw C and normalized streams.
  Every reachable target word and 71 of the two helpers' 74 words execute.
  A separate scalar reference checks full public memory, ordered calls and
  callback observations. Full raw/retail/normalized registers, FPRs, HI/LO,
  modeled FCSR, physical private stack, memory and access traces agree literally.
- **26,208 SDK32 executions**: 8,736 cases each at O0/O2/O3, separate caller and
  target translation units, strict aliasing, LTO and trapping UBSan. All **806
  canonical public bytes** and callback contracts match. Five behavioral
  controls fail by observed mismatch; two deliberately invalid traversals trap
  under UBSan. Separate width/result controls produce specific type rejections.
- **937 own-access cuts**, **326 sparse guest faults**, **76 common opaque-hook
  or passive-observation missing-byte boundaries**, and **38 callback-repaired
  sparse cases** compare literal complete state and effect prefixes. These
  categories are kept separate; none establishes hardware MMU acceptance.
- **1,152 original caller-seam executions** cover all three qualified original
  JAL/delay pairs, connecting the target and original reset/unlink bodies.
  Full parent bytes are pinned; execution does not claim entire parent bodies.
- Both padders emit identical full owners, reject stale words/bindings and
  unexpected guarded relocations. **16 actual GNU links** cover four entry
  placements and HI16/LO16 carry seams. All preceding guard bytes are preserved.

Native backing binds the legacy address-only state symbol to its recovered
**204-byte unsigned-byte region**, and uses the actual 12-byte shared list
layout plus typed 32-byte nodes. Native bitmap/state aliases stay in that valid
domain. Guest-only tests cover larger packed IDs, mixed-width node/state
overlap and incoming-home aliases. This does not assert full legacy-owner
ISO-C validity. Reset, handler, provider and free contracts are bounded as
recorded: original reset/unlink instructions execute in connected guest tests;
handler/provider/free implementations and native helper bodies remain hooks.

Actual GNU Make runs the mixed owner's unchanged five-command generation
recipe. An independently assembled original target inserted into the unchanged
owner produces the same full object and full image. The exact ELF prediction
accounts for **all 320 changed bytes**: **318 target code bytes plus two symbol
size bytes**, 12 to 412. There are **zero exclusions**, no symbol reorder and no
other named definition/address/extent changes. All 189,088 protected Game data
bytes and 720 data owners remain exact. Production Make rebuilds the three
source owners under unchanged flags; both caller object hashes remain identical.
The actual-ELF recount establishes the aggregate above.

Both primary and isolated tools roots pass seven fresh tests before installation
and seven after: **14 preinstall and 14 installed tests**. Imports and dynamic
tool data reads are closed over the selected root and compared. The independent
root has its own task copies and a verified empty package-isolation shim.
Tools checks pass. Codex used zero Claude or subagent calls for this routine
qualification; Claude remains available for difficult bounded reviews.

The graph refresh is scoped AST retention, not full-corpus extraction. Acceptance
retains at least all **81,803 incoming IDs** and qualification metadata, audits
the current definitions in all three changed owners, observes actual detached
commit-hook writer termination, and atomically publishes the retaining graph.
Graph, local commits, replay receipts and immutable-bank fingerprints are kept
under `conker/build/game-script-node-dispatch-1509ba04-private/`.

The read-only host sample
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_1509BA04.c` has only
initialized locals and a null statement. Its active host selection is unverified.
No host edit, build or launch was performed; Release remains frozen. The real
dirty tools sibling is preserved. Commits stay local, with no push.

The root README changes only its two aggregate matching rows. Five concise
indexes link here. Freeze the next candidate from the sealed N104 bank and
withhold credit until its gates pass. Keep `func_1514EECC` parked and preserve
the `func_150AE280` / `func_150A6760` mixed-boundary handoffs.
