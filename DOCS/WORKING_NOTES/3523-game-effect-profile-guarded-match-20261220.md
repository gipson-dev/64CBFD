# Effect profile constructor

`func_150DBD70` replaces the zero-return placeholder in `conker/src/game/generated_108E90.c`. The two calls in 90840.s pass selectors 5 and 0. The wrapper `func_150DDF88` reads the byte at owner + 0x28. Its updated one-argument call still emits all nine original words. The constructor takes the low byte of a0 and returns the allocated actor or NULL.

Selectors 0 and 5 share the first profile. Selectors 1 through 4 query resource 6 and select a height of 498 or -37 from its halfword at +0x84. The function passes a 28-byte request to `func_15147A80` and copies 284 bytes to the allocated payload. The guest comparison includes the original uninitialized gaps using identical seeded stack contents. Field names based on offsets mark unresolved meanings.

## Compiler and linker

The owner-specific Make rule binds compact .rodata to `jtbl_800A0C40_game`. All six switch target offsets and 152 bytes of following float constants match. The 384-byte frame matches. IDO emits 505 words, with 416 identical at the same offsets and a further 35 identical after accounting for the single-word shift. The 54 guarded sites cover 49 independent constant and packet-store scheduling differences, three branch displacements, and the final store and branch. The padder moves the last store before the branch and inserts the duplicate type-5 load in its delay slot. The load is also present at the other entry to the shared setup. The linked slot matches all 506 words. A natural compiler match remains open.

## Verification

Tools `50ad4c48` adds two probes. Run `python3 -B tools/tests/game_effect_profile_150dbd70_native.py /tmp/profile.bin` with IDO and 32-bit capable GCC, then `python3 -B tools/tests/game_effect_profile_150dbd70_guest.py /tmp/profile.bin` with Unicorn. Each native optimization level (-O0 and -O2) passed 1,536 cases. The guest probe compared 3,072 paired direct and wrapper calls, including all 256 selector bytes, three resource outcomes and both allocation outcomes. It detected a changed allocation size. Helpers are simulated. In-game behavior has not been verified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `a7527ad7ae05bde6e0ff6f84e59bb22d5633787604fa163cc1b1f4ef16a14cf4`. All 11 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
