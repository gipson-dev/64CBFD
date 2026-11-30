# Actor movement reset byte match - 2026-11-30

`func_150235DC` in `conker/src/game/generated_49D30.c` matches all **108 retail
body/slot words**, with its original **32-byte frame**. Semantic C emits 104
words directly; four expected-word guards rename one closed signed-byte
temporary from A0 to V0. No frame, address, branch, schedule, instruction
count, insertion or omission is normalized. The owner retains its existing
O2/g3/mips2/o32/-Wo,-loopunroll,0 compiler profile.

Accepted production is **4,760/5,527 (86.12%) total**, **4,087/4,854 (84.20%)
Game**, Init **492/492** and Debugger **181/181**; zero address drift and
**767 different** C functions. Exactly one new C match is credited.
**215 more** reach 4,975/5,527 and the active 90% goal. The previous accepted
checkpoint is [Note 2781](2781-game-actor-timed-motion-direct-byte-match-20261130.md).

## Source and interface

The body is VA `0x150235DC..0x1502378C`, ROM `0x50A8C..0x50C3C`, with no
alignment tail. The recovered interface is
`void func_150235DC(struct127 *unused_actor)`. The ignored incoming word is
still stored at the original incoming home; the actual selected actor comes
from `func_15083E90(1)`. The function preserves its canonical name and uses
existing actor field names. A captured signed byte retains retail's final
reload without arbitrary padding or changes to shared struct declarations.

The routine first clears bit 0x200 of pool actor zero's 0x25C word. It skips
the reset when `D_800C35AA` is set or lookup one fails. Otherwise it records
the selected actor index using the 0x32C-byte stride, clears horizontal
velocity, an optional modifier's first float, float 0x54, halfword 0xCC and
byte 0xD0. The modifier pointer is treated as opaque storage; native fixtures
allocate a correctly aligned float-bearing object rather than accessing
shared padding through an incompatible object type.

The water branch preserves ordered comparisons against `D_80096A1C` and
current Y. It sets the water byte and clears vertical velocity/gravity, then
conditionally clears 0xB2 and calls `func_1508F060` using the signed 0x1A6
height threshold or modifier flag bit zero. The other branch clears water
state, restores Y and 0x1CC from 0x180, and sets velocity -4/gravity 5.
The Y delta is calculated after any water-reset provider mutation. Transient
bytes are cleared, the actor is selected through `D_800D154C`, and
`func_1507F640` is called. Its modifier pointer is reloaded before byte 0x23
and the final actor bytes/halfwords are cleared. The global context is not
restored afterward; this matches retail. No extra null checks are introduced.

The first private source emitted 107 words, dropping the final signed reload.
Capturing that byte in a named signed word recovers 108 words/frame32 and
104 literal words. Thirteen ordinary owner probes preserve 56 neighbors and
initialized pools. Wider assignment chains and declaration-width changes
either regress the code or leave the same local register difference; none
is installed merely for a smaller diagnostic difference count.

The four guards are offsets **0x184,0x194,0x198,0x19C**: the LB at actor+0x287
and its three SB consumers at 0x286/0x285/0x284. An independent symbolic block
uses an arbitrary signed byte, proving equal memory accesses, values and
order. All 15 relocation positions are unchanged. The remaining epilogue
does not consume A0/V0. Incidental raw scratch-register live-outs differ;
their equality is not claimed. Original and normalized machine states are
literal-equal, including private RAM and registers.

The aligned ROM census finds one direct JAL, ROM `0x4BDA0` /
VA `0x1501E8F0`, in `func_1501E81C`, and no exact-word function pointers.
The original six-word caller window passes S0 in A0, then makes two ordinary
calls with S0 arguments before consuming any result from this routine.
The linked window tests recover the ignored pointer/void result contract;
both raw and normalized streams converge to the same full state after those
calls. This does not establish absence of computed references or execute the
complete caller and its following providers.

## Qualification

- The complete raw owner preserves **56 other functions** and adds no pool.
  Both padders emit equal code, references and extents. Original-target ASM
  injection produces the same complete padded owner. The actual three-stage
  Make recipe agrees, with only private source/guard paths redirected.
- **312 guest cases per four streams /1,248 executions** compare original,
  raw C and both padded outputs against an independent ordered contract.
  Cases include gate/null paths, all 26 lookup positions, water/height/flag
  boundaries, unordered predicates, four arithmetic rounding modes, provider
  clobbers and mutations, actor/modifier/pool aliases, stack phases and an
  ignored incoming-home overwrite. Raw public memory, calls, observations,
  floating operations and access traces agree. Original and both normalized
  streams agree in complete physical state. **221 fault-prefix triples**
  agree. Six supported-opcode semantic controls fail effectively.
- **56 guest cases** connect the original **72-word actor lookup** and
  **17-word water-effect reset**. The independent lookup expectation scans
  26 active/ID entries; the water model clears its six row bytes and final
  word. The large final provider remains opaque. Of the 108 parent words,
  107 execute; duplicate unreachable load `0x150236F4` remains statically
  exact. Comparison exception flags/hardware FCSR are not qualified by the
  predicate model; arithmetic rounding/flags are a bounded software model.
- **24 executions** connect the original six-word caller window, including
  skipped/null actors, mutated actor state and the original two children.
  Wrong subject and follower argument controls fail. The raw A0/V0 difference
  is dead at the next ordinary call boundary, without a frame or ABI rewrite.
- Actual typed SDK32 C passes **248 cases at O0/O2/O3 /744 executions**, strict
  aliasing, no inlining, trapping UBSan and float-cast-overflow checks. All 27
  used actor offsets and the complete 0x32C extent are asserted. The modifier
  has a real float at zero, and the pool has 26 allocated actors. Six compiled
  source controls fail by output/observation mismatch. Guest-only aliases and
  hardware floating flags are excluded from this native contract. A harness
  pointer-identity fallback was corrected before accepting the negative
  control; production source did not change for that fixture correction.
- **16 actual GNU links** cover four entry/helper/data rebases and HI16/LO16
  carry groups. All raw relocation predictions, derived four-word guards and
  padded original streams agree. Both padders reject eight stale, duplicate,
  relocation-corrupt or out-of-bound guard variants.
- Independent original-ASM and C complete-image links agree. The separate
  predictor reconstructs **every ELF byte with zero exclusions**: the
  432-byte retail slot, the target extent from 12 to 432, and the finite
  adjacent symbol/string rotation of D_80096A1C and D_8009FE1C, including
  every affected st_name reference. **361 bytes change:353 code and8 metadata**;
  no ELF growth occurs. All other definitions/loaded sections remain intact.
  Protected data stays exactly189,088 bytes across720 owners at its address.
- Both selected tools roots pass four fresh pre-install tests and three
  installed tests apiece. Reports, imported tools code and opened data agree
  exactly, with one explicit empty namespace shim in the isolated overlay.
  The dirty real sibling remains untouched. Shared `make tools-check` passes.
  Installed checks execute production object/ELF code, the original caller
  window and the actual live C; earlier unchanged owner/image/guard/rebase
  qualification is explicitly reused rather than claimed as fresh execution.
- Production compiles only this owner. The ELF equals the strict prediction.
  The exact old guard prefix is retained with four appended rows; all other
  source/header/compiler/object/layout/conversion inputs agree with the frozen
  baseline. Fresh linked recount establishes the production figures above.

The original 379-word `func_1507F640` remains an unrecovered C placeholder;
this parent match does not restore or qualify it. Provider models and static
matching are separate from gameplay, hardware and host-port acceptance.
The frozen `64CBFDOGL` Release remains untouched. Zero Claude calls are needed
for this routine; Codex owns implementation and validation.

## Reproduction and continuation

Ignored packet/bank:
`conker/build/game-actor-movement-reset-150235dc-n131-private`.
From the consumer root in PowerShell, the native preflight and WSL runner are:

```powershell
& 'C:\Users\grego\AppData\Roaming\uv\tools\graphifyy\Scripts\python.exe' -I -B -X utf8 conker/build/game-actor-movement-reset-150235dc-n131-private/run_pair_native.py installed
```

The pre-install suite targets the recorded before phase. After banking, the
checker verifies the current accepted consumer/tools commits, committed
source/docs blobs and the independent gzip graph archive plus decoded digest.
Only the exact six documentation files and graph may advance to that accepted
non-code checkpoint; compiler, ABI, source, guard, object and other pins stay
strict. Both roots are replayed again from the bank. Simulated live-doc/ELF
drift, counterfeit bank docs, stale HEAD and graph corruption are rejected
without changing real files. A bare unittest call without a native receipt
intentionally rejects later docs/graph drift.

Graph refresh retains all prior IDs and records the current C definition;
the retention-preserving AST refresh is scoped, not full-corpus extraction.
README changes only aggregate matching rows. Tools are committed before the
consumer. Exact commits/hashes and the next function are stored in the private
resume checkpoint. Continue remaining Game functions under the same gates;
keep unresolved linked-flag/decoder candidates private. No push is performed.
