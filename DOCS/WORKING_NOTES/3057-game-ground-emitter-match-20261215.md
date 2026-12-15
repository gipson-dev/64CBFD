# 3057 - Ground effect emitter

On 2026-12-15, `func_151CE6D0` became the last zero-return placeholder recovered in [generated_1FA770.c](../../conker/src/game/generated_1FA770.c). The installed ELF matches all 212 words from `0x151CE6D0` up to `0x151CEA20` (ROM offset `0x1FBB80`). This earns one new match.

## What the emitter does

The dispatcher `func_15149264` reads a signed byte at record offset `0x11`. Selector 33 takes the pointer in `D_8008A4E8[33]` at ROM `0x22F02C` and calls `void func_151CE6D0(struct260 *)` at `0x151492B0`. All five direct helpers already match.

The emitter adds a randomized increment to its accumulator. It attempts one effect per unit while the accumulator exceeds 1. A hidden emitter consumes the same units without drawing the per-effect random values. A visible one draws four parameters, then calls the [area sampler](3056-game-area-sampler-match-20261215.md) to choose a position and vertical bounds. A missed ground query only consumes that attempt. A hit sets the ground height and draws an intensity from 155 through 255 before allocation.

The copied descriptor occupies `0x58` bytes. Offsets 6 and 7 and the last 12 bytes remain untouched. The allocator passes the address of `D_800A4AA0` to `func_151400D0`. The IDO declaration keeps it as a pointer and the SDK32 build follows the shared header's 32-bit integer declaration. Keeping the upper bound local to the visible path preserves the 264-byte frame.

## Verification

- All 212 instructions match after binding three float literals. Six checked HI16/LO16 relocations assign -1308, 409 and 0.001 to `D_800AAFFC`, `D_800AB000` and `D_800AB004`. No schedule edits, insertions or omissions were needed. Both padders, the original override, 51 neighbors and 12 stale-input checks passed. The existing six owner warnings remained.
- Five layouts covered 25 GNU links and 27 binding controls. The guest ran 3,024 full executions and 2,240 interrupted paths. It executed the dispatcher, sampler, cosine and both random routines. Height, allocation, expiry and retirement used models. Coverage included every dispatcher word and 211 emitter words. The divisor-zero trap at word 176 remained unvisited.
- SDK32 ran 2,688 vectors at three optimization levels on direct and dispatched paths for 16,128 executions and 30 negative controls. This harness models the helpers and suppresses an existing expiry pointer warning. View shifts beyond 31 were tested only in the guest.
- Focused checks passed in the embedded tools and an isolated sibling overlay. Both post-install checks verified the complete live image and input fingerprints. They reused the recorded private Make run. The shared check compared 11,299 prior files by hash. Broader historical suites were reused. The adjacent event link and sampler received focused regression checks.
- The normal production Make compiled one owner. The independent original-assembly link, complete prediction, private Make and installed ELF agree. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The next dry run requested zero IDO invocations.
- The 683 changed bytes comprise 661 code bytes and 22 metadata bytes. The symbol and string tables exchanged the ordering of `D_800AAFFC` and `D_8009D948`. Both definitions stayed fixed. Only the emitter changed size. There were no excluded image regions.

The installed ELF SHA-256 is `93812fafea6d5cf9de3cd03c5c9a26c4696beefa6dfbd41bc4a0ec370b95d110`. The private evidence archive SHA-256 is `c267074972386e4731ac5379b5b3aedd4ae43c121c9dd0feae0a0a3d296394a8`. Replay entry points are [the emitter experiment](../../tools/experiments/game_ground_emitter_151ce6d0_match.py) and [its tests](../../tools/tests/test_game_ground_emitter_151ce6d0_match.py).

The sampled host scene still contains an empty stub. Its inclusion in an active host build is unverified. No host changes, Release operations, save edits, gameplay tests or hardware claims accompany this match.

## Recount and next steps

Total **5,017 / 5,527 (90.77%)**. Game **4,344 / 4,854 (89.49%)**. Init **492 / 492** and Debugger **181 / 181** remain exact. There are 510 differences and zero address drifts. Another **234** matches reach the 5,251 required for 95%.

The next two placeholders in `generated_18A8F0.c` are `func_1515F338` and `func_1515F5C4`. Their 163-word originals differ only at words 2, 60 and 110. Each current slot differs at 141 words. Both use a 24-byte frame and call the exact `func_1515D4D4` at offset 628. The exact dispatcher `func_1515F2E8` calls `D_8008B0C0` slots 0 and 1 through `0x1515F320`. Check the two incoming register spills against the current argument-free C call and the third table entry before adopting either. Both remain uncredited.
