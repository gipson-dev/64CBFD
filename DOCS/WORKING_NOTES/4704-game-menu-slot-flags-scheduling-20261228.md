# Game menu slot flags - 2026-12-28

[markMenuResourceSlots](../../conker/src/game/generated_E4070.c#L99) (func_150B6D34) handles command 2 from func_150B6BC0. It sets the word at offset 0x20 in each occupied slot 5 through 7 and returns the menu to state 3. Indexing from the table base restores the register assignment and branch delay load, eliminating all nine guards.

The existing no-unroll profile emits 17 words. IDO expresses the loop bound as D_800D9898 + 12, equal to D_800D98A4. The padder retains the original order of the six relocations. All other functions in this object kept their text and bindings.

[Verification](../../scripts/verify-menu-slot-flags.py) compares the raw and fitted payloads against the retail words at 0xE41E4 after linking. All 64 combinations of null and three distinct pointers passed directly and through the linked dispatcher. Native SDK32 builds passed the same 64 combinations at -O0, -O2 and -O3 with UBSan. Moving the slot range or changing the idle state failed as expected. The extended native symbol probe verified the alias with existing missing-return diagnostics in unrelated functions treated as warnings for this probe only.

Compared with 428d3e4de only generated_E4070.c.o changed among 1,475 production objects. The menu burst pool check passed. Both links preserved the entire ELF including 20,292 symbols. The map, binary and progress CSV stayed identical. The 132 retained assembly entries passed inventory checks. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
