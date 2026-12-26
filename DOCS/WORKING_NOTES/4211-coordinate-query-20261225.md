# Coordinate height query

`queryCoordinateHeight` (`func_1510F648`) now emits all 54 words and 12 relocations directly with the original 48-byte frame. This removes the four remaining guards from [Note 4098](4098-coordinate-query-20261224.md). Scoping the float result to the final query and casting Z at each use lets IDO reuse the truncated coordinate. The compiler now saves X at SP+0x20 and Z at SP+0x1C while the output pointer stays at SP+0x28.

The first query receives signed halfword X and Z. The final query uses the full signed word coordinates and reloads the output after the intervening helper. Only the selected height or fallback is read.

## Verification

- `scripts/verify-coordinate-query.py` checks the unpadded IDO slot and bindings and the padded body. The verifier now compares complete MIPS state, including stack accesses, without remapping any local addresses. Retail and compiled code passed 2,592 cases covering all 54 words. All 45 tested fault prefixes matched. Caller windows at 0x15058A38 and 0x151161A4 each passed 36 cases including the returned float store.
- The installed function passed 1,080 finite native32 cases at each of -O0, -O2 and -O3. The harness uses the array form of the height global and the current first-query argument widths. Eight archived negative controls failed as expected at every setting. Helpers are modeled. Gameplay remains untested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,959 of 5,246 direct matches. Across all sections 4,558 of 5,919 (77.01%) match without word guards. The other 1,361 C functions use 93,757 guard rows.
