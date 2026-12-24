# Collision and route stack inputs - 2026-12-24

Two compiler-shaped routines remain in assembly for the matching build. Both read data left on the stack. Neither case establishes handwritten authorship or gameplay frequency. Reopen conversion if a reachable-input invariant excludes the differing results or a defined representation preserves the original storage across calls.

## Collision bounds, func_15044660

[Note 3852](3852-game-stack-dependent-bounds-20261223.md) established a dependency at 0x150446CC on the word 0x78 bytes below the entry SP of func_15044380. The expanded [bounds test](../../scripts/verify-15044660-bounds.py) checks all four aligned direct Game calls to that parent. Each probe stops after the bounds call at 0x150443F8. The incoming words are -1, 0, 1 and 2, with a player count of two.

| Parent call | Execution starts at | Observation |
| --- | --- | --- |
| 0x1504FF9C | 0x1504FD30 inside func_1504CB98 | The channel helper saves the actor pointer at 0x150217B0. It remains there when bounds reloads the word. |
| 0x15058B68 | func_15058898 entry | The same save replaces each seed. Both actor fixtures yield extent 80 and center 120. |
| 0x1512BEBC | func_1512BB10 entry | The camera constructs type 0x2D. With probe byte +4 set to 0x25, indices 0 and 1 give (60, 30). The other two words give (30, 45). With byte +4 zero all give (60, 30). |
| 0x151331A8 | 0x15133094 inside func_15132DDC | The mode-4 probe avoids the disputed read and yields (360, 180) for height 60. |

The camera case controls two different stack locations. The fixture sets the byte in the incoming probe storage and the word below the collision caller separately. The actor-pointer result in the first two paths cannot justify a universal -1 initializer.

## Cached target, func_150538CC

The [route test](../../scripts/verify-150538cc-routes.py) now executes func_15087350 and the cubic geometry helpers on two synthetic lanes. This removes the geometry stub described in [Note 3859](3859-game-cached-target-20261223.md).

Each five-visit sequence uses one emulated machine and starts at either 0x15022998 or the 0x1504AB00 dispatch window. Visits run through the callback return delay slot. The harness switches actor inputs between visits and leaves both output words unseeded.

1. Slot 1 finds target 2. The search writes 1.0 and 7 at 0x15088510 and 0x15088518.
2. Slot 3 performs another search on the same stack or a stack 0x2000 bytes lower. It writes 0.25 or 0.75 and tag 9 or 11.
3. Slot 1 retains target 2 beyond the direct range. The fallback reads SP+0xC4 and SP+0xBC at 0x15053BB4 and 0x15053BD8 without a new search. Shared-stack runs give 0.46875 or 0.53125 and slot 3's tag. Separate-stack runs give 0.5625 and tag 7.
4. Making target 2 immune clears the cache and writes 0.5 and 0 before the same reads.
5. Restoring eligibility and moving target 2 allows the search to select the nearer slot 3.

A per-actor cache would miss the cross-actor result. The scheduler and scene inputs are synthetic. The tests establish the instruction behavior under this schedule.

## Verification

Run from the repository root with Unicorn in WSL.

```sh
python3 -B scripts/verify-15044660-bounds.py
python3 -B scripts/verify-150538cc-routes.py
python3 -B scripts/verify-assembly-inventory.py --boundaries --registers --interiors
```

Each US image passed 40 bounds cases, 144 route probes, 44 switch checks and 16 five-visit sequences. All 541 original slots verified. Three frame reviews remain for func_15001460, func_1505C7D8 and func_15079B30. The ELF hash remains unchanged from Note 4099. No production changes, new guards or conversion credit.
