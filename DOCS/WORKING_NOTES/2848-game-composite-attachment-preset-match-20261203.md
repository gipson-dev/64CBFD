# 2848 - Composite attachment preset reconstruction and match

Accepted 2026-12-03. Target `func_150F0A24`, owner `generated_11C2B0`,
VA `0x150F0A24..0x150F0BEC`, prepared image `0x11DED4..0x11E09C`.
The complete routine occupies 114 words / 456 bytes with a 144-byte frame.
Baseline consumer `1e7fe3f4ee319381f9715e02dac832f87a7efcaa`, tools
`bc6fb26acad617d9c85c62131d6f28129c6ac4f8`.

## Recovered source and interface

The zero-return placeholder is replaced with a complete composite effect
descriptor constructor. It copies the attachment position, sets a base count
of nine and random range six, fills the existing 116-byte descriptor schema,
and submits it to `func_15152B38` with mode255 and extra1. The helper interprets
this as nine through fourteen child emissions. Coefficients come from
`D_800A1854`, `D_800A1858` and `D_800A185C`; the first is used twice.
Radius terms are39.0 and35.0; the final float is1.0.

The proper interface is `void(CompositePositionStorage150F0A24 *)`. The complete
prepared Game control-edge census scans518220 instruction addresses and finds
one external entry, the JAL at `0x150EEF28` in `func_150EEE00`, and no external
interior edge. That caller ignores the result. No incoming argument home or
unused argument register is required by the target; the provider takes three
register arguments.

The caller's position is now an actual compatible 12-byte union containing
the three-float vector and float array. Array transforms receive the array
member, and the preset receives the union address. This avoids overlaying an
unrelated struct on a standalone float array. The caller's emitted body is
unchanged. All53 descriptor offsets/widths, union size/member offsets and
pointer32 layout are pinned with the real IDO SDK and native32 compilation.
Separate-TU LTO uses the independently recovered actual helper descriptor;
an incorrect mode width is an effective compile-time negative control.

No shared header or compiler profile changes. Four descriptor bytes at
0x59..0x5B and0x6B remain unspecified; native providers observe only the112
initialized bytes. Guest comparisons retain the complete seeded116-byte
packet and entire frame.

## Exact-word and owner qualification

Selected source SHA256:
`bc6ee3a5571c32a7eaaf93244f52f1439c75bed8cfcc0a734380e6b65c96973b`.
The raw compiler output has114 words/frame144 and is not byte-exact.
Eighty-three relocation-aware expected-word guards normalize compiler register
allocation and independent scheduling. No insertion, omission, private stack
map, zeroing of holes, dummy storage or profile override is used.

The instruction-driven symbolic comparison covers all114 words, arbitrary
public byte values, public-read multisets, full packet/frame at the provider
and return, every return register, preserved registers and FCSR. It permits
the provider to overwrite its complete passed packet and outgoing homes.
Four independent carry-group layouts and eight effective complete-execution
controls pass. This is a bounded target/provider proof, not an SMT claim over
all contexts. Raw private store order and raw fault order are not claimed equal.

Both complete padding APIs, six actual before/selected Make recipe stages,
and independent frozen-before-C plus original-ASM substitution yield the same
padded owner. All43 other functions, including the caller, and raw/padded data
pools remain fixed. Actual padder controls reject166 changed guarded words
and4 guarded binding corruptions;62 changes at unguarded words remain visible.
Twenty actual GNU links and40 rebased guest executions cover low16 values
0x0000,0x7FF8,0x8000 and0xFFF8.

## Execution evidence

Fresh per-tools-root qualification includes768 cases across five guest streams
(3840 executions),124 fault-prefix quadruples for the four literal-retail
streams, and768 native cases at each ofO0/O2/O3 (2304 executions). Native32
uses strict aliasing and trapping UBSan; ten source controls must return the
comparison exit42, and signals/traps are not credited. An additional768 cases
pass separate-TU LTO. Positions cover signed zero, subnormal, finite extremes,
infinities and raw NaN bits; all four rounding modes and provider mutations
of the position, coefficients and passed packet are checked.

The original80-word caller runs160 cases in both original-target and raw-C
contexts (320 parent executions,144 nested target calls), covering all four
valid C selectors, null matrices, owner-mask gates and earlier provider
position mutations. Retail unchecked out-of-range indexing is not added to
the valid C domain. The original270-word helper runs16 real-packet cases,
emits172 children and visits every256 nontrap word;14 divisor traps are
unreachable. RNG, vector and allocation internals remain bounded providers;
no whole-helper FCSR or gameplay acceptance claim is made.

Primary and isolated sibling pre-install and installed tools-root replays
each pass two fresh unittests. The observed333-module import closure adds
one independently frozen caller-oracle dependency. The real sibling tools
checkout retains its original HEAD, dirty status,356 dependency paths and
two extra observed states. Shared `make tools-check` passes. Claude calls:0.

## Production and full-image acceptance

The real production Make route recompiles the one changed owner with its
original profile. The shared guard CSV timestamp is suppressed only after
proving every added row belongs to this target and all other rows are byte
identical. Unchanged headers, Makefile and layout are hash-pinned; every
pinned production object/input is audited afterward. The entire changed
owner's compiler/padder/assembler recipe and final linker/progress steps run.

The independent before-C/original-ASM reference, selected Make link, literal
full-image prediction and production ELF are identical:
`3627dab4f1338afaea9e56e8713ea557453cfc4a2444260d9ad4df903f899980`.
All354 changed bytes are explained:352 target code bytes and2 symbol-extent
bytes. There are no metadata permutations or comparison exclusions. All5948
other named functions and189088 protected Game data bytes across720 owners
remain fixed. Conversion rows and all other guard history remain fixed.

Actual production recount: **4823/5525 (87.29%) total**, Game **4150/4852
(85.53%)**, Init492/492, Debugger181/181, zero address drift and702 different.
**150 more** are needed for the4973 required to reach90%. Root README changes
contain only the two matching aggregate rows.

The N199 private evidence packet records retained-ID scoped Graphify updates,
tools-first local commits, immutable committed-bank replay and drift controls
as those bookkeeping gates close. This is a scoped AST reconciliation, not a
full-corpus graph re-extraction. No push or host work is authorized by this
note. Host Release, parked candidates and handwritten/shared exclusions are
preserved. The wider90% matching goal remains active.
