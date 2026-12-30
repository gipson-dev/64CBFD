# Game segment emitter stores

[emitAttachedActorSegments](../../conker/src/game/generated_E2DA0.c#L359) initializes the step and enable fields before clearing zero16. Only raw words 71 through 73 changed. Word 73 now matches retail directly. The function remains guarded.

[The emitter verifier](../../scripts/verify-segment-emitter.py) checks all 208 words, the 17 relocation sites, the 12 remaining guard rows and the callback address at slot 70. The 13 stores in words 71 through 83 use identical instructions in a different order. Each writes a disjoint range of private stack bytes inside the 200-byte frame. The proof assumes a valid stack and makes no claim about raw fault ordering.

## Checks

- The guest model passed 1,345 cases and visited all 200 reachable words. Slot 70 passed 108 caller runs. The fitted and retail checks exercised 1,064 memory cuts and 60 alias cases.
- The native harness made 10,593 typed calls across 1,177 vectors at O0, O2 with LTO and O3 with LTO.
- Eight raw and eight fitted GNU link rebases passed. All 1,475 production objects stayed byte-identical. The private and production ELF files agreed. The full 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

A separate seven-guard trial for func_15104C44 reversed the reads at offsets 0x10 and 0x1C. The symbolic test rejected it. Keep the existing eight guards until the raw schedule preserves those reads.
