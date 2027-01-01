# Chapter selector initialized state

[updateChapterSelector](../../conker/src/game/generated_20AE20.c#L661)
(`func_151DF574`) needs no word guards. IDO already emits all 625 words.
The 44 previous rows changed only the symbol on HI16 and LO16 relocations.
The primary object now uses one initialized section base, D_8008FF24,
just as text-only owners can name a BSS base. No instruction, addend,
or individual relocation offset is supplied by that option. The C body
and the retail data owner are unchanged.

The [test](../../tools/tests/test_game_chapter_151df574.py) verifies the
four static bytes at offsets 0, 4, 8 and 12, their padding and the next
four roster bytes against ROM 0x2349E4 through 0x2349F7. The remaining
12 bytes are compiler padding. The roster function comes from a separate
compiler invocation and retains its own bindings. The test independently
relocates the raw function to retail, checks all 115 relocation sites,
rejects a base expression with an added offset and requires an empty
ledger for this function. Replacing the statics with an external struct
or separate externs changed the instruction stream and was rejected.

The replay compares 1,024 cases against retail and checks native builds
at -O0, -O2 and -O3. Suppressing the scene store is a negative control.
The harness models menu helpers and does not verify live rendering.
The team setup and relocation tests also passed.

The fitted object and private link match the baseline. Targeted production
Make preserved all 1,475 object hashes, ELF, map, code image and progress.
All 5,919 converted functions match. The complete 67,108,864-byte US ROM
matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game now has 60,692 rows across 720 functions. Overall, 67,038 rows remain
across 764 functions. Guard-free C reaches 5,155 / 5,919 (87.09%).

The ground scatter screen from [Note 5353](5353-scheduling-follow-up-20270101.md)
also ran. The control differed at +0x2A4 and +0x2A8. None of 1,536 variants
of the saved style pointer, sentinel comparison or block boundaries improved
the two-word schedule. No ground scatter change was installed.
