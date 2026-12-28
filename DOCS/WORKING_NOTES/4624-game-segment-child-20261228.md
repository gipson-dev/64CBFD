# Game segment child constructor - 2026-12-28

[createSegmentChild](../../conker/src/game/segment_child.c#L34) (func_151C8FCC) uses the retail 240-byte stack frame again. Moving the owner snapshot after both point copies and using 30.1f for the two widths restores 87 words previously guarded in [Note 2794](2794-game-segment-child-constructor-guarded-match-20261130.md). A separate translation unit lets Make bind the literal at D_800AAC70 with the existing literal-object rule. This adds one compiler invocation when rebuilding the owner.

Six guards remain at word indices 22, 37, 38, 53, 60 and 62. Only the rt fields change. The three temporary registers for alpha, green and blue rotate from t8, t7 and t0 to t0, t8 and t7. The other 109 words and all eight relocation sites require no word guards.

## Verification

Run [verify-segment-child.py](../../scripts/verify-segment-child.py) in WSL with the Note 2794 private snapshot available for the archived native harness import. The tests compile the new source and use its declarations.

- The raw owner retained 44 unchanged neighbors. The fitted object including marker tint matched byte for byte. The linked constructor, the caller containing both direct calls and the three float constants matched the US image.
- The guest oracle compared retail and raw execution for 2,752 cases including all 88 descriptor bytes and the 100-byte transfer from the 92-byte source plus its stack tail. Another 48 cases mutated the tail. The lower allocator was modeled.
- The first freestanding i386 test run faulted. Aligning the test entry stack allowed 2,752 cases each at -O0, -O2 and -O3 and five mutations to pass with their expected exit codes. The native checks cover initialized fields only. No gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,299 to 83,212 rows across 978 guarded functions (922 Game, 55 Init and one Debugger). Counts without guards remain 4,324 of 5,246 Game and 4,941 of 5,919 overall.
