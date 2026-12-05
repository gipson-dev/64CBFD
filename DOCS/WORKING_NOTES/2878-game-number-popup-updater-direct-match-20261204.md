# Game number-popup updater direct match - 2026-12-04

`func_151BF81C` is recovered as a complete `void(NumberPopupOwner151BF81C *)`
routine in `conker/src/game/generated_1E73B0.c`. It emits **all 196 original
words and 30 relocation bindings directly from C**, with the original
**40-byte frame**, no word guards, and no insertions or omissions.
VA `151BF81C..151BFB2C` maps to prepared ROM `1ECCCC..1ECFDC`.
The verified exact-C total advances to **4,853 / 5,525 (87.84%)**, and Game
to **4,180 / 4,852 (86.15%)**. Init 492/492 and Debugger 181/181 remain exact.
There is zero drift, 672 different functions, and **120 more** are needed
for the current 90% threshold of 4,973. The wider goal remains active.

## Interface and behavior

The actual `void (*)(struct260 *)` table at `D_8008A4E8` registers the
routine in slot **0x60 / 96**, at `8008A668` / ROM `22F128`. The full
original dispatcher `func_15149264` passes the owner pointer and ignores
the result. The original routine itself has no defined result assignment
on every path. A ROM census found no direct incoming or interior edge and
one aligned entry literal across 518,220 Game instructions.

Global disable bytes expire the resource immediately. Otherwise the updater
waits for the stage byte, channel-state check, channel-progress check and
barrier byte before setting the popup's started bit. It selects a lower
sine ramp, cached middle wobble, or upper sine ramp around the original
20.5700016 and 89.42999268 thresholds. It then updates the model and both
optional digit objects, reloads the viewport for their Y positions, subtracts
the live frame delta from the popup's countdown field, and marks expiry
through the signed lifetime and owner flag.

The existing `NumberPopupState151BF340` layout is reused. Local typed views
describe the 64-byte owner, 92-byte model prefix and 24-byte glyph prefix;
their field offsets and SDK32 sizes are asserted by native qualification.
Owner/state pointers are cached only as in the original. Model/glyph links,
countdown, flags, coefficients, delta and viewport remain live across the
opaque helper calls where the original reloads them.

## Source recovery and complete owner

The initial complete float expression emitted 190 words: IDO removed the
two explicit multiplications by 1.0f. The recovered coordinate normalization
uses **`/ 1.0f`**, which the actual retail O2/g3 compiler lowers to the
original two single-precision multiply-by-one sequences. This form produces
all 196 words without a patch. Double expressions, extra casts and a union
carrier were screened and rejected. A comments-only confirmation retained
complete word and binding identity.

All **56 other raw and padded owner payloads** remain identical. Pools,
allocated sections, register masks and normalized diagnostics are fixed.
Generic and generated padders each produce the identical complete object
as independent substitution of the original target. The entire **7,040,250
byte guard ledger** remains unchanged. No shared header, build profile,
original assembly or conversion inventory changes are needed.

## Qualification and evidence limits

- Guest: **3,834 cases /11,502 executions**, independently modeled public
  bytes, calls, floating operations and FP context. All 256 gate/viewport
  bytes, all four rounding modes, threshold neighbors, signed zero,
  subnormals, infinities and quiet NaNs are covered. Mutating callbacks
  exercise live owner links, flags, countdown, delta and coefficients.
  Guest-only aliases include a model coordinate overlapping the viewport
  and a glyph overlapping owner fields; shared glyph pointers are also
  checked in portable native C.
- Original connected gates: 14-word channel-state check and 43-word progress
  helper. Fresh progress coverage is the zero-duration and busy domains;
  the unchanged division domain keeps its pinned prior qualification.
- Native SDK32: **29,968 executions** over O0/O2/O3/LTO, direct and volatile
  callbacks in separate translation units, strict aliasing and trapping
  UBSan. All **758 public bytes** in the qualified regions are compared,
  with no padding masks. NaN values are compared by classification; NaN
  payloads, FP status flags, signaling NaNs and hardware traps are outside
  the native claim. Eight semantic controls and a wrong return declaration
  are rejected.
- Caller: **480 cases /1,440 executions** of the complete original 45-word,
  24-byte-frame resource dispatcher, all 45 words reached. Tests cover
  signed16 lifetime wrap, callback bypass, slot96 invocation, expiration,
  destructor rearm and the fresh lifetime reload before release. Destructor
  and release providers remain opaque; allocator/gameplay acceptance is
  not claimed. The unchanged popup constructor keeps its Note 2877 receipt.
- Direct original/raw fault parity: **120 access-cut pairs /71 sparse
  boundary pairs**. Sixteen actual GNU links qualify every binding across
  carry seams. Instruction/fault correspondence does not claim portable
  C faults or hardware interrupt timing.

The direct routine contains five unreachable compiler-generated delay
clones, at `151BF864`, `151BF98C`, `151BF9E4`, `151BFA64`, and `151BFAD0`.
An independent control-flow walk identifies the 191 reachable words, all
executed by the guest corpus. Complete 196-word identity includes those
unreachable words as well.

## Actual Make, production and custody

Before/selected builds run all five actual owner Make stages. The frozen
baseline link reproduces exactly; the independently assembled original
target link, candidate link and complete predicted ELF agree with no
exclusions. Exactly **702 bytes** change: 606 code bytes, two target-size
bytes, and 94 symbol/string-table bytes in four explicit permutations.
The permutations preserve every named symbol's attributes and definition,
including the two function records that change only table position.
All **5,948 other named functions** retain their body/address/extent.
All **189,088 protected bytes across 720 owners** remain fixed. Production
uses one pinned compile and audits all **712 objects**, guard history,
conversion rows and full frozen inputs before recounting.

Source SHA-256:
`fca0e165650a4a06847c60073fc012e30d4d6a6b9fdb2e920c594a83480fdb4e`.
Padded owner:
`6c4677eb7df3a0547caf9345ad114b54d738f4d18fb01252cf05724b378a6bde`.
Production ELF:
`8938d8d1f950f00a9325081961e2c59758526486e8ed54b3374c1f3264f4ec68`.

The focused six-test suite is freshly replayed before installation, after
installation and from committed files in the primary and isolated second
tools namespaces. Shared project tool checks pass. The tools are committed
first, followed by the consumer source, documentation and tools pin.
The evidence bank preserves frozen inputs, real dirty sibling work and all
parked candidates. Graphify retains all prior IDs and 42 unchanged C-neighbor
annotations through scoped AST reconciliation, with actual commit-hook
processes observed to terminal. This is not a full-corpus re-extraction.
Root README changes only its two aggregate status rows; this note and five
short indexes carry the function update. No remote push or host change,
build or launch is part of the checkpoint.

Private evidence: `conker/build/game-number-popup-update-151bf81c-n230-private/`.
Replay entry: `tools/tests/test_game_number_popup_update_151bf81c.py`, using
the pinned local bank and prepared private inputs. Continue with the typed
provider placeholder `func_151BEEE0`; it receives no credit until its complete
source/ABI/owner/execution/image/production gates pass. Preserve parked
`func_15008BF0`, `func_150C9BDC`, `func_1501FC8C` and handwritten
`func_15018500`, and keep host Release frozen.
