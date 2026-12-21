# 3622. Actor script commands, 2026-12-21

`func_15097A8C` in `conker/src/game/generated_C4DC0.c` implements the type-2 command handler. The indirect caller `func_1509BFB0` selects `D_800884D4[1]` at 0x800884D8 (ROM 0x22CF98). The low twelve bits select the actor. The command is the second argument and the variable operands start at `args[2]`. A failed actor lookup or unknown command returns zero. Supported commands return one, including the two empty entries.

## Source and layout

- The US function spans 8,584 bytes at ROM 0xC4F3C. The C body handles 142 command entries and a six-entry nested switch. It preserves the 296-byte stack frame, the 0x32C actor stride, quarter-turn angle adjustment and script operand writes during angle sorting.
- IDO emitted 2,144 words. The five inline floating-point literals restore the read-only section layout. The object now uses `jtbl_8009DF50_game` as the base. The second command table and both neighboring query tables retain their retail addresses.
- Tools commit `82732c59` adds `experiments/game_actor_command_15097a8c_schedule.py`. Run it with the compact IDO object and US project ELF to reproduce all 345 ledger rows. The rules account for two missing COP1 issue slots, branch displacements, a shared return and register allocation. After provisional slot and branch alignment 1,907 of 2,146 words matched. The final guarded link matches all 2,146. This recovery uses the project's guarded matching convention.

## Validation

- The verifier checks the switch targets, calls, branch-delay paths, ordered stores and return values. It assumes ordinary game memory, distinct stack, command and actor storage, valid pointers and masked FP exceptions. Both paths reach 2,126 instruction positions. The one changed unreachable word duplicates its reachable branch-likely load. All 24 deliberately modified instruction tests were rejected.
- The provisional linked candidate passed 1,450 baseline and 5,220 varied MIPS cases with controlled helpers. The tests covered all 79 call sites and 49 helper targets. Native 32-bit tests with undefined-behavior traps matched all 19,307 recorded words in 1,450 cases at each of -O0 and -O2. These tests do not establish live gameplay behavior.
- All 6,664 bytes outside the target in its owner were preserved, including the entire 6,276-byte query routine. The independent prediction, isolated Make build and production ELF agree at SHA-256 `4d3b37948a1f139180ffa2bf95397f8715d2e3b8553c9ec7fe0594ba1ad7d9e4`. All 1,455 objects were checked. The other 5,914 functions and 189,088 protected bytes across 720 owners were preserved.
- The recount reached 5,507 / 5,510 overall and 4,834 / 4,837 in Game. The next shortest difference is `func_150265CC`. No port or Release files changed.
