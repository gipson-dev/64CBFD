# Game payload copy scheduling

`func_151407D0` (`createActorWithPayload`) now assigns the selector byte at payload + 0x59 before clearing the separate word at +0x44. This lets IDO load the signed selector immediately after memcpy and reload the saved allocation before clearing the word. The emitted stores still clear the word before publishing the selector. Both operations precede the live counter increment. The ten-argument interface and 64-byte frame from [Note 1052](1052-game-payload-copy-wrapper-match-20261006.md) are unchanged. The current ELF contains 20 direct calls from ten functions.

Words 35 through 37 now match directly. IDO emits 46 of 53 words without guards. Seven guards remain for the success and failure branches, their delay slots and the counter HI16 relocation. All four relocations and all 212 bytes of the padded function match the baseline. All 15 other functions in the owner retained their bytes and relocations.

Run `python3 -B -m unittest -v tools.tests.test_game_payload_copy_wrapper_match` from the repo root under WSL. All nine tests passed with tools b08434d9. The suite checks 5,376 guest cases covering all 53 words, 65,536 byte pairs, constructor and copy behavior, aliasing, failure cases, native behavior and ten negative mutations. The original compiler profile controls remain separate from the production candidate. No live gameplay was exercised.

The independent and production links reproduced the baseline ELF byte for byte. All 1,475 production object hashes, the map, decompressed image and progress CSV stayed unchanged. IDO still reports an existing sqrtf intrinsic warning. All 5,919 linked functions match without drift and 132 retained assembly slots passed audit. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,601 guards remain across 1,163 functions, including 1,105 Game, 57 Init and one Debugger function.
