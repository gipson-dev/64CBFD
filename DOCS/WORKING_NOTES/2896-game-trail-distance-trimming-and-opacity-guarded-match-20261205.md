# Trail distance trimming and opacity - guarded byte match

`func_151B7998` now matches its complete **168-word / 672-byte** retail slot.
Its zero-return placeholder is replaced by semantic C that clips the trail's
accumulated distance, prunes older ring records and writes the remaining
opacity values. The installed linked-ELF recount is **4,869 / 5,525 (88.13%)**,
Game **4,196 / 4,852 (86.48%)**, Init 492/492 and Debugger 181/181. There is
zero address drift and 656 functions still differ. Another **104 accepted
matches** reach 4,973, the established 90% threshold. This change adds one.

## Source, owner and incoming ABI

The owner is `conker/src/game/generated_1E37D0.c`; the unchanged original
is in `conker/asm/1E37D0.s`, VA `0x151B7998..0x151B7C38`, ROM
`0x1E4E48..0x1E50E8`. Its interface is signed integer return and one
`TrailOwner151B77F4 *` argument. The complete owner has 17 C definitions.
All 16 other raw and padded function payloads and bindings remain fixed.

The shared owner is 156 bytes; this function touches its prefix through
byte 151. Capacity at 0x25 is unsigned, while count/tail/head at 0x2C/2D/2E
are signed bytes. The cached record pointer is at 0x94. Each 20-byte record
has three position floats, distance at 0xC, an unsigned opacity byte at
0x10, and three retained bytes. The real producer `func_151B7328` requests
20 such records, action two, flags 20, first selector zero and second
selector 14. The latter invokes `func_151B77F4` before the third callback.

The actual third callback is **D_8008A284[2]** in the original 100-word
`func_15147740`. Its **JALR is `0x15147898`**, return PC is
**`0x151478A0`**, and the result check is **`0x151478A4`**. The connected
test derives these locations from the original instructions. It caught the
incorrect call/consumer addresses in [Note 2895](2895-game-trail-history-private-recovery-and-frame-observation-20261205.md);
the published note and current graph annotations are corrected explicitly.

The scan starts at head minus one and walks backwards, accumulating distance
until it reaches the tail. A crossing segment is clipped against
**D_800AA484**, retail float 1198, and its older endpoint is moved along the
segment. Tail/count updates discard older points. A zero-safe reciprocal
then scales remaining distances to opacity with IDO's unsigned conversion
and the original low-byte store. Both ordinary HI16/LO16 bindings to the
limit remain relocatable.

## Compiler correspondence and guard scope

The selected complete semantic C emits **166 words/frame 80** with six
saved FPR pairs F20/F22/F24/F26/F28/F30. Retail is **168 words/frame 72**.
The earlier compiler observations and 24 source screens remain sealed in
Note 2895's private checkpoint; they do not justify a spill explanation.

The accepted correspondence uses **79 expected-word/binding guards**, with
three insertions at logical output positions 91, 95 and 114 and one omitted
raw branch at index 155. It closes explicit FPR roles, an integer register
cycle, address operand order, the eight-byte frame mapping, conditional
private-store joins and the final BEQ-plus-backedge to BNEL transformation.
Every other raw word has one provenance. Both genuine cross-phase private
values at SP+0x3C/0x40 and all six saved FP pairs are retained. This is a
guarded match; raw C is not independently byte-exact.

An independent structural interpreter proves **120 terminal segments** over
prefix/scan/prune/after-prune/fade modes and two stack phases. Scan, prune and
fade backedges use induction. Public stores are ordered; reads move only
across stores proved disjoint. FP terms retain operand order, rounding and
control, with sticky flags combined by OR and final cause/condition ordered.
Unpassed private cells have a bijection. Eight semantic corruption controls
fail effectively. The proof reads original and raw streams independently
of the normalization recipe.

Both complete generic and generated padders equal an independently assembled
original-ASM substitution. Raw nonmetadata data pools and all neighbors stay
fixed. Register metadata is audited explicitly: raw CPR1 mask
`0xFFFF7FFD` becomes `0xFFFFFFFF`, adding bits 1 and 15; all other fields
stay fixed. All **7,149,534 old guard-prefix bytes** are preserved. Stale
word/binding controls and corruption of each inserted word fail in both
padder routes. Sixteen GNU links move the function and limit symbol across
four HI16/LO16 carry seams; no fixed numeric alias is used.

## Concrete guest, native and caller evidence

- **708 guest cases / 2,124 executions** compare original, raw and normalized
  streams over four rounding modes, including capacity 20 and maximum signed
  capacity 127, signed-field boundaries, empty/null-record paths, zero,
  infinities and NaNs. Full owner and 128-record arenas are compared. The
  corpus executes 1,448 scan, 2,742 prune and 1,617 fade iterations. It reaches
  all 167 reachable original and 165 reachable raw words; the duplicate
  unreachable word 100 is qualified by bytes. Public state, ABI and guest
  FCSR agree. Normalized literal register/memory/status/access traces agree.
- **8,192 SDK32 native executions** cover separate target/provider/caller
  translation units, direct and volatile call routes and O0/O2/O3/LTO with
  strict aliasing, trapping UBSan and LTO type checks. Actual SDK headers
  assert 32-bit pointers/long, owner 156 and record 20. Complete guarded
  owner/record arenas, pointer identity, canaries and returns agree across
  four rounding modes in the finite, terminating, defined unsigned-cast
  domain. Eight semantic controls fail. Host cast exception flags are not
  part of the cross-platform C contract; guest IDO FCSR restoration is
  qualified separately.
- **864 connected-caller cases / 2,592 executions** run the complete original
  100-word parent and 130 connected children per stream. Qualified paths
  reach 76 parent words, all 105 words of the second updater, 20/21 words of
  its position provider and all 12 sqrt words. The real second-selector-14,
  capacity-20 route is included. An independent parent/second/third reference
  agrees on public memory and FCSR. A forced-zero third return expires the
  owner through a typed opaque cleanup service. This is not whole-parent
  path coverage, and the unchanged parent/helpers receive no extra credit.
- **144 first-site cut pairs, 144 sparse pairs and 30 invalid guest
  pointer/stack pairs** compare original and normalized literal prefixes
  over 46 distinct instruction sites. Twenty-five invalid pairs reach a
  fault; paired FPR accesses enforce eight-byte alignment. Memory, registers,
  PC, status and access prefixes agree. This is bounded fault-order evidence,
  not all dynamic cuts or portable raw-C invalid-pointer semantics.

The masked SSE model passes 48 known-bit checks. These tests and proofs do
not claim R4300 hardware traps, asynchronous stack observers, timing or
gameplay acceptance. No host-port change, build or launch is included.

## Actual Make, complete image and production adoption

The private before/selected complete-owner Make routes each execute the
actual three-stage owner recipe. The baseline link reproduces the frozen
ELF; the selected link equals the independent original-ASM reference link.
The zero-exclusion predictor reconstructs every ELF byte: **495 changed
bytes**, comprising 493 target-code bytes and two extent-metadata bytes.
The only symbol extent change is the target's 12 to 672 bytes. There is no
ELF growth or symbol/string permutation. All **5,948 other named functions**
and **189,088 protected data bytes across 720 owners** remain fixed. Seven
image corruption controls fail effectively.

Before installation, 7,492 live inputs, 7,420 frozen copies and 264 sealed
predecessor artifacts were verified. Full five-group suites pass in both
embedded tools and an independent sibling namespace before and after
installation. The real dirty sibling is fingerprinted and untouched. Shared
`make tools-check` passes. Committed task bytes are checked against the
tested seals; unchanged installed-suite receipts are reused explicitly.

Production invokes one owner compiler through the existing O2/g3/mips2/o32
three-stage recipe. The installed ELF equals the independently predicted
image. All 712 production objects are audited. Only the source, appended
guards, owner object and ELF differ among frozen inputs; conversion rows
stay fixed. The existing warning 712 in neighboring K&R `func_151B8370`
appears before and after this change; a warning-free build is not claimed.

Installed ELF SHA-256:
`3893bcbfa9894372f3a6add165143f3b70b029489bb240cfb94082fc53eccbfa`.
Selected source SHA-256:
`344cbfd8cab5d277cfdd3c2f9d99b37b488a8bcfb861784723e54228ac1642c4`.
Padded owner SHA-256:
`70ba65cc06d894a56906d74be43596d2d4608514bf56a44a0965d21c9d4b473b`.

## Custody and continuation

The ignored evidence is
`conker/build/game-trail-history-update-151b7998-n248-private/`.
The n247 recovery checkpoint, independent prior banks, parked resource-cache
work and real dirty tools sibling remain preserved. Graph maintenance uses
scoped AST extraction for the changed owner and task Python files, retaining
all old IDs and unchanged neighbor annotations. It is not full-corpus
re-extraction. Tools are committed before the consumer adopts their pin;
no remote push is included. Root README changes only two aggregate rows.

Next ordinary lead: **`func_150E03F8`**, `generated_10CD70`, **128 words /
frame 144**, VA `0x150E03F8..0x150E05F8`, ROM `0x10D8A8..0x10DAA8`.
The original is banked read-only; production remains its zero-return stub.
It makes four calls each to the integer and float RNG providers, one vector
provider call and one particle submission. Recover its incoming float/owner
ABI, RNG ordering and full outgoing packet before matching. It receives
zero credit and no candidate is compiled in this checkpoint. The decoder
and pulsed-overlay investigations stay parked. The wider 90% goal is active.
