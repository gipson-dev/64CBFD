# Context node search direct match

findType11NodeByContext (func_151CE634) in generated_1FA770.c now emits all 39 words and six relocation sites directly. This closes the four guards in [Note 4375](4375-game-context-node-search-guards-20261226.md). The search checks both rows of column 77 before column 34 and returns the first type-11 node whose payload references the requested context.

Jumping to the list test before the first visit lets IDO advance the row in the taken delay slot for an empty list and after traversal for a nonempty list. The row order, node reads, caller ABI and existing native name are unchanged.

## Verification

Run python3 -B scripts/verify-game-context-node-search.py under WSL. The verifier now rejects any guard for this function and compares fresh compiler output directly with the production slot and the bound retail bytes at ROM offset 0x1FBAE4.

- 782 guest cases per image checked ordered reads and preserved registers, reaching 38 of 39 words. The unreachable duplicate next-node load is covered by the byte comparison.
- 42 caller windows checked func_151CE51C through the next helper boundary on success.
- Native 32-bit UBSan passed 389 cases per profile at -O0, -O2 and -O3. Six negative controls failed as expected. No gameplay or hardware testing was performed.

The entire padded object including both literal overrides and the independent ELF matched the baseline byte for byte. Existing pointer and integer warnings in other functions remain. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,328 remaining guards cover 1,083 Game, 57 Init and one Debugger function.
