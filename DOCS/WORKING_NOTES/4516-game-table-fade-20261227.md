# Game table fade callback

[updateTableFadeRecord](../../conker/src/game/generated_19A8B0.c#L681) (`func_1516F024`) now emits all 103 words and 16 relocation sites directly. The 27 guards from [Note 1404](1404-table-fade-callback-frame-restoration-and-guarded-match-20261015.md) are retired. The callback keeps its 104-byte frame and slot 2 in the original dispatch table.

The two locals now point to the intensity byte and global step. This keeps the table snapshots in their original stack locations and lets IDO reuse the extent register. The full fade value controls completion before movement. After movement, the callback reads the current step and signed extent while continuing to use the original growth and scale snapshots. The four tables each contain eleven entries. Unsigned arithmetic preserves the original wrapping behavior.

## Verification

- Run `python3 -B scripts/verify-table-fade.py` after building. It checks the fresh IDO body and relocation bindings against production, the bound bytes against the ELF and US reference at ROM offset 0x19C4D4, and the dispatch entry at 0x231668.
- Private and installed runs each compared 8,352 guest cases across both stack alignments. All 102 reachable words ran. The unreachable store at offset 0x130 was checked statically. All 232 injected memory faults produced identical states. The four connected movement and scaling helpers passed 264 paired cases. Of 28 synthetic alias cases, 26 completed and two produced matching unmapped reads.
- Native 32-bit tests passed 270,336 cases each at -O0 and -O2 across indices 0 through 10. All eight negative controls failed as intended. Synthetic aliases are guest-only checks. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,066 guard rows remain across 1,003 Game, 57 Init and one Debugger function.
