# 2859 - Sequence event search guarded C match

`func_15023BB0` in `conker/src/game/generated_50D80.c` replaces its zero-return
placeholder with the complete eleven-argument sequence event parser. Semantic
C emits **141 words/frame 16**. **18 proved guards** (17 replacements and one
duplicate-word omission) reproduce all **140 retail words** and their bindings.
The routine is guarded byte-exact; its raw C object is not byte-exact.

Retail span: `0x15023BB0..0x15023DE0`, prepared US span
`0x51060..0x51290`. The target retains `-O2 -g3 -mips2 -o32`. The existing
owner recipe also compiles a no-unroll object and selects only
`func_150241B4` from it. Both profiles and that selection remain unchanged.

## Recovered behavior and interface

The root is `D_800C3688[slot][index]`; the u16 limit comes from
`D_800C35D8[slot][index]`. Search begins after four eight-byte header records,
with the initial signed time from root+2. Records contain a signed tag,
unsigned delta, signed value and two signed filter bytes. The previous cursor
must be strictly below the candidate under the original unsigned comparison.
Each filter flag accepts 0 (ignore) or 1 (require equality); other values reject.

Zero-delta events share a timestamp. A zero-tag reset supplies a new signed
timestamp. The inner group scan tests an advanced event before handling its
reset, preserving its distinction from the outer opening check. The original
backed tail-delta read remains at the count boundary. Success publishes the
event pointer and returns time; failure clears output before loading the
selected slot's fallback. Incompatible output/global/record/home aliases are
qualified in the guest; native fixtures use typed records and disjoint output.

The function type preserves the existing caller's output-view typedef and
eleven words: previous cursor, tag, record index, output address, three filter/
value pairs, slot. The final word is at incoming SP+0x28. Shared headers and
caller declarations need no repair. Names/comments document the record fields,
filter domain and timestamp ordering.

## Guard provenance

IDO's raw entry computes zero from root minus itself and adds 32; it delays
the already-defined cursor's materialization. The closed entry normalization
materializes cursor=root+32 earlier, derives the same distance by cursor-root,
omits the later duplicate materialization and rebases the null-root branch.
The u32 ring identity preserves distance 32, including address wraparound.

A staged register cycle maps raw count V1 to A3, value A3 to T0 and time T0 to
V1. It begins after the original A3 output-argument capture; the early capture
is preserved. All other instructions follow that cycle without changing their
operations, and every branch edge follows the one-word offset mapping. The
omitted word has no branch entry or delay-slot role. There are no insertions.

The entry relation executes 1,024 full-word root/count samples (2,048 prefix
executions), including wraparound. Live values, all prefix RAM/accesses and
saved state agree. An early-role ABI-capture corruption rejects. Both original
unreachable words (indices 82 and 120) remain present and checked; static CFG
analysis and execution cover every other original word.

Thirty-three source forms and a no-unroll diagnostic did not recover the raw
140-word shape. The no-unroll diagnostic changes the existing neighbor, so it
does not replace the target's profile. An O1 diagnostic was rejected by the
preprocessor before compiling and is not profile evidence. Failed forms and
fixture corrections remain in the ignored evidence directory.

## Fresh qualification and scope

- Both complete padders reproduce the independent before-C/original-ASM
  substitution, retaining all ten neighbors, pools, bindings and 82 original
  jump-label exports. The existing no-unroll neighbor selector is included.
  The initial missing-selector replay failed closed and is retained.
- Two actual four-stage Make recipes use four private compiler invocations;
  all 11 functions in both raw profiles and both padded owners agree.
- Guest: 2,910 cases / 11,640 executions across raw C, retail and both guarded
  streams; signed results, outputs and every public byte agree. All guarded
  literal states/access order match retail. There are 122 fault-prefix triples,
  six effective semantic controls and four explicit tail-read fault controls.
  Raw private/fault-state identity is not claimed.
- Native32: 2,793 cases at each of O0/O2/O3 (8,379 executions), plus 2,793
  separate three-translation-unit LTO cases. Typed records, strict aliasing,
  trapping UBSan, endian conversion and pointer-result normalization pass.
  All 65 backed records and globals remain fixed. Six runtime controls and
  a wrong-arity compile control reject.
- SDK/ABI: 18 width, sign, record-layout and eleven-word function-type pins
  pass IDO/native32; both wrong-width controls reject. The output-view typedef
  is identical to the existing caller definition.
- Two complete original callers execute: `func_1501DAAC` (219 words) and
  `func_15023264` (86 words). Across 1,024 cases there are 4,096 connected
  caller executions, 1,024 independent reference caller executions and 3,584
  target entries at all seven call sites in these two callers. Used return,
  output consumers and eleven arguments agree. Two caller corruption controls
  reject. Color drawing is a bounded six-word service (64 occurrences in the
  original stream), not a rendering acceptance claim. The other 48 inventoried
  call sites in three large callers are retained but not dynamically exercised.
- All 141 source-word corruptions are visible or rejected in both padders:
  36 guarded preimage rejections and 246 visible unguarded changes. Six original
  binding mutations remain visible (12 checks), 36 injected guard bindings
  reject, and 18 changed relation inputs reject. Twenty real GNU links and
  60 guest rebase executions check HI16 carry at low halves 0, 0x7FF8, 0x8000
  and 0xFFF8, with actual rebased entry visits.
- Strict image prediction accounts for 382 changed bytes: 380 code and two
  target extent bytes (12 to 560). Zero exclusions or metadata permutations;
  all 5,948 other named functions and 189,088 protected Game bytes across
  720 owners remain fixed.
- Fresh primary and isolated sibling suites pass before and after installation;
  `make tools-check` passes. The real existing two-profile production recipe
  uses two compiler invocations. Every pinned input and all 712 objects are
  audited; only source, target guard suffix, target object and ELF change.
  Existing guard history, headers, Makefile, assembly and conversion rows stay
  fixed. The real dirty tools sibling is preserved.

Accepted total: **4,834 / 5,525 (87.49%)**. Game:
**4,161 / 4,852 (85.76%)**. Init492/492 and Debugger181/181 remain exact;
zero address drift,691different, **139 more** to the 90% threshold of4,973.
Root README receives only its two aggregate rows. No host edit/build/launch
occurred; the available host directory lacks source/Git/CMake here and its
Release remains frozen. Scoped Graphify reconciliation retains old IDs;
committed replays, immutable banks and drift controls close before another
target may be frozen. No push or gameplay/hardware acceptance is claimed.

## Review record and continuation

Codex is the sole writer. One attempted/completed packet-only Claude review
used the existing Pro route with effective tools=[]/mcp_servers=[]. Its proposed
statement-order fix was already disproved by candidate02; no suggested change
was adopted. Entry/role normalization comes from independent literal, data-flow
and execution proof. Packet/answer/disposition remain private. No second call.

Evidence: `conker/build/game-sequence-event-search-15023bb0-n210-private/`.
Continue ordinary remaining Game qualification after committed custody closes.
Preserve parked/shared/handwritten exclusions, private inputs, the dirty real
sibling and frozen host Release. The wider 90% goal remains active.

Baseline consumer: `64a9b47a0670e40cc45e50113e68cafdf13da58d`.
Baseline tools: `a729d67ac0206d8e9154e20c4b2068d5a240cadb`.
Selected source SHA-256: `dc2004b5408f8916652dd0f05973e25f2e6df3e9c3228251a4c8a8e562ba44bc`.
