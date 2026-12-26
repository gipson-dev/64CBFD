# Attachment effect frame

[Note 3240](3240-game-attachment-effect-match-20261218.md) recovered func_151C5280, now named emitActorAttachmentEffect. The orientation helper func_15145740 writes both the forward and up vectors and does not retain the up vector address. The effect uses only the forward vector afterward. A local union lets the two random samples reuse the discarded up vector. Each draw remains a separate statement so the size draw precedes the range draw on both IDO and native compilers.

IDO now produces the retail 224-byte frame, incoming argument locations, endpoint addresses and all 20 relocation sites. Forty guards were removed. The remaining four guards move the stores and reloads of the two samples from sp+0xB0 and sp+0xB4 to sp+0x88 and sp+0x8C. The resulting code matches all 194 linked words. This function still counts as guarded.

## Verification

- Run `python3 -B scripts/verify-game-attachment-effect.py` after the build completes. An early attempt during linking could not resolve the ELF slot. The completed ELF matched the frozen hash and passed the rerun.
- Tools commit 6b51e255 updates `python3 -B -m unittest tools.tests.test_game_attachment_effect`. All three tests passed, including the caller at 0x150701DC and helper order.
- The private Note 3240 harness compared raw, fitted, linked and retail MIPS across 128 cases. It reached 193 words. Word 71 remains bypassed. The helper traces matched the archived fixtures. Native 32-bit builds passed at -O0, -O2 and -O3 and rejected six mutations at -O2. The helpers are modeled. No live gameplay or hardware test.
- All seven neighboring functions retained their bytes and relative relocations.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,161 guard rows remain across 1,189 functions, including 1,130 Game, 58 Init and one Debugger function.
