# Game sequence catch-up prologue - 2026-12-27

[catchUpActiveSequence](../../conker/src/game/generated_49D30.c#L697) (func_1501E2F8) now emits four more retail instructions directly. The [US build rule](../../conker/Makefile) compiles the same source once more under -O2 and selects only this routine from that object. All 56 other functions keep their existing compiler profiles. This adds one compiler invocation when rebuilding this file.

## Schedule

The 66-word function has a 56-byte frame and 14 relocations. The four opening saves for s6 through s3 now land at +0x04 through +0x10 without substitution. The remaining 13 guards reorder table address setup, register saves and the status constant at +0x14 through +0x48, excluding the slot copy at +0x2C. Each affected word moves with its relocation. All instructions from +0x4C onward are unchanged. The private -g1 and -g2 variants emitted 69 words and were rejected.

The loop handles a slot only when its status is exactly 1 and its signed timestamp has reached its limit. A nonzero gate becomes 2 and stops the loop. After the completion helper, the routine rechecks the live slot status before running a full pass and continuing at slot zero. See [Note 2101](2101-game-sequence-catchup-guarded-match-20261105.md) for the original recovery.

## Verification

Run [verify-sequence-catchup.py](../../scripts/verify-sequence-catchup.py) in the project WSL environment.

- A fresh IDO compile and independent prologue permutation reproduced the fitted body and bindings. The entire linked slot and the direct call window at ROM 0x466A0 matched the US image.
- The MIPS oracle checked 576 cases against raw, fitted and retail code. It covered 65 reachable instructions. The duplicate constant at +0xD8 was checked by byte comparison. Another 2,048 cases exercised every status and gate byte on fitted and retail code. Four synthetic address layouts exercised relocation carry boundaries.
- At each of -O0, -O2 and -O3 the native harness ran 288 cases through both typed and direct calls. Eleven deliberate mutations were detected at -O2. Helpers were modeled. No full gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,469 to 83,465 rows. The 981 guarded functions still include 925 Game, 55 Init and one Debugger routine. Counts without guards remain 4,321 of 5,246 Game and 4,938 of 5,919 overall.
