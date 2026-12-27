# Ground collision damping and direct compiler match

resolveRecordGroundCollisions (func_1503ECA0) processes the active record group after the context call. A terrain contact snaps the record to ground height plus five. Vertical velocity below -4 triggers a bounce. Slower contacts clear the motion fields.

Compiling the two damping constants in a single pool restores the index initialization and register allocation. IDO loads 0.4f from D_80098928 and 0.8f from the same base plus four. The native branch still caches both mapped values after the count gate. Make checks the pool bytes, all four relocation offsets and the low addend. All 134 words link directly in the original 104-byte frame, removing 15 guards.

## Reproduction

Run python3 -B scripts/verify-game-ground-collision.py under WSL. It compares raw and padded instructions and relocations, checks both symbols, and links the pool at 0x80107FFC and 0x80218004 with GNU ld. The first placement crosses the signed low-half boundary.

- The retail, raw and linked streams passed 424 primary cases, 18 callback cases, six alias cases and 20 unmapped-payload cases. They reached 133 words. The unreachable duplicate store at offset 432 matches statically.
- The timer caller and context wrapper passed 108 connected cases with modeled delegates and terrain. The second caller at 0x1503F2B0 matches retail across 340 bytes and was checked statically.
- Native -O0 and -O2 each passed 27,648 cases including counts 0 through 255. All four negative controls failed as expected. No live gameplay was tested.

## Build audit

The changed owner matches the independent private object. Its only payload change is the second float reference using the pool base plus four. All 21 neighbors and the other 1,474 object hashes match. Production and independent links are identical. The previous ELF differs in 14 bytes from a symbol and string table swap between D_8009892C and D_800A227C. All 20,292 symbol records retain their values and attributes. All other ELF bytes, the map, decompressed image and progress CSV match. Existing duplicate Make recipes still warn.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,454 remaining guards cover 1,094 Game, 57 Init and one Debugger function.
