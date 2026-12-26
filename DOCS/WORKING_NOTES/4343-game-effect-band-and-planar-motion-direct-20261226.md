# Effect band and planar motion directly from C

Two more routines in game_EF410.c now compile directly. Four others retain 88 guard rows. Run python3 -B scripts/verify-game-effect-band-and-planar-motion.py with the tools submodule available to compare fresh IDO code and relocations with the fitted object, then verify the bound words against the ELF and US image.

## Effect-band callback

[Note 2080](2080-game-effect-band-packet-callback-guarded-match-20261104.md) documented func_150C2700, now named submitEffectBandPacket for native use. Writing position, type and variant before the four descriptor fields avoids a duplicate constant load. The 104-byte frame now contains the original packet layout with 65 instructions and seven relocation sites. All 24 guard rows, including one omission, are gone.

All 65 instructions were reached across 64 guest cases per stream. Checks covered the seeded packet, helper arguments, callback registration at D_8008AA00[3] and 34 access boundaries. Native SDK32 ran 4,096 cases per optimization profile and rejected 18 mutations.

## Planar motion state

[Note 1828](1828-planar-motion-state-match-20261029.md) documented func_150C308C, now named updatePlanarMotionState. A separate lengthSquared local and the indexed second X operand recover the retail F12 result without the two register guards. All 53 words and nine relocation sites match. The indexed operand compiles to a reuse of the same loaded value.

The 960 guest cases per stream reached 52 words. The load at 0x150C30FC is skipped by both paths. The branch-likely at 0x150C30EC targets 0x150C3100 and the fallthrough takes an unconditional branch at 0x150C30F4. The dispatcher passed 18 cases through D_80089C18[60]. Checks also covered 36 fault prefixes and two sparse memory cases. SDK32 passed 600 cases and six negative controls at each of -O0, -O2 and -O3. These tests use modeled providers and do not establish live gameplay behavior.

## Production

All 16 neighbors retained their raw instructions and relative relocations. The smaller compact callback shifted later compact offsets by four bytes. Padding and independent reassembly reproduced the complete fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,263 guard rows remain across 1,192 functions, including 1,133 Game, 58 Init and one Debugger function.
