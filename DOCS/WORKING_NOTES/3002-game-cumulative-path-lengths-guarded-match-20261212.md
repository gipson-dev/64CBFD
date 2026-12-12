# Game cumulative path-length initializer guarded match

Verified: 2026-12-12. Target `func_15020388`, VA
`0x15020388..0x15020878`, ROM `0x4D838..0x4DD28`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The zero-return placeholder is replaced by the complete cumulative length-table
initializer for a signed-coordinate sequence path. The recovered interface is
`void(s32 index, s32 group)`. Its original address name is retained for reliable
cross references; descriptive locals and comments explain the behavior. Only
this routine, its descriptive comment and its typed forward declaration change.
The controller's source body and all 56 neighboring routines remain fixed.

## Recovered behavior

An unsigned key count below two returns without touching runtime storage.
Otherwise the routine marks the cached frame invalid, clears the running total
and walks each adjacent pair. It captures the current key's unsigned flag before
calling the real `func_1501FFE8` coordinate-window helper, then stores the total
at the segment's length-table entry. A nonzero flag selects the straight-line
distance. Zero selects a Catmull–Rom cubic, using four private XYZ coefficient
arrays and alternating three-coordinate sample buffers. The final table entry
and runtime duration receive the completed total, followed by cache invalidation.

The cubic parameter starts at `0.01f` and advances by repeated float additions.
Replacing this with integer sample/100 changes numeric results. The recovered
literal for-loop naturally emits three distinct `0.01f` pool words, corresponding
to retail `D_800969E0`, `D_800969E4` and `D_800969E8`, each `3C23D70A`. These
existing protected words are reused; no data bytes are appended. An early
global-variable spelling incorrectly encouraged the compiler to cache the step.
That screen remains private. The curved squared-distance sum is X+(Y+Z), while
the straight branch uses Z+(X+Y); their floating associations remain distinct.

## Source shape, exact body and guard scope

Both complete IDO 5.3 owner profiles compile with the existing Make recipe. The
main O2/g3, MIPS2/O32 no-unroll profile provides this routine and the established
neighbors. The existing auxiliary unrolled profile still supplies only
`func_1501FFE8`. The Makefile, profile flags, shared headers, layouts, retained
assembly and conversion rows are unchanged. No source padding, invented frame
fields or frame-size replacement is used.

The complete C emits 316 words and the original 352-byte frame. There are 155
same-position words already equal after binding. The 164 guarded rows include
three relocation-only rows: 152 raw words pass through untouched and 164 rows
are checked. All 802 prior owner rows remain an identical byte prefix. The new
rows normalize closed GPR capture homes, FP register/scheduling roles and the
literal-pool bindings. No instruction is inserted or omitted; no guard is
retired and no slot grows.

The 85-word opening and 41-word tail close under explicit register/home maps.
The remaining cubic/linear region has a separate symbolic FP comparison. Each
coordinate output of the proved child is an independent finite signed-key
float. Two-operand add/multiply commutation is permitted, but association is
never changed. An explicit conditional expression merges every zero-distance
diamond, allowing independent zero/nonzero samples. The bounded control cases
exercise straight/curved transitions and carry the exact symbolic total across
segments. The proof does not claim all-input pointer/control enumeration or
FCSR/trap equivalence. Fifteen actual instruction/role controls are rejected.

Both full-owner padders equal an independently assembled original-function
substitution. All 56 neighbors, existing key-window selection and padded pools
remain fixed. Seven external bindings and 13 relocation records pass 16 GNU
links with independent symbol rebases and high/low carries. All 330 stale-word
or binding checks and three replacement/stub controls reject incorrect inputs.
Thirteen SDK layout pins and three wrong interfaces produce 32 hard rejections
across IDO and native compilers. The complete positive owner compiles quietly.

## Execution and caller evidence

The independent binary32 model and real 232-word coordinate helper pass 69
ordinary guest cases and 138 original/raw executions. Every public byte,
distance bit, call and saved register is checked without a tolerance. All 316
retail words are visited. The complete public wire is 3,248 bytes. Coverage
includes empty/one-key early exits, curved and straight segments, mixed flags,
zero-length paths, signed-coordinate extremes, both groups, multiple record
indices and incoming stack phases 0/8.

Original/fitted literal checks fire 1,569 actual access cuts across three runs.
Another 376 private table-output/key-input aliases produce 332 returns and 44
identical saved-state assertion failures. Those probes compare complete memory,
GPR/FPR, HILO, condition, calls, trace and PC/delay observations. Private aliases
are binary-only; raw complete fault-register or portable C alias parity is not
claimed.

A fresh aligned full-ROM census finds one direct JAL at ROM `0x4AE90`, VA
`0x1501D9E0`, and no aligned function-pointer literals. The entire 473-word,
120-byte-frame `func_1501D348` parent matches ROM. Its authentic ten-word loop
at `0x1501D9D4..0x1501D9FC` executes with the root and real helper connected:
108 cases, 324 original/raw/fitted runs. The two integer arguments, actual JAL
delay operation, unsigned group-count reload, loop continuation and saved
window ABI agree. The caller ignores the return; the proper root API is void.
The remainder of the complete parent is not executed by this window suite.

Fresh original connected MIPS runs provide 160 literal native vectors. The
selected root, real coordinate-helper C and a typed caller/driver compile in
three actual SDK32 translation units at O0, O2-LTO and O3-LTO. All 1,440 calls
pass with strict aliasing, UBSan traps and fatal LTO type errors. The explicit
endian codec preserves all distance bits and complete item/key/count/record
canaries. Expected pointer fields contain the actual native pointers; no NaN or
pointer masks are used. Eight defined C controls fail with expected mismatch
codes, including wrong step, coefficient signs/scales, axis, cache and final
stores. The native domain uses valid disjoint typed arrays with finite signed
key coordinates. Hardware, gameplay, asynchronous state and FCSR are outside
this qualification.

## Build, complete image and adoption

The real isolated Make executes both IDO profiles, the production padder and
GNU assembler, then links the complete image. The independent predictor changes
exactly 1,040 bytes: 998 target code bytes and 42 bytes of declared symbol
metadata, including a closed two-symbol serialization permutation. There is
no ELF growth or image exclusion. All 5,947 other named function bodies,
addresses and extents remain fixed. All 189,088 protected data bytes across
720 owners match. Five undeclared-byte corruption controls are rejected.

The frozen clone's dry plan contains three extra old debugger/audio compiles
because its content-addressed backing files retain different timestamps. The
debugger trace names `include/functions.h`; both audio sources have frozen
timestamps after their frozen objects. This stopped 708-command clone plan is
retained. No extra clone compilers run. The actual consumer's read-only plan
and ordinary production build both execute exactly **705 compiler invocations**,
matching the previous actual command multiset with zero force-old overrides.
The Makefile remains byte-identical. All 1,455 objects are audited; every other
1,454 object, including the debugger's complete metadata, is whole-byte
identical. The final ELF matches the exact prediction. The linker map and all
conversion CSVs are unchanged; the next dry run requires zero compiles.

The 17-file `game_path_lengths_15020388_match` family is replayed in both tool
namespaces before and after adoption. All seven roles pass each time. Shared
checks also pass, with 10,668 unchanged helpers/fixtures freshly fingerprinted;
unchanged broad suites are explicitly reused. The sibling overlay contains
2,972 independent copies of identical real-sibling files and 7,869 frozen
read-only dependency links. The real sibling's 358 dirty states stay intact.
The private bank `private-bank-v53.zip` is independently read back before any
production source replacement. Every planned overwritten output is detached
from frozen hardlinks before the two qualified files are atomically installed.

Source SHA-256: `95bb59d92c4bdb151f5c8ad131eb82355e997a171b4552ba1249d76bbe6ce792`. Padded owner:
`b7837cde85ad277d24b5508c298eed9caafb3d9914bbc37cbe66ce02d7cc18aa`. Production ELF:
`878e04371a32963281d898ef038c6fc8f027b480c71057ca53d20764eacbf483`.

Fresh production recount is **4,963 / 5,527 (89.80%)** overall and
**4,290 / 4,854 (88.38%)** in Game. Init is 492/492 and Debugger 181/181;
address drift is zero and 564 converted functions still differ. The active
95% goal needs **288 more** to the current 5,251-function threshold. The 90%
threshold is an intermediate milestone, needing 12 more. Graph publication,
tools-first commits and final archive receipts accompany this checkpoint.

The sampled sibling-host scene routine is still an empty stub and active host
build provenance is not established, so an automatic host source patch is not
applicable. Host files, Release and saves are unchanged. One bounded packet-only
Claude advisory was used; its single-register-cause explanation was not accepted
as proven. Independent source experiments and the execution/symbolic gates
establish the selected result.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_15020388`.
- [ ] Query and qualify `func_15020878`, then continue ordinary Game matching.
- [ ] Keep N330/N332/N339/N344 private and uncredited; retain the final27 ASM boundaries.

The next candidate receives no credit until its own complete acceptance gates
pass. Preserve all banks, frozen baselines, failed screens and live sibling work.
