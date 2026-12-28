# Game vertex UV oscillator scheduling - 2026-12-28

[applyVertexUVAnimation](../../conker/src/game/generated_142560.c#L3355) (func_1511D7BC) now emits 135 of 138 words directly. This removes 57 of the 60 guards from [Note 2911](2911-game-vertex-uv-oscillator-guarded-match-20261206.md).

The angle assignment to u8 keeps phase bits 4 through 11. A wider angle increased the frame to 80 bytes, so the 72-byte version retains the byte. Separate signed halfword offsets preserve the truncated products. The source advances by two halfwords while the destination advances by sizeof(Vtx). Each store still reloads the active bank.

The three remaining guards rotate words 89, 92 and 93. Retail initializes the page address in a0 before setting v0 to the UV cursor and clearing v1. The intervening floating-point conversion and stack load use none of those registers. The LO16 relocation for D_800BE9C0 moves from byte offset 372 to 356. The verifier checks the exact rotation and all nine relocations.

## Verification

- Run `python3 -B scripts/verify-vertex-uv-oscillator-scheduling.py` in WSL with the US image, production build and private N263 fixtures. The test compares both lookup functions, the quarter-wave table and the dispatcher against the ROM and ELF.
- All 1,188 guest cases passed across 256 angles and four rounding modes, exercising all 138 target and 48 lookup words. The 192 caller scenarios covered all 127 dispatcher words and both callback sites. The SDK32 tests passed 9,504 executions across two routes at -O0, -O2, -O3 and -O2 with LTO. All nine compiled mutations were detected. Providers were bounded models. Gameplay and hardware were not tested.
- The other 80 raw functions retained bytes and relocations versus f3a3011b8. All 765 native aliases are distinct. Existing duplicate Make recipes and unrelated native return warnings remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
