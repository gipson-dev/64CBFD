# Game grid channel - 2026-12-28

[updateObjectGridChannels](../../conker/src/game_16DC80.c#L247)
(func_151412BC) now matches 59 of 96 words directly. The outer loop
initializes the row cursor in its header and checks the end address after
advancing by 0x1A0. The inner loop visits four buckets per row. IDO
now emits the seven low address calculations in retail order at words
12 through 18. Six guards disappear. Word 18 still needs a register
change. All 14 relocation offsets and targets now match directly.

The remaining 37 guards apply only the two closed register cycles
described in [Note 1053](1053-game-grid-channel-updater-match-20261006.md).
The frame stays at 24 bytes. All 15 neighboring bodies and their
relative relocations are unchanged.

## Verification

The [installed verifier](../../scripts/verify-grid-channel.py) checks
the register mapping, the complete slot and the call from func_1501878C.
The caller overwrites v0 after the delay slot. Raw code leaves the row
end address there while fitted and retail code leave the bucket count.

Each stream passed 1,728 guest cases with ordered memory traces, plus
signed-bound and byte-wrap tests. At bound 255 the byte counter wraps
and repeats, as in retail. The native O2 fixture ran 864 valid cases
against the installed C body, including aliased grid and bound storage.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 847 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
