# Game particle ribbon schedule

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
is the selector 7 callback at `func_150B4710`. IDO folds the jump between
sync initialization and the first fade computation. It now emits the
sync byte store at word 49 in both streams. The compiler uses t5 for
the value 1 and retail uses t6. The [regression](../../tools/tests/test_game_ribbon_150b4710_study.py)
checks both the immediate and the store including its base register and
stack offset. It still compares the drawing region from word 153 onward.

The direct match rose from 267 to 273 of 596 words, leaving 323 guard
rows. All remaining offsets were already guarded. The nine neighbors,
padded owner and private ELF remained identical.

## Checks

- Replayed 256 MIPS dispatch cases with simulated helpers. The private
  typed SDK32 harness passed 256 fixtures at each of -O0, -O2 and -O3.
  Mutating the count gate, seam direction, material argument, triangle
  order or fade step caused the comparison to fail as expected.
- Focused Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 converted functions match. The US ROM verifier
  matched 67,108,864 bytes at SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The PC port uses separate generated code. No port or Release edits.
