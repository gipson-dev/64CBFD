# Sampled particle and composite burst callback: guarded byte match

Verified locally on 2026-12-06. Target `func_15109848`, owner
`conker/src/game/generated_1368C0.c`, original `conker/asm/1368C0.s`.
VA **0x15109848..0x15109C20**, ROM **0x136CF8..0x1370D0**:
**246 words / 984 bytes, frame 272**, with no alignment tail.

Accepted production is **4,879 / 5,525 (88.31%)** total and
**4,206 / 4,852 (86.69%)** Game; Init 492/492 and Debugger 181/181.
There is zero address drift, 646 different functions and **94 more to 90%**.
The wider goal stays active. Root README receives aggregate row updates only.

## Recovered behavior and compatible C storage

The complete void callback replaces its zero-return placeholder. The original
211-word producer `func_151094FC` supplies effect and five vector pointers
through `D_80088C64[0]`, at JALR 0x15109788 / return 0x15109790. The child
uses only effect, sampled position and direction. Its other three pointer
arguments are saved but never dereferenced; no new checks are introduced.

The child derives a speed from the first float RNG and live coefficients
851, 525 and .001. It builds a 112-byte particle descriptor with a 10..25
lifetime, randomized equal extents, copied sampled position, zero velocity,
scaled direction, two independent random flag bits, fixed color/selector
fields and current effect slot/context bytes. `func_15130374` receives five
argument words. The child then reloads the sampled position and four live
coefficients, constructs the 116-byte `CompositeEffectInput` and invokes
`func_15152B38` with three words and newly loaded effect bytes.

The first provider may retain and mutate its descriptor through the final
provider call. Particle bytes 0x5C..0x5F and 0x66..0x6F remain unwritten;
composite bytes 0x59..0x5B and 0x6B remain unwritten. Composite tail bytes
0x72 and 0x73 are initialized to -1 through legal signed-char accesses,
retaining the identical consumer declaration. Native observers mask only
indeterminate representation bytes; the target adds no initialization.

The producer and child now share actual `OwnerEffectVector1368C0` union
objects, with array, SDK `struct17` and `CompositeEffectPosition` members.
Transforms use the array members and the typed callback passes the actual
union objects. This preserves C function-pointer compatibility and object
lifetime. Both SDK32 layouts and the producer's new storage are requalified.
All nine raw/padded neighboring bodies and bindings remain fixed, including
the producer's 211-word body and its six existing guards. Its machine code
receives no additional matching credit.

The first aligned ROM pointer to this child is its sole literal at 0x22D724,
table VA 0x80088C64. This table follows the NULL post-callback entry by four
bytes; its second emitter is `func_15109C20`. The original caller, dispatcher,
two RNG routines, 18-word particle wrapper and 270-word composite provider
are independently checked byte-exact against the licensed ROM. The seven
coefficient words at ROM 0x2470F4..0x247110 are also checked on replay.

## Closed normalization proof

The normal O2/g3/mips2/O32 owner route emits **152 of 246 words directly**.
The remaining **94 guarded words** normalize register allocation and
independent initialization schedules in blocks 108..130 and 131..241,
including call delay words 130 and 241. Every raw instruction has unique
provenance. No instruction, immediate, opcode, branch or call is invented or
omitted. All 21 relocation bindings and their positions remain unchanged;
none of the changed words owns a relocation. All FP arithmetic is literally
identical, so no floating-point commutativity axiom is needed here.

Symbolic execution checks the actual instructions over arbitrary frame/input
bytes and arbitrary ordered public loads. The first block has two public
reads and the second nine. Each comparison covers all 296 frame/incoming
bytes, all FPR bits, unchanged FP status, saved GPRs and helper arguments.
The second block preserves every byte of the retained first descriptor.
Only caller-scratch GPRs outside the helper ABI may differ before calls.
Integer OR canonicalization is bit exact. Four effective controls reject a
wrong byte destination, reversed independent global-read pairs, wrong final
slot argument and clobbering the retained particle.

The proof domain has disjoint private frame, live caller union vectors,
effect object and global resources. Providers may mutate public resources
and retain the first descriptor during its live extent. Raw intermediate
fault order and scratch identity outside the ABI are not claimed. Published
normalized instructions are literally retail; fault-prefix checks concern
that code, rather than portable C fault behavior or hardware exceptions.

## Qualification

- Both complete owner padders equal an independently assembled original
  substitution. All nine raw/padded neighbors and all padded allocatable
  pools/register metadata stay fixed. Raw FPR metadata changes from
  0x003F5FFD to 0x003F7FFD: the new odd companion bit 13 is conservative
  metadata beside used FPR12, not a claimed instruction use. Decoded target
  masks are GPR 0xA300FFFE and FPR 0x00051555. Three metadata and four stale
  word/binding controls are effective.
- 512 cases / 1,536 original, raw and actual-padded guest executions reach
  every one of the 246 words. Return memory, GPR/FPR/HI/LO state, FP status,
  calls and observations agree; ordered public accesses agree. Coverage
  includes four rounding modes, two stack phases, position/direction aliasing
  and live helper changes to vectors, coefficients, effect bytes and FP mode.
- The child passes 4,096 real SDK32 native executions through direct and
  volatile typed calls at O0/O2/O3/LTO. Each complete 4,845,568-byte transcript
  agrees, including all 268 seeded public bytes, defined descriptor fields,
  retained first-buffer contents, arguments and FP flags. Six source controls
  reject wrong speed, cached position, swapped flags, cached effect context,
  wrong vector and wrong tail byte. Strict aliasing, UBSan traps and LTO type
  checks remain enabled. Opaque-provider barriers are outside the target.
- The producer's actual new union storage separately passes its established
  4,096 native executions at the same profiles/routes, with matching complete
  16,126,448-byte transcripts and six effective controls. Its native callbacks
  are bounded providers; the child is executed by its separate native fixture.
  The complete caller/child connection is exercised by retail MIPS below.
- The complete 211-word original producer runs 128 scenarios / 384 executions
  with original, raw and padded children: 113 actual child dispatches and 84
  scenarios without a child. All six weighted parent segments, all 210 live
  caller words and all 246 child words execute; caller word25 is a retained
  dead duplicate. Tests cover loop reentry, live vectors/coefficient/effect
  changes, retained buffers, FP environment and preservation of the caller's
  live saved GPRs/FPRs. Two connected ABI/descriptor controls are effective.
- 130 access-cut pairs, 66 sparse-byte pairs (30 faults) and 15 invalid
  pointer/stack/unused-argument pairs (12 faults) preserve complete published
  boundary state and access/call prefixes. All three unused arguments remain
  undereferenced. A shifted-byte-store control is effective.
- 32 actual GNU links move seven independent globals and four helpers through
  HI/LO carry and JAL placements. All 21 raw/normalized bindings are checked
  against the independent relocation predictor. No numeric-address guards.

These are bounded semantic and binary checks. They do not execute all retail
provider implementations or establish host gameplay/hardware acceptance.

## Whole image and adoption

Actual Make reproduces the complete selected owner through one IDO compile,
generated padder and assembler. The frozen baseline link reproduces the old
ELF; the candidate link equals the independent original-assembly substitution.
The zero-exclusion predictor accounts for **881 changed bytes: 780 target
code bytes and 101 metadata bytes**. Only the target extent changes, 12 to
984 bytes, with seven symbol/string permutation positions and no image growth.
All 5,948 other named functions and all 189,088 protected data bytes across
720 owners remain fixed. Production audits all 712 objects and observes one
IDO invocation. Conversion rows and all old guard-prefix bytes stay fixed.

The final ELF SHA-256 is
`d6a40a50d4a95b7e137181c92065a0630256e40dbee75b03e837334dba718cee`.
The 17-file packet is
`tools.experiments.game_sampled_burst_emitter_15109848_match`, with six
qualification groups in
`tools.tests.test_game_sampled_burst_emitter_15109848`. Fresh pre-install and
installed suites pass in both embedded and independent sibling-overlay
namespaces. `make tools-check` passes. The dirty real sibling is read-only;
conflicting dependencies use frozen bytes in the overlay. Replays require the
preserved local baseline and licensed ROM and write to a new owned child.

Detailed receipts are in ignored
`conker/build/game-next-function-15109848-n258-private/`. Earlier banks and
failed source/fixture experiments are retained. The initial native generator
needed iterable packing and its isolated byte-copy runtime needed the SDK's
unsigned-long count type; neither failure changed production code. Claude
calls for this function: zero. No host build, launch, Release change or remote
push is included. Source, guards, tools and concise indexes are committed
coherently, tools before consumer.

Next read-only lead: `func_15109C20`, 173 words/frame 168, the second emitter
callback in the same owner. Its six-word supplied interface is known from the producer; the full
body, helper contracts and all matching gates remain open. It has no new
matching credit here.
