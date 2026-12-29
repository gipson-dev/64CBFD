# Game vertex UV animation direct match - 2026-12-28

[applyVertexUVAnimation](../../conker/src/game/generated_142560.c#L3357)
(func_1511D7BC) now emits all 138 words and nine relocations directly.
Keep the UV cursor and byte offset assignments together with the do loop
header. IDO finishes the active bank address at word 89 before setting
the cursor and offset at words 92 and 93. This retires the last three
guards from [Note 4688](4688-game-vertex-uv-oscillator-scheduling-20261228.md).
The expressions, evaluation order and per-store bank reloads are unchanged.

## Verification

The [installed verifier](../../scripts/verify-vertex-uv-oscillator-scheduling.py)
requires an empty guard list and identical raw and fitted bytes and relocations.
The N263 checks passed 1,188 guest cases, 192 caller scenarios and 9,504
SDK32 executions across two routes and four optimization profiles. Nine
negative controls were detected. Provider behavior was modeled. Gameplay
and hardware were outside this check.

The other 80 raw definitions were unchanged. The independent fitted object
and ELF matched the baseline. Production preserved all 1,475 objects,
20,292 symbols, the map, binary and progress CSV. All 837 native names,
132 retained assembly entries and 5,919 linked matches passed verification.
The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
