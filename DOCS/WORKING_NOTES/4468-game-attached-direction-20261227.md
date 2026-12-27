# Attached direction update matches directly

[refreshAttachedDirection](../../conker/src/game/generated_1D4E00.c#L407) (func_151A87F8) emits all 138 words and five relocations directly. This removes the 18 guards introduced in [Note 2426](2426-game-attached-direction-guarded-match-20261114.md).

The cache and target stay live across helper calls. Referencing the target's matrix pointer directly restores the address operand order. Scoping the hit result to the matrix path, the three collision deltas to the unlatched path and the temporary vector to the nonzero-length path restores the original 144-byte frame layout. The hit, delta and temporary start at sp+120, sp+124 and sp+96. The final paths share one successful return after updating the direction flag.

## Verification

With tools at 608925a1 and a linked US build, run `python3 -B -m unittest -v tools.tests.test_game_attached_direction_151a87f8_installed` from the repository root. The installed test checks raw words and relocations against assembled retail code, the installed object and the absence of guards. Both padding paths passed across four address layouts with 12 GNU links.

The guest test exercised 2,048 cases, 16 caller windows, 16 alias cases and 168 memory access prefixes across retail, raw and padded code. It visited 136 of 138 instructions. The other two words at 0x151A8844 and 0x151A89FC were checked by byte comparison. The native fixture now isolates the correct structure and callback, avoiding an unrelated constructor. All 259 cases passed in six UBSan profiles at -O0, -O2 and -O3 with strict aliasing on and off. Each profile detected all seven negative controls. The helpers are modeled and no gameplay test ran.

The private 23-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,334 guard rows cover 1,035 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
