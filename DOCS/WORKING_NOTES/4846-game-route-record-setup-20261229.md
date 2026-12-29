# Game route record setup

[setupRouteRecords](../../conker/src/game/generated_B3020.c#L617) (func_150870D0) selects a neighbor, walks the route and initializes one 0x84-byte record per player or extra entry. Computing the route pointer before masking the selection limit and initializing the loop counter before testing the count recover the original instruction order. The record loop now reads the seed directly and compares the player index against the signed human limit without a temporary.

## Remaining guards

The [previous recipe](1568-route-record-setup-installed-byte-match-20261018.md) covered all 160 words. The new C reduces raw differences from 37 to 17, keeping the 96-byte frame and 26 bindings. Removing 20 modifying and 123 check-only rows leaves 17 replacements and no insertions or omissions. Word 35 exchanges branch operands. Words 70-76 preserve the retail seed loads and early return, including the no-neighbor path. Words 82-84, 117-118 and 125-128 schedule the cursor, address calculation and record stores. C still checks selection before reading the seed pair.

## Verification

Run `python3 -B scripts/verify-route-record-setup.py` under WSL after building US. The verifier recompiles the owner, checks the raw digest and replays all replacements and bindings. The raw and retail implementations passed 530 guest cases with three real helpers and a modeled allocator. The fitted version matched the retail machine state at 466 simulated memory interruptions. The tests detected an incorrect return restore and a missing access at the no-neighbor join. The sole direct call at 0x1509E1B8 passed 41 caller windows per version.

The native 32-bit harness passed 1,286 cases each at O0, O2 and O3. All five mutations failed as expected. The tests cover the modeled inputs and simulated access boundaries. Hardware traps and gameplay remain untested.

The independently built 73-function object and ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The assembly inventory and weighted target selector checks passed. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
