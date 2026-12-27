# Game effect constant pools

Three Game routines now use IDO's own float offsets. Each compact object has one contiguous pool for the affected routine. Make binds its base once and verifies the float words and alignment padding before the padder runs. The oscillator's separate timed callback still has its own pool and check.

| Routine | US image offset | Pool base | Floats | Guards before | Guards now |
| --- | --- | --- | ---: | ---: | ---: |
| Attachment scatter (func_150C1A40) | 0x244CD0 | D_800A0210 | 5 | 14 | 4 |
| Oscillator creation (func_151B8DB0) | 0x24F000 | D_800AA540 | 9 | 29 | 11 |
| Surface particle update (func_151DA368) | 0x24FF48 | D_800AB488 | 4 | 17 | 9 |

The 36 removed rows were HI16 and LO16 bindings. All three routines remain guarded. The scatter routine still exchanges f16 and f18, the oscillator still needs descriptor scheduling, and the surface update still has register and scheduling differences. No C bodies changed. Private command 3 variants for updateScriptRecord also left three differences.

## Verification

- Compared all 18 floats against the decompressed US image. The [pool verifier](../../scripts/verify-game-effect-pools.py) accepted all three IDO objects and rejected each of 18 individual one-bit mutations.
- Replayed the old padding rules before testing the new bindings. The 68 neighboring functions retained their code and relocations. The private link preserved all sections outside the symbol and string tables and retained all 20,292 symbol records, with eight entries changing order.
- Focused Make reproduced all three predicted objects and the predicted ELF. The other 1,472 object hashes, map, decompressed binary and progress CSV stayed fixed. The existing duplicate recipe warnings remain.
- All 5,919 linked functions matched with zero drift. The assembly audit retained 132 slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 90,169 guards cover 1,077 Game, 57 Init and one Debugger function. Direct match counts are unchanged.
