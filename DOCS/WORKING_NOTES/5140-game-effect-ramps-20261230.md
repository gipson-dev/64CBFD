# Effect growth and colour ramps

| Callback | Words | Previous guards | Remaining |
| --- | ---: | ---: | ---: |
| [updateEffectColourTransition](../../conker/src/game/generated_1CC440.c#L1259) (151A24A8) | 78 | 33 | 2 |
| [updateEffectLifetimeGrowth](../../conker/src/game/generated_1CC440.c#L1299) (151A25E0) | 67 | 23 | 2 |

Both callbacks sample the frame step once. The unsigned product keeps
32-bit wraparound and the signed halfword increment preserves the low
16 bits consumed by both dimension stores. A folded jump keeps IDO's
time reload after the stores. The first callback now holds the colour
product in a 16-bit temporary before writing its low byte to three channels.

Each callback has two remaining MULTU operand exchanges. The first is
word 31 in both routines. The other is word 62 or 60 respectively.
The HI16 and LO16 step references remain at byte offsets 0x68 and 0xA0.
No new guard sites were introduced.

Run `python3 -B scripts/verify-effect-ramps.py` after the US build.
The [verifier](../../scripts/verify-effect-ramps.py) compiles the current
owner, proves the four operand swaps and compares both fitted functions
with the linked ELF and US image. It reuses the historical semantic
tests with current source and objects.

| Cases per body | Colour transition | Lifetime growth |
| --- | ---: | ---: |
| Guest boundary cases | 6,912 | 6,272 |
| Live step aliases | 1,120 | 2,200 |
| Callback windows | 1,104 | 1,104 |
| Fitted fault prefixes | 730 | 644 |

Every guest word was visited. Native 32-bit tests covered all 65,536
timer values both directly and through typed callbacks at -O0, -O2
and -O3. Aliases with the global step were tested in the guest.
Fault checks cover fitted state without claiming identical raw fault PCs.

All 34 neighboring functions retained their raw payloads and references.
The fitted object, all 1,475 object hashes, ELF, map, binary and progress
matched the baseline. All 5,919 linked functions matched with zero drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
