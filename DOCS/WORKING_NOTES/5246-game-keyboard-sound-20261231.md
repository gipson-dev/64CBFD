# Cheat keyboard sound selection - 2026-12-31

[updateAndDrawCheatKeyboard](../../conker/src/game/generated_215960.c#L2108)
(func_151EE184) finishes the accepted cheat sound ID before reloading
the input buffer. The explicit block boundary emits no extra branch.
Words 256 through 258 now match directly, including both relocations
for D_800E0C7C. IDO emits 651 of 665 words directly, up from 648.
The 14 remaining guards cover the menu pointer, argument setup,
branch delay scheduling and input character register selection.

## Verification

- The 208-byte frame and 107 relocation sites were retained. All 26
  neighboring definitions, data, read-only data and the fitted object
  matched. The only changes in the compact function were the three
  scheduled words and their relocation positions.
- [The keyboard test](../../tools/tests/test_game_keyboard_151ee184.py)
  checks the raw words with unresolved addresses, relocation targets,
  the resolved span against retail, the guard ledger, caller and ELF.
  All 512 raw guest cases matched retail. The changed repeat threshold
  was detected. Native traces matched at -O0 and -O2 for all 512 cases.
  Helpers are modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,845 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,489 modifying
guards and 2,704 checks. No assembly classification changed.
