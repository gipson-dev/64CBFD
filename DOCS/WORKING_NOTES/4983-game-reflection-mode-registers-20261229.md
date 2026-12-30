# Game reflection mode registers

[reflectMatricesAndFade](../../conker/src/game/generated_61D10.c#L277)
(`func_15034F30`) uses the original mode sample for dispatch while
preserving the second volatile load. Comparing the nonzero test
explicitly with zero improves IDO register allocation. The routine
keeps its 486 words, 400-byte frame and 16 relocations.

## Verification

Run `python3 scripts/verify-matrix-reflection.py` with the US build.
The verifier checks fresh IDO output, every guard and relocation,
the padded function and its linked retail slot.

- Both original caller windows forward all 19 argument slots.
  The matrix replay passed 4,800 cases, 48 alias cases and 18
  callback cases across retail, raw compiler output and padded code.
  Matrix helpers and callbacks are modeled. No hardware or visual
  test was run.
- Native O0 and O2 passed 256 vectors per profile with float buffers
  and zero rotation. All four mutation controls were detected.
- The private padded owner including nine neighbors and the independent
  ELF matched the baseline. Production preserved all 1,475 object
  hashes, ELF, map, binary and progress.
- The 845 guarded functions use 71,989 modifying and 2,851 check-only
  rows. All 5,919 converted functions match without drift. The complete
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
