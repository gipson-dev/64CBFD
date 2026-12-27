# Game owner vector direct match

[attachOwnerEffectWithVerticalVector](../../conker/src/game/generated_179F30.c#L1041) (func_1514E31C) now matches all 123 words and seven relocations directly from IDO. This retires the last 18 scheduling guards described in [Note 4478](4478-game-owner-packet-scheduling-20261227.md).

The effect pointer lives only through packet construction and attachment. The packet data and the separate final vector stay in the outer scope. This keeps the retail 304-byte frame and vector address at SP + 0x50 while placing the two zero stores before the outgoing stack arguments. Moving the vector itself into a later block shifted it to SP + 0x4C in a rejected trial. The kind-12 call still receives (0, 0, 150), even when effect creation returns null.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_owner_packets_live` from the repository root. The test checks current raw and fitted code, relocations, guard entries, ELF and retail words. It exercises 1,280 single and 2,560 paired cases each at two helper depths for raw and linked code. The paired callback retains 14 guards.
- A temporary copy of the Note 2736 SDK32 harness used the updated source and adjusted the vector deletion control for separate assignment lines. All 28,672 cases passed at each of -O0, -O2 and -O3. All ten mutations were detected. Native helpers are modeled. Gameplay was not tested.
- The 78-function fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,897 guard rows remain across 948 Game, 56 Init and one Debugger function.
