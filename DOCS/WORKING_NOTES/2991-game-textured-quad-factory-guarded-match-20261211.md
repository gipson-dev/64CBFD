# Textured-quad factory guarded match

`func_150E1AB0` is restored in `conker/src/game/generated_10EF60.c` as a
complete, typed **28-argument void constructor**. Its entire retail slot at
VA `150E1AB0..150E1D14`, ROM `10EF60..10F1C4`, is **153 words / 612 bytes**,
with a **72-byte frame**. **143 words emit directly from C; ten derived,
expected-word guards** close two scalar spill homes and a six-instruction
register-allocation chain. No instructions are inserted or omitted, and there
is no alignment tail. Source SHA-256:
`146538900506464ead27514ef8dd3c9442754df793b02d3578e36ead2762fdad`.

The production count is **4,952 / 5,527 (89.60%)**, Game **4,279 / 4,854
(88.15%)**, Init **492/492**, Debugger **181/181**, zero address drift and
575 different converted functions. **23 more** matches reach the current
90% threshold. Only this constructor earns new matching credit.

The constructor allocates a 256-byte type-11 effect through `func_15167A68`.
On success it stores the initial and target coordinates and submits two
floating-point angle queries. The first receives the negated horizontal
coordinate differences; the second receives the vertical difference and the
single-precision square root of the sum of squared horizontal differences.
The remaining state retains the original narrow argument types, signed mode,
optional owner and initialization order.

A nonzero mode with a null owner deletes the partially initialized effect and
returns. The enabled linked path initializes its signed counts and forwarded
values. **The zero-mode path sets `countD6` to 1 and `countE0` to -1.** The
latter is independent of the supplied `count14` argument. An early private
153-word/frame72 draft used that argument incorrectly; correcting the actual
behavior increased direct agreement from 82 to 143 words. Shape alone was
not accepted as semantic recovery.

Both surviving paths emit two groups of four SDK vertices. Their flags clear
and texture coordinates use the original 0x2000 baseline and 32-unit dimension
scale, with the final signed-halfword stores preserved. The signed texture
index reload selects entries in `D_8008CA4C`; width and height are read at
prefix offsets 6 and 8. A final phase byte clears after the vertex loop.
Names for unresolved state roles remain provisional and encode their literal
offsets where needed.

The record preserves the provider's first **16 bytes**, followed by the actual
**eight `Vtx` entries**, then its state fields. It does not pretend the provider
prefix is a ninth vertex. This proper C object layout emits the same complete
raw payload and named bindings as the selected semantic draft. The descriptor
type describes only the **ten-byte prefix that is read**, not a claim about
the complete texture resource's size. SDK checks pin the 256-byte record,
16-byte vertices, prefix fields, all touched offsets and argument types.

The allocator declaration matches the existing `void *(s32,s32,s32,s32,u8,u8)`
implementation; the angle helper is `f32(f32,f32)`, and deletion uses the
existing `void(struct102 *)` API. The source casts to that actual deletion
interface. Existing separate forwarders retain their complete typed APIs:
`func_150E2DB4` has 14 arguments and 60 instructions; `func_150E2EA4` has
17 arguments and 59 instructions. Their 28-argument target declaration stays
unchanged. Comment cleanup correctly calls 0x27 a texture selector, and the
Makefile explains why both compiler contexts remain separate.

The four scalar accesses move raw private homes 28/2C to retail 2C/30. The
stores and reloads close over the two coordinate differences across the first
angle callback. They do not overlap outgoing arguments, saved S0/RA or incoming
arguments. The frame and all saved-register lifetimes stay fixed. Six later
instructions retain their subtraction, shift and addition operations and
immediates, changing only register bindings. Symbolic 32-bit expressions prove
the same live T0/T1 results for every width/height word. Changed A0/A1/T6/T7
roles are dead before later reads and redefined on the next loop iteration.
All floating arithmetic, calls, branches and delay slots remain literal.

`normalization-v12.json` derives these ten rows from pinned raw bytes and all
six relocation bindings. A separately assembled retail routine verifies the
complete normalized payload, rather than supplying the transformation. The
whole previous CSV remains an exact prefix, including the owner's existing
neighbor guard. Two stale raw/binding controls fail. No frame, packet layout,
inserted word or omitted word is normalized.

Fresh focused qualification includes:

- **58 SDK pins and 252 incompatible IDO/native declarations rejected**, covering
  all 28 target arguments and the actual 14/17-argument forwarder interfaces.
- **1,056 guest cases / 3,168 executions**, comparing raw C's complete 612 public
  bytes, helper argument transcripts and before/after observations. Normalized
  and original complete CPU/RAM/private-stack/trace states agree. All **359**
  sampled complete access-cut prefixes fire and match. Saved GPRs, FPRs and SP
  are preserved. All 256 mode bytes, allocation outcomes, signed texture indices,
  signed-zero/subnormal/nearby-float/overflow cases and retained bytes are covered.
- **152 reachable original words** execute. Word 116 is unreachable in the
  original control flow and remains literal. It is not reported as reached.
- Both complete original forwarders connect to original, raw and normalized
  constructor code: **128 cases each**, covering all 60/59 words and all 28
  forwarded lanes. All **319** connected access-cut prefixes match. Effective
  ABI controls include the otherwise unused first word and the owner lane.
- All **seven aligned original direct-call continuations** are audited for
  GPR V0/V1 and FPR F0/F1 consumption before overwrite, ABI clobber or return.
  No explicit return-value consumption is found. Three existing typed void C
  callers agree. Integer and FP lane controls prove the audit detects a read;
  the full semantics of the other large callers are not claimed.
- **Sixteen literal heap-return aliases** into the active frame compare complete
  original/normalized states: 14 return and two have identical modeled faults
  or saved-register failures. These do not claim valid raw-C/native lifetimes.
  A wrong spill reload keeps public memory unchanged but changes the next FP
  helper argument, demonstrating an effective data-flow control.
- Native O0/O2/O3 each pass **640 cases: 384 direct and 128 through each actual C
  forwarder**. A typed entry observer checks all 28 lanes, including the unused
  first word. Separate translation units, real C objects, preserved noinline
  ABI boundaries, strict aliasing, trapping UBSan, float-cast checks and fatal
  LTO type mismatches remain enabled; O2/O3 use LTO. Nine broken constructor
  variants and three broken caller variants are rejected.

Native checks compare all **600 bytes in the defined native input domain**,
every helper argument and every before/after observation. Canonicalization
handles typed endianness, actual pointer tokens and formal scalar promotions;
no retained bytes are masked. Guest-only incoming-home writes and negative
array indices are excluded from native C execution. Finite input floats include
signed zero, subnormals, nearby values and arithmetic overflow to infinity.
Native round-to-nearest SSE checks do not qualify hardware FCSR, native NaN
payload policy, deep helper implementations or visible gameplay.

The generated padder requires all functions in its primary object. An initial
probe using only the six-function main object correctly stops. A private GNU
relocatable join preserves every main/forwarder body, binding and pool, producing
a complete eight-function primary. Both complete-owner padders then equal the
independent retail-function substitution, with the other seven padded functions
fixed. The actual production main-plus-two-overrides shape independently emits
those same bytes. The shared padder is not changed. **Sixteen real GNU rebased
links** verify all three helper names and the data binding at positive and
negative signed-low/carry boundaries. Twenty stale expected-word checks, two
binding checks and three replacement/placeholder controls fail as intended.

Actual private Make compiles both translation units through its original four
stages. Independent original-substitution linking, actual Make and complete
image prediction agree. All **1,455 objects** are audited; the other 1,454 whole
objects and **5,947 other named functions** are fixed. All **189,088 protected
bytes across 720 owners** remain fixed. The ELF delta is exactly **473 bytes**:
471 target-code bytes and two symbol-size bytes. There is no growth, symbol
permutation or whole-image exclusion. Five image corruption controls fail.
The complete expected ELF SHA-256 is
`848634f72b62fef46dcfb33fc4844f7af76e550b33cd8e185d93d3ecc8e8a8d6`.

The normal production dependency plan executes all 704 existing IDO invocations
without force-old overrides, preserves every profile and conversion row, and
recounts the actual ELF. Ready Make requires zero additional IDO invocations.
Both seven-role focused suites pass in the embedded tools namespace and an
independent sibling overlay. Before installation, five roles passed initially;
the caller role needed its baseline-wrapper path resolved through the actual
compiler journal. The dependent native role had stopped before execution. Those
two roles are freshly rerun under unchanged candidate and oracle fingerprints.
The initial package, failed logs and seal are preserved. All seven post-install
roles run fresh in each namespace. Shared checks pass in both;
10,478 unchanged helpers/prior fixtures are freshly fingerprinted. Previous broad
suites are explicitly reused under those fingerprints, not called fresh tests.
The real sibling's **358 dirty states** are preserved.

The frozen baseline is consumer `02b0223de413040a8f39c17d15e04eb89104289b` and tools
`a75e8795ad1bf3ee6f2c5ca9a83f10f498629c46`, under
`conker/build/game-next-function-150e1ab0-n347-private/baseline`. A deduplicated
private bank is independently read back before installation. Coherent local
commits record tools first, then consumer code/comments/docs and pin; no push.
Root README changes only its two aggregate rows. Zero Claude calls were needed.

All stopped hypotheses and fixtures remain: the early incorrect zero-mode
count, larger-frame declaration screens, initial wrapper-ROM offset lookup,
raw wrapper comparison including debug bytes, and primary-object padder stop.
The wrapper difference is confined to `.mdebug`; all runtime sections, function
bytes, bindings and pools are checked independently. The authoritative lookahead
uses literal ASM offsets. Packaged relative paths are sealed before replay.

The legacy host path is inspected read-only. Its sampled scene function is an
empty generated stub and its configuration consumes ROM/symbol inputs separately
from decomp C. Active host-build provenance is not established. No host patch,
regeneration, Release build/launch or save change is claimed. Graphify receives
its ordinary AST update attempt, then a scoped retention reconciliation if the
update fails closed. Every previous node ID and all 33 N327 annotations are
retained; this is not a full-corpus extraction.

N330/N332/N339/N344 remain private and uncredited. The final 27 assembly inventory
stays closed. Continue ordinary Game matching toward the active 90% goal.
