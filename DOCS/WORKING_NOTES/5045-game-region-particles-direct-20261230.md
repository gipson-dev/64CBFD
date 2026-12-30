# Game region particles direct match

[emitHeightSampledRegionParticles](../../conker/src/game/generated_1D2B10.c#L57) (`func_151A5660`) now emits all 403 retail words directly from C. The 264-byte frame and 36 relocations match. This removes the last 33 guards from [Note 4864](4864-game-region-height-bounds-20261229.md).

## Source changes

- In mode 2, IDO reloads each radius after the corresponding draw and multiplies in retail operand order. The native path explicitly sequences those loads to preserve callback mutations.
- The two sampled cases compute the upper bound first. IDO folds the local jumps and fills the branch delay slots with the shared query flag load.
- The query keeps the full signed result of `func_15046C80`. A failed query stores the lower bound before branching past the no-query path. The remaining random draws use the full 32-bit word.

## Verification

Run `python3 scripts/verify-region-particles.py` from the repository root after linking. The [checker](../../scripts/verify-region-particles.py) rejects any guard on this function. It compares raw bytes and relocations against the padded object, then checks both resolved streams and the linked ELF against the retail slot.

The proof checks seven opening paths and 42 loop paths directly. Reversing either multiply now fails independently. Four more controls cover the query branch, fallback coordinate, loop decrement and lifetime divisor. Swapping temporary registers t8 and t9 preserves the loop proof.

The three streams each passed 793 guest cases and 384 connected caller cases. The native harness passed 764 cases per profile at -O0, -O2 and -O3 and detected eight mutations at -O2. These tests model helper calls and do not establish hardware exception behavior.

All 14 neighboring functions retained their instructions and bindings. The private object and ELF matched byte for byte. Production retained all 1,475 object hashes, link map, binary and progress CSV. All 5,919 converted functions matched and 5,080 were guard-free. The independently rebuilt 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No retained assembly or PC port changes were needed.
