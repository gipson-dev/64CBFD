# Game player matrix registers

[Scale the player matrix](../../conker/src/game/generated_64120.c#L1485) now emits 90 of 94 words directly, up from 78. IDO folds the jumps before the player type check and the translation save. They keep the actor pointer and the floating-point zero in their retail registers. The remaining guards at words 36, 39, 53 and 58 select registers for the scaled factor and the saved X coordinate. All 14 relocation positions and the 216-byte frame match directly.

## Verification

The private replay used the [Note 2621](2621-game-player-matrix-scale-guarded-byte-match-20261121.md) harness with the current compiled object, fitted object and retail bytes at 0x67B28.

- Each stream passed 1,792 guest cases covering the 91 reachable words. The fitted and retail streams agreed at 74 fault boundaries. All skip-path registers now agree, including V0 and V1.
- The 139-word callback and 16-word parent passed 432 cases per stream. The original missing-V0-restore control no longer exposed a fault on the skip path. Exercising it on the active path detected the missing restore. The missing-F0-restore and wrong-table-offset controls also failed as intended.
- Three original matrix helpers ran 512 cases per stream. The historical provider check applies the Game offset to Init too. A separate section-aware comparison confirmed all four providers, including the 784 bytes of handwritten bcopy at ROM 0x23A10. The guest replay models bcopy and the parent initializer. These harness adjustments were private.
- Native C passed 2,496 cases per profile at -O0, -O2 and -O3, including six mutation controls. All 17 other raw functions stayed unchanged. The fitted object and private ELF matched the baseline.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 12 retired guards all modified instructions. Guard-free coverage stays at 5,086 of 5,919. No assembly or host code changed.
