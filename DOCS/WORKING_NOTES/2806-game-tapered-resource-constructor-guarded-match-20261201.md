# Note 2806: Tapered resource constructor guarded match

Accepted 2026-12-01. `func_15156190` in
`conker/src/game/generated_183640.c` matches its complete **126-word slot**
and original **72-byte frame**. Semantic C emits **76 words directly**;
**50 expected-word guards** normalize proved temporary-register roles,
unescaped local/spill storage and independent scheduling. No words are
inserted or omitted; both R_MIPS_26 helper bindings remain unchanged.

Production: **4,781/5,525 (86.53%) total**, Game **4,108/4,852 (84.67%)**,
Init 492/492 and Debugger 181/181. Zero drift, 744 different and **192 more**
to the 90% threshold of 4,973/5,525. Converted rows remain unchanged.

## Recovered packet and allocation interface

Original VA15156190..15156388, prepared183640..183838, SHA-256
`0c47a511ee786f2105b1ad8215a3e4568214ad7b5f651c4b153b20991926757d`.
The full original call census has four direct sites and no aligned pointer
literals:150B2720 in150B2570,150B3DA0 in150B3C0C,15153C38 in151539B4,
and151563A0 in15156388. All four execute in connected caller/window checks.

The interface is `void *func_15156190(void *packet, u8 kind, s32 extraBytes,
u8 slot, s32 context)`. It selects type44 for kind0/default and83 for kind1,
then calls15167A68(type,context,wrapped(extraBytes+0x98),1,slot,1). An explicit
unsigned addition preserves the original 32-bit wrap. Failure returns NULL;
success returns the allocation after bzero, independent of that helper's V0.
The wrapper accepts a packet pointer and supplies slot255/context0. Its12
original words and binding are unchanged. generated_17CAF0's previously void
return declaration is corrected to void pointer. Its actual five-stage
asm-processor route preserves all41 functions, relocations, pools and every
padded object byte, so the dependent owner is audited rather than excluded.

The60-byte packet supplies position/direction, two speeds, endpoint colors,
flags/lifetime/material, width/alpha and fade parameters. The0x98-byte resource
has start/end positions and velocities, three template vertices at+58 and four
cached pointers at+88. Initialization deliberately touches only the original
vertex flag/UV/color fields. Other template and owner bytes remain intact.
Position is copied through a12-byte local with integer payload copies into
end and start. Six single-precision multiplications re-read direction/speeds
in the retail order. Packed fields retain their signed/unsigned widths.
Exactly16 cache bytes are zeroed through bzero; no blanket object clear is used.

## Qualification and acceptance

- All6 symbolic paths agree on branch predicates, ordered public reads/writes,
  helper calls/arguments, FP operations/operands, return and saved GPR/FPR state.
  Every public read is an independent symbolic value, so no public disjointness
  assumption is needed. Helpers may mutate public storage and caller-saved
  state; no private local escapes. Ordinary valid objects, helper o32 ABI and
  nontrapping FP are the scope; asynchronous/MMIO/fault-prefix behavior is
  unqualified. Six effective controls include a callee-saved F20 corruption.
- **704 guest executions** cover352 cases: all256 kind/slot bytes, high incoming
  argument bits, wrapped sizes, failure, provider mutations, packet/output
  aliases, retained public bytes and access order. Four instruction controls
  fail. **48 connected executions** run the full original28-word allocator
  and40-word bzero, with underlying allocation/descriptor leaves bounded.
  **30 caller/window executions** cover all four original direct sites.
- **912 executions of the actual C** under SDK32 GCC O0/O2/O3 use UBSan,
  strict aliasing and no inlining. Every initialized and retained object/input
  byte, helper argument and return is checked. Each expected row is independently
  rechecked with original ISA. Five C controls fail. Native arithmetic is finite
  nearest rounding; arbitrary FP operation streams are covered separately by
  the symbolic proof. Guest aliases are separately checked.
- Both complete padders equal independent original-assembly substitution every
  byte and reject stale expected words. All25 owner neighbors, relocations,
  literal pools and the complete historical guard prefix remain unchanged.
  The actual three-stage recipe explains all38 source timestamp records.
  Sixteen GNU links across four placements preserve both call relocations.
- The complete production ELF equals both independent original and predicted
  C links, with **zero exclusions or image growth**. Exactly376 bytes change:
  **374 target-code bytes and two symbol-size bytes**, from28 to504. All other
  loaded bytes, definitions, addresses and extents remain unchanged. All189,088
  protected GameData bytes/720 owners remain exact.
- An independent126-word FPR-destination audit covers raw/padded/original/live
  streams and rejects an extra MTC1 to F20. Only F4/F6/F8/F10/F16/F18 are written;
  no FCSR-control writes. Its immutable supplemental bank is required by the
  production/final continuation audits.
- Both isolated tools roots pass two pre-install and two installed tests each,
  with seven/five identical reports and no exclusions. Observed code/data inputs
  come from their selected root and are fingerprinted. Shared tools-check passes.
  Unchanged neighboring receipts are reused by fingerprint, not called fresh
  broad tests. Tools are committed before the consumer. Graph refresh retains
  all banked IDs; fresh committed replays and drift controls close the checkpoint.

ELF SHA-256: `6cb2e4736df07634da04aa3e636731cffa216cf2e67702e0bbf605ea6da64276`.
Selected source SHA-256: `3d570c9fb7f422a85a17fdce0e98d1af0008323410bf52ebdf1a14aaa72b501f`.
Padded owner SHA-256: `10d5c870fb027912945a6717632d21302d6970ef8a0eae5391aa85b787fd4642`.

Evidence: `conker/build/game-tapered-resource-constructor-15156190-n156-private/`.
Replay prefix: `game_tapered_resource_constructor_15156190`. No Claude call was
needed. The real dirty tools sibling and all previous private banks are preserved.
The archived host was inspected read-only; no host edits/builds/launches and
Release remains frozen. Retail matching does not transfer gameplay acceptance.

Root README remains aggregate-only. Next qualify func_15157420, the272-word,
136-byte-frame resource renderer, including its indirect callbacks and escaped
output bytes. Parked candidates stay uncredited; the wider90% goal remains active.
