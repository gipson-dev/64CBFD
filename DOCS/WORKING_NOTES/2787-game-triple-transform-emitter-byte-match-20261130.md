# Triple-transform emitter byte match - 2026-11-30

`func_15166B50` in `conker/src/game/generated_193E50.c` replaces the
three-word zero-return placeholder with the complete semantic emitter.
The **134-word / 536-byte** routine has its original **256-byte frame**:
**119 words emit directly**, and **15 expected-word guards** apply one closed
initialization scheduling permutation. No instructions are inserted or omitted.
The guard moves one LO16 relocation together with its load. This is a guarded
byte match, and the raw compiler output is not claimed fully byte-identical.

Fresh production is **4,763/5,525 (86.21%) total**, **4,090/4,852 (84.30%)
Game**, Init 492/492 and Debugger 181/181. There is zero address drift,
762 still-different C functions and **one new exact C function**. **210 more**
reach 4,973/5,525 and at least 90%. The preceding checkpoint is
[Note 2786](2786-game-triple-transform-constructor-byte-match-20261130.md).

## Recovered behavior and interfaces

The complete routine is VA0x15166B50..0x15166D68, prepared code-image
offset 0x194000..0x194218. Its interface is `void(struct102 *)`, matching the
actual `struct115.unk0` dispatcher and `func_1516972C(struct102 *)` release
helper. It uses a local byte view of the measured 0xE0-byte kind 13 record;
the generic struct102 declaration is not a claim that this allocation is larger.
Canonical external names remain, with descriptive local and packet-field names.

The countdown byte at 0xD0 decrements with wrapping low-byte semantics.
On the transition 6->5, the routine initializes one 56-byte compact sprite
packet. Three 64-byte matrices at 0x10/0x50/0x90 are converted in order and
passed to the point helper with (-400,10,0). Each new RNG word supplies
`(word & 127) + 85` as the speed, and the three output floats truncate to
signed32 before narrowing to coordinate halfwords. Each packet goes to
`func_15167D84(packet,0,0,-1,selector,category)`; failed allocations do not
skip later emissions. Countdown 1->0 releases the record; 0 wraps to255.

Both width and height separately reload scale at 0xD8, multiply by 4000.0f,
truncate to 32 bits and narrow. Packet initialization happens once: provider
changes persist except where speed/coordinates are explicitly overwritten.
Nine packet bytes are deliberately uninitialized by retail: 0x1C..0x1E,
0x30..0x33 and0x36..0x37. The real provider copies all 56 bytes; do not zero
these gaps or invent native deterministic initial contents.

The fresh aligned prepared-image census finds zero direct JALs. A loaded-data
census finds one literal entry at 0x8008B74C, kind 13/offset 0 in the 52-byte
`D_8008B4A8` registration table. This census is not a 64MB full-ROM claim.
The complete 74-word original `func_151670C0` executes both 101-column rows,
nested-depth fixtures 0/2 and the authentic indirect JALR: 96 executions across
four streams. It preserves the pointer argument, void return, saved registers
and cached next link even when the provider changes the current node's link.
Other callbacks are zero in this bounded dispatcher fixture. Two input controls fail.

## Scheduling qualification and its limits

Raw words 22..36 and retail have precisely the same operations. Retail takes
raw block positions(3,14,1,0,2,4,5,6,7,8,9,10,11,12,13). Symbolic arbitrary
GPR/FPR end states and every ordered memory access/address/value agree; all
17 inversions are independent and no memory operations cross each other.
The global-load LO16 moves from offset 0x58 to0x64; HI16 remains in place.
Two dependency-corruption controls reject the permutation. Both padders reject
stale expected words, duplicate guards, wrong relocations and out-of-slot offsets.
The preexisting guard CSV prefix remains byte-for-byte intact.

Injected faults inside this raw initialization block expose different temporary
GPR1/25, FPR0 and instruction PCs. The receipt lists every observed difference;
it does not claim literal raw fault-state identity. Memory and access traces
remain equal, and full completed raw states agree under the mapped global/stack
contract. Original and both normalized streams have literal complete modeled
fault-state parity at all 335 tested access-cut quads. This is an exception-disabled
guest FP model, not hardware or portable-C exceptional execution acceptance.

## Qualification and production evidence

- 1,164 cases through four streams yield 4,656 guest executions. All 134 words
  execute. Coverage includes all 256 countdown/selector bytes, all eight
  three-emission allocation outcome masks, four FP rounding modes, non-finite
  conversions, poison seeds, stack phases, global/input aliases and provider
  mutations. Packet snapshots include all 56 seeded guest bytes. Six deliberate
  instruction errors fail the semantic contract.
- Actual SDK32 C passes 640 cases each at O0/O2/O3: 1,920 executions. Assertions
  check32-bit ABI, packet size and field offsets; no-inlining, strict aliasing
  and UBSan traps are enabled. Native tests compare the 47 initialized bytes,
  then all 56 after a provider has initialized the nine gaps. They verify ordered
  matrix/point/RNG/emission contracts and output/packet mutations. Native inputs
  are finite and disjoint; guest-only aliases/non-finite behavior remain separate.
  Seven source controls fail. Opaque providers are not full helper implementations.
- Both padders and the actual three-stage Make recipe match all134 words and
  original relocations. All four owner neighbors/pools are unchanged. Sixteen
  independent GNU links test four entry/helper placements and HI16/LO16 carries.
- Independent original-ASM and candidate complete links agree. An independent
  predictor reconstructs every ELF byte:412 instruction-byte changes plus two
  extent bytes,414 total. Extent changes 12->536; zero growth, symbol/string
  permutations or exclusions. All 189,088 protected data bytes across 720 owners
  retain addresses and values. Four image controls reject drift.
- Both selected tools roots pass four fresh preinstall tests each with nine
  equal report rows and zero comparison exclusions. Installed tests run the
  actual production object/ELF and live C;23 immutable snapshots explicitly
  retain unchanged qualification. Shared `make tools-check` passes. The real
  dirty sibling remains intact; an isolated dependency overlay supplies the
  second selected root.

Only `generated_193E50.c` recompiles in production, with the existing compiler
flags. Its linked ELF equals the independent prediction. All other objects,
data, layout, addresses and conversion rows remain unchanged. Root README
updates only Total/Game aggregate matching rows. Tools are committed before
the consumer source/guards/docs/pin. Graphify retains prior IDs and refreshes
the owner/helpers; this is a scoped refresh, not full-corpus extraction.

Evidence is in `conker/build/game-triple-transform-emitter-15166b50-n136-private`.
Replay suites are `tools.tests.test_game_triple_transform_emitter_15166b50_match`
and `tools.tests.test_game_triple_transform_emitter_15166b50_installed`.
Use the native pinned preflight for the committed non-code phase.

The historical host tree has the generated 15166B50 body in `recomp_scene/donor_mtx.c`
and several probe outputs. No active build was identified in this bounded inspection. Retail matching does not
establish host applicability. No host edits, Release build or launch occur.
Codex is the sole writer; zero Claude calls. Preserve the private 151895F4
renderer and other unfinished candidates. Next screen `func_15166D68`.
The wider 90% matching goal remains active.
