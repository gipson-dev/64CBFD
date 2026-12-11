# Scaled point and endpoints callback guarded match - 2026-12-11

`func_151B9408` now matches its complete **150-word / 168-byte-frame** retail
routine: **133 direct C words and 17 derived expected-word guards**, without
inserted instructions, omitted instructions or alignment tail.

The fresh production recount is **4,948 / 5,527 (89.52%)** total and Game
**4,275 / 4,854 (88.07%)**, with Init 492/492 and Debugger 181/181 exact.
Address drift is zero; 579 converted functions remain different. **27 more**
matches reach the current 4,975-function threshold for 90%. Conversion rows
are unchanged. This completes the next target identified in
[Note 2985](2985-game-radial-sprite-callback-guarded-match-20261211.md).

## Recovered behavior and existing callback API

The owner is `conker/src/game/generated_1E6260.c`; original assembly is
`conker/asm/1E6260.s`. VA `151B9408..151B9660` corresponds to ROM
`1E68B8..1E6B10`. The original 600-byte routine SHA-256 is
`03822db87781bd757be2a58a989499c30a4bebd172a2623b4924dd051af88d0c`.

The public entry remains `s32 func_151B9408(struct225 *base)`. It is index 7
in the 24-entry `D_8008B0F0` table. The existing generic declaration,
`extern s32 (*D_8008B0F0[])(void)`, and the actual parent `func_151603FC`'s
double cast to `s32 (*)(struct225 *)` are preserved verbatim. No shared
header, registry, caller, compiler profile or Make recipe changes.

The function captures the state pointer at owner+0x18 before calling the
rotation helper. It builds a translated matrix with horizontal scaling on
the first and third axes and vertical scaling on the second, then transforms
the local point `(0, -150, 0)`. The three results are truncated to signed
shorts through the live render-record pointer.

When an endpoint record is present, the captured pointer serves the null
check and first start-X store. Later endpoint stores retain their live
pointer reloads. Direction is the negated difference between the transformed
point and the captured state's position, multiplied by the live direction
scale and `D_800AA568` (bits `BBDA740E`). Start is state position plus
direction times vertical scale times 65; end adds direction times 500 to
the reloaded start coordinates. The callback returns 1.

## Derivation and complete-owner checks

Selected source `candidate-v17.c` SHA-256 is
`2873d0571d64847e094c415c7642882f570c665ccd93a8239ab85d788091a4d6`;
its raw function payload SHA-256 is
`e81f3b6e9eb9320d3b44337a333e805739bac36538f6c39d9db056cf66d66777`.
The derivation pins this payload before a bijective 150-word mapping,
closed GPR role changes, one exchange of independent address/constant
instructions, and one affine load-address rewrite. That load changes
root+0x1C to `(root+0x18)+4`, using the proved immutable component pointer
and the same wrapping 32-bit address. All 35 floating arithmetic/conversion
words, their operands, stack locations, prologue, epilogue, call positions
and named bindings remain fixed. There are no inserted or omitted words.

The original guard CSV is a byte-for-byte prefix with exactly 17 appended
rows. Both complete padders equal an independent retail-assembly substitution.
The other four whole owner functions, their relocations and pools remain
fixed. Sixteen real GNU links cover all three named bindings and signed
HI/LO carries. Both padders reject all 34 stale expected-word trials and
two stale binding trials; three replacement/placeholder controls are
effective. The smaller control manifest is used only after it independently
produces the same whole owner as the complete global manifest.

## Fresh validation and production

- SDK: 41 field/type/layout pins, the actual complete generic-dispatch parent,
  and 102 effective incompatible IDO/native rejects.
- Guest: 592 cases / 1,776 executions across original, raw and normalized
  streams, reaching all 150 original words. Public bytes, return values,
  calls and provider effects agree; normalized CPU, memory, private stack
  and trace are identical. All saved GPRs/FPRs and SP are preserved. All
  190 complete access-prefix cuts agree, and a publicly invisible saved-S0
  defect is rejected. Both stack phases and provider pointer/state mutations
  are covered.
- Native: 592 original-MIPS-derived vectors at each of O0/O2/O3, strict
  aliasing, UBSan and float-cast-overflow traps, plus LTO at O2/O3. Eight
  incorrect C bodies and two incorrect actual generic dispatchers fail.
- Connected parent: 216 cases / 648 executions through all 41 original
  words, including success, failure and retirement paths. Wrong registration
  and forwarded-record controls fail. The complete actual 40-word point
  helper runs separately in 128 cases / 384 executions with all words reached.
- Both tool namespaces: six fresh focused tests before adoption and six
  after, with independent owned outputs. The real tools sibling's 358 dirty
  states remain unchanged. Shared checks pass in both namespaces, with
  10,424 unchanged helpers/fixtures freshly fingerprinted; old broad suites
  are explicitly reused under their hashes, not described as fresh runs.
- Actual private Make, an independent original-substitution link and the
  complete image prediction agree. Production executes the normal 704-IDOs
  plan with no force-old overrides. Ordinary ready Make needs zero further
  IDOs. All 1,455 objects are audited; the other 1,454 are whole-byte identical.
  Another 5,947 named functions retain their addresses, extents and bodies.
  All 189,088 protected data bytes across 720 owners remain exact. Five image
  corruption controls fail. Image exclusions and ELF growth are zero.

The ELF changes by 459 bytes: 457 in the declared function and two predicted
symbol metadata bytes. Production ELF SHA-256 is
`0f43ba80bbbfc59da810276be02dcef827b57704f22205977d7cd92771dba704`;
padded owner SHA-256 is
`e2501e9b447955f82f47de26eb80bdc551041bcc61b257a855c34b6906e8e443`.

Receipts, failed probes and independently read-back banks are under
`conker/build/game-next-function-151b9408-n342-private`. Earlier local fixture
versions exposed unsupported finite NEG.S handling, overlapping synthetic
heap/stack addresses and a C tokenization issue. The final guest v24/native
v27/caller v28 fixtures correct these locally; production C and shared
oracles are unchanged. All public synthetic objects are pairwise disjoint
and outside the private stack. No old build or failed probe is deleted here.

This establishes the stated instruction/ABI/model and linked-image evidence.
Hardware FCSR, deep rotation-helper execution and gameplay acceptance are
not established. Other callbacks and retirement remain bounded observers.
A fresh read-only host applicability audit finds the corresponding scene
callback still a stub, with configuration reading ROM rather than this C
owner. The legacy sibling is not a current Git checkout. No host Release
build, launch, source change or save change is made. No Claude call is needed.

Graphify is queried before source work. The publication receipt records the
ordinary update's real result and scoped AST reconciliation retaining all
101,824 old IDs and 33 N327 annotations; it is not a full-corpus extraction.
Tools are committed before the consumer pin; neither commit is pushed.
N330/N332/N339 remain private and uncredited, and the final27 assembly
inventory stays closed. Continue ordinary Game matching toward the active
90% goal.
