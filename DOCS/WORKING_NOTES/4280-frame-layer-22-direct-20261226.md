# Frame layer 22 offsets

## Game

`func_150F2A60` (`updateFrameLayer22Offsets`) is the view callback at slot 22 of the frame dispatch table. [Note 3141](3141-game-frame-layer-22-record-gate-match-20261216.md) describes the lookup, actor reset and four offset writes.

Moving the zero initialization and increment into the for-loop header schedules the mask address before the counter reset. The signed immediate comparison still needs the existing mask. IDO emits all 139 words, 35 relocations and the 64-byte frame directly. The two guards at +0x3C and +0x44 are gone. A hit on record 250 still exits before 249.

## Verification

- Run `python3 -B scripts/verify-frame-layer-22-direct.py`. The verifier checks the raw compiler slot and inherits the original dispatcher, signed-delta, reload and native tests. The dispatcher suite includes 192 active-selection combinations, one disabled dispatch and 112 additional signed-delta and reload cases. Native tests cover 256 patterns at each of -O0 and -O2. Both profiles reject a test variant that requests record 250 twice.
- Tools commit `5a73f222` updates the native test double for `func_1507CD64` to the current void return and actor pointer. The helper remains modeled.
- The other 11 compact functions retained their instructions and relative relocations. Focused production Make preserved 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. The assembly inventory remains 132. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,257 guarded functions use 92,604 rows. Game has 1,191, Init has 60 and Debugger has six.

## Debugger follow-up

The private `func_16000590` screen reached 18 differing words with unequal relocations. Initializing the register-number base before reading the status word, grouping the counter resets and comparing the second index against 16 with inequality retained the context in s5. The second loop loads 16 into s5 and uses BNE. Retail uses SLTI, leaving the preceding call sites one instruction earlier. Preserve the signed test and investigate how the register number and context cursor are derived before this loop. No production change or credit.
