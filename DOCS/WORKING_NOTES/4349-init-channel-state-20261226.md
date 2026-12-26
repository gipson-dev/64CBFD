# Init audio channel state

[Note 612](612-init-channel-state-initializer-match-20260930.md) covers the reconstruction of func_1000E934. Its native name is initializeAudioChannelState. The US game image calls it at ROM offsets 0x2D51C and 0x20B0A4. It fills two 16-entry tables per player, stops the player, clears its root and three state words, then clears the record table and sets all twelve sentinels.

Declaring state80 before state90 puts the saved D_80041880 cursor at sp+0x44. IDO now emits the retail store and reload at +0xB0 and +0xB4 around func_10008F24. The frame remains 112 bytes. All 22 relocation sites and all 49 neighboring functions stayed unchanged. These two instructions were the only changes in the raw text. The initializer still requires 27 of its original 29 guards for instruction ordering.

Run `python3 -B scripts/verify-init-channel-state.py` in the configured Linux build environment. Five paired raw and retail MIPS cases compared the table contents before every stop and clear, including the surrounding bytes. The stop hook clobbered a1 to test the reload. Native 32-bit tests at -O0, -O2 and -O3 rejected wrong state clears, table values and sentinel indices. The native fixture models the adjacent D_80041E58 symbol as the end of the record array. The helper calls are modeled. No live audio or hardware test.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and unrelated pointer conversion warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,219 guard rows remain across 1,191 functions, including 1,132 Game, 58 Init and one Debugger function.
