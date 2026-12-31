# Game indexed resource loader

[func_1503D774](../../conker/src/game/generated_6A3D0.c#L277) now compiles
directly to all 36 retail words and three relocations. The native name is
`loadIndexedResourceIfMissing`. [Note 716](716-game-indexed-resource-lazy-loader-match-20261002.md)
describes the original recovery.

A populated slot returns zero without calling the loader. For an empty
slot the callback passes the index and kind 0x11 to func_1502B6BC. Failure
clears the slot and returns two. Success stores the wrapper first, then
its payload, and returns zero even when that payload is null.

A single-pass block replaces the jump to the immediately following return.
IDO clears v0 at +0x78 and stores the payload at +0x7C. Both instructions
now match without intervention. The neighboring func_1503D804 still uses
its separate loop-unrolling profile.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-indexed-loader.py` in WSL with
Unicorn. The verifier compares the raw and fitted object code and
relocations, binds the raw words against the ELF and compares the entire
144-byte result to the US image at 0x6AC24.

The guest test covers all 187 valid indices, two context values and four
slot outcomes for 1,496 runs. It checks the helper arguments and ordered
table writes. SDK32 tests repeat the cases under -O0, -O2 and -O3 with
undefined behavior checks. Both tests substitute a controlled loader.

The two-profile production build preserved all 1,475 object hashes, ELF,
map, binary and progress CSV. All 5,919 linked C functions match with
zero drift. US ROM SHA-1 remains `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
