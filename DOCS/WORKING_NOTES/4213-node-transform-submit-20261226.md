# Node transform submission

`submitNodeTransform` (`func_1503F4B0`) now compiles directly to all 66 retail words with 14 relocations and a 72-byte frame. Giving the submission count its own local places the adjustment stream terminator at SP+0x40. This removes the two stack offset guards from [Note 1243](1243-game-node-transform-submission-byte-match-20261011.md).

Read the count and indexed buffer after the transform. The helper may change the count or selector, and the private cursor it advances is separate from the buffer used for submission.

## Verification

- `scripts/verify-node-transform-submit.py` checks the raw IDO slot, linked Game text and data, and all three retail call windows. Retail and linked MIPS passed 2,256 general cases, 75 alias and mutation cases and 48 caller cases. The harness also checked 699 paired fault prefixes.
- Native 32-bit C passed 7,680 cases at each of -O0, -O2 and -O3. Four negative controls changed the allocation size, flag, cursor or count timing. All four failed as expected. Helpers are modeled. Gameplay remains untested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,961 of 5,246 direct matches. Across all sections 4,560 of 5,919 (77.04%) match without word guards. The other 1,359 C functions use 93,753 guard rows.
