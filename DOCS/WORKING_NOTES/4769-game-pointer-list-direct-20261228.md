# Game pointer-list validator direct match - 2026-12-28

[validatePointerListsAndPublishValues](../../conker/src/game/generated_13D350.c#L1693)
(func_15114F44) now matches all 89 words and 17 relocation sites directly.
Keeping the count initialization on the loop header line restores four setup
instructions. Indexing three words per record gives IDO the retail empty-list
branch and delay slot. The loop still reloads the count after the syscall
helper if execution resumes. This retires all seven guards from
[Note 2413](2413-game-pointer-list-validator-match-20261114.md).

## Verification

The installed tools test requires zero rows, equal raw and fitted bytes and
relocations, and exact retail words after binding. Guest tests cover 4,400
cases per stream, including syscall boundaries and simulated returns.
The caller window is synthetic. Native checks cover 1,760 cases for each of
three optimization levels with strict aliasing enabled and disabled.
Run the tests after linking finishes. A concurrent run read an empty ELF
during replacement. Both installed tests passed after the build completed.

Only the validator changed among 34 raw definitions. The fitted object and
independently linked ELF are identical to the baseline. All 1,475 production
objects, 20,292 symbols, 837 native aliases, 132 retained assembly entries
and 5,919 linked matches passed verification. The complete 67,108,864-byte
US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
