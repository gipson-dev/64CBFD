# Direct Game path steering match

The existing steerActorAlongPath alias identifies func_150611E8. The caller in game_83300.c passes the actor and path index. The guard on count ensures at least three points before comparing nearest with count - 1. This equivalent endpoint test recovers the retail branch operand order. The strict distance comparisons keep the first closest point and prefer the forward segment on a neighbor tie.

Compiling src/game/path_steering.c separately places 0.0025f at offset zero. Make checks its bytes and the relocation pair at offsets 848 and 852 before binding it to D_8009968C. Native builds read the mapped variable. All 253 words now match directly, with 12 relocation sites and no remaining instruction guards. This removes the 18 guards left after Note 4393.

## Behavioral checks

Run python3 -B scripts/verify-game-path-steering.py under WSL. The call and delay slot at 0x15059584 matched retail. Retail, raw and linked streams each passed 514 cases. Words 207 through 209 in the unsigned conversion path were not executed with 16-bit speeds. The native tools.tests.test_game_path_steering fixture matched the 512-case guest digest at -O0, -O2 and -O3.

The shared owner also contains actor defaults. scripts/verify-game-object-defaults.py passed 778 guest cases per body, 16 parent cases and 80 caller windows per body, plus 776 native cases at each optimization level. No live gameplay was tested.

## Production checks

The private and production padded objects matched the original object byte for byte. The combined independent link and production ELF matched the baseline byte for byte. All 1,475 production object hashes, the map, decompressed image and progress CSV remained unchanged. Existing duplicate Make recipes and unrelated pointer warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,489 remaining guards cover 1,097 Game, 57 Init and one Debugger function.
