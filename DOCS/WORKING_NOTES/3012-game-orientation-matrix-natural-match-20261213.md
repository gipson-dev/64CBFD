# Game orientation matrix natural match

Verified: 2026-12-13. Target `func_150440A0`, owner `game_71240`,
VA `0x150440A0..0x150442BC`, ROM `0x71550..0x7176C`.
The 540-byte body has 135 instructions; its complete slot includes one
four-byte alignment word and ends at VA `0x150442C0` / ROM `0x71770`.
The recovered API returns void and takes a matrix plus nine float values:
eye XYZ, target XYZ, and up XYZ.

The old zero-return placeholder is replaced with complete semantic C.
Its unmodified compiler output naturally matches every body instruction,
the original 72-byte frame, all bindings and the alignment word. There are
zero new expected-word guards, insertions, omissions or compiler overrides.
All five neighboring functions, their pools, shared headers, Makefile and
retail-word CSV remain unchanged. The owner-local forward declaration is
now typed. The full 1,328-byte owner ROM range `0x71240..0x71770` is exact.

## Recovered behavior and compiler boundary

The routine normalizes the eye-to-target direction with negative reciprocal
length, builds and normalizes the cross-product right vector, then builds
and normalizes the orthogonal up vector. Right, up and backward are stored
as rows of the homogeneous matrix. The translation row stores eye XYZ
directly. This layout is derived from the actual instructions; it is not
the SDK view-matrix convention with negative dot-product translation.

The default O2/g3/mips2/o32 compiler profile is unchanged. A local
`#pragma function sqrtf` preserves three real calls to the existing SDK
leaf; `#pragma intrinsic(sqrtf)` restores the previous setting afterward.
The same paired pragma already exists in another accepted owner. An earlier
unselected probe with inline square roots emitted 134 words and a 104-byte
frame; it is retained as failed evidence and receives no credit.

The original `sqrtf` leaf at VA `0x10026530` / ROM `0x26530` is pinned to
both ROM and the frozen production ELF. It consists of `jr ra`, `sqrt.s`
in the delay slot, and two padding words. The guest oracle executes that
real leaf rather than an opaque approximation. All three R_MIPS_26
relocations, at body offsets 26, 56 and 89 words, bind to `sqrtf`.

The actual Make recipe is the plain three-stage compiler, `pad_c_object`,
and GNU assembler path. There are no ASM-processor stages for this owner.
Both padders independently equal whole-owner original substitution. The
alternate generated padder uses a diagnostic retail slice synthesized from
real ROM/layout boundaries; that diagnostic is not production assembly.
Sixteen GNU rebased links exercise the one external binding and three
relocations. Twelve effective controls cover code, frame, binding, size,
alignment, padding and overflow. Raw code and relocations literally equal
the independently assembled original; no separate symbolic-DAG claim is
needed for their binary transition identity.

## Caller and numerical evidence

A complete-ROM direct-call census finds exactly three JALs, at ROM
`0x6393C`, `0x6A32C`, and `0x112508`. Complete parents are pinned:
`func_15036310` (149 words / 120-byte frame), `func_1503CB98` (225 / 376),
and `func_150E4E04` (469 / 360). Their authentic bounded entry, argument,
delay-slot and return windows contain 17, 11 and 18 original words.

The 144 caller cases / 432 original, raw and fitted runs check all nine
float arguments, the matrix, canaries, three square-root inputs/snapshots,
saved ABI and parent state. Three delay-store mutation controls reject.
The root legitimately spills incoming argument homes SP+0..39. The third
caller places its matrix at parent SP+0xD0 and independently models its
three prefix cache stores. Earlier register selection is a bounded entry
state, not execution of the complete parent. Root and helper incidental
GPR2 and FPR1 preservation is checked; an ignored root return does not prove
the enclosing parent's API. N344's `func_15036310` remains private and
uncredited despite being used here as a real caller.

- Independent numerical model: 3,335 cases / 6,670 original-and-raw runs,
  including 3,072 signed-axis and zero-sign combinations, 256 generic
  finite cases and seven scale exponents from -30 to 30. All 96 observed
  bytes (64 matrix and 32 canaries), square-root snapshots and saved ABI
  agree. Every one of the 135 body instructions is visited.
- Literal binary checks: 440 actual memory-access cuts plus 62 private
  stack-alias cases, with 34 returns and 28 retained assertion outcomes.
  Original, raw and fitted tracked states agree. An actual wrong-frame
  first-access control rejects. Corrupted private-state assertions are
  explicitly recorded as such. Native physical stack identity is not claimed.
- Whole-owner SDK32: nine pins, two quiet positive fixture compiles, 18
  bad-pin and 16 bad-API rejections. Only the owned SDK fixture corrects
  four inherited array-address spellings and normalizes two temporary
  header copies' CRLF bytes. Production headers and the five old bodies
  are unchanged. Ordinary builds retain their legacy CFE diagnostics.
- Native SDK32: 3,335 vectors / 30,015 calls across O0, O2 LTO and O3 LTO,
  four typed translation units, direct/indirect/volatile call paths,
  strict aliasing, UBSan plus float-cast-overflow traps and fatal LTO type
  mismatch. A scalar SSE leaf supplies the native square root. All 96
  bytes and all three snapshots agree; all seven defined-C controls reject.
  Byte spans originate from the complete Banks and matrix-array objects,
  using `offsetof`, so they do not cross a subobject's C pointer bounds.
  The earlier harness is archived. The private final receipt reused the
  already successful corrected binaries and freshly executed all three
  profiles and seven controls after a receipt-only scope error was fixed.
  Each public cold replay independently recompiles the corrected harness.

These numerical claims are bounded to finite, nondegenerate inputs with
usable norms. They establish neither full-parent execution nor FCSR,
hardware, native private-stack, visual or gameplay acceptance.

## Adoption and reproducibility

The 14-file `game_orientation_matrix_150440a0_match` family has eight
tests and nine real qualification roles in each namespace, before and
after installation. The independent overlay owns
2,972 copies of
identical real-sibling files and 8,027
frozen dependency links. All 358 unrelated sibling dirty states are
preserved. Shared checks pass in both namespaces and freshly fingerprint
10,826
unchanged helpers/fixtures; prior broad suites are explicitly reused.
Zero Claude model calls were needed.

Actual private Make, independent original substitution and complete-image
prediction agree: 397 changed bytes, of which
395 are code and 2
are function-size metadata. There is zero growth, permutation or exclusion.
All 1,455 objects, the other 1,454 whole objects, 5,947 other functions and
189,088 protected bytes across 720 owners are audited. Ordinary production
Make performs the single planned compiler invocation in
109.83 seconds, matches the complete predicted image,
preserves conversion rows, and leaves zero ready compiler jobs. Existing
duplicate-recipe and legacy compiler warnings remain in the logs.

The ordinary AST-only Graphify refresh and its fail-closed result are
recorded separately. The qualified scoped reconciliation covers the six
current C definitions and 13 task Python AST files, preserves all 105,273
old node IDs and 33 N327 annotations, and validates current source
locations before publication. It is not a full-corpus extraction.

Selected C SHA-256: `6143acf17158f38206080853de8b3ac10db311e151016a9b333b636ba0f8ff0d`.
Padded owner SHA-256: `3f6418c16c3059680bbaa0e60edf08f991231ef957721fd167e0edaea0a37fa3`.
Production ELF SHA-256: `96a5eb0d52b07bcef5c4cb8857f061b153be5b5b712657a49697f3eb21e03cc9`.
Pre-install read-back bank `private-bank-v35.zip`:
`52803bd8da6eb8e380e452fe2fa8147dfd9912a3b354bd2a0410c9a26b9c5502`. Frozen inputs, probes, contexts, compiler stages
and cold outputs are retained. Only the qualified C source is installed;
no retail-word CSV changes are needed.

Fresh totals: **4,973 / 5,527 (89.98%)**, Game **4,300 / 4,854 (88.59%)**,
Init 492/492, Debugger 181/181, zero drift and 554 still different. Two more
matches reach intermediate 90%; 278 reach active 95% (5,251). The sampled
host target remains an empty stub without established active-build
provenance. Host files, frozen Release and saves are untouched. All four
private holds and the final 27 ASM boundary audit remain open. Root README
changes are limited to its two aggregate progress rows.

## Continue the wider goal

- [x] Qualify, bank, adopt and recount `func_150440A0`.
- [ ] Query and qualify the next ordinary Game function from this checkpoint.
- [ ] Continue the private holds and original ASM boundary audit.

Next candidates receive no credit before all acceptance gates pass.
