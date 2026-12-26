# Scene initialization after record callbacks

[Note 3439](3439-game-scene-initialization-match-20261219.md) recovered `func_15007B3C` (`initializeRequestedScene`). The record dispatcher in game_40490.c returns void. Declaring `void func_15013000(void)` in game_34F20.c lets IDO use v0 for the saved selection after the call. The load, branch and argument decrement at offsets +0x540, +0x548 and +0x554 now match directly. The other five functions and all raw relocations stayed fixed.

The 426-word routine now emits 377 matching words directly. All 49 remaining differences are guarded. Independently padding and assembling the candidate reproduced the complete production object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV.

Run `python3 -B scripts/verify-game-scene-selection.py` with Unicorn available. It checks the linked scene initializer across 132 scene and selection combinations. The eight-word block at 0x15008074 passes 1,024 guest cases with caller-saved registers overwritten by modeled helpers. Native SDK32 tests exercise the corresponding C statements across 65,792 cases each at -O0, -O2 and -O3 with UBSan. Omitting the decrement failed at each level. Live scene loading was not tested.

Existing duplicate Make recipe and unrelated pointer conversion warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,468 guard rows remain across 1,213 functions, including 1,152 Game, 59 Init and two Debugger routines.
