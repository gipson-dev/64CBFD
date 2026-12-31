# Game sequence event window - 2026-12-31

[queueCrossedSequenceEvents](../../conker/src/game/generated_50D80.c#L347)
(func_150242F8) now emits 65 of 197 words directly. IDO schedules the
count load before the cursor initialization. An explicit clock comparison
and an IDO-only label at the event window recover the remaining changes.
The [original traversal](3009-game-sequence-event-dispatch-guarded-match-20261213.md)
still reloads the live clock after dispatch. The frame stays at 152 bytes.

## Verification

The [queue verifier](../../scripts/verify-queue-dispatch.py) checks all
132 guards, both sets of 26 relocations and the fitted US slot. It runs
192 cases each with raw IDO and retail code, including capacity flushes
and callback mutations. It also exercises 240 router cases.

The private guest replay passed 91 cases each with retail and raw code,
plus 192 caller cases across seven original call sites for retail, raw
and fitted code. The tests cover the calls and surrounding instructions.
The SDK32 fixture now includes the queue array typedef used by the
current flush helper (tools commit 0ba083dc). Native tests passed 38
vectors through three invocation paths per profile at -O0, -O2 and -O3,
342 calls overall. All ten mutations were detected. No live gameplay or
hardware tests were run.

The ten other functions and read-only data stayed identical across three
compiler profiles. Production preserved all 1,475 object hashes, ELF, map,
binary and progress CSV. All 5,919 linked functions match without drift.
The ledger contains 66,464 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
