# Attached matrix effect callback byte match - 2026-11-30

`func_150C8730` in `conker/src/game/generated_F5800.c` now matches its complete
**104-word retail body and slot**, with the original **192-byte frame**.
Semantic C emits 97 words directly; seven expected-word guards normalize two
closed temporary-allocation ranges. No frame, branch, address, local home,
instruction count, insertion or omission is normalized.

Accepted production is **4,758/5,527 (86.09%) total**, **4,085/4,854 (84.16%)
Game**, Init **492/492**, Debugger **181/181**, zero address drift and **769
different**. This adds exactly one matching C function. **217 more** reach
4,975/5,527 and the active 90% goal. The previous accepted checkpoint is
[Note 2778](2778-game-power-routine-direct-byte-match-20261130.md).

## Source, ABI and compiler evidence

The original span is VA `0x150C8730..0x150C88D0`, ROM `0xF5BE0..0xF5D80`.
The callback returns `s32` and receives two pointers: a matrix context and an
actor. Local types name the recovered fields and preserve their O32 offsets:
context matrices at 0x34, actor unsigned kind at 0x84, attachment at 0x2D0,
and attachment height at 8. The recovered effect type names position and
rotation fields and retains the two signed halfword destinations at 0x76/0x7A.
Canonical function symbols remain unchanged.

The callback requires an attachment, then accepts kind 35 or kind 20 with
height greater than 10. It captures the current page byte, selects the second
matrix only for page zero, and calls `guMtxL2F`. It clears the first three
entries of the final matrix column and sets its final entry to one before
passing all nine output pointers to `func_1503E5F8`. A type-0x4E effect is
requested from `func_15073118` with the original eleven-word argument layout,
three late-read globals and lifetime 200. Position and rotation outputs are
stored in their original order. The stored Y rotation is reloaded, biased by
90 degrees, scaled by the late-read `D_800A04FC`, truncated toward zero and
stored as the same low halfword in both angle fields. Retail does not check
the factory return for null; no new check is added.

The historical best source reproduced 104 words with frame184 and 27 word
differences in the current complete owner. Source experiments recovered named
page, matrix selection, attachment, kind, effect type and scaled-angle locals.
The accepted shape has no arbitrary padding. A fingerprint-locked compiler
trace confirms **136 local bytes +48 outgoing bytes +8 saved bytes =192**,
with no temporary spill pool. Normal and traced compiler output code,
relocations, function extents and pools agree; the compiler executables remain
unchanged. The observation is private evidence, not a compiler modification.

The seven guards are at target offsets **0x05C,0x074,0x170,0x174,0x178,0x180,
0x184**. They rename V1 to A1 for the matrix base and commute ADDU operands;
rename the final multiply/truncate temporaries F0/F16 to F16/F18; and rename
the converted angle V1 to T7. These caller-saved ranges are defined and
consumed locally. Every guarded position has no relocation; all **13
relocation positions** remain unchanged. Independent symbolic blocks compare
memory effects, ordered floating operations and call arguments; three
supported-opcode controls fail effectively. Guard source/replacement words
are pinned in the packet and the seven-row suffix is appended to the exact
old guard prefix. Source SHA-256:
`2e63334c579548e654b124f8adf689c53a4300de136979cabb7ed08581df7a9a`.

An aligned ROM census finds no direct J/JAL references and one exact-word
function pointer: **ROM0x228CA8 / VA0x800841E8**, index10 of `D_800841C0`.
The original caller window `0x15030578..0x150305A0` loads the byte selector at
context+7, loads the table pointer, passes context/actor in A0/A1 via JALR,
and consumes the boolean in S2. This is a bounded caller-window proof, not
complete parent execution or an absence proof for computed references.

## Fresh qualification and production audit

- The complete raw owner retains **18 unchanged neighbors**, the existing
  **16-byte literal pool**, and the ring-updater pool checker. Both padders
  produce the same code, references and extents. Independent original-target
  injection produces the same whole owner. The actual **four-stage Make
  recipe** retains CC O2/g3/mips2/o32, pool check, generic padder and assembler;
  only private source/guard paths are redirected. Raw and actual compact
  output agree. No Makefile/profile/layout/ASM/conversion row is changed.
- **624 guest cases per four streams /2,496 executions** compare original,
  raw C and both padded outputs with an independent ordered matrix/effect
  model. Cases cover attachment/type/height gates, page0/1/255, two stack
  phases, four modeled rounding modes, helper clobbers, late global mutation,
  output/actor/global overlap and private incoming-home redirection. The raw
  stream agrees on public memory, calls, target FP operations, modeled FCSR,
  return and access trace; raw physical-register parity is not claimed.
  Original and both normalized streams also agree in complete literal state.
  **141 fault-prefix triples** agree. Six effective semantic controls fail.
  The corpus executes 103 of104 words; duplicate unreachable load0x150C8754
  remains statically exact. Four cases connect the original **45-word
  `guMtxL2F`** with independent signed16.16 matrix expectations.
- **12 caller cases /48 executions** exercise the actual eleven-word table
  dispatch/consumer window, including selector zero and callback index10,
  accepted/rejected actors, helper mutation and connected GU. Wrong selector
  field and wrong return consumer fail effectively.
- Actual typed SDK32 C passes **148 allocated-object cases at O0/O2/O3 /444
  executions**, strict aliasing, no inlining, trapping UBSan and explicit
  float-cast-overflow checks. All three provider contracts are checked and
  five compiled source controls return comparison failures. The freestanding
  fixture explicitly aligns its process-entry stack for the host SSE ABI.
- **16 actual GNU links** verify four independent entry/helper and data
  HI16/LO16 carry groups. Raw C equals its relocation prediction; deriving
  the seven guards gives the original stream; both padders match original.
  Both padders reject eight stale-word, duplicate, relocation-corrupt and
  out-of-bound guard variants.
- Independent original-assembly and C full-image links agree. The separate
  predictor reconstructs **every ELF byte, zero exclusions**: replace the
  416-byte target, update its extent12 to416, and explicitly reconstruct the
  finite five-name symbol/string rotation headed by `D_800A04F0`, including
  all five rewritten string references. **356 bytes change:318 code +38
  metadata**. All other definitions/loaded bytes and image geometry remain
  fixed. All **189,088 protected Game data bytes across720 owners** are exact.
- Four preinstall and three installed groups pass **sequentially in each
  tools root**; actual process intervals cannot overlap. Audited imports/data
  and printed report rows agree with zero comparison exclusions. The inherited
  dependency closure already covers all observed imports; no extra dependency
  was needed. Qualification pins 5020 inputs, 4591 raw copies
  and one explicitly decoded/verified gzip graph snapshot. Both native and
  packet preflights check the archived graph's compressed and logical hashes.
  The real dirty `64CBFD Tools` sibling retains its HEAD,356 dependency paths,
  two observed extra states and exact native Git status.
- Shared `make tools-check` passes. Production rebuilds only this owner;
  actual object and complete ELF equal their independent predictions. An
  actual-ELF recount confirms the numbers above. Only the source, seven-row
  guard suffix, tools pin and progress documentation are committed.

Decomposition and effect factory are opaque bounded contracts in the new
guest/native tests. Existing matrix-decomposer qualification is reused under
unchanged fingerprints rather than represented as a fresh full-helper run.
The factory provider's current zero-return C placeholder is not recovered by
this change; its original machine ABI returns a word-sized pointer. No runtime
claim is made for that unrecovered provider. Guest-only stack/global aliases
are not portable-C promises. Hardware FCSR, NaN payloads, nonfinite/out-of-range
portable C casts, full parent execution and gameplay acceptance are not claimed.
No host-port or frozen Release artifact is changed. No new Claude call was
needed; the historical frame advisory was reused without another same-question
call. Task-generated outputs were losslessly compressed with before/after
hashes to work within the current low disk space.

## Records and continuation

Tools commit `9b23b53a9fe037421c53756e824a1b42610f7ad6` precedes consumer installation. Packet:
`conker/build/game-matrix-effect-150c8730-n128-private/`. Reproducible suites:
`tools.tests.test_game_matrix_effect_150c8730_match` and
`tools.tests.test_game_matrix_effect_150c8730_installed`. The installed suite
executes the production object/ELF and live C definition. Source narratives
stay here; the root README changes only its aggregate matching rows.

Production ELF SHA-256:
`72ebf714bcd6d452be48fae00307a9522ca76ad00738cb8acb0bece1af51a908`.
Graph refresh retains all old IDs and classifies the current C definition;
the guarded refresh is scoped and is not claimed as full-corpus extraction.
The next step is to screen remaining small unmatched Game functions under
the same qualification gates. Keep `func_150A6760` and `func_1514EECC` private
or parked until there is a materially new explanation. The 90% goal remains
active.
