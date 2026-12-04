# 2855 - Recursive mesh vertex group propagation directly matched

Accepted 2026-12-03. `func_151194D4` in `game/generated_142560.c`,
VA 0x151194D4..0x151196D4 (prepared 0x146984..0x146B84), now emits
all **128 retail words and the 80-byte frame directly from C**. Zero guards,
insertions or omissions. Existing O2/g3/mips2/o32, all 83 owner neighbors,
bindings, normalized pools, ten GLOBAL_ASM references, shared headers,
Makefile, layout and guard ledger remain fixed.

## Recovered interface and behavior

The placeholder becomes
`void func_151194D4(u8 *mesh, s16 *position, s32 squared_threshold, s32 group)`.
The sole exterior direct call is in `func_151196D4` at 0x1511978C; the
target's only outgoing call is self-recursion. No exterior interior entry
or aligned prepared entry literal was found. The original caller remains
unconverted; its literal instructions provide the interface qualification.

Mesh +0x1C points to an eight-byte command stream; +0x28 points to SDK Vtx
records. Opcode 1 establishes a vertex base from `(word1 & 0xFFFFFF) >> 4`.
Opcode 5 probes three low-byte indices from word1, dividing each by ten and
adding the base. Signed opcode -0x21 terminates; other opcodes advance.

Signed XYZ comparisons use Vtx offsets 0, 2 and 4. A matching probe stores
the low halfword of group at flag offset 6. Retail deliberately repeats a
matching probe for the remaining iterations: only a mismatch shifts the
packed index. If any probe matches, a second three-probe pass propagates the
group into zero-flag vertices whose signed wrapped X-squared-plus-Z-squared
exceeds the signed threshold, then recursively walks from that position.
The original packed word survives flag stores that alias command memory.

Each signed-halfword square fits signed32. Casting the products to unsigned
before addition preserves wrapped sum and the final signed comparison without
signed-overflow UB. Moving those casts to the input operands emitted four
different register-allocation words; the retained expression matches directly.
Declaration order and increment-before-index-shift preserve retail frame
homes, saved-register lifetimes and delay-slot scheduling.

The source documents the valid-stream precondition: opcode 1 precedes any
triangle command. Retail loads its private base home at SP+0x44 before its
first store; initializing that local would change the routine. Native fixtures
check the command protocol for every case. The expected GCC
`vertex_base may be used uninitialized` warning is banked and remains visible;
only that specific maybe-uninitialized warning is nonfatal in this fixture.
Malformed streams and incompatible typed-object overlaps are guest-only.

## Qualification and limits

- SDK layout: 18 pins under IDO and native32, including Vtx size 16,
  signed ob[3], flag offset 6, command width and four-word void interface.
  Wrong flag-offset controls fail in both compilers. Native alignment is
  not claimed equal to R4300 alignment.
- Guest: 711 cases / 2,844 executions across original, raw and both padded
  streams; 1,096 recursive calls in the original cases. Ordered stores,
  public RAM, saved state and recursive arguments agree. All 125 ordinarily
  reachable target words execute. Another 900 literal fault-prefix quadruples
  agree; six semantic corruptions fail. Cases include overlapping command
  indices/vertices, position/flag overlap and a malformed stream with a
  seeded private base home.
- Delay-aware CFG: 0x151195E0 is structurally unreachable; the two divide
  guards at 0x151195A4 and 0x15119628 are unreachable under the ordinary o32
  saved-S7 contract (S7 = 10). This reasoning does not assume malformed
  saved-frame corruption preserves S7. All 128 literal words remain exact.
- Native32: 705 valid-stream cases each at O0/O2/O3, 2,115 executions, plus
  705 separate-three-TU LTO cases, strict aliasing and trapping UBSan. Five
  effective C corruptions fail; wrong arity and malformed native protocol
  controls are rejected. No malformed-stream portable C claim.
- Original caller: full 153-word/frame-64 body, 384 cases / 1,536 executions,
  1,272 outer target entries and 104 caller words visited. Actual callsite
  arguments, group increments, zero/preflagged gates, threshold 100 and
  threshold 400 for types 21/22 qualify. Sixty-four controls establish that
  the return word is ignored. The angle service is bounded to positive zero,
  using real scale bits 0x4222F983 and finite exact sum conversions/zero
  products. Actual angle/trig helpers and later rotation paths are not
  executed or claimed. No original native caller or hardware FP acceptance.
- Both complete padders equal independent before-C/original-ASM substitution.
  Ten fresh actual Make recipe stages reproduce both complete owners and
  all 84 raw bodies/bindings/pools. All 256 through-padder word mutations
  and both binding mutations remain visible. Twenty independent GNU links
  and 60 guest rebase executions qualify the self JAL at five placements.
  This function has no HI16 pair; no HI16 carry claim is made.

The initial candidate08 word screen remains immutable in `initial-word-screen`.
Final candidate09 adds the stream-precondition comment; all raw bodies,
bindings and pools remain identical. Fresh packaged replays rebuild the final
source. An initial packaged runner lacked a callable CFG entry point; its
failure receipts are preserved in `runner-entrypoint-failure`. The repaired
module has an explicit main and fresh fingerprinted two-root replays.

## Linked production and custody

Independent original-ASM reference, candidate, prediction and production ELF
are identical, SHA-256
`d804fc86fcfe13dd4fa7759c3c3103313e48b27831996a1e9a947266c117559d`.
All 374 changed bytes are accounted for: 372 code bytes and two symbol-extent
bytes (12 -> 512). Zero exclusions or metadata permutations. All 5,948 other
named functions and 189,088 protected Game bytes / 720 data owners retain
bytes and addresses. One production compiler changes one padded object;
all 712 production objects and all frozen inputs are audited. Exactly three
planned inputs change: source, owner object, ELF. Conversion rows stay fixed.

Shared tools-check and fresh primary/isolated-sibling pre-install, installed
and committed suites are recorded in the private evidence bank, together
with retained-ID scoped AST Graphify reconciliation, observed terminal hook
writers, tools-first local commits, immutable committed bank and six effective
drift controls. This is a scoped graph refresh, not full-corpus re-extraction.
The real dirty sibling tools checkout is preserved. No push or Claude calls.
The host sibling has no source checkout here; no host edits, builds, launches
or gameplay acceptance are claimed. Release stays frozen.

Actual recount: **4,830 / 5,525 (87.42%) total**, Game **4,157 / 4,852 (85.68%)**,
Init 492 / 492, Debugger 181 / 181, zero drift, 695 different. **143 more**
accepted matches reach 4,973 / 5,525 and 90%. Root README changes only its
two aggregate matching rows. Continue ordinary Game inventory, preserving
all parked, shared, handwritten exclusions and historical evidence banks.

Evidence: `conker/build/game-mesh-vertex-groups-151194d4-n206-private/`.

Baseline consumer: `cf1776df328986719f8486f724713ca8dfaa22ea`.
Baseline tools: `29aae0288924a041c5f35c9f0fd2de1bcedaa701`.
Selected source SHA-256: `7c69fd169f81495ad82c7b5ce23c51c063a0f54490895f386c385a176e7cb30f`.
