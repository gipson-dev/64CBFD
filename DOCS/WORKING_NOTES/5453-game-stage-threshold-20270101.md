# Stage threshold factory matches directly

Starting at fb4adde96, [createStageThresholdRecord](../../conker/src/game_18D770.c#L1077)
now reads the six parameter tables directly. Each cumulative threshold
starts at the base and adds the steps from left to right. This preserves
single-precision rounding at each addition. IDO emits all 115 words
with 14 relocations and no guards. The other 77 functions in the owner
compiled unchanged.

[The replay](../../scripts/verify-stage-threshold.py) checks raw and fitted
code against the linked ELF and retail bytes. It ran 3,752 guest cases
covering 112 of 115 words and 11,256 native executions at O0, O2 and O3.
The checks cover callback arguments, payload copies, four rounding modes
and 11 negative controls. The masked SSE reference does not model R4300
hardware exceptions. No hardware or gameplay test ran.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
