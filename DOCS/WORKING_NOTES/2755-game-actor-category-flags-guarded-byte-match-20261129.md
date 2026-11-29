# Actor category flags guarded byte match - 2026-11-29

`func_15039CC8` in `conker/src/game/generated_64120.c` replaces its zero-return
placeholder with the complete semantic actor-category flag updater. Accepted
production measures **4,735 /5,528 (85.65%) total**, **4,062 /4,855 (83.67%)
Game**, Init **492/492**, Debugger **181/181**, zero address drift and **793
different**. This adds one match; conversion rows and denominators are unchanged.
**241 more** reach 90% at **4,976 /5,528**. Initial tools `8884544e949325e7b725991f598352d455e5aeb0` was
committed before source installation. The bounded dependent-debugger validation
revision is tools `ff7797bdd13078321d44aef2afad46e21998b87e`, committed before the consumer. Previous consumer
`d5eb3000162b270e9f1eac4b76c41fc45d904b87`.

| VA / ROM | Retail words | Raw words | Frame | Direct bound words | Checked rows | Relocation rows | Omissions |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `15039CC8..15039ED0` / `67178..67380` | 130 | 130 | 0 | 104 | 26 | 4 | 0 |

All **520 bytes** match retail after the checked normalization. Raw compiler
output is not byte-exact. The unchanged retail profile emits the full semantic
body; 26 appended expected-word rows normalize two closed GPR-role phases and
the adjacent independent LUI pair. The HI16 bindings move with their instructions;
four rows check relocations. No instruction insertion, omission, alignment word,
frame guard, fixed-register binding, volatile or production compiler-flag change
is used. Four unreachable words at indices **66,73,80,122** remain literally exact.

## Behavior and actual actor interface

The current interface is `void func_15039CC8(struct struct127 *actor)`. It returns
immediately for a null `actor->channel_descriptor`, then snapshots the actor's
category. Category **0x53** with type **0x15**, or the runtime byte `D_800BE9B4`,
initializes three descriptor channel groups at +0x30/+0x33/+0x36 to **40/0/4**.
The category map `D_80097E7C` selects one of 24 halfword lists using the count
table `D_80098050` and pointer table `D_80084380`. Zero selection returns. A
matching type sets mask **0x04** in actor byte +0x2FB.

Without a list match, interaction state one sets the flag when health is zero,
when in water with velocity below five, when the attached child byte +0x197 is
nonzero, or when velocity exceeds twenty. Other states set it only for zero
health. Repeated actor/type loads preserve aliases after descriptor stores;
the unsigned count and original four-way scan/remainder are retained without
an invented list cap or pointer gate.

The source uses existing named SDK actor fields. The new `u8 *channel_descriptor`
at **0x324** refines `pad320[12]` into four bytes, the pointer and four tail bytes.
Actor size remains **812**. All **323 preexisting field offsets and nonrefined
extents**, represented by **646 constants**, agree before/after under both IDO
and native SDK32 compilation. Existing production source has no `pad320` use.
The functions header carries the shared typed declaration.

The complete 11-word original caller `func_150627D4` clears +0x2FB, calls
`func_1503B840`, reloads its saved actor argument in the delay slot, and calls
this routine before restoring RA/SP. Its current C source ignores the result.
All **89 raw functions and bindings**, pools and both complete padded caller
owners remain identical after both SDK header changes. The one aligned retail
JAL census is at ROM **0x8FC98**; this does not rule out computed routes.

Current void spelling is compatible with that caller; the historical C return
spelling remains unproven. The qualification preserves actual machine **V0**:
zero on null/zero mode, mode-minus-one for zero count, or cached type on a positive
count. GCC LTO accepts a wrong return type when the result is discarded; this
limitation is measured. A direct definition/shared-header contract rejects the
wrong floating return, while LTO specifically rejects a floating actor argument.

The existing 30-word constructor `func_15036C70` calls allocator **0x10003C40**
with `(72,1,0,0)`, stores +0x324, calls `bzero` for 72 bytes, and writes six
initial floats. Both original stack phases execute. This establishes allocation
and initialization evidence, not a global descriptor-lifetime invariant. The
868 original table bytes and constructor receipts are pinned by immutable hash;
unchanged evidence is reused rather than claimed as fresh packaged execution.

## Qualification and boundaries

- **Native SDK32:** 2,288 fixtures per O0/O2/O3 profile, four SSE rounding modes,
  **27,456 executions**, actual proposed SDK headers and separate source, harness
  and owned runtime translation units. Each case compares all **3,441 public
  bytes** literally. Strict aliasing, trapping UBSan and LTO are enabled. The
  finite native domain includes 128 complete C-caller fixtures and eight valid
  typed alias classes. Twelve compiled behavior controls reject with exit 42;
  the two ABI controls above reject for the stated mechanisms. The owned
  freestanding i386 IO runtime avoids requiring unavailable 32-bit libc headers;
  no system package installation was performed. Every packaged profile is freshly
  compiled, with no private executable reuse.
- **Connected guest:** 2,408 cases across original/raw/normalized streams,
  **7,224 executions**, 134 complete original caller fixtures, all 126 reachable
  callee words and all 11 caller words. All byte counts, 24 retail modes and nine
  alias classes are covered. Complete memory, calls, V0, all FPR/FCSR and ordered
  accesses agree. Original/normalized complete register/event states agree
  literally. The preceding service is an opaque fixture with modeled clobbers
  and mutations; its implementation is not restored by this match.
- **Closed role proof:** 96 reachable packets and **119 universally quantified
  edges**, three loop back edges, independent dead-register poisons and complete
  alias write history. V0, preserved ABI, HI/LO, FP state and ordered memory/FP
  effects correspond. The only silent commute is the two independent adjacent
  LUI instructions. Pinned counters prove three descriptor iterations and at
  most 255 scanned elements across all 256 unsigned counts. Seven effective
  proof controls reject. Literal raw scratch-register parity is not claimed.
- **Faults:** 644 groups across three streams, **1,932 executions**, 25 fixtures.
  All short-path access cuts and eight sampled cuts for each of three maximum
  255-element paths are checked. Fifteen sparse fixtures include ten required
  storage faults and five skipped-storage gates. Original/normalized complete
  fault states agree literally; raw memory, trace, V0, preserved ABI, all FPR/FCSR
  and fault PC/delay agree. Hardware MMU and unmasked FP traps are outside scope.
- **Owner, padders and actual Make:** all 18 other raw/padded functions and
  pools remain unchanged. Both complete before objects equal the frozen bank;
  both after objects equal actual GNU Make output and an independent original-
  assembly whole-owner reference. The generic padder's separate metadata adapter
  retains all **49 exported labels**, without borrowing instructions. Four
  stale-word/binding controls reject. All three actual retail generation
  commands run with only source/CSV paths retargeted and identical compiler flags.
- **Actual relocation links:** **16 GNU links**, four routes across four entry
  deltas and data HI16/LO16 seams 0x7FFC/0x8000/0xFFFC/0x10000. Raw links equal
  independent binding predictions; both normalized routes equal the original.
  Two unexpected-relocation controls reject while preserving existing bindings.
- **Strict full image:** reference, proposal, independent prediction and actual
  production ELF are byte-identical, **zero exclusions**. Exactly **491 bytes**
  change: 394 target-code bytes and 97 explicitly predicted metadata bytes in
  `.game`, `.symtab` and `.strtab`. Target size changes from 12 to 520 at its
  fixed VA. Three closed serialization cycles are predicted from the frozen
  image: `(D_80097E7C,D_800A571C,D_800A141C)`,
  `(D_80084380,.L150637F4_game_data,.L15190118_game_data)` and
  `(D_80098050,D_8009D750)`. Every other canonical definition, address, extent
  and string multiplicity stays fixed. No section-wide metadata mask is used.
  **720 protected data owners /189,088 bytes** remain exact, SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
  Owner SHA256 `d9a64d5bc4768cf5672b055c152db39ee9ba3f9a7df9f5f31c389c1cf91b47df`;
  ELF `2adbae9d55384fdd2ee4e4e4c80e28e49a6d4ec7b7487a8043af01e110a6863f`.
- **Packaged replay:** six tests in each selected tools root before and after
  installation, **24 fresh tests**. All semantic report rows and selected-root
  import/data closures agree, excluding only separately recorded linker wall
  times. **2,594 frozen dependencies, 19 task files, 87 sealed qualification
  snapshots**. Shared `make tools-check` passes. All production header-dependent
  objects are audited without exclusions. One existing neighboring Warning 712
  remains; no compiler warning is added.

The header-dependent `debugger_258ED0.c.o` also rebuilds. Its `.text`, relocation
contents, symbols and every other non-debug section payload remain literally
identical. Nonallocated ECOFF `.mdebug` grows **92 bytes**, with the section table
and following relocation section offsets adjusted exactly. An explicit full-file
predictor accounts for that debug payload and the precise extent fields. Two
independent actual Make builds at the original cwd/argv reproduce before/after
objects after replacing only **44 NUL-terminated ten-digit compilation epoch
strings** per build. Every timestamp is inside nonallocated `.mdebug`, at its
exact recorded offset, and within the invocation's observed wall-clock interval;
all remaining bytes compare literally. These two Make derivations are retained
by exact hash and reused by the installed suites, not claimed as fresh builds
per suite. The production ELF still compares completely with **zero exclusions**.

The pre-install pair ran the original packet validator. Only the packet validator
and manifest were subsequently revised to enforce this exact dependent-object
audit; semantic source, native fixtures and all six tests remain unchanged.
`packet-validation-revision.json` retains both file versions and the original
pre-install receipt. The installed pair runs the revised validator in both roots;
the **24 fresh tests** comprise twelve before and twelve after this bounded
validation change. The original **87 sealed snapshots** remain unchanged, with
five separately fingerprinted dependent-debugger audit inputs added.

## Documentation, graph and continuation

The root README changes only two aggregate matching rows. Five concise indexes
link here. The retaining scoped Graphify refresh covers the owner, both changed
SDK headers, fifteen Python task modules and three C fixtures. It retains all
**81,334 old graph IDs** and qualification metadata, updates current definition/
prototype tags, and records the precise descriptor field separately with zero
credit. This is not full-corpus extraction. Hook termination, atomic publication,
production and immutable-bank receipts are in
`conker/build/game-actor-category-flags-15039cc8-private/`.

The read-only host sample
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_15039CC8.c` contains only
initialized locals and a null statement. Active host build selection is
unverified; this sample establishes no active host implementation. No host
edit/build/launch was performed; Release stays frozen. The real dirty
`64CBFD Tools` sibling is preserved. This routine required zero Claude calls
and zero subagents, with Codex as sole writer. Tools and consumer commits remain
local, without a push.

The 90% goal remains active. `next-read-only-target.json` pins the next candidate
from the sealed N101 bank, with zero additional credit. Keep `func_1514EECC`
parked and retain the `func_150AE280`/`func_150A6760` mixed-boundary handoffs.
Every further match requires its own complete qualification gates.
