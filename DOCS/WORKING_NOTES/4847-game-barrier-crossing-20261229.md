# Game barrier crossing

[measureBarrierCrossing](../../conker/src/game/generated_B3020.c#L529) (func_15086D94) reads each neighbor index from a byte slot. Declaring the index as u8 preserves 0xFF as the sentinel and recovers the original operand order of the branch at offset 0xA4. This is the only changed word in the raw 207-word function. It retains the 144-byte frame, five bindings and the original last-fraction return behavior.

## Guard accounting

The [previous recipe](1603-barrier-crossing-complete-match-20261019.md) covered every raw word. One modifying row is now redundant. Another 157 rows only checked unmodified words. The new standalone verifier checks the full raw and fitted digests, including these words. Run it separately after building US to retain that coverage. The production table still has 49 modifying rows for the floating-point register layout, instruction scheduling and branch offsets. One row omits a redundant copy and another inserts a tangent copy. Raw differences fell from 63 to 62 before fitting.

## Verification

Run `python3 -B scripts/verify-barrier-crossing.py` under WSL. The verifier recompiles the owner and replays all 49 rows against the current object. The raw, fitted and US versions passed 210 comparisons across 105 fixtures and two stack phases. They reached 198 of 207 retail words. Offsets 0x270 through 0x290 were unvisited. The fitted and US versions agreed at 738 interrupted memory accesses. The real height helper passed 66 runs and the returning caller window at 0x15085EC8 passed 30 runs.

Both local types passed the same 105 native fixtures at O0, O2 and O3. All nine semantic mutations were detected. The harness excludes positive infinity for the real height helper because it would overrun the sentinel. These tests do not cover full gameplay or hardware floating-point exceptions.

Private fitting preserved the 73-function object and ELF. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
