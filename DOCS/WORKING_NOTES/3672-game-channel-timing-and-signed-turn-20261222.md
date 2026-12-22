# Channel timing and signed turn - 2026-12-22

## Game conversions

| Function | Words | Relocations | Direct caller evidence |
| --- | ---: | ---: | --- |
| func_1507E500 | 50 | 6 | Two calls in func_15080430 |
| func_1507E6B8 | 33 | 1 | One call in func_1507E73C |
| func_1507E73C | 42 | 5 | func_1502378C and func_1504A730 |
| func_150ED1D0 | 25 | 3 | Once in func_150ED234 and twice in func_150ED748 |

The extracted image contains no absolute callback pointers to the four entries. All four emit directly from C with no guards.

The channel switch preserves the signed upper-bound test and releases the indexed match from the old channel when its definition and animation list permit. It installs the new channel before calling func_1507E5C8. A zero amount takes the default byte from the new definition. The channel predicate checks the enable byte and equal channels before consulting the identity helper. The current channel must be reread after that call.

For the timer, actor state 2 or duration 0xFFFE skips the update. Duration 0xFFFF leaves the countdown untouched and still permits the predicate and update. Ordinary durations saturate at zero. The final fallback decision reads the duration and channels again after the update callback. Loading the signed working value inside the nonzero branch recovered IDO's register choice.

The angle helper normalizes each argument separately and then normalizes the difference using func_15144BC8. It adds -360 degrees only above 180. An exact half turn stays positive.

## Verification against 6a19d1b5

MIPS tests covered 120 switch paths, 4,608 predicate cases, 1,296 timer cases and 196 angle pairs. The timer used the real predicate and a controlled update that can change the duration. The angle tests executed the linked normalization helper. The native harness ran 524,288 direct calls over two optimization levels. Adding an exact half-turn case closed a mutation coverage gap. All 18 negative controls were then rejected.

Both padded objects matched the production baseline. Actual Make preserved all 1,475 object hashes, the map, ELF, guard CSV and 189,088 protected bytes. Only these four language classifications changed in the Game and aggregate progress files. Earlier owner, cleanup, bone, effect and actor regressions passed. The linked recount reached 5,599/5,599 with zero address drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host build or gameplay claim.
