# 2868 - View coefficient commands restored as guarded C

`func_1515D6D0` is restored from its zero-return placeholder to a semantic
**Gfx *(Gfx *, s32 view)** display-list routine. The final **145-word** body
and slot match retail, with frame **0x18**, no alignment word, and no inserted
or omitted instruction. **100 words emit directly from C**; **45 guarded
register-field changes** close the remaining compiler allocation difference.
This is a guarded match, not an unassisted raw-C byte match.

The actual production ELF recount is **4,843 / 5,525 (87.66%)**, Game
**4,170 / 4,852 (85.94%)**, Init **492 / 492**, Debugger **181 / 181**,
zero address drift and **682** still different. The 90% goal remains active:
its threshold is **4,973 / 5,525**, requiring **130 further matches**.

## Function, interface and source

Owner `generated_18A8F0`; VA **1515D6D0..1515D914**, prepared-ROM bytes
**18AB80..18ADC4**. The routine emits zero-light and lighting commands,
calls the existing matrix-coefficient helper `func_1515EF74`, then emits 12
MoveWord commands at index **0x10**. Offsets appear in the retail order
**0,8,4,12,16,24,20,28,32,36,40,44**. The returned cursor advances by 14
Gfx commands, or **112 bytes**. The hardware meaning of this custom index
is not inferred beyond the observed command stream.

The helper receives the encoded matrix root plus **view*0x180 + page*0x40 +
0x100**. Its existing semantic C and machine body are unchanged and receive
no new matching credit. The four coefficient words at `D_800DCD10` are read
again after each command-word store. This reload and store order matters
when guest output aliases the coefficients. Unsigned left shifts preserve
the intended 32-bit bits without signed-left-shift undefined behavior.

The shared `functions.h` prototype now uses Gfx pointers and a signed 32-bit
view. Four original sites, **15018ADC,15018B88,15019570,15019664**, belong
to `func_1501878C`, `func_15019464` and `func_150195A0`. Their input cursor's
32-bit word conversion is explicitly retained inside the recovered pointer
interface and explained in a source comment. This keeps **all 16 raw caller
functions, bindings, pools and the entire padded caller object unchanged**.
The initial plain-pointer spelling changed 36 register-allocation words in
the first parent and was rejected. No new caller guard or body change is
needed for the selected source.

## Existing owner profile and padding

The pre-existing Make override **-Wo,-loopunroll,0**, alongside **-O2 -g3
-mips2 -o32**, is preserved. Early generic-profile probes omitted this flag
and oversized a neighboring point-color shader; they are historical probes,
not qualification evidence. The selected body is rebuilt with the real owner
profile. All **34 neighbors**, three retained GLOBAL_ASM routines, pools and
every allocatable raw section remain fixed.

Both complete owner emitters equal an independent original-assembly
substitution. The generic comparison uses a layout derived from the immutable
ASM owner's actual end **1515FDA0**: the global C index's last nominal slot
extends **468 bytes** into the next slice, through **1515FF74**. This is an
explicit secondary-test fixture; production Make, global layout, original
assembly, slot boundaries and compiler profile are unchanged. Original jump
labels are retained. The authoritative production generated-slice recipe
matches the qualified complete object.

The 45 differing words contain only temporary-register fields. A symbolic
dataflow check compares ordered RAM accesses, an opaque helper effect,
return cursor, SP lifetime, RA and callee-saved registers. Ten deliberate
register/data mutations fail. No source assembly, forced registers or opaque
replacement of the semantic routine is introduced.

## Shared-header qualification

Make's actual source set contains **198** consumers of the repaired shared
header. Their qualified before/after recipes contain **410 IDO invocations**
(some owners have multiple compiler variants). Fresh structural rechecks
cover **198 padded pairs**, **205 raw pairs** and **2,121 function bindings**.
Every retained section, flag, symbol and named relocation is fixed.
**193 objects** are wholly identical to frozen inputs; five differ only in
non-allocated debug metadata. Their complete input bytes and hashes remain
banked. This existing debug discard policy is unchanged.

All 198 freshly built header-consumer objects are included in the independent
GNU link comparison. Their retained production artifacts are preserved after
the causal before/after proof. The shared header's original LF bytes remain
unchanged outside the single prototype edit, and the caller keeps its original
LF line endings. The inherited CRLF `structs.h` diagnostics are retained.

## Semantic and boundary checks

- **Guest:** 1,001 cases / 4,004 executions across original, raw and both
  padded streams; all 145 instructions reached. Full RAM, frame, cursor,
  helper packet and callee-saved state agree. Twelve alias classes include
  coefficient/output overlap, cursor-home/global overlap and saved-RA
  overwrites. The expected control escapes are modeled explicitly.
- **Faults:** 288 original/both-padded literal prefix triples, 288 raw
  RAM/call/access prefixes and 27 backing-fault checks. Raw temporary-register
  CPU fault-state identity is not claimed.
- **Native32:** 640 direct/function-pointer calls per O0, O2, O3 and two-TU
  LTO profile, **2,560 calls** total, with UBSan trapping. All 512 Gfx output
  canaries, cursor, helper address and terminal globals are checked. Matrices,
  output and globals are disjoint and backed; native view/page inputs are 0/1.
  Seven deliberate runtime mutations fail. Guest stack aliases are not
  described as portable native C cases.
- **ABI/SDK:** 12 layout/command pins under IDO and GCC; eight effective
  rejects cover wrong layout, return type, parameter type and arity.
- **Original callers:** 1,740 cases / 6,960 executions connect all four actual
  instruction windows to the callee, yielding 6,912 target entries. All four
  advanced cursors are consumed; eight delay-view/return-cursor controls fail.
  Full parent routines are not reexecuted; their entire raw and padded machine
  bodies are unchanged.
- **Guards/linker:** all 145 word mutations rejected by the raw checker;
  200 unguarded edits remain visible through both emitters; 90 guard-preimage
  and 90 injected-binding rejects; all seven relocation edits remain visible
  in both emitters; four allocatable-metadata controls; 20 actual GNU links
  cover low halves 0,7FF8,8000,FFF8 and separate code segments. No rebased
  gameplay-execution claim is made.

The existing floating-point helper, rendering hardware and complete native
parents are outside these bounded runtime claims.

## Production and custody

Fresh actual target/caller recipes use **16 stages / four IDO calls** per
replay. Production uses the planned **two IDO calls**. All **712 production
objects** are audited. The strict independent image predicts **440 changed
bytes**: **438 code bytes + two symbol-size bytes (12 -> 580)**. All **5,948
other named functions**, **189,088 protected bytes / 720 owners**, addresses
and guard history remain fixed. There are **zero metadata permutations** and
**zero image exclusions**. Six whole-image corruptions are rejected.

Production ELF SHA-256:
`fee4d501a2fe8901166ea63322b6f4baae5472d27a38d5a555801bca90e486bf`.
Selected padded owner SHA-256:
`b7526939540c5d4baac3cc6f5dfafbfc4f78a78906362379a4792933d675aced`.

The sealed package provides two independent tools namespaces. Pre-install,
installed and committed replay receipts, tools-check, retained-ID scoped
Graphify reconciliation, tools-first/consumer-second commits, immutable banks
and phase-drift/final-audit receipts are stored in the ignored N219 packet.
This graph operation is scoped AST reconciliation, not full-corpus extraction.

No Claude call, push or host build/launch is part of this recovery. The real
dirty tools sibling, frozen Release, original assembly and parked/shared/
handwritten/inherited-stack exclusions are preserved. The local host-port
folder has no applicable source checkout for adopting this N64-only matching
change. Root README receives aggregate rows only; detailed recovery belongs
in this note. Continue ordinary remaining Game inventory after custody closure.

Baseline consumer: `d8aaa56836abded27b0de92b17b20e0c75ab12c0`.
Baseline tools: `f70d9f8e842c12201c9fa0f7113b07f3e72b31e7`.
Selected source SHA-256: `006f39bb3d711d8334036aa44cf93dcccb8f9cf88179df9a6bdc07413695424c`.
