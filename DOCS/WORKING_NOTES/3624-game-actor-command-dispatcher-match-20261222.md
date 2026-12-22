# 3624. Actor command dispatcher, 2026-12-22

`func_15065A5C` now dispatches actor actions in `conker/src/game/generated_90840.c`. The previous stub returned zero. The caller `func_1506045C` at 0x15060724 passes the actor, buttons, flags and height in registers, followed by five stack arguments. It writes the final force flag at stack offset 0x20 in the call delay slot. The dispatcher selects clips and effects, handles movement and throwing, and performs shared cleanup. The retail jump table has 66 entries and 42 distinct destinations.

## Reproducing the guarded match

The US slot starts at ROM 0x92F0C. The compiler emits 4,836 words in a 344-byte frame. The 19,348-byte slot includes one alignment word. **2,964 instructions match directly after linking. Another 1,872 depend on guarded changes.** Two additional relocation rows select `jtbl_80099880_game`. The preceding function contributes 0x30 bytes of compiler rodata, so the dispatch load must drop that addend when referencing the original table.

The Makefile compiles this owner twice and selects only the dispatcher from the `-Olimit 5000` object. Tools commit `2439585e` supplies `experiments/game_actor_command_15065a5c_schedule.py` and its JSON plan. Run the script on the postprocessed `.command.compact` object before Make removes it. It emits the 1,874 CSV rows. The retail-derived plan pairs 4,762 instructions and spells out 74 local changes. It checks the raw code, all 424 relocations and the order of 174 calls.

## Verification and limits

- The 48 helper declarations were compared with 36 C definitions and 12 assembly register and stack footprints. Structural comparison covered 1,620,938 paths including infeasible combinations. Both control-flow scans reached 4,711 positions in the switch and cleanup region. This assumes ordinary disjoint storage and modeled helper effects.
- Each 32-bit x86 run at O0 and O2 compared 5,440 cases with retail MIPS, covering command IDs 0 through 67. The comparison included return values, 44 fields, and argument words and order for the 15 helpers reached with these inputs. The test stubs helper behavior. It does not establish full gameplay equivalence or floating-point exception behavior.
- The padder rejected 79 changed expected words and one stale relocation. The generator rejected a changed instruction, duplicate relocation, altered relocation and missing relocation with both local parsers.
- The independent prediction, isolated Make and production link agreed on ELF SHA-256 `2a1715ba047657f2778b41a3183792139e8ebd436be8c03a98e5bd75210861f4`. The checks accounted for 1,455 objects, preserved 5,914 other functions and verified 189,088 protected bytes across 720 owners. The PC port and frozen Release were untouched.

The production recount reached 5,509 / 5,510 overall and 4,836 / 4,837 in Game. The remaining converted difference is `func_1504CB98`.
