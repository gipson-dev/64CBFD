# 3106. Game actor contact effect, 2026-12-15

`func_150D85AC` in `generated_105760.c` now matches the 192-word US slot at `0x150D85AC` through `0x150D88AB` with 36 scheduling guards. The former three-word placeholder and padding differed at 189 positions. The converted function count is unchanged.

## Behavior and interface

`func_1507D754` dispatches actor kinds `0x3A` and `0x3D` to the call at `0x1507D820`. The delay slot passes the actor from `s0`, and the caller discards the result. The C function takes a height-query actor pointer and returns void. The actor and result layouts follow the provider in `generated_71820.c`.

The routine snapshots X, stored height and Z before setup. It probes from 100 units above the stored height to 200 below. A successful probe with flag bit zero set replaces the position with the probe coordinates and surface height. This path samples a float and draws two integers for the surface effect. Both paths draw another integer, call the point helper and use the resulting position for the 108-byte emission packet. The packet raises Y by 35 units and leaves four reserved bytes alone.

## Evidence

- IDO emits the full 192 words with the retail 240-byte frame. 156 positions match directly. The 36 guarded positions reorder existing instructions in three groups. Dependency checks covered all 49 reversed pairs. All nine call instructions stayed at their original addresses. Four relocation-bearing instructions moved with their bindings.
- Both object padders reproduced the target and preserved eight neighboring functions. They rejected 14 stale word or relocation inputs in total. Fifteen GNU links at five placements checked the 17 relocation sites. The complete caller and all seven providers match retail.
- `tools/tests/test_game_contact_effect.py` compares native C with the original MIPS instructions across 120 cases. The fixture intercepts the helpers and checks the call order, probe bounds, unsigned remainders, point mutations and all 44 initialized packet fields. It also checks the caller table, linked bytes and four floating-point constants.
- The isolated and installed suites each passed 146 tests and detected all 14 deliberate changes. Tool checks passed in both namespaces. The audit rechecked 11,375 shared files.
- One production compile produced the independently predicted ELF. The reference link agrees across the complete file. The 701 changed bytes comprise 593 bytes in the target, 49 in the symbol table and 59 in the string table. The other 1,454 objects and 5,947 named functions stayed fixed. The next dry run required zero compiles.
- Production ELF SHA-256 is `4dfaefa81d557b0d207b4b5499753169a002f9b5d377f8f80311c3ab98d714e0`. The private qualification archive SHA-256 is `ac32611db11ca73b0084e3e29b00b515376bdaba7c4c3f7cb9a4d779b066eaca`.

The production recount is **5,068 / 5,527 (91.70%)** overall and **4,395 / 4,854 (90.54%)** in Game. Address drift is zero. Of the 459 remaining differences, **183** more matches reach 5,251.

The sampled PC output contains empty bodies for the target, caller and seven helpers. Its use by the active host build remains unverified. No host files, Release builds or saves changed. These checks cover code and simulated calls. Gameplay and hardware behavior remain untested.

## Open work

Check `func_15198D88` in `generated_1C2C60.c`. It differs at 192 of 201 positions. Its caller `func_15196B4C` and the four providers behind its twelve outgoing calls match retail. The N467 renderer experiment for `func_15043384` remains private and uncredited.
