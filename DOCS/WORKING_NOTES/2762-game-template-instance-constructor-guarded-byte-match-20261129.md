# Template instance constructor guarded byte match - 2026-11-29

Accepted production is **4,742 / 5,528 (85.78%) total**, **4,069 / 4,855
(83.81%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **786
different**. One exact C function is added. Conversion rows and denominators
are unchanged; **234 more** reach 90% at **4,976 / 5,528**. The goal stays
active. Tools commit `667351731751aedbe149c891f4c924f21ccdc464` preceded source installation.

`func_150121C0` in `conker/src/game_3F670.c` replaces its zero-return
placeholder with a semantic template-instance constructor. The body is
**105 words / 420 bytes**, VA `0x150121C0..0x15012364`, ROM
`0x3F670..0x3F814`. Its complete **108-word / 432-byte slot** includes three
zero alignment words. The historical symbol is retained; local names and
comments describe behavior without claiming original C names.

The routine initializes 112 bytes of a 124-byte mixed-width descriptor,
selects context zero, freshly reads X/Z from `D_80096550`, truncates both to
signed32 and finds the spatial leaf with `func_1510FD20`. It creates resource
33 with flags `0xC0500`, duration 300 and arguments `0,0,4,255,1`. Failure
skips every copy. Success copies the snapshotted incoming word to created
offset `0x170` and copies `D_80089470` into both 64-byte matrix blocks at
offsets `0x90` and `0xD0`.

The descriptor reserves twelve unwritten bytes: `0x59..0x5B`, `0x69`,
`0x6B`, `0x71`, and `0x76..0x7B`. The creation core copies all 124 bytes.
The C backing object therefore spans the complete descriptor; no short
object or zero-filled replacement is used. Declaration order recovers the
original **184-byte frame**, payload at **SP+0x34**, descriptor at
**SP+0x38**, and the complete S0/S1/S2/RA lifetimes and homes. MIPS tests
compare all twelve unwritten bytes against the same physical poisoned frame.
Portable C tests leave those bytes indeterminate and compare only initialized
bytes, avoiding an invented portable padding-value guarantee.

Semantic C emits **103 of 105 body words directly**. Two expected-word and
relocation guards swap the independent S0 zero initialization and S2 matrix
address completion. The words have disjoint register reads/writes, no memory
or control effects and no overflow trap. The LO16 relocation moves with its
instruction; HI16 remains paired. There are no inserted or omitted words,
FP rewrites, frame translations or compiler-profile changes. All branches,
calls, FP operations, descriptor/payload homes and loop words emit directly.

The only aligned original direct JAL is `0x15009800` in the complete
19-word `func_150097CC`; there is no aligned literal target pointer. The
parent does not read V0 or F0 after the call and is currently a void handler.
The recovered target interface is `void(s32)`. A local prototype is added
to `game_36680.c` so this call no longer relies on an implicit int return.
The creation-helper declaration and SDK32 hook use its actual `void *`
return type, matching `generated_15F680.c`; assigning the result to a byte
pointer emits the same instructions. The preceding private packet is retained
separately from the sealed provider-compatible snapshots.
All **82 raw caller-owner functions**, relocations, pools and non-debug
sections stay unchanged. Only raw `.mdebug` changes with the declaration;
the complete padded caller object is byte-identical before and after.
The parent's unused second formal and wider generic dispatch ABI remain
unchanged. Historical source spelling and absence of computed routes are
not claimed.

Per selected-tools-root preinstall replay:

- **2,160 guest executions** cover 720 cases on original/raw/projected
  streams. All 105 body words and 34 words in original context/creation
  wrappers and memcpy are exercised. The spatial lookup and creation core
  remain qualified interfaces; their complete implementations are not claimed
  executed. An independent scalar model checks calls, signed truncation,
  descriptor bytes, allocation outcomes, source-word snapshot, fresh matrix
  contents, saved state and complete public memory. Full final state and
  physical memory/access histories agree across all three streams.
- **156 access-cut triples** compare physical memory/access prefixes and
  register state; twelve executions connect the complete original direct
  parent. Five effective mutations reject flags, duration, payload source,
  matrix stride and loop count. Incoming-home mutation cannot alter the
  private source-word snapshot.
- **2,160 native SDK32 executions**, 720 at each O0/O2/O3, use the exact
  semantic body, separate caller TU, strict aliasing, LTO and trapping UBSan.
  The complete descriptor size and initialized field offsets are asserted.
  Initialized descriptor bytes, output bytes, call arguments and both matrix
  copies agree, with reserved bytes masked only in this portable C observer.
  Three complete semantic mutations fail. Native rounding modes are varied;
  the emitted MIPS FP instruction sequence itself is unchanged. Hardware
  R4300 exception/NaN/denormal acceptance is outside this qualification.
- Both complete-owner padders agree and reject stale expected words,
  stale relocation bindings and an added unexpected guarded relocation.
  **16 actual GNU links** cross four HI16/LO16 data seams and entry placements;
  original/projected streams bind identically and raw binding is independently
  predicted. GNU Make runs the unchanged three-command owner recipe without
  new diagnostics; the mixed caller recipe is separately exercised.

The compiler embeds compilation timestamps in raw `.mdebug`. The qualified
raw object is retained as an immutable snapshot; fresh Make output must
preserve every code, relocation and non-debug section, and its complete
padded object must equal the independent original reference. Raw timestamp
variation is not reported as a source regression or an excluded image byte.

An independently assembled original target in the unchanged owner produces
the same complete object and full ELF. The strict image prediction accounts
for every one of **322 changed bytes: 320 code bytes plus two symbol-size
bytes**. Target size changes from 12 to 420. There is no symbol serialization
permutation, excluded section or masked byte in this image comparison. All
other definitions, addresses/extents, objects and **189,088 protected Game
data bytes / 720 owners** are unchanged.

The packet contains 15 task files and twelve immutable qualified snapshots.
Primary and independently copied tools roots each pass four fresh preinstall
checks (eight total), with imports and data reads closed over the selected
root. Before each replay, native Windows verifies the same **4,679 inputs,
4,248 frozen snapshots and twelve qualified snapshots**. A fresh nonce and
hash bind that receipt to the selected root, manifest, input map, phase and
checker source. Four controls reject a wrong root, wrong manifest, stale
receipt and wrong phase. The full WSL fingerprint path remains available as
a fallback; this avoids slow repeated WSL path lookups without omitting an
input check. Each then passes two installed checks (four total): 720 fresh actual
production ELF/object/model executions and explicit fingerprinted reuse of
six immutable qualification reports. Reused evidence is not called fresh.
Shared tools checks pass. The actual dirty tools sibling is preserved.

Production Make, actual ELF recount and the all-input/changed-object audits
establish acceptance. Graphify receives a scoped AST refresh with every
incoming graph ID and qualification/classification field retained after
actual hook writers terminate; this is not full-corpus extraction. The
checkpoint bank and replay receipts are under
`conker/build/game-template-instance-constructor-150121c0-private/`.

No Claude calls were needed. Host applicability is sampled read-only; no
host source/build/launch changes are made and Release remains frozen.
Local tools and consumer commits are kept; nothing is pushed. Root README
changes only two aggregate rows; five concise indexes link to this note.
Keep `func_1514EECC` parked and preserve the existing mixed-boundary handoffs.
