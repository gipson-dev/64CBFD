# Animation fades after callbacks - 2026-12-31

Both updates read the fade bit directly after the callbacks, which can
change the flags. The later cursor logic still reads its own flags.
Eight guards per function remain in the forward and reverse wrap loops.

| Routine | Direct words before and after | Guards | Guest cases per body | Registry cases | Native cases per profile |
| --- | --- | --- | --- | --- | --- |
| [updateRecordAnimation](../../conker/src/game_169510.c#L40) (func_1513C060) | 172 to 180 of 188 | 16 to 8 | 963 | 80 | 942 |
| [updateDualCallbackAnimation](../../conker/src/game_169510.c#L403) (func_1513CFE4) | 183 to 187 of 195 | 12 to 8 | 733 | 120 | 712 |

## Verification

- Reused cases 02 through 06 from the two record animation match suites
  against the fresh compact and fitted objects. Omitted the historical
  predecessor ELF assertion and adapted the stale flag controls to each
  new expression. Both stale reads failed as expected. Native profiles
  were -O0, -O2 and -O3. Guest checks included fault prefixes and
  register lifetimes.
- Both frames stayed at 32 bytes with 12 and 13 relocations respectively.
  The other 57 functions retained their compact code and relocations.
  The fitted object matched the baseline byte for byte.
- Production verified all 1,475 objects, ELF, map, binary and progress CSV.
  All 5,919 converted functions matched without address drift. The US ROM
  reproduced all 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
