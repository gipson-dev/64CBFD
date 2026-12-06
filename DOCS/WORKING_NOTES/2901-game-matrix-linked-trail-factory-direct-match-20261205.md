# Matrix-linked trail factory - 2026-12-05

`func_15107C1C` in `conker/src/game/generated_133190.c` replaces a zero-return
placeholder with the complete attachment-linked trail factory. All **139 words
/ 556 bytes** at `0x15107C1C..0x15107E48` emit directly from semantic C, with
the original **296-byte frame** and all six ordinary JAL bindings. No target
guards, insertions or omissions are needed; the complete guard ledger is unchanged.

The accepted production recount is **4,874 / 5,525 (88.22%) total** and
**4,201 / 4,852 (86.58%) Game**. Init remains 492/492 and Debugger 181/181;
address drift is zero, with 651 still different. The 90% goal remains open:
**99 further accepted matches** are needed to reach 4,973/5,525.

## Recovered interface and behavior

The pointer-return interface has fourteen O32 words: actor, byte attachment
index, input point, signed-short heading, pitch and duration, segment count,
float width and spread, signed-short minimum and maximum, color-byte pointer,
byte priority and signed context. A missing actor model returns NULL; retail
does not add a NULL-actor check.

The 24-byte link captures the actor pointer, its identity byte at offset 4,
the original three-float input point at offset 8 and the attachment byte at
offset 20. The point is captured before calling `func_15107F54`, which receives
the original input pointer. The exact existing `func_15107E48` consumer reads
those same link fields; its body and dependencies are pinned and unchanged.

The shared 80-byte `MapTrailPacket` receives duration, enabled state, flag 1,
segment count, width, spread, minimum, maximum, four color bytes and state 3.
Duration -1 becomes 300 with enabled clear. The attachment transform supplies
the first point; `func_15143794` supplies a unit direction. The fifteen-word
trace call uses a 300-unit range. A hit supplies the trace endpoint; a miss
still creates a trail using the first point plus 300 times the direction.
`func_15107AE0` fills the two intermediate points. Allocation requests 24 extra
bytes, and a successful allocation receives the captured link through its
current extra-data pointer. The allocated record pointer is returned.

## Focused qualification

The complete aligned ROM scan finds one direct JAL at ROM `0x123C88`, VA
`0x150F67D8`, in the 221-word unmatched `func_150F64DC`. No aligned literal
function-pointer word or J transfer to this entry was found. The actual
43-word argument/continuation window `0x150F6748..0x150F67F4` runs 96 cases /
480 executions, checking all fourteen forwarded words and the parent and
child floating-point state. Both post-call branches are covered. Replacing
the unused return with 0 or `0xFFFFFFFF` leaves the continuation observables
unchanged. The window reaches 132 child words; full parent execution is not claimed.

The independent guest contract runs 420 cases / 1,260 executions across
retail, raw C and padded C. All 137 reachable words are visited; words 13 and
35 are duplicated unreachable instructions in all three identical streams.
The checks cover model absence, duration boundaries, trace hits and misses,
allocation failure and success, all four color alignments, two stack phases,
all four rounding modes and opaque provider mutations. Complete memory,
registers, calls, access traces and floating-point state agree. The guest
checks all 80 packet, 24 link and 100 trace bytes, including varied unwritten
stack bytes. Raw relocation-aware instruction equality also preserves the
literal program beyond the finite semantic corpus.

Native SDK32 qualification runs 512 cases through direct and volatile typed
callers at O0, O2, O3 and LTO: **4,096 executions**. Target, providers and typed
fourteen-argument caller compile separately with strict aliasing, trapping
UBSan, floating-point rounding enabled, contraction disabled and LTO type
checks. Full public state, call arguments, initialized packet/link bytes,
floating-point status and pointer return are compared at every call and at
return. Actual byte-array color objects cover every alignment; actual point
objects test the captured snapshot independently of later provider mutations.
All seven negative controls fail comparison as intended: model gate, duration,
enabled byte, segment count, state, extra-data size and fallback range.

Native comparison observes 73 initialized packet bytes and 18 initialized
link bytes. It makes no claim about the seven unwritten packet bytes
`3,53..55,77..79` or six unwritten link bytes `5..7,21..23`. Guest literal
checks separately compare all thirteen. Output buffers are not read before
initialization in the native harness. Native floating-point coverage is a
finite valid-object, finite-binary32 domain; masked SSE reference behavior
does not establish R4300 hardware trap or gameplay acceptance. New native
transcripts are compared literally and archived losslessly with gzip.

Literal first-access qualification checks 277 cut pairs, 277 sparse-memory
pairs and 40 invalid pointer/stack pairs, 35 reaching a fault. Six ordinary
JAL bindings are independently rebased through sixteen actual GNU links
across four address seams. No fixed numeric helper aliases are used.

## Owner, full image and adoption

Both complete padding routes equal a separately assembled original-function
substitution in the frozen owner. All 36 other functions, four GLOBAL_ASM
references, allocatable pools, register metadata and the `D_800A2420` binding
remain fixed. The existing retail O2/g3 MIPS2 O32 compiler profile is retained.
Direct equality includes relocation identities, not only addresses bound at
one production base.

Actual five-stage baseline and selected owner recipes are checked, with one
IDO invocation each. All 712 production object fingerprints are audited.
Independent baseline, original-substitution and candidate full-image links
agree with a zero-exclusion predictor. The complete ELF changes **445 bytes**:
443 function-code bytes and two symbol-extent bytes, changing this function's
extent from 12 to 556. All 5,948 other named function addresses, extents and
bodies remain fixed. All 720 protected data owners / 189,088 bytes remain
exact. The ELF does not grow and no symbol/string permutation is needed.

The predicted and adopted ELF SHA-256 is
`8c986da42df912987c5dc0bebb9792a6d3ab047bb6682dbe0f6b021001c69aa4`.

The focused five-group suite passes before and after installation in both
the embedded tools namespace and a frozen overlay qualified against the
real sibling's dependency fingerprints. Conflicting sibling work remains
untouched. `make tools-check` passes. Committed audits reuse the installed
receipts only after checking exact source, task, fixture and ELF fingerprints;
unchanged broad suites are not called fresh. The production build compiles
one owner through its five stages, then recounts the actual linked ELF.

The tools packet is committed before the consumer adopts its pin. Detailed
updates stay in this note and DOCS indexes; the root README changes only two
aggregate status rows. The scoped Graphify refresh reconciles 33 C definitions,
four GLOBAL_ASM references and nine task Python files, retains every old node
ID and neighbor qualification, and observes detached hook writers finishing
before final publication. It is not a full-corpus extraction.

## Evidence and continuation

The local licensed-input packet is under
`conker/build/game-linked-matrix-trail-factory-15107c1c-n253-private`:
`caller-census.json`, `objects-screen.json`, `semantic-screen.json`,
`native-qualification.json`, `caller-screen.json`, `fault-qualification.json`,
`rebases.json`, `actual-Make-and-links.json`, `image-qualification.json`,
`production-audit.json` and the two namespaces' suite receipts. Final closure
adds `committed-input-audit.json`, `final-checkpoint.json`,
`continuation-audit.json` and `CONTINUE_COMMITTED.md`. Preserve the frozen
baseline and independent private-artifact bank. No remote push, host-port
change, host build or frozen Release launch is included.

The next read-only lead is `func_151072BC` in the same owner. It remains an
unmodified zero-return placeholder with no candidate or matching credit.
Query Graphify, freeze a fresh task, and recover its complete body, incoming
interface, helpers and callers before installing or counting anything.
