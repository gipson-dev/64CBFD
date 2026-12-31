# Menu slot selection ? 2026-12-31

[listOrInsertAvailableMenuSlots](../../conker/src/game/generated_20AE20.c#L1681)
(func_151E24F0) lists available slots when given an output buffer. With a
null buffer it inserts slots into the menu tables. Clearing the four taken
flags with a do-while loop recovers words 4?7, 12 and 15 directly. The
guard count falls from 102 to 96. The separate HI16 and LO16 bindings
for D_8008FE48 remain intact. One of the remaining rows only changes a
relocation. No other routine's guards changed.

## Verification

- The primary IDO build kept 209 words, a 64-byte frame, 32 relocations
  and 57 unchanged neighbors. The secondary no-unroll build grew its unused
  copy by one word. All 11 shifted jump-table entries still target the same
  instructions in func_151E565C. The selected function func_151E1744
  remained unchanged. The final object matched the baseline byte for byte.
- Tools commit 081f18df extends test_game_menu_slots to check the raw
  compiler output before guards. All four tests passed, including checks
  on the three caller sites. The 232 fixtures passed on native builds with
  the new alias at -O0, -O2 and -O3.
- An additional local comparison exercised both raw and retail instructions
  against the model for all 625 four-slot tuples over -1 through 3, 16
  controller masks and both output modes. All 20,000 cases passed with
  menu type 8 enabled. No live gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 converted functions match without address drift.
  Guard counts, native names, Debugger float and assembly retention passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game retains 59,048 modifying guards and 2,673 checks. The project retains
65,692 modifying guards and 2,704 checks. Assembly classifications are unchanged.
