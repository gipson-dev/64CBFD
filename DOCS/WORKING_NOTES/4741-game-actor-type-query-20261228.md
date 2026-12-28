# Game actor type query - 2026-12-28

[queryActorsByType](../../conker/src/game/generated_AE1D0.c#L176) (func_15081574)
now scans the actor table by slot. The cursor advances by 0x32C bytes and
stops before slot 25. It clears the output first, rejects part -1 and
returns the first nonzero geometry result with the matching actor address.
The float arguments and full-width type comparison retain the ABI from
[Note 2130](2130-game-actor-spatial-query-match-and-dependent-abi-20261106.md).

IDO emits 68 instructions, an 80-byte frame and eight relocations. The
indexed loop removes three of eleven guards. The remaining eight assign
the endpoint, part sentinel and metadata base to s4, s5 and s6 in retail
order. Two sites change only the relocation target. No neighbor changed
in the raw object. The fitted object and independent ELF matched the prior
build byte for byte.

[Regression](../../scripts/verify-actor-type-query.py) checks the linked
71-word slot including three zero words, the caller window and part lookup.
All 1,157 guest cases per image and 256 connected lookup cases passed.
The retail and fitted images also agreed at 381 fault boundaries. Each
native profile (-O0, -O2, -O3) passed 3,072 cases and caught six mutations.

Production Make rebuilt the owner. All 1,475 object hashes, 20,292 ELF
symbols, the map, binary and progress CSV were preserved. The recount
matched all 5,919 functions without drift. The assembly audit retained 132
entries. The 67,108,864-byte US ROM passed independent verification
against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
