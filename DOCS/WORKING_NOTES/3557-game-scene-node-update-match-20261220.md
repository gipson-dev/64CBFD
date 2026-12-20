# Two-pass scene node update

The [private draft](3556-game-scene-node-update-study-20261220.md) now replaces the zero-return stub in generated_5D2C0.c. The update walks roots before dependent nodes, saves the next link before removal, builds joint and attachment transforms, and filters node lifetimes. The caller in generated_58F80.c declares a void function with no arguments. Its padded object is byte-identical to the previous one.

## Compiler and schedule

The unguarded owner emits 416 instructions with the retail 720-byte frame. After relocation, 135 instructions match at the same positions. Tools `2f01f069` models the schedule independently from raw IDO output. It caches the matrix pointers in s4 and s5, changes their spill locations, shares the attachment test, reschedules conversion and publication, and recovers the signed loop limit. The 148 guard rows include five insertions and two omissions. The final 419 words match retail. The distinction between direct and guarded matching matters because instruction positions shift.

## Callers and tests

Run `python3 -B -m unittest -v tools.tests.test_game_scene_node_update_15030468` with Unicorn, 32-bit GCC support and the production build inputs. The test finds a single direct Game call at 0x1502C164. The table at 0x800841C0 contains 24 populated slots. Slots 2, 15 and 20 each have an existing C declaration with one scalar argument. The actual guest caller tail and those three retail callbacks passed 36 cases per implementation. This confirms register use on MIPS. It does not establish C function pointer compatibility for a native port.

All 512 controlled guest comparisons passed. The 32-bit native trace matched 246,200 bytes of helper arguments, node state and matrices at each of -O0 and -O2. Four guest mutations and four native mutations were detected. The matrix helper stand-ins check data passed between calls. Gameplay and live rendering remain untested.

The independent image prediction, isolated Make and production agree at ELF SHA-256 `9d83909a3dbf4e02449a490ccfdf501cd2283c1e06a891f7c487ddf8576e4ed4`. All 39 neighboring functions, 5,925 other linked functions, 1,454 other objects and 189,088 protected bytes were preserved. The separate host recompilation was left unchanged.
