# Directed model attachment C match - 2026-12-10

`func_150B0094` in [`generated_DC6B0.c`](../../conker/src/game/generated_DC6B0.c)
now matches all **139 body/slot words**, frame **208**, without an alignment
tail. Complete semantic C replaces the zero-return placeholder. The unchanged
O2/g3/MIPS2/O32 profile emits **139 words / frame 208**, **122 direct bound
words**. **17 expected-word/binding guards** normalize two closed allocations
of caller-clobbered floating-point registers. Non-FP words, arithmetic order,
call sites, scheduling, real object homes and saved-register lifetimes stay
fixed. No instructions are inserted or omitted; no padding locals, register
hints, new compiler profile or physical frame mapping is required.

Production is **4,932 / 5,527 (89.23%)**, Game **4,259 / 4,854 (87.74%)**,
Init **492 / 492**, Debugger **181 / 181**, zero address drift and **595** still
different. The current 90% threshold is **4,975**, leaving **43 accepted matches**.
The **27 absolute-C symbols / progress-span inventory audit**, quaternion hold
and inherited-SP-4 deferral remain open. Only this root earns matching credit.

## Recovered behavior and interfaces

The minimum API is **void(const struct17 *start, const struct17 *end,
u8 priority, s32 context)**. The two vectors are valid caller-owned objects.
A real eight-byte payload begins with its zero member set to zero. The routine
computes end minus start and calls `func_15145128` in place with separate length
and reciprocal-length outputs. A zero result returns before model creation.

On success, a real **124-byte descriptor** gets field00/04=1 and field0C/08
from D_8009F7D8. Position reloads `*start` after normalization. Velocity is the
normalized direction times 80. `func_15145974` writes yaw/pitch through the
descriptor's two rotation outputs. Scale is (1,1,1), rotation Z is zero, and
angular velocity reads D_800A5480 after the orientation callback. Unwritten
descriptor holes remain unwritten; unknown members retain offset names.

The remaining descriptor values preserve flags 0x19A0, duration 300, resource
210, byte58=7, a NULL spatial leaf, bytes60/61=255/8, bytes62..67=0, byte68=2,
byte6A=0, field6C=0, byte70=0, field72=1, field74=255 and field78=0.
The seven-lane model call is `func_1513264C(&descriptor, 3, 255, NULL, 4,
priority, context)`. Model allocation failure returns without attachment work.

For a created model, an actual pointer local remembers **created + 0x170**.
The original 11-word `memcpy` copies four zero bytes there. Payload.owner gets
the created pointer, then `func_151B7328(&payload, 1, 8, priority, context)`
returns the final attachment pointer. The final store uses the saved attachment
address even if the callback mutates payload.owner. This local has a real use
in both the copy and final store and recovers the original frame and length.

| Real object | Entry-relative home in raw and original streams |
| --- | ---: |
| Descriptor (124 bytes) | -124 |
| Direction (12 bytes) | -136 |
| Length | -140 |
| Reciprocal length | -144 |
| Created pointer | -148 |
| Payload (8 bytes) | -156 |
| Attachment pointer | -164 |
| Saved RA | -172 |

The sole original direct caller is **func_150265CC**, a still-unmatched
3,451-word parent. Its call is at VA15026DE0, word517: A0=SP+0x6BC,
A1=SP+0x6B0, A2 is the unsigned byte at SP+0x773, A3=1. The delay slot stores
the final end-vector Z. Its following branch/delay pair forces the parent
result to one independently of the root result. No unowned literal JAL or
aligned pointer literal is found; computed callers are not excluded.

The five providers remain unchanged: normalize **15145128 (50 words)**,
orientation **15145974 (38)**, model **1513264C (256)**, memcpy **10022EC0 (11)**
and callback **151B7328 (212)**. Four already match; **the model provider is
still unmatched**. Its complete semantic source is preserved. Callback source
statically qualifies synchronous copying of this eight-byte payload. Neither
that transitive subtree nor the full model/parent body earns new execution or
matching credit in this task.

## Object and behavior qualification

The original body/slot is VA150B0094..150B02C0 / ROM0DD544..0DD770,
SHA256 **fd3f18e77697269a29e2c5838556d727c436b68b918fe87284444be919368c7d**.
Selected candidate-v11.c has SHA256
**bb1ddb175ccf846ad40f5fd9b52ceb9d7c2b3152544c361e76e3e64afae4f0e1**.
Both whole-owner padders equal an independent original-assembly substitution,
SHA256 **ae70c069b1d74d54c5d04594cbee4145b1607552d7d1f0de971599265963caf0**.
All **17 other functions**, **19 previous guards**, retained GLOBAL_ASM provider,
pools, every text byte/gap, symbols, strings and section headers are accounted.
The actual owner recipe has **five stages**: asm-processor, IDO,
post-processor, padder and GNU assembler. The unchanged assembly provider is
func_150AF200. Five inherited asm-processor orphan strings are explicitly
accounted in both raw string tables; none are silently excluded.

GPR mask 2734817278 stays fixed. The FPR allocation mask changes 4145137 to
4145141 with actual operand mask 3478865 to 3478869; the unchanged conservative
companion bits are 666272. Options repeat the register information. No section,
pool or table is added. Raw .mdebug changes are explicit.

The first FP phase before the orientation call maps raw F0/F2/F12 to original
F12/F0/F2. The second phase swaps raw F0/F2 through model submission. All FP
reads are defined before use on the long path and early returns. Calls consume
no FP argument or FP return lanes, delay-slot FP stores precede each clobber
barrier, and no saved-FP role changes. These are volatile temporary renamings.

- **Guest:** 1,410 cases / **4,230 executions**, all 139 root words visited.
  Original, raw and normalized complete returned states and access/call traces
  agree, including all private addresses. Cases cover zero/aliased vectors,
  normalization/model failure, NULL callback, all 256 priority bytes, full
  context words, live first-vector/global timing and payload-owner mutation.
- **Native:** 834 cases at O0/O2/O3, **2,502 executions**, separate SDK32 units,
  strict aliasing, LTO and trapping UBSan. Typed vectors, real descriptor and
  payload, valid returned actors and the pointer field are used. Forty defined
  descriptor observations are checked; unwritten holes/padding are not asserted.
- **Interfaces and controls:** **48 SDK pins**, **20 effective ABI rejects**
  under IDO/native32, and **27 ordinary defined-C negative controls**. Each
  compiles and fails an explicit result check (exit10..23); signals or invalid
  memory are not evidence. The SDK string header supplies memcpy/size_t.
- **Actual caller window:** 144 cases / **432 executions** connect the original
  **35-word window VA15026D64..15026DF0** to this root and the VA15029BA4
  boundary. All 35 window and 139 root words execute. Three signed halfword
  coordinates, integer-to-float conversions, a 68-byte indexed second record,
  Y-height adjustment, byte priority, context1, call delay and forced parent
  return pass. This is not full execution of the 3,451-word parent.
- **Actual copy:** 384 cases / **1,152 executions**, **288 actual memcpy entries**,
  all 11 copy words covered. The other four services remain explicit bounded
  contracts. Full provider, hardware/gameplay, NaN/FCSR behavior is not newly
  qualified.
- **Objects:** **102 guard-control runs**, **20 GNU links**, four independent
  layouts / seven symbols, including signed HI/LO carry seams. **174 access-cut
  pairs**, maximum81 accesses, establish complete original/normalized prefixes
  and instruction/delay identity. Portable C fault ordering is not claimed.

Early private attempts and failures are retained. A real attachment-pointer
declaration order recovered the payload home without padding. Candidate11 adds
the SDK string header after a native implicit-declaration rejection and is
requalified; all18 raw functions/relocations/pools remain identical to7. The
first strict string-table audit stopped on inherited asm-processor orphans;
sections-v22 explicitly accounts their unchanged bytes. The image driver had
already completed Make/link/object/prediction checks when a mistaken expected
89.24% assertion stopped it. Images-v25 revalidates those artifacts, runs a
fresh independent link/recount and records the correct **89.23%**. No candidate
or recipe changes, or unnecessary Make repeat, accompany that correction.

## Whole image, reproducibility and continuation

Actual isolated Make and independent production Make each execute one IDO
compile with all five owner stages. The complete image equals an independent
**1,454-input original-substitution link** and literal image predictor:
**473 changed bytes = 419 code + 54 metadata**, five precisely accounted symbol
permutations, zero image growth/exclusions. All **5,947 other named functions**,
**1,454 other objects**, **189,088 protected bytes across 720 owners**, conversion
rows and denominator stay fixed. All **13,894 production inputs** are freshly
hashed; only the selected source, guard ledger, root object and ELF change.

Final ELF SHA256 is
**da756a8fbaf50e152ae8539e46f2a916ee186043fb3b212b873c8f1b269aed5b**.
The independently read-back private bank is `private-qualification-v26.zip`,
SHA256 **8b8c03b6413a9def166e6f15baacfb1b14bd4ef1d701fc6a9981209c2f1c9f81**,
399 members. The primary candidates/originals/frozen baseline remain retained.

Sixteen public task files expose nine focused tests:
`python3 -B -m unittest tools.tests.test_game_directed_model_150b0094_match -v`.
Use a fresh owned replay child of the retained private task. Embedded tools and
an independent sibling overlay pass all nine tests before and after adoption.
The separate dirty tools checkout is preserved. Actual Make/link receipts are
explicit reuse; the image predictor and focused tests execute afresh. Both
shared 32-smoke checks pass, and **10,223 old helper/fixture hashes** are checked
afresh. Unchanged broad suites are receipt reuse, not new execution claims.

Graph reconciliation retains all **100,047 prior IDs**, all16 unchanged C
neighbor annotations and the retained GLOBAL_ASM/provider. The owner has
17 current C definitions; 15 public Python AST files and this note are added
in scope. Ordinary updates that would shrink the corpus are recorded without
forcing replacement. Final counts/retention are in the scoped graph receipt.
Tools are committed before the consumer pin. Completed replay outputs are
retired only after an independent content-bank readback, preserving inputs,
candidates, originals, frozen baselines, banks, ROM and saves.

Next inspect **func_150B0348** in the same owner. Its original body/slot and
zero-return placeholder are captured without credit. The parent150265CC and
model1513264C remain open, alongside the broader Game and final inventory queues.
