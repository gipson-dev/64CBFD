# Game actor-hit provider guarded match - 2026-12-04

`func_151BEEE0` is recovered from its typed zero-return placeholder in
`conker/src/game/generated_1E73B0.c`. The complete semantic C emits 122 words
with the original 200-byte frame. **111 words match directly**; eleven
expected-word guards normalize ten independent private stores and one
equivalent pointer-register choice. The complete padded routine matches
all **122 retail words and eight relocation bindings**, without insertions
or omissions. VA `151BEEE0..151BF0C8`, prepared ROM `1EC390..1EC578`.

The freshly recounted total is **4,854 / 5,525 (87.86%)**, Game
**4,181 / 4,852 (86.17%)**, Init 492/492, Debugger 181/181. There is zero
address drift and 671 different functions. **119 more** exact functions
are needed for the 4,973-function 90% threshold. The wider goal stays active.

## Interface and recovered behavior

The existing nine-argument ABI is retained: float value in F12, position
pointer in A1, signed resource word in A2, byte priority from A3, then byte
mode, byte flag, signed value word, byte slot and signed context word in
incoming homes. The result is an actor pointer. A census of 518,220 Game
instructions found two direct incoming calls, no external interior edge
and no aligned entry literal.

The function snapshots three resource bytes (`04 02 03`) before testing
mode. Invalid modes return NULL before dereferencing the position pointer.
Valid modes construct the effect descriptor, including the input value,
three position words, shape constant, scales, scene-dependent byte,
lifetime 300, type 38 and original flags. The factory receives the original
six argument lanes. A non-NULL result initializes matrix buffers at actor
offsets 0x90 and 0xD0, retaining the actor pointer across both calls, then
returns that pointer. A zero result from the first matrix helper must not
skip the second call or alter the final result.

The descriptor is **124 bytes**, matching the allocator's copy extent.
Its final four bytes and eight other retained bytes remain unwritten.
Declaring the full extent keeps the escaped allocation valid in C.
The native layout asserts every relevant offset. Guest qualification
preserves all twelve arbitrary retained bytes; portable native comparison
masks only those copied indeterminate descriptor bytes.

## Source, scheduling and owner audit

The created-pointer local precedes the three-byte kind snapshot and full
descriptor. That declaration shape recovers retail descriptor SP+68 and
kind table SP+192 without dummy padding, scalar spills or frame guards.
Assignment chaining and other local orders were screened and rejected.

The ten store guards are a bijection of the same ten SWC1 operations to
disjoint private descriptor fields. No read, call, branch, binding, memory
offset or constant changes. The remaining guard changes `V0+0x90` to
`S3+0x90`: the immediately preceding branch delay copies V0 to S3 on both
outcomes, and the intervening instruction writes only S0. No new behavior
is inserted. Raw interrupted store states are not equated to retail.

All **56 other raw and padded function payloads** remain fixed, as do pools
and other allocated sections. The raw owner FPR usage mask expands; both
complete padded objects, including masks and metadata, equal independent
retail substitution with no exclusions. Compiler diagnostics normalize
identically. The old **7,040,250-byte guard ledger prefix** is preserved
exactly and eleven target-only rows are appended. No shared header,
compiler profile, original assembly or conversion inventory changes.

## Qualification and limits

- Guest: **728 cases / 2,184 executions** across original, raw and normalized
  streams. All 122 leaf words and the complete original 15-word factory
  wrapper and 24-word matrix wrapper are reached. All byte values for mode,
  flag, priority and slot, poisoned upper argument bits, invalid-mode NULL
  position, allocation failure, both matrix outputs and saved roles pass.
  Callback mutations exercise live second-matrix input fields, incoming
  homes, retained descriptor bytes and volatile result clobbers.
- Native SDK32: **3,504 executions**, O0/O2/O3/LTO, direct and volatile
  nine-argument calls through a separate translation unit, strict aliasing
  and trapping UBSan. The qualified regions cover **512 public bytes**.
  Only the twelve copied indeterminate bytes are masked. Eight effective
  semantic controls and an incompatible result declaration are rejected.
- Callers: **336 cases / 1,008 executions** through both original incoming
  windows, all 14 and 32 window words reached, with the complete leaf and
  original wrappers connected. `func_151BE850` copies the result into S0,
  then V0 for return. `func_151BECB8` ignores it and retains its independent
  hit result. These are bounded incoming windows; complete 180/119-word
  parent executions are not claimed by this new suite. The accepted full
  hit-scan qualification in Note 2876 remains fingerprinted prior evidence.
- **299 literal access-cut pairs / 227 sparse pairs** compare retail with
  the normalized stream. Sixteen actual GNU links cover every relocation
  binding across carry seams. Both padders reject stale word and binding
  controls.

The allocator body and final matrix builder are typed opaque contracts in
these executions; their complete behavior is not newly reconstructed here.
Float values are bit carriers; signaling NaN behavior, FP exception timing,
hardware traps, interrupts and gameplay acceptance are outside this claim.

## Actual build, image and custody

Before and selected builds each run all five actual owner Make stages.
The frozen baseline link reproduces exactly. The candidate, independently
assembled retail substitution and full image prediction agree with no
exclusions. Exactly **420 bytes** change: 373 code bytes, two target-size
bytes and 45 symbol/string bytes in two explicit existing-name permutations.
All **5,948 other named functions** retain their bodies, addresses and
extents. All **189,088 protected bytes across 720 owners** stay fixed.
Production uses one pinned compile and audits all **712 objects** before
the fresh ELF recount. Conversion rows are unchanged.

Source SHA-256:
`9ce1da60d9f248dac41ebb919553df0adebbf1a4547e85d3071d55e5d59c21ca`.
Padded owner:
`c3d7fac9ea607e54b75be30005c66c2f0f57f31c19110de608a788f24d5aacbd`.
Production ELF:
`7e9ebc814946567301c1dd972e7c047d47b432aba111c9579a5083fc36221bb1`.

Fresh six-test suites run in the primary and isolated second tools
namespaces before installation, after installation and from committed
files. Shared project tool checks pass. Tools are committed before the
consumer. The real dirty sibling checkout and all frozen banks are
preserved; nothing is pushed. Graphify refresh is scoped AST reconciliation,
retaining all old IDs and 43 unchanged C-neighbor annotations. It is not a
full-corpus re-extraction. Actual commit-hook producer IDs are observed
terminal before graph publication. The root README changes only two
aggregate rows; function updates remain here and in the short indexes.

No host edit, build or launch is needed. The named `64CBFDOGL` directory
contains support/capture directories rather than a port source checkout;
retail matching does not establish host acceptance. Preserve frozen Release.

Private bank: `conker/build/game-actor-hit-provider-151beee0-n231-private/`.
Next read-only lead: `func_151BF0C8`, the remaining typed position-provider
placeholder in this owner. Preserve the parked candidates and their notes.
