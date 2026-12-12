# Game coordinate-key window guarded match

Verified: 2026-12-12. Target `func_1501FFE8`, VA
`0x1501FFE8..0x15020388`, ROM `0x4D498..0x4D838`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The former zero-return placeholder now gathers the four neighboring XYZ control
points used by sequence interpolation. Its interface remains
`s32(f32 (*matrix)[3], u8 *keys, s32 frame, s32 count)`. The original address name
is retained for cross references, with descriptive locals and source comments.

Each key is eight bytes: signed 16-bit X/Y/Z at offsets 0/2/4 and the existing
unsigned flag at 6. The owner-local view replaces only the six-byte padding with
those coordinates; its extent and flag are unchanged. All 56 other function
bodies and interfaces, shared SDK headers, original assembly, layouts, retained
data and conversion rows stay fixed.

## Recovered behavior and source profile

When `frame - 1` is nonnegative, the window starts there, writes three points
from row zero and sets flags 7. Otherwise it starts at `frame`, writes two points
from row one and sets flags 6. The signed `frame + 2 < count` test adds one key
and flag 8 when the following point exists. Each signed coordinate converts
exactly to float32. A missing leading endpoint copies row one to zero; a missing
trailing endpoint copies row two to three. Returned flags are 6, 7, 14 or 15.

The simple semantic for-loop emits the retail remainder strip, four-record
unrolled loop, peeled final iterations and repeated FPR18 conversions under
IDO 5.3 O2/g3, MIPS2/O32 with loop unrolling enabled. It produces all 232 words
and the original eight-byte frame. The established owner profile disables
unrolling for its already matched neighbors. An appended ordinary Make rule
therefore compiles both profiles and selects only `func_1501FFE8` from the
unrolled object with the existing `--function-object` mechanism. Every neighbor
continues to come from the established no-unroll object. The natural no-unroll
87-word and explicit-batch 227-word screens remain private and uncredited.

## Exact instructions and guards

There are 207 directly matching words. Twenty-five expected-word guards derive
the remaining words from closed previous-key/flag/cursor register lifetimes,
two independent GPR-update cycles and the equivalent saved-S0 epilogue. The
proof preserves every ordered memory access and float conversion; only
independent integer updates cross an FPR18 conversion. The epilogue checks both
branch edges and restores the same saved register exactly once. Sixteen
instruction controls are rejected. No instructions are inserted or omitted;
there is no slot growth, alignment tail or retired guard. All 777 prior owner
guard rows remain an exact byte prefix.

Both complete owner padders select the same root-only profile and equal an
independently assembled original-function substitution. All 56 neighbors,
bindings and pools remain fixed. There are no external relocations in this
leaf. Sixteen GNU links pass; 52 stale expected-word/binding checks and three
replacement/stub controls reject the incorrect object or manifest. Fifteen SDK
layout/width/sign pins and five wrong interfaces produce 40 hard rejections
across IDO and native compilers. The complete positive owner compiles quietly.

## Execution and real caller evidence

An independent sequential signed-coordinate model passes 1,192 cases and 3,576
complete original/raw/fitted executions. Complete guest RAM and the ordered
memory-access traces agree across all three streams. Original/fitted complete
register, HILO, condition and call state agrees literally. Every input byte,
unchanged byte and output float bit is compared exactly. Coverage includes
signed-halfword extremes, three public key/output alias arrangements, incoming
stack phases 0/8, signed full-word count boundaries and 40 binary signed-wrap
index probes. Six selected runs fire 155 actual access cuts with literal
original/fitted states. Another 272 actual private output aliases produce 256
returns and 16 identical saved-state assertion failures.

A repeated aligned full-ROM census finds exactly four direct JALs and no
aligned function-pointer literals. Each complete original parent matches ROM:

| Parent | Complete words/frame | Executed original window | Output offset |
| --- | ---: | --- | --- |
| `func_1501F72C` | 344 / 136 | `0x1501F8C8`, 8 words | SP+0x48 |
| `func_1501FE68` | 96 / 136 | `0x1501FF8C`, 6 words | SP+0x30 |
| `func_15020388` | 316 / 352 | `0x1502047C`, 11 words | SP+0x128 |
| `func_15020878` | 403 / 288 | `0x15020928`, 11 words | SP+0xE8 |

The four windows and complete leaf pass 432 cases and 1,296 executions. The four
GPR arguments, actual JAL delay operations, unsigned-halfword count widening,
complete outputs, return flags and saved ABI state are checked. Continuations
stop before the remainder of each parent; complete parent execution is not
claimed by these call-window tests.

Fresh original MIPS runs produce 288 native vectors with lossless 864-byte
before/after wires: all 96 key records and eight output rows. Valid interior key
pointers permit the tested negative indices while keeping every access within
the actual key array. Input and output typed objects are disjoint. The verbatim
selected body, separately typed caller and driver compile in three translation
units at O0, O2-LTO and O3-LTO. All 2,592 calls pass with strict aliasing, UBSan
traps and fatal LTO type checks. All bits are literal; no NaN or pointer masks
are used. Thirteen defined C controls exit with the expected mismatch codes.
Array guard words and complete before/after wires are checked. The freestanding
i386 entry aligns its stack. A stopped first fixture exposed an LTO-discarded
driver entry; marking only that fixture entry used/externally visible fixes
the harness without changing candidate or production C.

Incompatible typed aliases, output pointers into the stack/saved state and
overflowing signed C indices are binary-only probes. They are not portable C
or native-domain guarantees. Raw complete fault-register parity, FCSR/traps,
asynchronous observation, hardware and gameplay are outside this qualification.

## Actual Make, all objects and complete image

The real isolated owner recipe executes both IDO profiles and the production
padder/assembler. Its output equals the independent original substitution.
The complete predicted image changes 714 bytes: 712 target instruction bytes
and two bytes in its function-size symbol. There is no image growth, symbol
permutation or exclusion. All 5,947 other named function bodies, addresses and
extents remain fixed. All 189,088 protected data bytes across 720 owners match.
Five deliberate undeclared image changes are rejected.

A separate private `-W Makefile` stress plan additionally builds three existing
objects.
Their original recipes are executed privately and independently repeated using
the frozen original Makefile. The two audio objects are whole-byte identical.
The debugger object's code, data, relocations, symbols, register information and
every non-debug section remain literal. Its private build directory changes
debug path strings; both independent private objects differ only in 44 parsed
ECOFF file-descriptor compile timestamps. The private metadata and exact object
container geometry are accounted for, with five corruption controls. An
independent complete link including those objects still equals the target-only
image prediction. No object or section is omitted from the audit.

The ordinary production Make executes **705 IDO invocations** with
zero force-old overrides: all 704 earlier profiles and the one selected root
compile. Its exact command multiset is independently checked. The conservative
708-command private dry run forced a Makefile change; the actual ordinary build
leaves those three extra objects untouched. The production debugger object,
including its original 280524-byte container and all metadata, remains
whole-byte identical. The first completed Make's validator stopped on an
incorrect assumption that it had been rebuilt. Resumed validation checks the
completed actual build, complete image and command multiset without replaying
or forcing that build. Both original receipts remain banked and distinguishable.
All 1,455 production objects are audited: the root changes as declared and all
other 1,454 remain whole-byte identical. The resulting ELF equals the independent
prediction. The linker map and conversion rows remain fixed. A subsequent
ordinary Make requires zero compiler invocations. Existing recipe-override and
legacy CRLF compiler warnings remain separate from these matching results.

## Reproduction, banking and review

The 18-file `game_coordinate_window_1501ffe8_match` tools family runs seven
focused roles in both the embedded tools namespace and an independently copied
sibling overlay, before and after adoption. These are fresh role runs in the
prepared US checkout using pinned local inputs and independent output children;
they are not a claim that private ROM/build artifacts ship in an unprepared
clone. The actual private Make, all-object and complete-image receipts are
explicitly reused under hashes while the cold image prediction is recomputed.
The final manifest replaces only the conservative plan receipt with the measured
705-command receipt; all 17 executable task Python files are unchanged. The pre-
install seal remains banked and both final post suites run fresh. Shared checks
and 10,650 unchanged helper/fixture fingerprints are refreshed in
both namespaces. Unchanged broad suite receipts are explicitly reused.

Run the prepared local focused suite with a fresh child output directory:

```sh
CBFD_COORDINATE_WINDOW_1501FFE8_OUT="$PWD/conker/build/game-next-function-1501ffe8-n357-private/review-fresh" \
python3 -B -m unittest tools.tests.test_game_coordinate_window_1501ffe8_match -v
```

The private bank is read back before installation. All later post-replay files,
final task files, commits and graph are retained and read back in the final
checkpoint bank. Ordinary Graphify update is attempted; its known fail-closed
scope limitation is handled with explicit scoped AST reconciliation retaining
every old node ID and all 33 N327 annotations. This is not full-corpus extraction.
Tools are committed before the consumer and its tools pin; neither is pushed.

The sibling tools checkout's 358 existing dirty states remain untouched. The
read-only sibling host sample still has an empty generated leaf stub and does
not establish active build provenance. No automatic host patch applies here;
host source, frozen Release, executable state and saves are unchanged. Four
older private holds and the final 27 assembly-boundary inventory remain
uncredited and intact. Codex owns implementation/validation; Claude budget and
calls are zero because direct local evidence resolves the task.

Fresh actual recount: Total **4,962 / 5,527 (89.78%)**, Game
**4,289 / 4,854 (88.36%)**, Init **492 / 492**, Debugger **181 / 181**,
zero address drift, **565 different**. Intermediate 90% needs 13 more.
The active 95% goal needs **289 more** to the current 5,251-function threshold.
Continue with fresh qualification of `func_15020388` and the remaining sequence
owner work; the wider goal remains active.
