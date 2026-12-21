# 3620. Multiplayer HUD, 2026-12-21

`func_150918EC` in `conker/src/game_BC510.c` appends display-list commands for the per-view icons, meters, grenades, scores and radar. Its caller `func_1508FD38` passes a Gfx pointer and uses the returned cursor in its buffer check. The local declarations for `func_15091534` and `func_150916B4` now describe the texture loader and number renderer. The latter consumes the low byte of its last argument.

## Verification

- IDO emits 1,995 words with the original 632-byte frame. Before guards, 914 words, all 19 call sites and both switch tables (57 and 15 entries) match. The Makefile binds the existing table symbol `jtbl_8009DD4C_game`. The four radar constants match the end of the pool.
- The ledger guards 1,081 positions. Tools commit `47dbd65f` regenerates those rows from the compiler object and checks register inputs across branches, helper calls and both switches. It covers all 256 flag values for the weapon bar. Keep the shift separate from the texture row offset. Sharing them produced incorrect texture coordinates during emulation.
- Five MIPS suites of 8,192 cases each passed for the unguarded and guarded builds. They share seeds and use controlled helper responses. The integrated suites also exercise the original loader, number and radar routines. The 32-bit native harness compared 4,738,896 bytes at each of -O0 and -O2 under UBSan. Live gameplay remains untested.
- All 7,980 bytes match US ROM at 0xBED9C. The other 17 routines in the object keep their text and relocations. Independent Make, predicted image and production ELF agree on SHA-256 `8e996805a0b6a4d5bcc7e9a3210887d8d42ee4cda7bbf53295dcf129dcbeb980`. Checks covered 1,455 objects, 5,914 other functions and 189,088 protected bytes across 720 owners.
- The production recount reports 5,505 / 5,510 overall and 4,832 / 4,837 in Game. Five Game functions remain. The shortest is `func_1502460C` at 2,032 words. No host-port files changed.
