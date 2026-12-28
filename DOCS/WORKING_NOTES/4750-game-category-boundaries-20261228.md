# Game category boundaries - 2026-12-28

[buildCategoryHeightBoundaries](../../conker/src/game/generated_B3020.c#L57)
(func_15085BE8, ROM 0xB3098 to 0xB3258 exclusive) collects signed heights
by category, skips empty ranges and writes the midpoint between each
adjacent pair. It reports strict overlap and always appends the sentinel.

## Scheduling

The row scan uses direct 16-byte indexing and an independent height
local. The midpoint loop reads the two category IDs before loading the
current maximum and next minimum. A candidate that read the minimum
first had fewer differing words but changed the private read order.

IDO now matches 100 of 112 words directly, up from 77 in Note 1591.
The 12 remaining guards cover floating-point registers for initialization
and the temporary registers used for adjacent extrema. The 96-byte frame,
20 bindings, scratch arrays and access order are preserved. No insertions,
omissions or compiler changes were required.

## Verification

Run python3 -B scripts/verify-category-boundaries.py in WSL after building.

- 677 fixtures at two stack alignments covered all 112 words. Raw memory
  and access events matched retail. Also checked 364 interrupted-access
  pairs, 34 backed guest aliases and out-of-range cases, 80 returning
  caller pairs and 144 cases across three GNU link maps.
- Native 32-bit tests at -O0, -O2 and sanitized -O2 passed 677 fixtures,
  all signed halfword heights for each valid category and 32,769 nonpositive
  counts. Five mutations failed as expected. Native naming verified 823
  symbols. These checks do not establish live gameplay behavior.
- Only this function changed among 70 raw functions in each profile.
  Independent fitting and linking reproduced the previous object and ELF.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
