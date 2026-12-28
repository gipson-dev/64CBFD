# Game audio script command dispatcher - 2026-12-27

[dispatchAudioScriptCommand](../../conker/src/game/generated_CBAF0.c#L50) (func_1509E730) now emits all 92 retail words directly. Placing the default label first and branching explicitly to the existing zero return makes IDO lay out commands in the order 0, 2, 5, 1, 3, 4, 6. This removes all 80 word guards from the [original recovery](2603-game-audio-command-dispatch-guarded-byte-match-20261121.md). The compiler flags and packet handling stay unchanged.

## Verification

Run [verify-audio-script-command.py](../../scripts/verify-audio-script-command.py) in the project WSL environment.

- A fresh compile reproduced the 368-byte slot and 17 relocation sites after resolving the local table name. The seven table destinations at ROM 0x243E90 point to byte offsets 56, 128, 80, 148, 220, 104 and 300. The linked code, table, callback pointer array and both caller windows match the US image.
- The guest oracle checked 7,446 cases. The varargs and interpreter windows each passed 432 cases per stream using retail, direct and linked code. This covers the indirect calls and return tails, not the entire callers.
- The native SDK32 harness ran 13,440 cases at each of -O0, -O2 and -O3 and detected six mutations. The archived harness checks its own historical installation status separately. Its source hash has changed. Helpers were modeled and no gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,465 to 83,385 rows across 980 guarded functions (924 Game, 55 Init and one Debugger). Functions without guards rise to 4,322 of 5,246 Game (82.39%) and 4,939 of 5,919 overall (83.44%).
