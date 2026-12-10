# Actor emission pair C match - 2026-12-10

`func_150B0348` in [`generated_DC6B0.c`](../../conker/src/game/generated_DC6B0.c)
now matches all **177 body/slot words**, frame **224**, with no alignment tail.
Complete semantic C replaces the zero-return placeholder. The unchanged
O2/g3/MIPS2/O32 profile emits **177 words / frame224**, **124 direct bound words**.
**53 checked word/binding rows** normalize one closed initialization permutation
within indices9..66. Every instruction, operand, object home and service call
position is preserved. No instructions are inserted or omitted; no padding
locals, register hints, new profiles or frame mappings are introduced.

Fresh production is **4,933 / 5,527 (89.25%)**, Game **4,260 / 4,854 (87.76%)**,
Init **492 / 492**, Debugger **181 / 181**, zero address drift and **594** still
different. The current 90% threshold is **4,975**, leaving **42 accepted matches**.
The **27 absolute-C symbols / progress-span inventory audit**, quaternion hold
and inherited-SP-4 deferral remain open. Only the recovered root earns credit.

## Recovered behavior and interfaces

The minimum API is **void(u8 *actor, u8 priority, s32 context)**. The actor is a
valid object with float coordinates at0x14/0x18/0x1C. A real 12-byte position
snapshots X, **Y + 30**, and Z once. A **108-byte emission descriptor** and
**60-byte burst descriptor** are actual typed objects. The second descriptor
retains this snapshot across the first effect callback, including changes to
the actor and the first writable packet. Unknown fields retain offset names;
the first packet's byte5 and bytes101..103 remain unwritten.

The emission uses count/range10/7, kind108, field06=0x5103 and header0x200005.
Fields10/12 are30/15. Bytes1C..25 are127,75,6,255,128,83,0,100,100,255;
fields26/28/2A are32/7/32. Fields0C/14/18 are zero. Fields2C/30 read
D_8009F7DC/E0, field34=200, and position copies the snapshot. Fields44/46/48/4A
are0/-25/255/21; fields4C/50 are5/25; fields54/58 read D_8009F7E4/E8.
Flags are0x40E07, bytes60/61/62/63/64 are16/-1/8/6/1, and payloadValue reads
D_8009F7EC. Submission is **func_15153634(&emission,255,priority,context)**.

After that call, the burst uses count/range36/10 and the original snapshot.
Angle/range is0/255, pitch/range-40/20, speed/range11/8, vertical/range reads
D_8009F7F0/F4, lifetime/range34/15, and scale/range/spread reads F7F8/FC/F800.
These globals are loaded live after the first callback. Submission is
**func_15152190(&burst,D_8009F790,D_8009F7A4,5,65.0f,0,priority,context)**.
The resource and scale arrays each have five captured four-byte elements.
Their identities and values stay live through the call.

| Actual object | Entry-relative home in raw and original streams |
| --- | ---: |
| Position snapshot (12 bytes) | -12 |
| Emission descriptor (108 bytes) | -120 |
| Burst descriptor (60 bytes) | -180 |
| Saved RA | -188 |

The sole original direct caller is **func_1507D754**, a **252-word retained
GLOBAL_ASM** routine in game_A9D90.c. Its call at VA1507D800, word43, forwards
the actor in S0, priority255 and context1 in the call's delay slot. Its next
branch/delay pair ignores the root result and forces the parent result to0
at VA1507DB20. No unowned literal JAL or aligned pointer literal is found;
computed callers are not excluded. The parent remains unconverted and receives
no new C credit, despite its original assembly slot already being exact.

The direct providers are **15153634 (224 words)** and **15152190 (228)** in
generated_17CAF0. The first remains original GLOBAL_ASM and the latter remains
a three-word zero-return C placeholder. Both provider sources and objects are
unchanged. Original provider execution in this task does not count as restoring
either C body. The next recovery lead is the 228-word burst provider.

## Complete owner and scheduling proof

Original VA150B0348..150B060C / ROM0DD7F8..0DDABC has SHA256
**3896569ffcb0ab5f09db8951c776afb834edb3b04696d5f6fa5821089d0545a3**.
Selected candidate-v7.c has SHA256
**ec4bfc5d829a348c5a090d7b07ef8ee927e1897f6d3f4c01144994c689ad1377**.
Both whole-owner padders equal an independent original-assembly substitution,
SHA256 **62dbd4dda076bd0e798c836c24fb2d5d8f19eff6f587ced2561f8ada37c627d7**.
All **17 other functions**, **36 previous guards**, retained func_150AF200
assembly reference and pools stay fixed. The actual owner recipe has all
five stages: asm-processor, IDO, post-processor, padder and GNU assembler.

Every raw text byte/gap, symbol/string record, section header and register mask
is accounted. The raw text gaps before/after recovery are0/8 bytes. No section,
pool or table is added. GPR mask2734817278 and FPR mask4145141 remain unchanged;
actual FPR operands3478869 and conservative companion bits666272 stay fixed.
Options repeat the register information. Five inherited asm-processor orphan
strings are explicitly covered in both string tables. Raw .mdebug changes are
recorded, with no debug-data exclusions from the runtime owner audit.

Instruction/binding tokens in indices9..66 form the same multiset; every word
outside that block stays fixed. **60 cases / 180 executions** stop before
dispatching word67 and compare complete live GPR/FPR, memory, HI/LO and condition
state. Arbitrary incoming FP patterns, including NaN payload bits and signed
zero, agree without using a service call to erase temporary-register differences.
The tracking layer records the boundary membership probe as a visit; the last
dispatched PC/word proves the boundary instruction has not executed. Two early
fixture assertions mistook the tracking bookkeeping for the dispatch boundary;
the diagnostic and corrected checks are retained. Candidate bytes are unchanged.

Raw initialization accesses occur in a different order. Only original and
normalized access/fault prefixes are claimed identical. No portable C fault,
FCSR, NaN-operation, hardware or gameplay equivalence is inferred.

## Focused qualification

- **Guest:** 450 cases / **1,350 executions**, all177 root words visited.
  Original/raw/normalized complete returned states and calls agree, including
  all private addresses and packet bytes. Original/normalized access traces
  agree. Cases cover all256 priority bytes, full context words, signed zero,
  two stack phases, actor/first-packet mutations and live globals/tables.
- **Native:** 354 cases at O0/O2/O3, **1,062 executions**, separate SDK32 units,
  strict aliasing, LTO and trapping UBSan. Golden values come from actual
  original-root executions. The actor, both packets and five-entry arrays
  are real typed objects. All **104 defined emission bytes**, **60 burst bytes**
  and **40 table bytes** pass; unwritten padding is not asserted.
- **Interfaces/controls:** **72 SDK layout pins**, **24 effective ABI rejects**
  under IDO/native32, and **27 ordinary defined-C negatives**. Every negative
  compiles and fails an explicit protocol check (exit11..14); no signal or
  invalid-memory result earns credit. The root's three incoming homes, both
  unsigned priority reloads and all four/eight provider argument lanes pass.
- **Actual caller:** 48 cases / **144 executions** connect the original
  **six-word VA1507D7F8..1507D810 window** through the root to VA1507DB20.
  The original JAL/delay slot and forced parent return0 execute. This does not
  claim execution of the full252-word caller.
- **Actual providers/copy:** 72 cases / **216 executions** run both original
  providers and the original11-word memcpy. Observed coverage is **218/224**
  emission words, **221/228** burst words and **11/11** copy words under this
  root's fixed arguments. There are **2,844 first-allocator entries**, **8,172
  model-factory entries**, and **1,440 actual copy entries**, including success,
  NULL allocation and alternating failures. Count ranges, table selection,
  selected model scale/resource, both interfaces and success-only four-byte
  payload copying pass. Original/raw/normalized complete connected states
  agree; original/normalized access traces agree. RNG, sine, heading, allocator
  and model services remain bounded leaf contracts. A local NEG.S oracle models
  the emitted sign-bit operation. The first copy capture stopped before writes
  because the ROM is a fingerprinted live input rather than a baseline copy;
  the corrected route verifies that exact ROM hash before its bounded read.
- **Objects:** **318 guard-control runs**, **20 GNU links**, four independent
  layouts /14 symbols, including signed HI/LO carry seams. **198 access-cut
  pairs**, maximum98 accesses, establish complete original/normalized prefix
  states and instruction/delay identity. All prior guards/neighbors stay fixed.

## Whole image, public replay and continuation

Actual isolated Make and fresh production Make each execute one IDO compilation
and all five owner stages. The full image equals a separate **1,454-input
original-substitution link** and literal image predictor: **989 changed bytes =
562 code +427 metadata**, **44 precisely accounted symbol permutations**, zero
growth/exclusions. All **5,947 other named functions**, **1,454 other objects**,
**189,088 protected bytes across720 owners**, conversion rows and denominator
stay fixed. Production inputs are independently rehashed before and after;
only the selected source, ledger, root object and ELF change.

Final ELF SHA256 is
**00c83c00517b5da1f34310fd58ae1aef7faf0283616ae127ecdc84070e2b0fc0**.
The independently read-back private bank is `private-qualification-v20.zip`,
SHA256 **7fa711ccc8df097e592f96d25f8e253d36a48facde71e46af4f5ff0a1b660a04**,
381 members. Original bytes, source candidates, frozen baselines and banks stay.

Sixteen public files expose nine focused tests:
`python3 -B -m unittest tools.tests.test_game_actor_emission_pair_150b0348_match -v`.
Use fresh owned children of the retained private task. Both embedded and owned
sibling namespaces pass before and after adoption; the dirty real tools checkout
is preserved. Actual Make/link evidence is explicit reuse, while focused checks
and image prediction execute afresh. Both shared32-smoke checks pass, and
**10,239 old helper/fixture hashes** are checked afresh. Unchanged broad suites
are receipt reuse, not fresh execution claims.

The first public setup ran zero tests because ABI preparation requested the
normalized object before selection had generated it. The failed replay and all
initial published files are retained in `failed-publication-v27.zip`, SHA256
**f7226f9d77026dcd33128e0a869bfbf752a146b79531952e1b4842275aa27796**.
Repair27 changes only setup order, the fingerprint helper's seal pointer and
their manifest hashes in both owned namespaces. It uses **task-seal-v27.json**
and fresh v27 replay directories; candidate/private qualification bytes stay
fixed. The failed replay is retired only after independent archive readback.

Graph reconciliation retains all **100,169 prior IDs**, all16 unchanged C
neighbor annotations and the retained GLOBAL_ASM/provider. The owner has17
current C definitions; 15 public Python AST files and this note are reconciled
in scope. Corpus-shrinking ordinary updates are recorded without forcing them.
Final counts/ID retention are in the scoped receipt. Tools are committed before
the consumer pin. Closed replay/overlay outputs are removed only after verified
banks or independent retained-copy proofs. Transparent compression of sealed
predecessor folders preserves hashes while reducing physical allocation.

Next inspect **func_15152190**, the original228-word/frame240 burst provider
just exercised here. Its C placeholder remains unchanged and uncredited until
its own source/ABI, complete owner/image, production and documentation gates.
The retained ASM parent/emission helper and broader Game/inventory queues remain
open. No host build, Release change, save/ROM modification, push or dependency
upgrade is part of this work.
