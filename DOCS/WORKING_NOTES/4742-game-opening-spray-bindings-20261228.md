# Game opening spray bindings - 2026-12-28

[emitOpeningSpray](../../conker/src/game_EF410.c#L201) (func_150C1F60)
initializes the band flag at offset 0x30 before copying the live position
from the second spray. Both operations stay after the second provider and
before the band call. The flag occupies a separate byte at frame offset
0x58. Its write crosses 18 disjoint accesses in the raw instruction stream.

All 23 relocations now agree directly, including D_800A0250 at +0x278
and D_800A0254 at +0x280. This resolves the symbol mismatch identified in
[Note 4347](4347-game-opening-spray-guard-reduction-20261226.md).
The 204-word body keeps its 240-byte frame. The guard count falls from 38
to 36. The remaining guards cover scheduling and temporary register
allocation. The other 17 functions retain their raw bytes and bindings.

The [regression](../../scripts/verify-game-opening-spray.py) checks
the early private write only in raw IDO output. It rejects an intervening
call or overlapping access before comparing the remaining trace with the
previously verified five-access ordering. It exercises 1,024 cases per
stream, all 204 instructions, three caller cases and 208 fault prefixes
on retail, fitted and linked code. Raw fault equivalence is unclaimed.
SDK32 checks 1,024 cases at each of -O0, -O2 and -O3 and detects eight
source mutations at -O2.

The fitted object and independent link matched the previous build byte
for byte. Production Make preserved 1,475 object hashes, 20,292 symbols,
map, binary and progress CSV. All 5,919 linked functions match without
drift and the assembly audit retained 132 entries. The 67,108,864-byte
US ROM passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
