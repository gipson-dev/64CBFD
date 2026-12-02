# 2820 - Attached-effect updater guarded C match

Accepted 2026-12-02. `func_1515589C`, the final placeholder in
`generated_182C30.c`, now contains its complete semantic C state machine.
All **280 retail words / 1,120 bytes** match in the original **80-byte frame**.
The compiler emits 278 words; **262 aligned words emit directly**. Sixteen
expected-word/relocation guards normalize private spill and independent
instruction scheduling, including two insertions for the retail return sequence.
No words are omitted. The owner now has nine restored C routines.

Production is **4,795/5,525 (86.79%) total**, Game **4,122/4,852 (84.95%)**.
Init remains 492/492 and Debugger 181/181. Zero address drift, 730 still
different; **178 more to 4,973/5,525 for 90%**. Conversion rows and byte
statistics are unchanged. The 90% matching goal remains active.

## Registration, types and behavior

Original VA `1515589C..15155CFC`, prepared `182D4C..1831AC`, SHA-256
`639a60ebb65f7e3b402f2ebc715bd1583d750ea7bca4f6934fad4baf054ae712`.
No direct JAL references exist. The unique aligned pointer at prepared
`230FA8` / VA `8008C4E8` is update slot +0 of resource type **0x50** in
the 52-byte `D_8008B4A8` descriptor table. The original 74-word
`func_151670C0` dispatcher passes the same owner pointer and ignores the
return register: the recovered signature is `void (AttachedEffect15155CFC *)`.

The shared owner remains 160 bytes. Timer +0xE is signed 16-bit; actor slot,
state and phase at +0x10/+0x11/+0x12 are bytes; +0x14 is the child pointer;
two matrices remain at +0x18 and height at +0x98. The child receives signed
halfword X/Y/Z at +0xE/+0x10/+0x12. Matrix/renderer field offsets are unchanged.
Existing numbered function/symbol names remain the retail identities; recovered
local owner/child fields and the function comment explain their measured roles.

- State 0 checks the actor kind, its high bit, kinds 0x2A/0x2B/0x2C/0x1F,
  kind 0x42's global flag, actor-state byte +0x197 and the actor's water byte.
  An eligible actor enters state 1 with timer 120 and sound 0x1EB. An
  ineligible actor's child is removed and its pointer cleared.
- State 1 decrements the timer with 32-bit wrapping arithmetic. Expiration
  or kind zero selects state 2 and timer zero; the current update still advances
  phase and updates or creates the child. Phase advances by twice the delta,
  narrowed to a byte. Existing children receive truncated actor X/Z and
  `wave*15 + (((actorY+160)+ownerHeight)+kind5Offset)`, with offset 85 for kind 5.
- State 2 returns to state 0 when the actor kind is zero and removes any child.
- State 3 expires into state 2 without updating the child on that tick. While
  active, its child Y is `wave*15 + (actorY+160)`, without owner/kind height.
- Missing active children call `func_1515D5F8(0,0,0,2,255,255,255,255,0,0)`;
  allocation failure is retained as a null pointer. Other state bytes do nothing.

The original actor pointer is cached. Child pointers and actor coordinates are
reloaded after the cosine helper where retail reloads them, so provider mutations
remain visible. The kind height is cached before that helper. Position casts go
through signed 32-bit integers before the halfword stores. Wrapping countdown and
phase arithmetic avoid signed C overflow, including full-width delta boundaries.
The original +0x197 access precedes the kind-zero rejection; ordinary portable C
tests use valid actor-state storage rather than adding a new null-pointer policy.

## Qualification and normalization

The private actor-pointer home moves from raw SP+0x4C to retail SP+0x48.
The case-1 return is restored from a branch with the Z store in its delay slot
to retail's load-delay nop, Z store, branch and saved-RA reload. Two other pairs
normalize independent private-pointer/FPU setup and floating-multiply/actor-Y
load scheduling. Branch displacements and relocation offsets account for the
two inserted words. Every old guard row is retained byte-for-byte.

- **77 exhaustive symbolic paths**, with independent values for every ordered
  public read and arbitrary helper public-memory/volatile-register mutation.
  Public reads/writes, calls, predicates and ordered FP operations/operands agree.
  Saved GPRs/FPRs, SP and entry RA are preserved. Six instruction controls fail.
  Scope is ordinary valid storage and nontrapping FP; no asynchronous, MMIO or
  portable-C fault-prefix claim is made. The void callback's return value is ignored.
- **2,028 guest cases / 8,112 executions** across original, raw C and both padded
  streams cover all 256 state/kind/phase values, timer and full-32-bit delta
  boundaries, helper mutations, child allocation failure and two guest aliases.
  Five original dispatcher-window cases add 20 executions. One duplicate timer
  store per stream is unreachable after an unconditional branch; all other words
  are reached (279/280 retail, 277/278 raw).
- **6,084 typed SDK32 C executions** pass at O0/O2/O3 with UBSan, strict aliasing
  and no inline providers. All owner/actor/kind/child bytes, calls and globals
  agree; six deliberately incorrect C variants fail.
- **545 connected cases / 2,180 executions** run 171 original helper words,
  reaching 169. The two missing words are duplicate unreachable instructions.
  The original factory handles success/failure and empty/one/three-entry lists;
  removal covers head/middle/tail. All 256 cosine phases and the audio wrapper's
  widths/global flag are checked. Heap allocate/free, byte clearing and audio
  submission remain bounded services, not visible gameplay/audio acceptance.
- Raw and both complete padded owners retain all **eight neighbors**, including
  the N169 renderer, with unchanged pools and bindings. Historical semantic
  receipts are reused by unchanged body/binding fingerprints, not called fresh.
  Both complete padders equal an independent original-ASM substitution.
- Actual Make runs all three stock O2/g3/mips2/o32 stages. All 38 source-record
  timestamp fields are explicitly predicted; there are no comparison exclusions.
  Sixteen real GNU links across four placements validate all 280 output words
  and 15 relocation sites, including HI16/LO16 carries.
- Independent original-ASM and C full-image links agree. The complete production
  ELF equals the independent prediction: **841 changed bytes**, comprising 839
  target code bytes and two symbol-size bytes. Image size, all other definitions,
  addresses and 720 protected data owners (189,088 bytes) are unchanged.
- Both selected tools roots pass four fresh pre-install tests with nine equal
  reports, then four installed tests with six equal reports. The complete
  imported code/data closure is fingerprinted with no dependency extensions.
  Shared tools-check passes. The actual dirty sibling checkout remains preserved.

Source SHA-256: `5273cb1ea9f03bce473ac849ac40437c2e61931380253b5b1431f72679b7c931`.
Raw owner: `9f79bf89c2157bc249163bc10a44254f74c9abc6572a5026e48f7342b0c8b104`.
Padded owner: `ad57843c55e93f578c1f327ff122168ba3f3d914d361215a7b6103580d581650`.
Production/independently predicted ELF: `57c6d832f6209acf15fc91cca8e1af5756a547693e8c35ed37cced0724833acd`.
Tools commit: `850f3cb60859029d98e0092ec8a09440ab1d2572`.

Evidence: `conker/build/game-attached-effect-updater-1515589c-n170-private/`.
The frozen baseline has 5,609 inputs and 5,191 snapshots; 56 qualified artifacts
and 14 public task files are separately pinned. Old banks remain immutable.
Graphify refresh retains every prior ID through scoped AST reconciliation;
it is not full-corpus extraction. Root README changes are two aggregate rows.
No host edits, builds or launches; Release remains frozen. Claude calls 0.
Next audit the shortest remaining Game differences and qualify the next target.
