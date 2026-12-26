# Four-head lookup guard reduction

[Note 1710](1710-four-head-lookup-match-20261024.md) recorded the original 37 guards for func_151AE590. The native alias is findNodeInSelectedColumns. The two byte-sized indices select columns 47 and 78 in order, scanning both rows of each column before advancing. Direct column indexing and comparing the node key first recover all four relocation sites and eliminate the register-allocation guards.

IDO still emits 43 words for the 44-word slot. Seven guards remain, all on control flow and delay slots. The empty-head branch skips the extra load. On a mismatch the likely branch advances to the captured successor. Retail retains an unreachable move at word 31 and loads the next key in the taken loop branch's delay slot. The two enclosing loops branch back over the additional word. A shorter patch set that skipped the successor read on a hit was rejected. This remains a guarded match.

Run `python3 -B scripts/verify-game-four-head-lookup.py` under WSL. It checks all seven input words against fresh compiler output and reproduces the fitted slot before comparing the linked ELF and retail. The guest model covers 6,336 cases including shared lists, key priority and argument-home aliases. A further 1,792 retail caller windows exercise the result gates and null spin. The suite checks fault prefixes and confirms the successor read on an immediate hit in both compiler and retail code. Native 32-bit UBSan checks passed 9,216 cases per profile and rejected seven negative controls at -O0, -O2 and -O3. Full gameplay was outside this check.

Both profiles retained all 32 neighbors and their relocations. Independent padding reproduced the original object. Focused Make preserved all 1,475 object hashes, the ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,861 guard rows remain across 1,170 functions, including 1,112 Game, 57 Init and one Debugger function.
