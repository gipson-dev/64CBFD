# Game sequence interpolation sample provider guarded match

Verified: 2026-12-12. Target `func_1501F72C`, VA
`0x1501F72C..0x1501FC8C`, ROM `0x4CBDC..0x4D13C`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The former zero-return placeholder now implements the sequence sample provider
as `s32(s32 index, f32 time, f32 (*points)[3], s32 group, s32 *frame)`.
It searches the unsigned key-count time table, writes the selected key, and
refreshes its cached record through `func_15020878` when needed. It captures
the key's unsigned flag and requests four control vectors from `func_1501FFE8`.

A zero captured flag selects another bounded search over time-table indices
0..100, then evaluates the record's three cubic polynomials in Horner form at
two adjacent sample positions. A nonzero flag computes a linear interpolation
between control vectors one and two and writes that point twice. The original
subtraction before the zero-span test is retained, including the zero-span
fraction. Callback-sensitive table, count, coefficient and sample-step reloads
remain in their original epochs. The sample step is loaded once before output
stores, including when an output aliases its public memory.

The binary cross-reference name is preserved, with descriptive locals and a
source comment. Only the target body, its helper forward declaration, sample
step declaration and owner-local runtime field views change. The runtime record
remains 64 bytes: coefficients start at 8, time-table storage at 56 and cached
key at 60. All 56 other bodies and signatures, shared headers, original assembly,
Makefile, profiles, layouts and conversion rows remain fixed. The unfinished
updater retains its existing K&R declaration; its three actual integer argument
registers are checked at the call and in a separately typed native provider.

## Source, normalization and proof

The measured IDO 5.3 O2/g3, MIPS2/O32 recipe keeps the existing
`-Wo,-loopunroll,0` option. The full semantic C emits 343 words and the original
136-byte frame. The complete retail slot contains 344 words without an alignment
tail. Twenty-four expected-word/relocation guards preserve two independent
scheduling swaps, closed register roles, zero materialization and the original
NOP at retail word 284. There are no omissions, retired rows or slot growth.
All 753 prior owner guard rows remain an exact byte prefix.

There are 270 directly matching words at their original offsets. After accounting
for the NOP insertion, 319 raw words remain unchanged. The first 152 raw and retail
words are literal, including the first lookup, provider calls, captured flag and
the second lookup on its selected path. Every common terminating prefix therefore
reaches the changed suffix with identical state. The cubic suffix is literal
apart from its two independent swaps and adjusted return displacement.

The linear suffix is compared symbolically on its zero/nonzero span paths with
arbitrary public/private bytes and ordered FP operators. Its read multisets,
ordered stores, FP expressions, return bits and saved ABI state agree. Floating
operations are not commuted. The proof reaches 76 raw and 77 retail suffix words;
the complete fitted binary also retains the original unreachable duplicates.
Four independent symbol placements include HI16/LO16 carry boundaries. Three
literal-prefix controls and 14 effective linear semantic controls are rejected.

## Inherited indeterminate-value boundary

On the linear path, retail returns an untouched private word at incoming SP-16.
The selected C consequently retains an uninitialized interval return on that
path. With zero keys, the selected key is likewise read from incoming SP-4.
These paths are binary-only in this qualification; they are not presented as
defined portable C or native behavior. No initial value or new runtime gate is
invented. The matrix occupies incoming SP-64 through SP-17, leaving the return
word separate from its actual 48-byte provider output.

The native corpus uses positive bounded key counts and a zero captured flag,
with valid typed output/control arrays. It covers the complete defined C routine
in that domain. The linear algorithm and both indeterminate-value boundaries
retain original/raw/fitted guest and literal binary checks. Full parent execution,
real opaque-provider implementations, FCSR/traps, asynchronous observation,
hardware and gameplay are outside these claims.

## Objects, SDK and real callers

Both complete owner padders equal an independently assembled original-function
substitution. All 56 neighbors, bindings and pools remain fixed. Six external
bindings and 12 relocation records pass 16 independent GNU links. Fifty stale
word/binding controls and four replacement/insertion/stub controls are rejected.

The full SDK owner compiles quietly with IDO and passes native syntax checks.
Eighteen layout/width/sign pins produce 36 hard failures when changed; six wrong
function interfaces produce 12 more. The five-argument mixed integer/float root,
three-component array stride, frame-output width and four-argument matrix
provider retain their real interfaces.

A fresh aligned census of the complete ROM finds exactly two direct JALs and no
function-pointer literals. Both complete original parents agree with the ROM:

| Parent | Complete words/frame | Executed original leg | Points/frame offsets |
| --- | ---: | --- | --- |
| `func_1501FC8C` | 119 / 96 | `0x1501FD24`, 12 words | SP+0x3C / SP+0x58 |
| `func_1501FE68` | 96 / 136 | `0x1501FEFC`, 12 words | SP+0x6C / SP+0x60 |

These legs and the complete child pass 288 cases and 864 executions. They check
the float bits in a1, the fifth stack argument, group/index, both private output
arrays, return bits and saved ABI state. The position leg's real delay-slot time
store is retained. The continuations stop before executing the remainder of either parent.

## Guest, literal and native evidence

An independent ordered float32 model passes 840 cases and 2,520 complete
original/raw/fitted executions, with 1,524 provider observations. Full public state
and complete guest RAM agree exactly across all three streams. Original/fitted
GPR/FPR/HILO state, condition, calls and access traces agree literally. Guest
floating values and public pointers use no masks.

Coverage includes both groups, indices 0/1/29, eight provider mutation modes,
five public output-alias modes, exceptional floats, unsigned count boundaries
through 65535 and both incoming stack phases. The large sparse-table probes are
guest-only; their actual accessed addresses are mapped explicitly. The native
subset excludes those tables and invalid/indeterminate C paths.

Six selected runs fire 577 actual access cuts. All original/fitted cut states
agree. Another 256 output pointers actually overlap the private frame: 224 runs
return and 32 fail saved-state assertions identically. Twenty-four linear-return
probes preserve arbitrary initial SP-16 words; 12 zero-count probes preserve the
selected key at SP-4. Raw complete access-prefix, portable private-alias and
hardware equivalence are not claimed.

Fresh original MIPS runs generate 284 native vectors with complete 10,416-byte
before/after wires and all 490 callback wires. A lossless block representation
roundtrips 11,020,128 wire bytes. The private matrix argument is checked at its
literal guest offset before native role encoding; the controlled checksum keeps
its original guest value explicitly. Public pointer values remain literal.

Three separately compiled SDK translation units contain the verbatim selected
root, a typed caller and typed controlled providers/driver. A 2,107-field codec
retains the observed scalar representations at the real public addresses in an
owned Linux32 child. O0, O2-LTO and O3-LTO each pass 852 direct, volatile function
pointer and caller-shape calls: 2,556 total. All 14 defined C controls exit with
observable rejection. Strict aliasing, UBSan traps and fatal LTO type checks stay
enabled. The known maybe-uninitialized diagnostic is scoped to root compilation
and disabled for the LTO link under the documented ordinary-input precondition;
the production source/profile is unchanged by this fixture policy.

Native NaNs are compared by class only for the six arithmetic output words.
All callback wires, unchanged floating fields, input bits, padding and public
pointers remain exact. This distinction is separate from the bit-exact guest
comparison. All generated native includes are declared and recreated cold; the
owned assembly entry aligns the i386 stack before calling C.

## Production and continuation

The real isolated three-stage Make recipe performs one IDO invocation and its
complete owner/ELF equal the independent original substitution and prediction.
The complete image changes **1063 bytes: 1061
code bytes and 2 function-size bytes**. Growth,
symbol permutations and exclusions are zero. All 1,455 objects are audited;
the other 1,454, all 5,947 other named functions,
189,088 protected data bytes across 720 owners and the full linker map stay fixed.

The ordinary production build performs all 704 IDO compilations with unchanged
planned profiles and no forced-old overrides. The actual ELF is
`d5aa0472ba2b0ff31c88e475e9789d3f77b4de2a52294ab68ac8418a4484feef`. Ready Make needs zero further compilations. Both
tools namespaces pass all seven focused roles before and after installation.
The independent sibling overlay preserves its real 358 dirty states. Unchanged
broad suites are explicitly reused under freshly checked helper hashes.

Production totals are **4,961 / 5,527 (89.76%)**, Game **4,288 / 4,854 (88.34%)**,
Init **492/492**, Debugger **181/181**, zero drift and 566 still different.
The active 95% threshold needs **290 more** to reach 5,251. The intermediate 90%
threshold is 14 away and does not close the active goal.

All baselines, stopped screens, complete replays and read-back banks remain in
`conker/build/game-next-function-1501f72c-n356-private/`. The final checkpoint
records both local commits, terminal graph hooks, the refreshed graph and the
fresh recount. Root README changes only two aggregate rows.

The sampled host target is still an empty stub without established active-build
provenance. No host file, Release build/launch or real save is changed. Private
N330/N332/N339/N344 holds and final27 assembly boundaries remain fixed. Codex is
the sole writer; routine work used zero Claude calls.

Continue ordinary Game matching after a fresh graph query. The control-vector
provider `func_1501FFE8` is a useful next target after its complete slot, callers,
endpoint-copy behavior and owner profile are qualified. Keep every new candidate
uncredited until its complete source/ABI/guest/native/object/Make/image/production
and documentation gates pass.
