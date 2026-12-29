# Game six-piece debris pool

[emitSixPieceDebris](../../conker/src/game/generated_19E040.c#L77) (func_15170B90) now emits 180 of 205 words directly, up from 172. The remaining 25 guard rows still apply. The frame stays at 288 bytes with 21 relocations.

## Shared constants

IDO places the 0.08f velocity factor immediately before the three packet coefficients in func_15170F4C. This restores the contiguous retail pool at D_800A6F94. Native builds retain the four named globals. The later factors in func_15170F4C and func_15171200 keep their retail addresses via adjusted addends. Make checks all 11 floats and 22 relocation sites. Flipping each in isolation rejected all 33 mutations.

## Verification

The three guest streams passed 1,440 cases covering all 205 instructions. The fitted and retail streams passed 844 fault-prefix pairs and 16 retained-pointer probes. Native tests passed 1,024 cases each at -O0 and -O2. These tests do not establish raw fault ordering or native FCSR equivalence. The particle ring also passed its guest and native checks.

Only the expected object changed among 1,475 inputs. The isolated and production ELFs agree. Relative to the prior ELF, 45 bytes changed in the symbol and string tables. The decoded symbols, addresses, sizes, attributes, map, binary and progress CSV are unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now has 75,808 entries comprising 72,957 modifications and 2,851 checks. Guarded functions remain at 798 Game, 50 Init and zero Debugger. No new conversion credit or assembly changes.
