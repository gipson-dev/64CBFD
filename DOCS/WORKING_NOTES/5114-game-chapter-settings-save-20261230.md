# Chapter settings save and title menu tables

[saveSelectedChapterSettings](../../conker/src/game/chapter_settings_save.c#L8)
(`func_151E2404`) copies the active settings into a ten-byte chapter record
and submits it. The unchanged C body now compiles separately. IDO emits all
59 words and 11 relocations with its own switch table at offset zero.

The main unit now binds its two title switches directly to
`jtbl_800AB960_game`, removing four guards from `func_151DE8F0`.
The save routine uses `jtbl_800AB9BC` directly. Previously its load needed
a guard to change the compiler offset from 0x58 to 0x28 relative to
`jtbl_800AB994`. Moving the ten entries also shifts the following switch in
`func_151E565C` from 0x80 to 0x58. Its existing guard now checks that input
and retains the same output.

Run `python3 -B scripts/verify-chapter-settings-save.py` after building the
US version. The check compares the compiler output, linked code and retail
bytes, all ten table targets and their relocations, and the single direct
caller. The guest replay covered all 59 words in 28 cases. Native tests ran
168 cases per variant with seven negative controls under UBSan at -O0,
-O2 and -O3.

The only changed production object was generated_20AE20.c.o. Its text changed
at one load addend and the corresponding HI16/LO16 pair now names the save
table. All 1,474 other object hashes, the ELF, map, binary and progress CSV
were unchanged. All 5,919 converted functions match with zero drift.
The 67,108,864-byte US ROM passed SHA-1 verification against
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
