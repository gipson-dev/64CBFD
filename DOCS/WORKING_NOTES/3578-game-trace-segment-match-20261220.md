# Linked trace segment constructor

## Behavior and ABI

[Note 3375](3375-game-bidirectional-trace-guarded-match-20261219.md) recovered the two-hit caller. `func_151C756C` takes its 24 arguments, finds the two spatial leaves, copies both 18-byte triangles and builds a 160-byte state block. It requests three surface effects per end. If any of the six slots is empty, it releases each successful allocation in order. The optional midpoint light precedes the parent allocation. Retail returns immediately if that allocation fails, without a second cleanup pass.

The parent stores the state at offset 0x110. A successful normalization and the end-piece flag allow two child segments. Each starts 20 units inward and extends another 500 units. Only a live light triggers sound 0x4D0. The allocator wrapper `func_1513D4B8` now returns the pointer from `func_1513D2F0`. Its previous void prototype discarded a result the caller tests. The wrapper remains exact across all 27 words and its complete object is unchanged.

## Verification

The IDO output has the 480-byte frame and 586 words. Aligning for one duplicated mode load leaves 543 matching words. The 43 expected-word guards reschedule endpoint and midpoint calculations and the direction copy, put the light store before the branch, issue the mode load in the delay slot, and adjust the affected branch offsets. No arithmetic or helper call is substituted.

Run `python3 -B -m unittest tools.tests.test_game_trace_segment_151c756c` on Linux with the US checkout, built ELF, IDO, MIPS binutils, Unicorn and 32-bit GCC. Tools commit `8b74c05f` derives the guard list from compact code, checks the linked bytes and compares raw MIPS and native -O0 and -O2 traces to retail over 256 inputs. The cases include both missing leaves, all 64 surface masks, optional child and light paths, parent allocation failure and wrapped timing. Removing the first release fails the replay. The helper doubles write all three surface slots. This isolates the constructor and does not establish how a failed triangle decode behaves in gameplay.

All 2,348 bytes at ROM 0x1F4A1C match SHA-256 `7c0059c28184bb55e092f29217f48ac31bd467501c5ccf4ac63bb35f902618b1`. The independent prediction, isolated Make and production ELF agree at `2eb5e92e95695a11c2405dcbd46887b2146382c97ecf364725ccbf823c5328cc`. The audit preserved 45 neighbors, 5,922 other functions across the image, 1,454 other objects and 189,088 protected bytes. Six symbol metadata positions moved. The recount reports 5,466 / 5,511 with zero address drift and 45 Game differences.
