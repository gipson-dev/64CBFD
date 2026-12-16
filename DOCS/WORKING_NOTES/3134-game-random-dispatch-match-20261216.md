# 3134. Random effect dispatch in func_150E7290

December 16, 2026

The 196 words at `0x150E7290` now match directly from C in [generated_113D60.c](../../conker/src/game/generated_113D60.c). The function already had a C implementation. This change adds one byte match and leaves the conversion count unchanged.

## What changed

- The exact caller `func_150A25D4` calls the dispatcher at `0x150A2628` when the selector differs from 255. The dispatcher still takes a byte index, a byte slot and a signed 32-bit context.
- After the first probability test passes, the routine copies both words of `D_80088A5C` as a single structure before the next random draw. Both paths pass the saved pair. The scale is read after the integer callbacks, which can change it.
- The positioned path draws the ID, two optional flag bits and the duration in sequence. It narrows the optional bits before combining them with 9. The alternate path reuses the second flag temporary for the ID. Keeping the remainders unsigned matters when a draw has its high bit set.
- Both paths submit sound `0x360`, forward the event and draw the duration and count for the final packet. A failed outer test skips all three submissions.

## Evidence

The full translation unit produced a 104-byte frame and 29 relocations. Five placements matched independently linked assembly. No guard rows, Makefile changes or alignment substitutions were needed. All 28 neighboring slots were unchanged. Of the 19 outgoing call sites, 18 reach byte-exact functions. The call at `0x150E74F8` reaches `func_150E76D0`, which remains unmatched.

[Dispatch tests](../../tools/tests/test_game_random_dispatch.py) exercise 168 cases at two stack alignments on both retail and unpatched compiler output. The tests visit all 196 instructions and check threshold equality, NaNs, all flag combinations, high-bit random inputs, pair mutation, late scale reads and callback order. All 20 deliberate instruction changes were detected. Five native fixtures passed at both `-O0` and `-O2`. The isolated and installed suites each passed 255 tests without skips. Both tools checks passed and 11,403 unchanged helpers and fixtures were fingerprinted again.

The ordinary production build recompiled one owner. Its map matched the private build and the entire ELF matched the independent prediction with no exclusions. The 616 changed bytes comprise 615 in the target and 1 in the symbol table for the change from 780 to 784 bytes. The other 1,454 objects and 189,088 protected data bytes across 720 owners were unchanged.

- Production ELF SHA-256 `3e90d4486ad873478052d320ff67c7c96fea0f455aabdd2c1bcc344dd99808dc`
- Private evidence archive SHA-256 `2f351c5d9af4f323dddaee2e60eef0eef91e99f53399d9d89150c70e1c8866ac`

The production recount gives **5,098 / 5,527 (92.24%)** overall and **4,425 / 4,854 (91.16%)** in Game. Init remains 492/492 and Debugger 181/181. There is zero address drift. Of the 429 remaining differences, 153 more matches would reach 5,251/5,527.

## Follow-up

Inspect the 177 words of `func_150E76D0` in the same file, including the two tag tables and four edge variants. The tests here check the arguments at its call boundary. They do not exercise its implementation.

The sampled PC-port generated source contains empty bodies for the caller, dispatcher and both effect providers. That sample does not establish which code runs in the active host build. The port, frozen Release and saves were left alone. No gameplay or hardware validation was performed.
