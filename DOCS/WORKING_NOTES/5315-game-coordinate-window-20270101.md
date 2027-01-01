# Sequence control point gathering

[gatherSequenceControlPoints](../../conker/src/game/generated_49D30.c#L1067)
(`func_1501FFE8`) advances the destination slot before the source key in
the loop update. Both increments finish before the next condition. This
recovers the two groups of three independent updates at words 44, 46,
47 and 62, 63, 65 without changing memory access order.

The unrolled profile now matches 213 of 232 words directly. Six guards
were deleted without changing any remaining row. The eight-byte frame
and all 55 neighboring definitions in that object were unchanged.

The [instruction proof](../../tools/tests/game_coordinate_window_1501ffe8_match_proof.py)
checks both the historical and current schedules. Single-bit changes to
each recovered update were rejected. In 1,192 guest cases the original,
raw and fitted routines agreed on memory and return flags. The original
and raw access traces agreed. The segment cache caller also agreed in
93 cases with 27 calls. Native SDK32 checks passed 288 cases per profile
at -O0, -O2 and -O3 with the copy-step mutation targeting the source
increment. No hardware test was run.

Production Make preserved all 1,475 object hashes, ELF, binary, map and
progress CSV. Guard counts, native names, Debugger floating-point checks
and assembly retention passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
