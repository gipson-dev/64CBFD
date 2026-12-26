# Preset burst emitter directly from C

[Note 3039](3039-game-preset-emitter-match-20261214.md) left one word guard at offset 0x80 of `func_15150400` (`emitPresetBurst`). Building the fixed flag bytes separately at word width lets IDO copy the conditional 0x800 bit without a halfword mask. The request receives 0x121E9 for even input flags and 0x129E9 for odd flags. All 259 instructions and 19 relocation bindings now match directly with the original 240-byte frame.

## Verification

Run `python3 -B scripts/verify-game-preset-emitter.py` in the project environment. It requires zero guards, compares fresh IDO bytes and bindings with the fitted object, resolves the linked slot against retail, checks both JALs at 0x150C0630 and 0x150C07E4, and executes the setup through the flag store for all 256 input bytes.

The private replay used the existing preset emitter guest oracle with current raw and fitted objects and the retail slot. It passed 388 cases including 24 caller setups, 478 interrupted access comparisons and 258 reachable words. The skipped word at 0x151505B4 is an unreachable duplicate store. The SDK32 driver used the current body and a low-byte flag mutation updated for the new expression. All 188 vectors passed at -O0, -O2 and -O3 and all 24 negative controls failed as expected. This covers caller setup blocks and modeled factory behavior. It does not exercise a live game session.

All 40 neighboring compact functions retained bytes and relative relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. The inventory retained 132 assembly slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 92,166 guard rows across 1,231 functions, including 1,170 Game, 59 Init and two Debugger routines.
