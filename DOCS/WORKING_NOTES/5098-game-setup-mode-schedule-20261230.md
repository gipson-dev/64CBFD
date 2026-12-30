# Game object setup scheduling

[applyObjectSetupMode](../../conker/src/game/generated_AEB40.c#L740)
(`func_15083384`) sets flags according to the supplied mode and optionally
requests an animation. A folded jump after the flag clear for modes 31
and 32 keeps the store before the shared exit branch. IDO emits all
121 words, including the duplicated delay-slot load. Ten guards from
[Note 2837](2837-game-object-setup-mode-match-20261202.md) are gone.

The only difference is the low half of the table address at offset
0x28. The 17-entry impact switch described in
[Note 3883](3883-game-trace-impact-20261223.md) moves the raw setup
table from 0x124 to 0x168 in the compiler pool. The retained guard
restores the retail offset relative to D_8009CC30. All 30 table
targets agree with the linked table at 0x8009CD54 after rebasing.

Run `python3 -B scripts/verify-state-selector.py`. The
[verifier](../../scripts/verify-state-selector.py) checks the raw
setup routine, the one allowed guard, the table destinations and
the retail slot. The adjacent selector passed 1,998 guest cases and
its native tests. A separate private replay compared raw and retail
setup behavior in 950 MIPS cases. The SDK fixture ran 2,000 cases
each at -O0, -O2 and -O3 and rejected eight mutations.

All 30 neighboring routines retained their raw bytes and bindings.
The private and production links reproduced the baseline ELF. All
1,475 production object hashes, the map, binary and progress CSV
remained unchanged. All 5,919 linked matches remain exact. The
67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
