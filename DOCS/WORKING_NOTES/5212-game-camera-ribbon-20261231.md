# Camera-facing ribbon scheduling - 2026-12-31

[drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345)
(func_151A3BE4) reads the previous sample's opacity before copying its
position and calculates the current phase before opacity. These reads
are independent and the arithmetic is unchanged.

Compared with e1e096fbb, direct instructions increased from 350 to
376 of 619. All 243 remaining guards change instructions. The 296-byte
frame, 14 relocations, 22 neighboring functions and data sections
were preserved.

Run `python3 -B scripts/verify-camera-ribbon.py` in WSL with a built
US image. The verifier compiles the current owner, checks the guard
ledger, compares the fitted slot with the ELF and US image, and runs
the symbolic and behavioral tests. The register assumptions from
[Note 2502](2502-game-camera-facing-ribbon-renderer-full-recovery-and-guarded-byte-match-20261116.md)
remain the default for the historical study. The current raw build
uses retail's forward loop locations, width argument and phase/alpha
registers. Its backward index remains in a0.

All nine proof stages and the composed control-flow check passed.
An additional private check rejected 11 changes to load offsets in
the initial sample calculations. Guest tests covered 1,052 cases per
stream, reaching 618 of 619 words with no floating-point operation
order differences. The connected dispatcher and allocator tests ran
2,048 cases per stream, including both buffer pages. Native tests
passed 992 cases at -O0 and -O2 and rejected 13 mutations. Graphics
services use simulated calls. No live visual or hardware test was run.

All 1,475 object hashes, ELF, map, linked binary and progress CSV
were preserved. The US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
