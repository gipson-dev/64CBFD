# Linked effect append

The [effect initializer](3702-game-linked-effect-node-20261222.md) calls `appendLinkedEffectNode` (`func_1515D520`) to allocate, clear and append a 52-byte node. Failure returns null and preserves the existing list. The pointer return type and allocation arguments remain unchanged.

Testing the global head before initializing the tail pointer lets IDO keep the new node in the correct register. The simple tail walk removes the volatile stack temporary and the [four original guards](153-game-linked-node-tail-insert-match-20260926.md). Both compiler passes and the production padder preserve the complete owner object. The primary pass emits all 35 words, four relocations and the 32-byte frame directly.

## Verification

- `python3 -B scripts/verify-linked-effect-append.py` checks raw IDO output, the production object and linked Game text against retail.
- Unicorn ran 528 direct calls and 528 calls through `func_1515D5F8` with controlled allocation and clearing. Tests cover failure and success for zero to 32 prior nodes and compare the full list arena, return pointer, head and stack. All 34 reachable instructions executed. The unconditional branch at 0x1515D588 skips the duplicate head store at 0x1515D590. The test checks those bytes separately.
- The 32-bit native harness exercised lists of zero to 64 nodes at -O0, -O2 and -O3. All 390 cases passed and four changes to allocation, clearing and insertion failed as expected.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,995 of 5,246 direct matches (76.15%). Overall, 4,597 of 5,919 match directly (77.67%). The remaining 1,322 guarded functions use 93,120 rows.
