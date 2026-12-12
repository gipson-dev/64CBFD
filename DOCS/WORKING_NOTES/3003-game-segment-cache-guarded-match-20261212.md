# Game segment-cache builder guarded match

Verified: 2026-12-12. Target `func_15020878`, VA
`0x15020878..0x15020EC4`, ROM `0x4DD28..0x4E374`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The zero-return placeholder is replaced by the complete segment coefficient and
distance-sample cache builder. Its recovered interface is
`void(s32 index, s32 frame, s32 group)`. The original address name is retained
for reliable cross references; descriptive locals and comments explain the
behavior. Only this body, its comment and its typed forward declaration change
in the owner. The evaluator caller and all 56 neighboring source bodies remain
fixed. One Makefile argument selects this root from the existing auxiliary
unrolled object, alongside the already-qualified coordinate helper.

## Recovered behavior

The selected frame is compared as a signed word against the unsigned 16-bit
key count minus one. A frame at or above that limit returns without changing
runtime storage. Otherwise the routine captures the frame's accumulated distance
and unsigned key flag, initializes its alternating sample index, and calls the
real 232-word `func_1501FFE8` coordinate-window helper. The flag is captured
before that call, and the child's return value is ignored.

For a zero flag, the four points form Catmull-Rom cubic coefficients. Each axis
writes base, tangent, quadratic and cubic coefficients to the corresponding
runtime rows. The first scratch sample receives the accumulated frame distance.
The curve parameter starts at `0.01f`, advances through repeated float additions
and runs while it is at most one. Every sample uses the original X+(Y+Z)
squared-distance association, skips a zero-distance square root, adds the new
distance and stores the accumulated total. This produces 101 table entries,
including the initial distance. An integer sample/100 substitution is not used.

For a nonzero flag, the next accumulated distance minus the captured distance
is the segment length. Retail fills 101 entries with `i * length / 101.0f` for
`i` from zero through 100. This is a relative ramp; it does not add the captured
starting distance. The original divisor and loop endpoint are preserved.
Both completed branches store the low byte of the selected frame in the cache.

## Natural source shape and normalization

The selected complete C naturally emits 403 words and the original 288-byte
frame under the existing default-unrolled O2/g3 MIPS2/O32 profile. The private
point buffer remains at entry SP minus 56, and the coefficient and alternating
position arrays occupy the original homes. Pairing each coordinate subtraction
with its square inside the sample loop restores the caller-saved F18
accumulator and its genuine spill across the coordinate-helper call.

The first complete semantic screen emitted 398 words with the same frame, but
kept the accumulator in a callee-saved register and used a different escaped
buffer address. It remains private. No source padding, volatile workaround,
invented frame field or frame-size replacement is used. The main no-unroll
profile emits 336 words for this root and is not selected. Both existing
compiler profiles and their two compiler invocations are retained; only the
padder's root selection gains one argument. Shared headers, layouts, retained
assembly and conversion rows are unchanged.

There are 68 unchanged raw words and 335 expected-word guards. The complete
403-word normalized body is byte-exact. All 966 prior owner guards remain an
identical byte prefix. New rows normalize compiler register/scheduling choices,
three closed capture homes (flag 0x94 to 0x84, sample byte 0x11B to 0xCF and
distance 0x11C to 0x98), and the original literal binding. No instruction is
inserted or omitted, no guard is retired and no slot grows. The new compiler
pool word is `3C23D70A`, bound to existing protected `D_800969EC`; no data is
appended to the image.

Whole-function symbolic FP comparisons use 64 independent item words and 12
independent finite signed-key coordinate outputs. Eleven bounded control cases
include both groups, record 29, unsigned counts 32768/65535, early exits and
curved/straight paths. Each zero-distance diamond is merged with an explicit
conditional expression. Two-operand add/multiply commutation is allowed;
association is never changed. Public writes, input read multisets, saved ABI,
calls and complete private coefficient/position/point payloads agree. This is
not all-input pointer/control enumeration or FCSR/trap equivalence. Twenty
effective instruction/role controls reject wrong inputs.

Both full-owner padders equal an independent original-function substitution.
All 56 neighboring routines and the real coordinate-helper selection remain
fixed. Five external bindings and nine relocation records pass 16 GNU links
with independent rebases and high/low carries. All 672 stale-word/binding
checks and three replacement/stub controls reject bad inputs. Fifteen SDK
layout pins and three wrong interfaces produce 36 hard rejections across IDO
and native compilers; the positive complete owner compiles quietly.

## Connected execution and its limits

The independent binary32 model and real coordinate child pass 93 ordinary
guest cases and 186 original/raw runs. All 6,832 public bytes, float bits,
calls and saved registers agree without tolerance. The cases visit 402 of the
403 retail words; the remaining likely-delay load belongs to the unreachable
fixed-literal loop-skip path and is retained by the literal body comparison.
Cases cover zero/one-key exits, both branch types, zero-distance points, signed
coordinate extremes, both groups, record 29 and incoming SP phases zero/eight.

Original/fitted checks fire 2,736 actual access cuts and compare complete memory,
GPR/FPR, HILO, condition, calls, trace and PC/delay observations. Another 468
private item-input, sample-output and key-input aliases produce 430 returns and
38 identical assertion failures. These aliases are binary-only. Portable C
private aliases and raw complete fault-register parity are not claimed.

A repeated aligned full-ROM census finds one direct JAL at ROM `0x4CD20`, VA
`0x1501F870`, and no aligned function-pointer literals. The complete 344-word,
136-byte-frame `func_1501F72C` parent is verified against ROM. Its authentic
28-word cache gate at `0x1501F820..0x1501F890` passes 92 cases and 276
original/raw/fitted runs with the root and real helper connected. The three
integer GPR arguments, unsigned cache byte, full-width frame distinction,
actual floating-point JAL-delay store, continuation and saved window ABI agree.
This window suite does not execute the complete parent.

Fresh original connected MIPS runs supply 152 literal native vectors. The root,
real coordinate-helper C and typed caller/driver compile as three actual SDK32
translation units at O0, O2-LTO and O3-LTO. All 1,368 calls pass with strict
aliasing, UBSan traps and fatal LTO type errors. The explicit endian/pointer
codec checks complete item, sample, key, count, record and global-pointer
canaries. No NaN or pointer masks are used. Eight defined C controls fail with
expected mismatch codes. Native checks cover valid disjoint typed arrays,
nonnegative frames and finite coordinate/item inputs. Negative frames, private
aliases, FCSR, hardware, gameplay and asynchronous state are outside that domain.

The first native O2-LTO link diagnosed a potentially uninitialized point row
after inlining the general coordinate child across an unrestricted negative
frame path. O0 had passed all vectors. The corrected harness preserves the
actual root/child call boundaries with entry-only noinline/noclone attributes.
Production C, warning settings and outputs are unchanged, and no initializer
or output mask was added. The failed diagnostic and correction are retained.

## Build, complete image and adoption

The isolated actual Make runs both IDO profiles, the production padder and GNU
assembler and links the complete image. Independent original substitution and
image prediction agree on exactly 1,290 changed bytes: 1,288 target code bytes
and two function-size metadata bytes. There is no symbol permutation, ELF
growth or exclusion. All 5,947 other named function bodies, addresses and
extents stay fixed. All 189,088 protected bytes across 720 owners match, and
five undeclared-byte corruption controls reject changes.

The actual consumer plan includes the Makefile change and retains exactly the
previous 705 compiler commands, with zero force-old overrides. Ordinary
production executes those 705 invocations. All 1,455 objects are audited;
every other 1,454 object, including complete debugger metadata, is whole-byte
identical. The final ELF equals the independent prediction. The map and
conversion CSVs are unchanged, and the next build needs zero compiles.

The 17-file `game_segment_cache_15020878_match` family passes all seven roles
in both namespaces before and after adoption. Post-adoption source roles run
against pinned contexts during production; the unchanged seventh image check
runs only after production succeeds. Shared checks pass and 10,685 unchanged
helpers/fixtures are freshly fingerprinted. Prior unchanged broad suites are
explicitly reused. The overlay retains 2,972 independent copies of identical
real-sibling files plus 7,886 frozen dependency links. All 358 real-sibling dirty
states are preserved.

Replays decode the immutable, fingerprinted coordinate child once per process.
Negative guard inputs retain all 1,301 applicable owner records; both actual
parsers first prove their maps equal the complete manifest. Every positive
emission still uses the complete manifest, and all 672 rejection checks still
execute. Complete inputs and per-mutation recipes/hashes are retained without
hundreds of duplicate multi-megabyte CSV files. Assertions and test cases are
not removed.

The independently read-back private archive is `private-bank-v44.zip`. Every
planned overwritten output is detached from frozen hardlinks before the three
selected files are installed atomically. Source SHA-256: `f89545f4e215d51af43e278115c64b33b6353415a5250a769a87c65902d4839c`.
Padded owner: `e537efd83824facdbc197b6dbc2bb8cc21f5a2e0b322a2a84fe7a14ddefe30b5`. Production ELF:
`f5835017d05728a2523f945ed9ae984ad384fa65cb5aed9ac2c3fca5430ab512`. Graph publication, tools-first local commits and
final archive receipts accompany the checkpoint. No remote push is made.

Fresh production recount is **4,964 / 5,527 (89.81%)** overall and
**4,291 / 4,854 (88.40%)** in Game. Init is 492/492 and Debugger 181/181;
address drift is zero and 563 converted functions still differ. The active
95% threshold is 5,251, requiring 287 more matches. The intermediate 90%
threshold needs 11 more. This checkpoint does not close the wider goal.

The sampled sibling-host scene function remains an empty stub without active
host build provenance, so automatic source transfer is not applicable. Host
files, Release and saves stay untouched. Exactly one packet-only Claude review
was used. Its liveness suggestion was tested independently; suggestions that
changed FP association or store semantics were rejected. Compiler measurements,
connected execution and symbolic comparisons establish the accepted shape.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_15020878`.
- [ ] Query and qualify `func_15020EC4`, then continue ordinary Game matching.
- [ ] Keep N330/N332/N339/N344 private and uncredited; retain final27 ASM boundaries.

Preserve all banks, baselines, failed screens and live sibling work. The next
candidate receives no credit until its own full acceptance gates pass.
