# Midpoint motion and progress

[Note 565](565-game-midpoint-timestep-integrator-match-20260930.md) documented the integration and upper clamp. updateMidpointMotionAndProgress (func_151CEA20) now emits 35 words and two relocations directly with the existing IDO profile. All 21 guards were removed.

The dispatcher func_1513CFE4 selects entry 28 of D_80089CB8 from record byte 0x70. Its callback receives a byte pointer and returns one. The typed record view captures velocity before acceleration, then advances velocity in place. Position uses the old velocity plus half the velocity change. A volatile view keeps the position store ahead of the rate and progress loads in IDO. This is a scheduling choice, with no inference of hardware volatility. Negative progress remains valid.

## Verification

Run `python3 -B scripts/verify-midpoint-motion.py` under WSL.

- The [verifier](../../scripts/verify-midpoint-motion.py) checks fresh IDO output and both linked slots against retail. The actual dispatcher ran 1,620 MIPS ticks across 540 three-tick sequences, with all 256 fixture bytes checked after each tick.
- Native 32-bit tests ran 15,147 ticks per profile at -O0, -O2 and -O3. Using the advanced velocity, reversing the clamp and doubling the acceleration contribution each failed as expected.
- Before and after raw objects agree outside the 140-byte slot, with 50 function boundaries and 336 relocation sites intact. Both builds reported the same six IDO pointer/integer warnings at calls to func_151D0ED8, func_151D1368 and func_151D223C.
- The private padded object, including both literal units, matched all 52 functions. The independently linked ELF was byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,980 guard rows cover 1,064 Game, 57 Init and one Debugger function.
