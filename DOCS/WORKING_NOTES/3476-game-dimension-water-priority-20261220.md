# Actor dimension water and state priority - 2026-12-20

Tools `2d64539d` advances the [radius study](3475-game-dimension-state-radius-20261220.md) for `func_1507C3E0`. The second state case assigns both radii directly. The water and 0x25/0x2E paths assign height through the experimental scratch slot before assigning radius. Those extra height stores differ from retail and remain private.

The IDO build matches 119 of 317 body words, leaving 198 differences. All 122 switch entries and the 160-byte frame still agree. Branch position, primary opcode and destination agree for 44 of 49 retail branches. The unmatched retail indices are 11, 287, 290, 298 and 306. Candidate indices are 10, 292, 301 and 309. The next work is the first conditional and output epilogue, including the missing saved-register lifetime.

Both checks in [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed. Beyond the 8,192 differential cases and 128 independent radius checks, 64 combinations per body now trace the first state flag, second state flag, water and fallback paths. The later override uses speed 39 but excludes 40 with the other gates enabled. Each body reached the same 308 instruction positions. The nine unobserved indices are 28, 47, 70, 124, 135, 162 through 164 and 235. This measures execution coverage only.

Both native optimization levels reproduced all 49,152 reference bytes and all four negative controls failed as intended. No production source or aggregate count change.
