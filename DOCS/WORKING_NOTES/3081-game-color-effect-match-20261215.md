# 3081. Color effect allocation and motion initialization

15 December 2026

## What changed

`func_150CCEB0` in [generated_FA360.c](../../conker/src/game/generated_FA360.c) now creates a color effect from a 56-byte packet. Its only direct Game caller, [func_15152874](../../conker/src/game/generated_17CAF0.c), passes that packet and two bytes at `0x15152A78`. The caller now declares the pointer return and groups direction and size like the callee. It ignores the result. The caller’s complete padded object remained identical.

The routine draws ten random values in order. It fills a request at stack offset `0x74` and a motion record at `0x34`. It passes the request to `func_1513D524`. When allocation succeeds, it copies 64 bytes to the new effect at offset `0x110` and returns the original effect pointer. Failure returns null without copying. The reserved bytes in the descriptor and the four-byte gap in the motion block retain their previous stack contents. Field names describe observed uses. Some field meanings remain unknown.

## Verification

- The US ROM range `[0xFA360, 0xFA62C)` covers all 179 words at `[0x150CCEB0, 0x150CD17C)`. The normal IDO 5.3 profile produced a 208-byte frame and all 42 relocation sites directly. Both padders agreed. Fifteen GNU links across five placements verified the C, assembly and reference payloads. The guard ledger and build profile stayed fixed.
- The reference link, predicted image and ordinary production Make output matched. The 743 changed bytes comprise 585 in the target and 158 in ELF metadata. The symbol table accounts for 62 bytes and the string table for 96. The target grew from 12 to 716 bytes. Eighteen symbols changed position with their definitions intact. All eight image mutations were detected. No ranges were excluded.
- The four neighbors, 1,454 other objects, and 189,088 protected data bytes across 720 owners stayed fixed. Production rebuilt the owner and caller, then a second dry run scheduled zero compiles.
- [The focused test](../../tools/tests/test_game_color_effect.py) compares retail MIPS and native 32-bit C with controlled random draws, synthetic constants and allocation hooks. All 160 cases together reached all 179 instructions. The native checks compare initialized fields and the copy arguments. Only the guest checks the reserved bytes. Both runs passed 57 focused tests and 12 mutation checks each. Both tools checks passed and 11,351 prior helper and fixture fingerprints were verified.
- The sampled PC port output has empty entries for the callee and caller. Its relationship to the active host build remains unverified. No host, Release or save changes were made. The checks establish code and fixture behavior only.

Production ELF SHA-256 is `7b8d78fc42af3d06ba7d890cd1523bbed8d8173c2d2bccf260c87b05cedfb81c`. The private pre-install archive SHA-256 is `b6bc5511ba293be8488bb01a2953f2140f6fc9a78482392773c06c56dd62d0ba`.

## Remaining work

The fresh count is 5,043 of 5,527 (91.24%) and Game is 4,370 of 4,854 (90.03%). Init and Debugger remain exact. Address drift is zero. Of 484 differences, 208 additional matches would reach 95%.

The separate angular update investigation of `func_1511B51C` earned no credit. The best of 5,576 additional trials had 176 words and 88 differing positions in a 174-word slot. Re-reading the stored angle increased differences. Review the two exact callers of `func_15047390` next.
