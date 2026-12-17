# 3192. Actor motion sound callback

On 2026-12-17, `func_151BB0E0` in `conker/src/game/generated_1E73B0.c` replaced a zero-return placeholder. The 335-word slot starts at ROM offset `0x1E8590` and ends immediately before `func_151BB61C`. The owner now has 55 of 57 byte-exact slots.

## How the callback works

`func_151BB044` registers the callback with `func_1000FA64` for sound `0x4A7`. The Init dispatcher `func_10011624` passes the record and six pointers through the indirect call at `0x1001187C`. Its nonzero return path retires the record. A live sound with nonzero volume and no stop flag returns zero. The branch at word 309 skips cleanup and reaches the same return as a stopped sound.

The callback copies the actor position into the sound record and compares motion against the previous mode. It can submit a one-shot sound or replace the current loop. The state at offset `0x1C` packs the mode, fade direction, gain and delay. The routine scales volume using unsigned arithmetic and derives pitch in cents from speed and the actor field at `0xB8`. The meaning of that field beyond this calculation remains open.

## Verification

- IDO emitted 335 words with a 96-byte frame. 303 words match directly. The 32 checked adjustments exchange the mode and next sound registers and reorder two independent spills and reloads. The branch targets, return paths and 14 relocation sites match directly. No words were inserted or omitted.
- The registration and dispatcher match their complete retail slots. All eight direct calls resolve to six exact providers. Five paired GNU links agreed, and all 56 neighboring functions retained their payloads.
- A MIPS simulator compared 2,048 cases against retail using modeled helper calls. The raw candidate and original agreed on memory accesses, call arguments and returns across 330 of 335 instruction positions. The earlier incorrect keep-alive return failed 355 cases. Native 32-bit C passed the same inputs at `-O0`, `-O2` and `-O3`. All five native mutations were detected. These tests do not establish audible playback.
- The isolated Make build, reference assembly link, independently predicted image and production ELF agreed. The image changed by 962 bytes, including 960 code bytes and 2 symbol metadata bytes. All 1,454 other objects stayed identical and 189,088 protected bytes were exact.
- Both test runs passed 453 tests, including three in `tools/tests/test_game_motion_sound.py`. The sibling check covered 11,473 shared files. The host port, Release artifacts and saves were left untouched.

The production ELF SHA-256 is `298424c84171ab4eb7e59280964789b0431108d88709f88644353f0ca243ca85`. The private evidence archive SHA-256 is `a73cc219960b09889f28bf5042814a0012c8e6ac6ba457d76e038f732dba5241`.

## Progress

Total exact C reached **5,156 / 5,527 (93.29%)** and Game reached **4,483 / 4,854 (92.36%)**. Init remains 492 / 492 and Debugger remains 181 / 181. There are 371 differences and zero address drifts. At this denominator, 95 more matches reach 5,251.

Next investigate `func_151BB61C`, including the unmatched provider `func_150AC9C0`. Neither receives credit here.
