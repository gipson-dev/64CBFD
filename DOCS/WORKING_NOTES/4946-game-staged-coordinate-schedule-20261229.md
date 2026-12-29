# Game staged coordinate schedule

[updateStagedCoordinates](../../conker/src/game/generated_142560.c#L3921) is the four-record callback at D_80088C90[64]. The first stage temporary holds flag bit 2 until the mode override finishes. A separate progress local unpacks the two counters at +0x84, leaving packed for the cached origin at +0x7C. IDO now allocates the retail 40-byte frame and emits 87 of 166 words directly.

Of the 105 guards in [Note 2912](2912-game-staged-coordinate-transition-guarded-match-20261206.md), 79 remain. All are at previously guarded offsets. Both tick HI/LO pairs retain their sites and symbols. A 78-guard variant reversed the FP multiply operands and failed the ordered symbolic comparison. It was rejected.

## Verification

- [Callback verifier](../../scripts/verify-staged-coordinate-transition.py) recompiles the owner, checks the ledger, compares all 32 symbolic paths, and checks the linked bytes against the retail slot and the callback registration.
- 1,408 guest cases and 192 caller scenarios exercised both indirect call sites. Only the fitted object claims complete register, private memory and access trace parity. It passed 26 access cuts, 39 sparse byte faults and six invalid record or stack pairs.
- 1,180 defined native cases across two routes and four SDK32 profiles produced 9,440 matching executions. All five faulty source controls were detected. Native coverage excludes undefined float conversions.
- Sixteen independent GNU links checked raw and fitted tick relocations across signed carry boundaries. All 80 other raw functions and the entire fitted object with 83 neighbors stayed unchanged.
- Focused Make preserved all 1,475 tracked object hashes, ELF, map, binary and progress. The linked recount remains 5,919/5,919 with zero drift. The 67,108,864-byte US ROM passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Guard rows fall to 75,662 overall and 68,617 in Game. Guarded functions remain 846 overall and 796 in Game. Debugger remains guard-free. Assembly retention and native alias checks passed.
