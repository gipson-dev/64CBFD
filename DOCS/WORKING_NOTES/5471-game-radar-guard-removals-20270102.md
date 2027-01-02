# Radar register allocation - 2027-01-02

[drawRadarViewports](../../conker/src/game_BC510.c#L1372) separates spectator
selection from the initial focus assignment. IDO folds the jump to the next
statement and uses retail f20 and f22 for the six affected instructions.
A label alone also worked in IDO but failed the native unused-label check.
No warning was suppressed. The raw 855-word body now agrees at 671
positions after relocation, up from 665. The 71 remaining guard rows
include a moved word, so positional differences exceed the guard count.

The [radar test](../../tools/tests/test_game_radar_15093b58.py) now uses
the current direct C compile command. The two caller sites, three trailing
padding words and full slot still match. The 96 scenarios cover 837 raw
instruction positions. Native O0 and O2 each matched all 194,788 reference
bytes. Texture, floor and trigonometric helpers are modeled. Live graphics
were outside the test. See [Note 3606](3606-game-radar-display-list-match-20261221.md).

## Exact removal screen

The [ranking](5471-game-radar-guard-removals-20270102.csv) starts from
7b7e27748. It covers 510 func_ groups with known primary compile commands
and at most 100 guard rows. It scored 15,907 variants across 375 controls
whose fitted bodies and relocations matched the installed objects. The
remaining 135 groups have no score. The private screen sampled at most
72 variants per group with seed 99, varying local declarations, literal
types, comparisons, assignments and block boundaries. Edits were speculative.

To check a full-file trial against the original ledger, run
`python3 -B scripts/screen-ido-passes.py --check-removals CONTROL TRIAL LEDGER FUNCTION`.
Both inputs are raw relocatable objects. The checker verifies the control
and requires the trial to reproduce its fitted body with only the reported
rows removed. It rejects changes outside those offsets and retains
insertions and omissions. It checks neither source semantics nor neighbors.

All four positive results survived separate full-file compiles. Only the
radar change was installed. Next check the 0/1 gate in func_1515FDA0 at
0xE4 and the queue comparison in func_151B65D4 at 0x278. The signed mask
trial in func_15104A80 at 0x78 needs a range check or an unsigned rewrite.
No other group earned matching credit.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
