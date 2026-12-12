# Record motion emitter guarded match - 2026-12-12

`func_15008BF0` in `conker/src/game_360A0.c` replaces its zero-return
placeholder and obsolete commented draft with the recovered motion-effect
emitter. It sets the record's flag, derives the two signed phase fields,
requests a planar offset, and submits the complete 80-byte motion descriptor.
The recovered input view uses signed-halfword coordinates and radius, two
single-precision rotations, and unsigned flag, selector and enabled bytes.
Unknown descriptor fields retain offset-based names.

The complete retail body is **117 words / 468 bytes at 15008BF0..15008DC4**;
three alignment words finish the **120-word slot at 15008DD0**. The original
ROM span is **360A0..36274**, with slot end **36280**. The original body
SHA-256 is `0a7fc6d82626027615767c247a8c2f5be2b95b224224d0392a3cafc56df47cdc`.

Semantic C emits **116 words with a 128-byte frame** under the unchanged
O2/g3/mips2/o32 owner profile. The normalized retail body has its original
**120-byte frame**. There are **101 relocation-aware expected-word rows**
and **one explicit inserted zero return-delay instruction**, with no omissions,
retired rows or slot growth. Sixteen raw bound words already occupy their
retail positions; one of those also needs a relocation guard, leaving 15 raw
words wholly untouched. The inserted NOP preserves the original function
size as well as the actual return delay. No new rodata or literal pool appears.

Production totals are **4,957 / 5,527 (89.69%)**, Game **4,284 / 4,854
(88.26%)**, Init **492 / 492**, Debugger **181 / 181**, zero address drift
and 570 still different. The active goal is **95%**: the current threshold is
**5,251**, leaving **294 more** qualified matches. The root README changes
only its two aggregate rows; detailed recovery evidence belongs here.

The ROM inventory finds no aligned direct JAL and exactly one pointer literal,
at ROM **2279E4 / address 80082F24**, which is **D_80082ECC[22]**. The complete
unchanged **16-word `func_1501396C`** dispatcher passes its record pointer,
ignores the child return and returns one. Its selector is byte 0x17. All eight
actual null selectors (0, 1, 2, 7, 11, 12, 15, 21) are also exercised. Other
nonzero callbacks remain unchanged and are not executed by this qualification.

The entry point retains the dispatcher's exact `s32(struct16 *)` function
type. Explicit casts describe this payload's recovered typed view; the
dispatcher reads only its selector byte through the legacy record declaration.
The native driver creates a valid object of the recovered view type and uses
the same function signature across all three translation units. Shared
headers and the callback table are unchanged. Local coefficient declarations
provide the float views used by the original loads while preserving existing
byte consumers in other owners.

The signed phase stores use explicit `(s16)(s32)` conversions, preserving
32-bit truncation followed by halfword narrowing. Ordinary C qualification
uses finite values whose 32-bit conversions are in range. The radius and
rotation names follow the actual offset helper and sibling callback uses;
they are descriptive recovered names, not claims about original source names.
The enabled byte is read after the offset helper, as in retail.

The symbolic proof compares the full straight-line routine at four coefficient
placements, with all 116 raw and 117 retail instructions reached. It preserves
the public flag write, both calls, scalar arguments, every descriptor byte,
and all saved GPR/FPR/SP/RA state. The offset pointers remain exactly entry
SP-88 and SP-84, and the descriptor remains SP-80, despite the extra private
raw frame padding. Services may replace public memory and clobber volatile
registers between calls. Fifteen deliberately incorrect streams fail, covering
coordinates, signedness, flags, enabled, rotations, private pointers, frame,
saved RA, return value and descriptor count.

The proof allows independent stable reads and unobservable private-stack
layout changes. It retains single-precision expression trees, with no FP
reassociation. Private-frame aliases, invalid floating conversions, MMIO,
concurrent changes, enabled FP traps and FCSR behavior are outside that C
claim. Literal normalized checks separately compare complete RAM, registers,
conditions, events, calls, traces and fault state at **141 fired access cuts**
and **90 private-frame/home aliases**. The latter produce 82 normal returns
and eight matching saved-register assertions; those are binary-only checks.

Both complete owner padders equal independent original-assembly substitution
byte for byte, including function size, alignment, bindings and metadata. All
eight external symbols and 14 relocation records are preserved. Sixteen GNU
rebased links cover the original, derived and both padded forms. All 202 stale
expected-word cases, two stale-binding cases and four replacement, insertion
or placeholder controls fail. This owner contains only this one function.

Real SDK probes check **27 layout/width/sign pins**. Positive IDO and native
compiles are quiet. Both compilers hard-reject all 54 wrong-pin cases and ten
wrong root/helper interface cases, for **64 effective rejects**. The actual
source body is included, and its one-pointer callback, float offset-provider
argument and unsigned-byte descriptor-provider argument are checked.

Direct guest checks run **2,624 cases / 7,872 executions** across original,
raw and normalized streams. They compare all **276 public bytes**, the full
80-byte descriptor, both call boundaries and complete exit GPR/FPR/HI/LO
state. Cases include signed-halfword limits, both signed zeros, subnormals in
helper outputs, phase-wrapping angles, large valid 32-bit conversions, seeded
coordinates, all flag/enabled byte values, four service mutation modes and SP
phases 0/8. Raw private RAM and access-order differences are not credited.

Connected checks execute all 16 dispatcher words in **1,152 cases / 3,456
executions**. There are 128 root entries and 1,024 null bypasses per stream,
with all eight actual null selectors and index22 covered. Root entry/exit
wires include **292 bytes** and the actual saved registers, return and
continuation. The parent body, table contents and other callbacks remain fixed.

The native corpus contains **2,176 exact unique cases**, comprising 1,600
direct cases and 576 complete-parent cases, captured from 3,776 original MIPS
executions. It retains complete before, after and both callback wires. Only
specified scalar endianness changes; there are no wire masks or hash-only
acceptance. The source object's two float outputs must be four bytes apart,
with the descriptor eight bytes after the first output.

The actual root and parent C run in three typed translation units at **O0,
O2-LTO and O3-LTO**, with strict aliasing, UBSan and float-cast-overflow traps,
disabled FP contraction, single-precision evaluation and fatal LTO type
mismatch diagnostics. Direct and volatile function-pointer calls yield **4,352
positive executions per profile / 13,056 total**. All **17 defective C
variants** fail at defined runtime checks: 14 root and three dispatcher controls.
The recovered C bodies are copied verbatim; native-only attributes prevent
inlining/cloning. Leaf services are bounded contracts, not full engine or
hardware execution.

The isolated actual Make uses its ordinary three-stage generic-owner recipe
and one IDO compile. Production executes the complete ordinary **704-IDO**
plan without force-old overrides. Actual Make, independent original-substitution
link and complete prediction agree: **359 changed bytes = 357 code plus two
function-size bytes**, zero ELF growth, zero symbol permutations and **zero
exclusions**. All 1,455 objects are audited; the other 1,454 objects, all 5,947
other named functions and 189,088 protected bytes across 720 owners remain
fixed. Original assembly, headers, profiles, layout and conversion rows remain
unchanged. Fresh ordinary readiness checks require zero additional IDOs.

The accepted source SHA-256 is
`ac9a3ceaad7d94ed239ad964b81a14b2fd46787aba7cb9948f1b1c6c9fb61675`;
the complete padded owner SHA-256 is
`3b65292f3556f1e3f80c33e2e71feb1ab90b83e6d32a32892711424c45023f29`;
the accepted ELF SHA-256 is
`30c8411e325e1ee6881b603f913e44990e0955e9c95d60da014fce3e4b5a585f`.

The reusable `game_record_motion_emitter_15008bf0_match` family contains 17
files and seven focused roles, freshly replayed before and after installation
in embedded tools and an independent sibling overlay. Both shared checks
pass, with 10,561 old Python/JSON helpers freshly fingerprinted; prior broad
suites are explicitly reused under those hashes. All 358 dirty real-sibling
states are preserved. Earlier source, fixture and packaging probes remain
banked; only the final source and sealed suite are credited. The native exit
helper's missing nonreturning annotation was corrected without relaxing
warnings or changing recovered C.

The ordinary Graphify update is attempted and its actual result retained.
The scoped fallback preserves all 102,882 old IDs and all 33 N327 interior
annotations, covering this owner and 16 task Python files. It is not a full
corpus extraction. The host sample remains an empty generated stub with
ROM-based configuration and unestablished active build provenance, so no
automatic host patch applies. Host files, saves and frozen Release artifacts
are unchanged. Codex is the sole writer; N352 uses zero Claude calls.

N330/N332/N339/N344 remain private and uncredited. The final27 assembly
inventory boundary is unchanged; small handwritten/shared-entry candidates
were not treated as ordinary C conversions. Continue with a freshly qualified
ordinary Game target toward 95%, recalculating the threshold if the denominator
changes. Tools are committed before source, documentation and the consumer
pin; no push is performed.
