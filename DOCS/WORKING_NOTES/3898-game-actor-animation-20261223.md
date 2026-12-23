# Actor animation selection

func_1505E650 in game_83300.c uses the existing seven-argument declaration. The actor and unsigned animation number arrive in a0 and a1. The rate and blend arrive as float bits in a2 and a3. The frame, limit and flag follow on the stack.

The filter can run after the original actor ID has been saved. Retail validates the current ID and count but uses the saved ID to load the entry table and check its count. A missing table or selected component at least 30000 resets animation state through func_1505DFDC. Component 999 at the head or selected entry suppresses dispatch. With actor byte 0x2FF clear, func_1505E0C4 receives zero blend.

## Verification

- The Game scan found 82 direct calls from 58 functions across 15 owners. The decompressed image had no aligned pointer literal. Each call and its delay slot ran with prepared inputs in 22 scenarios, including an ID change during filtering, missing state, zero counts, index bounds, sentinels and blend control.
- Retail, raw and padded MIPS agreed in all 1,804 cases on the actor fixture, filter and reset calls and dispatch arguments. The three helpers were intercepted. Native 32-bit -O0 and -O2 runs matched the retail traces and detected mutations of the component threshold, blend and saved-ID count check. These tests do not exercise the host title sequence or gameplay.
- IDO emits 95 words with a 72-byte frame and 12 relocations. Sixteen guarded words restore register choices and one entry address addition operand order. A stale expected word failed closed. The guard total is 94,362.
- All 1,475 production objects, ELF, map, decompressed image and 189,088 protected data bytes remained identical. Only this slot changed language. All 5,844 converted functions match. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Of 541 original slots, 207 remain in assembly totaling 168,472 bytes. The inventory flags 71 frames for review.
