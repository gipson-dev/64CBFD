# Texture segment chain

The actor renderer selects `appendTextureSegmentChain` (`func_15133FD8`) through slot 2 of `D_800899A4`. The third argument remains unused. Each eight-byte descriptor supplies a resource index, segment and priority. The helper can advance the cursor by one or two commands. Keep the returned pointer in a temporary until the index advances and reload the live count at actor offset 0x170. Starting the halfword address with the four-byte header also restores operand order.

The [previous implementation](727-game-resource-descriptor-chain-callback-match-20261002.md) used three guards. The updated callback matches all 35 instructions and one relocation directly. Three zero words complete the 152-byte slot. The stack frame remains 40 bytes.

## Verification

- `python3 -B scripts/verify-texture-segment-chain.py` checks fresh compiler output, production code, linked and retail slots and the three-entry table. The guest harness exercises every instruction across 256 seeds with modeled texture calls. This includes count growth and shrinkage during iteration.
- The 32-bit native driver tested all three callbacks with direct and indirect calls across -O0, -O2 and -O3. The chain accounted for 1,536 of 4,608 runs. Nine mutation runs rejected a dropped cursor, incorrect segment and stale count. Texture loading and GPU output are outside these tests.
- IDO warning 712 at lines 215 and 219 also occurs when compiling the previous source. The two calls to `func_100043B4` are unchanged.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,993 of 5,246 direct matches (76.12%). Overall, 4,595 of 5,919 match directly (77.63%). The remaining 1,324 guarded functions use 93,139 rows.
