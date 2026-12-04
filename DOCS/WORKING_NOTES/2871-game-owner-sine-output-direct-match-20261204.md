# Owner sine-output callback direct match - 2026-12-04

`func_150F0E48` now emits all **118 words / 472 bytes**, frame **0x20**,
and all **12 relocation bindings** directly from semantic C. No new guard,
padding insertion, omission, compiler profile, shared header or caller change.
The production recount is **4,846 / 5,525 (87.71%)**, Game **4,173 / 4,852
(86.01%)**, zero address drift and 679 different. **127 more** functions are
needed for the active 90% goal (4,973 exact C functions).

Retail VA **150F0E48..150F1020**, ROM **11E2F8..11E4D0**, owner
`conker/src/game/generated_11C2B0.c`. Original assembly is preserved in
`conker/asm/11C2B0.s`. The routine returns zero when the saved owner identity
differs from the source's byte at +0x3B. Otherwise it copies the three owner
coordinates, advances three payload phases using the frame step and original
rate constants, wraps each phase, writes sine-derived floats at +0x38/+0x3C,
and writes the sine-derived unsigned byte at +0x2B before returning one.
The two float output meanings remain unnamed; no unsupported gameplay label
is assigned. Typed local source/effect/payload views expose only the measured
offsets and retain opaque padding.

The first complete typed form already had the right length and frame. Reversing
the identity comparison restored the original byte-read order; initializing
the payload pointer before the gate restored its saved-register lifetime and
all instruction scheduling. Four bounded source forms were compiled; the final
one is raw byte-exact. Register hints were tested and were not needed.

Both complete padders reproduce the original-assembly substitution object
exactly. All **43 other raw and padded functions**, literal pools, raw and
padded allocation metadata remain unchanged. The actual Make recipe was run
for both frozen-before and selected sources in fresh private output folders.
The existing shared-header CRLF diagnostics are identical to the before build;
the header was not normalized or its warnings suppressed.

The prepared callback table D_80089760[37], VA **800897F4**, ROM **22E2B4**,
selects this routine. A complete Game control-edge census found no direct
incoming edge or external interior entry. The original caller
`func_151303EC` passes the effect pointer and a backed pointer to parent SP+0x48.
Its original 11-word indirect-call/result window was executed in **128 cases /
512 runs**, covering all 11 words: zero sets the removal flag, nonzero preserves
it. This is a bounded caller window, not full-parent branch acceptance.

Guest qualification ran **356 cases / 1,424 executions** across original,
raw C and both padded forms, including 36 backed guest aliases. Full RAM,
GPR/FPR, modeled FCSR/condition, HI/LO, calls, instruction origins and memory
access traces agree. **131 fault-prefix quadruples** agree as well. The valid
math-service domain reaches 99/118 retail words; literal complete word/binding
identity covers the compiler's remaining unsigned-cast fallback. The bounded
conversion model qualifies [150,250], not hardware FP exceptions or timing.

Native32 qualification uses separate target/driver translation units and typed,
backed objects. **640 direct/volatile-callback calls per profile**, O0/O2/O3
and two-TU LTO (**2,560 calls**), check complete effect/source bytes, all canaries,
six helper argument/result lanes, mutation order, unused argument backing and
record layouts with UBSan trapping. All six compiled semantic controls are
rejected. The first native harness had an erroneous case-index-to-seed formula;
its failed artifacts are retained, and explicit per-case seeds fixed it. The
production routine was unchanged by that fixture correction.

Wrap and sine providers are bounded contract stubs, can mutate later-read
fields and globals, and clobber caller-saved guest registers and argument homes.
This does not establish actual native math-library, complete parent, hardware,
cycle-timing or gameplay acceptance. Guest-only aliases and nonfinite float-to-
unsigned casts are outside the native suite's defined domain.

Independent original substitution, literal full-image prediction and production
linkage agree across the entire ELF with zero exclusions. The **380 changed
bytes** comprise 356 target code bytes, target extent 12->472, and the explicit
closed symbol-name ordering cycle D_800A1870/D_80099990/D_800428B8. All **5,948
other named functions**, all **712 production objects** except the target owner,
and **189,088 protected data bytes across 720 owners** remain fixed. Six deliberate
full-image corruptions are rejected. Conversion rows and the guard ledger are
unchanged.

The initial unpinned production Make began rebuilding old owners because the
shared headers and guard ledger are newer than their saved objects. It was
interrupted after 90 compiler invocations, before linkage. All frozen inputs
and 712 production objects were rechecked; any interrupted object outputs were
preserved and restored from the independently verified bank. The only changed
object was debugger_258ED0.c.o: a section-level audit proves 223 changed bytes
inside the non-allocated .mdebug section only; its function, bindings, allocation
metadata and every other section were identical. The established
fixed-dependency recipe then emitted exactly one target compiler invocation.
There were **91 compiler invocations across the two production attempts**; the
interruption is not reported as a one-compile run. See the separate interruption
audit and successful pinned build receipts.

The public focused tools suite was freshly replayed through independent primary
and private overlay namespaces before installation, after installation and at
the committed checkpoint. The real dirty tools sibling's status, HEAD and bytes
are preserved. Fresh standalone `make tools-check` passed. Source/bank guards
verify the frozen inputs; runtime suites use new outputs in each replay.

The focused suite is `python3 -B -m unittest
tools.tests.test_game_owner_sine_color_150f0e48 -v`, with CBFD_OWNER_SINE_OUT
set to a fresh child of the ignored private task folder. It requires the local
audited frozen-before bank and prepared retail input; it is not a standalone
test requiring no reference files. Detailed inputs and source/tool hashes are
in the committed tools manifest and private checkpoint receipts.

Graphify is refreshed by scoped AST reconciliation with old-node retention;
this is not a full-corpus re-extraction. Function detail stays in this note and
working indexes. Root README changes only the two aggregate status rows.
No Claude call, remote push, host source change or host Release build/launch.
Continue the remaining ordinary Game inventory, preserving parked/shared-frame
leads and frozen evidence banks. The wider 90% goal remains active.

Private evidence: `conker/build/game-owner-sine-color-updater-150f0e48-n223-private`.
