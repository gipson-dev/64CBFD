# Game wave vertex - 2026-12-28

[deformWaveVertices](../../conker/src/game/generated_1A7260.c#L56)
(func_15179DB0) now emits all 140 instructions with the original 128-byte
stack frame. This retires the three frame guards from
[Note 4712](4712-game-wave-vertex-scheduling-20261228.md).

Directly indexing the wave table removes the local state pointer.
Declaring the inner index after the three arrays keeps the step, phase
and vertex pointers at SP+0x5C, SP+0x64 and SP+0x6C. The incoming argument
store stays at the caller's stack pointer. The native build saves the
sine result before reading amplitude so a provider can update the wave.
The IDO expression emits the same load after the call without an extra
local. The verifier checks that instruction order explicitly.

## Verification

Run python3 -B scripts/verify-wave-vertex.py in WSL after building.

- Raw and fitted code match directly with 15 identical relocation bindings.
  The tables enumerate them in different orders. Both linked streams match
  all 560 bytes in the US image.
- All 140 instructions ran across 2,672 valid guest cases. The harness
  also checked eight conversion boundaries, 216 fault prefixes, 24 caller
  cases and 84 cases connected to the original sine routine.
- SDK32 passed 742 valid cases per profile at -O0, -O2 and -O3 with UBSan,
  including live provider mutations, three alias layouts and six negative
  controls. Native coverage uses indices 8 and 9. No live rendering test ran.
- Both compiler profiles preserved the other ten functions' code and
  bindings. The effect piece renderer and viewport regressions passed.
  Independent and production links reproduced the previous ELF.
  All 1,475 object hashes, 20,292 symbols, map, binary, progress CSV and
  full Make plan stayed identical.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
