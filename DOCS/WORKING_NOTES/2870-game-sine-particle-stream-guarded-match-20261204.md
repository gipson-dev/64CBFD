# Game sine particle stream: guarded C match

`func_151C4820` replaces its zero-return placeholder with the typed
`void func_151C4820(struct260 *record)` emission callback. Its complete semantic
C body emits **163 words and a 296-byte frame** under the existing
`-O2 -g3 -mips2 -o32` profile. Seven expected-word guards and **one inserted
retail NOP** reproduce all **164 retail body/slot words and 11 bindings**.
Raw C is not byte-exact. There are no omissions, filler locals, compiler
changes, shared-header edits or owner-profile overrides.

Owner `generated_1EF500`, source `conker/src/game/generated_1EF500.c`, original
assembly `conker/asm/1EF500.s`. VA `0x151C4820..0x151C4AB0`, ROM
`0x1F1CD0..0x1F1F60`. All 18 neighbors, including the preceding direct C match
`func_151C4644` and 14 retained `GLOBAL_ASM` routines, stay fixed.

## Behavior and interfaces

The payload starts at record + `0x28`. Its floating emission counter
accumulates the configured rate times `D_800BE9A4`. Above one, the callback
captures two phases, angular-rate steps and interpolated age. Each emission
evaluates two sine arguments, builds a radius-five point, consumes two float
RNG results and an integer RNG result, then submits a 27-word particle-factory
call. Its lifetime-like byte is `random % 56 + 200`. The counter decrements once
per emission; the captured phases and age advance independently. Final phases
pass through `func_15144B68`; the remaining age is retained. Constructor
mutations can change fields reloaded for later emissions and the next counter
test; they do not replace the captured phase-step state.

The original `func_15149264` dispatcher uses `D_8008A4E8[43]` at VA
`0x8008A594`, ROM `0x22F054`, selector byte `0x11`. Its canonical callback type
is `void(struct260*)`; it ignores the return. The shared header is 36 bytes,
with four reserved bytes before the payload at offset 40. The point is the
canonical 12-byte `vertex` type. All 27 incoming parameter load widths and stack
lanes in the complete 294-word original `func_151C229C` are verified against
retail. Its pointer return is ignored. This is an ABI projection, not a claim
that its full C body has been recovered. Both handwritten RNG routines remain
unchanged and earn no additional C credit.

## Guard proof and object evidence

The six-word raw latch at `+0x220..+0x238` and seven-word retail latch at
`+0x220..+0x23C` perform the same independent phase/age updates, counter load,
comparison and branch to `+0xD0`. Retail places the two floating updates before
the counter load/compare and retains an extra comparison-latency NOP. Six
guarded replacements close this latch schedule; a seventh adjusts the opening
branch for the restored extent. The inserted word is the original NOP. All
other words and relocated bindings are preserved. Symbolic evaluation checks
all 32 final FPR tokens, condition, ordered reads and loop target; seven broken
controls reject. It assumes a valid counter load and does not claim private
register identity before a faulting raw load or FCSR exception timing.

Both complete padders equal an independent substitution of original assembly,
including all allocated metadata and pools. Raw metadata changes are fully
accounted: GPR mask `A303FFFE -> A31FFFFE` adds the original routine's S2/S3/S4
usage; CP1 `FFFF5FD5 -> FFFFFFFD` adds only unused caller-saved F3/F5/F13/F15
allocation bits, absent from the emitted target instructions. All other raw
allocation fields stay fixed. Nothing is excluded from padded-object equality.

The unchanged CRLF header diagnostics reproduce exactly for both owners:
320,799 bytes, warning 594 once, 596 once and 513 2,679 times. No header
normalization or warning suppression is introduced.

The guard ledger retains its original byte prefix, including 650 existing CRLF
rows; the seven new rows use LF. Git's LF canonical blob is independently
compared with the worktree bytes and recorded separately. This formatting
conversion does not alter guard values or the qualified production inputs.

## Runtime, mutation and link qualification

- Guest: **1,008 cases / 4,032 executions**, including 48 actual stack-alias
  cases. Normal-return full RAM, registers, calls, point/origin snapshots and
  access traces agree across original, raw C and both padders. All 960 disjoint
  cases also agree with an independent binary32 state/call reference.
- **268 public fault-prefix quadruples** qualify original/raw/both-padder
  effects. The same 268 prefixes compare complete CPU state across original
  and both normalized bodies. Raw private FPR state at fault is not claimed.
  163 original instructions are reached; the sole unreachable word is GNU
  `break 7`, guarded by the constant nonzero divisor 56.
- The authentic dispatcher executes **96 cases / 384 runs**, reaching 25 of
  its 45 words. Its entire branch space is not claimed. Service hooks clobber
  caller-saved GPR/FPR/HILO and argument homes. All 27 factory words, point data,
  origin data, constructor mutations and final-wrap mutations are checked.
- Native32: **960 executions per O0/O2/O3/two-TU-LTO profile**, **3,840 total**,
  typed direct/volatile callback calls, fully backed 108-byte records, point
  buffers, canaries and trapping UBSan. Eight compiled broken variants reject.
  Math services use explicit contract stubs, not complete native helper
  implementations. Native stack aliases, hardware FCSR and cycle timing are
  outside this acceptance claim. Ten SDK layout pins and eight IDO/native ABI
  rejects pass. RNG seed-only write footprints are checked against retail.
- All **515 frozen witness objects** are verified: 312 visible word mutations,
  14 guarded-word rejects, 22 wrong-binding witnesses and 14 injected-binding
  rejects. Every replay freshly exercises 32 representative padder controls,
  all preimage/injected-binding controls, and 16 replacement/NOP corruptions.
  Full witnesses are explicitly reused after initial construction.
- **21 rebases / 42 GNU links** cover all 11 bindings. Six strict-image and four
  raw-metadata corruption controls reject. The real before/selected Make
  recipes reproduce all 19 owner bodies, bindings, pools and padded objects in
  ten stages / two private compiler calls. Production compiles only this owner
  once, and all 712 production objects are audited.

The independent literal image prediction replaces only the original 656-byte
slot and the function's symbol size (`12 -> 656`). It equals the actual linked
production image: **502 changed bytes = 500 code + two extent bytes**, with no
symbol/name permutations and **zero exclusions**. All 5,948 other named
functions and 189,088 protected Game-data bytes / 720 owners remain fixed.
Protected `.game_data` begins at `0x80082B20`.

## Accepted checkpoint and continuation

The measured production recount is **4,845 / 5,525 (87.69%)** total and
**4,172 / 4,852 (85.99%)** Game, zero address drift and 680 different. Init
remains 492/492 and Debugger 181/181. The 90% threshold remains 4,973;
**128 more** are required. The goal stays active.

Public tools use `game_sine_particle_stream_151c4820`. Their native preflight
pins 7,188 baseline inputs, 7,116 frozen copies, 532 qualified fixtures and
2,111 private artifacts. Independent primary and overlay namespaces replay
before installation, after production installation and after local tools-first
and consumer-second commits. Standalone tools checks, retained-ID scoped AST
reconciliation, verified committed bank/graph archives and six phase-drift
controls close the checkpoint. Actual commits and receipts are retained in
`conker/build/game-sine-particle-stream-151c4820-n222-private/`.

Before committing, a second manifest revision removed one trailing blank line
from the new owner helper. Its AST and Python bytecode are identical. All
qualified source, guard, object and ELF bytes were preserved; the previous
replay receipts were archived. Fresh pre-install and installed replays use the
new fingerprint. Temporary restoration of the four scoped production paths
uses verified frozen/saved bytes and introduces no additional production
compile. The formatting audit and saved-state hashes remain pinned.

Continue the ordinary remaining Game inventory after closure. Preserve the
parked N220 lead, existing private banks, real dirty tools sibling and frozen
host Release. No remote push or host edit/build/launch accompanies this match.

Selected source SHA-256:
`b60e2feda7df64616d4bd3836388e9f1e6e0600836be891b38a7f449e7debfb7`.
Raw owner SHA-256:
`384320140bd3f459606fdc036029bda5c9e6c8c353d21a9b7f728dd05dfd10b6`.
Padded owner SHA-256:
`cb5e7f0b4242a817744df35e9bc14f830c1e6d1cc0b69bde6ff25bc8e851d30a`.
Production ELF SHA-256:
`f7cb1902b9127f3b91b6294620f1d6b4e39f7b91e7a96239eb022befe0753511`.

Baseline consumer: `bc7d561fd280101f728a9df50cbd83ff3bdffbac`.
Baseline tools: `13537b5da09da833ebfe4cd1d0157235bd287c55`.
Selected source SHA-256: `b60e2feda7df64616d4bd3836388e9f1e6e0600836be891b38a7f449e7debfb7`.
