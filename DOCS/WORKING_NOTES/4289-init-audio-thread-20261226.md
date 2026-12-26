# Init audio thread

## Retrace registration

[Note 621](621-init-audio-thread-loop-match-20261001.md) recorded the first linked match. The old C passed the address of a pointer-sized local to a registration routine that wrote two words. The retrace scheduler then read a third word. `RetraceClient` now models the linked list pointer, message queue and delivery flags in a single 12-byte record. Registration and traversal use the same type. The two queues are objects, and the audio manager uses the SDK's `N_ALGlobals` and function declarations.

`func_10009400` (`runAudioThread`) is the thread entry created by `func_10008F90`. It submits on alternate retraces. The first successful submission skips the completion wait. Later successful submissions receive a token for the next call. Shutdown closes audio once and drains the queue permanently, keeping the registered client alive. The terminal for loop avoids four unreachable alignment instructions in the compact build.

## Verification

- Both IDO variants emit the complete 104-word routine and all 18 relocations directly, with a 104-byte frame. All 27 guards are gone. The other 14 functions in each audio variant and all 11 functions in the two scheduler files retained their compact instructions and relative relocations.
- `scripts/verify-init-audio-thread.py` checks both builds and the linked Init section. The 192 MIPS cases exercise the real registration helper, four buffer counter values, all 16 submission outcome patterns, messages 4 and 10, and forced shutdown. SDK32 passed 144 cases per profile at -O0 and -O2. Both profiles caught wrong cadence, inverted completion waiting, disabled delivery and an incorrect shutdown message. Queue receives, submission and close are modeled. These checks do not establish real-time audio playback.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,250 guarded functions use 92,443 rows across 1,187 Game, 59 Init and four Debugger functions.
