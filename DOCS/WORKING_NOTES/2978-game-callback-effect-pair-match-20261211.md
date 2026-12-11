# Callback effect pair match - 2026-12-11

`func_15070D24` replaces its zero-return placeholder in
`conker/src/game_981E0.c`. The complete routine is **143 instructions /
572 bytes**, VA `0x15070D24..0x15070F60`, ROM `0x9E1D4..0x9E410`, with
no alignment tail. Both raw C and retail use the original **144-byte frame**.
**139 words emit directly; four expected-word guards change only the two
private RNG homes during their first-submission lifetime.** There are no
insertion, omission, frame, call or algorithm guards.

Fresh normal-production recount is **4,942 / 5,527 (89.42%)** total,
**4,269 / 4,854 (87.95%)** Game. Init remains492/492 and Debugger181/181,
zero address drift,585 different. **33 more** verified matches reach the
current90% threshold of4,975/5,527. Conversion rows and denominators remain
fixed; only this previously unfinished C function earns a new match.

The recovered callback interface is `void(s32 unused)`, compatible with the
actual171-entry `void (*D_80086150[])(s32)` table at VA0x80086150. The target
occupies slot76, whose literal pointer is at ROM0x22AD40 /VA0x80086280.
The aligned ROM census finds this pointer and no literal JALs; it does not
prove a universal computed-caller census. Complete real callers
`func_15071D38` (16 words) and `func_1507B884` (28 words) exercise this
table. The latter restores the previous actor pointer and byte-sized page
after the callback; the former preserves callback changes to these globals.

Both constant vectors are copied before the actor's matrix/non-0xF gates:
`D_80099B88=(0,0,544)` and `D_80099B94=(0,0,700)`. On the active path, the
routine draws two floats for `sample*101+151` and `sample*4+4`, transforms
the first vector through current actor matrix+0x40, explicitly draws two
integer RNG values, and then draws the third float. The14-argument burst
uses unsigned ranges `%6+5` and `%156+100`, and the float expression
`sample*2496+D_80099F2C`. The retained bias bits are0x455A8000 (3496.0f).

The second submission initializes the actual6-byte `Header`: kind3,
callback-1, duration `(u32)draw%6+10`, mode0. Byte5 is unspecified padding.
Its actual12-byte `Header2` holds truncated integer coordinates captured
from the live transformed point before the final integer RNG draw.
The11-argument factory uses `(u32)draw%201+55`, the original255/zero
arguments and context0. The two return values are ignored. All10 calls
occur in the order float,float,transform,integer,integer,float,burst,
integer,integer,factory, including when legal providers mutate the current
actor, input globals, bias or the retained point.

`ActorEffectPoint15070D24` provides actual three-float array and `struct17`
views of a12-byte local. `ActorEffectScratch15070D24` sequences the private
two-word RNG array before its12-byte integer-position member becomes live.
The unsequenced-argument candidate emitted all143 retail words under IDO,
but a separate native order discriminator produced the wrong RNG order at
O0/O2/O3. It was rejected. The selected body explicitly sequences the draws.
This is a C argument-evaluation-order distinction, not a compiler-bug claim.

The four guard indices56/58/59/61 preserve registers, opcodes and access
order while moving the first two RNG stores/loads from raw SP+0x50/0x54
to retail SP+0x44/0x48. Their values die after loads59/61. Header2 writes
to SP+0x50/0x54/0x58 occur at115/117/119 and its address is first published
at133. No pointer to the RNG storage escapes during that lifetime. Every
word and binding is checked, with eight effective changed-word rejects,
two changed-relocation rejects, and16 independent GNU links across four
rebases and HI16/LO16 carry boundaries. The raw stream leaves different
values in exactly eight unused private frame bytes; raw full-frame or raw
fault-prefix identity is not claimed. Original/padded complete states agree.

The actual ordinary-owner production recipe has five stages: ASM processor
preprocess, IDO O2/g3/mips2/o32, ASM postprocess, generic padder, assembler.
All328 owner functions, comprising315 C definitions and13 GLOBAL_ASM
routines, remain covered. The other327 raw/padded functions and pools are
fixed. The complete generic owner equals independent original substitution.
The secondary generated parser is qualified only for the isolated root:
the pre-existing whole-owner `func_1506EE60` 0x50/0x4C overflow prevents
claiming full generated-owner support. This limitation does not exclude
the existing `.game_overflow` section from the actual whole-image audit.

The owner-local matrix prototype now agrees with the actual C definition
`void func_15143134(f32 *point, f32 *output, u8 *matrix)`.
Two existing callers, `func_150718E4` and `func_15071A64`, use real array
views for the output; the former's zero vector and latter's `(0,17,7)`
constant also have complete three-float views. The legacy scalar
`D_800A5480` declaration is hidden only while including variables.h in
this owner, then redeclared locally as its actual12-byte array. No shared
header changes. The factory prototype is moved before its earlier use;
`func_15070224` uses the actual Header/Header2 instead of a too-small
five-byte header array. All affected neighbor machine words and bindings
remain fixed. These interface repairs earn no additional matches.

SDK validation passes32 layout pins and50 effective ABI/layout rejects
across IDO and native GCC, including actual SDK long32 types, both real
typed dispatchers,6-byte Header,12-byte Header2, union layouts, current
actor fields and actual transform/factory C-definition signatures.
The stale matrix signature is rejected. Original factory/header-copy
bodies confirm the six-byte copy; assembly helpers use bounded typed
observers, not invented deeper implementations.

Root guest validation passes1,120 cases /3,360 executions across original,
raw and padded streams, reaches all143 instructions, and passes145 fired
original/padded access-cut pairs. It includes all256 flag bytes, absent
matrix paths, full opcode and unsigned-RNG classes, float specials, both
outcomes and legal live provider mutations. Raw memory comparison omits
only the eight identified unused RNG bytes; whole-image comparison has
zero exclusions. Complete connected callers pass2,048 cases /6,144
executions, reach all44 instructions, and pass130 fired access-cut pairs,
including all256 page bytes, the null slot and another typed callback.

Native32 root execution passes1,113 defined cases at O0/O2/O3 with strict
aliasing, LTO and all UBSan traps enabled. Seven guest-only invalid float
coordinate casts are excluded from portable C execution. All10 calls,
scalar arguments, meaningful Header fields, point observations, legal
mutations and full actor/matrix canaries are checked at two live actor
addresses. NaNs compare as NaNs; other float bits are exact. Fifteen
deliberately wrong, defined-C bodies return ordinary exit11. The first
wrong-mask fixture was a compile-time tautology and was replaced with an
effective mask control without weakening diagnostics or production code.

The actual55-word Header neighbor passes615 guest cases /1,845 executions,
all55 words,21 access-cut pairs,576 native cases per profile and five
ordinary exit11 controls. Both changed matrix-forwarding windows pass64
native cases per profile and five ordinary controls with real arrays,
typed output views, provider actor changes and full canaries. This focused
window validation does not claim new full native parity for pre-existing
host-endian selector extraction or the unrelated surface-payload API.
Expired stack-point pointers are cleared without dereferencing them.
Hardware FCSR, full helper internals and gameplay are not validated.

The9-test focused suite runs freshly before and after installation in
both the embedded tools checkout and an isolated sibling overlay. Shared
project checks pass in both;10,351 pre-existing Python/JSON inputs are
freshly fingerprinted, with unchanged broad suites explicitly reused.
The real sibling's358 recorded file states are preserved. The compiler
context retains2,006 files, with independent selected source/guard inputs.

Private actual Make, an independent literal-assembly substitution link and
complete image prediction agree. The reference fixture retains the
canonical object basename, preventing an extra9-byte linker-generated
filename string; the initial mismatched fixture remains retained. The
normal production build executes704 IDO commands under unchanged profiles
with no force-old overrides, then needs zero extra compiler commands.
All1,455 objects, other5,947 named functions and189,088 protected data
bytes are audited. The ELF has465 changed bytes:447 routine bytes and18
symbol-metadata bytes, no growth, three symbol permutations, and zero
whole-image exclusions. Four unrelated-byte predictor controls reject.
The linker map, original assembly, data, shared headers, profiles, layout,
prior487 owner guards and all conversion/progress rows remain fixed.

The production ELF SHA-256 is
`6b9745d19107157e00d08935be68abfcecda8f3b930eb0a5282806f0350b0895`.
The padded complete owner SHA-256 is
`7b86e93fa27e493b400b4b98ba8610fa00d7c11f465a9452a46fe4a449763ccd`.
Original root572-byte SHA-256 is
`065bad514e7f6f28a6a4e82336ff95c31b77a65e2160b8894a445f6c267fafe6`.
Baseline consumer2900c8091c3277fa9d2fa9b66ccb3fe9dcd0c092 and tools
4c4101d5d94e142738c72e0dbdcaa7ebc7d7faac remain recorded in anchor-v1.
The private read-back bank is `private-bank-v39.zip`; exact hashes and
the later final checkpoint are in the ignored N335 receipts.

Graphify was queried before reconstruction. The required ordinary update
and subsequent scoped AST reconciliation preserve all101,082 old node IDs
and33 N327 annotations; the reconciliation covers this owner and12 task
Python files and is not full-corpus extraction. Tools are committed before
the consumer source, aggregate status, note/indexes and tools pin. Actual
hook producers must be observed through termination before final banking.
No push is requested. Codex is the only writer and uses zero Claude calls;
REA's known MIPS adapter limitation is reused without repeating setup.

Continue with ordinary Game `func_15070F60` (180 words) in this same owner,
starting with its full retail routine and both actual wrapper callers.
N332/N330 remain private/uninstalled/uncredited, and the final27 ASM audit
stays closed. The90% goal remains active. Host Release, real saves and
frozen evidence are untouched; the host sibling has no applicable source
tree for this retail change. Prior old-build cleanup retains all evidence
banks and frozen compiler contexts; no additional deletion is needed here.
