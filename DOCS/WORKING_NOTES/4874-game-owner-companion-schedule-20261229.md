# Game owner companion schedule

[setupOwnerCompanionEffects](../../conker/src/game/generated_1DF510.c#L252) (func_151B2690) now assigns the first owner pointer after filling the endpoint coordinates. The pointer is unchanged across those assignments. The packet remains private until the first helper call. IDO emits 161 of 176 words directly with all 22 relocations in place. The 216-byte frame and all 17 neighboring functions and their bindings are unchanged. Four pre-existing Warning 712 diagnostics remain outside this function.

The [current regression](../../scripts/verify-owner-companion.py) supersedes the 69-row schedule in [Note 1176](1176-game-owner-companion-setup-guarded-c-match-20261009.md). It verifies all 15 remaining guard pairs. Retail copies the incoming actor to s1 and stores it later in the argument slot. The compiler stores and reloads the argument. The other changes reorder intact instructions. Register, floating-point, memory and ordered public read comparisons agree at the first helper boundary.

All 384 paired guest scenarios passed with every raw instruction reached. The 32-bit native harness passed 16,384 cases at -O2 including aliased endpoints, result reuse and factory failures. The helper calls are modeled. Native padding parity is outside this check.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
