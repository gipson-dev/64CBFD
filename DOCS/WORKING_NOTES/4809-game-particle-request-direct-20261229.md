# Game particle request builder

[buildParticleRequest](../../conker/src/game/generated_1B9F30.c#L39) (func_1518CA80) prepares the 56-byte particle packet and returns the allocation result. [Note 2950](2950-game-particle-request-builder-match-20261208.md) covers the shared descriptor, the two position paths and the caller contract.

For floating-point positions, truncate each scaled coordinate to s32, narrow to u16 and store its low byte. The extra conversion preserves the same low eight bits for every defined conversion and recovers 43 instructions. Adding the signed low halfword to the unsigned packed field with += recovers the last load and add. Addition preserves the carry from a negative low halfword. The fixed-position path is unchanged.

IDO now emits all 138 words and three relocations directly with the same 104-byte frame. All 45 guards were removed. No compiler flags changed.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-particle-request.py`. The [verifier](../../scripts/verify-particle-request.py) compares the compiler output and bindings with the fitted object and compares the linked slot with the prepared image. It checks all four direct calls in both images.

The Note 2950 execution tests ran with the current source and objects. The native packed-carry negative control was adapted locally to mutate += to |=. The historical tools remain unchanged.

- 532 guest cases visited every instruction. The access tests checked 195 interruption points.
- 96 caller cases covered all four original callers, including the forwarded pointer result.
- 96 connected cases exercised the original allocator wrapper, including null allocation. The allocation and copy services were modeled.
- 345 native 32-bit cases per profile passed at -O0, -O2 and -O3. The tests do not establish rendered particle behavior.

The private fit reproduced the complete two-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
