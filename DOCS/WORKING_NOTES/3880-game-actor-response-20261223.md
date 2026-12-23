# Actor response - 2026-12-23

func_1507D754 handles flag 4 in func_15053430. The single direct call at 0x15053514 passes the actor in a0. The caller distinguishes results 0 and 1 from 2 after checking higher-priority flags. No aligned address literal was found. All 16 routines in game_A9D90.c now build through the plain C rule.

The dispatcher selects a response by actor ID. IDs 40 and 119 share effect setup and choose between multiplayer death handling and a single-player linked actor. Effect positions truncate to signed halfwords. Three other components are copied as floats. ID 32 uses a strict vertical velocity threshold below -20. IDs 5 and 173 through 175 clear the byte at 0x328 and return 1.

## Verification

IDO generated the 248 executable words with a 56-byte frame and 44 relocations. After resolving the two table addresses, those words matched retail directly. Four guards bind the two table addresses and four preserve the epilogue and the two trailing unused return pairs at 0x1507DB34 and 0x1507DB3C. No direct branches via J or JAL or aligned address literals referenced those pairs. They remain part of the existing 252-word slot and earn no additional credit.

The compiler places the two tables at offsets 0x44 and 0xB0. Retail has two intervening float constants. The two existing guards for func_1507DF10 now expect its table at offset 0x1EC. All 129 targets across the four tables matched retail. The ledger contains 93,966 rows. All 68 stale word and relocation tests across the file rejected changed inputs.

Retail, relocated raw compiler MIPS and padded MIPS each passed 1,384 guest cases through the real caller sequence with instrumented helpers. The tests cover all 256 actor IDs, allocation failure, selector wrapping, linked actors and multiplayer changes. Native 32-bit C passed 16,384 cases each at -O0 and -O2 and rejected threshold and selector mutations. Gameplay and rendering remain untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,824 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 227 remaining assembly functions occupy 190,260 bytes with 88 frames for further review.
