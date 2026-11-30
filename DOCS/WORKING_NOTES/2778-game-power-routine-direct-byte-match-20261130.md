# Retail power routine direct byte match - 2026-11-30

`func_1504A400` in `conker/src/game/generated_778B0.c` now emits all **117
retail body words directly from semantic C**, with its **32-byte frame** and
three separate alignment NOPs. No guards, insertions, omissions, assembly
classification, layouts, profiles or conversion rows changed.

Accepted production is **4,757/5,527 (86.07%) total**, **4,084/4,854 (84.14%)
Game**, Init **492/492**, Debugger **181/181**, zero address drift and **770
different**. This adds exactly one matching C function. **218 more** reach
4,975/5,527 and the 90% goal, which remains active. The separate visibility
decoder audit in [Note 2777](2777-game-visibility-bitplane-private-flow-fit-and-advisory-audit-20261130.md)
adds no match and leaves that decoder private.

## Source and ABI

The original executable span is VA `0x1504A400..0x1504A5D4`, ROM
`0x778B0..0x77A84`; its complete retail slot ends at VA `0x1504A5E0`, ROM
`0x77A90`. The recovered ABI is **`f32 (f32 base, f32 exponent)`**, replacing
the zero-return placeholder's false integer-return declaration. The existing
typed C caller already declares this ABI; no caller source change is needed.

The routine retains retail's special cases: a nonzero base with a zero
exponent returns one, while a zero base returns positive zero, including
zero-to-zero. A negative base with a fractional exponent returns zero.
Fractional powers use the already-qualified logarithm and exponential
approximations `func_1504A620` and `func_1504A2B0`. Integer positive powers
multiply repeatedly; nonpositive integer powers divide a unit accumulator.
These are the retail rules, rather than a substitution of host `powf`.

The first faithful source emitted 111 words/frame32 and matched 68 same-index
words. The decisive source recovery separates the positive exponent's first
decrement from its **post-decrement loop condition**. That preserves the
compiler's materialized floating truth value and pipelined decrement schedule,
producing all 117 words without normalization. Explicit floating comparison,
integer comparison, double negation and a conditional truth-value expression
were measured and rejected. The accepted raw-owner SHA-256 is
`dc677d7a77901f7804b6256acec5afbadd9eaf82dfdeebc50a423b9585d98236`;
source SHA-256 is
`f60f0e1f5116919b4fa73db0a8028931f28f4a98d46b4f2bfd1a0197edad602f`.

An aligned ROM census finds one JAL at **ROM `0x221968`**, in the sound-gain
caller represented by `conker/src/game_221290.c`, and no exact-word function
pointers. The original 13-word window at `0x151F4490..0x151F44C0` constructs
base 2 and exponent `(value - 210) * 0.25`, passes F12/F14, then stores F0 at
SP+0x60. The census is not an absence proof for computed references, and the
window is not the complete parent.

## Fresh qualification

- The independent original assembly, raw C and both padders agree on body
  words and relocation records. The complete **120-word owner slot** binds
  literally to ROM. This owner has no neighboring functions and no initialized
  pools. The actual **three-stage Make recipe** compiles, pads and assembles
  the sole function using its original O2/g3/mips2/o32 profile; only the private
  source path is redirected. The raw/compact code, references, extents and
  pools also agree.
- **488 finite guest cases /1,952 executions** compare retail, raw C and both
  padded streams against an independent binary32 result/call model. Positive
  and negative bases, signed zero, integer/fractional exponents, two stack
  phases, helper clobbers and six private scenarios are covered. **34 access-cut
  quadruplets** agree in literal registers, FPRs, stack/data, trace, call state
  and modeled dispatch/delay location. Three connected cases execute the
  original logarithm and exponential instructions. Ten duplicate/control-only
  words are not reached by this finite corpus; all 117 words still match
  statically. Three effective instruction controls are rejected.
- **32 original caller-window cases /128 executions** qualify argument
  construction, the actual direct call and the float return's SP+0x60 consumer.
  Wrong base, quarter scale and output-slot controls are rejected.
- The actual SDK32 C passes **488 cases at O0/O2/O3 /1,464 executions** with
  strict aliasing, trapping UBSan and explicit float-cast-overflow checks.
  Independently guest-checked helper result rows verify the typed call ABI;
  the native fixture does not substitute a host math library for the retail
  helpers. Three compiled source controls fail effectively.
- **16 independent GNU links** qualify four code-entry and independently
  moved helper-target groups across original, raw and both padded streams.
  The only target relocations are R_MIPS_26; there is no target HI/LO data seam
  to claim.
- Independent original-assembly and C full-image links agree. The separate
  predictor reconstructs **every ELF byte with zero exclusions**: replace the
  480-byte target slot and change its one symbol extent from 12 to 468 bytes.
  Exactly **319 bytes change:317 target bytes plus two extent bytes**. ELF
  size, section geometry, all other loaded bytes/definitions, and symbol/string
  order remain unchanged. All **189,088 protected Game data bytes across 720
  owners** remain exact.
- Four preinstall and three installed test groups pass in each selected tools
  root. Printed reports and audited code/data closures agree with zero
  comparison exclusions. The primary closure exposed six older helper/oracle
  dependencies absent from the inherited frozen set; those were explicitly
  pinned and copied before rerunning both preinstall suites. The final
  qualification bank has **5,006 inputs /4,578 immutable copies**. The real
  dirty sibling checkout retains its HEAD, 356 dependency paths, two observed
  extra states and native Git status.
- Shared `make tools-check` passes. Only `generated_778B0` rebuilds in
  production, and its actual object/ELF equal the independently predicted
  results. Guard/layout/profile/original-ASM bytes and conversion rows remain
  unchanged. Existing duplicate-recipe warnings for `generated_12D630`,
  `generated_F44D0` and `generated_F5800` are retained, not fixed by this task.

Finite RNE guest semantics and bounded SDK32 casts are qualified here.
Unrestricted aliases, nonfinite/out-of-range portable C casts, NaN payloads,
full caller execution, hardware FCSR and gameplay parity are not claimed.
No host-port code or frozen Release artifact was changed. Unchanged neighbor
and helper qualification receipts are reused under pinned inputs; they are
not represented as fresh executions of unrelated suites.

## Tools, records and next work

Tools commit `0ebd5e1c991497dddb4822b5043f9932b7f7f0c0` precedes source installation. A working-copy-only
LF normalization makes the manifest exactly equal its committed blob without
changing any JSON value; installed tests use those final bytes. The packet is
`conker/build/game-power-1504a400-n127-private/`, including original bytes,
rejected source forms, receipts, immutable qualification copies and both-root
import closures. The reproducible tests are
`tools.tests.test_game_power_1504a400_match` and
`tools.tests.test_game_power_1504a400_installed`. The latter executes the
actual production object/ELF and live C source. No Claude call was needed for
this direct match; the separate decoder investigation used one advisory.

Production ELF SHA-256:
`fe5e7100089f58350f02250811f07b2495aad211ff004d82f0ba8c8dd7456907`.
Graphify's normal update refused a 28,708-node replacement for the complete
84,291-node graph. The scoped current-AST publication retains all 84,291 old
IDs, audits this function's current C definition and preserves the surrounding
qualification metadata. This is a scoped refresh, not full-corpus extraction.
Keep the full 90% goal active. Next qualify `func_150C8730` in
`generated_F5800` (104-word retail slot, original frame192), starting with its
complete caller/ABI and particle payload. Keep `func_150A6760` and
`func_1514EECC` private/parked until a materially new explanation is available.
